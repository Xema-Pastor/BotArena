#include "stdafx.h"
#include "CardAetherdrift.h"

#define new DEBUG_NEW

#define DEFINE_CARD(C)	\
	if (!_tcslen(strCardName))	\
	{ cardClassNames.push_back(_T(#C)); }	\
	else	\
	if (!_tcsicmp(strCardName, _T(#C))) { cpCard = counted_ptr<CCard>(new C(pGame, uID)); break; }

//____________________________________________________________________________
//
// Helpers (from Ixalan, see no_vale/PATRONES_MOTOR.md)

// Sagas, the Classes of Adventures in the Forgotten Realms and the combat triggers
#define SAGA_CHAPTER(n, C, f)	m_Saga.AddChapter(n, CAbility::ResolutionStartedCallback(this, &C::f))
typedef
	TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
					   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > AfrCombatDamageAbility;
typedef
	TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
					   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > WoeAttackAbility;
typedef
	TTriggeredTargetAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							 CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > WoeAttackTargetAbility;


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
#define VAMPIRE_DEMON_A_TOKEN_NAME		_T("Vampire Demon (A)")
#define VAMPIRE_DEMON_A_TOKEN_ID		55289
#define SKELETON_PIRATE_A_TOKEN_NAME	_T("Skeleton Pirate (A)")
#define SKELETON_PIRATE_A_TOKEN_ID		55290
#define DINOSAUR_C_TOKEN_NAME			_T("Dinosaur (C)")
#define DINOSAUR_C_TOKEN_ID				55291
#define GOLEM_GLYPH_TOKEN_NAME			_T("Golem (Glyph)")
#define GOLEM_GLYPH_TOKEN_ID			64227
#define DREAD_COUNTER					_T("dread counter")
#define GNOME_TOKEN_NAME				_T("Gnome")
#define GNOME_TOKEN_ID					2775
#define GOLEM_H_TOKEN_NAME				_T("Golem (H)")
#define GOLEM_H_TOKEN_ID				55292
#define GNOME_SOLDIER_A_TOKEN_NAME		_T("Gnome Soldier (A)")
#define GNOME_SOLDIER_A_TOKEN_ID		55293
#define FUNGUS_DINOSAUR_A_TOKEN_NAME	_T("Fungus Dinosaur (A)")
#define FUNGUS_DINOSAUR_A_TOKEN_ID		55294
#define BLADEWHEEL_CHARIOT_VEHICLE_NAME	_T("Bladewheel Chariot (Vehicle)")
#define BLADEWHEEL_CHARIOT_VEHICLE_ID	64228
#define WATERTIGHT_GONDOLA_VEHICLE_NAME	_T("Watertight Gondola (Vehicle)")
#define WATERTIGHT_GONDOLA_VEHICLE_ID	64229
#define BORE_COUNTER					_T("bore counter")
#define POINT_COUNTER					_T("point counter")
#define TIME_COUNTER_LCI				_T("time counter")
#define DINOSAUR_SLUMBER_TOKEN_NAME		_T("Dinosaur (Slumber)")
#define DINOSAUR_SLUMBER_TOKEN_ID		64230
#define DINOSAUR_ROAR_TOKEN_NAME		_T("Dinosaur (Roar)")
#define DINOSAUR_ROAR_TOKEN_ID			64231
#define CAREENING_MINE_CART_VEHICLE_NAME	_T("Careening Mine Cart (Vehicle)")
#define CAREENING_MINE_CART_VEHICLE_ID		64232
#define MAGMATIC_GALLEON_VEHICLE_NAME		_T("Magmatic Galleon (Vehicle)")
#define MAGMATIC_GALLEON_VEHICLE_ID			64233
#define SUBTERRANEAN_SCHOONER_VEHICLE_NAME	_T("Subterranean Schooner (Vehicle)")
#define SUBTERRANEAN_SCHOONER_VEHICLE_ID	64234
#define THE_BELLIGERENT_VEHICLE_NAME		_T("The Belligerent (Vehicle)")
#define THE_BELLIGERENT_VEHICLE_ID			64235
#define DINOSAUR_D_TOKEN_NAME			_T("Dinosaur (D)")
#define DINOSAUR_D_TOKEN_ID				55295
#define FUNGUS_MYCOTYRANT_TOKEN_NAME	_T("Fungus (Mycotyrant)")
#define FUNGUS_MYCOTYRANT_TOKEN_ID		64236
#define FUNGUS_A_TOKEN_NAME				_T("Fungus (A)")
#define FUNGUS_A_TOKEN_ID				55296
#define DINOSAUR_EGG_A_TOKEN_NAME		_T("Dinosaur Egg (A)")
#define DINOSAUR_EGG_A_TOKEN_ID			55297
#define MERCENARY_A_TOKEN_NAME					_T("Mercenary (A)")
#define MERCENARY_A_TOKEN_ID					55304
#define LUXURIOUS_LOCOMOTIVE_VEHICLE_NAME		_T("Luxurious Locomotive (Vehicle)")
#define LUXURIOUS_LOCOMOTIVE_VEHICLE_ID			64239
#define MOBILE_HOMESTEAD_VEHICLE_NAME			_T("Mobile Homestead (Vehicle)")
#define MOBILE_HOMESTEAD_VEHICLE_ID				64240
#define SPIRIT_HAUNTING_TOKEN_NAME				_T("Spirit (Haunting)")
#define SPIRIT_HAUNTING_TOKEN_ID				64241
#define OX_B_TOKEN_NAME							_T("Ox (B)")
#define OX_B_TOKEN_ID							55305
#define VARMINT_A_TOKEN_NAME					_T("Varmint (A)")
#define VARMINT_A_TOKEN_ID						55306
#define ELEMENTAL_BJ_TOKEN_NAME					_T("Elemental (BJ)")
#define ELEMENTAL_BJ_TOKEN_ID					55307
#define SPIRIT_Z_TOKEN_NAME						_T("Spirit (Z)")
#define SPIRIT_Z_TOKEN_ID						55246
#define SHEEP_A_TOKEN_NAME						_T("Sheep (A)")
#define SHEEP_A_TOKEN_ID						55308
#define SCORPION_DRAGON_A_TOKEN_NAME	_T("Scorpion Dragon (A)")
#define SCORPION_DRAGON_A_TOKEN_ID		55309
#define ZOMBIE_ROGUE_A_TOKEN_NAME		_T("Zombie Rogue (A)")
#define ZOMBIE_ROGUE_A_TOKEN_ID			55310
#define VAMPIRE_ROGUE_A_TOKEN_NAME		_T("Vampire Rogue (A)")
#define VAMPIRE_ROGUE_A_TOKEN_ID		55311
#define BEAU_TOKEN_NAME					_T("Beau")
#define BEAU_TOKEN_ID					55312
#define ANGEL_K_TOKEN_NAME				_T("Angel (K)")
#define ANGEL_K_TOKEN_ID				55070
#define FISH_B_TOKEN_NAME			_T("Fish (B)")
#define FISH_B_TOKEN_ID				55313
#define OTTER_A_TOKEN_NAME			_T("Otter (A)")
#define OTTER_A_TOKEN_ID			55314
#define RABBIT_A_TOKEN_NAME			_T("Rabbit (A)")
#define RABBIT_A_TOKEN_ID			55315
#define WALL_E_TOKEN_NAME			_T("Wall (E)")
#define WALL_E_TOKEN_ID				55316
#define SWORD_A_TOKEN_NAME			_T("Sword (A)")
#define SWORD_A_TOKEN_ID			55317
#define TANGLE_TUMBLER_VEHICLE_NAME	_T("Tangle Tumbler (Vehicle)")
#define TANGLE_TUMBLER_VEHICLE_ID	64242
#define ANIMATED_KAITO_BANE_OF_NIGHTMARES_NAME		_T("Animated Kaito, Bane of Nightmares")
#define ANIMATED_KAITO_BANE_OF_NIGHTMARES_ID		64243
#define KAITO_BANE_OF_NIGHTMARES_EMBLEM_NAME		_T("Kaito, Bane of Nightmares Emblem")
#define KAITO_BANE_OF_NIGHTMARES_EMBLEM_ID			61195
#define DSK_GLIMMER_A_TOKEN_NAME	_T("Glimmer (A)")
#define DSK_GLIMMER_A_TOKEN_ID		55321
#define DSK_HORROR_D_TOKEN_NAME		_T("Horror (D)")
#define DSK_HORROR_D_TOKEN_ID		55322
#define DSK_TOY_A_TOKEN_NAME		_T("Toy (A)")
#define DSK_TOY_A_TOKEN_ID			55323
#define DSK_DEMON_G_TOKEN_NAME		_T("Demon (G)")
#define DSK_DEMON_G_TOKEN_ID		55324
#define DSK_SPIRIT_AN_TOKEN_NAME	_T("Spirit (AN)")
#define DSK_SPIRIT_AN_TOKEN_ID		55325
#define DSK_HAUNTED_SCREEN_TOKEN_NAME	_T("Haunted Screen (Spirit)")
#define DSK_HAUNTED_SCREEN_TOKEN_ID		64244
#define DSK_GREMLIN_A_TOKEN_NAME	_T("Gremlin (A)")
#define DSK_GREMLIN_A_TOKEN_ID		55326
#define DSK_HEDGE_SHREDDER_VEHICLE_NAME				_T("Hedge Shredder (Vehicle)")
#define DSK_HEDGE_SHREDDER_VEHICLE_ID				64245
#define DSK_UNIDENTIFIED_HOVERSHIP_VEHICLE_NAME		_T("Unidentified Hovership (Vehicle)")
#define DSK_UNIDENTIFIED_HOVERSHIP_VEHICLE_ID		64246
#define DSK_INSECT_AB_TOKEN_NAME	_T("Insect (AB)")
#define DSK_INSECT_AB_TOKEN_ID		55327
#define DSK_SPIRIT_AO_TOKEN_NAME	_T("Spirit (AO)")
#define DSK_SPIRIT_AO_TOKEN_ID		55328
#define DSK_BEAST_AD_TOKEN_NAME		_T("Beast (AD)")
#define DSK_BEAST_AD_TOKEN_ID		55329
#define DSK_OVERLORD_MISTMOORS_TOKEN_NAME	_T("Overlord of the Mistmoors (Overlord)")
#define DSK_OVERLORD_MISTMOORS_TOKEN_ID		64247
#define DSK_ENDURING_INNOCENCE_TOKEN_NAME	_T("Enduring Innocence (Enduring)")
#define DSK_ENDURING_INNOCENCE_TOKEN_ID		64248
#define DSK_SPIDER_H_TOKEN_NAME		_T("Spider (H)")
#define DSK_SPIDER_H_TOKEN_ID		55330
#define DSK_EVERYWHERE_TOKEN_NAME	_T("Everywhere")
#define DSK_EVERYWHERE_TOKEN_ID		55331
#define DSK_OVERLORD_HAUNTWOODS_TOKEN_NAME	_T("Overlord of the Hauntwoods (Overlord)")
#define DSK_OVERLORD_HAUNTWOODS_TOKEN_ID	64249
#define DSK_ENDURING_VITALITY_TOKEN_NAME	_T("Enduring Vitality (Enduring)")
#define DSK_ENDURING_VITALITY_TOKEN_ID		64250
#define DSK_NEST_COUNTER	_T("nest counter")
#define DSK_OVERLORD_BOILERBILGES_TOKEN_NAME	_T("Overlord of the Boilerbilges (Overlord)")
#define DSK_OVERLORD_BOILERBILGES_TOKEN_ID		64251
#define DSK_ENDURING_COURAGE_TOKEN_NAME			_T("Enduring Courage (Enduring)")
#define DSK_ENDURING_COURAGE_TOKEN_ID			64252
#define DSK_OVERLORD_BALEMURK_TOKEN_NAME	_T("Overlord of the Balemurk (Overlord)")
#define DSK_OVERLORD_BALEMURK_TOKEN_ID		64253
#define DSK_ENDURING_TENACITY_TOKEN_NAME	_T("Enduring Tenacity (Enduring)")
#define DSK_ENDURING_TENACITY_TOKEN_ID		64254
#define DSK_OVERLORD_FLOODPITS_TOKEN_NAME	_T("Overlord of the Floodpits (Overlord)")
#define DSK_OVERLORD_FLOODPITS_TOKEN_ID		64255
#define DSK_ENDURING_CURIOSITY_TOKEN_NAME	_T("Enduring Curiosity (Enduring)")
#define DSK_ENDURING_CURIOSITY_TOKEN_ID		64256
#define DSK_POSSESSION_COUNTER	_T("Possession")
#define DSK_INSECT_AC_TOKEN_NAME	_T("Insect (AC)")
#define DSK_INSECT_AC_TOKEN_ID		55332
#define DSK_PRIMO_TOKEN_NAME		_T("Primo, the Indivisible")
#define DSK_PRIMO_TOKEN_ID			55333
#define DSK_SHARD_TOKEN_NAME		_T("Shard")
#define DSK_SHARD_TOKEN_ID			55146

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

// The number of Caves pPlayer controls (other than pExclude) plus the number of Cave cards in their graveyard
static int LciCountCaves(CPlayer* pPlayer, const CCard* pExclude)
{
	CardTypeComparer caveComparer(CardType::Cave, false);
	int nCount = 0;

	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard != pExclude && caveComparer(pCard))
			++nCount;
	}

	CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (caveComparer(pGraveyard->GetAt(i)))
			++nCount;

	return nCount;
}

// "{T}, Pay 1 life: Add <mana>." (an ability granted to other permanents)
static counted_ptr<CAbility> LciCreatePayLifeManaAbility(CCard* pCard, LPCTSTR strMana)
{
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(pCard, _T("Tap"), AbilityType::Activated, strMana));
	cpAbility->AddTapCost();
	cpAbility->AddPayLifeDeltaCost(Life(-1));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

// A creature other than this land and its animation (the creature it is while animated)
struct LciNotThisLandComparer : public CardComparer
{
	LciNotThisLandComparer(const CCard* pLand) : m_pLand(pLand) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return pCard && pCard != m_pLand && pCard != m_pLand->GetIsAlsoA();
	}

	virtual LciNotThisLandComparer* Clone() const
	{
		return new LciNotThisLandComparer(m_pLand);
	}

protected:
	const CCard* m_pLand;
};

// The Caves pPlayer controls on the battlefield (bTappedOnly: only the tapped ones)
static int LciCountBattlefieldCaves(CPlayer* pPlayer, BOOL bTappedOnly)
{
	CardTypeComparer caveComparer(CardType::Cave, false);
	int nCount = 0;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (caveComparer(pCard) && (!bTappedOnly || pCard->GetOrientation()->IsTapped()))
			++nCount;
	}
	return nCount;
}

// The lands pPlayer controls
static int LciCountLands(CPlayer* pPlayer)
{
	return CCardFilter::GetFilter(_T("lands"))->CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
}

// The attacking Dinosaurs pPlayer controls
static int LciCountAttackingDinosaurs(CPlayer* pPlayer)
{
	CCountedCardContainer attackers;
	GetYourAttackers(pPlayer, attackers);
	CreatureTypeComparer dinosaurComparer(CREATURE_TYPE(Dinosaur), false);
	int nCount = 0;
	for (int i = 0; i < attackers.GetSize(); ++i)
		if (dinosaurComparer(attackers.GetAt(i)))
			++nCount;
	return nCount;
}

// Exiles pCard (if it's on the battlefield) and puts its back face (the next .rc entry, strBackName) onto the battlefield under
// pController's control as another object (a creature, a noncreature permanent or a land), as ExileAndReturnPermanentBackFace
static CCard* LciExileAndReturnBackFace(CCard* pCard, LPCTSTR strBackName, CPlayer* pController)
{
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return NULL;

	pCard->Move(pCard->GetOwner()->GetZoneById(ZoneId::Exile), pController, MoveType::Others);
	if (pCard->GetZoneId() != ZoneId::Exile)
		return NULL;

	counted_ptr<CCard> cpBack(CCardFactory::GetInstance()->CreateCard(pCard->GetGame(), strBackName, pCard->GetImageID() + 1));
	CCard* pBack = cpBack.GetPointer();
	int nManaValue = (int)pCard->GetConvertedManaCost();
	if (CMdfcBackFaceCreatureCard* pCreature = dynamic_cast<CMdfcBackFaceCreatureCard*>(pBack))
	{
		pCreature->SetFrontFace(pCard);
		pCreature->SetManaValue(nManaValue);
	}
	else if (CMdfcBackFacePermanentCard* pPermanent = dynamic_cast<CMdfcBackFacePermanentCard*>(pBack))
	{
		pPermanent->SetFrontFace(pCard);
		pPermanent->SetManaValue(nManaValue);
	}
	else if (CMdfcBackFaceLandCard* pLand = dynamic_cast<CMdfcBackFaceLandCard*>(pBack))
	{
		pLand->SetFrontFace(pCard);
		pLand->SetManaValue(nManaValue);
	}
	else
		return NULL;

	pController->GetZoneById(ZoneId::_Tokens)->AddCard(pBack);
	pBack->Move(pController->GetZoneById(ZoneId::Battlefield), pController, MoveType::Others);
	return pBack;
}

// The front face of a back face that entered the battlefield as another object (NULL if none)
static CCard* LciGetFrontFace(CCard* pBack)
{
	if (CMdfcBackFaceCreatureCard* pCreature = dynamic_cast<CMdfcBackFaceCreatureCard*>(pBack))
		return pCreature->GetFrontFace();
	if (CMdfcBackFacePermanentCard* pPermanent = dynamic_cast<CMdfcBackFacePermanentCard*>(pBack))
		return pPermanent->GetFrontFace();
	if (CMdfcBackFaceLandCard* pLand = dynamic_cast<CMdfcBackFaceLandCard*>(pBack))
		return pLand->GetFrontFace();
	return NULL;
}

// The permanent cards in pPlayer's graveyard
static int LciCountPermanentCardsInGraveyard(CPlayer* pPlayer)
{
	std::auto_ptr<CardComparer> apComparer(NewPermanentCardComparer());
	CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
	int nCount = 0;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if ((*apComparer)(pGraveyard->GetAt(i)))
			++nCount;
	return nCount;
}

// The untapped artifacts and/or creatures pPlayer controls
static void LciGetUntappedArtifactsCreatures(CPlayer* pPlayer, CCountedCardContainer& cards)
{
	CardTypeComparer comparer(CardType::Artifact | CardType::Creature, false);
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (comparer(pCard) && !pCard->GetOrientation()->IsTapped())
			cards.AddCard(pCard, CardPlacement::Top);
	}
}

//
// The greatest power among creatures the controller of pCard controls (The Skullspore Nexus)
static int LciGreatestPower(CCard* pCard)
{
	CCountedCardContainer creatures;
	GetCreatures(pCard->GetGame(), pCard->GetController(), TRUE, creatures);
	int nMax = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && (int)pCreature->GetPower() > nMax)
			nMax = (int)pCreature->GetPower();
	}
	return nMax;
}

//
// The creature equipped by pEquipment (NULL if none)
static CCreatureCard* LciGetEquippedCreature(CCard* pEquipment)
{
	for (int i = 0; i < pEquipment->GetAbilityCount(); ++i)
	{
		CEquipAbility* pEquip = dynamic_cast<CEquipAbility*>(pEquipment->GetAbility(i));
		if (pEquip && pEquip->GetEquippedOnCreature())
			return pEquip->GetEquippedOnCreature();
	}
	return NULL;
}

//
// Look at the top nCount cards of pPlayer's library; one of them goes to the hand and the rest to the graveyard
static void LciLookTopOneToHandRestGraveyard(CGame* pGame, CPlayer* pPlayer, int nCount)
{
	int nSize = pPlayer->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > nSize)
		nCount = nSize;
	if (nCount <= 0)
		return;

	CZoneModifier pModifier = CZoneModifier(pGame, ZoneId::Library, nCount, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(1), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::PrimaryPlayer,
		CCardFilter::GetFilter(_T("cards")),
		ZoneId::Hand,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pPlayer);
}

// Puts a card from pPlayer's graveyard onto the battlefield under pPlayer's control (tapped if bTapped)
static void LciReturnFromGraveyard(CCard* pCard, CPlayer* pPlayer, BOOL bTapped)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return;
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pPlayer);
	if (bTapped)
		pModifier.SetTapped(TRUE);
	pModifier.ApplyTo(pCard);
}

// The first card target of a spell (in any zone), or NULL
static CCard* LciGetSpellCardTarget(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	return cards.GetSize() > 0 ? cards.GetAt(0) : NULL;
}

// pCard becomes the IsAlsoA token until end of turn (as Sydri and Crawling Barrens)
static void LciAnimateUntilEndOfTurn(CCard* pCard, LPCTSTR strToken, UINT uID, CPlayer* pController)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || pCard->GetIsAlsoA())
		return;

	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(strToken, uID, pController);
	CScheduledCardModifier pRemove = CScheduledCardModifier(pCard->GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(pCard);
	pRemove.ApplyTo(pCard);
}

// The attacking creature is the Vehicle or the creature it is also
static bool LciIsVehicleAttacking(const CCard* pVehicle, const CCreatureCard* pCreature)
{
	const CCard* pAttacker = pCreature;
	return pAttacker && (pAttacker == pVehicle || pAttacker == pVehicle->GetIsAlsoA());
}

//
// The Ojer gods (front face: a creature; back face: a land, the next .rc entry, a CMdfcBackFaceLandCard). When the god dies, the
// card goes from the graveyard to exile and its land back face enters the battlefield tapped as another object, under its owner's
// control. When the land transforms, the land object leaves and the creature card returns from exile; it gains haste until end
// of turn if the land was under its controller's control since the beginning of the turn (decision of the user, so that it can
// attack as the same permanent would).
static void LciOjerReturnAsLand(CCard* pCard, LPCTSTR strBackName)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return;

	CPlayer* pOwner = pCard->GetOwner();
	pCard->Move(pOwner->GetZoneById(ZoneId::Exile), pOwner, MoveType::Others);
	if (pCard->GetZoneId() != ZoneId::Exile)
		return;

	counted_ptr<CCard> cpBack(CCardFactory::GetInstance()->CreateCard(pCard->GetGame(), strBackName, pCard->GetImageID() + 1));
	CMdfcBackFaceLandCard* pLand = dynamic_cast<CMdfcBackFaceLandCard*>(cpBack.GetPointer());
	if (!pLand)
		return;
	pLand->SetFrontFace(pCard);
	pLand->SetManaValue((int)pCard->GetConvertedManaCost());

	pOwner->GetZoneById(ZoneId::_Tokens)->AddCard(pLand);
	pLand->Move(pOwner->GetZoneById(ZoneId::Battlefield), pOwner, MoveType::Others);
	if (pLand->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pLand);
}

static void LciOjerTransformToCreature(CMdfcBackFaceLandCard* pLand, CPlayer* pController)
{
	CCard* pFront = pLand->GetFrontFace();
	if (!pFront || pLand->GetZoneId() != ZoneId::Battlefield)
		return;

	// (under its controller's control since the beginning of the turn, as HasNoSummoningSickness)
	int nTurnInControl = pLand->GetControllerTurnChanged();
	BOOL bHaste = nTurnInControl >= 0 && nTurnInControl < pLand->GetController()->GetPlayerTurnNumber();

	// The land object leaves (its card stays in exile) and the creature card returns
	pLand->Move(pLand->GetOwner()->GetZoneById(ZoneId::Exile), pController, MoveType::Others);
	if (pFront->GetZoneId() != ZoneId::Exile)
		return;
	CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, FALSE, MoveType::Others, pController).ApplyTo(pFront);

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pFront);
	if (bHaste && pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddHaste(TRUE);
}

// The controller controls another Dinosaur (other than pCard)
static BOOL LciControlsAnotherDinosaur(CCard* pCard, CPlayer* pPlayer)
{
	CreatureTypeComparer dinosaur(CREATURE_TYPE(Dinosaur), false);
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* p = pBattlefield->GetAt(i);
		if (p != pCard && AnyCreatureComparer()(p) && dinosaur(p))
			return TRUE;
	}
	return FALSE;
}

// "With a finality counter on it": if it would die, it's exiled instead (partial: the replacement of ReplacementKeyword::
// GraveyardToExile, as Lava Coil, without the counter itself)
static void LciAddFinality(CCard* pCard)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	CReplacementKeywordModifier exile = CReplacementKeywordModifier();
	exile.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	exile.GetModifier().SetOneTurnOnly(FALSE);
	exile.ApplyTo(pCard);
}

// The number of Caves pCard's controller controls plus the Cave cards in their graveyard
static int LciCountYourCaves(CCard* pCard)
{
	return LciCountCaves(pCard->GetController(), NULL);
}

//
// Murders at Karlov Manor helpers
// "Collect evidence N" as a cost of a spell or an ability (core: CCollectEvidenceCost)
static void AddCollectEvidence(CAbility* pAbility, int nEvidence)
{
	pAbility->GetCost().AddCollectEvidenceCost(nEvidence, CCardFilter::GetFilter(_T("cards")));
}

// Did pAction collect evidence (its cost exiled cards from the graveyard)?
static BOOL HasCollectedEvidence(CAbilityAction* pAction)
{
	const CCountedCardContainer* pCards = pAction->GetCostConfigEntry().GetExileGraveyardCards();
	return (pCards && pCards->GetSize() > 0) ? TRUE : FALSE;
}

//
// Disguise: "When this creature is turned face up, <effect>" (UNMORPH_TRIGGER_ID, as the Morph creatures of Khans of Tarkir)
template <class T>
static void MkmAddFaceUpTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetTriggerIndex(UNMORPH_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(pCard));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Disguise: "When this creature is turned face up, <effect on target>" (the callback does the effect and returns false)
template <class T>
static CTargeting* MkmAddFaceUpTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetTriggerIndex(UNMORPH_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(pCard));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->GetTargeting().SetIncludePlayers(FALSE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// "Whenever you attack with N or more creatures": a trigger at the end of the attacker declaration (as Harbin, Vanguard
// Aviator in The Brothers' War)
static bool MkmAttackedWithAtLeast(CCard* pCard, int nCount)
{
	CGame* pGame = pCard->GetGame();
	return pGame->GetActivePlayer() == pCard->GetController() &&
		CountAttackingCreatures(pGame, pCard->GetController()) >= nCount;
}

// "Another creature you control with power 2 or less" (the creature that enters)
static bool MkmIsAnotherSmallCreature(const CCard* pSource, CCard* pCard)
{
	return pCard && pCard != pSource && pCard->GetCardType().IsCreature() &&
		CreaturePowerComparer<std::less_equal<int>>(2)(pCard);
}

//
// "You may collect evidence N" during a resolution (a trigger can't have the cost): exiles cards from pPlayer's graveyard with
// total mana value N or greater, chosen automatically (the cheapest single card with mana value N or greater, or else the cards
// with the greatest mana value). Returns FALSE (and exiles nothing) if the graveyard doesn't have enough.
static BOOL MkmCollectEvidenceAuto(CPlayer* pPlayer, int nEvidence)
{
	CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
	CCountedCardContainer cards;
	int nTotal = 0;
	CCard* pSingle = NULL;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		int nValue = (int)pCard->GetConvertedManaCost();
		nTotal += nValue;
		if (nValue >= nEvidence && (!pSingle || nValue < (int)pSingle->GetConvertedManaCost()))
			pSingle = pCard;
	}
	if (nTotal < nEvidence)
		return FALSE;

	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pPlayer);
	if (pSingle)
	{
		pModifier.ApplyTo(pSingle);
		return TRUE;
	}

	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	int nExiled = 0;
	while (nExiled < nEvidence && cards.GetSize() > 0)
	{
		CCard* pBest = cards.GetAt(0);
		for (int i = 1; i < cards.GetSize(); ++i)
			if (cards.GetAt(i)->GetConvertedManaCost() > pBest->GetConvertedManaCost())
				pBest = cards.GetAt(i);
		cards.RemoveCard(pBest);
		nExiled += (int)pBest->GetConvertedManaCost();
		pModifier.ApplyTo(pBest);
	}
	return TRUE;
}

// The creature has a name: it isn't a face-down permanent (Pompous Gadabout)
struct MkmHasNameComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return !CCloakSupport::IsFaceDown(pCard);
	}

	virtual MkmHasNameComparer* Clone() const
	{
		return new MkmHasNameComparer();
	}
};

//
// "Sacrifice an artifact" during a resolution: the player chooses one (if any). Returns whether one was sacrificed.
static BOOL MkmSacrificeArtifact(CGame* pGame, CPlayer* pPlayer)
{
	const CCardFilter* pFilter = CCardFilter::GetFilter(_T("artifacts"));
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	int nBefore = pFilter->CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return FALSE;
	ChooseAndMove(pGame, pPlayer, ZoneId::Battlefield, 1, 1, pFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	return pFilter->CountIncluded(pBattlefield->GetCardContainer()) < nBefore;
}

//
// "Target opponent" for a targeting created with a creature comparer (players only)
static void MkmSetTargetOpponent(CTargeting* pTargeting)
{
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludeOpponentPlayersOnly();
}

//
// Puts the first card named strName from the zone onto the battlefield (Agency Outfitter). Returns whether one was found.
static BOOL MkmPutNamedOntoBattlefield(CPlayer* pPlayer, ZoneId zoneId, LPCTSTR strName)
{
	CZone* pZone = pPlayer->GetZoneById(zoneId);
	CardNameComparer comparer(strName);
	for (int i = 0; i < pZone->GetSize(); ++i)
	{
		CCard* pCard = pZone->GetAt(i);
		if (comparer(pCard))
		{
			CMoveCardModifier(zoneId, ZoneId::Battlefield, TRUE, MoveType::Others, pPlayer).ApplyTo(pCard);
			return TRUE;
		}
	}
	return FALSE;
}

// "Draw a card, then discard a card" (or "you may draw a card. If you do, discard a card.")
static void MkmLoot(CGame* pGame, CPlayer* pPlayer)
{
	DrawCards(pGame, pPlayer, 1);
	if (pPlayer->GetZoneById(ZoneId::Hand)->GetSize() > 0)
		ChooseAndMove(pGame, pPlayer, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
}

// This card, during a turn its controller sacrificed an artifact (Furtive Courier)
struct MkmSacrificedThisTurnComparer : public CardComparer
{
	MkmSacrificedThisTurnComparer(const CCard* pSource, const int* pTurn) : m_pSource(pSource), m_pTurn(pTurn) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return pCard == m_pSource && *m_pTurn == m_pSource->GetGame()->GetGameTurnNumber();
	}

	virtual MkmSacrificedThisTurnComparer* Clone() const
	{
		return new MkmSacrificedThisTurnComparer(m_pSource, m_pTurn);
	}

protected:
	const CCard* m_pSource;
	const int* m_pTurn;
};

// This card, while its controller's library has no cards in it (Living Conundrum)
struct MkmEmptyLibraryComparer : public CardComparer
{
	MkmEmptyLibraryComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return pCard == m_pSource && m_pSource->GetController() &&
			m_pSource->GetController()->GetZoneById(ZoneId::Library)->GetSize() == 0;
	}

	virtual MkmEmptyLibraryComparer* Clone() const
	{
		return new MkmEmptyLibraryComparer(m_pSource);
	}

protected:
	const CCard* m_pSource;
};

//
// Disguise with hybrid mana: the disguise cost given to the constructor is the first combination (all strColor1); this adds
// the other combinations of the nHybrid symbols {C1/C2} (as AddHybridPermanentSpells)
static void MkmAddHybridDisguiseCosts(CDisguiseCreatureCard* pCard, LPCTSTR strGeneric, int nHybrid, LPCTSTR strColor1,
	LPCTSTR strColor2)
{
	std::vector<CString> costs;
	GetHybridCosts(strGeneric, nHybrid, strColor1, strColor2, costs);
	for (size_t i = 1; i < costs.size(); ++i)
		pCard->AddDisguiseCost(costs[i]);
}

// A suspected creature (Rune-Brand Juggler)
struct MkmSuspectedComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return CSuspectSupport::IsSuspected(pCard) ? true : false;
	}

	virtual MkmSuspectedComparer* Clone() const
	{
		return new MkmSuspectedComparer();
	}
};

// The colors of a card: a mask with one bit for each of white, blue, black, red and green
static int MkmColorMask(const CCard* pCard)
{
	int nMask = 0;
	if (CardTypeComparer(CardType::White, false)(pCard))
		nMask |= 1;
	if (CardTypeComparer(CardType::Blue, false)(pCard))
		nMask |= 2;
	if (CardTypeComparer(CardType::Black, false)(pCard))
		nMask |= 4;
	if (CardTypeComparer(CardType::Red, false)(pCard))
		nMask |= 8;
	if (CardTypeComparer(CardType::Green, false)(pCard))
		nMask |= 16;
	return nMask;
}

// "The number of different color pairs among permanents you control that are exactly two colors" (Niv-Mizzet, Guildpact)
static int MkmCountColorPairs(CPlayer* pPlayer)
{
	std::vector<int> pairs;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		int nMask = MkmColorMask(pBattlefield->GetAt(i));
		int nColors = 0;
		for (int b = 0; b < 5; ++b)
			if (nMask & (1 << b))
				++nColors;
		if (nColors != 2)
			continue;
		bool bFound = false;
		for (size_t j = 0; j < pairs.size(); ++j)
			if (pairs[j] == nMask)
				bFound = true;
		if (!bFound)
			pairs.push_back(nMask);
	}
	return (int)pairs.size();
}

// "Create a 1/1 red Mercenary creature token with '{T}: Target creature you control gets +1/+0 until end of turn. Activate only
// as a sorcery.'"
static void OtjCreateMercenaries(CGame* pGame, CPlayer* pPlayer, int nCount)
{
	CTokenCreationModifier(pGame, MERCENARY_A_TOKEN_NAME, MERCENARY_A_TOKEN_ID, nCount).ApplyTo(pPlayer);
}

// "Whenever you commit a crime, <effect>" (CRIME_TRIGGER_ID, fired by CCrimeSupport on the spell or the source of the ability;
// as "whenever you foretell a card" of Dream Devourer)
template <class T>
static void OtjAddCrimeTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), bool bOptional = false)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));
	cpAbility->GetTrigger().SetTriggerIndex(CRIME_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(pCard));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "This ability triggers only once each turn": the first resolution this turn does the effect (nTurn: the last turn it did)
static bool OtjFirstTimeThisTurn(CGame* pGame, int& nTurn)
{
	int nCurrent = pGame->GetGameTurnNumber();
	if (nTurn == nCurrent)
		return false;
	nTurn = nCurrent;
	return true;
}

// "When this <permanent> is put into a graveyard from the battlefield, draw a card." (as the Implements of Aether Revolt)
static void OtjAddGraveyardDrawTrigger(CCard* pCard)
{
	typedef
		TTriggeredAbility< CTriggeredDrawCardAbility, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetDrawCount(1);
	pCard->AddAbility(cpAbility.GetPointer());
}

// "You may exile a nonland card with mana value 3 or less from your hand. If you do, it becomes plotted." (only cards with plot:
// the engine can't give plot to other cards)
static void OtjRequestPlotFromHand(CSelectionSupport& selection, CCard* pSource, CPlayer* pPlayer)
{
	CZone* pHand = pPlayer->GetZoneById(ZoneId::Hand);
	ConvertedManaCostComparer<std::less_equal<int> > manaValue(3);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (pCard->GetCardType().IsLand() || !manaValue(pCard) || !CPlotSupport::Find(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile %s and plot it"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		selection.AddSelectionRequest(entries, 0, 1, pSource, pPlayer);
}

// The selected card of OtjRequestPlotFromHand becomes plotted
static void OtjPlotSelected(const std::vector<SelectionEntry>& selection, CPlayer* pPlayer)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		CPlotSupport* pPlot = CPlotSupport::Find(pCard);
		if (pPlot && pCard->GetZoneId() == ZoneId::Hand)
			pPlot->MakePlotted(pPlayer);
	}
}

// "Plot {cost}" of an instant or sorcery without targets: the plotted spell (cost PLOTTED_SPELL_COST, castable from exile) with the
// same resolution callback as the card's spell
template <class T>
static CGenericSpell* OtjAddPlottedSorcery(T* pCard, CPlotSupport& plot, LPCTSTR strPlotCost, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(pCard, AbilityType::Sorcery, PLOTTED_SPELL_COST));
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	plot.AddPlot(strPlotCost, cpSpell.GetPointer());
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// The target player of a CTargetSpell
static CPlayer* OtjGetTargetPlayer(CAbilityAction* pAction)
{
	CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
	return pTargetAction ? GetGroupPlayer(pTargetAction->GetTargetGroup()) : NULL;
}

// The number of permanents pPlayer controls that pass the comparer
static int OtjCountPermanents(CPlayer* pPlayer, const CardComparer& comparer)
{
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	int nCount = 0;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (comparer(pBattlefield->GetAt(i)))
			++nCount;
	return nCount;
}

// Every creature on the battlefield
static void OtjGetAllCreatures(CGame* pGame, CCountedCardContainer& creatures)
{
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		GetCreatures(pGame, pGame->GetPlayer(ip), TRUE, creatures);
}

// "Create N tapped Treasure tokens" (as CreateTappedPowerstones)
static void OtjCreateTappedTreasures(CGame* pGame, CPlayer* pPlayer, int nCount)
{
	if (!pPlayer || nCount <= 0)
		return;
	CCountedCardContainer tokens;
	CTokenCreationModifier(pGame, TREASURE_TOKEN_NAME, TREASURE_TOKEN_ID, nCount, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pPlayer);
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (!tokens.GetAt(i)->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
}

// Returns the cards of the group (on the battlefield) to their owners' hands
static void OtjBounceGroup(const CSubjectGroup& group)
{
	CCountedCardContainer cards;
	group.GetCardSubjects(cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		BounceCreature(cards.GetAt(i));
}

// Untaps the creatures pPlayer controls
static void OtjUntapCreatures(CGame* pGame, CPlayer* pPlayer)
{
	CCountedCardContainer creatures;
	GetCreatures(pGame, pPlayer, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetOrientation()->IsTapped())
			CCardOrientationModifier(FALSE).ApplyTo(creatures.GetAt(i));
}

// "A basic land card or a Desert card"
static CardComparer* OtjNewBasicOrDesertComparer()
{
	return new OrCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Desert, false));
}

// "Whenever this creature attacks while saddled, <effect>" (the context checks CSaddleSupport::IsSaddled)
template <class T>
static void OtjAddSaddledAttackTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, AttackSubject) const, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// The number of untapped lands pPlayer controls
static int OtjCountUntappedLands(CPlayer* pPlayer)
{
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	int nCount = 0;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsLand() && !pCard->GetOrientation()->IsTapped())
			++nCount;
	}
	return nCount;
}

//
// "Whenever this creature attacks while saddled, <effect on target creature>" (the callback does the effect and returns false)
template <class T>
static CTargeting* OtjAddSaddledAttackTargetTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, AttackSubject) const, bool (T::*callback)(CAbilityAction*),
	Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// Does pPlayer control a Desert?
static BOOL OtjControlsDesert(CPlayer* pPlayer)
{
	return pPlayer && OtjCountPermanents(pPlayer, CardTypeComparer(CardType::Desert, false)) > 0;
}

// Affinity for outlaws: the outlaws the controller of pCard controls
static int OtjCountYourOutlaws(CCard* pCard)
{
	return pCard->GetController() ? OtjCountPermanents(pCard->GetController(), OutlawComparer()) : 0;
}

// "Whenever you commit a crime, <effect on target>" (as OtjAddCrimeTrigger, with a target; the callback does the effect and
// returns false)
template <class T>
static CTargeting* OtjAddCrimeTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));
	cpAbility->GetTrigger().SetTriggerIndex(CRIME_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(pCard));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// "Create N tapped <token>" (as OtjCreateTappedTreasures)
static void OtjCreateTappedTokens(CGame* pGame, CPlayer* pPlayer, LPCTSTR strName, UINT nID, int nCount)
{
	if (!pPlayer || nCount <= 0)
		return;
	CCountedCardContainer tokens;
	CTokenCreationModifier(pGame, strName, nID, nCount, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pPlayer);
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (!tokens.GetAt(i)->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
}

// The creature cards in the graveyard of the controller of pCard (Hollow Marauder's cost reduction)
static int OtjCountYourGraveyardCreatures(CCard* pCard)
{
	return pCard->GetController() ? CountCreatureCardsInGraveyard(pCard->GetController()) : 0;
}

// "Whenever you cast a creature spell, <effect>" (as AddNoncreatureCastTrigger)
template <class T>
static void OtjAddCreatureCastTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "Whenever one or more tokens you control enter, <effect>" (one trigger for each token)
template <class T>
static void OtjAddTokenEntersTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Token, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// The creature entered the battlefield this turn (it's still there; as Planar Chaos)
static BOOL BlbEnteredThisTurn(CCard* pCard)
{
	return pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetInplayGameTurnNumber() == pCard->GetGame()->GetGameTurnNumber();
}

// A creature of one of these types entered the battlefield under pPlayer's control this turn (one still on the battlefield)
static BOOL BlbTypeEnteredThisTurn(CPlayer* pPlayer, const CreatureType& types)
{
	CreatureTypeComparer typeComparer(types, false);
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsCreature() && typeComparer(pCard) && BlbEnteredThisTurn(pCard))
			return TRUE;
	}
	return FALSE;
}

// "Whenever you expend 4, <effect>" (EXPEND_4_TRIGGER_ID, fired by the core; as OtjAddCrimeTrigger)
template <class T>
static void BlbAddExpendTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), bool bOptional = false, UINT uTriggerID = EXPEND_4_TRIGGER_ID)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));
	cpAbility->GetTrigger().SetTriggerIndex(uTriggerID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(pCard));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// The player discards nCount cards of their choice among the ones that pass pFilter (as DiscardCards)
static void BlbDiscardFiltered(CGame* pGame, CPlayer* pPlayer, int nCount, const CCardFilter* pFilter)
{
	int nCards = pFilter->CountIncluded(pPlayer->GetZoneById(ZoneId::Hand)->GetCardContainer());
	if (nCount > nCards)
		nCount = nCards;
	if (nCount <= 0)
		return;

	CZoneModifier pModifier = CZoneModifier(pGame,
		ZoneId::Hand, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(nCount), MaximumValue(nCount), // select cards to discard
		CZoneModifier::RoleType::PrimaryPlayer, // select by
		CZoneModifier::RoleType::PrimaryPlayer, // reveal to
		pFilter, // what cards
		ZoneId::Graveyard, // if selected, move cards to
		CZoneModifier::RoleType::PrimaryPlayer, // select by this player
		CardPlacement::Top, // put selected cards on
		MoveType::Discard, // move type
		CZoneModifier::RoleType::PrimaryPlayer); // order selected cards by this player
	pModifier.ApplyTo(pPlayer);
}

// The creatures pPlayer controls: does one have power nPower or greater?
static BOOL BlbControlsPowerAtLeast(CGame* pGame, CPlayer* pPlayer, int nPower)
{
	CCountedCardContainer creatures;
	GetCreatures(pGame, pPlayer, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && GET_INTEGER(pCreature->GetPower()) >= nPower)
			return TRUE;
	}
	return FALSE;
}

// "Whenever you attack": a creature pPlayer controls is attacking (as Ranger Class)
static BOOL BlbIsAttacking(CPlayer* pPlayer)
{
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->IsAttacking())
			return TRUE;
	}
	return FALSE;
}

// Look at the top nCount cards of pPlayer's library; nToHand of them go to the hand and the rest to the graveyard (Stargaze)
static void BlbLookTopToHandRestGraveyard(CGame* pGame, CPlayer* pPlayer, int nCount, int nToHand)
{
	int nSize = pPlayer->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > nSize)
		nCount = nSize;
	if (nToHand > nCount)
		nToHand = nCount;
	if (nCount <= 0)
		return;

	CZoneModifier pModifier = CZoneModifier(pGame, ZoneId::Library, nCount, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(nToHand), MaximumValue(nToHand),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::PrimaryPlayer,
		CCardFilter::GetFilter(_T("cards")),
		ZoneId::Hand,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pPlayer);
}

// Exiles the permanent, then returns it to the battlefield under its owner's control (a token ceases to exist)
static void BlbFlicker(CCard* pCard, CPlayer* pByPlayer)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pByPlayer).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Exile && !pCard->GetCardType().IsToken())
		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pCard->GetOwner()).ApplyTo(pCard);
}

// Returns the cards of the group that are still in the graveyard to their owners' hands
static void BlbGraveyardGroupToHand(CCountedCardContainer& cards, CPlayer* pByPlayer)
{
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pByPlayer).ApplyTo(cards.GetAt(i));
}

// The player and the permanents they control gain hexproof until end of turn (the player: can't be the target of spells or
// abilities their opponents control, as Leyline of Sanctity, removed at cleanup as Veil of Summer)
static void BlbPlayerGainsHexproof(CGame* pGame, CPlayer* pPlayer)
{
	CPlayerEffectModifier(PlayerEffectType::CantBeTargetedByOpponentsSpells).ApplyTo(pPlayer);
	CPlayerEffectModifier(PlayerEffectType::CantBeTargetedByOpponentsAbilities).ApplyTo(pPlayer);
	CScheduledPlayerModifier pRemoveSpells = CScheduledPlayerModifier(pGame,
		new CPlayerEffectModifier(PlayerEffectType::CantBeTargetedByOpponentsSpells),
		TurnNumberDelta(-1), NodeId::CleanupStep2, CScheduledPlayerModifier::Operation::RemoveFromLater);
	pRemoveSpells.ApplyTo(pPlayer);
	CScheduledPlayerModifier pRemoveAbilities = CScheduledPlayerModifier(pGame,
		new CPlayerEffectModifier(PlayerEffectType::CantBeTargetedByOpponentsAbilities),
		TurnNumberDelta(-1), NodeId::CleanupStep2, CScheduledPlayerModifier::Operation::RemoveFromLater);
	pRemoveAbilities.ApplyTo(pPlayer);
}

// Affinity counts
static int BlbCountFrogs(CCard* pCard)
{
	return pCard->GetController() ? CountType(pCard->GetController(), CREATURE_TYPE(Frog)) : 0;
}

static int BlbCountLizards(CCard* pCard)
{
	return pCard->GetController() ? CountType(pCard->GetController(), CREATURE_TYPE(Lizard)) : 0;
}

//
// "Whenever this creature or another <comparer> you control enters" (bIncludeSelf) or "Whenever another <comparer> you control
// enters" (as Constellation: SetReportSelfMoves reports the card itself)
template <class T>
static void BlbAddYourEntersTrigger(T* pCard, CardComparer* pComparer, BOOL bIncludeSelf, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	if (bIncludeSelf)
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(pComparer);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// The same with a target (the targeting has no comparers; the callback does the effect and returns false)
template <class T>
static CTargeting* BlbAddYourEntersTargetTrigger(T* pCard, CardComparer* pComparer, BOOL bIncludeSelf,
	bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	if (bIncludeSelf)
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(pComparer);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// Look at the top nCount cards of pPlayer's library; up to one card that passes the filter goes to toZone and the rest to the
// bottom (as LookTopToHandRestBottom)
static void BlbLookTopToZoneRestBottom(CGame* pGame, CPlayer* pPlayer, int nCount, const CCardFilter* pFilter, ZoneId toZone)
{
	CZoneModifier pModifier = CZoneModifier(pGame, ZoneId::Library, nCount,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, pFilter,
		toZone, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pPlayer);
}

//
// Forage during a resolution ("you may forage"; the trigger is optional): sacrifice a Food if the player controls one, or else
// exile three cards from their graveyard (the player chooses the cards). Returns whether the player foraged.
static BOOL BlbForage(CGame* pGame, CPlayer* pPlayer)
{
	const CCardFilter* pFoods = CCardFilter::GetFilter(_T("Foods"));
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	int nFoods = pFoods->CountIncluded(pBattlefield->GetCardContainer());
	if (nFoods > 0)
	{
		ChooseAndMove(pGame, pPlayer, ZoneId::Battlefield, 1, 1, pFoods, ZoneId::Graveyard, MoveType::Sacrifice);
		return pFoods->CountIncluded(pBattlefield->GetCardContainer()) < nFoods;
	}

	CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
	int nCards = pGraveyard->GetSize();
	if (nCards < 3)
		return FALSE;
	ChooseAndMove(pGame, pPlayer, ZoneId::Graveyard, 3, 3, CCardFilter::GetFilter(_T("cards")), ZoneId::Exile, MoveType::Others);
	return pGraveyard->GetSize() <= nCards - 3;
}

// Reveals cards from the top of the library until a land card; the land goes onto the battlefield tapped and the rest to the
// bottom in a random order (as RevealUntilToHand)
static void BlbRevealUntilLandToBattlefield(CPlayer* pPlayer)
{
	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);

	CCountedCardContainer revealed;
	CCard* pFound = NULL;
	for (int i = pLibrary->GetSize() - 1; i >= 0; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (pCard->GetCardType().IsLand())
		{
			pFound = pCard;
			break;
		}
		revealed.AddCard(pCard, CardPlacement::Top);
	}

	if (pFound)
	{
		CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pPlayer).ApplyTo(pFound);
		if (pFound->GetZoneId() == ZoneId::Battlefield && !pFound->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(pFound);
	}

	// (no random numbers while thinking)
	PutOnBottomRandomly(pPlayer, revealed);
}

//
// The creature cards the owner of pCard owns in exile and in their graveyard (Huskburster Swarm)
static int BlbCountCreatureCardsInExileAndGraveyard(CCard* pCard)
{
	CPlayer* pOwner = pCard->GetOwner();
	if (!pOwner)
		return 0;
	CardTypeComparer creature(CardType::Creature, false);
	int nCount = 0;
	const CCountedCardContainer& graveyard = pOwner->GetZoneById(ZoneId::Graveyard)->GetCardContainer();
	for (int i = 0; i < graveyard.GetSize(); ++i)
		if (creature(graveyard.GetAt(i)))
			++nCount;
	const CCountedCardContainer& exile = pOwner->GetZoneById(ZoneId::Exile)->GetCardContainer();
	for (int i = 0; i < exile.GetSize(); ++i)
		if (creature(exile.GetAt(i)) && exile.GetAt(i)->GetOwner() == pOwner)
			++nCount;
	return nCount;
}

//
// All the card targets of a triggered ability with targets (TTriggeredTargetAction)
static void BlbGetTriggerTargets(CAbilityAction* pAction, CCountedCardContainer& cards)
{
	CTargetActionCommon* pTargetAction = dynamic_cast<CTargetActionCommon*>(pAction);
	if (pTargetAction)
		pTargetAction->GetTargetGroup().GetCardSubjects(cards);
}

// Seven or more cards in the controller's graveyard (Threshold, as Anurid Barkripper in Judgment)
static void BlbSetThreshold(CEnchantment* pAbility)
{
	pAbility->SetConditionWork();
	pAbility->SetConditionCheckZone(ZoneId::Graveyard);
	pAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	pAbility->SetConditionValue(7);
}

static BOOL BlbHasThreshold(CPlayer* pPlayer)
{
	return pPlayer && pPlayer->GetZoneById(ZoneId::Graveyard)->GetSize() >= 7;
}

//
// The instant and sorcery cards in the controller's graveyard (Eddymurk Crab)
static int BlbCountInstantsAndSorceriesInGraveyard(CCard* pCard)
{
	CPlayer* pController = pCard->GetController();
	if (!pController)
		return 0;
	CardTypeComparer comparer(CardType::Instant | CardType::Sorcery, false);
	int nCount = 0;
	const CCountedCardContainer& graveyard = pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer();
	for (int i = 0; i < graveyard.GetSize(); ++i)
		if (comparer(graveyard.GetAt(i)))
			++nCount;
	return nCount;
}

//
// One activated ability for each payment of a cost with hybrid mana (as AddHybridPermanentSpells)
template <class T>
static void BlbAddHybridAbilities(T* pCard, LPCTSTR strGeneric, int nHybrid, LPCTSTR strColor1, LPCTSTR strColor2, LPCTSTR strText,
	bool (T::*callback)(CAbilityAction*))
{
	std::vector<CString> costs;
	GetHybridCosts(strGeneric, nHybrid, strColor1, strColor2, costs);
	for (size_t i = 0; i < costs.size(); ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(pCard, (LPCTSTR)costs[i]));
		cpAbility->SetAbilityText(strText);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
		pCard->AddAbility(cpAbility.GetPointer());
	}
}

// A Room card or permanent
struct DskRoomComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return dynamic_cast<const CDskRoomBase*>(pCard) != NULL;
	}

	virtual DskRoomComparer* Clone() const
	{
		return new DskRoomComparer;
	}
};

// "A Room card that doesn't have the same name as a Room you control" (Central Elevator)
struct DskNewRoomNameComparer : public CardComparer
{
	DskNewRoomNameComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		if (!dynamic_cast<const CDskRoomBase*>(pCard))
			return false;
		CPlayer* pController = m_pSource->GetController();
		if (!pController)
			return true;
		const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
		{
			CCard* pRoom = battlefield.GetAt(i);
			if (dynamic_cast<CDskRoomBase*>(pRoom) && pRoom->GetCardName() == pCard->GetCardName())
				return false;
		}
		return true;
	}

	virtual DskNewRoomNameComparer* Clone() const
	{
		return new DskNewRoomNameComparer(m_pSource);
	}

protected:
	const CCard* m_pSource;
};

// A face-down permanent made by manifest or cloak (the Manifested and Cloaked tokens)
struct DskFaceDownComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return dynamic_cast<const CCloakedPermanent*>(pCard) != NULL;
	}

	virtual DskFaceDownComparer* Clone() const
	{
		return new DskFaceDownComparer;
	}
};

// The number of unlocked doors among the Rooms pPlayer controls
static int DskCountUnlockedDoors(CPlayer* pPlayer)
{
	int n = 0;
	const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CDskRoomBase* pRoom = dynamic_cast<CDskRoomBase*>(battlefield.GetAt(i));
		if (pRoom)
			n += pRoom->CountUnlocked();
	}
	return n;
}

// The number of different names among the unlocked doors of the Rooms pPlayer controls (Promising Stairs)
static int DskCountDoorNames(CPlayer* pPlayer)
{
	std::vector<CString> names;
	const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CDskRoomBase* pRoom = dynamic_cast<CDskRoomBase*>(battlefield.GetAt(i));
		if (!pRoom)
			continue;
		for (int nDoor = 0; nDoor < 2; ++nDoor)
		{
			if (!pRoom->IsUnlocked(nDoor))
				continue;
			CString strName = pRoom->GetDoorName(nDoor);
			bool bFound = false;
			for (size_t j = 0; j < names.size(); ++j)
				if (names[j] == strName)
					bFound = true;
			if (!bFound)
				names.push_back(strName);
		}
	}
	return (int)names.size();
}

// The opponents of pPlayer
static void DskGetOpponents(CGame* pGame, CPlayer* pPlayer, std::vector<CPlayer*>& opponents)
{
	for (int i = 0; i < pGame->GetPlayerCount(); ++i)
		if (pGame->GetPlayer(i) != pPlayer)
			opponents.push_back(pGame->GetPlayer(i));
}

// The two cards share a card type (The Tale of Tamiyo)
static BOOL DskShareCardType(CCard* pCard1, CCard* pCard2)
{
	CardType types[7] = { CardType::Artifact, CardType::Creature, CardType::_Enchantment, CardType::_Land,
		CardType::Instant, CardType::Sorcery, CardType::Planeswalker };
	for (int i = 0; i < 7; ++i)
	{
		CardTypeComparer comparer(types[i], false);
		if (comparer(pCard1) && comparer(pCard2))
			return TRUE;
	}
	return FALSE;
}

// A spell without targets (the callback does the effect)
static CGenericSpell* DskAddGenericSpell(CCard* pCard, AbilityType abilityType, LPCTSTR strCost,
	CAbility::ResolutionStartedCallback callback, LPCTSTR strText = NULL)
{
	counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(pCard, abilityType, strCost));
	if (strText)
		cpSpell->SetAbilityText(strText);
	cpSpell->SetResolutionStartedCallback(callback);
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// The number of card types among the cards in pPlayer's graveyard (Peer Past the Veil; as delirium)
static int DskCountGraveyardCardTypes(CPlayer* pPlayer)
{
	CardType types[8] = { CardType::Artifact, CardType::Creature, CardType::_Enchantment, CardType::_Land,
		CardType::Instant, CardType::Sorcery, CardType::Planeswalker, CardType::Battle };
	const CCountedCardContainer& graveyard = pPlayer->GetZoneById(ZoneId::Graveyard)->GetCardContainer();
	int n = 0;
	for (int t = 0; t < 8; ++t)
	{
		CardTypeComparer comparer(types[t], false);
		for (int i = 0; i < graveyard.GetSize(); ++i)
			if (comparer(graveyard.GetAt(i)))
			{
				++n;
				break;
			}
	}
	return n;
}

// The power of a creature (or creature card)
static int DskGetPower(CCard* pCard)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	return pCreature ? GET_INTEGER(pCreature->GetPower()) : 0;
}

// Eerie - "Whenever an enchantment you control enters and whenever you fully unlock a Room, <effect>": Constellation and the
// special trigger that a Room fires when both of its doors are unlocked (CDskRoomBase::FireUnlockTriggers)
template <class T>
static void DskAddEerieTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	AddConstellationTrigger(pCard, callback);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetTriggerIndex(DSK_ROOM_UNLOCKED_TRIGGER_ID);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Eerie with a target creature (the callback does the effect with GetAssociatedCard and returns false)
template <class T>
static void DskAddEerieTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	AddConstellationTargetTrigger(pCard, callback, characteristic);

	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetTriggerIndex(DSK_ROOM_UNLOCKED_TRIGGER_ID);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Survival - "At the beginning of your second main phase, if this creature is tapped, <effect>" (as Neheb, the Eternal in
// Hour of Devastation: the trigger is AddStepTrigger(NodeId::MainPhaseStep) and this is its condition)
static bool DskIsSurvival(const CCard* pCard)
{
	CCard* pThis = const_cast<CCard*>(pCard);
	return pThis->GetGame()->IsFirstMainPhase() == FALSE && pThis->GetZoneId() == ZoneId::Battlefield &&
		pThis->GetOrientation()->IsTapped();
}

// pPlayer controls a Glimmer creature
static BOOL DskControlsGlimmer(CPlayer* pPlayer)
{
	CreatureTypeComparer glimmers(CREATURE_TYPE(Glimmer), false);
	const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature() && glimmers(battlefield.GetAt(i)))
			return TRUE;
	return FALSE;
}

// A counter of the card reaches a minimum (Veteran Survivor: "as long as there are three or more cards exiled with it")
struct DskMinCountComparer : public CardComparer
{
	DskMinCountComparer(const int* pCount, int nMin)
		: m_pCount(pCount)
		, m_nMin(nMin)
	{}

	virtual bool operator()(const CCard* pCard) const
	{
		return *m_pCount >= m_nMin;
	}

	virtual DskMinCountComparer* Clone() const
	{
		return new DskMinCountComparer(m_pCount, m_nMin);
	}

	const int* m_pCount;
	int m_nMin;
};

// Delirium for a static ability of the card: its controller has delirium (bDelirium) or doesn't have it (!bDelirium)
struct DskDeliriumComparer : public CardComparer
{
	DskDeliriumComparer(BOOL bDelirium)
		: m_bDelirium(bDelirium)
	{}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = pCard->GetController();
		if (!pController)
			return false;
		return (HasDelirium(pController) != FALSE) == (m_bDelirium != FALSE);
	}

	virtual DskDeliriumComparer* Clone() const
	{
		return new DskDeliriumComparer(m_bDelirium);
	}

	BOOL m_bDelirium;
};

// "As long as there are N or more unlocked doors among Rooms you control" (a static ability of the card)
struct DskUnlockedDoorsComparer : public CardComparer
{
	DskUnlockedDoorsComparer(int nMin)
		: m_nMin(nMin)
	{}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = pCard->GetController();
		return pController && DskCountUnlockedDoors(pController) >= m_nMin;
	}

	virtual DskUnlockedDoorsComparer* Clone() const
	{
		return new DskUnlockedDoorsComparer(m_nMin);
	}

	int m_nMin;
};

// "During your turn" (a static ability of the card)
struct DskYourTurnComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		CCard* pThis = const_cast<CCard*>(pCard);
		return pThis->GetController() && pThis->GetGame()->GetActivePlayer() == pThis->GetController();
	}

	virtual DskYourTurnComparer* Clone() const
	{
		return new DskYourTurnComparer;
	}
};

// "Whenever another creature you control enters" with the entering creature in the trigger context (as Growing Dread)
template <class T>
static void DskAddAnotherCreatureEntersTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CCard*, CZone*, CZone*, CPlayer*, MoveType) const,
	bool (T::*callback)(CAbilityAction*), bool bOptional)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(typename TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Eerie with a target player (the callback does the effect with GetAssociatedPlayer and returns false)
template <class T>
static void DskAddEeriePlayerTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	SetPlayerTarget(AddConstellationTargetTrigger(pCard, callback, characteristic), FALSE);

	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetTriggerIndex(DSK_ROOM_UNLOCKED_TRIGGER_ID);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	SetPlayerTarget(&cpAbility->GetTargeting(), FALSE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

static BOOL DskIsPrime(int n)
{
	if (n < 2)
		return FALSE;
	for (int d = 2; d * d <= n; ++d)
		if (n % d == 0)
			return FALSE;
	return TRUE;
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


CLciCraftSupport::CLciCraftSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_nMaterials(0)
{
}

void CLciCraftSupport::AddCraft(LPCTSTR strCost, CardComparer* pMaterialComparer, int nMaterials, LPCTSTR strBackName, LPCTSTR strText)
{
	m_strBackName = strBackName;
	m_nMaterials = nMaterials;
	m_apBattlefieldFilter.reset(new CCardFilter(_T("a material"), _T("materials"),
		new AndCardComparer(pMaterialComparer->Clone(), new NegateCardComparer(new SpecificCardComparer(m_pCard)))));
	m_apGraveyardFilter.reset(new CCardFilter(_T("a material card"), _T("material cards"), pMaterialComparer));

	for (int nBattlefield = nMaterials; nBattlefield >= 0; --nBattlefield)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(m_pCard, strCost));

		if (nBattlefield > 0)
			cpAbility->GetCost().AddExileCardCost(nBattlefield, m_apBattlefieldFilter.get());
		if (nMaterials - nBattlefield > 0)
			cpAbility->GetCost().AddExileGraveyardCardCost(nMaterials - nBattlefield, m_apGraveyardFilter.get());
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(strText);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLciCraftSupport::BeforeCraft));
		m_Variants.push_back(std::make_pair((CAbility*)cpAbility.GetPointer(), nBattlefield));
		m_pCard->AddAbility(cpAbility.GetPointer());
	}
}

bool CLciCraftSupport::BeforeCraft(CAbilityAction* pAction)
{
	int nBattlefield = -1;
	for (size_t i = 0; i < m_Variants.size(); ++i)
		if (m_Variants[i].first == pAction->GetAbility())
			nBattlefield = m_Variants[i].second;

	while (m_Materials.GetSize() > 0)
		m_Materials.RemoveCard(m_Materials.GetAt(0));

	// (GetExileCards and GetExileGraveyardCards only when the cost has that entry)
	if (nBattlefield > 0)
	{
		const CCountedCardContainer* pCards = pAction->GetCostConfigEntry().GetExileCards();
		if (pCards)
			for (int i = 0; i < pCards->GetSize(); ++i)
				m_Materials.AddCard(pCards->GetAt(i), CardPlacement::Top);
	}
	if (nBattlefield >= 0 && m_nMaterials - nBattlefield > 0)
	{
		const CCountedCardContainer* pCards = pAction->GetCostConfigEntry().GetExileGraveyardCards();
		if (pCards)
			for (int i = 0; i < pCards->GetSize(); ++i)
				m_Materials.AddCard(pCards->GetAt(i), CardPlacement::Top);
	}

	LciExileAndReturnBackFace(m_pCard, m_strBackName, pAction->GetController());
	return true;
}


CLciEquipmentBase::CLciEquipmentBase(CGame* pGame, LPCTSTR strCardName, CardType cardType, UINT nID, LPCTSTR strCostText)
	: CInPlaySpellCard(pGame, strCardName, CardType::Artifact | CardType::Equipment | cardType, nID, strCostText, AbilityType::Artifact)
	, m_EquippedFilter(_T("the equipped creature"), _T("the equipped creatures"), new EquippedByComparer(this))
{
}

CCreatureCard* CLciEquipmentBase::GetEquippedCreature()
{
	for (int i = 0; i < GetAbilityCount(); ++i)
	{
		CEquipAbility* pEquip = dynamic_cast<CEquipAbility*>(GetAbility(i));
		if (pEquip && pEquip->GetEquippedOnCreature())
			return pEquip->GetEquippedOnCreature();
	}
	return NULL;
}

bool CLciEquipmentBase::SetEquippedAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	if (!pCreature || !EquippedByComparer(this)(pCreature))
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}


COtjSpreeBase::COtjSpreeBase(CGame* pGame, LPCTSTR strCardName, UINT nID, BOOL bInstant)
	: CCard(pGame, strCardName, bInstant ? CardType::Instant : CardType::Sorcery, nID)
	, m_AbilityType(bInstant ? AbilityType::Instant : AbilityType::Sorcery)
{
}

CString COtjSpreeBase::SumManaCosts(const std::vector<CString>& costs)
{
	int nGeneric = 0;
	CString strSymbols;
	for (size_t i = 0; i < costs.size(); ++i)
	{
		const CString& strCost = costs[i];
		int nDigits = 0;
		while (nDigits < strCost.GetLength() && _istdigit(strCost[nDigits]))
			++nDigits;
		if (nDigits > 0)
			nGeneric += _ttoi(strCost.Left(nDigits));
		strSymbols += strCost.Mid(nDigits);
	}

	CString strTotal;
	if (nGeneric > 0)
		strTotal.Format(_T("%d"), nGeneric);
	strTotal += strSymbols;
	if (strTotal.IsEmpty())
		strTotal = _T("0");
	return strTotal;
}

void COtjSpreeBase::AddSpreeSpells(LPCTSTR strBaseCost, int nModes)
{
	for (int nMask = 1; nMask < (1 << nModes); ++nMask)
	{
		BOOL bAvailable = TRUE;
		std::vector<CString> costs;
		costs.push_back(CString(strBaseCost));
		CString strText(_T("Spree: "));
		std::vector<int> targeted;
		for (int nMode = 0; nMode < nModes; ++nMode)
		{
			if (!(nMask & (1 << nMode)))
				continue;
			if (!ModeAvailable(nMode))
				bAvailable = FALSE;
			costs.push_back(CString(GetModeCost(nMode)));
			if (strText.GetLength() > 7)
				strText += _T(" + ");
			strText += GetModeText(nMode);

			// A targeted mode that shares the target of a chosen mode doesn't need its own target
			int nShared = SharesTargetWith(nMode);
			if (ModeHasTargets(nMode) && !(nShared >= 0 && (nMask & (1 << nShared))))
				targeted.push_back(nMode);
		}
		if (!bAvailable)
			continue;

		CString strCost = SumManaCosts(costs);

		SpreeSpell spree;
		spree.nMask = nMask;
		spree.nTarget1 = targeted.size() > 0 ? targeted[0] : -1;
		spree.nTarget2 = targeted.size() > 1 ? targeted[1] : -1;

		CSpell* pSpell = NULL;
		if (spree.nTarget2 >= 0)
		{
			counted_ptr<CDoubleTargetSpell> cpSpell(
				::CreateObject<CDoubleTargetSpell>(this, m_AbilityType, (LPCTSTR)strCost,
					NewModeComparer(spree.nTarget1), ModeTargetsPlayers(spree.nTarget1),
					NewModeComparer(spree.nTarget2), ModeTargetsPlayers(spree.nTarget2), _T("")));
			SetupModeTargeting(cpSpell->GetTargeting1(), spree.nTarget1);
			SetupModeTargeting(cpSpell->GetTargeting2(), spree.nTarget2);
			pSpell = cpSpell.GetPointer();
			AddSpell(pSpell);
		}
		else if (spree.nTarget1 >= 0)
		{
			counted_ptr<CTargetSpell> cpSpell(
				::CreateObject<CTargetSpell>(this, m_AbilityType, (LPCTSTR)strCost,
					NewModeComparer(spree.nTarget1), ModeTargetsPlayers(spree.nTarget1)));
			SetupModeTargeting(cpSpell->GetTargeting(), spree.nTarget1);
			pSpell = cpSpell.GetPointer();
			AddSpell(pSpell);
		}
		else
		{
			counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, m_AbilityType, (LPCTSTR)strCost));
			pSpell = cpSpell.GetPointer();
			AddSpell(pSpell);
		}

		pSpell->SetAbilityText(strText);
		pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COtjSpreeBase::BeforeModes));
		if (!m_SpreeSpells.empty())
			pSpell->SetMainSpell(FALSE);
		spree.pSpell = pSpell;
		m_SpreeSpells.push_back(spree);
	}
}

bool COtjSpreeBase::BeforeModes(CAbilityAction* pAction)
{
	for (size_t i = 0; i < m_SpreeSpells.size(); ++i)
		if (m_SpreeSpells[i].pSpell == pAction->GetAbility())
		{
			const SpreeSpell& spree = m_SpreeSpells[i];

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
				pGroup1 = &pTargetAction->GetTargetGroup();

			for (int nMode = 0; nMode < 4; ++nMode)
			{
				if (!(spree.nMask & (1 << nMode)))
					continue;

				// The mode whose target this mode uses
				int nTargetMode = nMode;
				int nShared = SharesTargetWith(nMode);
				if (nShared >= 0 && (spree.nMask & (1 << nShared)))
					nTargetMode = nShared;

				if (!ModeHasTargets(nMode))
					ApplyMode(nMode, empty, pAction);
				else if (nTargetMode == spree.nTarget1)
					ApplyMode(nMode, *pGroup1, pAction);
				else if (nTargetMode == spree.nTarget2)
					ApplyMode(nMode, *pGroup2, pAction);
				else
					ApplyModeWithoutTarget(nMode, pAction);
			}
			break;
		}
	return false;
}


COtjDesertDualBase::COtjDesertDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2)
	: CDmuDualBase(pGame, strCardName, nID, CardType::Desert, strMana1, strMana2)
{
	// This land enters tapped. (CDmuDualBase)
	// When this land enters, it deals 1 damage to target opponent.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &COtjDesertDualBase::BeforeDamage, false, Characteristic::Negative);
	MkmSetTargetOpponent(pTargeting);
	// {T}: Add {X} or {Y}. (CDmuDualBase)
}

bool COtjDesertDualBase::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToTarget(this, pAction, 1);
	return false;
}


CBlbGiftSupport::CBlbGiftSupport(CCard* pCard, int nGift)
	: m_pCard(pCard)
	, m_nGift(nGift)
	, m_pSpell(NULL)
	, m_bPending(FALSE)
{
}

LPCTSTR CBlbGiftSupport::GetCastText() const
{
	switch (m_nGift)
	{
	case BLB_GIFT_CARD:			return _T("Gift a card (an opponent draws a card). Casts");
	case BLB_GIFT_FOOD:			return _T("Gift a Food (an opponent creates a Food token). Casts");
	case BLB_GIFT_TAPPED_FISH:	return _T("Gift a tapped Fish (an opponent creates a tapped 1/1 blue Fish creature token). Casts");
	case BLB_GIFT_TREASURE:		return _T("Gift a Treasure (an opponent creates a Treasure token). Casts");
	}
	return _T("Gift. Casts");
}

void CBlbGiftSupport::SetGiftSpell(CSpell* pSpell)
{
	m_pSpell = pSpell;
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityText(GetCastText());
}

BOOL CBlbGiftSupport::IsGift(CAbilityAction* pAction) const
{
	return m_pSpell && pAction->GetAbility() == m_pSpell;
}

CSpell* CBlbGiftSupport::AddPermanentGiftSpell(LPCTSTR strCost, AbilityType abilityType)
{
	// The main spell forgets the gift; the gift spell remembers it until the permanent enters (as Blitz in SNC)
	m_pCard->GetSpells().GetAt(0)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlbGiftSupport::OnNormalCast));

	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(m_pCard, abilityType, strCost));
	cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlbGiftSupport::OnGiftCast));
	m_pCard->AddSpell(cpSpell.GetPointer());
	SetGiftSpell(cpSpell.GetPointer());

	// When it enters, if the gift was promised, the opponent gets the gift
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBlbGiftSupport::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlbGiftSupport::OnGiveGift));
	m_pCard->AddAbility(cpAbility.GetPointer());

	return cpSpell.GetPointer();
}

bool CBlbGiftSupport::OnNormalCast(CAbilityAction* pAction)
{
	m_bPending = FALSE;
	return true;
}

bool CBlbGiftSupport::OnGiftCast(CAbilityAction* pAction)
{
	m_bPending = TRUE;
	return true;
}

bool CBlbGiftSupport::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return IsPromisedOnEnter(moveType) == TRUE;
}

bool CBlbGiftSupport::OnGiveGift(CAbilityAction* pAction)
{
	Give(pAction->GetController());
	return true;
}

void CBlbGiftSupport::Give(CPlayer* pController)
{
	CGame* pGame = m_pCard->GetGame();
	CPlayer* pOpponent = GetFirstOpponent(pGame, pController);
	if (!pOpponent)
		return;

	switch (m_nGift)
	{
	case BLB_GIFT_CARD:
		DrawCards(pGame, pOpponent, 1);
		break;

	case BLB_GIFT_FOOD:
		CreateFood(m_pCard, pOpponent, 1);
		break;

	case BLB_GIFT_TREASURE:
		CreateTreasure(pGame, pOpponent, 1);
		break;

	case BLB_GIFT_TAPPED_FISH:
		{
			CCountedCardContainer tokens;
			CTokenCreationModifier(pGame, FISH_B_TOKEN_NAME, FISH_B_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pOpponent);
			for (int i = 0; i < tokens.GetSize(); ++i)
				if (!tokens.GetAt(i)->GetOrientation()->IsTapped())
					CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
		}
		break;
	}

	// "Whenever you give a gift" (Jolly Gerbils)
	CSpecialEffectModifier giftEffect(m_pCard, BLB_GIFT_TRIGGER_ID);
	giftEffect.ApplyTo(m_pCard);
}


CBlbSeasonBase::CBlbSeasonBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost)
	: CCard(pGame, strCardName, CardType::Sorcery, nID)
	, m_strCost(strCost)
{
}

void CBlbSeasonBase::AddSeasonSpells()
{
	for (int c = 0; c <= 1; ++c)
		for (int b = 0; b <= 2; ++b)
			for (int a = 0; a <= 5; ++a)
			{
				int nPaws = a + 2 * b + 3 * c;
				if (nPaws == 0 || nPaws > 5)
					continue;

				SeasonSpell season;
				season.nTimes[0] = a;
				season.nTimes[1] = b;
				season.nTimes[2] = c;
				season.nTarget1 = season.nTarget2 = -1;

				CString strText(_T("Season: "));
				for (int nMode = 0; nMode < 3; ++nMode)
				{
					if (season.nTimes[nMode] == 0)
						continue;
					if (strText.GetLength() > 8)
						strText += _T(" + ");
					CString strMode;
					if (season.nTimes[nMode] > 1)
						strMode.Format(_T("%d x (%s)"), season.nTimes[nMode], GetModeText(nMode));
					else
						strMode = GetModeText(nMode);
					strText += strMode;

					if (ModeHasTargets(nMode))
					{
						if (season.nTarget1 < 0)
							season.nTarget1 = nMode;
						else
							season.nTarget2 = nMode;
					}
				}

				CSpell* pSpell = NULL;
				if (season.nTarget2 >= 0)
				{
					counted_ptr<CDoubleTargetSpell> cpSpell(
						::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, (LPCTSTR)m_strCost,
							NewModeComparer(season.nTarget1), FALSE,
							NewModeComparer(season.nTarget2), FALSE, _T("")));
					SetupModeTargeting(cpSpell->GetTargeting1(), season.nTarget1);
					cpSpell->GetTargeting1()->SetSubjectCount(1, season.nTimes[season.nTarget1]);
					SetupModeTargeting(cpSpell->GetTargeting2(), season.nTarget2);
					cpSpell->GetTargeting2()->SetSubjectCount(1, season.nTimes[season.nTarget2]);
					pSpell = cpSpell.GetPointer();
					AddSpell(pSpell);
				}
				else if (season.nTarget1 >= 0)
				{
					counted_ptr<CTargetSpell> cpSpell(
						::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, (LPCTSTR)m_strCost,
							NewModeComparer(season.nTarget1), FALSE));
					SetupModeTargeting(cpSpell->GetTargeting(), season.nTarget1);
					cpSpell->GetTargeting()->SetSubjectCount(1, season.nTimes[season.nTarget1]);
					pSpell = cpSpell.GetPointer();
					AddSpell(pSpell);
				}
				else
				{
					counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, (LPCTSTR)m_strCost));
					pSpell = cpSpell.GetPointer();
					AddSpell(pSpell);
				}

				pSpell->SetAbilityText(strText);
				pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlbSeasonBase::BeforeModes));
				if (!m_SeasonSpells.empty())
					pSpell->SetMainSpell(FALSE);
				season.pSpell = pSpell;
				m_SeasonSpells.push_back(season);
			}
}

bool CBlbSeasonBase::BeforeModes(CAbilityAction* pAction)
{
	for (size_t i = 0; i < m_SeasonSpells.size(); ++i)
		if (m_SeasonSpells[i].pSpell == pAction->GetAbility())
		{
			const SeasonSpell& season = m_SeasonSpells[i];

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
				pGroup1 = &pTargetAction->GetTargetGroup();

			for (int nMode = 0; nMode < 3; ++nMode)
			{
				if (season.nTimes[nMode] == 0)
					continue;
				if (nMode == season.nTarget1)
					ApplyMode(nMode, season.nTimes[nMode], *pGroup1, pAction);
				else if (nMode == season.nTarget2)
					ApplyMode(nMode, season.nTimes[nMode], *pGroup2, pAction);
				else
					ApplyMode(nMode, season.nTimes[nMode], empty, pAction);
			}
			break;
		}
	return false;
}


CBlbOffspringSupport::CBlbOffspringSupport(CCreatureCard* pCard, LPCTSTR strCost)
	: m_pCard(pCard)
	, m_Cost(strCost)
{
}

void CBlbOffspringSupport::AddOffspring()
{
	// The optional cost of the main spell (as kicker)
	m_pCard->GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Cost);

	// When this creature enters, if the offspring cost was paid, create a 1/1 token copy of it.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBlbOffspringSupport::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlbOffspringSupport::OnEnter));
	m_pCard->AddAbility(cpAbility.GetPointer());
}

BOOL CBlbOffspringSupport::WasPaid(MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return FALSE;
	return m_pCard->GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Cost) ? TRUE : FALSE;
}

bool CBlbOffspringSupport::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return WasPaid(moveType) == TRUE;
}

bool CBlbOffspringSupport::OnEnter(CAbilityAction* pAction)
{
	if (m_pCard->GetZoneId() != ZoneId::Battlefield)
		return true;

	// A 1/1 token copy (as Coiling Rebirth)
	CCountedCardContainer copies;
	CCardCopyModifier(m_pCard->GetGame(), m_pCard, NULL, NULL, &copies).ApplyTo(m_pCard);
	for (int i = 0; i < copies.GetSize(); ++i)
		SetBasePowerToughness(copies.GetAt(i), 1, 1, FALSE);
	return true;
}


bool CBlbValiantSupport::SetContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pByPlayer) const
{
	if (pCard != m_pCard || !pByPlayer || pByPlayer != m_pCard->GetController())
		return false;

	int nTurn = m_pCard->GetGame()->GetGameTurnNumber();
	if (m_nTurn == nTurn)
		return false;
	m_nTurn = nTurn;
	return true;
}


CBlbPunisherSupport::CBlbPunisherSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_NonlandFilter(_T("a nonland permanent"), _T("nonland permanents"), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
	, m_Selection(pCard->GetGame(), CSelectionSupport::SelectionCallback(this, &CBlbPunisherSupport::OnSelected))
{
}

void CBlbPunisherSupport::Punish(CPlayer* pPlayer, int nLife)
{
	if (!pPlayer)
		return;

	std::vector<SelectionEntry> entries;
	if (m_NonlandFilter.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Sacrifice a nonland permanent");
		entries.push_back(entry);
	}
	if (pPlayer->GetZoneById(ZoneId::Hand)->GetSize() > 0)
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Discard a card");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 3;
		entry.strText.Format(_T("Lose %d life"), nLife);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pPlayer, (DWORD)nLife);
}

void CBlbPunisherSupport::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CGame* pGame = m_pCard->GetGame();
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			ChooseAndMove(pGame, pSelectionPlayer, ZoneId::Battlefield, 1, 1, &m_NonlandFilter, ZoneId::Graveyard, MoveType::Sacrifice);
		else if (it->dwContext == 2)
			DiscardCards(pGame, pSelectionPlayer, 1);
		else
			LoseLife(m_pCard, pSelectionPlayer, (int)dwContext1);
	}
}


CDskLifeLandBase::CDskLifeLandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2)
	: CNonbasicLandCard(pGame, strCardName, nID)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CDskLifeLandBase::OnZoneChanged))
{
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// {T}: Add {A} or {B}.
	LPCTSTR manas[] = { strMana1, strMana2 };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, manas[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
}

void CDskLifeLandBase::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	// This land enters tapped unless a player has 13 or less life.
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip)->GetLife() <= Life(13))
			return;
	GetOrientation()->Tap();
}


CDskVergeBase::CDskVergeBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2,
	LPCTSTR strLands1, LPCTSTR strLands2)
	: CNonbasicLandCard(pGame, strCardName, nID)
	, m_strLands1(strLands1)
	, m_strLands2(strLands2)
{
	{
		// {T}: Add {A}.
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, strMana1));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {T}: Add {B}. Activate only if you control a <land> or a <land>.
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, strMana2));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), &CDskVergeBase::CanTapSecond);
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CDskVergeBase::CanTapSecond(BOOL bIncludeTricks)
{
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	return (CCardFilter::GetFilter(m_strLands1)->CountIncluded(pBattlefield->GetCardContainer()) +
		CCardFilter::GetFilter(m_strLands2)->CountIncluded(pBattlefield->GetCardContainer()) > 0) ? TRUE : FALSE;
}


CDskRoomBase::CDskRoomBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strLeftName, LPCTSTR strLeftCost,
	LPCTSTR strRightName, LPCTSTR strRightCost)
	: CInPlaySpellCard(pGame, strCardName, CardType::GlobalEnchantment, nID, strLeftCost, AbilityType::Enchantment)
	, m_nPendingDoor(-1)
{
	m_strDoorNames[0] = strLeftName;
	m_strDoorNames[1] = strRightName;
	m_pUnlockAbilities[0] = NULL;
	m_pUnlockAbilities[1] = NULL;

	// You may cast either half. That door unlocks on the battlefield. (the main spell is the left door)
	{
		CString strText;
		strText.Format(_T("%s. Casts"), strLeftName);
		GetSpells().GetAt(0)->SetAbilityText(strText);
		GetSpells().GetAt(0)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDskRoomBase::OnLeftCast));
	}
	{
		counted_ptr<CGenericSpell> cpSpell(
			::CreateObject<CGenericSpell>(this, AbilityType::Enchantment, strRightCost));
		cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
		CString strText;
		strText.Format(_T("%s. Casts"), strRightName);
		cpSpell->SetAbilityText(strText);
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDskRoomBase::OnRightCast));
		AddSpell(cpSpell.GetPointer());
	}

	// As a sorcery, you may pay the mana cost of a locked door to unlock it.
	for (int nDoor = 0; nDoor < 2; ++nDoor)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, nDoor == 0 ? strLeftCost : strRightCost));
		CString strText;
		strText.Format(_T("Unlock %s. Activates"), nDoor == 0 ? strLeftName : strRightName);
		cpAbility->SetAbilityText(strText);
		SetSorcerySpeed(cpAbility.GetPointer());
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDskRoomBase::BeforeUnlockDoor));
		AddPlayableIf(this, cpAbility.GetPointer(), nDoor == 0 ? &CDskRoomBase::CanUnlockLeft : &CDskRoomBase::CanUnlockRight);
		AddAbility(cpAbility.GetPointer());
		m_pUnlockAbilities[nDoor] = cpAbility.GetPointer();
	}

	// As the Room enters, the cast door unlocks and the statics of the locked doors end (without the stack)
	{
		counted_ptr<RoomEnterAbility> cpAbility(::CreateObject<RoomEnterAbility>(this));
		cpAbility->SetOptionalType(RoomEnterAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(RoomEnterAbility::ContextFunction(this, &CDskRoomBase::SetRoomEnterContext));
		cpAbility->SetBeforeResolveSelectionCallback(RoomEnterAbility::BeforeResolveSelectionCallback(this, &CDskRoomBase::BeforeRoomEnter));
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CDskRoomBase::IsUnlocked(int nDoor) const
{
	CDskRoomBase* pThis = const_cast<CDskRoomBase*>(this);
	const Counter* pCounter = pThis->GetCounterContainer()->GetCounter(nDoor == 0 ? DSK_LEFT_DOOR_COUNTER : DSK_RIGHT_DOOR_COUNTER);
	return pCounter && pCounter->GetCount() > 0;
}

int CDskRoomBase::CountUnlocked() const
{
	return (IsUnlocked(0) ? 1 : 0) + (IsUnlocked(1) ? 1 : 0);
}

void CDskRoomBase::Unlock(int nDoor, BOOL bTrigger) const
{
	CDskRoomBase* pThis = const_cast<CDskRoomBase*>(this);
	if (nDoor < 0 || nDoor > 1 || pThis->GetZoneId() != ZoneId::Battlefield || IsUnlocked(nDoor))
		return;

	CCardCounterModifier(nDoor == 0 ? DSK_LEFT_DOOR_COUNTER : DSK_RIGHT_DOOR_COUNTER, +1).ApplyTo(pThis);
	Update();
	if (bTrigger)
		FireUnlockTriggers(nDoor);
}

void CDskRoomBase::Lock(int nDoor) const
{
	CDskRoomBase* pThis = const_cast<CDskRoomBase*>(this);
	if (nDoor < 0 || nDoor > 1 || pThis->GetZoneId() != ZoneId::Battlefield || !IsUnlocked(nDoor))
		return;

	CCardCounterModifier(nDoor == 0 ? DSK_LEFT_DOOR_COUNTER : DSK_RIGHT_DOOR_COUNTER, -1).ApplyTo(pThis);
	Update();
}

void CDskRoomBase::FireUnlockTriggers(int nDoor) const
{
	CDskRoomBase* pThis = const_cast<CDskRoomBase*>(this);
	if (nDoor < 0 || nDoor > 1 || pThis->GetZoneId() != ZoneId::Battlefield)
		return;

	// "When you unlock this door"
	CSpecialEffectModifier pDoor(pThis, DSK_DOOR_UNLOCKED_TRIGGER_ID + nDoor);
	pDoor.ApplyTo(pThis);

	// "Whenever you fully unlock a Room"
	if (CountUnlocked() == 2)
	{
		CSpecialEffectModifier pRoom(pThis, DSK_ROOM_UNLOCKED_TRIGGER_ID);
		pRoom.ApplyTo(pThis);
	}
}

void CDskRoomBase::AddUnlockTrigger(int nDoor, CAbility::ResolutionStartedCallback callback, BOOL bOptional)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetTriggerIndex(DSK_DOOR_UNLOCKED_TRIGGER_ID + nDoor);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(callback);
	AddAbility(cpAbility.GetPointer());
}

CTargeting* CDskRoomBase::AddUnlockTargetTrigger(int nDoor, CAbility::ResolutionStartedCallback callback, Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetTriggerIndex(DSK_DOOR_UNLOCKED_TRIGGER_ID + nDoor);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(callback);
	AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

void CDskRoomBase::AddDoorStatic(int nDoor, CEnchantment* pEnchantment)
{
	m_Statics.push_back(std::make_pair(nDoor, pEnchantment));
}

bool CDskRoomBase::OnLeftCast(CAbilityAction* pAction)
{
	m_nPendingDoor = 0;
	return true;
}

bool CDskRoomBase::OnRightCast(CAbilityAction* pAction)
{
	m_nPendingDoor = 1;
	return true;
}

bool CDskRoomBase::SetRoomEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	// A Room that enters without being cast has both doors locked
	int nDoor = (moveType == MoveType::Cast) ? m_nPendingDoor : -1;
	m_nPendingDoor = -1;
	if (nDoor >= 0)
		Unlock(nDoor, FALSE);
	Update();
	triggerContext.nValue1 = (DWORD)(nDoor + 1);
	return nDoor >= 0;
}

bool CDskRoomBase::BeforeRoomEnter(RoomEnterAbility::TriggeredActionType* pAction)
{
	// The door unlocked as the Room entered: "when you unlock this door" triggers
	int nDoor = (int)pAction->GetTriggerContext().nValue1 - 1;
	if (nDoor >= 0)
		FireUnlockTriggers(nDoor);
	return true;
}

bool CDskRoomBase::BeforeUnlockDoor(CAbilityAction* pAction)
{
	for (int nDoor = 0; nDoor < 2; ++nDoor)
		if (m_pUnlockAbilities[nDoor] && m_pUnlockAbilities[nDoor] == pAction->GetAbility())
			Unlock(nDoor, TRUE);
	return true;
}

BOOL CDskRoomBase::CanUnlockLeft(BOOL bIncludeTricks)
{
	return GetZoneId() == ZoneId::Battlefield && !IsUnlocked(0);
}

BOOL CDskRoomBase::CanUnlockRight(BOOL bIncludeTricks)
{
	return GetZoneId() == ZoneId::Battlefield && !IsUnlocked(1);
}

void CDskRoomBase::Update() const
{
	if (GetZoneId() != ZoneId::Battlefield)
		return;

	for (size_t i = 0; i < m_Statics.size(); ++i)
	{
		if (IsUnlocked(m_Statics[i].first))
			m_Statics[i].second->StartEnchantment();
		else
			m_Statics[i].second->EndEnchantment();
	}
}


CDskManifestDreadSupport::CDskManifestDreadSupport(CCard* pSource)
	: m_pSource(pSource)
	, m_Selection(pSource->GetGame(), CSelectionSupport::SelectionCallback(this, &CDskManifestDreadSupport::OnDreadSelected))
{
}

void CDskManifestDreadSupport::ManifestDread(CPlayer* pPlayer, int nCounters, BOOL bAttach, int nTimes)
{
	if (!pPlayer || nTimes <= 0)
		return;

	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
	int nSize = pLibrary->GetSize();
	if (nSize <= 0)
		return;

	CCard* pTop = pLibrary->GetAt(nSize - 1);
	if (nSize == 1)
	{
		Finish(pTop, NULL, pPlayer, nCounters, bAttach);
		return;
	}

	// Look at the top two cards of your library. Put one onto the battlefield face down as a 2/2 creature and the other into
	// your graveyard.
	CCard* pSecond = pLibrary->GetAt(nSize - 2);
	CCard* cards[2] = { pTop, pSecond };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 2; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)cards[i];
		entry.cpAssociatedCard = cards[i];
		entry.strText.Format(_T("Manifest %s (the other card goes to the graveyard)"), (LPCTSTR)cards[i]->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, m_pSource, pPlayer, (DWORD)pTop, (DWORD)pSecond, (DWORD)nCounters, (DWORD)bAttach,
		(DWORD)(nTimes - 1));
}

void CDskManifestDreadSupport::OnDreadSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTop = (CCard*)dwContext1;
	CCard* pSecond = (CCard*)dwContext2;
	CCard* pChosen = NULL;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			pChosen = (CCard*)it->dwContext;
	if (!pChosen)
		pChosen = pTop;
	CCard* pOther = (pChosen == pTop) ? pSecond : pTop;
	if (pChosen->GetZoneId() != ZoneId::Library)
		return;

	Finish(pChosen, pOther, pSelectionPlayer, (int)dwContext3, (BOOL)dwContext4);

	// The next manifest dread ("manifest dread X times")
	if ((int)dwContext5 > 0)
		ManifestDread(pSelectionPlayer, (int)dwContext3, (BOOL)dwContext4, (int)dwContext5);
}

void CDskManifestDreadSupport::Finish(CCard* pChosen, CCard* pOther, CPlayer* pPlayer, int nCounters, BOOL bAttach)
{
	CCard* pManifested = CCloakSupport::Manifest(pChosen, pPlayer);

	if (pOther && pOther->GetZoneId() == ZoneId::Library)
		CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others).ApplyTo(pOther);

	// "Whenever you manifest dread" (Paranormal Analyst): fired on the card put into the graveyard
	if (pOther && pOther->GetZoneId() == ZoneId::Graveyard)
		CSpecialEffectModifier(pOther, DSK_MANIFEST_DREAD_TRIGGER_ID).ApplyTo(pOther);

	if (!pManifested || pManifested->GetZoneId() != ZoneId::Battlefield)
		return;

	// "then put N +1/+1 counters on that creature"
	if (nCounters > 0)
		AddPlusCounter(pManifested, nCounters);

	// "then attach this Equipment to that creature"
	if (bAttach && m_pSource->GetZoneId() == ZoneId::Battlefield)
		AttachEquipment(m_pSource, pManifested);
}


CDskDamageDestroyAuraBase::CDskDamageDestroyAuraBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost)
	: CChgPwrTghAttrEnchantCard(pGame, strCardName, nID, strCost, Power(+0), Life(+0))
{
	// When enchanted creature is dealt damage, destroy it. (the trigger is the Aura's)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::CreatureEventCallback, &CWhenDamageDealt::SetCreatureEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetToCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetToCardFilterHelper().GetCustomFilter().AddComparer(new EnchantedByComparer(this));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDskDamageDestroyAuraBase::SetDamagedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDskDamageDestroyAuraBase::BeforeDestroyEnchanted));
	cpAbility->AddAbilityTag(AbilityTag(ZoneId::Battlefield, ZoneId::Graveyard));
	AddAbility(cpAbility.GetPointer());
}

bool CDskDamageDestroyAuraBase::SetDamagedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CCreatureCard* pToCreature, Damage damage) const
{
	if (!pToCreature || pToCreature != GetEnchantedOn())
		return false;
	triggerContext.nValue1 = (DWORD)pToCreature;
	return true;
}

bool CDskDamageDestroyAuraBase::BeforeDestroyEnchanted(CAbilityAction* pAction)
{
	DestroyPermanent((CCard*)GetTriggerValue1(pAction), pAction->GetController());
	return true;
}


CDskDreadEquipmentBase::CDskDreadEquipmentBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost)
	: CLciEquipmentBase(pGame, strCardName, CardType::Null, nID, strCost)
	, m_Dread(this)
{
	// When this Equipment enters, manifest dread, then attach this Equipment to that creature.
	AddEnterTrigger(this, &CDskDreadEquipmentBase::BeforeDreadAttach);
}

bool CDskDreadEquipmentBase::BeforeDreadAttach(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController(), 0, TRUE);
	return true;
}


CDskEnchantmentCreatureSupport::CDskEnchantmentCreatureSupport(CCard* pCard, LPCTSTR strCreatureToken, UINT uCreatureTokenID)
	: m_pCard(pCard)
	, m_strCreatureToken(strCreatureToken)
	, m_uCreatureTokenID(uCreatureTokenID)
	, m_nImpending(0)
	, m_bImpendingPending(FALSE)
	, m_bEnduringReturn(FALSE)
	, m_bEnchantmentOnly(FALSE)
	, m_bWasCreature(FALSE)
	, m_cpAListener(VAR_NAME(m_cpAListener),
		CardMovementEventSource::Listener::EventCallback(this, &CDskEnchantmentCreatureSupport::OnZoneChanged))
{
	// Its own moves: it becomes a creature when it enters (as CDevotionGodSupport) and stops when it leaves
	pCard->GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

CDskEnchantmentCreatureSupport::~CDskEnchantmentCreatureSupport()
{
}

void CDskEnchantmentCreatureSupport::AddImpending(int nCounters, LPCTSTR strCost)
{
	m_nImpending = nCounters;

	// The main spell forgets the impending cost; the impending spell remembers it until the permanent enters (as Blitz)
	m_pCard->GetSpells().GetAt(0)->SetResolutionStartedCallback(
		CAbility::ResolutionStartedCallback(this, &CDskEnchantmentCreatureSupport::OnNormalCast));

	counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(m_pCard, AbilityType::Enchantment, strCost));
	cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpSpell->SetAbilityText(_T("Impending. Casts"));
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDskEnchantmentCreatureSupport::OnImpendingCast));
	m_pCard->AddSpell(cpSpell.GetPointer());

	// At the beginning of your end step, remove a time counter from it.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard, NodeId::EndStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDskEnchantmentCreatureSupport::SetEndStepContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDskEnchantmentCreatureSupport::BeforeRemoveTime));
	m_pCard->AddAbility(cpAbility.GetPointer());
}

void CDskEnchantmentCreatureSupport::AddEnduring()
{
	// When it dies, if it was a creature, return it to the battlefield under its owner's control. It's an enchantment.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDskEnchantmentCreatureSupport::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDskEnchantmentCreatureSupport::BeforeReturn));
	cpAbility->AddAbilityTag(AbilityTag(ZoneId::Graveyard, ZoneId::Battlefield));
	m_pCard->AddAbility(cpAbility.GetPointer());
}

void CDskEnchantmentCreatureSupport::Update() const
{
	if (m_pCard->GetZoneId() != ZoneId::Battlefield)
	{
		RemoveCreature();
		return;
	}

	BOOL bCreature = !m_bEnchantmentOnly && CountCounters(m_pCard, TIME_COUNTER) == 0;
	m_bWasCreature = bCreature;
	if (bCreature && !m_apAnimate.get() && !m_pCard->GetIsAlsoA())
	{
		m_apAnimate.reset(new CCardIsAlsoAModifier(m_strCreatureToken, m_uCreatureTokenID, m_pCard->GetController()));
		m_apAnimate->ApplyTo(m_pCard);
	}
	else if (!bCreature)
		RemoveCreature();
}

void CDskEnchantmentCreatureSupport::RemoveCreature() const
{
	if (!m_apAnimate.get())
		return;
	if (m_pCard->GetIsAlsoA())
		m_apAnimate->RemoveFrom(m_pCard);
	m_apAnimate.reset();
}

bool CDskEnchantmentCreatureSupport::OnNormalCast(CAbilityAction* pAction)
{
	m_bImpendingPending = FALSE;
	return true;
}

bool CDskEnchantmentCreatureSupport::OnImpendingCast(CAbilityAction* pAction)
{
	m_bImpendingPending = TRUE;
	return true;
}

bool CDskEnchantmentCreatureSupport::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_pCard->GetZoneId() == ZoneId::Battlefield && CountCounters(m_pCard, TIME_COUNTER) > 0;
}

bool CDskEnchantmentCreatureSupport::BeforeRemoveTime(CAbilityAction* pAction)
{
	if (m_pCard->GetZoneId() == ZoneId::Battlefield && CountCounters(m_pCard, TIME_COUNTER) > 0)
		CCardCounterModifier(TIME_COUNTER, -1).ApplyTo(m_pCard);
	Update();
	return true;
}

bool CDskEnchantmentCreatureSupport::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return m_bWasCreature != FALSE;
}

bool CDskEnchantmentCreatureSupport::BeforeReturn(CAbilityAction* pAction)
{
	if (m_pCard->GetZoneId() != ZoneId::Graveyard)
		return true;

	m_bEnduringReturn = TRUE;
	LciReturnFromGraveyard(m_pCard, m_pCard->GetOwner(), FALSE);
	m_bEnduringReturn = FALSE;
	return true;
}

void CDskEnchantmentCreatureSupport::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != m_pCard || !pFromZone || !pToZone)
		return;

	if (pToZone->GetZoneId() == ZoneId::Battlefield && pFromZone->GetZoneId() != ZoneId::Battlefield)
	{
		m_bEnchantmentOnly = m_bEnduringReturn;
		if (m_bImpendingPending)
		{
			m_bImpendingPending = FALSE;
			if (m_nImpending > 0)
				CCardCounterModifier(TIME_COUNTER, m_nImpending).ApplyTo(m_pCard);
		}
		Update();
	}
	else if (pFromZone->GetZoneId() == ZoneId::Battlefield && pToZone->GetZoneId() != ZoneId::Battlefield)
		RemoveCreature();
}

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CAmonkhetRacewayCard);
		DEFINE_CARD(CAvishkarRacewayCard);
		DEFINE_CARD(CMuragandaRacewayCard);
		DEFINE_CARD(CBleachboneVergeCard);
		DEFINE_CARD(CRiverpyreVergeCard);
		DEFINE_CARD(CSunbillowVergeCard);
		DEFINE_CARD(CWastewoodVergeCard);
		DEFINE_CARD(CWillowrushVergeCard);
		DEFINE_CARD(CCountryRoadsCard);
		DEFINE_CARD(CFoulRoadsCard);
		DEFINE_CARD(CReefRoadsCard);
		DEFINE_CARD(CRockyRoadsCard);
		DEFINE_CARD(CWildRoadsCard);
		DEFINE_CARD(CNightMarketCard);
		DEFINE_CARD(CChandraSparkHunterCard);
		DEFINE_CARD(CAetherSyphonCard);
		DEFINE_CARD(CAlacrianArmoryCard);
		DEFINE_CARD(CBroodheartEngineCard);
		DEFINE_CARD(CGrimBaubleCard);
		DEFINE_CARD(CGuidelightMatrixCard);
		DEFINE_CARD(CMonumenttoEnduranceCard);
		DEFINE_CARD(CPerilousSnareCard);
		DEFINE_CARD(CRacersScoreboardCard);
		DEFINE_CARD(CRiverchurnMonumentCard);
		DEFINE_CARD(CScrapCompactorCard);
		DEFINE_CARD(CStartingColumnCard);
		DEFINE_CARD(CDredgersInsightCard);
		DEFINE_CARD(CFloodtheEngineCard);
		DEFINE_CARD(CHourofVictoryCard);
		DEFINE_CARD(CKickoffCelebrationsCard);
		DEFINE_CARD(CLightwheelEnhancementsCard);
		DEFINE_CARD(CMomentumBreakerCard);
		DEFINE_CARD(COutpaceOblivionCard);
		DEFINE_CARD(CPointtheWayCard);
		DEFINE_CARD(CRoadsideAssistanceCard);
		DEFINE_CARD(CSilkenStrengthCard);
		DEFINE_CARD(CUnstoppablePlanCard);
		DEFINE_CARD(CAncientVendettaCard);
		DEFINE_CARD(CBackonTrackCard);
		DEFINE_CARD(CCollisionCourseCard);
		DEFINE_CARD(CExplosiveGetawayCard);
		DEFINE_CARD(CFullThrottleCard);
		DEFINE_CARD(CHaunttheNetworkCard);
		DEFINE_CARD(CHellishSideswipeCard);
		DEFINE_CARD(CIntimidationTacticsCard);
		DEFINE_CARD(CPlowThroughCard);
		DEFINE_CARD(CPushtheLimitCard);
		DEFINE_CARD(CQuagFeastCard);
		DEFINE_CARD(CRiskyShortcutCard);
		DEFINE_CARD(CRoadsideBlowoutCard);
		DEFINE_CARD(CSpectacularPileupCard);
		DEFINE_CARD(CStallOutCard);
		DEFINE_CARD(CStockUpCard);
		DEFINE_CARD(CTradetheHelmCard);
		DEFINE_CARD(CTuneUpCard);
		DEFINE_CARD(CVoyageHomeCard);
		DEFINE_CARD(CBestowGreatnessCard);
		DEFINE_CARD(CBounceOffCard);
		DEFINE_CARD(CBroadsideBarrageCard);
		DEFINE_CARD(CCrashandBurnCard);
		DEFINE_CARD(CDefendtheRiderCard);
		DEFINE_CARD(CFueltheFlamesCard);
		DEFINE_CARD(CGallantStrikeCard);
		DEFINE_CARD(CLightshieldParryCard);
		DEFINE_CARD(CLocustSprayCard);
		DEFINE_CARD(CMaximumOverdriveCard);
		DEFINE_CARD(CPedaltotheMetalCard);
		DEFINE_CARD(CRidesEndCard);
		DEFINE_CARD(CRoadRageCard);
		DEFINE_CARD(CRunOverCard);
		DEFINE_CARD(CSkycrashCard);
		DEFINE_CARD(CSpectralInterferenceCard);
		DEFINE_CARD(CSpinOutCard);
		DEFINE_CARD(CSyphonFuelCard);
		DEFINE_CARD(CTripUpCard);
		DEFINE_CARD(CAirResponseUnitCard);
		DEFINE_CARD(CApocalypseRunnerCard);
		DEFINE_CARD(CBoommobileCard);
		DEFINE_CARD(CBoostedSloopCard);
		DEFINE_CARD(CBroadcastRamblerCard);
		DEFINE_CARD(CBurnerRocketCard);
		DEFINE_CARD(CCarrionCruiserCard);
		DEFINE_CARD(CClamorousIroncladCard);
		DEFINE_CARD(CCloudspireSkycycleCard);
		DEFINE_CARD(CCryptcallerChariotCard);
		DEFINE_CARD(CDebrisBeetleCard);
		DEFINE_CARD(CDemonicJunkerCard);
		DEFINE_CARD(CDetentionChariotCard);
		DEFINE_CARD(CEarthrumblerCard);
		DEFINE_CARD(CGastalThrillrollerCard);
		DEFINE_CARD(CGuidelightPathmakerCard);
		DEFINE_CARD(CHauntedHellrideCard);
		DEFINE_CARD(CHulldrifterCard);
		DEFINE_CARD(CMarshalsPathcruiserCard);
		DEFINE_CARD(CMidnightManglerCard);
		DEFINE_CARD(CRangersAetherhiveCard);
		DEFINE_CARD(CRangersRefuelerCard);
		DEFINE_CARD(CRipclawWranglerCard);
		DEFINE_CARD(CRocketeerBoostbuggyCard);
		DEFINE_CARD(CSalvationEngineCard);
		DEFINE_CARD(CSkyboxFerryCard);
		DEFINE_CARD(CSpireMechcycleCard);
		DEFINE_CARD(CSpotcycleScouterCard);
		DEFINE_CARD(CThopterFabricatorCard);
		DEFINE_CARD(CThunderingBroodwagonCard);
		DEFINE_CARD(CThunderousVelocipedeCard);
		DEFINE_CARD(CValorsFlagshipCard);
		DEFINE_CARD(CVeloheartBikeCard);
		DEFINE_CARD(CVoyagerGlidecarCard);
		DEFINE_CARD(CBasriTomorrowsChampionCard);
		DEFINE_CARD(CBrightfieldGliderCard);
		DEFINE_CARD(CBrightfieldMustangCard);
		DEFINE_CARD(CBulwarkOxCard);
		DEFINE_CARD(CCanyonVaulterCard);
		DEFINE_CARD(CCloudspireCaptainCard);
		DEFINE_CARD(CDaringMechanicCard);
		DEFINE_CARD(CGloryheathLynxCard);
		DEFINE_CARD(CGuardianSunmareCard);
		DEFINE_CARD(CGuidelightSynergistCard);
		DEFINE_CARD(CInterfaceAceCard);
		DEFINE_CARD(CLeoninSurveyorCard);
		DEFINE_CARD(CLotusguardDiscipleCard);
		DEFINE_CARD(CNestingBotCard);
		DEFINE_CARD(CPrideoftheRoadCard);
		DEFINE_CARD(CSundialDawnTyrantCard);
		DEFINE_CARD(CSwiftwingAssailantCard);
		DEFINE_CARD(CUnswervingSlothCard);
		DEFINE_CARD(CVoyagerQuickwelderCard);
		DEFINE_CARD(CAfterburnerExpertCard);
		DEFINE_CARD(CAgonasaurRexCard);
		DEFINE_CARD(CAlacrianJaguarCard);
		DEFINE_CARD(CAutarchMammothCard);
		DEFINE_CARD(CBeastriderVanguardCard);
		DEFINE_CARD(CDistrictMascotCard);
		DEFINE_CARD(CElvishRefuelerCard);
		DEFINE_CARD(CFangDruidSummonerCard);
		DEFINE_CARD(CFangGuardianCard);
		DEFINE_CARD(CGreenbeltGuardianCard);
		DEFINE_CARD(CHazardoftheDunesCard);
		DEFINE_CARD(CJibbirikOmnivoreCard);
		DEFINE_CARD(CLoxodonSurveyorCard);
		DEFINE_CARD(CMigratingKetradonCard);
		DEFINE_CARD(CMoltTenderCard);
		DEFINE_CARD(COozePatrolCard);
		DEFINE_CARD(COviyaAutomechArtisanCard);
		DEFINE_CARD(CPotholeMoleCard);
		DEFINE_CARD(CRegalImperiosaurCard);
		DEFINE_CARD(CStampedingScurryfootCard);
		DEFINE_CARD(CTerrianWorldTyrantCard);
		DEFINE_CARD(CVenomsacLagacCard);
		DEFINE_CARD(CWebstrikeEliteCard);
		DEFINE_CARD(CAdrenalineJockeyCard);
		DEFINE_CARD(CBurnoutBashtronautCard);
		DEFINE_CARD(CDarettiRocketeerEngineerCard);
		DEFINE_CARD(CDraconauticsEngineerCard);
		DEFINE_CARD(CDracosaurAuxiliaryCard);
		DEFINE_CARD(CDynamiteDiverCard);
		DEFINE_CARD(CEndriderCatalyzerCard);
		DEFINE_CARD(CGastalBlockbusterCard);
		DEFINE_CARD(CGildedGhodaCard);
		DEFINE_CARD(CGoblinSurveyorCard);
		DEFINE_CARD(CGreasewrenchGoblinCard);
		DEFINE_CARD(CHazoretGodseekerCard);
		DEFINE_CARD(CHowlsquadHeavyCard);
		DEFINE_CARD(CMagmakinArtilleristCard);
		DEFINE_CARD(CMaraudingMakoCard);
		DEFINE_CARD(CPacesetterParagonCard);
		DEFINE_CARD(CProwcatcherSpecialistCard);
		DEFINE_CARD(CRecklessVelocitaurCard);
		DEFINE_CARD(CThunderheadGunnerCard);
		DEFINE_CARD(CTyroxSauridTyrantCard);
		DEFINE_CARD(CChitinGravestalkerCard);
		DEFINE_CARD(CDeathlessPilotCard);
		DEFINE_CARD(CEngineRatCard);
		DEFINE_CARD(CGasGuzzlerCard);
		DEFINE_CARD(CGastalRaiderCard);
		DEFINE_CARD(CGrimJavelineerCard);
		DEFINE_CARD(CKalakscionHungerTyrantCard);
		DEFINE_CARD(CMutantSurveyorCard);
		DEFINE_CARD(CPactdollTerrorCard);
		DEFINE_CARD(CRisenNecroregentCard);
		DEFINE_CARD(CShefetArchfiendCard);
		DEFINE_CARD(CStreakingOilgorgerCard);
		DEFINE_CARD(CTheSpeedDemonCard);
		DEFINE_CARD(CWickerfolkIndomitableCard);
		DEFINE_CARD(CWreckageWickerfolkCard);
		DEFINE_CARD(CWretchedDollCard);
		DEFINE_CARD(CCaelornaCoralTyrantCard);
		DEFINE_CARD(CDiversionUnitCard);
		DEFINE_CARD(CGlitchGhostSurveyorCard);
		DEFINE_CARD(CGuidelightOptimizerCard);
		DEFINE_CARD(CHowlersHeavyCard);
		DEFINE_CARD(CKeenBuccaneerCard);
		DEFINE_CARD(CMemoryGuardianCard);
		DEFINE_CARD(CMindspringMerfolkCard);
		DEFINE_CARD(CMuYanlingWindRiderCard);
		DEFINE_CARD(CNimbleThopteristCard);
		DEFINE_CARD(CSabotageStrategistCard);
		DEFINE_CARD(CScroungingSkyrayCard);
		DEFINE_CARD(CSkystreakEngineerCard);
		DEFINE_CARD(CSlickImitatorCard);
		DEFINE_CARD(CSpikeshellHarrierCard);
		DEFINE_CARD(CTransitMageCard);
		DEFINE_CARD(CVnwxtVerboseHostCard);
		DEFINE_CARD(CAatchikEmeraldRadianCard);
		DEFINE_CARD(CBoomScholarCard);
		DEFINE_CARD(CBrightglassGearhulkCard);
		DEFINE_CARD(CCaptainHowlerSeaScourgeCard);
		DEFINE_CARD(CCaradoraHeartofAlacriaCard);
		DEFINE_CARD(CCloudspireCoordinatorCard);
		DEFINE_CARD(CCoalstokeGearhulkCard);
		DEFINE_CARD(CEmbalmedAscendantCard);
		DEFINE_CARD(CFarFortuneEndBossCard);
		DEFINE_CARD(CFearlessSwashbucklerCard);
		DEFINE_CARD(CGastalThrillseekerCard);
		DEFINE_CARD(CKetramosetheNewDawnCard);
		DEFINE_CARD(CKolodinTriumphCasterCard);
		DEFINE_CARD(CLagorinSoulofAlacriaCard);
		DEFINE_CARD(CLootthePathfinderCard);
		DEFINE_CARD(CMendicantCoreGuidelightCard);
		DEFINE_CARD(COildeepGearhulkCard);
		DEFINE_CARD(CPyrewoodGearhulkCard);
		DEFINE_CARD(CRedshiftRocketeerChiefCard);
		DEFINE_CARD(CRiptideGearhulkCard);
		DEFINE_CARD(CSabSunenLuxaEmbodiedCard);
		DEFINE_CARD(CSamuttheDrivingForceCard);
		DEFINE_CARD(CSitaVarmaMaskedRacerCard);
		DEFINE_CARD(CSkyserpentSeekerCard);
		DEFINE_CARD(CVeteranBeastriderCard);
		DEFINE_CARD(CWinterCursedRiderCard);
		DEFINE_CARD(CZahurGlorysPastCard);
		DEFINE_CARD(CAetherjacketCard);
		DEFINE_CARD(CCameraLauncherCard);
		DEFINE_CARD(CPitAutomatonCard);
		DEFINE_CARD(CTicketTortoiseCard);
		DEFINE_CARD(CWalkingSarcophagusCard);
		DEFINE_CARD(CWreckRemoverCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): Raceways (Start your engines! and Max speed) and Roads
//
CDftRacewayBase::CDftRacewayBase(CGame* pGame, LPCTSTR strCardName, UINT nID)
	: CNonbasicLandCard(pGame, strCardName, nID)
	, m_Speed(this)
{
	// Start your engines! (CSpeedSupport)
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));
}

BOOL CDftRacewayBase::HasMaxSpeed(BOOL bIncludeTricks)
{
	return CSpeedSupport::HasMaxSpeed(GetController());
}

CDftRoadsBase::CDftRoadsBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana)
	: CNonbasicLandCard(pGame, strCardName, nID)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CDftRoadsBase::OnZoneChanged))
{
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// {T}: Add <mana>.
	AddTapManaAbility(this, strMana);

	// {1}<mana>, {T}, Sacrifice this land: Create a 1/1 colorless Pilot creature token with "This token saddles Mounts and crews
	// Vehicles as though its power were 2 greater." Activate only as a sorcery.
	CString strCost(_T("1"));
	strCost += strMana;
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this,
			(LPCTSTR)strCost,
			_T("Pilot (B)"), 55334,
			1));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	SetSorcerySpeed(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

void CDftRoadsBase::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	// This land enters tapped unless you control a Mount or Vehicle.
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	DftMountOrVehicleComparer comparer;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i) != this && comparer(pBattlefield->GetAt(i)))
			return;
	GetOrientation()->Tap();
}

//____________________________________________________________________________
//
CAmonkhetRacewayCard::CAmonkhetRacewayCard(CGame* pGame, UINT nID)
	: CDftRacewayBase(pGame, _T("Amonkhet Raceway"), nID)
{
	// Max speed - {T}: Target creature gains haste until end of turn.
	counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
			_T(""),
			Power(+0), Life(+0),
			CreatureKeyword::Haste, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable));
	cpAbility->AddTapCost();
	AddPlayableIf<CDftRacewayBase>(this, cpAbility.GetPointer(), &CDftRacewayBase::HasMaxSpeed);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CAvishkarRacewayCard::CAvishkarRacewayCard(CGame* pGame, UINT nID)
	: CDftRacewayBase(pGame, _T("Avishkar Raceway"), nID)
{
	// Max speed - {3}, {T}, Discard a card: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("3"), 1));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	AddPlayableIf<CDftRacewayBase>(this, cpAbility.GetPointer(), &CDftRacewayBase::HasMaxSpeed);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CMuragandaRacewayCard::CMuragandaRacewayCard(CGame* pGame, UINT nID)
	: CDftRacewayBase(pGame, _T("Muraganda Raceway"), nID)
{
	// Max speed - {T}: Add {C}{C}.
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("2")));
	cpAbility->AddTapCost();
	AddPlayableIf<CDftRacewayBase>(this, cpAbility.GetPointer(), &CDftRacewayBase::HasMaxSpeed);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBleachboneVergeCard::CBleachboneVergeCard(CGame* pGame, UINT nID)
	: CDskVergeBase(pGame, _T("Bleachbone Verge"), nID, BLACK_MANA_TEXT, WHITE_MANA_TEXT, _T("Plains"), _T("Swamps"))
{
}

//____________________________________________________________________________
//
CRiverpyreVergeCard::CRiverpyreVergeCard(CGame* pGame, UINT nID)
	: CDskVergeBase(pGame, _T("Riverpyre Verge"), nID, RED_MANA_TEXT, BLUE_MANA_TEXT, _T("Islands"), _T("Mountains"))
{
}

//____________________________________________________________________________
//
CSunbillowVergeCard::CSunbillowVergeCard(CGame* pGame, UINT nID)
	: CDskVergeBase(pGame, _T("Sunbillow Verge"), nID, WHITE_MANA_TEXT, RED_MANA_TEXT, _T("Mountains"), _T("Plains"))
{
}

//____________________________________________________________________________
//
CWastewoodVergeCard::CWastewoodVergeCard(CGame* pGame, UINT nID)
	: CDskVergeBase(pGame, _T("Wastewood Verge"), nID, GREEN_MANA_TEXT, BLACK_MANA_TEXT, _T("Swamps"), _T("Forests"))
{
}

//____________________________________________________________________________
//
CWillowrushVergeCard::CWillowrushVergeCard(CGame* pGame, UINT nID)
	: CDskVergeBase(pGame, _T("Willowrush Verge"), nID, BLUE_MANA_TEXT, GREEN_MANA_TEXT, _T("Forests"), _T("Islands"))
{
}

//____________________________________________________________________________
//
CCountryRoadsCard::CCountryRoadsCard(CGame* pGame, UINT nID)
	: CDftRoadsBase(pGame, _T("Country Roads"), nID, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CFoulRoadsCard::CFoulRoadsCard(CGame* pGame, UINT nID)
	: CDftRoadsBase(pGame, _T("Foul Roads"), nID, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CReefRoadsCard::CReefRoadsCard(CGame* pGame, UINT nID)
	: CDftRoadsBase(pGame, _T("Reef Roads"), nID, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CRockyRoadsCard::CRockyRoadsCard(CGame* pGame, UINT nID)
	: CDftRoadsBase(pGame, _T("Rocky Roads"), nID, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CWildRoadsCard::CWildRoadsCard(CGame* pGame, UINT nID)
	: CDftRoadsBase(pGame, _T("Wild Roads"), nID, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CNightMarketCard::CNightMarketCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Night Market"), nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CNightMarketCard::OnSelected))
	, m_nColor(-1)
{
	// This land enters tapped. As it enters, choose a color. (the color is chosen by a trigger as it enters, as Mirage Mesa)
	SetIntoPlayTapped();
	AddEnterTrigger(this, &CNightMarketCard::BeforeChoose);

	// {T}: Add one mana of the chosen color.
	LPCTSTR manas[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	BOOL (CNightMarketCard::*conditions[])(BOOL) = { &CNightMarketCard::IsWhite, &CNightMarketCard::IsBlue,
		&CNightMarketCard::IsBlack, &CNightMarketCard::IsRed, &CNightMarketCard::IsGreen };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, manas[i]));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), conditions[i]);
		AddAbility(cpAbility.GetPointer());
	}

	// Cycling {3}
	AddCycling(this, _T("3"));
}

bool CNightMarketCard::BeforeChoose(CAbilityAction* pAction)
{
	LPCTSTR texts[] = { _T("Choose white"), _T("Choose blue"), _T("Choose black"), _T("Choose red"), _T("Choose green") };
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

void CNightMarketCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_nColor = (int)it->dwContext;
}

//____________________________________________________________________________
//
CChandraSparkHunterCard::CChandraSparkHunterCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Chandra, Spark Hunter"), nID,
		_T("3") RED_MANA_TEXT, PlaneswalkerType::Chandra, 4)
	, m_LootSelection(pGame, CSelectionSupport::SelectionCallback(this, &CChandraSparkHunterCard::OnLootSelected))
{
	// At the beginning of combat on your turn, choose up to one target Vehicle you control. Until end of turn, it becomes an
	// artifact creature and gains haste.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new VehicleComparer);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChandraSparkHunterCard::BeforeAnimate));
		AddAbility(cpAbility.GetPointer());
	}

	// +2: You may sacrifice an artifact or discard a card. If you do, draw a card.
	AddLoyaltyAbility(this, +2, _T("+2: You may sacrifice an artifact or discard a card. If you do, draw a card."),
		&CChandraSparkHunterCard::BeforeLoot);

	// 0: Create a 3/2 colorless Vehicle artifact token with crew 1.
	{
		counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this,
				_T(""),
				_T("Vehicle (A)"), 55335,
				1));
		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), 0);
		cpAbility->SetAbilityText(_T("0: Create a 3/2 colorless Vehicle artifact token with crew 1."));
		AddAbility(cpAbility.GetPointer());
	}

	// -7: You get an emblem with "Whenever an artifact you control enters, this emblem deals 3 damage to any target."
	AddEmblemLoyaltyAbility(this, -7, _T("Chandra, Spark Hunter Emblem"), 61196,
		_T("-7: You get an emblem with \"Whenever an artifact you control enters, this emblem deals 3 damage to any target.\" Activates"));
}

bool CChandraSparkHunterCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pVehicle = pAction->GetAssociatedCard();
	if (!pVehicle || pVehicle->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCrewSupport* pCrew = CCrewSupport::Find(pVehicle);
	if (pCrew)
		pCrew->Animate(pAction->GetController());

	// The creature the Vehicle is also gains haste until end of turn
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pVehicle->GetIsAlsoA());
	if (pCreature)
		pCreature->GetCreatureKeyword()->AddHaste(TRUE);
	return false;
}

bool CChandraSparkHunterCard::BeforeLoot(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	BOOL bArtifacts = CCardFilter::GetFilter(_T("artifacts"))->CountIncluded(
		pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0;
	BOOL bCards = pController->GetZoneById(ZoneId::Hand)->GetSize() > 0;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't sacrifice or discard");
		entries.push_back(entry);
	}
	if (bArtifacts)
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Sacrifice an artifact and draw a card");
		entries.push_back(entry);
	}
	if (bCards)
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Discard a card and draw a card");
		entries.push_back(entry);
	}
	if (entries.size() > 1)
		m_LootSelection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CChandraSparkHunterCard::OnLootSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
		{
			if (MkmSacrificeArtifact(GetGame(), pSelectionPlayer))
				DrawCards(GetGame(), pSelectionPlayer, 1);
		}
		else if (it->dwContext == 2)
		{
			CZone* pHand = pSelectionPlayer->GetZoneById(ZoneId::Hand);
			int nBefore = pHand->GetSize();
			DiscardCards(GetGame(), pSelectionPlayer, 1);
			if (pHand->GetSize() < nBefore)
				DrawCards(GetGame(), pSelectionPlayer, 1);
		}
	}
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): Max speed in a static ability (the condition of the core on the speed of the controller, as Corrupted)
static void DftSetMaxSpeed(CEnchantment* pAbility)
{
	pAbility->SetConditionWork();
	pAbility->SetConditionCheckSpeed();
	pAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	pAbility->SetConditionValue(4);
}

// "Target Mount becomes saddled until end of turn" / "target Vehicle becomes an artifact creature until end of turn"
static void DftSaddleOrAnimate(CCard* pCard, CPlayer* pController)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	CSaddleSupport* pSaddle = CSaddleSupport::Find(pCard);
	if (pSaddle)
		pSaddle->Saddle(NULL);
	CCrewSupport* pCrew = CCrewSupport::Find(pCard);
	if (pCrew)
		pCrew->Animate(pController);
}

//____________________________________________________________________________
//
CAetherSyphonCard::CAetherSyphonCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Aether Syphon"), CardType::Artifact, nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Speed(this)
{
	// Start your engines!
	// {2}, {T}: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("2"), 1));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());

	// Max speed - Whenever you draw a card, each opponent mills two cards.
	AddDrawContextTrigger(this, &CAetherSyphonCard::SetDrawContext, &CAetherSyphonCard::BeforeMill);
}

bool CAetherSyphonCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	return CSpeedSupport::HasMaxSpeed(GetController()) ? true : false;
}

bool CAetherSyphonCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			Mill(GetGame()->GetPlayer(ip), 2);
	return true;
}

//____________________________________________________________________________
//
CAlacrianArmoryCard::CAlacrianArmoryCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Alacrian Armory"), CardType::Artifact, nID,
		_T("3") WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// Creatures you control get +0/+1 and have vigilance.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+0), Life(+1), CreatureKeyword::Vigilance));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of combat on your turn, choose up to one target Mount or Vehicle you control. Until end of turn, that
	// permanent becomes saddled if it's a Mount and becomes an artifact creature if it's a Vehicle.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new DftMountOrVehicleComparer);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAlacrianArmoryCard::BeforeSaddle));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAlacrianArmoryCard::BeforeSaddle(CAbilityAction* pAction)
{
	DftSaddleOrAnimate(pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CBroodheartEngineCard::CBroodheartEngineCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Broodheart Engine"), CardType::Artifact, nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Artifact)
{
	// At the beginning of your upkeep, surveil 1.
	AddStepTrigger<CBroodheartEngineCard>(this, NodeId::UpkeepStep, false, NULL, &CBroodheartEngineCard::BeforeSurveil);

	// {2}{B}{G}, {T}, Sacrifice this artifact: Return target creature or Vehicle card from your graveyard to the battlefield.
	// Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this,
			_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT,
			new OrCardComparer(new AnyCreatureComparer, new VehicleComparer),
			ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	SetSorcerySpeed(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CBroodheartEngineCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGrimBaubleCard::CGrimBaubleCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Grim Bauble"), CardType::Artifact, nID,
		BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// When this artifact enters, target creature an opponent controls gets -2/-2 until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGrimBaubleCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// {2}{B}, {T}, Sacrifice this artifact: Surveil 2.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Surveil 2. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrimBaubleCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CGrimBaubleCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -2, -2);
	return false;
}

bool CGrimBaubleCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGuidelightMatrixCard::CGuidelightMatrixCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Guidelight Matrix"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// When this artifact enters, draw a card.
	AddEnterTrigger(this, &CGuidelightMatrixCard::BeforeDraw);

	// {2}, {T}: Target Mount you control becomes saddled until end of turn. Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new DftMountComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		SetSorcerySpeed(cpAbility.GetPointer());
		cpAbility->SetAbilityText(_T("Target Mount you control becomes saddled until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGuidelightMatrixCard::BeforeSaddle));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, {T}: Target Vehicle you control becomes an artifact creature until end of turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new VehicleComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetAbilityText(_T("Target Vehicle you control becomes an artifact creature until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGuidelightMatrixCard::BeforeAnimate));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGuidelightMatrixCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CGuidelightMatrixCard::BeforeSaddle(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	CSaddleSupport* pSaddle = pCard ? CSaddleSupport::Find(pCard) : NULL;
	if (pSaddle && pCard->GetZoneId() == ZoneId::Battlefield)
		pSaddle->Saddle(NULL);
	return false;
}

bool CGuidelightMatrixCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	CCrewSupport* pCrew = pCard ? CCrewSupport::Find(pCard) : NULL;
	if (pCrew && pCard->GetZoneId() == ZoneId::Battlefield)
		pCrew->Animate(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CMonumenttoEnduranceCard::CMonumenttoEnduranceCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Monument to Endurance"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMonumenttoEnduranceCard::OnModeSelected))
	, m_nModesTurn(-1)
	, m_nModes(0)
{
	// Whenever you discard a card, choose one that hasn't been chosen this turn - Draw a card. / Create a Treasure token. / Each
	// opponent loses 3 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMonumenttoEnduranceCard::SetDiscardContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMonumenttoEnduranceCard::BeforeChoose));
	AddAbility(cpAbility.GetPointer());
}

int CMonumenttoEnduranceCard::GetChosenModes() const
{
	return m_nModesTurn == GetGame()->GetGameTurnNumber() ? (int)m_nModes : 0;
}

bool CMonumenttoEnduranceCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
	CCard* pCard, CPlayer* pByPlayer) const
{
	return pPlayer == GetController() && GetChosenModes() != 7;
}

bool CMonumenttoEnduranceCard::BeforeChoose(CAbilityAction* pAction)
{
	int nChosen = GetChosenModes();
	LPCTSTR texts[] = { _T("Draw a card"), _T("Create a Treasure token"), _T("Each opponent loses 3 life") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		if (nChosen & (1 << i))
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

void CMonumenttoEnduranceCard::OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		int nMode = (int)it->dwContext;
		int nChosen = GetChosenModes();
		m_nModesTurn = GetGame()->GetGameTurnNumber();
		m_nModes = nChosen | (1 << nMode);
		if (nMode == 0)
			DrawCards(GetGame(), pSelectionPlayer, 1);
		else if (nMode == 1)
			CreateTreasure(GetGame(), pSelectionPlayer, 1);
		else
			EachOpponentLosesLife(this, pSelectionPlayer, 3);
	}
}

//____________________________________________________________________________
//
CPerilousSnareCard::CPerilousSnareCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Perilous Snare"), CardType::Artifact, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Speed(this)
{
	// Start your engines!
	// When this artifact enters, exile target nonland permanent an opponent controls until this artifact leaves the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CPerilousSnareCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CPerilousSnareCard::BeforeReturn);

	// Max speed - {T}: Put a +1/+1 counter on target creature or Vehicle you control. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			new OrCardComparer(new AnyCreatureComparer, new VehicleComparer), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on target creature or Vehicle you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPerilousSnareCard::BeforeCounter));
	AddPlayableIf(this, cpAbility.GetPointer(), &CPerilousSnareCard::HasMaxSpeed);
	AddAbility(cpAbility.GetPointer());
}

bool CPerilousSnareCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CPerilousSnareCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

bool CPerilousSnareCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

BOOL CPerilousSnareCard::HasMaxSpeed(BOOL bIncludeTricks)
{
	return CSpeedSupport::HasMaxSpeed(GetController());
}

//____________________________________________________________________________
//
CRacersScoreboardCard::CRacersScoreboardCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Racers' Scoreboard"), CardType::Artifact, nID,
		_T("4"), AbilityType::Artifact)
	, m_Speed(this)
{
	// Start your engines!
	// When this artifact enters, draw two cards, then discard a card.
	AddEnterTrigger(this, &CRacersScoreboardCard::BeforeLoot);

	// Max speed - Spells you cast cost {1} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
			_T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	DftSetMaxSpeed(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CRacersScoreboardCard::BeforeLoot(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRiverchurnMonumentCard::CRiverchurnMonumentCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Riverchurn Monument"), CardType::Artifact, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Exhaust(this)
{
	// {1}, {T}: Any number of target players each mill two cards.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), new FalseCardComparer, TRUE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetSubjectCount(1, 8);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(_T("Any number of target players each mill two cards. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRiverchurnMonumentCard::BeforeMillTwo));
		AddAbility(cpAbility.GetPointer());
	}

	// Exhaust - {2}{U}{U}, {T}: Any number of target players each mill cards equal to the number of cards in their graveyard.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, new FalseCardComparer, TRUE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetSubjectCount(1, 8);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(_T("Exhaust - Any number of target players each mill cards equal to the number of cards in their graveyard. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRiverchurnMonumentCard::BeforeMillGraveyard));
		m_Exhaust.SetExhaustAbility(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRiverchurnMonumentCard::BeforeMillTwo(CAbilityAction* pAction)
{
	CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
	if (!pTargetAction)
		return false;
	for (CSubjectGroup::PlayerSubjectIterator it = pTargetAction->GetTargetGroup().PlayerSubjectBegin();
		it != pTargetAction->GetTargetGroup().PlayerSubjectEnd(); ++it)
		Mill(const_cast<CPlayer*>(*it), 2);
	return false;
}

bool CRiverchurnMonumentCard::BeforeMillGraveyard(CAbilityAction* pAction)
{
	CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
	if (!pTargetAction)
		return false;
	for (CSubjectGroup::PlayerSubjectIterator it = pTargetAction->GetTargetGroup().PlayerSubjectBegin();
		it != pTargetAction->GetTargetGroup().PlayerSubjectEnd(); ++it)
	{
		CPlayer* pPlayer = const_cast<CPlayer*>(*it);
		Mill(pPlayer, pPlayer->GetZoneById(ZoneId::Graveyard)->GetSize());
	}
	return false;
}

//____________________________________________________________________________
//
CScrapCompactorCard::CScrapCompactorCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Scrap Compactor"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
{
	// {3}, {T}, Sacrifice this artifact: It deals 3 damage to target creature.
	{
		counted_ptr<CActivatedAbility<CTargetChgLifeSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetChgLifeSpell>>(this,
				_T("3"),
				new AnyCreatureComparer, FALSE,
				Life(-3), PreventableType::Preventable));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->SetDamageType(DamageType::AbilityDamage | DamageType::NonCombatDamage);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		AddAbility(cpAbility.GetPointer());
	}

	// {6}, {T}, Sacrifice this artifact: Destroy target creature or Vehicle.
	{
		counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this, _T("6"),
				new OrCardComparer(new AnyCreatureComparer, new VehicleComparer),
				ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CStartingColumnCard::CStartingColumnCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Starting Column"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_Speed(this)
{
	// Start your engines!
	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// Max speed - {T}, Sacrifice this artifact: Draw two cards, then discard a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Draw two cards, then discard a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStartingColumnCard::BeforeLoot));
	AddPlayableIf(this, cpAbility.GetPointer(), &CStartingColumnCard::HasMaxSpeed);
	AddAbility(cpAbility.GetPointer());
}

bool CStartingColumnCard::BeforeLoot(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

BOOL CStartingColumnCard::HasMaxSpeed(BOOL bIncludeTricks)
{
	return CSpeedSupport::HasMaxSpeed(GetController());
}

//____________________________________________________________________________
//
CDredgersInsightCard::CDredgersInsightCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dredger's Insight"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDredgersInsightCard::OnCardSelected))
{
	// Whenever one or more artifact and/or creature cards leave your graveyard, you gain 1 life. (it triggers for each card)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Graveyard, ZoneId::_AllZones, FALSE, TRUE, FALSE));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDredgersInsightCard::SetLeaveContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDredgersInsightCard::BeforeGain));
		AddAbility(cpAbility.GetPointer());
	}

	// When this enchantment enters, mill four cards. You may put an artifact, creature, or land card from among the milled cards
	// into your hand.
	AddEnterTrigger(this, &CDredgersInsightCard::BeforeMill);
}

bool CDredgersInsightCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetZoneId() != ZoneId::Battlefield || !pCard || !pFromZone || !pToZone)
		return false;
	if (pFromZone->GetZoneId() != ZoneId::Graveyard || pToZone->GetZoneId() == ZoneId::Graveyard)
		return false;
	if (pCard->GetOwner() != GetController() || pCard->GetCardType().IsToken())
		return false;
	return pCard->GetCardType().IsArtifact() || pCard->GetCardType().IsCreature();
}

bool CDredgersInsightCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

bool CDredgersInsightCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);

	// The cards milled
	std::vector<CCard*> milled;
	for (int i = 0; i < 4 && pLibrary->GetSize() > 0; ++i)
	{
		CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
		CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Graveyard)
			milled.push_back(pCard);
	}

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't put a card into your hand");
		entries.push_back(entry);
	}
	for (size_t i = 0; i < milled.size(); ++i)
	{
		CCard* pCard = milled[i];
		if (!pCard->GetCardType().IsArtifact() && !pCard->GetCardType().IsCreature() && !pCard->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.size() > 1)
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CDredgersInsightCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext == 0)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CFloodtheEngineCard::CFloodtheEngineCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Flood the Engine"), nID,
		_T("2") BLUE_MANA_TEXT, Power(+0), Life(+0))
{
	// Enchant creature or Vehicle (only creatures, as Aerial Modification: an uncrewed Vehicle isn't a creature)
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// Enchanted permanent loses all abilities (not implemented) and doesn't untap during its controller's untap step.
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);

	// When this Aura enters, tap enchanted permanent.
	AddEnterTrigger(this, &CFloodtheEngineCard::BeforeTap);
}

bool CFloodtheEngineCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = GetEnchantedOn();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		pCard->GetOrientation()->Tap();
	return true;
}

//____________________________________________________________________________
//
CHourofVictoryCard::CHourofVictoryCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Hour of Victory"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Speed(this)
{
	// Start your engines!
	// When this enchantment enters, create a 2/2 black Zombie creature token.
	AddEnterTrigger(this, &CHourofVictoryCard::BeforeZombie);

	// Max speed - {1}{B}, Sacrifice this enchantment: Search your library for a card, put it into your hand, then shuffle.
	// Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
	cpAbility->AddSacrificeCost();
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetAbilityText(_T("Search your library for a card, put it into your hand, then shuffle. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHourofVictoryCard::BeforeSearch));
	AddPlayableIf(this, cpAbility.GetPointer(), &CHourofVictoryCard::HasMaxSpeed);
	AddAbility(cpAbility.GetPointer());
}

bool CHourofVictoryCard::BeforeZombie(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ZOMBIE_P_TOKEN_NAME, ZOMBIE_P_TOKEN_ID, 1);
	return true;
}

bool CHourofVictoryCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

BOOL CHourofVictoryCard::HasMaxSpeed(BOOL bIncludeTricks)
{
	return CSpeedSupport::HasMaxSpeed(GetController());
}

//____________________________________________________________________________
//
CKickoffCelebrationsCard::CKickoffCelebrationsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Kickoff Celebrations"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Speed(this)
{
	// Start your engines!
	// When this enchantment enters, you may discard a card. If you do, draw two cards.
	AddEnterTrigger(this, &CKickoffCelebrationsCard::BeforeDiscard);

	// Max speed - Sacrifice this enchantment: Creatures and Vehicles you control gain haste until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Creatures and Vehicles you control gain haste until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKickoffCelebrationsCard::BeforeHaste));
	AddPlayableIf(this, cpAbility.GetPointer(), &CKickoffCelebrationsCard::HasMaxSpeed);
	AddAbility(cpAbility.GetPointer());
}

bool CKickoffCelebrationsCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() < nBefore)
		DrawCards(GetGame(), pController, 2);
	return true;
}

bool CKickoffCelebrationsCard::BeforeHaste(CAbilityAction* pAction)
{
	// (the Vehicles that are creatures now, crewed or animated: their creature is the one on the battlefield)
	PumpCreatures(GetGame(), pAction->GetController(), 0, 0, CreatureKeyword::Haste);
	return true;
}

BOOL CKickoffCelebrationsCard::HasMaxSpeed(BOOL bIncludeTricks)
{
	return CSpeedSupport::HasMaxSpeed(GetController());
}

//____________________________________________________________________________
//
CLightwheelEnhancementsCard::CLightwheelEnhancementsCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Lightwheel Enhancements"), nID,
		WHITE_MANA_TEXT, Power(+1), Life(+1), CreatureKeyword::Vigilance)
	, m_Speed(this)
{
	// Enchant creature or Vehicle (only creatures, as Aerial Modification). Start your engines!
	// Enchanted permanent gets +1/+1 and has vigilance.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// Max speed - You may cast this card from your graveyard. (a second Aura spell cast only from the graveyard, as Escape)
	counted_ptr<CChgPwrTghAttrEnchant> cpSpell(
		::CreateObject<CChgPwrTghAttrEnchant>(this, WHITE_MANA_TEXT, Power(+1), Life(+1), CreatureKeyword::Vigilance));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetGraveyardOnly();
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetAbilityText(_T("Max speed - Cast from your graveyard. Casts"));
	AddPlayableIf(this, cpSpell.GetPointer(), &CLightwheelEnhancementsCard::HasMaxSpeed);
	AddSpell(cpSpell.GetPointer());
}

BOOL CLightwheelEnhancementsCard::HasMaxSpeed(BOOL bIncludeTricks)
{
	return CSpeedSupport::HasMaxSpeed(GetController());
}

//____________________________________________________________________________
//
CMomentumBreakerCard::CMomentumBreakerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Momentum Breaker"), CardType::GlobalEnchantment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Speed(this)
{
	m_CreatureOrVehicleFilter.AddComparer(new OrCardComparer(new AnyCreatureComparer, new VehicleComparer));

	// Start your engines!
	// When this enchantment enters, each opponent sacrifices a creature or Vehicle of their choice. Each opponent who can't
	// discards a card.
	AddEnterTrigger(this, &CMomentumBreakerCard::BeforeSacrifice);

	// {2}, Sacrifice this enchantment: You gain life equal to your speed.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("You gain life equal to your speed. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMomentumBreakerCard::BeforeGain));
	AddAbility(cpAbility.GetPointer());
}

bool CMomentumBreakerCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;
		if (m_CreatureOrVehicleFilter.CountIncluded(pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
			ChooseAndMove(GetGame(), pOpponent, ZoneId::Battlefield, 1, 1, &m_CreatureOrVehicleFilter, ZoneId::Graveyard,
				MoveType::Sacrifice);
		else
			DiscardCards(GetGame(), pOpponent, 1);
	}
	return true;
}

bool CMomentumBreakerCard::BeforeGain(CAbilityAction* pAction)
{
	int nSpeed = CSpeedSupport::GetSpeed(pAction->GetController());
	if (nSpeed > 0)
		GainLife(this, pAction->GetController(), nSpeed);
	return true;
}

//____________________________________________________________________________
//
COutpaceOblivionCard::COutpaceOblivionCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Outpace Oblivion"), CardType::GlobalEnchantment, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Speed(this)
{
	// Start your engines!
	// When this enchantment enters, it deals 5 damage to up to one target creature or planeswalker.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &COutpaceOblivionCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false));
	pTargeting->SetSubjectCount(0, 1);

	// {2}, Sacrifice this enchantment: It deals 2 damage to each player who doesn't have max speed.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("It deals 2 damage to each player who doesn't have max speed. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COutpaceOblivionCard::BeforeDamagePlayers));
	AddAbility(cpAbility.GetPointer());
}

bool COutpaceOblivionCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreatureOrPlaneswalker(this, pCard, 5);
	return false;
}

bool COutpaceOblivionCard::BeforeDamagePlayers(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (!CSpeedSupport::HasMaxSpeed(pPlayer))
			DealDamageToPlayer(this, pPlayer, 2);
	}
	return true;
}

//____________________________________________________________________________
//
CPointtheWayCard::CPointtheWayCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Point the Way"), CardType::GlobalEnchantment, nID,
		GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Speed(this)
{
	// Start your engines!
	// {3}{G}, Sacrifice this enchantment: Search your library for up to X basic land cards, where X is your speed. Put those cards
	// onto the battlefield tapped, then shuffle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") GREEN_MANA_TEXT));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Search your library for up to X basic land cards, where X is your speed, and put them onto the battlefield tapped. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPointtheWayCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CPointtheWayCard::BeforeSearch(CAbilityAction* pAction)
{
	int nSpeed = CSpeedSupport::GetSpeed(pAction->GetController());
	if (nSpeed > 0)
		SearchToBattlefield(GetGame(), pAction->GetController(), nSpeed, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

//____________________________________________________________________________
//
CRoadsideAssistanceCard::CRoadsideAssistanceCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Roadside Assistance"), nID,
		_T("2") WHITE_MANA_TEXT, Power(+1), Life(+1))
{
	// Enchant creature or Vehicle (only creatures, as Aerial Modification)
	// Enchanted permanent gets +1/+1 and has lifelink.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);

	// When this Aura enters, create a 1/1 colorless Pilot creature token with "This token saddles Mounts and crews Vehicles as
	// though its power were 2 greater."
	AddEnterTrigger(this, &CRoadsideAssistanceCard::BeforePilot);
}

bool CRoadsideAssistanceCard::BeforePilot(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Pilot (B)"), 55334, 1);
	return true;
}

//____________________________________________________________________________
//
CSilkenStrengthCard::CSilkenStrengthCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Silken Strength"), nID,
		_T("1") GREEN_MANA_TEXT, Power(+1), Life(+2), CreatureKeyword::Reach)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Enchant creature or Vehicle (only creatures, as Aerial Modification)
	// Enchanted permanent gets +1/+2 and has reach.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// When this Aura enters, untap enchanted permanent.
	AddEnterTrigger(this, &CSilkenStrengthCard::BeforeUntap);
}

bool CSilkenStrengthCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pCard = GetEnchantedOn();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		pCard->GetOrientation()->Untap();
	return true;
}

//____________________________________________________________________________
//
CUnstoppablePlanCard::CUnstoppablePlanCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Unstoppable Plan"), CardType::GlobalEnchantment, nID,
		_T("2") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of your end step, untap all nonland permanents you control.
	AddStepTrigger<CUnstoppablePlanCard>(this, NodeId::EndStep, false, NULL, &CUnstoppablePlanCard::BeforeUntap);
}

bool CUnstoppablePlanCard::BeforeUntap(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsLand() && pCard->GetOrientation()->IsTapped())
			pCard->GetOrientation()->Untap();
	}
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): "creature or Vehicle"
static CardComparer* NewDftCreatureOrVehicleComparer()
{
	return new OrCardComparer(new AnyCreatureComparer, new VehicleComparer);
}

// "Target creature or planeswalker" (the callback deals the damage with DealDamageToCreatureOrPlaneswalker)
static void SetDftCreatureOrPlaneswalkerTarget(CTargeting* pTargeting)
{
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false));
}

// "Create a 1/1 colorless Pilot creature token with 'This token saddles Mounts and crews Vehicles as though its power were 2
// greater.'"
static void CreateDftPilot(CGame* pGame, CPlayer* pPlayer)
{
	CreateTokens(pGame, pPlayer, _T("Pilot (B)"), 55334, 1);
}

//____________________________________________________________________________
//
CAncientVendettaCard::CAncientVendettaCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ancient Vendetta"), CardType::Sorcery, nID)
	, m_Filter(_T("a card"), _T("cards"), new TrueCardComparer)
{
	// Choose a card name. Search target opponent's graveyard, hand, and library for up to four cards with that name and exile them.
	// Then that player shuffles. (as Slaughter Games)
	counted_ptr<CTargetPlayerDiscardCardNameSpell> cpSpell(
		::CreateObject<CTargetPlayerDiscardCardNameSpell>(this, AbilityType::Sorcery,
			_T("3") BLACK_MANA_TEXT,
			ZoneId::Exile, TRUE,
			&m_Filter,
			TRUE));

	cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CBackonTrackCard::CBackonTrackCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Back on Track"), CardType::Sorcery, nID)
{
	// Return target creature or Vehicle card from your graveyard to the battlefield. Create a 1/1 colorless Pilot creature token
	// with "This token saddles Mounts and crews Vehicles as though its power were 2 greater."
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			_T("4") BLACK_MANA_TEXT,
			NewDftCreatureOrVehicleComparer(),
			ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));

	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBackonTrackCard::BeforePilot));
	AddSpell(cpSpell.GetPointer());
}

bool CBackonTrackCard::BeforePilot(CAbilityAction* pAction)
{
	CreateDftPilot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCollisionCourseCard::CCollisionCourseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Collision Course"), CardType::Sorcery, nID)
{
	// Choose one -
	// - Collision Course deals X damage to target creature, where X is the number of permanents you control that are creatures
	//   and/or Vehicles.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("1") WHITE_MANA_TEXT, Characteristic::Negative, &CCollisionCourseCard::BeforeDamage);
	pSpell->SetAbilityText(_T("Deal X damage to target creature, where X is the number of creatures and Vehicles you control. Casts"));

	// - Destroy target artifact.
	CTargetMoveCardSpell* pDestroy = AddMoveSorcery(this, _T("1") WHITE_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false),
		ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetMainSpell(FALSE);
	pDestroy->SetAbilityText(_T("Destroy target artifact. Casts"));
}

bool CCollisionCourseCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;
	OrCardComparer comparer(new AnyCreatureComparer, new VehicleComparer);
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	int nCount = 0;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (comparer(pBattlefield->GetAt(i)))
			++nCount;
	DealDamageToCreature(this, pTarget, nCount);
	return false;
}

//____________________________________________________________________________
//
CExplosiveGetawayCard::CExplosiveGetawayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Explosive Getaway"), CardType::Sorcery, nID)
{
	// Exile up to one target artifact or creature. Return it to the battlefield under its owner's control at the beginning of the
	// next end step. Explosive Getaway deals 4 damage to each creature.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("3") RED_MANA_TEXT WHITE_MANA_TEXT, Characteristic::Positive,
		&CExplosiveGetawayCard::BeforeExile);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	pSpell->GetTargeting()->SetSubjectCount(0, 1);
}

bool CExplosiveGetawayCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
		{
			// (as Bloomburrow)
			CScheduledCardModifier pModifier = CScheduledCardModifier(GetGame(),
				new CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others),
				TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
			pModifier.ApplyTo(pCard);
		}
	}
	DamageEachCreature(this, 4, FALSE);
	return false;
}

//____________________________________________________________________________
//
CFullThrottleCard::CFullThrottleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Full Throttle"), CardType::Sorcery, nID)
{
	// After this main phase, there are two additional combat phases. At the beginning of each combat this turn, untap all creatures
	// that attacked this turn. (as Fury of the Horde)
	counted_ptr<CExtraCombatSpell> cpSpell(
		::CreateObject<CExtraCombatSpell>(this, AbilityType::Sorcery,
			_T("4") RED_MANA_TEXT RED_MANA_TEXT,
			TRUE,
			2, TRUE));

	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CHaunttheNetworkCard::CHaunttheNetworkCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Haunt the Network"), CardType::Sorcery, nID)
{
	// Choose target opponent. Create two 1/1 colorless Thopter artifact creature tokens with flying. Then the chosen player loses X
	// life and you gain X life, where X is the number of artifacts you control.
	CTargetSpell* pSpell = AddPlayerSorcery(this, _T("3") BLUE_MANA_TEXT BLACK_MANA_TEXT, &CHaunttheNetworkCard::BeforeDrain);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CHaunttheNetworkCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreateTokens(GetGame(), pController, THOPTER_D_TOKEN_NAME, THOPTER_D_TOKEN_ID, 2);

	int nX = CountYourArtifacts(this);
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent && nX > 0)
		LoseLife(this, pOpponent, nX);
	if (nX > 0)
		GainLife(this, pController, nX);
	return false;
}

//____________________________________________________________________________
//
CHellishSideswipeCard::CHellishSideswipeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hellish Sideswipe"), CardType::Sorcery, nID)
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false))
	, m_VehicleFilter(_T("a Vehicle"), _T("Vehicles"), new VehicleComparer)
{
	// As an additional cost to cast this spell, sacrifice an artifact or creature.
	// Destroy target creature or Vehicle. If the sacrificed permanent was a Vehicle, draw a card.
	// (two versions: sacrificing any artifact or creature, and sacrificing a Vehicle, that draws a card)
	{
		CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, BLACK_MANA_TEXT, NewDftCreatureOrVehicleComparer(), ZoneId::Graveyard,
			MoveType::Destroy);
		pSpell->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	}
	{
		CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, BLACK_MANA_TEXT, NewDftCreatureOrVehicleComparer(), ZoneId::Graveyard,
			MoveType::Destroy);
		pSpell->GetCost().AddSacrificeCardCost(1, &m_VehicleFilter);
		pSpell->SetMainSpell(FALSE);
		pSpell->SetAbilityText(_T("Sacrifice a Vehicle: destroy target creature or Vehicle and draw a card. Casts"));
		pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHellishSideswipeCard::BeforeDraw));
	}
}

bool CHellishSideswipeCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CIntimidationTacticsCard::CIntimidationTacticsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Intimidation Tactics"), CardType::Sorcery, nID)
	, m_Filter(_T("an artifact or creature card"), _T("artifact or creature cards"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false))
{
	// Target opponent reveals their hand. You choose an artifact or creature card from it. Exile that card. (as Divest)
	counted_ptr<CTargetPlayerDiscardCardSpell> cpSpell(
		::CreateObject<CTargetPlayerDiscardCardSpell>(this, AbilityType::Sorcery,
			BLACK_MANA_TEXT,
			1, MoveType::Others, ZoneId::Exile, TRUE,
			FALSE,
			&m_Filter));

	cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddSpell(cpSpell.GetPointer());

	// Cycling {3}
	AddCycling(this, _T("3"));
}

//____________________________________________________________________________
//
CPlowThroughCard::CPlowThroughCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Plow Through"), CardType::Sorcery, nID)
{
	// Choose one -
	// - Target creature you control fights target creature an opponent controls. (as Longstalk Brawl)
	CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Sorcery, GREEN_MANA_TEXT,
		new AnyCreatureComparer, new AnyCreatureComparer,
		_T("Target creature you control fights target creature an opponent controls. Casts"), &CPlowThroughCard::BeforeFight);
	pSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	pSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);

	// - Destroy target Vehicle.
	CTargetMoveCardSpell* pDestroy = AddMoveSorcery(this, GREEN_MANA_TEXT, new VehicleComparer, ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetMainSpell(FALSE);
	pDestroy->SetAbilityText(_T("Destroy target Vehicle. Casts"));
}

bool CPlowThroughCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pYours = NULL;
	CCard* pTheirs = NULL;
	GetDoubleTargets(pAction, pYours, pTheirs);
	if (pYours && pTheirs)
		Fight(pYours, pTheirs);
	return false;
}

//____________________________________________________________________________
//
CPushtheLimitCard::CPushtheLimitCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Push the Limit"), CardType::Sorcery, nID)
{
	// Return all Mount and Vehicle cards from your graveyard to the battlefield. Sacrifice them at the beginning of the next end step.
	// Vehicles you control become artifact creatures until end of turn. Creatures you control gain haste until end of turn.
	AddSorcery(this, _T("5") RED_MANA_TEXT RED_MANA_TEXT, &CPushtheLimitCard::BeforeReturn);
}

bool CPushtheLimitCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DftMountOrVehicleComparer mountOrVehicle;

	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	CCountedCardContainer cards;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (mountOrVehicle(pGraveyard->GetAt(i)))
			cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);

	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CScheduledCardModifier pSacrifice = CScheduledCardModifier(GetGame(),
			new CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice),
			TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
		pSacrifice.ApplyTo(pCard);
	}

	// Vehicles you control become artifact creatures until end of turn
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer vehicles;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (CCrewSupport::Find(pBattlefield->GetAt(i)))
			vehicles.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < vehicles.GetSize(); ++i)
		if (vehicles.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCrewSupport::Find(vehicles.GetAt(i))->Animate(pController);

	// Creatures you control gain haste until end of turn
	PumpCreatures(GetGame(), pController, 0, 0, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CQuagFeastCard::CQuagFeastCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Quag Feast"), CardType::Sorcery, nID)
{
	// Choose target creature, planeswalker, or Vehicle. Mill two cards, then destroy the chosen permanent if its mana value is less
	// than or equal to the number of cards in your graveyard.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &CQuagFeastCard::BeforeMill);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new OrCardComparer(
		new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false), new VehicleComparer));
}

bool CQuagFeastCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 2);

	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard && (int)pCard->GetConvertedManaCost() <= pController->GetZoneById(ZoneId::Graveyard)->GetSize())
		DestroyPermanent(pCard, pController);
	return false;
}

//____________________________________________________________________________
//
CRiskyShortcutCard::CRiskyShortcutCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Risky Shortcut"), CardType::Sorcery, nID)
{
	// Draw two cards. Each player loses 2 life.
	AddSorcery(this, _T("2") BLACK_MANA_TEXT, &CRiskyShortcutCard::BeforeDraw);
}

bool CRiskyShortcutCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		LoseLife(this, GetGame()->GetPlayer(ip), 2);
	return true;
}

//____________________________________________________________________________
//
CRoadsideBlowoutCard::CRoadsideBlowoutCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Roadside Blowout"), CardType::Sorcery, nID)
{
	// Return target creature or Vehicle an opponent controls to its owner's hand. Draw a card.
	AddBlowoutSpell(_T("2") BLUE_MANA_TEXT);

	// This spell costs {2} less to cast if it targets a permanent with mana value 1. (a second version only for those targets)
	CTargetMoveCardSpell* pSpell = AddBlowoutSpell(BLUE_MANA_TEXT);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::equal_to<int>>(1));
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityText(_T("Costs {2} less: target a permanent with mana value 1. Casts"));
}

CTargetMoveCardSpell* CRoadsideBlowoutCard::AddBlowoutSpell(LPCTSTR strCost)
{
	CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, strCost, NewDftCreatureOrVehicleComparer(), ZoneId::Hand, MoveType::Others);
	pSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
	pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRoadsideBlowoutCard::BeforeDraw));
	return pSpell;
}

bool CRoadsideBlowoutCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSpectacularPileupCard::CSpectacularPileupCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Spectacular Pileup"), CardType::Sorcery, nID)
{
	// All creatures and Vehicles lose indestructible until end of turn, then destroy all creatures and Vehicles.
	AddSorcery(this, _T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CSpectacularPileupCard::BeforeDestroy);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CSpectacularPileupCard::BeforeDestroy(CAbilityAction* pAction)
{
	OrCardComparer comparer(new AnyCreatureComparer, new VehicleComparer);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			if (!comparer(pBattlefield->GetAt(i)))
				continue;
			// (as Rebel Salvo)
			CCardKeywordModifier pModifier;
			pModifier.GetModifier().SetToRemove(CardKeyword::Indestructible);
			pModifier.GetModifier().SetOneTurnOnly(TRUE);
			pModifier.ApplyTo(pBattlefield->GetAt(i));
		}
	}
	DestroyAll(GetGame(), comparer);
	return true;
}

//____________________________________________________________________________
//
CStallOutCard::CStallOutCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Stall Out"), CardType::Sorcery, nID)
{
	// Tap target creature or Vehicle, then put three stun counters on it.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("1") BLUE_MANA_TEXT, Characteristic::Negative, &CStallOutCard::BeforeStun);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(NewDftCreatureOrVehicleComparer());

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CStallOutCard::BeforeStun(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;
	if (!pCard->GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	CCardCounterModifier(STUN_COUNTER, 3).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CStockUpCard::CStockUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Stock Up"), CardType::Sorcery, nID)
{
	// Look at the top five cards of your library. Put two of them into your hand and the rest on the bottom of your library in any
	// order.
	AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CStockUpCard::BeforeLook);
}

bool CStockUpCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 5, 2, 2, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CTradetheHelmCard::CTradetheHelmCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Trade the Helm"), CardType::Sorcery, nID)
{
	// Exchange control of target artifact or creature you control and target artifact or creature an opponent controls.
	CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Sorcery, _T("4") BLUE_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
		_T("Exchange control of target artifact or creature you control and target artifact or creature an opponent controls. Casts"),
		&CTradetheHelmCard::BeforeExchange);
	pSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
	pSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CTradetheHelmCard::BeforeExchange(CAbilityAction* pAction)
{
	CCard* pYours = NULL;
	CCard* pTheirs = NULL;
	GetDoubleTargets(pAction, pYours, pTheirs);
	if (pYours && pTheirs)
		ExchangeControl(GetGame(), pYours, pTheirs);
	return false;
}

//____________________________________________________________________________
//
CTuneUpCard::CTuneUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tune Up"), CardType::Sorcery, nID)
{
	// Return target artifact card from your graveyard to the battlefield. If it's a Vehicle, it becomes an artifact creature.
	// (the Vehicle is an artifact creature only until end of turn)
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			_T("3") WHITE_MANA_TEXT,
			new CardTypeComparer(CardType::Artifact, false),
			ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));

	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTuneUpCard::BeforeReturn));
	AddSpell(cpSpell.GetPointer());
}

bool CTuneUpCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CCrewSupport* pCrew = CCrewSupport::Find(pCard);
	if (pCrew && pCard->GetZoneId() == ZoneId::Battlefield)
		pCrew->Animate(pCard->GetController());
	return false;
}

//____________________________________________________________________________
//
CVoyageHomeCard::CVoyageHomeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Voyage Home"), CardType::Sorcery, nID)
{
	// Affinity for artifacts. You draw three cards and gain 3 life. (a version for each reduction, as Plated Onslaught)
	for (int k = 0; k <= 5; ++k)
	{
		CString strCost = MakeCost(5 - k, WHITE_MANA_TEXT BLUE_MANA_TEXT);
		counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, (LPCTSTR)strCost));
		if (k > 0)
			cpSpell->SetMainSpell(FALSE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVoyageHomeCard::BeforeDraw));

		m_Reductions.push_back(CCountReduction(this, &CountYourArtifacts, k, k == 5));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(cpSpell.GetPointer(),
				CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		cpSpell->Add(cpTrait.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CVoyageHomeCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CBestowGreatnessCard::CBestowGreatnessCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bestow Greatness"), CardType::Instant, nID)
{
	// Target creature gets +4/+4 and gains trample until end of turn.
	AddPumpInstant(this, _T("2") GREEN_MANA_TEXT, 4, 4, CreatureKeyword::Trample);
}

//____________________________________________________________________________
//
CBounceOffCard::CBounceOffCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bounce Off"), CardType::Instant, nID)
{
	// Return target creature or Vehicle to its owner's hand.
	AddMoveInstant(this, BLUE_MANA_TEXT, NewDftCreatureOrVehicleComparer(), ZoneId::Hand, MoveType::Others);
}

//____________________________________________________________________________
//
CBroadsideBarrageCard::CBroadsideBarrageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Broadside Barrage"), CardType::Instant, nID)
{
	// Broadside Barrage deals 5 damage to target creature or planeswalker. Draw a card, then discard a card.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT RED_MANA_TEXT, Characteristic::Negative,
		&CBroadsideBarrageCard::BeforeDamage);
	SetDftCreatureOrPlaneswalkerTarget(pSpell->GetTargeting());
}

bool CBroadsideBarrageCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, GetFirstCardTarget(pAction), 5);
	DrawCards(GetGame(), pAction->GetController(), 1);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CCrashandBurnCard::CCrashandBurnCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Crash and Burn"), CardType::Instant, nID)
{
	// Choose one -
	// - Destroy target Vehicle.
	CTargetMoveCardSpell* pDestroy = AddDestroySpell(this, _T("3") RED_MANA_TEXT, new VehicleComparer);
	pDestroy->SetAbilityText(_T("Destroy target Vehicle. Casts"));

	// - Crash and Burn deals 6 damage to target creature or planeswalker.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("3") RED_MANA_TEXT, Characteristic::Negative, &CCrashandBurnCard::BeforeDamage);
	SetDftCreatureOrPlaneswalkerTarget(pSpell->GetTargeting());
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityText(_T("Deal 6 damage to target creature or planeswalker. Casts"));
}

bool CCrashandBurnCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, GetFirstCardTarget(pAction), 6);
	return false;
}

//____________________________________________________________________________
//
CDefendtheRiderCard::CDefendtheRiderCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Defend the Rider"), CardType::Instant, nID)
{
	// Choose one -
	// - Target permanent you control gains hexproof and indestructible until end of turn.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant,
				GREEN_MANA_TEXT,
				new TrueCardComparer, FALSE));

		cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetAbilityText(_T("Target permanent you control gains hexproof and indestructible until end of turn. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDefendtheRiderCard::BeforeProtect));
		AddSpell(cpSpell.GetPointer());
	}

	// - Create a 1/1 colorless Pilot creature token with "This token saddles Mounts and crews Vehicles as though its power were 2
	//   greater."
	CGenericSpell* pSpell = AddInstant(this, GREEN_MANA_TEXT, &CDefendtheRiderCard::BeforePilot);
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityText(_T("Create a 1/1 colorless Pilot creature token. Casts"));
}

bool CDefendtheRiderCard::BeforeProtect(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		GainCardKeyword(pCard, CardKeyword::Hexproof);
		GainCardKeyword(pCard, CardKeyword::Indestructible);
	}
	return false;
}

bool CDefendtheRiderCard::BeforePilot(CAbilityAction* pAction)
{
	CreateDftPilot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFueltheFlamesCard::CFueltheFlamesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fuel the Flames"), CardType::Instant, nID)
{
	// Fuel the Flames deals 2 damage to each creature.
	AddInstant(this, _T("2") RED_MANA_TEXT, &CFueltheFlamesCard::BeforeDamage);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CFueltheFlamesCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachCreature(this, 2, FALSE);
	return true;
}

//____________________________________________________________________________
//
CGallantStrikeCard::CGallantStrikeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Gallant Strike"), CardType::Instant, nID)
{
	// Destroy target creature with toughness 4 or greater.
	CTargetMoveCardSpell* pSpell = AddDestroySpell(this, _T("1") WHITE_MANA_TEXT, new AnyCreatureComparer);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new CreatureToughnessComparer<std::greater_equal<int>>(4));

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CLightshieldParryCard::CLightshieldParryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lightshield Parry"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 until end of turn.
	AddPumpInstant(this, WHITE_MANA_TEXT, 2, 2);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CLocustSprayCard::CLocustSprayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Locust Spray"), CardType::Instant, nID)
{
	// Target creature gets -1/-1 until end of turn.
	AddPumpInstant(this, BLACK_MANA_TEXT, -1, -1);

	// Cycling {B}
	AddCycling(this, BLACK_MANA_TEXT);
}

//____________________________________________________________________________
//
CMaximumOverdriveCard::CMaximumOverdriveCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Maximum Overdrive"), CardType::Instant, nID)
{
	// Put a +1/+1 counter on target creature. It gains deathtouch and indestructible until end of turn.
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Positive, &CMaximumOverdriveCard::BeforeCounter);
}

bool CMaximumOverdriveCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		AddPlusCounter(pCard, 1);
		GainCardKeyword(pCard, CardKeyword::Deathtouch);
		GainCardKeyword(pCard, CardKeyword::Indestructible);
	}
	return false;
}

//____________________________________________________________________________
//
CPedaltotheMetalCard::CPedaltotheMetalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pedal to the Metal"), CardType::Instant, nID)
{
	// Target creature gets +X/+0 and gains first strike until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, RED_MANA_TEXT, Characteristic::Positive, &CPedaltotheMetalCard::BeforePump);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

bool CPedaltotheMetalCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		PumpCreature(pCard, GetX(pAction), 0, CreatureKeyword::FirstStrike);
	return false;
}

//____________________________________________________________________________
//
CRidesEndCard::CRidesEndCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ride's End"), CardType::Instant, nID)
{
	// Exile target creature or Vehicle.
	AddMoveInstant(this, _T("4") WHITE_MANA_TEXT, NewDftCreatureOrVehicleComparer(), ZoneId::Exile, MoveType::Others);

	// This spell costs {3} less to cast if it targets a tapped permanent. (a second version only for those targets)
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("1") WHITE_MANA_TEXT, NewDftCreatureOrVehicleComparer(), ZoneId::Exile,
		MoveType::Others);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new TappedComparer);
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityText(_T("Costs {3} less: target a tapped permanent. Casts"));
}

//____________________________________________________________________________
//
CRoadRageCard::CRoadRageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Road Rage"), CardType::Instant, nID)
{
	// Road Rage deals X damage to target creature or planeswalker, where X is 2 plus the number of Mounts and Vehicles you control.
	CTargetSpell* pSpell = AddCreatureInstant(this, RED_MANA_TEXT, Characteristic::Negative, &CRoadRageCard::BeforeDamage);
	SetDftCreatureOrPlaneswalkerTarget(pSpell->GetTargeting());
}

bool CRoadRageCard::BeforeDamage(CAbilityAction* pAction)
{
	DftMountOrVehicleComparer comparer;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	int nX = 2;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (comparer(pBattlefield->GetAt(i)))
			++nX;
	DealDamageToCreatureOrPlaneswalker(this, GetFirstCardTarget(pAction), nX);
	return false;
}

//____________________________________________________________________________
//
CRunOverCard::CRunOverCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Run Over"), CardType::Instant, nID)
{
	// Target creature you control deals damage equal to its power to target creature an opponent controls.
	AddRunOverSpell(_T("1") GREEN_MANA_TEXT);

	// This spell costs {1} less to cast if it targets a Mount or Vehicle you control. (a second version only for those targets)
	CDoubleTargetSpell* pSpell = AddRunOverSpell(GREEN_MANA_TEXT);
	pSpell->GetTargeting1()->GetSubjectCardFilter().AddComparer(new DftMountOrVehicleComparer);
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityText(_T("Costs {1} less: your Mount or Vehicle deals damage equal to its power to target creature an opponent controls. Casts"));
}

CDoubleTargetSpell* CRunOverCard::AddRunOverSpell(LPCTSTR strCost)
{
	CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Instant, strCost,
		new AnyCreatureComparer, new AnyCreatureComparer,
		_T("Target creature you control deals damage equal to its power to target creature an opponent controls. Casts"),
		&CRunOverCard::BeforeDamage);
	pSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	pSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	return pSpell;
}

bool CRunOverCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pYours = NULL;
	CCard* pTheirs = NULL;
	GetDoubleTargets(pAction, pYours, pTheirs);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pYours);
	if (pCreature && pTheirs)
		DealDamageToCreature(pYours, pTheirs, GET_INTEGER(pCreature->GetPower()));
	return false;
}

//____________________________________________________________________________
//
CSkycrashCard::CSkycrashCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Skycrash"), CardType::Instant, nID)
{
	// Destroy target artifact.
	AddDestroySpell(this, _T("1") RED_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false));

	// Cycling {R}
	AddCycling(this, RED_MANA_TEXT);
}

//____________________________________________________________________________
//
CSpectralInterferenceCard::CSpectralInterferenceCard(CGame* pGame, UINT nID)
	: CCounterSpellCard(pGame, _T("Spectral Interference"), CardType::Instant, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Instant,
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false))
{
	// Counter target artifact or creature spell unless its controller pays {4}. (as Spell Pierce)
	m_pCounterSpell->SetCanBeDenied();
	m_pCounterSpell->GetDenialCost().SetManaCost(_T("4"));
}

//____________________________________________________________________________
//
CSpinOutCard::CSpinOutCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Spin Out"), CardType::Instant, nID)
{
	// Destroy target creature or Vehicle.
	AddDestroySpell(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, NewDftCreatureOrVehicleComparer());
}

//____________________________________________________________________________
//
CSyphonFuelCard::CSyphonFuelCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Syphon Fuel"), CardType::Instant, nID)
{
	// Target creature gets -6/-6 until end of turn. You gain 2 life.
	AddCreatureInstant(this, _T("4") BLACK_MANA_TEXT, Characteristic::Negative, &CSyphonFuelCard::BeforeShrink);
}

bool CSyphonFuelCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		PumpCreature(pCard, -6, -6);
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CTripUpCard::CTripUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Trip Up"), CardType::Instant, nID)
	, m_TopOrBottom(this)
{
	// Target nonland permanent's owner puts it on their choice of the top or bottom of their library.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("3") BLUE_MANA_TEXT, Characteristic::Negative, &CTripUpCard::BeforeTuck);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CTripUpCard::BeforeTuck(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		m_TopOrBottom.Request(pCard);
	return false;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT) Vehicles. The creature each one becomes is an IsAlsoA token of ATokens ("<name> (Vehicle)", 64258-64291) with
// its keywords; the other abilities are on the card (the counters of the card are copied to the creature and kept in sync).
//
// "This Vehicle becomes an artifact creature" without a duration (the exhaust abilities): the IsAlsoA of the crew, applied without
// removing it later. Note: if the Vehicle is already a creature this turn (crewed), it stops being one in the cleanup step.
static void DftAnimatePermanently(CCard* pVehicle, LPCTSTR strCreature, UINT uID, CPlayer* pController)
{
	if (!pVehicle || pVehicle->GetZoneId() != ZoneId::Battlefield || pVehicle->GetCardType().IsCreature())
		return;
	CCardIsAlsoAModifier(strCreature, uID, pController).ApplyTo(pVehicle);
}

// "Whenever you activate an exhaust ability" (EXHAUST_TRIGGER_ID, fired by CStack; as AddWheneverYouBoastTrigger)
template <class T>
static void DftAddWheneverYouExhaustTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));
	cpAbility->GetTrigger().SetTriggerIndex(EXHAUST_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(pCard));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CAirResponseUnitCard::CAirResponseUnitCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Air Response Unit"), CardType::Artifact, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Flying, vigilance
	// Crew 1
	m_Crew.AddCrewAbility(1, _T("Air Response Unit (Vehicle)"), 64258);
}

//____________________________________________________________________________
//
CApocalypseRunnerCard::CApocalypseRunnerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Apocalypse Runner"), CardType::Artifact, nID,
		_T("2") BLACK_MANA_TEXT RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// {T}: Target creature you control with power 2 or less gains lifelink until end of turn and can't be blocked this turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new CreaturePowerComparer<std::less_equal<int>>(2));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityText(_T("Target creature you control with power 2 or less gains lifelink and can't be blocked this turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CApocalypseRunnerCard::BeforeEvasion));
	AddAbility(cpAbility.GetPointer());

	// Crew 3
	m_Crew.AddCrewAbility(3, _T("Apocalypse Runner (Vehicle)"), 64259);
}

bool CApocalypseRunnerCard::BeforeEvasion(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetFirstCardTarget(pAction));
	if (pCreature)
	{
		GainCardKeyword(pCreature, CardKeyword::Lifelink);
		pCreature->GetCreatureKeyword()->AddUnblockable(TRUE);
	}
	return false;
}

//____________________________________________________________________________
//
CBoommobileCard::CBoommobileCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Boommobile"), CardType::Artifact, nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
	, m_Exhaust(this)
{
	// When this Vehicle enters, add four mana of any one color. Spend this mana only to activate abilities.
	// Not implemented: the engine can't restrict the use of the mana.

	// Exhaust - {X}{2}{R}: This Vehicle deals X damage to any target. Put a +1/+1 counter on this Vehicle.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Exhaust - Deal X damage to any target and put a +1/+1 counter on this Vehicle. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBoommobileCard::BeforeDamage));
	m_Exhaust.SetExhaustAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Boommobile (Vehicle)"), 64260);
}

bool CBoommobileCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, GetX(pAction));
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return false;
}

//____________________________________________________________________________
//
CBoostedSloopCard::CBoostedSloopCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Boosted Sloop"), CardType::Artifact, nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Menace
	// Whenever you attack, draw a card, then discard a card. (as Gossip's Talent)
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CBoostedSloopCard::SetAttackContext, &CBoostedSloopCard::BeforeLoot);

	// Crew 1
	m_Crew.AddCrewAbility(1, _T("Boosted Sloop (Vehicle)"), 64261);
}

bool CBoostedSloopCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetZoneId() == ZoneId::Battlefield && BlbIsAttacking(GetController()) ? true : false;
}

bool CBoostedSloopCard::BeforeLoot(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBroadcastRamblerCard::CBroadcastRamblerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Broadcast Rambler"), CardType::Artifact, nID,
		_T("4") WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// When this Vehicle enters, create a 1/1 colorless Thopter artifact creature token with flying.
	AddEnterTrigger(this, &CBroadcastRamblerCard::BeforeThopter);

	// Crew 1
	m_Crew.AddCrewAbility(1, _T("Broadcast Rambler (Vehicle)"), 64262);
}

bool CBroadcastRamblerCard::BeforeThopter(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), THOPTER_D_TOKEN_NAME, THOPTER_D_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CBurnerRocketCard::CBurnerRocketCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Burner Rocket"), CardType::Artifact, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this Vehicle enters, target creature you control gets +2/+0 and gains trample until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBurnerRocketCard::BeforePump, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Crew 1
	m_Crew.AddCrewAbility(1, _T("Burner Rocket (Vehicle)"), 64263);
}

bool CBurnerRocketCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 2, 0, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CCarrionCruiserCard::CCarrionCruiserCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Carrion Cruiser"), CardType::Artifact, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
	, m_Filter(_T("a creature or Vehicle card"), _T("creature or Vehicle cards"),
		new OrCardComparer(new AnyCreatureComparer, new VehicleComparer))
{
	// When this Vehicle enters, mill two cards. Then return a creature or Vehicle card from your graveyard to your hand.
	AddEnterTrigger(this, &CCarrionCruiserCard::BeforeMill);

	// Crew 1
	m_Crew.AddCrewAbility(1, _T("Carrion Cruiser (Vehicle)"), 64264);
}

bool CCarrionCruiserCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 2);
	if (m_Filter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &m_Filter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CClamorousIroncladCard::CClamorousIroncladCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Clamorous Ironclad"), CardType::Artifact, nID,
		_T("3") RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Menace
	// Crew 3
	m_Crew.AddCrewAbility(3, _T("Clamorous Ironclad (Vehicle)"), 64265);

	// Cycling {R}
	AddCycling(this, RED_MANA_TEXT);
}

//____________________________________________________________________________
//
CCloudspireSkycycleCard::CCloudspireSkycycleCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Cloudspire Skycycle"), CardType::Artifact, nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Flying
	// When this Vehicle enters, distribute two +1/+1 counters among one or two other target Vehicles and/or creatures you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCloudspireSkycycleCard::BeforeCounters, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new VehicleComparer));
	pTargeting->GetSubjectCardFilter().AddComparer(new DftNotThisVehicleComparer(this));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(1, 2);

	// Crew 1
	m_Crew.AddCrewAbility(1, _T("Cloudspire Skycycle (Vehicle)"), 64266);
}

bool CCloudspireSkycycleCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetAnyCardTargets(pAction, cards);
	CCountedCardContainer targets;
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			targets.AddCard(cards.GetAt(i), CardPlacement::Top);
	if (targets.GetSize() == 1)
		AddPlusCounter(targets.GetAt(0), 2);
	else
		for (int i = 0; i < targets.GetSize(); ++i)
			AddPlusCounter(targets.GetAt(i), 1);
	return false;
}

//____________________________________________________________________________
//
CCryptcallerChariotCard::CCryptcallerChariotCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Cryptcaller Chariot"), CardType::Artifact, nID,
		_T("3") BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Menace
	// Whenever you discard one or more cards, create that many tapped 2/2 black Zombie creature tokens. (one trigger for each card)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCryptcallerChariotCard::SetDiscardContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCryptcallerChariotCard::BeforeZombie));
	AddAbility(cpAbility.GetPointer());

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Cryptcaller Chariot (Vehicle)"), 64267);
}

bool CCryptcallerChariotCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
	CCard* pCard, CPlayer* pByPlayer) const
{
	return pPlayer == GetController();
}

bool CCryptcallerChariotCard::BeforeZombie(CAbilityAction* pAction)
{
	CCountedCardContainer created;
	CTokenCreationModifier(GetGame(), ZOMBIE_P_TOKEN_NAME, ZOMBIE_P_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &created)
		.ApplyTo(pAction->GetController());
	for (int i = 0; i < created.GetSize(); ++i)
		if (created.GetAt(i)->GetZoneId() == ZoneId::Battlefield && !created.GetAt(i)->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(created.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CDebrisBeetleCard::CDebrisBeetleCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Debris Beetle"), CardType::Artifact, nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Trample
	// When this Vehicle enters, each opponent loses 3 life and you gain 3 life.
	AddEnterTrigger(this, &CDebrisBeetleCard::BeforeDrain);

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Debris Beetle (Vehicle)"), 64268);
}

bool CDebrisBeetleCard::BeforeDrain(CAbilityAction* pAction)
{
	EachOpponentLosesLife(this, pAction->GetController(), 3);
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CDemonicJunkerCard::CDemonicJunkerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Demonic Junker"), CardType::Artifact, nID,
		_T("6") BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDemonicJunkerCard::OnCreatureSelected))
{
	// Affinity for artifacts (a version of the spell for each reduction)
	AddCountReductionSpells(this, m_Reductions, 6, BLACK_MANA_TEXT, 1, &CountYourArtifacts);

	// When this Vehicle enters, for each player, destroy up to one target creature that player controls. If a creature you
	// controlled was destroyed this way, put two +1/+1 counters on this Vehicle. (a choice for each player, without targets)
	AddEnterTrigger(this, &CDemonicJunkerCard::BeforeChoose);

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Demonic Junker (Vehicle)"), 64269);
}

bool CDemonicJunkerCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pPlayer, TRUE, creatures);
		if (creatures.GetSize() == 0)
			continue;

		std::vector<SelectionEntry> entries;
		{
			SelectionEntry entry;
			entry.dwContext = 0;
			entry.strText = _T("Don't destroy a creature");
			entries.push_back(entry);
		}
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)creatures.GetAt(i);
			entry.cpAssociatedCard = creatures.GetAt(i);
			entry.strText.Format(_T("Destroy %s"), creatures.GetAt(i)->GetCardName(TRUE));
			entries.push_back(entry);
		}
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	}
	return true;
}

void CDemonicJunkerCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext == 0)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		BOOL bYours = pCard->GetController() == pSelectionPlayer;
		DestroyPermanent(pCard, pSelectionPlayer);
		if (bYours && pCard->GetZoneId() != ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 2);
	}
}

//____________________________________________________________________________
//
CDetentionChariotCard::CDetentionChariotCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Detention Chariot"), CardType::Artifact, nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// When this Vehicle enters, exile target artifact or creature an opponent controls until this Vehicle leaves the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CDetentionChariotCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CDetentionChariotCard::BeforeReturn);

	// Crew 3
	m_Crew.AddCrewAbility(3, _T("Detention Chariot (Vehicle)"), 64270);

	// Cycling {W}
	AddCycling(this, WHITE_MANA_TEXT);
}

bool CDetentionChariotCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CDetentionChariotCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CEarthrumblerCard::CEarthrumblerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Earthrumbler"), CardType::Artifact, nID,
		_T("4") GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
	, m_ExileFilter(_T("an artifact or creature card"), _T("artifact or creature cards"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false))
{
	// (in the crewed creature) Vigilance, trample
	// Exile an artifact or creature card from your graveyard: This Vehicle becomes an artifact creature until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_ExileFilter);
	cpAbility->SetAbilityText(_T("This Vehicle becomes an artifact creature until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEarthrumblerCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());

	// Crew 3
	m_Crew.AddCrewAbility(3, _T("Earthrumbler (Vehicle)"), 64271);
}

bool CEarthrumblerCard::BeforeAnimate(CAbilityAction* pAction)
{
	m_Crew.Animate(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGastalThrillrollerCard::CGastalThrillrollerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Gastal Thrillroller"), CardType::Artifact, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Trample, haste
	// When this Vehicle enters, it becomes an artifact creature until end of turn.
	AddEnterTrigger(this, &CGastalThrillrollerCard::BeforeAnimate);

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Gastal Thrillroller (Vehicle)"), 64272);

	// {2}{R}, Discard a card: Return this card from your graveyard to the battlefield with a finality counter on it. Activate only
	// as a sorcery. (Not implemented: the finality counter)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") RED_MANA_TEXT));
	cpAbility->SetGraveyardOnly();
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to the battlefield. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGastalThrillrollerCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CGastalThrillrollerCard::BeforeAnimate(CAbilityAction* pAction)
{
	m_Crew.Animate(pAction->GetController());
	return true;
}

bool CGastalThrillrollerCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CGuidelightPathmakerCard::CGuidelightPathmakerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Guidelight Pathmaker"), CardType::Artifact, nID,
		_T("4") WHITE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGuidelightPathmakerCard::OnArtifactSelected))
{
	// (in the crewed creature) Vigilance
	// When this Vehicle enters, you may search your library for an artifact card and reveal it. Put it onto the battlefield if
	// its mana value is 2 or less. Otherwise, put it into your hand. If you search your library this way, shuffle.
	AddEnterTrigger(this, &CGuidelightPathmakerCard::BeforeSearch, true);

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Guidelight Pathmaker (Vehicle)"), 64273);
}

bool CGuidelightPathmakerCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't find an artifact card");
		entries.push_back(entry);
	}
	for (int i = 0; i < pLibrary->GetSize(); ++i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (!pCard->GetCardType().IsArtifact())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		if ((int)pCard->GetConvertedManaCost() <= 2)
			entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
		else
			entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CGuidelightPathmakerCard::OnArtifactSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext == 0)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Library)
			continue;
		if ((int)pCard->GetConvertedManaCost() <= 2)
			CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		else
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
	pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
}

//____________________________________________________________________________
//
CHauntedHellrideCard::CHauntedHellrideCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Haunted Hellride"), CardType::Artifact, nID,
		_T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// Whenever you attack, target creature you control gets +1/+0 and gains deathtouch until end of turn. Untap it.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CHauntedHellrideCard::SetAttackContext,
		&CHauntedHellrideCard::BeforePump, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Crew 1
	m_Crew.AddCrewAbility(1, _T("Haunted Hellride (Vehicle)"), 64274);
}

bool CHauntedHellrideCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetZoneId() == ZoneId::Battlefield && BlbIsAttacking(GetController()) ? true : false;
}

bool CHauntedHellrideCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pCard, 1, 0);
	GainCardKeyword(pCard, CardKeyword::Deathtouch);
	if (pCard->GetOrientation()->IsTapped())
		pCard->GetOrientation()->Untap();
	return false;
}

//____________________________________________________________________________
//
CHulldrifterCard::CHulldrifterCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Hulldrifter"), CardType::Artifact, nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Flying
	// When this Vehicle enters, draw two cards.
	AddEnterTrigger(this, &CHulldrifterCard::BeforeDraw);

	// Crew 3
	m_Crew.AddCrewAbility(3, _T("Hulldrifter (Vehicle)"), 64275);
}

bool CHulldrifterCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CMarshalsPathcruiserCard::CMarshalsPathcruiserCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Marshals' Pathcruiser"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_Crew(this)
	, m_Exhaust(this)
{
	// When this Vehicle enters, search your library for a basic land card, reveal it, put it into your hand, then shuffle.
	AddEnterTrigger(this, &CMarshalsPathcruiserCard::BeforeSearch);

	// Exhaust - {W}{U}{B}{R}{G}: This Vehicle becomes an artifact creature. Put two +1/+1 counters on it.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Exhaust - This Vehicle becomes an artifact creature. Put two +1/+1 counters on it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMarshalsPathcruiserCard::BeforeAnimate));
	m_Exhaust.SetExhaustAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());

	// Crew 5
	m_Crew.AddCrewAbility(5, _T("Marshals' Pathcruiser (Vehicle)"), 64276);
}

bool CMarshalsPathcruiserCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

bool CMarshalsPathcruiserCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	DftAnimatePermanently(this, _T("Marshals' Pathcruiser (Vehicle)"), 64276, pAction->GetController());
	AddPlusCounter(this, 2);
	return true;
}

//____________________________________________________________________________
//
CMidnightManglerCard::CMidnightManglerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Midnight Mangler"), CardType::Artifact, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// During turns other than yours, this Vehicle is an artifact creature. (it becomes one until end of turn at the beginning of
	// each opponent's upkeep)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMidnightManglerCard::SetTurnContext));
	AddAbility(cpAbility.GetPointer());

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Midnight Mangler (Vehicle)"), 64277);
}

bool CMidnightManglerCard::SetTurnContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	// (the animation is done here: a trigger without the stack doesn't call the resolution callback)
	if (GetZoneId() == ZoneId::Battlefield && GetGame()->GetActivePlayer() != GetController())
		const_cast<CCrewSupport&>(m_Crew).Animate(GetController());
	return false;
}

bool CMidnightManglerCard::BeforeAnimate(CAbilityAction* pAction)
{
	m_Crew.Animate(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRangersAetherhiveCard::CRangersAetherhiveCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Rangers' Aetherhive"), CardType::Artifact, nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Vigilance
	// Whenever you activate an exhaust ability, create a 1/1 colorless Thopter artifact creature token with flying.
	DftAddWheneverYouExhaustTrigger(this, &CRangersAetherhiveCard::BeforeThopter);

	// Crew 1
	m_Crew.AddCrewAbility(1, _T("Rangers' Aetherhive (Vehicle)"), 64278);
}

bool CRangersAetherhiveCard::BeforeThopter(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), THOPTER_D_TOKEN_NAME, THOPTER_D_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CRangersRefuelerCard::CRangersRefuelerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Rangers' Refueler"), CardType::Artifact, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
	, m_Exhaust(this)
{
	// Whenever you activate an exhaust ability, draw a card.
	DftAddWheneverYouExhaustTrigger(this, &CRangersRefuelerCard::BeforeDraw);

	// Exhaust - {4}: This Vehicle becomes an artifact creature. Put a +1/+1 counter on it.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
	cpAbility->SetAbilityText(_T("Exhaust - This Vehicle becomes an artifact creature. Put a +1/+1 counter on it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRangersRefuelerCard::BeforeAnimate));
	m_Exhaust.SetExhaustAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Rangers' Refueler (Vehicle)"), 64279);
}

bool CRangersRefuelerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CRangersRefuelerCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	DftAnimatePermanently(this, _T("Rangers' Refueler (Vehicle)"), 64279, pAction->GetController());
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CRipclawWranglerCard::CRipclawWranglerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ripclaw Wrangler"), CardType::Artifact, nID,
		_T("3") BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// When this Vehicle enters, each opponent discards a card.
	AddEnterTrigger(this, &CRipclawWranglerCard::BeforeDiscard);

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Ripclaw Wrangler (Vehicle)"), 64280);
}

bool CRipclawWranglerCard::BeforeDiscard(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	return true;
}

//____________________________________________________________________________
//
CRocketeerBoostbuggyCard::CRocketeerBoostbuggyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Rocketeer Boostbuggy"), CardType::Artifact, nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
	, m_Exhaust(this)
{
	// Whenever this Vehicle attacks, create a Treasure token. (as Hedge Shredder in Duskmourn)
	{
		counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
		cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &CRocketeerBoostbuggyCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRocketeerBoostbuggyCard::BeforeTreasure));
		AddAbility(cpAbility.GetPointer());
	}

	// Exhaust - {3}: This Vehicle becomes an artifact creature. Put a +1/+1 counter on it.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
		cpAbility->SetAbilityText(_T("Exhaust - This Vehicle becomes an artifact creature. Put a +1/+1 counter on it. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRocketeerBoostbuggyCard::BeforeAnimate));
		m_Exhaust.SetExhaustAbility(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}

	// Crew 1
	m_Crew.AddCrewAbility(1, _T("Rocketeer Boostbuggy (Vehicle)"), 64281);
}

bool CRocketeerBoostbuggyCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return LciIsVehicleAttacking(this, pCreature);
}

bool CRocketeerBoostbuggyCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CRocketeerBoostbuggyCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	DftAnimatePermanently(this, _T("Rocketeer Boostbuggy (Vehicle)"), 64281, pAction->GetController());
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CSalvationEngineCard::CSalvationEngineCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Salvation Engine"), CardType::Artifact, nID,
		_T("4") WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// Other artifact creatures you control get +2/+2.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AndCardComparer(new CardTypeComparer(CardType::Artifact, false), new AnyCreatureComparer),
					new DftNotThisVehicleComparer(this)),
				Power(+2), Life(+2)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever this Vehicle attacks, return up to one target artifact card from your graveyard to the battlefield.
	{
		counted_ptr<WoeAttackTargetAbility> cpAbility(::CreateObject<WoeAttackTargetAbility>(this));
		cpAbility->SetOptionalType(WoeAttackTargetAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(WoeAttackTargetAbility::ContextFunction(this, &CSalvationEngineCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSalvationEngineCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}

	// Crew 6
	m_Crew.AddCrewAbility(6, _T("Salvation Engine (Vehicle)"), 64282);
}

bool CSalvationEngineCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return LciIsVehicleAttacking(this, pCreature);
}

bool CSalvationEngineCard::BeforeReturn(CAbilityAction* pAction)
{
	LciReturnFromGraveyard(pAction->GetAssociatedCard(), pAction->GetController(), FALSE);
	return false;
}

//____________________________________________________________________________
//
CSkyboxFerryCard::CSkyboxFerryCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Skybox Ferry"), CardType::Artifact, nID,
		_T("5"), AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Flying
	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Skybox Ferry (Vehicle)"), 64283);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CSpireMechcycleCard::CSpireMechcycleCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Spire Mechcycle"), CardType::Artifact, nID,
		_T("4") RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
	, m_Exhaust(this)
	, m_TapFilter(_T("another untapped Mount or Vehicle you control"), _T("other untapped Mounts or Vehicles you control"),
		new DftMountOrVehicleComparer)
{
	m_TapFilter.AddComparer(new DftNotThisVehicleComparer(this));

	// (in the crewed creature) Haste
	// Exhaust - Tap another untapped Mount or Vehicle you control: This Vehicle becomes an artifact creature. Put a +1/+1 counter on
	// it for each Mount and/or Vehicle you control other than this Vehicle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddTapCardCost(1, &m_TapFilter);
	cpAbility->SetAbilityText(_T("Exhaust - This Vehicle becomes an artifact creature with a +1/+1 counter for each other Mount and Vehicle you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpireMechcycleCard::BeforeAnimate));
	m_Exhaust.SetExhaustAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Spire Mechcycle (Vehicle)"), 64284);
}

bool CSpireMechcycleCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	DftAnimatePermanently(this, _T("Spire Mechcycle (Vehicle)"), 64284, pAction->GetController());

	DftMountOrVehicleComparer mountOrVehicle;
	DftNotThisVehicleComparer other(this);
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	int nCount = 0;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (mountOrVehicle(pBattlefield->GetAt(i)) && other(pBattlefield->GetAt(i)) && !pBattlefield->GetAt(i)->GetIsAlsoOf())
			++nCount;
	if (nCount > 0)
		AddPlusCounter(this, nCount);
	return true;
}

//____________________________________________________________________________
//
CSpotcycleScouterCard::CSpotcycleScouterCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Spotcycle Scouter"), CardType::Artifact, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// When this Vehicle enters, scry 2.
	AddEnterTrigger(this, &CSpotcycleScouterCard::BeforeScry);

	// Crew 1
	m_Crew.AddCrewAbility(1, _T("Spotcycle Scouter (Vehicle)"), 64285);
}

bool CSpotcycleScouterCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CThopterFabricatorCard::CThopterFabricatorCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Thopter Fabricator"), CardType::Artifact, nID,
		_T("2") BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// (in the crewed creature) Flying
	// Whenever you draw your second card each turn, create a 1/1 colorless Thopter artifact creature token with flying.
	AddDrawContextTrigger(this, &CThopterFabricatorCard::SetDrawContext, &CThopterFabricatorCard::BeforeThopter);

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Thopter Fabricator (Vehicle)"), 64286);
}

bool CThopterFabricatorCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CThopterFabricatorCard::BeforeThopter(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), THOPTER_D_TOKEN_NAME, THOPTER_D_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CThunderingBroodwagonCard::CThunderingBroodwagonCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Thundering Broodwagon"), CardType::Artifact, nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Reach, menace
	// When this Vehicle enters, destroy target nonland permanent an opponent controls with mana value 4 or less.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CThunderingBroodwagonCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(4));
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Crew 3
	m_Crew.AddCrewAbility(3, _T("Thundering Broodwagon (Vehicle)"), 64287);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CThunderingBroodwagonCard::BeforeDestroy(CAbilityAction* pAction)
{
	DestroyPermanent(pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CThunderousVelocipedeCard::CThunderousVelocipedeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Thunderous Velocipede"), CardType::Artifact, nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Trample
	// Each other Vehicle and creature you control enters with an additional +1/+1 counter on it if its mana value is 4 or less.
	// Otherwise, it enters with three additional +1/+1 counters on it. (the counters are put in the context function of an enters
	// trigger, as Mysterious Pathlighter)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CThunderousVelocipedeCard::SetEntersContext));
	AddAbility(cpAbility.GetPointer());

	// Crew 3
	m_Crew.AddCrewAbility(3, _T("Thunderous Velocipede (Vehicle)"), 64288);
}

bool CThunderousVelocipedeCard::SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetZoneId() != ZoneId::Battlefield || !pCard || pCard == this || pCard->GetIsAlsoOf() || moveType == MoveType::Morph)
		return false;
	if (!pCard->GetCardType().IsCreature() && !CCrewSupport::Find(pCard))
		return false;
	AddPlusCounter(pCard, (int)pCard->GetConvertedManaCost() <= 4 ? 1 : 3);
	return false;
}

//____________________________________________________________________________
//
CValorsFlagshipCard::CValorsFlagshipCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Valor's Flagship"), CardType::Artifact | CardType::Legendary, nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// (in the crewed creature) Flying, first strike, lifelink
	// Crew 3
	m_Crew.AddCrewAbility(3, _T("Valor's Flagship (Vehicle)"), 64289);

	// Cycling {X}{2}{W}. When you cycle this card, create X 1/1 colorless Pilot creature tokens with "This token saddles Mounts and
	// crews Vehicles as though its power were 2 greater." (the tokens are created by the cycling ability itself)
	counted_ptr<CActivatedAbility<CCyclingSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CCyclingSpell>>(this, _T("2") WHITE_MANA_TEXT));
	cpAbility->SetHandOnly();
	cpAbility->AddDiscardCost();
	cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CValorsFlagshipCard::BeforePilots));
	AddAbility(cpAbility.GetPointer());
}

bool CValorsFlagshipCard::BeforePilots(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
		CreateTokens(GetGame(), pAction->GetController(), _T("Pilot (B)"), 55334, nX);
	return true;
}

//____________________________________________________________________________
//
CVeloheartBikeCard::CVeloheartBikeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Veloheart Bike"), CardType::Artifact, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// When this Vehicle enters, you gain 2 life.
	AddEnterTrigger(this, &CVeloheartBikeCard::BeforeGain);

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Veloheart Bike (Vehicle)"), 64290);
}

bool CVeloheartBikeCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CVoyagerGlidecarCard::CVoyagerGlidecarCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Voyager Glidecar"), CardType::Artifact, nID,
		WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
	, m_TapFilter(_T("another untapped creature you control"), _T("other untapped creatures you control"), new AnyCreatureComparer)
{
	m_TapFilter.AddComparer(new DftNotThisVehicleComparer(this));

	// When this Vehicle enters, scry 1.
	AddEnterTrigger(this, &CVoyagerGlidecarCard::BeforeScry);

	// Tap three other untapped creatures you control: Until end of turn, this Vehicle becomes an artifact creature and gains flying.
	// Put a +1/+1 counter on it.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddTapCardCost(3, &m_TapFilter);
	cpAbility->SetAbilityText(_T("This Vehicle becomes an artifact creature with flying until end of turn. Put a +1/+1 counter on it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVoyagerGlidecarCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());

	// Crew 1
	m_Crew.AddCrewAbility(1, _T("Voyager Glidecar (Vehicle)"), 64291);
}

bool CVoyagerGlidecarCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

bool CVoyagerGlidecarCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	m_Crew.Animate(pAction->GetController());
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetIsAlsoA());
	if (pCreature)
		pCreature->GetCreatureKeyword()->AddFlying(TRUE);
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): "<permanent> gains <keyword> until end of turn" for a creature or a crewed Vehicle (its IsAlsoA creature)
static void DftGainCreatureKeyword(CCard* pCard, CreatureKeyword keyword)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature)
		pCreature = dynamic_cast<CCreatureCard*>(pCard->GetIsAlsoA());
	if (pCreature)
		PumpCreature(pCreature, 0, 0, keyword);
}

//____________________________________________________________________________
//
CBasriTomorrowsChampionCard::CBasriTomorrowsChampionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Basri, Tomorrow's Champion"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Knight), nID,
		WHITE_MANA_TEXT, Power(2), Life(1))
{
	// {W}, {T}, Exert Basri: Create a 1/1 white Cat creature token with lifelink. (Basri is exerted when the ability resolves)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, WHITE_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Exert Basri: Create a 1/1 white Cat creature token with lifelink. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBasriTomorrowsChampionCard::BeforeCat));
		AddAbility(cpAbility.GetPointer());
	}

	// Cycling {2}{W}
	AddCycling(this, _T("2") WHITE_MANA_TEXT);

	// When you cycle this card, Cats you control gain hexproof and indestructible until end of turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenThisCardCycled > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBasriTomorrowsChampionCard::BeforeProtect));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBasriTomorrowsChampionCard::BeforeCat(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Cat (G)"), 55098, 1);
	if (GetZoneId() == ZoneId::Battlefield)
		CExertSupport::Exert(this);
	return true;
}

bool CBasriTomorrowsChampionCard::BeforeProtect(CAbilityAction* pAction)
{
	CCountedCardContainer cats;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Cat), cats);
	for (int i = 0; i < cats.GetSize(); ++i)
	{
		GainCardKeyword(cats.GetAt(i), CardKeyword::Hexproof);
		GainCardKeyword(cats.GetAt(i), CardKeyword::Indestructible);
	}
	return true;
}

//____________________________________________________________________________
//
CBrightfieldGliderCard::CBrightfieldGliderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brightfield Glider"), CardType::Creature, CREATURE_TYPE2(Possum, Mount), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
	, m_Saddle(this)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature attacks while saddled, it gets +1/+2 and gains flying until end of turn.
	OtjAddSaddledAttackTrigger(this, &CBrightfieldGliderCard::SetSaddledContext, &CBrightfieldGliderCard::BeforePump);

	// Saddle 3
	m_Saddle.AddSaddleAbility(3);
}

bool CBrightfieldGliderCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CBrightfieldGliderCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 2, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CBrightfieldMustangCard::CBrightfieldMustangCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brightfield Mustang"), CardType::Creature, CREATURE_TYPE2(Horse, Mount), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
	, m_Saddle(this)
{
	// Whenever this creature attacks while saddled, untap it and put a +1/+1 counter on it.
	OtjAddSaddledAttackTrigger(this, &CBrightfieldMustangCard::SetSaddledContext, &CBrightfieldMustangCard::BeforeUntap);

	// Saddle 1
	m_Saddle.AddSaddleAbility(1);
}

bool CBrightfieldMustangCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CBrightfieldMustangCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	if (GetOrientation()->IsTapped())
		GetOrientation()->Untap();
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CBulwarkOxCard::CBulwarkOxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bulwark Ox"), CardType::Creature, CREATURE_TYPE2(Ox, Mount), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Saddle(this)
{
	// Whenever this creature attacks while saddled, put a +1/+1 counter on target creature.
	OtjAddSaddledAttackTargetTrigger(this, &CBulwarkOxCard::SetSaddledContext, &CBulwarkOxCard::BeforeCounter, Characteristic::Positive);

	// Sacrifice this creature: Creatures you control with counters on them gain hexproof and indestructible until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Creatures you control with counters on them gain hexproof and indestructible until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBulwarkOxCard::BeforeProtect));
	AddAbility(cpAbility.GetPointer());

	// Saddle 1
	m_Saddle.AddSaddleAbility(1);
}

bool CBulwarkOxCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CBulwarkOxCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(pAction->GetAssociatedCard(), 1);
	return false;
}

bool CBulwarkOxCard::BeforeProtect(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	CardAnyCountersComparer withCounters;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		if (!withCounters(creatures.GetAt(i)))
			continue;
		GainCardKeyword(creatures.GetAt(i), CardKeyword::Hexproof);
		GainCardKeyword(creatures.GetAt(i), CardKeyword::Indestructible);
	}
	return true;
}

//____________________________________________________________________________
//
CCanyonVaulterCard::CCanyonVaulterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Canyon Vaulter"), CardType::Creature, CREATURE_TYPE2(Kor, Pilot), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
	, m_pVehicle(NULL)
{
	// Whenever this creature saddles a Mount or crews a Vehicle during your main phase, that Mount or Vehicle gains flying until end
	// of turn. (a CSpecialTrigger on each of them; the main phase is checked on resolution)
	AddCrewedTrigger(CREWED_TRIGGER_ID);
	AddCrewedTrigger(SADDLE_TRIGGER_ID);
}

void CCanyonVaulterCard::AddCrewedTrigger(int nTriggerId)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(nTriggerId);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new DftCrewedByComparer(this, &m_pVehicle));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCanyonVaulterCard::BeforeFlying));
	AddAbility(cpAbility.GetPointer());
}

bool CCanyonVaulterCard::BeforeFlying(CAbilityAction* pAction)
{
	if (IsYourMainPhase(pAction->GetController()))
		DftGainCreatureKeyword(m_pVehicle, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CCloudspireCaptainCard::CCloudspireCaptainCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cloudspire Captain"), CardType::Creature, CREATURE_TYPE2(Human, Pilot), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_Crewer(this, 2)
{
	// Mounts and Vehicles you control get +1/+1. (the crewed Vehicles: their IsAlsoA creatures)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new DftMountOrVehicleCreatureComparer,
			Power(+1), Life(+1)));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());

	// This creature saddles Mounts and crews Vehicles as though its power were 2 greater. (m_Crewer)
}

//____________________________________________________________________________
//
CDaringMechanicCard::CDaringMechanicCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Daring Mechanic"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// {3}{W}: Put a +1/+1 counter on target Mount or Vehicle.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3") WHITE_MANA_TEXT, new DftMountOrVehicleComparer, FALSE));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on target Mount or Vehicle. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDaringMechanicCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CDaringMechanicCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(pAction->GetAssociatedCard(), 1);
	return false;
}

//____________________________________________________________________________
//
CGloryheathLynxCard::CGloryheathLynxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gloryheath Lynx"), CardType::Creature, CREATURE_TYPE2(Cat, Mount), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_Saddle(this)
	, m_PlainsFilter(_T("a basic Plains card"), _T("basic Plains cards"), new CardNameComparer(_T("Plains")))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Whenever this creature attacks while saddled, search your library for a basic Plains card, reveal it, put it into your hand,
	// then shuffle.
	OtjAddSaddledAttackTrigger(this, &CGloryheathLynxCard::SetSaddledContext, &CGloryheathLynxCard::BeforeSearch);

	// Saddle 2
	m_Saddle.AddSaddleAbility(2);
}

bool CGloryheathLynxCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CGloryheathLynxCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_PlainsFilter);
	return true;
}

//____________________________________________________________________________
//
CGuardianSunmareCard::CGuardianSunmareCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Guardian Sunmare"), CardType::Creature, CREATURE_TYPE2(Horse, Mount), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(5), Life(5))
	, m_Saddle(this)
	, m_Ward(this)
	, m_SearchFilter(_T("a nonland permanent card with mana value 3 or less"), _T("nonland permanent cards with mana value 3 or less"),
		NewPermanentCardComparer())
{
	m_SearchFilter.AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	m_SearchFilter.AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(3));

	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// Whenever this creature attacks while saddled, search your library for a nonland permanent card with mana value 3 or less, put
	// it onto the battlefield, then shuffle.
	OtjAddSaddledAttackTrigger(this, &CGuardianSunmareCard::SetSaddledContext, &CGuardianSunmareCard::BeforeSearch);

	// Saddle 4
	m_Saddle.AddSaddleAbility(4);
}

bool CGuardianSunmareCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CGuardianSunmareCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_SearchFilter, FALSE);
	return true;
}

//____________________________________________________________________________
//
CGuidelightSynergistCard::CGuidelightSynergistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Guidelight Synergist"), CardType::_ArtifactCreature, CREATURE_TYPE2(Robot, Artificer), nID,
		_T("3") WHITE_MANA_TEXT, Power(0), Life(4))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// This creature gets +1/+0 for each artifact you control. (as Nim Shrieker in Mirrodin)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
			ZoneId::Battlefield,
			new CardTypeComparer(CardType::Artifact, false)));
	cpAbility->SetChangePowerOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CInterfaceAceCard::CInterfaceAceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Interface Ace"), CardType::_ArtifactCreature, CREATURE_TYPE2(Robot, Pilot), nID,
		_T("1") WHITE_MANA_TEXT, Power(0), Life(4))
	, m_Crewer(this, 0, TRUE)
	, m_nUntapTurn(-1)
{
	// This creature saddles Mounts and crews Vehicles using its toughness rather than its power. (m_Crewer)

	// Whenever this creature becomes tapped during your turn, untap it. This ability triggers only once each turn. (the conditions
	// are checked on resolution)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
						   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInterfaceAceCard::BeforeUntap));
	AddAbility(cpAbility.GetPointer());
}

bool CInterfaceAceCard::BeforeUntap(CAbilityAction* pAction)
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (GetGame()->GetActivePlayer() != pAction->GetController() || m_nUntapTurn == nTurn)
		return true;
	m_nUntapTurn = nTurn;
	if (GetZoneId() == ZoneId::Battlefield && GetOrientation()->IsTapped())
		GetOrientation()->Untap();
	return true;
}

//____________________________________________________________________________
//
CLeoninSurveyorCard::CLeoninSurveyorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Leonin Surveyor"), CardType::Creature, CREATURE_TYPE2(Cat, Scout), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Speed(this)
	, m_DuringYourTurn(this)
	, m_MaxSpeed(this)
{
	// Start your engines!
	// During your turn, this creature has first strike. (CDuringYourTurnSupport, as Triumphant Adventurer)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+0), Life(+0), CreatureKeyword::FirstStrike));
		AddAbility(cpAbility.GetPointer());
		m_DuringYourTurn.Add(cpAbility.GetPointer());
	}
	m_DuringYourTurn.AddTurnTriggers();

	// Max speed - {3}, Exile this card from your graveyard: Draw a card.
	m_MaxSpeed.AddGraveyardDraw();
}

//____________________________________________________________________________
//
CLotusguardDiscipleCard::CLotusguardDiscipleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lotusguard Disciple"), CardType::Creature, CREATURE_TYPE2(Bird, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, target creature or Vehicle gains lifelink and indestructible until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CLotusguardDiscipleCard::BeforeProtect, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new VehicleComparer));
}

bool CLotusguardDiscipleCard::BeforeProtect(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	GainCardKeyword(pCard, CardKeyword::Lifelink);
	GainCardKeyword(pCard, CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CNestingBotCard::CNestingBotCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nesting Bot"), CardType::_ArtifactCreature, CREATURE_TYPE(Robot), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
	, m_Speed(this)
{
	// Start your engines!
	// When this creature dies, create a 1/1 colorless Servo artifact creature token.
	AddDiesTrigger(this, &CNestingBotCard::BeforeServo);

	// Max speed - This creature gets +1/+0.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+1), Life(+0)));
	DftSetMaxSpeed(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CNestingBotCard::BeforeServo(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Servo (A)"), 55090, 1);
	return true;
}

//____________________________________________________________________________
//
CPrideoftheRoadCard::CPrideoftheRoadCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pride of the Road"), CardType::Creature, CREATURE_TYPE3(Zombie, Cat, Warrior), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(5))
	, m_Speed(this)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Start your engines!
	// Max speed - At the beginning of combat on your turn, target creature or Vehicle you control gains double strike until end of
	// turn.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CPrideoftheRoadCard::SetCombatContext,
		&CPrideoftheRoadCard::BeforeDoubleStrike, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new VehicleComparer));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CPrideoftheRoadCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetZoneId() == ZoneId::Battlefield && CSpeedSupport::HasMaxSpeed(GetController()) ? true : false;
}

bool CPrideoftheRoadCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	DftGainCreatureKeyword(pAction->GetAssociatedCard(), CreatureKeyword::DoubleStrike);
	return false;
}

//____________________________________________________________________________
//
CSundialDawnTyrantCard::CSundialDawnTyrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sundial, Dawn Tyrant"), CardType::_ArtifactCreature | CardType::Legendary, CREATURE_TYPE(Construct), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(3))
{
}

//____________________________________________________________________________
//
CSwiftwingAssailantCard::CSwiftwingAssailantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Swiftwing Assailant"), CardType::Creature, CREATURE_TYPE2(Bird, Warrior), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
	, m_Speed(this)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Start your engines!
	// Max speed - This creature gets +0/+1 and has vigilance.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+0), Life(+1), CreatureKeyword::Vigilance));
	DftSetMaxSpeed(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CUnswervingSlothCard::CUnswervingSlothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unswerving Sloth"), CardType::Creature, CREATURE_TYPE2(Sloth, Mount), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(5), Life(5))
	, m_Saddle(this)
{
	// Whenever this creature attacks while saddled, it gains indestructible until end of turn. Untap all creatures you control.
	OtjAddSaddledAttackTrigger(this, &CUnswervingSlothCard::SetSaddledContext, &CUnswervingSlothCard::BeforeUntap);

	// Saddle 4
	m_Saddle.AddSaddleAbility(4);
}

bool CUnswervingSlothCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CUnswervingSlothCard::BeforeUntap(CAbilityAction* pAction)
{
	GainCardKeyword(this, CardKeyword::Indestructible);
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetOrientation()->IsTapped())
			creatures.GetAt(i)->GetOrientation()->Untap();
	return true;
}

//____________________________________________________________________________
//
CVoyagerQuickwelderCard::CVoyagerQuickwelderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voyager Quickwelder"), CardType::_ArtifactCreature, CREATURE_TYPE2(Robot, Artificer), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(4))
{
	// Artifact spells you cast cost {1} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this,
			new CardTypeComparer(CardType::Artifact, false),
			_T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): an exhaust ability without targets (the callback does the effect)
static CAbility* DftAddExhaustAbility(CCard* pCard, CExhaustSupport& exhaust, LPCTSTR strCost, LPCTSTR strText,
	CAbility::ResolutionStartedCallback callback)
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(pCard, strCost));
	cpAbility->SetAbilityText(strText);
	cpAbility->SetResolutionStartedCallback(callback);
	exhaust.SetExhaustAbility(cpAbility.GetPointer());
	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

// "<creature or Vehicle> gets +P/+T until end of turn" (a crewed Vehicle: its IsAlsoA creature)
static void DftPumpCreatureOrVehicle(CCard* pCard, int nPower, int nToughness)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature)
		pCreature = dynamic_cast<CCreatureCard*>(pCard->GetIsAlsoA());
	if (pCreature)
		PumpCreature(pCreature, nPower, nToughness);
}

//____________________________________________________________________________
//
CAfterburnerExpertCard::CAfterburnerExpertCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Afterburner Expert"), CardType::Creature, CREATURE_TYPE2(Goblin, Artificer), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(2))
	, m_Exhaust(this)
{
	// Exhaust - {2}{G}{G}: Put two +1/+1 counters on this creature.
	DftAddExhaustAbility(this, m_Exhaust, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT,
		_T("Exhaust - Put two +1/+1 counters on this creature. Activates"),
		CAbility::ResolutionStartedCallback(this, &CAfterburnerExpertCard::BeforeCounters));

	// Whenever you activate an exhaust ability, return this card from your graveyard to the battlefield. (EXHAUST_TRIGGER_ID, in the
	// graveyard)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(EXHAUST_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAfterburnerExpertCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CAfterburnerExpertCard::BeforeCounters(CAbilityAction* pAction)
{
	AddPlusCounter(this, 2);
	return true;
}

bool CAfterburnerExpertCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, GetOwner()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CAgonasaurRexCard::CAgonasaurRexCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Agonasaur Rex"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(8), Life(8))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Cycling {2}{G}
	AddCycling(this, _T("2") GREEN_MANA_TEXT);

	// When you cycle this card, put two +1/+1 counters on up to one target creature or Vehicle. It gains trample and indestructible
	// until end of turn.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenThisCardCycled > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new VehicleComparer));
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAgonasaurRexCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CAgonasaurRexCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	AddPlusCounter(pCard, 2);
	DftGainCreatureKeyword(pCard, CreatureKeyword::Trample);
	GainCardKeyword(pCard, CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CAlacrianJaguarCard::CAlacrianJaguarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Alacrian Jaguar"), CardType::Creature, CREATURE_TYPE2(Cat, Mount), nID,
		_T("4") GREEN_MANA_TEXT, Power(4), Life(4))
	, m_Saddle(this)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature attacks while saddled, it gets +2/+2 until end of turn.
	OtjAddSaddledAttackTrigger(this, &CAlacrianJaguarCard::SetSaddledContext, &CAlacrianJaguarCard::BeforePump);

	// Saddle 1
	m_Saddle.AddSaddleAbility(1);
}

bool CAlacrianJaguarCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CAlacrianJaguarCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CAutarchMammothCard::CAutarchMammothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Autarch Mammoth"), CardType::Creature, CREATURE_TYPE2(Elephant, Mount), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(5))
	, m_Saddle(this)
{
	// When this creature enters and whenever it attacks while saddled, create a 3/3 green Elephant creature token.
	AddEnterTrigger(this, &CAutarchMammothCard::BeforeElephant);
	OtjAddSaddledAttackTrigger(this, &CAutarchMammothCard::SetSaddledContext, &CAutarchMammothCard::BeforeElephant);

	// Saddle 5
	m_Saddle.AddSaddleAbility(5);
}

bool CAutarchMammothCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CAutarchMammothCard::BeforeElephant(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Elephant (E)"), 55010, 1);
	return true;
}

//____________________________________________________________________________
//
CBeastriderVanguardCard::CBeastriderVanguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Beastrider Vanguard"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_PermanentFilter(_T("a permanent card"), _T("permanent cards"), NewPermanentCardComparer())
{
	// {4}{G}: Look at the top three cards of your library. You may reveal a permanent card from among them and put it into your
	// hand. Put the rest on the bottom of your library in any order.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Look at the top three cards of your library and put a permanent card among them into your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBeastriderVanguardCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool CBeastriderVanguardCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 3, 0, 1, &m_PermanentFilter);
	return true;
}

//____________________________________________________________________________
//
CDistrictMascotCard::CDistrictMascotCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("District Mascot"), CardType::Creature, CREATURE_TYPE2(Dog, Mount), nID,
		GREEN_MANA_TEXT, Power(0), Life(0))
	, m_Saddle(this)
{
	// This creature enters with a +1/+1 counter on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// {1}{G}, Remove two +1/+1 counters from this creature: Destroy target artifact.
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this, _T("1") GREEN_MANA_TEXT,
			new CardTypeComparer(CardType::Artifact, false),
			ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));
	cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(_T("+1/+1")), -2);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddAbility(cpAbility.GetPointer());

	// Whenever this creature attacks while saddled, put a +1/+1 counter on it.
	OtjAddSaddledAttackTrigger(this, &CDistrictMascotCard::SetSaddledContext, &CDistrictMascotCard::BeforeCounter);

	// Saddle 1
	m_Saddle.AddSaddleAbility(1);
}

bool CDistrictMascotCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CDistrictMascotCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CElvishRefuelerCard::CElvishRefuelerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elvish Refueler"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
	, m_Exhaust(this)
{
	// During your turn, as long as you haven't activated an exhaust ability this turn, you may activate exhaust abilities as though
	// they haven't been activated. (CExhaustSupport::CanExhaust checks this card by its name)

	// Exhaust - {1}{G}: Put a +1/+1 counter on this creature.
	DftAddExhaustAbility(this, m_Exhaust, _T("1") GREEN_MANA_TEXT, _T("Exhaust - Put a +1/+1 counter on this creature. Activates"),
		CAbility::ResolutionStartedCallback(this, &CElvishRefuelerCard::BeforeCounter));
}

bool CElvishRefuelerCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CFangDruidSummonerCard::CFangDruidSummonerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fang-Druid Summoner"), CardType::Creature, CREATURE_TYPE2(Ape, Druid), nID,
		_T("3") GREEN_MANA_TEXT, Power(2), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CFangDruidSummonerCard::OnCardSelected))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, you may search your library and/or graveyard for a creature card with no abilities, reveal it, and
	// put it into your hand. If you search your library this way, shuffle.
	AddEnterTrigger(this, &CFangDruidSummonerCard::BeforeSearch, true);
}

bool CFangDruidSummonerCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DftNoAbilitiesCreatureComparer comparer;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't find a creature card");
		entries.push_back(entry);
	}
	ZoneId zones[] = { ZoneId::Library, ZoneId::Graveyard };
	for (int z = 0; z < 2; ++z)
	{
		CZone* pZone = pController->GetZoneById(zones[z]);
		for (int i = 0; i < pZone->GetSize(); ++i)
		{
			CCard* pCard = pZone->GetAt(i);
			if (!comparer(pCard))
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(z == 0 ? _T("Put %s from your library into your hand") : _T("Put %s from your graveyard into your hand"),
				pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CFangDruidSummonerCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext == 0)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		ZoneId zone = pCard->GetZoneId();
		if (zone == ZoneId::Library || zone == ZoneId::Graveyard)
			CMoveCardModifier(zone, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
	pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
}

//____________________________________________________________________________
//
CFangGuardianCard::CFangGuardianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fang Guardian"), CardType::Creature, CREATURE_TYPE2(Ape, Druid), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, another target creature or Vehicle you control gets +2/+2 until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CFangGuardianCard::BeforePump, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new VehicleComparer));
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CFangGuardianCard::BeforePump(CAbilityAction* pAction)
{
	DftPumpCreatureOrVehicle(pAction->GetAssociatedCard(), 2, 2);
	return false;
}

//____________________________________________________________________________
//
CGreenbeltGuardianCard::CGreenbeltGuardianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Greenbelt Guardian"), CardType::Creature, CREATURE_TYPE2(Elf, Ranger), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_Exhaust(this)
{
	// {G}: Target creature gains trample until end of turn.
	{
		counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this, GREEN_MANA_TEXT,
				Power(+0), Life(+0), CreatureKeyword::Trample, CreatureKeyword::Null, TRUE, PreventableType::NotPreventable));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		AddAbility(cpAbility.GetPointer());
	}

	// Exhaust - {3}{G}: Put three +1/+1 counters on this creature.
	DftAddExhaustAbility(this, m_Exhaust, _T("3") GREEN_MANA_TEXT, _T("Exhaust - Put three +1/+1 counters on this creature. Activates"),
		CAbility::ResolutionStartedCallback(this, &CGreenbeltGuardianCard::BeforeCounters));
}

bool CGreenbeltGuardianCard::BeforeCounters(CAbilityAction* pAction)
{
	AddPlusCounter(this, 3);
	return true;
}

//____________________________________________________________________________
//
CHazardoftheDunesCard::CHazardoftheDunesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hazard of the Dunes"), CardType::Creature, CREATURE_TYPE(Wurm), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(4))
	, m_Exhaust(this)
{
	// Reach, trample
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// Exhaust - {6}{G}: Put three +1/+1 counters on this creature.
	DftAddExhaustAbility(this, m_Exhaust, _T("6") GREEN_MANA_TEXT, _T("Exhaust - Put three +1/+1 counters on this creature. Activates"),
		CAbility::ResolutionStartedCallback(this, &CHazardoftheDunesCard::BeforeCounters));
}

bool CHazardoftheDunesCard::BeforeCounters(CAbilityAction* pAction)
{
	AddPlusCounter(this, 3);
	return true;
}

//____________________________________________________________________________
//
CJibbirikOmnivoreCard::CJibbirikOmnivoreCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jibbirik Omnivore"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(2))
{
}

//____________________________________________________________________________
//
CLoxodonSurveyorCard::CLoxodonSurveyorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Loxodon Surveyor"), CardType::Creature, CREATURE_TYPE2(Elephant, Scout), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Speed(this)
	, m_MaxSpeed(this)
{
	// Start your engines!
	// Max speed - {3}, Exile this card from your graveyard: Draw a card.
	m_MaxSpeed.AddGraveyardDraw();
}

//____________________________________________________________________________
//
CMigratingKetradonCard::CMigratingKetradonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Migrating Ketradon"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, you gain 4 life.
	AddEnterTrigger(this, &CMigratingKetradonCard::BeforeGain);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CMigratingKetradonCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 4);
	return true;
}

//____________________________________________________________________________
//
CMoltTenderCard::CMoltTenderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Molt Tender"), CardType::Creature, CREATURE_TYPE2(Insect, Druid), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// {T}: Mill a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Mill a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMoltTenderCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}, Exile a card from your graveyard: Add one mana of any color.
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddExileGraveyardCardCost(1, CCardFilter::GetFilter(_T("cards")));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMoltTenderCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
COozePatrolCard::COozePatrolCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ooze Patrol"), CardType::Creature, CREATURE_TYPE(Ooze), nID,
		_T("3") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, mill two cards, then put a +1/+1 counter on this creature for each artifact and/or creature card in
	// your graveyard.
	AddEnterTrigger(this, &COozePatrolCard::BeforeMill);
}

bool COozePatrolCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 2);
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nCount = 0;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (pGraveyard->GetAt(i)->GetCardType().IsArtifact() || pGraveyard->GetAt(i)->GetCardType().IsCreature())
			++nCount;
	if (nCount > 0)
		AddPlusCounter(this, nCount);
	return true;
}

//____________________________________________________________________________
//
COviyaAutomechArtisanCard::COviyaAutomechArtisanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Oviya, Automech Artisan"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Artificer), nID,
		_T("3") GREEN_MANA_TEXT, Power(1), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &COviyaAutomechArtisanCard::OnCardSelected))
{
	// Each creature that's attacking one of your opponents has trample. (your attacking creatures)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AttackingCreatureComparer,
				Power(+0), Life(+0), CreatureKeyword::Trample));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// {G}, {T}: You may put a creature or Vehicle card from your hand onto the battlefield. If you put an artifact onto the
	// battlefield this way, put two +1/+1 counters on it.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, GREEN_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Put a creature or Vehicle card from your hand onto the battlefield. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COviyaAutomechArtisanCard::BeforePut));
		AddAbility(cpAbility.GetPointer());
	}
}

bool COviyaAutomechArtisanCard::BeforePut(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't put a card onto the battlefield");
		entries.push_back(entry);
	}
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (!pCard->GetCardType().IsCreature() && !CCrewSupport::Find(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.size() > 1)
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void COviyaAutomechArtisanCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext == 0)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Hand)
			continue;
		CMoveCardModifier(ZoneId::Hand, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetCardType().IsArtifact())
			AddPlusCounter(pCard, 2);
	}
}

//____________________________________________________________________________
//
CPotholeMoleCard::CPotholeMoleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pothole Mole"), CardType::Creature, CREATURE_TYPE(Mole), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
	, m_LandFilter(_T("a land card"), _T("land cards"), new CardTypeComparer(CardType::_Land, false))
{
	// When this creature enters, mill three cards, then you may return a land card from your graveyard to your hand.
	AddEnterTrigger(this, &CPotholeMoleCard::BeforeMill);
}

bool CPotholeMoleCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 3);
	if (m_LandFilter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_LandFilter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CRegalImperiosaurCard::CRegalImperiosaurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Regal Imperiosaur"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(4))
{
	// Other Dinosaurs you control get +1/+1.
	AddOtherTypeLord(this, CREATURE_TYPE(Dinosaur), 1, CreatureKeyword::Null);
}

//____________________________________________________________________________
//
CStampedingScurryfootCard::CStampedingScurryfootCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stampeding Scurryfoot"), CardType::Creature, CREATURE_TYPE(Mouse), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
	, m_Exhaust(this)
{
	// Exhaust - {3}{G}: Put a +1/+1 counter on this creature. Create a 3/3 green Elephant creature token.
	DftAddExhaustAbility(this, m_Exhaust, _T("3") GREEN_MANA_TEXT,
		_T("Exhaust - Put a +1/+1 counter on this creature and create a 3/3 green Elephant creature token. Activates"),
		CAbility::ResolutionStartedCallback(this, &CStampedingScurryfootCard::BeforeElephant));
}

bool CStampedingScurryfootCard::BeforeElephant(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	CreateTokens(GetGame(), pAction->GetController(), _T("Elephant (E)"), 55010, 1);
	return true;
}

//____________________________________________________________________________
//
CTerrianWorldTyrantCard::CTerrianWorldTyrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Terrian, World Tyrant"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dinosaur, Ooze), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(9), Life(7))
{
}

//____________________________________________________________________________
//
CVenomsacLagacCard::CVenomsacLagacCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Venomsac Lagac"), CardType::Creature, CREATURE_TYPE2(Lizard, Mount), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(1))
	, m_Saddle(this)
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever this creature attacks while saddled, it gets +0/+3 until end of turn.
	OtjAddSaddledAttackTrigger(this, &CVenomsacLagacCard::SetSaddledContext, &CVenomsacLagacCard::BeforePump);

	// Saddle 2
	m_Saddle.AddSaddleAbility(2);
}

bool CVenomsacLagacCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CVenomsacLagacCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 3);
	return true;
}

//____________________________________________________________________________
//
CWebstrikeEliteCard::CWebstrikeEliteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Webstrike Elite"), CardType::Creature, CREATURE_TYPE2(Insect, Archer), nID,
		GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CWebstrikeEliteCard::OnPermanentSelected))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Cycling {X}{G}{G}. When you cycle this card, destroy up to one target artifact or enchantment with mana value X.
	// (the cycling ability itself destroys an artifact or enchantment chosen on resolution, without targets)
	counted_ptr<CActivatedAbility<CCyclingSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CCyclingSpell>>(this, GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->SetHandOnly();
	cpAbility->AddDiscardCost();
	cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWebstrikeEliteCard::BeforeDestroy));
	AddAbility(cpAbility.GetPointer());
}

bool CWebstrikeEliteCard::BeforeDestroy(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't destroy a permanent");
		entries.push_back(entry);
	}
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetIsAlsoOf() || (int)pCard->GetConvertedManaCost() != nX)
				continue;
			if (!pCard->GetCardType().IsArtifact() && !pCard->GetCardType().IsEnchantment())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Destroy %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (entries.size() > 1)
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CWebstrikeEliteCard::OnPermanentSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext != 0)
			DestroyPermanent((CCard*)it->dwContext, pSelectionPlayer);
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CDftArtifactPowerSupport::CDftArtifactPowerSupport(CCreatureCard* pCard)
	: m_pCard(pCard)
	, m_bApplied(FALSE)
{
	m_PowerModifier.SetToBase(TRUE);
	m_PowerModifier.SetReplacement(TRUE);
	m_PowerModifier.SetOneTurnOnly(FALSE);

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
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDftArtifactPowerSupport::SetMovedContext));
		pCard->AddAbility(cpAbility.GetPointer());
	}
}

void CDftArtifactPowerSupport::Update() const
{
	if (m_pCard->GetZoneId() != ZoneId::Battlefield)
	{
		m_bApplied = FALSE;
		return;
	}

	if (m_bApplied)
		m_PowerModifier.RemoveFrom(m_pCard);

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
	m_bApplied = TRUE;
}

bool CDftArtifactPowerSupport::SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	Update();
	return false;
}

//____________________________________________________________________________
//
CAdrenalineJockeyCard::CAdrenalineJockeyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Adrenaline Jockey"), CardType::Creature, CREATURE_TYPE2(Minotaur, Pilot), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(3))
	, m_pCaster(NULL)
{
	// Whenever a player casts a spell, if it's not their turn, this creature deals 4 damage to them.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAdrenalineJockeyCard::SetSpellContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAdrenalineJockeyCard::BeforeDamage));
		cpAbility->AddAbilityTag(AbilityTag::DamageSource);
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you activate an exhaust ability, put a +1/+1 counter on this creature.
	DftAddWheneverYouExhaustTrigger(this, &CAdrenalineJockeyCard::BeforeCounter);
}

bool CAdrenalineJockeyCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	CPlayer* pCaster = pCard ? pCard->GetController() : NULL;
	if (!pCaster || pCaster == GetGame()->GetActivePlayer())
		return false;
	m_pCaster = pCaster;
	return true;
}

bool CAdrenalineJockeyCard::BeforeDamage(CAbilityAction* pAction)
{
	if (m_pCaster)
		DealDamageToPlayer(this, m_pCaster, 4);
	return true;
}

bool CAdrenalineJockeyCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CBurnoutBashtronautCard::CBurnoutBashtronautCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Burnout Bashtronaut"), CardType::Creature, CREATURE_TYPE2(Goblin, Warrior), nID,
		RED_MANA_TEXT, Power(1), Life(1))
	, m_Speed(this)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Start your engines!

	// {2}: This creature gets +1/+0 until end of turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->SetAbilityText(_T("This creature gets +1/+0 until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBurnoutBashtronautCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}

	// Max speed - This creature has double strike.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+0), Life(+0), CreatureKeyword::DoubleStrike));
		DftSetMaxSpeed(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBurnoutBashtronautCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 0);
	return true;
}

//____________________________________________________________________________
//
CDarettiRocketeerEngineerCard::CDarettiRocketeerEngineerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Daretti, Rocketeer Engineer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Goblin, Artificer), nID,
		_T("4") RED_MANA_TEXT, Power(0), Life(5))
	, m_ArtifactPower(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDarettiRocketeerEngineerCard::OnSelected))
	, m_pChosen(NULL)
{
	// Daretti's power is equal to the greatest mana value among artifacts you control. (m_ArtifactPower)

	// Whenever Daretti enters or attacks, choose target artifact card in your graveyard. You may sacrifice an artifact. If you do,
	// return the chosen card to the battlefield. (the card is chosen on resolution, without targeting)
	AddEnterTrigger(this, &CDarettiRocketeerEngineerCard::BeforeChoose);
	AddSelfAttackTrigger(this, &CDarettiRocketeerEngineerCard::BeforeChoose);
}

bool CDarettiRocketeerEngineerCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (!pCard->GetCardType().IsArtifact())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Choose %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, 0);
	return true;
}

void CDarettiRocketeerEngineerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext1 == 0)
		{
			// The chosen artifact card: now, the artifact to sacrifice
			m_pChosen = (CCard*)it->dwContext;

			std::vector<SelectionEntry> entries;
			{
				SelectionEntry entry;
				entry.dwContext = 0;
				entry.strText = _T("Don't sacrifice an artifact");
				entries.push_back(entry);
			}
			CZone* pBattlefield = pSelectionPlayer->GetZoneById(ZoneId::Battlefield);
			for (int i = 0; i < pBattlefield->GetSize(); ++i)
			{
				CCard* pCard = pBattlefield->GetAt(i);
				if (pCard->GetIsAlsoOf() || !pCard->GetCardType().IsArtifact())
					continue;
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(_T("Sacrifice %s to return %s"), pCard->GetCardName(TRUE), m_pChosen->GetCardName(TRUE));
				entries.push_back(entry);
			}
			m_Selection.AddSelectionRequest(entries, 1, 1, this, pSelectionPlayer, 1);
			return;
		}

		// The artifact to sacrifice
		CCard* pSacrificed = (CCard*)it->dwContext;
		if (!pSacrificed || pSacrificed->GetZoneId() != ZoneId::Battlefield)
			return;
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(pSacrificed);
		if (m_pChosen && m_pChosen != pSacrificed && m_pChosen->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(m_pChosen);
		m_pChosen = NULL;
		return;
	}
}

//____________________________________________________________________________
//
CDraconauticsEngineerCard::CDraconauticsEngineerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Draconautics Engineer"), CardType::Creature, CREATURE_TYPE2(Goblin, Artificer), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_Exhaust(this)
{
	// Exhaust - {R}: Other creatures you control gain haste until end of turn. Put a +1/+1 counter on this creature.
	DftAddExhaustAbility(this, m_Exhaust, RED_MANA_TEXT,
		_T("Exhaust - Other creatures you control gain haste until end of turn. Put a +1/+1 counter on this creature. Activates"),
		CAbility::ResolutionStartedCallback(this, &CDraconauticsEngineerCard::BeforeHaste));

	// Exhaust - {3}{R}: Create a 4/4 red Dinosaur Dragon creature token with flying.
	// (partial: the card has only one exhaust mark, so activating one of its exhaust abilities exhausts both)
	DftAddExhaustAbility(this, m_Exhaust, _T("3") RED_MANA_TEXT,
		_T("Exhaust - Create a 4/4 red Dinosaur Dragon creature token with flying. Activates"),
		CAbility::ResolutionStartedCallback(this, &CDraconauticsEngineerCard::BeforeDragon));
}

bool CDraconauticsEngineerCard::BeforeHaste(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard != this && pCard->GetCardType().IsCreature())
			DftGainCreatureKeyword(pCard, CreatureKeyword::Haste);
	}
	AddPlusCounter(this, 1);
	return true;
}

bool CDraconauticsEngineerCard::BeforeDragon(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Dinosaur Dragon (A)"), 55336, 1);
	return true;
}

//____________________________________________________________________________
//
CDracosaurAuxiliaryCard::CDracosaurAuxiliaryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dracosaur Auxiliary"), CardType::Creature, CREATURE_TYPE3(Dinosaur, Dragon, Mount), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
	, m_Saddle(this)
{
	// Flying, haste
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature attacks while saddled, it deals 2 damage to any target.
	CTargeting* pTargeting = OtjAddSaddledAttackTargetTrigger(this, &CDracosaurAuxiliaryCard::SetSaddledContext,
		&CDracosaurAuxiliaryCard::BeforeDamage, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludePlayers(TRUE);

	// Saddle 3
	m_Saddle.AddSaddleAbility(3);
}

bool CDracosaurAuxiliaryCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CDracosaurAuxiliaryCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	return false;
}

//____________________________________________________________________________
//
CDynamiteDiverCard::CDynamiteDiverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dynamite Diver"), CardType::Creature, CREATURE_TYPE2(Goblin, Pilot), nID,
		RED_MANA_TEXT, Power(1), Life(1))
	, m_Crewer(this, 2)
{
	// This creature saddles Mounts and crews Vehicles as though its power were 2 greater. (m_Crewer)

	// When this creature dies, it deals 1 damage to any target.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CDynamiteDiverCard::BeforeDamage, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludePlayers(TRUE);
}

bool CDynamiteDiverCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CEndriderCatalyzerCard::CEndriderCatalyzerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Endrider Catalyzer"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(3), Life(1))
	, m_Speed(this)
	, m_MaxSpeed(this)
{
	// Start your engines!
	// Max speed - {T}: Add {R}{R}.
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, RED_MANA_TEXT RED_MANA_TEXT));
	cpAbility->AddTapCost();
	m_MaxSpeed.AddTrait(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGastalBlockbusterCard::CGastalBlockbusterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gastal Blockbuster"), CardType::Creature, CREATURE_TYPE2(Human, Berserker), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGastalBlockbusterCard::OnSacrificeSelected))
	, m_pTarget(NULL)
{
	// When this creature enters, you may sacrifice a creature or Vehicle. When you do, destroy target artifact an opponent controls.
	// (the target is chosen when the trigger goes on the stack; the sacrifice, on resolution)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGastalBlockbusterCard::BeforeSacrifice, true, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CGastalBlockbusterCard::BeforeSacrifice(CAbilityAction* pAction)
{
	m_pTarget = pAction->GetAssociatedCard();
	if (!m_pTarget)
		return false;

	CPlayer* pController = pAction->GetController();
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't sacrifice a creature or Vehicle");
		entries.push_back(entry);
	}
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetIsAlsoOf() || (!pCard->GetCardType().IsCreature() && !CCrewSupport::Find(pCard)))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Sacrifice %s to destroy %s"), pCard->GetCardName(TRUE), m_pTarget->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return false;
}

void CGastalBlockbusterCard::OnSacrificeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext == 0)
			continue;
		CCard* pSacrificed = (CCard*)it->dwContext;
		if (pSacrificed->GetZoneId() != ZoneId::Battlefield)
			continue;
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(pSacrificed);
		if (m_pTarget && m_pTarget->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(m_pTarget, pSelectionPlayer);
	}
	m_pTarget = NULL;
}

//____________________________________________________________________________
//
CGildedGhodaCard::CGildedGhodaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gilded Ghoda"), CardType::Creature, CREATURE_TYPE2(Horse, Mount), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_Saddle(this)
{
	// Whenever this creature attacks while saddled, create a Treasure token.
	OtjAddSaddledAttackTrigger(this, &CGildedGhodaCard::SetSaddledContext, &CGildedGhodaCard::BeforeTreasure);

	// Saddle 1
	m_Saddle.AddSaddleAbility(1);
}

bool CGildedGhodaCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CGildedGhodaCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGoblinSurveyorCard::CGoblinSurveyorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goblin Surveyor"), CardType::Creature, CREATURE_TYPE2(Goblin, Scout), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
	, m_Speed(this)
	, m_MaxSpeed(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Start your engines!
	// Max speed - {3}, Exile this card from your graveyard: Draw a card.
	m_MaxSpeed.AddGraveyardDraw();
}

//____________________________________________________________________________
//
CGreasewrenchGoblinCard::CGreasewrenchGoblinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Greasewrench Goblin"), CardType::Creature, CREATURE_TYPE2(Goblin, Artificer), nID,
		RED_MANA_TEXT, Power(2), Life(1))
	, m_Exhaust(this)
{
	// Exhaust - {2}{R}: Discard up to two cards, then draw that many cards. Put a +1/+1 counter on this creature.
	DftAddExhaustAbility(this, m_Exhaust, _T("2") RED_MANA_TEXT,
		_T("Exhaust - Discard up to two cards, then draw that many cards. Put a +1/+1 counter on this creature. Activates"),
		CAbility::ResolutionStartedCallback(this, &CGreasewrenchGoblinCard::BeforeLoot));
}

bool CGreasewrenchGoblinCard::BeforeLoot(CAbilityAction* pAction)
{
	DiscardUpToTwoThenDraw(GetGame(), pAction->GetController());
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CHazoretGodseekerCard::CHazoretGodseekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hazoret, Godseeker"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("1") RED_MANA_TEXT, Power(5), Life(3))
	, m_Speed(this)
{
	// Indestructible, haste
	GetCardKeyword()->AddIndestructible(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Start your engines!

	// {1}, {T}: Target creature with power 2 or less can't be blocked this turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), new AnyCreatureComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new CreaturePowerComparer<std::less_equal<int>>(2));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetAbilityText(_T("Target creature with power 2 or less can't be blocked this turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHazoretGodseekerCard::BeforeEvasion));
		AddAbility(cpAbility.GetPointer());
	}

	// Hazoret can't attack or block unless you have max speed. (it can't while your speed is 3 or less, as Hazoret the Fervent)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+0), Life(+0), CreatureKeyword::CantAttack | CreatureKeyword::CantBlock));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->SetConditionWork();
		cpAbility->SetConditionCheckSpeed();
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionIsMaximum();
		cpAbility->SetConditionValue(3);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHazoretGodseekerCard::BeforeEvasion(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetFirstCardTarget(pAction));
	if (pCreature)
		pCreature->GetCreatureKeyword()->AddUnblockable(TRUE);
	return false;
}

//____________________________________________________________________________
//
CHowlsquadHeavyCard::CHowlsquadHeavyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Howlsquad Heavy"), CardType::Creature, CREATURE_TYPE2(Goblin, Mercenary), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
	, m_Speed(this)
	, m_MaxSpeed(this)
{
	// Start your engines!

	// Other Goblins you control have haste.
	AddOtherTypeLord(this, CREATURE_TYPE(Goblin), 0, CreatureKeyword::Haste);

	// At the beginning of combat on your turn, create a 1/1 red Goblin creature token. That token attacks this combat if able.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CHowlsquadHeavyCard::SetCombatContext, &CHowlsquadHeavyCard::BeforeGoblin);

	// Max speed - {T}: Add {R} for each Goblin you control. (as Elvish Archdruid)
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("add {R} to your mana pool for each Goblin you control with"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHowlsquadHeavyCard::BeforeMana));
	m_MaxSpeed.AddTrait(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CHowlsquadHeavyCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return true;
}

bool CHowlsquadHeavyCard::BeforeGoblin(CAbilityAction* pAction)
{
	CCountedCardContainer created;
	CTokenCreationModifier(GetGame(), _T("Goblin (N)"), 55020, 1, FALSE, ZoneId::Battlefield, &created)
		.ApplyTo(pAction->GetController());
	for (int i = 0; i < created.GetSize(); ++i)
	{
		CCreatureCard* pToken = dynamic_cast<CCreatureCard*>(created.GetAt(i));
		if (pToken && pToken->GetZoneId() == ZoneId::Battlefield)
			pToken->GetCreatureKeyword()->AddMustAttack(TRUE);
	}
	return true;
}

bool CHowlsquadHeavyCard::BeforeMana(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreatureTypeComparer goblins(CREATURE_TYPE(Goblin), false);
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nCount = 0;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature() && goblins(pBattlefield->GetAt(i)))
			++nCount;

	CManaPoolModifier modifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT));
	for (int i = 0; i < nCount; ++i)
		modifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CMagmakinArtilleristCard::CMagmakinArtilleristCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Magmakin Artillerist"), CardType::Creature, CREATURE_TYPE2(Elemental, Pirate), nID,
		_T("2") RED_MANA_TEXT, Power(1), Life(4))
{
	// Whenever you discard one or more cards, this creature deals that much damage to each opponent. (one trigger for each card)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMagmakinArtilleristCard::SetDiscardContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMagmakinArtilleristCard::BeforeDamage));
		cpAbility->AddAbilityTag(AbilityTag::DamageSource);
		AddAbility(cpAbility.GetPointer());
	}

	// Cycling {1}{R}
	AddCycling(this, _T("1") RED_MANA_TEXT);

	// When you cycle this card, it deals 1 damage to each opponent.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenThisCardCycled > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMagmakinArtilleristCard::BeforeDamage));
		cpAbility->AddAbilityTag(AbilityTag::DamageSource);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMagmakinArtilleristCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
	CCard* pCard, CPlayer* pByPlayer) const
{
	return pPlayer == GetController();
}

bool CMagmakinArtilleristCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMaraudingMakoCard::CMaraudingMakoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Marauding Mako"), CardType::Creature, CREATURE_TYPE2(Shark, Pirate), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// Whenever you discard one or more cards, put that many +1/+1 counters on this creature. (one trigger for each card)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMaraudingMakoCard::SetDiscardContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMaraudingMakoCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CMaraudingMakoCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
	CCard* pCard, CPlayer* pByPlayer) const
{
	return pPlayer == GetController();
}

bool CMaraudingMakoCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CPacesetterParagonCard::CPacesetterParagonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pacesetter Paragon"), CardType::Creature, CREATURE_TYPE2(Human, Pilot), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
	, m_Exhaust(this)
{
	// Exhaust - {2}{R}: Put a +1/+1 counter on this creature. It gains double strike until end of turn.
	DftAddExhaustAbility(this, m_Exhaust, _T("2") RED_MANA_TEXT,
		_T("Exhaust - Put a +1/+1 counter on this creature. It gains double strike until end of turn. Activates"),
		CAbility::ResolutionStartedCallback(this, &CPacesetterParagonCard::BeforeDoubleStrike));
}

bool CPacesetterParagonCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	AddPlusCounter(this, 1);
	PumpCreature(this, 0, 0, CreatureKeyword::DoubleStrike);
	return true;
}

//____________________________________________________________________________
//
CProwcatcherSpecialistCard::CProwcatcherSpecialistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Prowcatcher Specialist"), CardType::Creature, CREATURE_TYPE2(Goblin, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
	, m_Exhaust(this)
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Exhaust - {3}{R}: Put two +1/+1 counters on this creature.
	DftAddExhaustAbility(this, m_Exhaust, _T("3") RED_MANA_TEXT, _T("Exhaust - Put two +1/+1 counters on this creature. Activates"),
		CAbility::ResolutionStartedCallback(this, &CProwcatcherSpecialistCard::BeforeCounters));
}

bool CProwcatcherSpecialistCard::BeforeCounters(CAbilityAction* pAction)
{
	AddPlusCounter(this, 2);
	return true;
}

//____________________________________________________________________________
//
CRecklessVelocitaurCard::CRecklessVelocitaurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reckless Velocitaur"), CardType::Creature, CREATURE_TYPE2(Minotaur, Pilot), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(3))
	, m_pVehicle(NULL)
{
	// Whenever this creature saddles a Mount or crews a Vehicle during your main phase, that Mount or Vehicle gets +2/+0 and gains
	// trample until end of turn. (as Canyon Vaulter: a CSpecialTrigger on each of them; the main phase is checked on resolution)
	AddCrewedTrigger(CREWED_TRIGGER_ID);
	AddCrewedTrigger(SADDLE_TRIGGER_ID);
}

void CRecklessVelocitaurCard::AddCrewedTrigger(int nTriggerId)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(nTriggerId);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new DftCrewedByComparer(this, &m_pVehicle));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRecklessVelocitaurCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CRecklessVelocitaurCard::BeforePump(CAbilityAction* pAction)
{
	if (IsYourMainPhase(pAction->GetController()))
	{
		DftPumpCreatureOrVehicle(m_pVehicle, 2, 0);
		DftGainCreatureKeyword(m_pVehicle, CreatureKeyword::Trample);
	}
	return true;
}

//____________________________________________________________________________
//
CThunderheadGunnerCard::CThunderheadGunnerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thunderhead Gunner"), CardType::Creature, CREATURE_TYPE2(Shark, Pirate), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(5))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Discard a card: Draw a card. Activate only as a sorcery and only once each turn.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T(""), 1));
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetMaxTurnUsageCount(1);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CTyroxSauridTyrantCard::CTyroxSauridTyrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tyrox, Saurid Tyrant"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dinosaur, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(4), Life(1))
{
	// (the card file has no rules text)
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): the artifact and/or creature cards in the card's controller's graveyard (Chitin Gravestalker)
static int CountArtifactCreatureCardsInGraveyard(CCard* pCard)
{
	CPlayer* pController = pCard->GetController();
	if (!pController)
		return 0;
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nCount = 0;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (pGraveyard->GetAt(i)->GetCardType().IsArtifact() || pGraveyard->GetAt(i)->GetCardType().IsCreature())
			++nCount;
	return nCount;
}

//____________________________________________________________________________
//
CChitinGravestalkerCard::CChitinGravestalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chitin Gravestalker"), CardType::Creature, CREATURE_TYPE2(Insect, Warrior), nID,
		_T("5") BLACK_MANA_TEXT, Power(5), Life(4))
{
	// This spell costs {1} less to cast for each artifact and/or creature card in your graveyard. (a version of the spell for each
	// reduction, as affinity)
	AddCountReductionSpells(this, m_Reductions, 5, BLACK_MANA_TEXT, 1, &CountArtifactCreatureCardsInGraveyard);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CDeathlessPilotCard::CDeathlessPilotCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Deathless Pilot"), CardType::Creature, CREATURE_TYPE2(Zombie, Pilot), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_Crewer(this, 2)
{
	// This creature saddles Mounts and crews Vehicles as though its power were 2 greater. (m_Crewer)

	// {3}{B}: Return this card from your graveyard to your hand.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLACK_MANA_TEXT));
	cpAbility->SetGraveyardOnly();
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDeathlessPilotCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CDeathlessPilotCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, GetOwner()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CEngineRatCard::CEngineRatCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Engine Rat"), CardType::Creature, CREATURE_TYPE2(Zombie, Rat), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// {5}{B}: Each opponent loses 2 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5") BLACK_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Each opponent loses 2 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEngineRatCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CEngineRatCard::BeforeDrain(CAbilityAction* pAction)
{
	EachOpponentLosesLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CGasGuzzlerCard::CGasGuzzlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gas Guzzler"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		BLACK_MANA_TEXT, Power(2), Life(1))
	, m_Speed(this)
	, m_MaxSpeed(this)
	, m_SacrificeFilter(_T("another creature or Vehicle"), _T("other creatures or Vehicles"),
		new OrCardComparer(new AnyCreatureComparer, new VehicleComparer))
{
	m_SacrificeFilter.AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));

	// Start your engines!

	// This creature enters tapped.
	SetIntoPlayTapped();

	// Max speed - {B}, Sacrifice another creature or Vehicle: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, BLACK_MANA_TEXT, 1));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	m_MaxSpeed.AddTrait(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGastalRaiderCard::CGastalRaiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gastal Raider"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_Speed(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGastalRaiderCard::OnSelected))
{
	// Start your engines!

	// When this creature enters, target opponent reveals their hand. You choose an instant or sorcery card from it. That player
	// discards that card. (as Visage of Dread)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
									 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGastalRaiderCard::BeforeReveal));
		AddAbility(cpAbility.GetPointer());
	}

	// Max speed - This creature gets +1/+1 and has menace.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+1), Life(+1), CreatureKeyword::CantBeBlockedBy1));
		DftSetMaxSpeed(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGastalRaiderCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	CPlayer* pController = pAction->GetController();
	if (!pOpponent || pOpponent == pController)
		return false;

	CardTypeComparer comparer(CardType::Instant | CardType::Sorcery, false);
	CZone* pHand = pOpponent->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (!comparer(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)pOpponent);
	return false;
}

void CGastalRaiderCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pOpponent = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard && pCard->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pOpponent).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CGrimJavelineerCard::CGrimJavelineerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grim Javelineer"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_pPumped(NULL)
	, m_nPumpedTurn(-1)
{
	// Whenever you attack, target attacking creature gets +1/+0 until end of turn. (as "whenever you attack" of Bloomburrow)
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CGrimJavelineerCard::SetAttackContext,
		&CGrimJavelineerCard::BeforePump, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);

	// When that creature dies this turn, surveil 1. (a dies trigger on the pumped creature, checked this turn)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGrimJavelineerCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrimJavelineerCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CGrimJavelineerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return BlbIsAttacking(GetController()) != FALSE;
}

bool CGrimJavelineerCard::BeforePump(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(pCreature, 1, 0);
		m_pPumped = pCreature;
		m_nPumpedTurn = GetGame()->GetGameTurnNumber();
	}
	return false;
}

bool CGrimJavelineerCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pPumped && m_nPumpedTurn == GetGame()->GetGameTurnNumber();
}

bool CGrimJavelineerCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CKalakscionHungerTyrantCard::CKalakscionHungerTyrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kalakscion, Hunger Tyrant"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Crocodile), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(7), Life(2))
{
	// (the card file has no rules text)
}

//____________________________________________________________________________
//
CMutantSurveyorCard::CMutantSurveyorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mutant Surveyor"), CardType::Creature, CREATURE_TYPE2(Mutant, Scout), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_Speed(this)
	, m_MaxSpeed(this)
{
	// Start your engines!

	// {2}: This creature gets +1/+1 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->SetAbilityText(_T("This creature gets +1/+1 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMutantSurveyorCard::BeforePump));
	AddAbility(cpAbility.GetPointer());

	// Max speed - {3}, Exile this card from your graveyard: Draw a card.
	m_MaxSpeed.AddGraveyardDraw();
}

bool CMutantSurveyorCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 1);
	return true;
}

//____________________________________________________________________________
//
CPactdollTerrorCard::CPactdollTerrorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pactdoll Terror"), CardType::_ArtifactCreature, CREATURE_TYPE(Toy), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(4))
{
	// Whenever this creature or another artifact you control enters, each opponent loses 1 life and you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPactdollTerrorCard::SetArtifactContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPactdollTerrorCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CPactdollTerrorCard::SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	// (a crewed Vehicle's IsAlsoA creature isn't a new artifact)
	return pCard && !pCard->GetIsAlsoOf() && pCard->GetCardType().IsArtifact() && pCard->GetController() == GetController();
}

bool CPactdollTerrorCard::BeforeDrain(CAbilityAction* pAction)
{
	EachOpponentLosesLife(this, pAction->GetController(), 1);
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRisenNecroregentCard::CRisenNecroregentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Risen Necroregent"), CardType::Creature, CREATURE_TYPE3(Zombie, Cat, Knight), nID,
		_T("4") BLACK_MANA_TEXT, Power(5), Life(4))
	, m_Speed(this)
{
	// Start your engines!
	// Max speed - At the beginning of your end step, create a 2/2 black Zombie creature token.
	AddStepTrigger(this, NodeId::EndStep, false, &CRisenNecroregentCard::SetEndContext, &CRisenNecroregentCard::BeforeZombie);
}

bool CRisenNecroregentCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return CSpeedSupport::HasMaxSpeed(GetController()) != FALSE;
}

bool CRisenNecroregentCard::BeforeZombie(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ZOMBIE_P_TOKEN_NAME, ZOMBIE_P_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CShefetArchfiendCard::CShefetArchfiendCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shefet Archfiend"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(5))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, all other creatures get -2/-2 until end of turn.
	AddEnterTrigger(this, &CShefetArchfiendCard::BeforeShrink);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CShefetArchfiendCard::BeforeShrink(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard != this && pCard->GetCardType().IsCreature())
				PumpCreature(pCard, -2, -2);
		}
	}
	return true;
}

//____________________________________________________________________________
//
CStreakingOilgorgerCard::CStreakingOilgorgerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Streaking Oilgorger"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("4") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Speed(this)
{
	// Flying, haste
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Start your engines!
	// Max speed - This creature has lifelink. (as Regal Caracal)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
	cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
	DftSetMaxSpeed(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CTheSpeedDemonCard::CTheSpeedDemonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("The Speed Demon"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Demon), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(5))
	, m_Speed(this)
{
	// Flying, trample
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// Start your engines!
	// At the beginning of your end step, you draw X cards and lose X life, where X is your speed.
	AddStepTrigger(this, NodeId::EndStep, false, &CTheSpeedDemonCard::SetEndContext, &CTheSpeedDemonCard::BeforeDraw);
}

bool CTheSpeedDemonCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return true;
}

bool CTheSpeedDemonCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nSpeed = CSpeedSupport::GetSpeed(pController);
	if (nSpeed > 0)
	{
		DrawCards(GetGame(), pController, nSpeed);
		LoseLife(this, pController, nSpeed);
	}
	return true;
}

//____________________________________________________________________________
//
CWickerfolkIndomitableCard::CWickerfolkIndomitableCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wickerfolk Indomitable"), CardType::_ArtifactCreature, CREATURE_TYPE(Scarecrow), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(3))
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false))
{
	// You may cast this card from your graveyard by paying 2 life and sacrificing an artifact or creature in addition to paying its
	// other costs. (a second spell castable only from the graveyard, as Squee, Dubious Monarch)
	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("3") BLACK_MANA_TEXT, TRUE));
	cpSpell->SetGraveyardOnly();
	cpSpell->SetMainSpell(FALSE);
	cpSpell->AddPayLifeDeltaCost(Life(-2));
	cpSpell->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpSpell->SetAbilityText(_T("Casts from your graveyard"));
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CWreckageWickerfolkCard::CWreckageWickerfolkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wreckage Wickerfolk"), CardType::_ArtifactCreature, CREATURE_TYPE(Scarecrow), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(3))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, surveil 2.
	AddEnterTrigger(this, &CWreckageWickerfolkCard::BeforeSurveil);
}

bool CWreckageWickerfolkCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CWretchedDollCard::CWretchedDollCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wretched Doll"), CardType::_ArtifactCreature, CREATURE_TYPE(Toy), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// {B}, {T}: Surveil 1.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLACK_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Surveil 1. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWretchedDollCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CWretchedDollCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CCaelornaCoralTyrantCard::CCaelornaCoralTyrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Caelorna, Coral Tyrant"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Octopus), nID,
		_T("1") BLUE_MANA_TEXT, Power(0), Life(8))
{
	// (the card file has no rules text)
}

//____________________________________________________________________________
//
CDiversionUnitCard::CDiversionUnitCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Diversion Unit"), CardType::_ArtifactCreature, CREATURE_TYPE(Robot), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// {U}, Sacrifice this creature: Counter target instant or sorcery spell unless its controller pays {3}. (as Mana Leak, an ability)
	counted_ptr<CActivatedAbility<CCounterSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CCounterSpell>>(this, BLUE_MANA_TEXT,
			new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)));
	cpAbility->AddSacrificeCost();
	cpAbility->SetCanBeDenied();
	cpAbility->GetDenialCost().SetManaCost(_T("3"));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGlitchGhostSurveyorCard::CGlitchGhostSurveyorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Glitch Ghost Surveyor"), CardType::Creature, CREATURE_TYPE2(Spirit, Scout), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
	, m_Speed(this)
	, m_MaxSpeed(this)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Start your engines!
	// Max speed - {3}, Exile this card from your graveyard: Draw a card.
	m_MaxSpeed.AddGraveyardDraw();
}

//____________________________________________________________________________
//
CGuidelightOptimizerCard::CGuidelightOptimizerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Guidelight Optimizer"), CardType::_ArtifactCreature, CREATURE_TYPE(Robot), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// {T}: Add {U}. Spend this mana only to cast an artifact spell or activate an ability.
	// (partial: the engine can't restrict the use of the mana)
	AddTapManaAbility(this, BLUE_MANA_TEXT);
}

//____________________________________________________________________________
//
CHowlersHeavyCard::CHowlersHeavyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Howler's Heavy"), CardType::Creature, CREATURE_TYPE2(Seal, Pirate), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(4))
{
	// Cycling {1}{U}
	AddCycling(this, _T("1") BLUE_MANA_TEXT);

	// When you cycle this card, target creature or Vehicle an opponent controls gets -3/-0 until end of turn.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenThisCardCycled > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(NewDftCreatureOrVehicleComparer());
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHowlersHeavyCard::BeforeShrink));
	AddAbility(cpAbility.GetPointer());
}

bool CHowlersHeavyCard::BeforeShrink(CAbilityAction* pAction)
{
	DftPumpCreatureOrVehicle(pAction->GetAssociatedCard(), -3, 0);
	return false;
}

//____________________________________________________________________________
//
CKeenBuccaneerCard::CKeenBuccaneerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Keen Buccaneer"), CardType::Creature, CREATURE_TYPE2(Octopus, Pirate), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
	, m_Exhaust(this)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Exhaust - {1}{U}: Draw a card, then discard a card. Put a +1/+1 counter on this creature.
	DftAddExhaustAbility(this, m_Exhaust, _T("1") BLUE_MANA_TEXT,
		_T("Exhaust - Draw a card, then discard a card. Put a +1/+1 counter on this creature. Activates"),
		CAbility::ResolutionStartedCallback(this, &CKeenBuccaneerCard::BeforeLoot));
}

bool CKeenBuccaneerCard::BeforeLoot(CAbilityAction* pAction)
{
	MkmLoot(GetGame(), pAction->GetController());
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CMemoryGuardianCard::CMemoryGuardianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Memory Guardian"), CardType::_ArtifactCreature, CREATURE_TYPE2(Robot, Artificer), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(4))
{
	// Affinity for artifacts (a version of the spell for each reduction)
	AddCountReductionSpells(this, m_Reductions, 4, BLUE_MANA_TEXT, 1, &CountYourArtifacts);

	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CMindspringMerfolkCard::CMindspringMerfolkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mindspring Merfolk"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
	, m_Exhaust(this)
{
	// Exhaust - {X}{U}{U}, {T}: Draw X cards. Put a +1/+1 counter on each Merfolk creature you control.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLUE_MANA_TEXT BLUE_MANA_TEXT));
	cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Exhaust - Draw X cards. Put a +1/+1 counter on each Merfolk creature you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMindspringMerfolkCard::BeforeDraw));
	m_Exhaust.SetExhaustAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CMindspringMerfolkCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = GetX(pAction);
	if (nX > 0)
		DrawCards(GetGame(), pController, nX);

	CreatureTypeComparer merfolk(CREATURE_TYPE(Merfolk), false);
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsCreature() && merfolk(pCard))
			AddPlusCounter(pCard, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CMuYanlingWindRiderCard::CMuYanlingWindRiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mu Yanling, Wind Rider"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Human, Wizard, Pilot), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(4))
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
{
	// When Mu Yanling enters, create a 3/2 colorless Vehicle artifact token with crew 1.
	AddEnterTrigger(this, &CMuYanlingWindRiderCard::BeforeVehicle);

	// Vehicles you control have flying. (the crewed Vehicles: their IsAlsoA creatures)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new DftVehicleCreatureComparer,
				Power(+0), Life(+0), CreatureKeyword::Flying));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever one or more creatures you control with flying deal combat damage to a player, draw a card. (the creatures that deal
	// damage together trigger it once, as Bottomless Pool)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMuYanlingWindRiderCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMuYanlingWindRiderCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMuYanlingWindRiderCard::BeforeVehicle(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Vehicle (A)"), 55335, 1);
	return true;
}

bool CMuYanlingWindRiderCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	if (!pFromCard || pFromCard->GetController() != GetController() || pToPlayer == GetController())
		return false;
	const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pFromCard);
	if (!pCreature || !const_cast<CCreatureCard*>(pCreature)->GetCreatureKeyword()->Flying())
		return false;
	return IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode);
}

bool CMuYanlingWindRiderCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CNimbleThopteristCard::CNimbleThopteristCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nimble Thopterist"), CardType::Creature, CREATURE_TYPE2(Vedalken, Artificer), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, create a 1/1 colorless Thopter artifact creature token with flying.
	AddEnterTrigger(this, &CNimbleThopteristCard::BeforeThopter);
}

bool CNimbleThopteristCard::BeforeThopter(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Thopter (D)"), 55053, 1);
	return true;
}

//____________________________________________________________________________
//
CSabotageStrategistCard::CSabotageStrategistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sabotage Strategist"), CardType::Creature, CREATURE_TYPE2(Vedalken, Ranger), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
	, m_Exhaust(this)
{
	// Flying, vigilance
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever one or more creatures attack you, those creatures get -1/-0 until end of turn. (after the attackers are declared in an
	// opponent's turn: the creatures attacking that opponent controls)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::DeclareAttackersStep2));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSabotageStrategistCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSabotageStrategistCard::BeforeShrink));
		AddAbility(cpAbility.GetPointer());
	}

	// Exhaust - {5}{U}{U}: Put three +1/+1 counters on this creature.
	DftAddExhaustAbility(this, m_Exhaust, _T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT,
		_T("Exhaust - Put three +1/+1 counters on this creature. Activates"),
		CAbility::ResolutionStartedCallback(this, &CSabotageStrategistCard::BeforeCounters));
}

bool CSabotageStrategistCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CPlayer* pActive = GetGame()->GetActivePlayer();
	return pActive && pActive != GetController() && BlbIsAttacking(pActive);
}

bool CSabotageStrategistCard::BeforeShrink(CAbilityAction* pAction)
{
	CPlayer* pActive = GetGame()->GetActivePlayer();
	if (!pActive || pActive == pAction->GetController())
		return true;
	AttackingCreatureComparer attacking;
	CZone* pBattlefield = pActive->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (attacking(pCard))
			PumpCreature(pCard, -1, 0);
	}
	return true;
}

bool CSabotageStrategistCard::BeforeCounters(CAbilityAction* pAction)
{
	AddPlusCounter(this, 3);
	return true;
}

//____________________________________________________________________________
//
CScroungingSkyrayCard::CScroungingSkyrayCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scrounging Skyray"), CardType::Creature, CREATURE_TYPE2(Fish, Pirate), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(2))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever you discard one or more cards, put that many +1/+1 counters on this creature. (one trigger for each card)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CScroungingSkyrayCard::SetDiscardContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CScroungingSkyrayCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CScroungingSkyrayCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
	CCard* pCard, CPlayer* pByPlayer) const
{
	return pPlayer == GetController();
}

bool CScroungingSkyrayCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CSkystreakEngineerCard::CSkystreakEngineerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skystreak Engineer"), CardType::Creature, CREATURE_TYPE2(Human, Pilot), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
	, m_Exhaust(this)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Exhaust - {4}{U}: Put two +1/+1 counters on this creature.
	DftAddExhaustAbility(this, m_Exhaust, _T("4") BLUE_MANA_TEXT, _T("Exhaust - Put two +1/+1 counters on this creature. Activates"),
		CAbility::ResolutionStartedCallback(this, &CSkystreakEngineerCard::BeforeCounters));
}

bool CSkystreakEngineerCard::BeforeCounters(CAbilityAction* pAction)
{
	AddPlusCounter(this, 2);
	return true;
}

//____________________________________________________________________________
//
CSlickImitatorCard::CSlickImitatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Slick Imitator"), CardType::Creature, CREATURE_TYPE(Ooze), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
	, m_Speed(this)
	, m_MaxSpeed(this)
{
	// Start your engines!
	// Max speed - {1}, Sacrifice this creature: Copy target spell you control. You may choose new targets for the copy. (as Kitsa,
	// Otterball Elite)
	counted_ptr<CActivatedAbility<CTargetCopyCastSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetCopyCastSpell>>(this, _T("1"),
			new TrueCardComparer,
			ZoneId::Stack));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	m_MaxSpeed.AddTrait(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CSpikeshellHarrierCard::CSpikeshellHarrierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spikeshell Harrier"), CardType::_ArtifactCreature, CREATURE_TYPE2(Robot, Turtle), nID,
		_T("4") BLUE_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, return target creature or Vehicle an opponent controls to its owner's hand. If that opponent's speed
	// is greater than each other player's speed, reduce that opponent's speed by 1. This effect can't reduce their speed below 1.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSpikeshellHarrierCard::BeforeBounce, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewDftCreatureOrVehicleComparer());
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CSpikeshellHarrierCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (pCard->GetIsAlsoOf())
		pCard = pCard->GetIsAlsoOf();	// a crewed Vehicle: its card
	CPlayer* pOpponent = pCard->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pOpponent).ApplyTo(pCard);

	if (!pOpponent || pOpponent == pAction->GetController())
		return false;
	int nSpeed = CSpeedSupport::GetSpeed(pOpponent);
	if (nSpeed <= 1)
		return false;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pOpponent && CSpeedSupport::GetSpeed(pPlayer) >= nSpeed)
			return false;
	}
	pOpponent->SetSpeed(nSpeed - 1);
	return false;
}

//____________________________________________________________________________
//
CTransitMageCard::CTransitMageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Transit Mage"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
	, m_SearchFilter(_T("an artifact card with mana value 4 or 5"), _T("artifact cards with mana value 4 or 5"),
		new CardTypeComparer(CardType::Artifact, false))
{
	m_SearchFilter.AddComparer(new ConvertedManaCostComparer<std::greater_equal<int>>(4));
	m_SearchFilter.AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(5));

	// When this creature enters, you may search your library for an artifact card with mana value 4 or 5, reveal it, put it into
	// your hand, then shuffle.
	AddEnterTrigger(this, &CTransitMageCard::BeforeSearch, true);
}

bool CTransitMageCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_SearchFilter);
	return true;
}

//____________________________________________________________________________
//
CVnwxtVerboseHostCard::CVnwxtVerboseHostCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vnwxt, Verbose Host"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Homunculus), nID,
		_T("1") BLUE_MANA_TEXT, Power(0), Life(4))
	, m_Speed(this)
{
	// Start your engines!

	// You have no maximum hand size.
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::NoMaximumHandSize));
	cpAbility->SetAffectControllerOnly();
	AddAbility(cpAbility.GetPointer());

	// Max speed - If you would draw a card, draw two cards instead.
	// Not implemented: the engine has no draw replacement effects.
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): "X is your speed" with a static ability for each point (the ability works while the controller's speed is at
// least nSpeed)
static void DftSetSpeedAtLeast(CEnchantment* pAbility, int nSpeed)
{
	pAbility->SetConditionWork();
	pAbility->SetConditionCheckSpeed();
	pAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	pAbility->SetConditionValue(nSpeed);
}

//____________________________________________________________________________
//
CAatchikEmeraldRadianCard::CAatchikEmeraldRadianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Aatchik, Emerald Radian"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Insect, Druid), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// When Aatchik enters, create a 1/1 green Insect creature token for each artifact and/or creature card in your graveyard.
	AddEnterTrigger(this, &CAatchikEmeraldRadianCard::BeforeInsects);

	// Whenever another Insect you control dies, put a +1/+1 counter on Aatchik. Each opponent loses 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAatchikEmeraldRadianCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAatchikEmeraldRadianCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CAatchikEmeraldRadianCard::BeforeInsects(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nCount = 0;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (pGraveyard->GetAt(i)->GetCardType().IsArtifact() || pGraveyard->GetAt(i)->GetCardType().IsCreature())
			++nCount;
	if (nCount > 0)
		CreateTokens(GetGame(), pController, _T("Insect (J)"), 55080, nCount);
	return true;
}

bool CAatchikEmeraldRadianCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this || !pCard->GetCardType().IsCreature() || pCard->GetController() != GetController())
		return false;
	return CreatureTypeComparer(CREATURE_TYPE(Insect), false)(pCard);
}

bool CAatchikEmeraldRadianCard::BeforeDrain(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	EachOpponentLosesLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBoomScholarCard::CBoomScholarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Boom Scholar"), CardType::Creature, CREATURE_TYPE2(Goblin, Advisor), nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Exhaust(this)
{
	// Exhaust abilities of other permanents you control cost {2} less to activate.
	// Not implemented: the engine can't reduce the cost of other cards' abilities.

	// Exhaust - {4}{R}{G}: Creatures and Vehicles you control gain trample until end of turn. Put two +1/+1 counters on this creature.
	DftAddExhaustAbility(this, m_Exhaust, _T("4") RED_MANA_TEXT GREEN_MANA_TEXT,
		_T("Exhaust - Creatures and Vehicles you control gain trample until end of turn. Put two +1/+1 counters on this creature. Activates"),
		CAbility::ResolutionStartedCallback(this, &CBoomScholarCard::BeforeTrample));
}

bool CBoomScholarCard::BeforeTrample(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsCreature() || CCrewSupport::Find(pCard))
			DftGainCreatureKeyword(pCard, CreatureKeyword::Trample);
	}
	AddPlusCounter(this, 2);
	return true;
}

//____________________________________________________________________________
//
CBrightglassGearhulkCard::CBrightglassGearhulkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brightglass Gearhulk"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		GREEN_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
	, m_SearchFilter(_T("an artifact, creature, or enchantment card with mana value 1 or less"),
		_T("artifact, creature, or enchantment cards with mana value 1 or less"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature | CardType::_Enchantment, false))
{
	m_SearchFilter.AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(1));

	// First strike, trample
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, you may search your library for up to two artifact, creature, and/or enchantment cards with mana
	// value 1 or less, reveal them, put them into your hand, then shuffle.
	AddEnterTrigger(this, &CBrightglassGearhulkCard::BeforeSearch, true);
}

bool CBrightglassGearhulkCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 2, &m_SearchFilter);
	return true;
}

//____________________________________________________________________________
//
CCaptainHowlerSeaScourgeCard::CCaptainHowlerSeaScourgeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Captain Howler, Sea Scourge"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Shark, Pirate), nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT, Power(5), Life(4))
	, m_Ward(this)
	, m_pPumped(NULL)
	, m_nPumpedTurn(-1)
{
	// Ward-{2}, Pay 2 life.
	m_Ward.SetManaCost(_T("2"));
	m_Ward.SetLifeCost(2);

	// Whenever you discard one or more cards, target creature gets +2/+0 until end of turn for each card discarded this way. (one
	// trigger for each card)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCaptainHowlerSeaScourgeCard::SetDiscardContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCaptainHowlerSeaScourgeCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever that creature deals combat damage to a player this turn, you draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCaptainHowlerSeaScourgeCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCaptainHowlerSeaScourgeCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCaptainHowlerSeaScourgeCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
	CCard* pCard, CPlayer* pByPlayer) const
{
	return pPlayer == GetController();
}

bool CCaptainHowlerSeaScourgeCard::BeforePump(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(pCreature, 2, 0);
		m_pPumped = pCreature;
		m_nPumpedTurn = GetGame()->GetGameTurnNumber();
	}
	return false;
}

bool CCaptainHowlerSeaScourgeCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	return pFromCard && pFromCard == m_pPumped && m_nPumpedTurn == GetGame()->GetGameTurnNumber();
}

bool CCaptainHowlerSeaScourgeCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCaradoraHeartofAlacriaCard::CCaradoraHeartofAlacriaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Caradora, Heart of Alacria"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(2))
	, m_SearchFilter(_T("a Mount or Vehicle card"), _T("Mount or Vehicle cards"), new DftMountOrVehicleComparer)
{
	// When Caradora enters, you may search your library for a Mount or Vehicle card, reveal it, put it into your hand, then shuffle.
	AddEnterTrigger(this, &CCaradoraHeartofAlacriaCard::BeforeSearch, true);

	// If one or more +1/+1 counters would be put on a creature or Vehicle you control, that many plus one +1/+1 counters are put on it
	// instead.
	// Not implemented: the engine has no replacement effects on counters.
}

bool CCaradoraHeartofAlacriaCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_SearchFilter);
	return true;
}

//____________________________________________________________________________
//
CCloudspireCoordinatorCard::CCloudspireCoordinatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cloudspire Coordinator"), CardType::Creature, CREATURE_TYPE2(Human, Pilot), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(1))
	, m_nEnteredTurn(-1)
	, m_nEntered(0)
{
	// When this creature enters, scry 2.
	AddEnterTrigger(this, &CCloudspireCoordinatorCard::BeforeScry);

	// (counts the Mounts and/or Vehicles that enter under your control this turn while this creature is on the battlefield, as
	// Fraying Sanity: the context function counts them and doesn't trigger)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCloudspireCoordinatorCard::SetEnteredContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Create X 1/1 colorless Pilot creature tokens, where X is the number of Mounts and/or Vehicles that entered the battlefield
	// under your control this turn. The tokens have "This token saddles Mounts and crews Vehicles as though its power were 2 greater."
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Create a Pilot token for each Mount and/or Vehicle that entered under your control this turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCloudspireCoordinatorCard::BeforePilots));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCloudspireCoordinatorCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CCloudspireCoordinatorCard::SetEnteredContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard->GetIsAlsoOf() || pCard->GetController() != GetController())
		return false;
	if (!DftMountOrVehicleComparer()(pCard))
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nEnteredTurn != nTurn)
	{
		m_nEnteredTurn = nTurn;
		m_nEntered = 0;
	}
	++m_nEntered;
	return false;
}

bool CCloudspireCoordinatorCard::BeforePilots(CAbilityAction* pAction)
{
	int nCount = m_nEnteredTurn == GetGame()->GetGameTurnNumber() ? m_nEntered : 0;
	if (nCount > 0)
		CreateTokens(GetGame(), pAction->GetController(), _T("Pilot (B)"), 55334, nCount);
	return true;
}

//____________________________________________________________________________
//
CCoalstokeGearhulkCard::CCoalstokeGearhulkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Coalstoke Gearhulk"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT, Power(5), Life(4))
{
	// Menace, deathtouch
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When this creature enters, put target creature card with mana value 4 or less from a graveyard onto the battlefield under your
	// control with a finality counter on it. That creature gains menace, deathtouch, and haste. At the beginning of your next end
	// step, exile that creature. (partial: no finality counter; as Ashnod's Harvester for the graveyard target)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCoalstokeGearhulkCard::BeforeReanimate, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(4));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
}

bool CCoalstokeGearhulkCard::BeforeReanimate(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, FALSE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	if (CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard))
	{
		pCreature->GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
		pCreature->GetCreatureKeyword()->AddHaste(FALSE);
		pCreature->GetCardKeyword()->AddDeathtouch(FALSE);
	}

	// At the beginning of your next end step, exile that creature. (as Explosive Getaway)
	CScheduledCardModifier pModifier = CScheduledCardModifier(GetGame(),
		new CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others),
		TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
	pModifier.ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CEmbalmedAscendantCard::CEmbalmedAscendantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Embalmed Ascendant"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(2))
	, m_Speed(this)
{
	// Start your engines!

	// When this creature enters, create a 2/2 black Zombie creature token.
	AddEnterTrigger(this, &CEmbalmedAscendantCard::BeforeZombie);

	// Max speed - Whenever a creature you control dies, each opponent loses 1 life and you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEmbalmedAscendantCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEmbalmedAscendantCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CEmbalmedAscendantCard::BeforeZombie(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ZOMBIE_P_TOKEN_NAME, ZOMBIE_P_TOKEN_ID, 1);
	return true;
}

bool CEmbalmedAscendantCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard->GetCardType().IsCreature() && pCard->GetController() == GetController() &&
		CSpeedSupport::HasMaxSpeed(GetController());
}

bool CEmbalmedAscendantCard::BeforeDrain(CAbilityAction* pAction)
{
	EachOpponentLosesLife(this, pAction->GetController(), 1);
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFarFortuneEndBossCard::CFarFortuneEndBossCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Far Fortune, End Boss"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Mercenary), nID,
		_T("2") BLACK_MANA_TEXT RED_MANA_TEXT, Power(4), Life(5))
	, m_Speed(this)
{
	// Start your engines!

	// Whenever you attack, Far Fortune deals 1 damage to each opponent.
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CFarFortuneEndBossCard::SetAttackContext, &CFarFortuneEndBossCard::BeforeDamage);

	// Max speed - If a source you control would deal damage to an opponent or a permanent an opponent controls, it deals that much
	// damage plus 1 instead.
	// Not implemented: the engine has no damage replacement effects.
}

bool CFarFortuneEndBossCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return BlbIsAttacking(GetController()) != FALSE;
}

bool CFarFortuneEndBossCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFearlessSwashbucklerCard::CFearlessSwashbucklerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fearless Swashbuckler"), CardType::Creature, CREATURE_TYPE2(Fish, Pirate), nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Vehicles you control have haste. (the crewed Vehicles: their IsAlsoA creatures)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new DftVehicleCreatureComparer,
				Power(+0), Life(+0), CreatureKeyword::Haste));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you attack, if a Pirate and a Vehicle attacked this combat, draw three cards, then discard two cards.
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CFearlessSwashbucklerCard::SetAttackContext,
		&CFearlessSwashbucklerCard::BeforeLoot);
}

bool CFearlessSwashbucklerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	AttackingCreatureComparer attacking;
	CreatureTypeComparer pirate(CREATURE_TYPE(Pirate), false);
	BOOL bPirate = FALSE;
	BOOL bVehicle = FALSE;
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!attacking(pCard))
			continue;
		if (pirate(pCard))
			bPirate = TRUE;
		if (pCard->GetIsAlsoOf() && CCrewSupport::Find(pCard->GetIsAlsoOf()))
			bVehicle = TRUE;
	}
	return bPirate && bVehicle;
}

bool CFearlessSwashbucklerCard::BeforeLoot(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	DiscardCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CGastalThrillseekerCard::CGastalThrillseekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gastal Thrillseeker"), CardType::Creature, CREATURE_TYPE2(Lizard, Berserker), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, Power(2), Life(3))
	, m_Speed(this)
{
	// Start your engines!

	// When this creature enters, it deals 1 damage to target opponent and you gain 1 life. (as Visage of Dread for the target)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
									 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGastalThrillseekerCard::BeforeDamage));
		cpAbility->AddAbilityTag(AbilityTag::DamageSource);
		AddAbility(cpAbility.GetPointer());
	}

	// Max speed - This creature has deathtouch and haste.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+0), Life(+0), CreatureKeyword::Haste));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Deathtouch);
		cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
		DftSetMaxSpeed(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGastalThrillseekerCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent && pOpponent != pAction->GetController())
		DealDamageToPlayer(this, pOpponent, 1);
	GainLife(this, pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CKetramosetheNewDawnCard::CKetramosetheNewDawnCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ketramose, the New Dawn"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
{
	// Menace, lifelink, indestructible
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
	GetCardKeyword()->AddIndestructible(FALSE);

	// Ketramose can't attack or block unless there are seven or more cards in exile. (it can't while there are six or fewer, as
	// Hazoret the Fervent)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+0), Life(+0), CreatureKeyword::CantAttack | CreatureKeyword::CantBlock));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new TrueCardComparer);
		cpAbility->SetConditionCheckZone(ZoneId::Exile);
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckAllPlayers);
		cpAbility->SetConditionIsMaximum();
		cpAbility->SetConditionValue(6);
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever one or more cards are put into exile from graveyards and/or the battlefield during your turn, you draw a card and lose
	// 1 life. (the cards exiled together trigger it once)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	ZoneId from[] = { ZoneId::Graveyard, ZoneId::Battlefield };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, from[i], ZoneId::Exile));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKetramosetheNewDawnCard::SetExiledContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKetramosetheNewDawnCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKetramosetheNewDawnCard::SetExiledContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard->GetIsAlsoOf() || GetGame()->GetActivePlayer() != GetController())
		return false;
	return IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode);
}

bool CKetramosetheNewDawnCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKolodinTriumphCasterCard::CKolodinTriumphCasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kolodin, Triumph Caster"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Pilot), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Mounts and Vehicles you control have haste. (the crewed Vehicles: their IsAlsoA creatures)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new DftMountOrVehicleCreatureComparer,
				Power(+0), Life(+0), CreatureKeyword::Haste));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a Mount you control enters, it becomes saddled until end of turn.
	// Whenever a Vehicle you control enters, it becomes an artifact creature until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKolodinTriumphCasterCard::SetEnteredContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKolodinTriumphCasterCard::BeforeSaddle));
	AddAbility(cpAbility.GetPointer());
}

bool CKolodinTriumphCasterCard::SetEnteredContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard->GetIsAlsoOf() || pCard->GetController() != GetController() || !DftMountOrVehicleComparer()(pCard))
		return false;
	m_Entered.push_back(pCard);
	return true;
}

bool CKolodinTriumphCasterCard::BeforeSaddle(CAbilityAction* pAction)
{
	if (m_Entered.empty())
		return true;
	CCard* pCard = m_Entered.front();
	m_Entered.pop_front();
	if (pCard->GetZoneId() == ZoneId::Battlefield)
		DftSaddleOrAnimate(pCard, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLagorinSoulofAlacriaCard::CLagorinSoulofAlacriaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lagorin, Soul of Alacria"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Beast, Mount), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(1), Life(1))
	, m_Saddle(this)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever Lagorin attacks while saddled, put a +1/+1 counter on each of up to two target Mounts and/or Vehicles.
	CTargeting* pTargeting = OtjAddSaddledAttackTargetTrigger(this, &CLagorinSoulofAlacriaCard::SetSaddledContext,
		&CLagorinSoulofAlacriaCard::BeforeCounters, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new DftMountOrVehicleComparer);
	pTargeting->SetSubjectCount(0, 2);

	// Saddle 1
	m_Saddle.AddSaddleAbility(1);
}

bool CLagorinSoulofAlacriaCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CLagorinSoulofAlacriaCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetAnyCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetIsAlsoOf())
			pCard = pCard->GetIsAlsoOf();	// a crewed Vehicle: the counter goes on its card
		AddPlusCounter(pCard, 1);
	}
	return false;
}

//____________________________________________________________________________
//
CLootthePathfinderCard::CLootthePathfinderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Loot, the Pathfinder"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Beast, Noble), nID,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(4))
	, m_Exhaust(this)
{
	// Double strike, vigilance, haste
	GetCreatureKeyword()->AddDoubleStrike(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// (partial: the card has only one exhaust mark, so activating one of its exhaust abilities exhausts all of them)

	// Exhaust - {G}, {T}: Add three mana of any one color. (an ability that uses the stack, one for each color)
	LPCTSTR texts[] = { _T("Exhaust - Add {W}{W}{W}. Activates"), _T("Exhaust - Add {U}{U}{U}. Activates"),
		_T("Exhaust - Add {B}{B}{B}. Activates"), _T("Exhaust - Add {R}{R}{R}. Activates"), _T("Exhaust - Add {G}{G}{G}. Activates") };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, GREEN_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(texts[i]);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLootthePathfinderCard::BeforeMana));
		m_Exhaust.SetExhaustAbility(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
		m_pManaAbilities[i] = cpAbility.GetPointer();
	}

	// Exhaust - {U}, {T}: Draw three cards.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLUE_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Exhaust - Draw three cards. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLootthePathfinderCard::BeforeDraw));
		m_Exhaust.SetExhaustAbility(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}

	// Exhaust - {R}, {T}: Loot deals 3 damage to any target.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), TRUE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(_T("Exhaust - Loot deals 3 damage to any target. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLootthePathfinderCard::BeforeDamage));
		cpAbility->AddAbilityTag(AbilityTag::DamageSource);
		m_Exhaust.SetExhaustAbility(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
}

bool CLootthePathfinderCard::BeforeMana(CAbilityAction* pAction)
{
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		if (m_pManaAbilities[i] != pAction->GetAbility())
			continue;
		CManaPoolModifier modifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(mana[i]));
		for (int n = 0; n < 3; ++n)
			modifier.ApplyTo(pAction->GetController());
	}
	return true;
}

bool CLootthePathfinderCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

bool CLootthePathfinderCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 3);
	return false;
}

//____________________________________________________________________________
//
CMendicantCoreGuidelightCard::CMendicantCoreGuidelightCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mendicant Core, Guidelight"), CardType::_ArtifactCreature | CardType::Legendary, CREATURE_TYPE(Robot), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(0), Life(3))
	, m_Speed(this)
{
	// Mendicant Core's power is equal to the number of artifacts you control. (as Nim Shrieker in Mirrodin)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
			ZoneId::Battlefield,
			new CardTypeComparer(CardType::Artifact, false)));
	cpAbility->SetChangePowerOnly();
	AddAbility(cpAbility.GetPointer());

	// Start your engines!
	// Max speed - Whenever you cast an artifact spell, you may pay {1}. If you do, copy it.
	// Not implemented: the engine can't copy permanent spells.
}

//____________________________________________________________________________
//
COildeepGearhulkCard::COildeepGearhulkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Oildeep Gearhulk"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		BLUE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
	, m_Ward(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &COildeepGearhulkCard::OnSelected))
{
	// Lifelink, ward {1}
	GetCardKeyword()->AddLifelink(FALSE);
	m_Ward.SetManaCost(_T("1"));

	// When this creature enters, look at target player's hand. You may choose a card from it. If you do, that player discards that
	// card, then draws a card. (as Visage of Dread)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COildeepGearhulkCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool COildeepGearhulkCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;

	CZone* pHand = pPlayer->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't choose a card");
		entries.push_back(entry);
	}
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.size() > 1)
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pPlayer);
	return false;
}

void COildeepGearhulkCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pPlayer = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || !pCard || pCard->GetZoneId() != ZoneId::Hand)
			continue;
		CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pPlayer).ApplyTo(pCard);
		DrawCards(GetGame(), pPlayer, 1);
	}
}

//____________________________________________________________________________
//
CPyrewoodGearhulkCard::CPyrewoodGearhulkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pyrewood Gearhulk"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(7))
{
	// Vigilance, menace
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, other creatures you control get +2/+2 and gain vigilance and menace until end of turn. Damage can't
	// be prevented this turn. (partial: the damage can still be prevented)
	AddEnterTrigger(this, &CPyrewoodGearhulkCard::BeforePump);
}

bool CPyrewoodGearhulkCard::BeforePump(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard != this && pCard->GetCardType().IsCreature())
			PumpCreature(pCard, 2, 2, CreatureKeyword::Vigilance | CreatureKeyword::CantBeBlockedBy1);
	}
	return true;
}

//____________________________________________________________________________
//
CRedshiftRocketeerChiefCard::CRedshiftRocketeerChiefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Redshift, Rocketeer Chief"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Goblin, Pilot), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(3))
	, m_Exhaust(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRedshiftRocketeerChiefCard::OnSelected))
	, m_PermanentFilter(_T("a permanent card"), _T("permanent cards"), NewPermanentCardComparer())
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {T}: Add X mana of any one color, where X is Redshift's power. Spend this mana only to activate abilities. (as Elvish Archdruid,
	// one ability for each color; partial: the engine can't restrict the use of the mana)
	LPCTSTR texts[] = { _T("add {W} to your mana pool for each point of power with"), _T("add {U} to your mana pool for each point of power with"),
		_T("add {B} to your mana pool for each point of power with"), _T("add {R} to your mana pool for each point of power with"),
		_T("add {G} to your mana pool for each point of power with") };
	CAbility::ResolutionStartedCallback callbacks[] = {
		CAbility::ResolutionStartedCallback(this, &CRedshiftRocketeerChiefCard::BeforeWhite),
		CAbility::ResolutionStartedCallback(this, &CRedshiftRocketeerChiefCard::BeforeBlue),
		CAbility::ResolutionStartedCallback(this, &CRedshiftRocketeerChiefCard::BeforeBlack),
		CAbility::ResolutionStartedCallback(this, &CRedshiftRocketeerChiefCard::BeforeRed),
		CAbility::ResolutionStartedCallback(this, &CRedshiftRocketeerChiefCard::BeforeGreen) };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(texts[i]);
		cpAbility->SetResolutionStartedCallback(callbacks[i]);
		AddAbility(cpAbility.GetPointer());
	}

	// Exhaust - {10}{R}{G}: Put any number of permanent cards from your hand onto the battlefield.
	DftAddExhaustAbility(this, m_Exhaust, _T("10") RED_MANA_TEXT GREEN_MANA_TEXT,
		_T("Exhaust - Put any number of permanent cards from your hand onto the battlefield. Activates"),
		CAbility::ResolutionStartedCallback(this, &CRedshiftRocketeerChiefCard::BeforePut));
}

void CRedshiftRocketeerChiefCard::AddPowerMana(CPlayer* pController, LPCTSTR strMana)
{
	int nPower = GetZoneId() == ZoneId::Battlefield ? (int)GetPower() : 0;
	CManaPoolModifier modifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(strMana));
	for (int i = 0; i < nPower; ++i)
		modifier.ApplyTo(pController);
}

bool CRedshiftRocketeerChiefCard::BeforeWhite(CAbilityAction* pAction) { AddPowerMana(pAction->GetController(), WHITE_MANA_TEXT); return true; }
bool CRedshiftRocketeerChiefCard::BeforeBlue(CAbilityAction* pAction) { AddPowerMana(pAction->GetController(), BLUE_MANA_TEXT); return true; }
bool CRedshiftRocketeerChiefCard::BeforeBlack(CAbilityAction* pAction) { AddPowerMana(pAction->GetController(), BLACK_MANA_TEXT); return true; }
bool CRedshiftRocketeerChiefCard::BeforeRed(CAbilityAction* pAction) { AddPowerMana(pAction->GetController(), RED_MANA_TEXT); return true; }
bool CRedshiftRocketeerChiefCard::BeforeGreen(CAbilityAction* pAction) { AddPowerMana(pAction->GetController(), GREEN_MANA_TEXT); return true; }

bool CRedshiftRocketeerChiefCard::BeforePut(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (!m_PermanentFilter.IsCardIncluded(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pController);
	return true;
}

void CRedshiftRocketeerChiefCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard && pCard->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CRiptideGearhulkCard::CRiptideGearhulkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Riptide Gearhulk"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(5))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Prowess
	AddProwess(this);

	// When this creature enters, for each opponent, put up to one target nonland permanent that player controls into its owner's
	// library third from the top. (two players: up to one target nonland permanent an opponent controls)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRiptideGearhulkCard::BeforeTuck, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CRiptideGearhulkCard::BeforeTuck(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (pCard->GetIsAlsoOf())
		pCard = pCard->GetIsAlsoOf();	// a crewed Vehicle: its card
	PutThirdFromTop(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CSabSunenLuxaEmbodiedCard::CSabSunenLuxaEmbodiedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sab-Sunen, Luxa Embodied"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("3") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(6))
{
	// Reach, trample, indestructible
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCardKeyword()->AddIndestructible(FALSE);

	// Sab-Sunen can't attack or block unless it has an even number of counters on it. (it can't while it has an odd number)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new DftOddCountersComparer),
				Power(+0), Life(+0), CreatureKeyword::CantAttack | CreatureKeyword::CantBlock));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your first main phase, put a +1/+1 counter on Sab-Sunen. Then if it has an odd number of counters on it,
	// draw two cards. (as Karn, Legacy Reforged)
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CSabSunenLuxaEmbodiedCard::SetMainContext, &CSabSunenLuxaEmbodiedCard::BeforeCounter);
}

bool CSabSunenLuxaEmbodiedCard::SetMainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->IsFirstMainPhase() != FALSE;
}

bool CSabSunenLuxaEmbodiedCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	AddPlusCounter(this, 1);
	if (GetCounterContainer()->GetTotalCount() % 2 == 1)
		DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CSamuttheDrivingForceCard::CSamuttheDrivingForceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Samut, the Driving Force"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Human, Warrior, Cleric), nID,
		_T("3") RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(5))
	, m_Speed(this)
{
	// First strike, vigilance, haste
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Start your engines!
	for (int nSpeed = 1; nSpeed <= 4; ++nSpeed)
	{
		// Other creatures you control get +X/+0, where X is your speed. (+1/+0 for each point of speed)
		{
			counted_ptr<CPwrTghAttrEnchantment> cpAbility(
				::CreateObject<CPwrTghAttrEnchantment>(this,
					new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))),
					Power(+1), Life(+0)));
			cpAbility->SetAffectControllerCardsOnly();
			DftSetSpeedAtLeast(cpAbility.GetPointer(), nSpeed);
			AddAbility(cpAbility.GetPointer());
		}

		// Noncreature spells you cast cost {X} less to cast, where X is your speed. ({1} less for each point of speed)
		{
			counted_ptr<CConsLessManaEnchantment> cpAbility(
				::CreateObject<CConsLessManaEnchantment>(this,
					new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
						new NegateCardComparer(new AnyCreatureComparer)),
					_T("1")));
			cpAbility->SetAffectControllerCardsOnly();
			DftSetSpeedAtLeast(cpAbility.GetPointer(), nSpeed);
			AddAbility(cpAbility.GetPointer());
		}
	}
}

//____________________________________________________________________________
//
CSitaVarmaMaskedRacerCard::CSitaVarmaMaskedRacerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sita Varma, Masked Racer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Rogue), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3))
	, m_Exhaust(this)
{
	// Exhaust - {X}{G}{G}{U}: Put X +1/+1 counters on Sita Varma. Then you may have the base power and toughness of each other
	// creature you control become equal to Sita Varma's power until end of turn. (partial: only the counters)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, GREEN_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT));
	cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpAbility->SetAbilityText(_T("Exhaust - Put X +1/+1 counters on Sita Varma. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSitaVarmaMaskedRacerCard::BeforeCounters));
	m_Exhaust.SetExhaustAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CSitaVarmaMaskedRacerCard::BeforeCounters(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
		AddPlusCounter(this, nX);
	return true;
}

//____________________________________________________________________________
//
CSkyserpentSeekerCard::CSkyserpentSeekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skyserpent Seeker"), CardType::Creature, CREATURE_TYPE(Snake), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(1), Life(1))
	, m_Exhaust(this)
{
	// Flying, deathtouch
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Exhaust - {4}: Reveal cards from the top of your library until you reveal two land cards. Put those land cards onto the
	// battlefield tapped and the rest on the bottom of your library in a random order. Put a +1/+1 counter on this creature.
	DftAddExhaustAbility(this, m_Exhaust, _T("4"),
		_T("Exhaust - Reveal cards until two lands and put them onto the battlefield tapped. Put a +1/+1 counter on this creature. Activates"),
		CAbility::ResolutionStartedCallback(this, &CSkyserpentSeekerCard::BeforeReveal));
}

bool CSkyserpentSeekerCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);

	CCountedCardContainer lands;
	CCountedCardContainer rest;
	for (int i = pLibrary->GetSize() - 1; i >= 0 && lands.GetSize() < 2; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (pCard->GetCardType().IsLand())
			lands.AddCard(pCard, CardPlacement::Top);
		else
			rest.AddCard(pCard, CardPlacement::Top);
	}

	for (int i = 0; i < lands.GetSize(); ++i)
	{
		CCard* pLand = lands.GetAt(i);
		CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pLand);
		if (pLand->GetZoneId() == ZoneId::Battlefield && !pLand->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(pLand);
	}
	PutOnBottomRandomly(pController, rest);

	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CVeteranBeastriderCard::CVeteranBeastriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Veteran Beastrider"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(4))
{
	// At the beginning of your end step, untap each creature you control.
	AddStepTrigger<CVeteranBeastriderCard>(this, NodeId::EndStep, false, NULL, &CVeteranBeastriderCard::BeforeUntap);

	// {2}{G}{W}: Creatures you control get +1/+1 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Creatures you control get +1/+1 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVeteranBeastriderCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CVeteranBeastriderCard::BeforeUntap(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsCreature() && pCard->GetOrientation()->IsTapped())
			CCardOrientationModifier(FALSE).ApplyTo(pCard);
	}
	return true;
}

bool CVeteranBeastriderCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1);
	return true;
}

//____________________________________________________________________________
//
CWinterCursedRiderCard::CWinterCursedRiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Winter, Cursed Rider"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(2))
	, m_Ward(this)
	, m_Exhaust(this)
	, m_ArtifactCardFilter(_T("an artifact card"), _T("artifact cards"), new CardTypeComparer(CardType::Artifact, false))
{
	// Ward-Pay 2 life.
	m_Ward.SetLifeCost(2);

	// Artifacts you control have "Ward-Pay 2 life."
	// Not implemented: the engine can't grant ward to other permanents.

	// Exhaust - {2}{U}{B}, {T}, Exile X artifact cards from your graveyard: Each other nonartifact creature gets -X/-X until end of
	// turn. (an exhaust ability for each X from 1 to 7; they share the exhaust mark)
	for (int nX = 1; nX <= 7; ++nX)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddExileGraveyardCardCost(nX, &m_ArtifactCardFilter);
		CString strText;
		strText.Format(_T("Exhaust - Exile %d artifact cards from your graveyard: each other nonartifact creature gets -%d/-%d. Activates"),
			nX, nX, nX);
		cpAbility->SetAbilityText(strText);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWinterCursedRiderCard::BeforeShrink));
		m_Exhaust.SetExhaustAbility(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
		m_pAbilities[nX - 1] = cpAbility.GetPointer();
	}
}

bool CWinterCursedRiderCard::BeforeShrink(CAbilityAction* pAction)
{
	int nX = 0;
	for (int i = 0; i < 7; ++i)
		if (m_pAbilities[i] == pAction->GetAbility())
			nX = i + 1;
	if (nX == 0)
		return true;

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard != this && pCard->GetCardType().IsCreature() && !pCard->GetCardType().IsArtifact())
				PumpCreature(pCard, -nX, -nX);
		}
	}
	return true;
}

//____________________________________________________________________________
//
CZahurGlorysPastCard::CZahurGlorysPastCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zahur, Glory's Past"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Zombie, Cat, Warrior), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(2))
	, m_Speed(this)
	, m_SacrificeFilter(_T("another creature"), _T("other creatures"), new AnyCreatureComparer)
{
	m_SacrificeFilter.AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));

	// Start your engines!

	// Sacrifice another creature: Surveil 1. Activate only once each turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->SetMaxTurnUsageCount(1);
		cpAbility->SetAbilityText(_T("Surveil 1. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZahurGlorysPastCard::BeforeSurveil));
		AddAbility(cpAbility.GetPointer());
	}

	// Max speed - Whenever a nontoken creature you control dies, create a tapped 2/2 black Zombie creature token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CZahurGlorysPastCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZahurGlorysPastCard::BeforeZombie));
	AddAbility(cpAbility.GetPointer());
}

bool CZahurGlorysPastCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

bool CZahurGlorysPastCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard->GetCardType().IsCreature() && !pCard->GetCardType().IsToken() &&
		pCard->GetController() == GetController() && CSpeedSupport::HasMaxSpeed(GetController());
}

bool CZahurGlorysPastCard::BeforeZombie(CAbilityAction* pAction)
{
	CCountedCardContainer created;
	CTokenCreationModifier(GetGame(), ZOMBIE_P_TOKEN_NAME, ZOMBIE_P_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &created)
		.ApplyTo(pAction->GetController());
	for (int i = 0; i < created.GetSize(); ++i)
		if (created.GetAt(i)->GetZoneId() == ZoneId::Battlefield && !created.GetAt(i)->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(created.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CAetherjacketCard::CAetherjacketCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Aetherjacket"), CardType::_ArtifactCreature, CREATURE_TYPE(Thopter), nID,
		_T("3"), Power(2), Life(1))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {2}, {T}, Sacrifice this creature: Destroy another target artifact. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this, _T("2"),
			new CardTypeComparer(CardType::Artifact, false),
			ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	SetSorcerySpeed(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CCameraLauncherCard::CCameraLauncherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Camera Launcher"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("3"), Power(2), Life(2))
	, m_Exhaust(this)
{
	// Exhaust - {3}: Put a +1/+1 counter on this creature. Create a 1/1 colorless Thopter artifact creature token with flying.
	DftAddExhaustAbility(this, m_Exhaust, _T("3"),
		_T("Exhaust - Put a +1/+1 counter on this creature and create a 1/1 Thopter token with flying. Activates"),
		CAbility::ResolutionStartedCallback(this, &CCameraLauncherCard::BeforeThopter));
}

bool CCameraLauncherCard::BeforeThopter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	CreateTokens(GetGame(), pAction->GetController(), _T("Thopter (D)"), 55053, 1);
	return true;
}

//____________________________________________________________________________
//
CPitAutomatonCard::CPitAutomatonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pit Automaton"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("2"), Power(0), Life(4))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// {T}: Add {C}{C}. Spend this mana only to activate abilities. (partial: the engine can't restrict the use of the mana)
	AddTapManaAbility(this, _T("2"));

	// {2}, {T}: When you next activate an exhaust ability that isn't a mana ability this turn, copy it.
	// Not implemented: the engine can't copy activated abilities.
}

//____________________________________________________________________________
//
CTicketTortoiseCard::CTicketTortoiseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ticket Tortoise"), CardType::_ArtifactCreature, CREATURE_TYPE(Turtle), nID,
		_T("2"), Power(3), Life(1))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// When this creature enters, if an opponent controls more lands than you, you create a Treasure token. (checked on resolution)
	AddEnterTrigger(this, &CTicketTortoiseCard::BeforeTreasure);
}

bool CTicketTortoiseCard::BeforeTreasure(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pLands = CCardFilter::GetFilter(_T("lands"));
	int nLands = pLands->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pController && pLands->CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > nLands)
		{
			CreateTreasure(GetGame(), pController, 1);
			break;
		}
	}
	return true;
}

//____________________________________________________________________________
//
CWalkingSarcophagusCard::CWalkingSarcophagusCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Walking Sarcophagus"), CardType::_ArtifactCreature, CREATURE_TYPE2(Zombie, Cat), nID,
		_T("2"), Power(2), Life(1))
	, m_Speed(this)
{
	// Start your engines!
	// Max speed - This creature gets +1/+2.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+1), Life(+2)));
	DftSetMaxSpeed(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CWreckRemoverCard::CWreckRemoverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wreck Remover"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("4"), Power(3), Life(4))
{
	// Whenever this creature enters or attacks, exile up to one target card from a graveyard. You gain 1 life. (as Ashnod's Harvester)
	{
		CTargeting* pTargeting = AddEnterTargetTrigger(this, &CWreckRemoverCard::BeforeExile, false, Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
		pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
		pTargeting->SetSubjectCount(0, 1);
	}
	{
		CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CWreckRemoverCard::BeforeExile, Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
		pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
		pTargeting->SetSubjectCount(0, 1);
	}

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CWreckRemoverCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	GainLife(this, pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
