#include "stdafx.h"
#include "CardLostCavernsOfIxalan.h"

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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CCaptivatingCaveCard);
		DEFINE_CARD(CCavernousMawCard);
		DEFINE_CARD(CForgottenMonumentCard);
		DEFINE_CARD(CHiddenCataractCard);
		DEFINE_CARD(CHiddenCourtyardCard);
		DEFINE_CARD(CHiddenNecropolisCard);
		DEFINE_CARD(CHiddenNurseryCard);
		DEFINE_CARD(CHiddenVolcanoCard);
		DEFINE_CARD(CPitOfOfferingsCard);
		DEFINE_CARD(CPromisingVeinCard);
		DEFINE_CARD(CRestlessAnchorageCard);
		DEFINE_CARD(CRestlessPrairieCard);
		DEFINE_CARD(CRestlessReefCard);
		DEFINE_CARD(CRestlessRidgelineCard);
		DEFINE_CARD(CRestlessVentsCard);
		DEFINE_CARD(CSunkenCitadelCard);
		DEFINE_CARD(CVolatileFaultCard);
		DEFINE_CARD(CQuintoriusKandCard);
		DEFINE_CARD(CBatColonyCard);
		DEFINE_CARD(CCanonizedInBloodCard);
		DEFINE_CARD(CCorpsesOfTheLostCard);
		DEFINE_CARD(CDeeprootPilgrimageCard);
		DEFINE_CARD(CEtalisFavorCard);
		DEFINE_CARD(CFungalFortitudeCard);
		DEFINE_CARD(CGraspingShadowsCard);
		DEFINE_CARD(CShadowsLairCard);
		DEFINE_CARD(CMightOfTheAncestorsCard);
		DEFINE_CARD(CPetrifyCard);
		DEFINE_CARD(CPoeticIngenuityCard);
		DEFINE_CARD(CSongOfStupefactionCard);
		DEFINE_CARD(CSpelunkingCard);
		DEFINE_CARD(CTwistsAndTurnsCard);
		DEFINE_CARD(CMycoidMazeCard);
		DEFINE_CARD(CZoeticGlyphCard);
		DEFINE_CARD(CBloodthornFlailCard);
		DEFINE_CARD(CBuriedTreasureCard);
		DEFINE_CARD(CChimilTheInnerSunCard);
		DEFINE_CARD(CContestedGameBallCard);
		DEFINE_CARD(CDeconstructionHammerCard);
		DEFINE_CARD(CDiamondPickAxeCard);
		DEFINE_CARD(CDuskRoseReliquaryCard);
		DEFINE_CARD(CExplorersCacheCard);
		DEFINE_CARD(CFabricationFoundryCard);
		DEFINE_CARD(CGlowcapLanternCard);
		DEFINE_CARD(CHuntersBlowgunCard);
		DEFINE_CARD(CMephiticDraughtCard);
		DEFINE_CARD(COrazcaPuzzleDoorCard);
		DEFINE_CARD(CPirateHatCard);
		DEFINE_CARD(CRunawayBoulderCard);
		DEFINE_CARD(CSunfireTorchCard);
		DEFINE_CARD(CSwashbucklersWhipCard);
		DEFINE_CARD(CTarriansSoulcleaverCard);
		DEFINE_CARD(CTinkersToteCard);
		DEFINE_CARD(CTheMillenniumCalendarCard);
		DEFINE_CARD(CTheSkullsporeNexusCard);
		DEFINE_CARD(CBrasssTunnelGrinderCard);
		DEFINE_CARD(CTecutlanTheSearingRiftCard);
		DEFINE_CARD(CDowsingDeviceCard);
		DEFINE_CARD(CGeodeGrottoCard);
		DEFINE_CARD(CMatzalantliTheGreatDoorCard);
		DEFINE_CARD(CTheCoreCard);
		DEFINE_CARD(CTarriansJournalCard);
		DEFINE_CARD(CTheTombOfAclazotzCard);
		DEFINE_CARD(CTheEverflowingWellCard);
		DEFINE_CARD(CTheMyriadPoolsCard);
		DEFINE_CARD(CThousandMoonsSmithyCard);
		DEFINE_CARD(CBarracksOfTheThousandCard);
		DEFINE_CARD(CBraidedNetCard);
		DEFINE_CARD(CBraidedQuipuCard);
		DEFINE_CARD(CClayFiredBricksCard);
		DEFINE_CARD(CCosmiumKilnCard);
		DEFINE_CARD(CDireFlailCard);
		DEFINE_CARD(CDireBlunderbussCard);
		DEFINE_CARD(CIdolOfTheDeepKingCard);
		DEFINE_CARD(CSovereignsMacuahuitlCard);
		DEFINE_CARD(CInvertedIcebergCard);
		DEFINE_CARD(CIcebergTitanCard);
		DEFINE_CARD(CJadeSeedstonesCard);
		DEFINE_CARD(CJadeheartAttendantCard);
		DEFINE_CARD(CKaslemsStonetreeCard);
		DEFINE_CARD(CKaslemsStriderCard);
		DEFINE_CARD(CLodestoneNeedleCard);
		DEFINE_CARD(CGuidestoneCompassCard);
		DEFINE_CARD(CMastersGuideMuralCard);
		DEFINE_CARD(CMastersManufactoryCard);
		DEFINE_CARD(COteclanLandmarkCard);
		DEFINE_CARD(COteclanLevitatorCard);
		DEFINE_CARD(CSaheelisLatticeCard);
		DEFINE_CARD(CMastercraftRaptorCard);
		DEFINE_CARD(CSpringLoadedSawbladesCard);
		DEFINE_CARD(CBladewheelChariotCard);
		DEFINE_CARD(CTithingBladeCard);
		DEFINE_CARD(CConsumingSepulcherCard);
		DEFINE_CARD(CUnstableGlyphbridgeCard);
		DEFINE_CARD(CSandswirlWanderglyphCard);
		DEFINE_CARD(CVisageOfDreadCard);
		DEFINE_CARD(CDreadOsseosaurCard);
		DEFINE_CARD(CWaterloggedHulkCard);
		DEFINE_CARD(CWatertightGondolaCard);
		DEFINE_CARD(CSunbirdStandardCard);
		DEFINE_CARD(CSunbirdEffigyCard);
		DEFINE_CARD(CThroneOfTheGrimCaptainCard);
		DEFINE_CARD(CTheGrimCaptainCard);
		DEFINE_CARD(CTheEnigmaJewelCard);
		DEFINE_CARD(CLocusOfEnlightenmentCard);
		DEFINE_CARD(CAbuelosAwakeningCard);
		DEFINE_CARD(CAncestralReminiscenceCard);
		DEFINE_CARD(CCalamitousCaveInCard);
		DEFINE_CARD(CCosmiumConfluenceCard);
		DEFINE_CARD(CDaringDiscoveryCard);
		DEFINE_CARD(CDefossilizeCard);
		DEFINE_CARD(CGlimpseTheCoreCard);
		DEFINE_CARD(CHelpingHandCard);
		DEFINE_CARD(CHitTheMotherLodeCard);
		DEFINE_CARD(CMalametBattleGlyphCard);
		DEFINE_CARD(CMaliciousEclipseCard);
		DEFINE_CARD(CMoltenCollapseCard);
		DEFINE_CARD(COverTheEdgeCard);
		DEFINE_CARD(CRayOfRuinCard);
		DEFINE_CARD(CSelfReflectionCard);
		DEFINE_CARD(CSquirmingEmergenceCard);
		DEFINE_CARD(CTectonicHazardCard);
		DEFINE_CARD(CTerrorTideCard);
		DEFINE_CARD(CTriumphantChompCard);
		DEFINE_CARD(CWailOfTheForgottenCard);
		DEFINE_CARD(CWalkWithTheAncestorsCard);
		DEFINE_CARD(CAcrobaticLeapCard);
		DEFINE_CARD(CAncestorsAidCard);
		DEFINE_CARD(CAnotherChanceCard);
		DEFINE_CARD(CBitterTriumphCard);
		DEFINE_CARD(CBrackishBlunderCard);
		DEFINE_CARD(CConfoundingRiddleCard);
		DEFINE_CARD(CCosmiumBlastCard);
		DEFINE_CARD(CDisturbedSlumberCard);
		DEFINE_CARD(CDreadmawsIreCard);
		DEFINE_CARD(CFamilyReunionCard);
		DEFINE_CARD(CFanaticalOfferingCard);
		DEFINE_CARD(CGetLostCard);
		DEFINE_CARD(CHuatlisFinalStrikeCard);
		DEFINE_CARD(CHurlIntoHistoryCard);
		DEFINE_CARD(CInThePresenceOfAgesCard);
		DEFINE_CARD(CJoinTheDeadCard);
		DEFINE_CARD(COutOfAirCard);
		DEFINE_CARD(CQuicksandWhirlpoolCard);
		DEFINE_CARD(CRelicsRoarCard);
		DEFINE_CARD(CStaggeringSizeCard);
		DEFINE_CARD(CUnluckyDropCard);
		DEFINE_CARD(CCareeningMineCartCard);
		DEFINE_CARD(CMagmaticGalleonCard);
		DEFINE_CARD(CSubterraneanSchoonerCard);
		DEFINE_CARD(CTheBelligerentCard);
		DEFINE_CARD(CAdaptiveGemguardCard);
		DEFINE_CARD(CAttentiveSunscribeCard);
		DEFINE_CARD(CDauntlessDismantlerCard);
		DEFINE_CARD(CEnvoyOfOkinecAhauCard);
		DEFINE_CARD(CGlorifierOfSufferingCard);
		DEFINE_CARD(CGuardianOfTheGreatDoorCard);
		DEFINE_CARD(CIronpawAspirantCard);
		DEFINE_CARD(CKellanDaringTravelerCard);
		DEFINE_CARD(CKinjallisDawnrunnerCard);
		DEFINE_CARD(CKutzilsFlankerCard);
		DEFINE_CARD(CMalametWarScribeCard);
		DEFINE_CARD(CMarketGnomeCard);
		DEFINE_CARD(CMinersGuidewingCard);
		DEFINE_CARD(CMischievousPupCard);
		DEFINE_CARD(COjerTaqDeepestFoundationCard);
		DEFINE_CARD(CTempleOfCivilizationCard);
		DEFINE_CARD(COltecArchaeologistsCard);
		DEFINE_CARD(COltecCloudGuardCard);
		DEFINE_CARD(CRuinLurkerBatCard);
		DEFINE_CARD(CSanguineEvangelistCard);
		DEFINE_CARD(CSoaringSandwingCard);
		DEFINE_CARD(CThousandMoonsCrackshotCard);
		DEFINE_CARD(CThousandMoonsInfantryCard);
		DEFINE_CARD(CVanguardOfTheRoseCard);
		DEFINE_CARD(CWardenOfTheInnerSkyCard);
		DEFINE_CARD(CArmoredKincallerCard);
		DEFINE_CARD(CBaskingCapybaraCard);
		DEFINE_CARD(CBedrockTortoiseCard);
		DEFINE_CARD(CCavernStomperCard);
		DEFINE_CARD(CCenoteScoutCard);
		DEFINE_CARD(CCoatiScavengerCard);
		DEFINE_CARD(CColossadactylCard);
		DEFINE_CARD(CEarthshakerDreadmawCard);
		DEFINE_CARD(CGhaltaStampedeTyrantCard);
		DEFINE_CARD(CHuatliPoetOfUnityCard);
		DEFINE_CARD(CRoarOfTheFifthPeopleCard);
		DEFINE_CARD(CHulkingRaptorCard);
		DEFINE_CARD(CIntrepidPaleontologistCard);
		DEFINE_CARD(CIxallisLorekeeperCard);
		DEFINE_CARD(CJadelightSpelunkerCard);
		DEFINE_CARD(CMalametBrawlerCard);
		DEFINE_CARD(CMalametVeteranCard);
		DEFINE_CARD(CMineshaftSpiderCard);
		DEFINE_CARD(CNurturingBristlebackCard);
		DEFINE_CARD(COjerKaslemDeepestGrowthCard);
		DEFINE_CARD(CTempleOfCultivationCard);
		DEFINE_CARD(CPathfindingAxejawCard);
		DEFINE_CARD(CPoisonDartFrogCard);
		DEFINE_CARD(CPugnaciousHammerskullCard);
		DEFINE_CARD(CRiverHeraldGuideCard);
		DEFINE_CARD(CSeekerOfSunlightCard);
		DEFINE_CARD(CSentinelOfTheNamelessCityCard);
		DEFINE_CARD(CTendrilOfTheMycotyrantCard);
		DEFINE_CARD(CBelligerentYearlingCard);
		DEFINE_CARD(CBrazenBlademasterCard);
		DEFINE_CARD(CBurningSunCavalryCard);
		DEFINE_CARD(CChildOfTheVolcanoCard);
		DEFINE_CARD(CDinotomatonCard);
		DEFINE_CARD(CEnterprisingScallywagCard);
		DEFINE_CARD(CGeologicalAppraiserCard);
		DEFINE_CARD(CGoblinTombRaiderCard);
		DEFINE_CARD(CGoldfuryStriderCard);
		DEFINE_CARD(CHotfootGnomeCard);
		DEFINE_CARD(CIntiSeneschalOfTheSunCard);
		DEFINE_CARD(COjerAxonilDeepestMightCard);
		DEFINE_CARD(CTempleOfPowerCard);
		DEFINE_CARD(CPanickedAltisaurCard);
		DEFINE_CARD(CPlunderingPirateCard);
		DEFINE_CARD(CRampagingCeratopsCard);
		DEFINE_CARD(CScytheclawRaptorCard);
		DEFINE_CARD(CSeismicMonstrosaurCard);
		DEFINE_CARD(CSunshotMilitiaCard);
		DEFINE_CARD(CTrumpetingCarnosaurCard);
		DEFINE_CARD(CVolatileWanderglyphCard);
		DEFINE_CARD(CAbyssalGorestalkerCard);
		DEFINE_CARD(CAclazotzDeepestBetrayalCard);
		DEFINE_CARD(CTempleOfTheDeadCard);
		DEFINE_CARD(CAcolyteOfAclazotzCard);
		DEFINE_CARD(CBringerOfTheLastGiftCard);
		DEFINE_CARD(CBroodrageMycoidCard);
		DEFINE_CARD(CChupacabraEchoCard);
		DEFINE_CARD(CDeathcapMarionetteCard);
		DEFINE_CARD(CDeepCavernBatCard);
		DEFINE_CARD(CDeepGoblinSkulltakerCard);
		DEFINE_CARD(CEchoOfDuskCard);
		DEFINE_CARD(CGargantuanLeechCard);
		DEFINE_CARD(CGreedyFreebooterCard);
		DEFINE_CARD(CPreacherOfTheSchismCard);
		DEFINE_CARD(CPrimordialGnawerCard);
		DEFINE_CARD(CQueensBayPaladinCard);
		DEFINE_CARD(CRampagingSpiketailCard);
		DEFINE_CARD(CScreamingPhantomCard);
		DEFINE_CARD(CSkullcapSnailCard);
		DEFINE_CARD(CSoulcoilViperCard);
		DEFINE_CARD(CSoulsOfTheLostCard);
		DEFINE_CARD(CStalactiteStalkerCard);
		DEFINE_CARD(CStarvingRevenantCard);
		DEFINE_CARD(CStingingCaveCrawlerCard);
		DEFINE_CARD(CSynapseNecromageCard);
		DEFINE_CARD(CVitosInquisitorCard);
		DEFINE_CARD(CAkalPakalFirstAmongEqualsCard);
		DEFINE_CARD(CCogworkWrestlerCard);
		DEFINE_CARD(CCouncilOfEchoesCard);
		DEFINE_CARD(CDidactEchoCard);
		DEFINE_CARD(CFrilledCaveWurmCard);
		DEFINE_CARD(CHermiticNautilusCard);
		DEFINE_CARD(CMalcolmAlluringScoundrelCard);
		DEFINE_CARD(CMaraudingBrinefangCard);
		DEFINE_CARD(CMerfolkCaveDiverCard);
		DEFINE_CARD(COakenSirenCard);
		DEFINE_CARD(COjerPakpatiqDeepestEpochCard);
		DEFINE_CARD(CTempleOfCyclicalTimeCard);
		DEFINE_CARD(CRiverHeraldScoutCard);
		DEFINE_CARD(CSageOfDaysCard);
		DEFINE_CARD(CShipwreckSentryCard);
		DEFINE_CARD(CSinuousBenthisaurCard);
		DEFINE_CARD(CSpyglassSirenCard);
		DEFINE_CARD(CStaunchCrewmateCard);
		DEFINE_CARD(CWaterwindScoutCard);
		DEFINE_CARD(CWaylayingPiratesCard);
		DEFINE_CARD(CAbueloAncestralEchoCard);
		DEFINE_CARD(CAkawalliTheSeethingTowerCard);
		DEFINE_CARD(CAmaliaBenavidesAguirreCard);
		DEFINE_CARD(CAnimPakalThousandthMoonCard);
		DEFINE_CARD(CBartolomeDelPresidioCard);
		DEFINE_CARD(CCaparoctiSunbornCard);
		DEFINE_CARD(CCaptainStormCosmiumRaiderCard);
		DEFINE_CARD(CCartographersCompanionCard);
		DEFINE_CARD(CCompassGnomeCard);
		DEFINE_CARD(CDeepfathomEchoCard);
		DEFINE_CARD(CDigsiteConservatorCard);
		DEFINE_CARD(CDisruptorWanderglyphCard);
		DEFINE_CARD(CHoverstonePilgrimCard);
		DEFINE_CARD(CItzquinthFirstbornOfGishathCard);
		DEFINE_CARD(CKutzilMalametExemplarCard);
		DEFINE_CARD(CPalanisHatcherCard);
		DEFINE_CARD(CSaheeliTheSunsBrillianceCard);
		DEFINE_CARD(CScamperingSurveyorCard);
		DEFINE_CARD(CSovereignOkinecAhauCard);
		DEFINE_CARD(CTheAncientOneCard);
		DEFINE_CARD(CTheMycotyrantCard);
		DEFINE_CARD(CThreefoldThunderhulkCard);
		DEFINE_CARD(CUchbenbakTheGreatMistakeCard);
		DEFINE_CARD(CVitoFanaticOfAclazotzCard);
		DEFINE_CARD(CZoyowaLavaTongueCard);
		DEFINE_CARD(CMalametScytheCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// The Lost Caverns of Ixalan: helpers of the lands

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

//____________________________________________________________________________
//
CLciHiddenLandBase::CLciHiddenLandBase(CGame* pGame, LPCTSTR strName, UINT nID, LPCTSTR strMana, LPCTSTR strDiscoverCost)
	: CNonbasicLandCard(pGame, strName, nID, CardType::_CaveLand)
	, m_Discover(this)
{
	// This land enters tapped. {T}: Add <mana>.
	SetIntoPlayTapped();
	AddTapManaAbility(this, strMana);

	// {4}<mana>, {T}, Sacrifice this land: Discover 4. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, strDiscoverCost));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Discover 4. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLciHiddenLandBase::BeforeDiscover));
	AddAbility(cpAbility.GetPointer());
}

bool CLciHiddenLandBase::BeforeDiscover(CAbilityAction* pAction)
{
	m_Discover.Discover(4);
	return true;
}

//____________________________________________________________________________
//
CCaptivatingCaveCard::CCaptivatingCaveCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Captivating Cave"), nID, CardType::_CaveLand)
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {1}, {T}: Add one mana of any color.
	static LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T("1"), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}

	// {4}, {T}, Sacrifice this land: Put two +1/+1 counters on target creature. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("4"), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +2));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CCavernousMawCard::CCavernousMawCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Cavernous Maw"), nID, CardType::_CaveLand)
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {2}: This land becomes a 3/3 Elemental creature until end of turn. It's still a Cave land. Activate only if the number of
	// other Caves you control plus the number of Cave cards in your graveyard is three or greater.
	counted_ptr<CIsAlsoAAbility> cpAbility(::CreateObject<CIsAlsoAAbility>(this, _T("2"), _T("Elemental (Cave)"), 64226));
	AddPlayableIf(this, cpAbility.GetPointer(), &CCavernousMawCard::CanAnimate);
	AddAbility(cpAbility.GetPointer());
}

BOOL CCavernousMawCard::CanAnimate(BOOL bIncludeTricks)
{
	return LciCountCaves(GetController(), this) >= 3;
}

//____________________________________________________________________________
//
CForgottenMonumentCard::CForgottenMonumentCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Forgotten Monument"), nID, CardType::_CaveLand)
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// Other Caves you control have "{T}, Pay 1 life: Add one mana of any color." (as Dryad of the Ilysian Grove)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new CardTypeComparer(CardType::Cave, false), new NegateCardComparer(new SpecificCardComparer(this))),
			Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CForgottenMonumentCard::CreateAbility1)));
	cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CForgottenMonumentCard::CreateAbility2)));
	cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CForgottenMonumentCard::CreateAbility3)));
	cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CForgottenMonumentCard::CreateAbility4)));
	cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CForgottenMonumentCard::CreateAbility5)));
	AddAbility(cpAbility.GetPointer());
}

counted_ptr<CAbility> CForgottenMonumentCard::CreateAbility1(CCard* pCard)
{
	return LciCreatePayLifeManaAbility(pCard, WHITE_MANA_TEXT);
}

counted_ptr<CAbility> CForgottenMonumentCard::CreateAbility2(CCard* pCard)
{
	return LciCreatePayLifeManaAbility(pCard, BLUE_MANA_TEXT);
}

counted_ptr<CAbility> CForgottenMonumentCard::CreateAbility3(CCard* pCard)
{
	return LciCreatePayLifeManaAbility(pCard, BLACK_MANA_TEXT);
}

counted_ptr<CAbility> CForgottenMonumentCard::CreateAbility4(CCard* pCard)
{
	return LciCreatePayLifeManaAbility(pCard, RED_MANA_TEXT);
}

counted_ptr<CAbility> CForgottenMonumentCard::CreateAbility5(CCard* pCard)
{
	return LciCreatePayLifeManaAbility(pCard, GREEN_MANA_TEXT);
}

//____________________________________________________________________________
//
CHiddenCataractCard::CHiddenCataractCard(CGame* pGame, UINT nID)
	: CLciHiddenLandBase(pGame, _T("Hidden Cataract"), nID, BLUE_MANA_TEXT, _T("4") BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CHiddenCourtyardCard::CHiddenCourtyardCard(CGame* pGame, UINT nID)
	: CLciHiddenLandBase(pGame, _T("Hidden Courtyard"), nID, WHITE_MANA_TEXT, _T("4") WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CHiddenNecropolisCard::CHiddenNecropolisCard(CGame* pGame, UINT nID)
	: CLciHiddenLandBase(pGame, _T("Hidden Necropolis"), nID, BLACK_MANA_TEXT, _T("4") BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CHiddenNurseryCard::CHiddenNurseryCard(CGame* pGame, UINT nID)
	: CLciHiddenLandBase(pGame, _T("Hidden Nursery"), nID, GREEN_MANA_TEXT, _T("4") GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CHiddenVolcanoCard::CHiddenVolcanoCard(CGame* pGame, UINT nID)
	: CLciHiddenLandBase(pGame, _T("Hidden Volcano"), nID, RED_MANA_TEXT, _T("4") RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CPitOfOfferingsCard::CPitOfOfferingsCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Pit of Offerings"), nID, CardType::_CaveLand)
{
	// This land enters tapped.
	SetIntoPlayTapped();

	// When this land enters, exile up to three target cards from graveyards.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CPitOfOfferingsCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetSubjectCount(0, 3);

	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {T}: Add one mana of any of the exiled cards' colors.
	static LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	BOOL (CPitOfOfferingsCard::*conditions[])(BOOL) = {
		&CPitOfOfferingsCard::CanAddWhite, &CPitOfOfferingsCard::CanAddBlue, &CPitOfOfferingsCard::CanAddBlack,
		&CPitOfOfferingsCard::CanAddRed, &CPitOfOfferingsCard::CanAddGreen };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), conditions[i]);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CPitOfOfferingsCard::BeforeExile(CAbilityAction* pAction)
{
	// (a new object: it forgets the cards exiled by a previous one)
	while (m_Exiled.GetSize() > 0)
		m_Exiled.RemoveCard(m_Exiled.GetAt(0));

	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;

		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController());
		pModifier.ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			m_Exiled.AddCard(pCard, CardPlacement::Top);
	}
	return false;
}

BOOL CPitOfOfferingsCard::HasExiledColor(CardType color)
{
	for (int i = 0; i < m_Exiled.GetSize(); ++i)
	{
		CCard* pCard = m_Exiled.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Exile && (pCard->GetCardType() & color).Any())
			return TRUE;
	}
	return FALSE;
}

//____________________________________________________________________________
//
CPromisingVeinCard::CPromisingVeinCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Promising Vein"), nID, CardType::_CaveLand)
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {1}, {T}, Sacrifice this land: Search your library for a basic land card, put it onto the battlefield tapped, then shuffle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Search your library for a basic land card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPromisingVeinCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CPromisingVeinCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

//____________________________________________________________________________
//
CRestlessAnchorageCard::CRestlessAnchorageCard(CGame* pGame, UINT nID)
	: CWoeRestlessLandBase(pGame, _T("Restless Anchorage"), nID, WHITE_MANA_TEXT, BLUE_MANA_TEXT,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, _T("Bird (Land)"), 64221)
{
	// Whenever this land attacks, create a Map token.
	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &CRestlessAnchorageCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRestlessAnchorageCard::BeforeMap));
	AddAbility(cpAbility.GetPointer());
}

bool CRestlessAnchorageCard::BeforeMap(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), MAP_TOKEN_NAME, MAP_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRestlessPrairieCard::CRestlessPrairieCard(CGame* pGame, UINT nID)
	: CWoeRestlessLandBase(pGame, _T("Restless Prairie"), nID, GREEN_MANA_TEXT, WHITE_MANA_TEXT,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT, _T("Llama (Land)"), 64222)
{
	// Whenever this land attacks, other creatures you control get +1/+1 until end of turn.
	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &CRestlessPrairieCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRestlessPrairieCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CRestlessPrairieCard::BeforePump(CAbilityAction* pAction)
{
	LciNotThisLandComparer other(this);
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (other(creatures.GetAt(i)))
			PumpCreature(creatures.GetAt(i), 1, 1);
	return true;
}

//____________________________________________________________________________
//
CRestlessReefCard::CRestlessReefCard(CGame* pGame, UINT nID)
	: CWoeRestlessLandBase(pGame, _T("Restless Reef"), nID, BLUE_MANA_TEXT, BLACK_MANA_TEXT,
		_T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT, _T("Shark (Land)"), 64223)
{
	// Whenever this land attacks, target player mills four cards.
	counted_ptr<WoeAttackTargetAbility> cpAbility(::CreateObject<WoeAttackTargetAbility>(this));
	cpAbility->SetOptionalType(WoeAttackTargetAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(WoeAttackTargetAbility::ContextFunction(this, &CRestlessReefCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRestlessReefCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());
}

bool CRestlessReefCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 4);
	return false;
}

//____________________________________________________________________________
//
CRestlessRidgelineCard::CRestlessRidgelineCard(CGame* pGame, UINT nID)
	: CWoeRestlessLandBase(pGame, _T("Restless Ridgeline"), nID, RED_MANA_TEXT, GREEN_MANA_TEXT,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT, _T("Dinosaur (Land)"), 64224)
{
	// Whenever this land attacks, another target attacking creature gets +2/+0 until end of turn. Untap that creature.
	counted_ptr<WoeAttackTargetAbility> cpAbility(::CreateObject<WoeAttackTargetAbility>(this));
	cpAbility->SetOptionalType(WoeAttackTargetAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(
		new AndCardComparer(new AttackingCreatureComparer, new LciNotThisLandComparer(this)));
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(WoeAttackTargetAbility::ContextFunction(this, &CRestlessRidgelineCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRestlessRidgelineCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CRestlessRidgelineCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(pCard, 2, 0);
		CCardOrientationModifier(FALSE).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CRestlessVentsCard::CRestlessVentsCard(CGame* pGame, UINT nID)
	: CWoeRestlessLandBase(pGame, _T("Restless Vents"), nID, BLACK_MANA_TEXT, RED_MANA_TEXT,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT, _T("Insect (Land)"), 64225)
{
	// Whenever this land attacks, you may discard a card. If you do, draw a card.
	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &CRestlessVentsCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRestlessVentsCard::BeforeRummage));
	AddAbility(cpAbility.GetPointer());
}

bool CRestlessVentsCard::BeforeRummage(CAbilityAction* pAction)
{
	// (up to one card: choosing none is not discarding)
	Rummage(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSunkenCitadelCard::CSunkenCitadelCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Sunken Citadel"), nID, CardType::_CaveLand)
	, m_ColorSelection(pGame, CSelectionSupport::SelectionCallback(this, &CSunkenCitadelCard::OnColorSelected))
	, m_dwChosenColor(0)
{
	// This land enters tapped. As it enters, choose a color.
	// Note: the color is chosen by a trigger when it enters (as Diamond Mare)
	SetIntoPlayTapped();
	AddEnterTrigger(this, &CSunkenCitadelCard::BeforeChoose);

	// {T}: Add one mana of the chosen color.
	static LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	BOOL (CSunkenCitadelCard::*conditions[])(BOOL) = {
		&CSunkenCitadelCard::CanAddWhite, &CSunkenCitadelCard::CanAddBlue, &CSunkenCitadelCard::CanAddBlack,
		&CSunkenCitadelCard::CanAddRed, &CSunkenCitadelCard::CanAddGreen };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), conditions[i]);
		AddAbility(cpAbility.GetPointer());
	}

	// Not implemented: {T}: Add two mana of the chosen color. Spend this mana only to activate abilities of land sources.
	// (the engine has no restricted mana)
}

bool CSunkenCitadelCard::BeforeChoose(CAbilityAction* pAction)
{
	static LPCTSTR names[] = { _T("white"), _T("blue"), _T("black"), _T("red"), _T("green") };

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 5; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText.Format(_T("Choose %s"), names[i]);
		entries.push_back(entry);
	}
	m_ColorSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CSunkenCitadelCard::OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_dwChosenColor = it->dwContext + 1;	// 1..5, 0 is "not chosen"
}

//____________________________________________________________________________
//
CVolatileFaultCard::CVolatileFaultCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Volatile Fault"), nID, CardType::_CaveLand)
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {1}, {T}, Sacrifice this land: Destroy target nonbasic land an opponent controls. That player may search their library for a
	// basic land card, put it onto the battlefield, then shuffle. You create a Treasure token.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"),
			new CardTypeComparer(CardType::NonbasicLand, false), FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVolatileFaultCard::BeforeDestroy));
	AddAbility(cpAbility.GetPointer());
}

bool CVolatileFaultCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pLand = GetFirstCardTarget(pAction);
	if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pPlayer = pLand->GetController();
	DestroyPermanent(pLand, pAction->GetController());
	SearchToBattlefield(GetGame(), pPlayer, 1, CCardFilter::GetFilter(_T("basic lands")), FALSE);
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CQuintoriusKandCard::CQuintoriusKandCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Quintorius Kand"), nID,
		_T("3") RED_MANA_TEXT WHITE_MANA_TEXT, PlaneswalkerType::Quintorius, 4)
	, m_Discover(this)
{
	{
		// Whenever you cast a spell from exile, Quintorius Kand deals 2 damage to each opponent and you gain 2 life.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Exile, ZoneId::Stack));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CQuintoriusKandCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CQuintoriusKandCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}

	// +1: Create a 3/2 red and white Spirit creature token.
	AddLoyaltyAbility(this, +1, _T("+1: Create a 3/2 red and white Spirit creature token."), &CQuintoriusKandCard::BeforeSpirit);

	// -3: Discover 4.
	AddLoyaltyAbility(this, -3, _T("-3: Discover 4."), &CQuintoriusKandCard::BeforeDiscover);

	// -6: Exile any number of target cards from your graveyard. Add {R} for each card exiled this way. You may play those cards
	// this turn.
	// Partial: the cards can't be played from exile (the engine can't play cards from exile)
	CActivatedAbility<CTargetSpell>* pExile = AddTargetLoyaltyAbility(this, -6, new TrueCardComparer, FALSE, Characteristic::Positive,
		&CQuintoriusKandCard::BeforeExile);
	pExile->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	pExile->GetTargeting()->SetIncludeControllerCardsOnly();
	pExile->GetTargeting()->SetSubjectCount(0, 60);
}

bool CQuintoriusKandCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast || !pCard)
		return false;

	// (the spell's controller: the player who cast it)
	CPlayer* pCaster = pByPlayer ? pByPlayer : pCard->GetController();
	return pCaster == GetController();
}

bool CQuintoriusKandCard::BeforeDrain(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 2);
	GainLife(this, pAction->GetController(), 2);
	return true;
}

bool CQuintoriusKandCard::BeforeSpirit(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), SPIRIT_U_TOKEN_NAME, SPIRIT_U_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CQuintoriusKandCard::BeforeDiscover(CAbilityAction* pAction)
{
	m_Discover.Discover(4);
	return true;
}

bool CQuintoriusKandCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();

	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);

	int nExiled = 0;
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;

		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			++nExiled;
	}

	if (nExiled > 0)
	{
		CString strMana;
		for (int i = 0; i < nExiled; ++i)
			strMana += RED_MANA_TEXT;
		CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(strMana));
		pModifier.ApplyTo(pController);
	}
	return false;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
#define VAMPIRE_DEMON_A_TOKEN_NAME		_T("Vampire Demon (A)")
#define VAMPIRE_DEMON_A_TOKEN_ID		55289
#define SKELETON_PIRATE_A_TOKEN_NAME	_T("Skeleton Pirate (A)")
#define SKELETON_PIRATE_A_TOKEN_ID		55290
#define DINOSAUR_C_TOKEN_NAME			_T("Dinosaur (C)")
#define DINOSAUR_C_TOKEN_ID				55291
#define GOLEM_GLYPH_TOKEN_NAME			_T("Golem (Glyph)")
#define GOLEM_GLYPH_TOKEN_ID			64227
#define DREAD_COUNTER					_T("dread counter")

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

//____________________________________________________________________________
//
CLciTransformEnchantmentBase::CLciTransformEnchantmentBase(CGame* pGame, LPCTSTR strCardName, CardType cardType, UINT nID,
	LPCTSTR strCostText, LPCTSTR strBackName, CardType backLandType)
	: CDoubleFacedInPlaySpellCard(pGame, strCardName, cardType, nID,
		strCostText, strBackName, AbilityType::Enchantment)
{
	// The back face is a land of the given type (it isn't an enchantment)
	AddCardModifier(new CCardTypeModifier(CardType::NonbasicLand | backLandType, FALSE, CardType::GlobalEnchantment));
}

void CLciTransformEnchantmentBase::SetFace(CAbility* pAbility, BOOL bFirstFace)
{
	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(pAbility,
			CPlayableIfTrait::PlayableCallback(this,
				bFirstFace ? &CDoubleFacedInPlaySpellCard::CanPlayFirstFace : &CDoubleFacedInPlaySpellCard::CanPlaySecondFace)));
	pAbility->Add(cpTrait.GetPointer());
}

void CLciTransformEnchantmentBase::AddBackManaAbility(LPCTSTR strMana)
{
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, strMana));
	cpAbility->AddTapCost();
	SetFace(cpAbility.GetPointer(), FALSE);
	AddAbility(cpAbility.GetPointer());
}

void CLciTransformEnchantmentBase::DoTransform()
{
	if (IsFirstFaceInPlay())
	{
		CFaceTransformModifier pModifier = CFaceTransformModifier();
		pModifier.ApplyTo(this);
	}
}

BOOL CLciTransformEnchantmentBase::IsFirstFaceInPlay() const
{
	return GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced();
}

//____________________________________________________________________________
//
CBatColonyCard::CBatColonyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bat Colony"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	{
		// When this enchantment enters, create a 1/1 black Bat creature token with flying for each mana from a Cave spent to cast it.
		// Partial: the engine doesn't know where the mana came from; one Bat for each tapped Cave you control as it enters
		// (at most three, its mana value), and only if it was cast.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBatColonyCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBatColonyCard::BeforeBats));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Whenever a Cave you control enters, put a +1/+1 counter on target creature you control.
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Cave, false));
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBatColonyCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBatColonyCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CBatColonyCard::BeforeBats(CAbilityAction* pAction)
{
	int nBats = LciCountBattlefieldCaves(pAction->GetController(), TRUE);
	if (nBats > 3)
		nBats = 3;
	if (nBats > 0)
		CTokenCreationModifier(GetGame(), BAT_A_TOKEN_NAME, BAT_A_TOKEN_ID, nBats).ApplyTo(pAction->GetController());
	return true;
}

bool CBatColonyCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pTarget, 1);
	return false;
}

//____________________________________________________________________________
//
CCanonizedInBloodCard::CCanonizedInBloodCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Canonized in Blood"), CardType::GlobalEnchantment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of your end step, if you descended this turn, put a +1/+1 counter on target creature you control.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::EndStep, &CCanonizedInBloodCard::SetDescendContext,
		&CCanonizedInBloodCard::BeforeCounter, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// {5}{B}{B}, Sacrifice this enchantment: Create a 4/3 white and black Vampire Demon creature token with flying.
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this,
			_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT,
			VAMPIRE_DEMON_A_TOKEN_NAME, VAMPIRE_DEMON_A_TOKEN_ID, 1));
	cpAbility->AddSacrificeCost();
	AddAbility(cpAbility.GetPointer());
}

bool CCanonizedInBloodCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->HasDescended() == TRUE;
}

bool CCanonizedInBloodCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && pAction->GetController()->HasDescended())
		AddPlusCounter(pTarget, 1);
	return false;
}

//____________________________________________________________________________
//
CCorpsesOfTheLostCard::CCorpsesOfTheLostCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Corpses of the Lost"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	{
		// Skeletons you control get +1/+0 and have haste.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Skeleton), false),
				Power(+1), Life(+0), CreatureKeyword::Haste));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// When this enchantment enters, create a 2/2 black Skeleton Pirate creature token.
	AddEnterTrigger(this, &CCorpsesOfTheLostCard::BeforeToken);

	// At the beginning of your end step, if you descended this turn, you may pay 1 life. If you do, return this enchantment to its
	// owner's hand.
	AddStepTrigger(this, NodeId::EndStep, true, &CCorpsesOfTheLostCard::SetDescendContext, &CCorpsesOfTheLostCard::BeforeReturn);
}

bool CCorpsesOfTheLostCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), SKELETON_PIRATE_A_TOKEN_NAME, SKELETON_PIRATE_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CCorpsesOfTheLostCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->HasDescended() == TRUE;
}

bool CCorpsesOfTheLostCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (GetZoneId() != ZoneId::Battlefield || pController->GetLife() < Life(1))
		return true;

	LoseLife(this, pController, 1);
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CDeeprootPilgrimageCard::CDeeprootPilgrimageCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Deeproot Pilgrimage"), CardType::GlobalEnchantment, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_bPending(FALSE)
	, m_nTurn(-1)
	, m_pNode(NULL)
{
	// Whenever one or more nontoken Merfolk you control become tapped, create a 1/1 blue Merfolk creature token with hexproof.
	// (the taps in the same step before the trigger resolves are one event, as Verity Circle with "one or more")
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenOrientationChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetFromOrientation(Orientation::Untap);
	cpAbility->GetTrigger().SetToOrientation(Orientation::Tap);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Merfolk), false));
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new NegateCardComparer(new CardTypeComparer(CardType::Token, false)));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDeeprootPilgrimageCard::SetTapContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDeeprootPilgrimageCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CDeeprootPilgrimageCard::SetTapContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, Orientation fromOrientation, Orientation toOrientation) const
{
	if (!pCard || pCard->GetController() != GetController())
		return false;

	int nTurn = GetGame()->GetGameTurnNumber();
	CNode* pNode = GetGame()->GetCurrentNode();
	if (m_bPending && m_nTurn == nTurn && m_pNode == pNode)
		return false;

	m_bPending = TRUE;
	m_nTurn = nTurn;
	m_pNode = pNode;
	return true;
}

bool CDeeprootPilgrimageCard::BeforeToken(CAbilityAction* pAction)
{
	m_bPending = FALSE;
	CTokenCreationModifier(GetGame(), MERFOLK_A_TOKEN_NAME, MERFOLK_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CEtalisFavorCard::CEtalisFavorCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Etali's Favor"), nID,
		_T("2") RED_MANA_TEXT,
		Power(+1), Life(+1), CreatureKeyword::Trample)
	, m_Discover(this)
{
	// Enchant creature you control. Enchanted creature gets +1/+1 and has trample.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetIncludeControllerCardsOnly();
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// When this Aura enters, discover 3.
	AddEnterTrigger(this, &CEtalisFavorCard::BeforeDiscover);
}

bool CEtalisFavorCard::BeforeDiscover(CAbilityAction* pAction)
{
	m_Discover.Discover(3);
	return true;
}

//____________________________________________________________________________
//
CFungalFortitudeCard::CFungalFortitudeCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Fungal Fortitude"), nID,
		_T("1") BLACK_MANA_TEXT,
		Power(+2), Life(+0))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// When enchanted creature dies, return it to the battlefield tapped under its owner's control. (the trigger belongs to the Aura, as
	// Infernal Scarring)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFungalFortitudeCard::SetDiesContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CFungalFortitudeCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CFungalFortitudeCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard != GetEnchantedOn())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CFungalFortitudeCard::BeforeReturn(TriggeredAbility::TriggeredActionType* pAction)
{
	CCard* pCard = (CCard*)pAction->GetTriggerContext().nValue1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return true;

	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pCard->GetOwner());
	pModifier.SetTapped(TRUE);
	pModifier.ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CGraspingShadowsCard::CGraspingShadowsCard(CGame* pGame, UINT nID)
	: CLciTransformEnchantmentBase(pGame, _T("Grasping Shadows"), CardType::GlobalEnchantment, nID,
		_T("3") BLACK_MANA_TEXT, _T("Shadows' Lair"), CardType::Cave)
{
	{
		// Whenever a creature you control attacks alone, it gains deathtouch and lifelink until end of turn. Put a dread counter on this
		// enchantment. Then if there are three or more dread counters on it, transform it.
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGraspingShadowsCard::SetAttackContext));
		cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CGraspingShadowsCard::BeforeKeywords));
		AddAbility(cpAbility.GetPointer());
	}

	// Shadows' Lair: {T}: Add {B}.
	AddBackManaAbility(BLACK_MANA_TEXT);
	{
		// Shadows' Lair: {B}, {T}, Remove a dread counter from this land: You draw a card and you lose 1 life.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				BLACK_MANA_TEXT));

		cpAbility->AddTapCost();
		cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(DREAD_COUNTER), -1);
		cpAbility->SetAbilityText(_T("You draw a card and you lose 1 life."));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGraspingShadowsCard::BeforeDraw));
		SetFace(cpAbility.GetPointer(), FALSE);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGraspingShadowsCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	if (!IsFirstFaceInPlay())
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CGraspingShadowsCard::BeforeKeywords(TriggeredAbility::TriggeredActionType* pAction)
{
	CCard* pCreature = (CCard*)pAction->GetTriggerContext().nValue1;
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		GainCardKeyword(pCreature, CardKeyword::Deathtouch);
		GainCardKeyword(pCreature, CardKeyword::Lifelink);
	}

	if (IsFirstFaceInPlay())
	{
		CCardCounterModifier(DREAD_COUNTER, +1).ApplyTo(this);
		if (GetCounterContainer()->GetCounter(DREAD_COUNTER)->GetCount() >= 3)
			DoTransform();
	}
	return true;
}

bool CGraspingShadowsCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CShadowsLairCard::CShadowsLairCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Shadows' Lair"), nID, CardType::Cave)
{
	// The back face of Grasping Shadows (its abilities are in that card)
	AddTapManaAbility(this, BLACK_MANA_TEXT);
}

//____________________________________________________________________________
//
CMightOfTheAncestorsCard::CMightOfTheAncestorsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Might of the Ancestors"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of combat on your turn, target creature you control gets +2/+0 and gains vigilance until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger<CMightOfTheAncestorsCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CMightOfTheAncestorsCard::BeforePump, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CMightOfTheAncestorsCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pTarget, 2, 0, CreatureKeyword::Vigilance);
	return false;
}

//____________________________________________________________________________
//
CPetrifyCard::CPetrifyCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Petrify"), nID, _T("1") WHITE_MANA_TEXT, 0, 0,
		CreatureKeyword::CantAttack | CreatureKeyword::CantBlock, Characteristic::Negative)
	, m_CardFilter(_T("enchanted by this"), _T("enchanted by this"), new EnchantedByComparer(this))
{
	// Enchant artifact or creature. Enchanted permanent can't attack or block (CNeoAuraBase, as long as it's a creature), and its
	// activated abilities can't be activated (as Demotion: a CCantActivateAbilitiesModifier linked to a modifier of the enchanted
	// permanent, here a card keyword modifier that also works on a noncreature artifact).
	counted_ptr<CCardKeywordEnchantment> cpAbility(
		::CreateObject<CCardKeywordEnchantment>(this, new EnchantedByComparer(this)));
	cpAbility->GetCardKeywordMod()->LinkCardModifier(new CCantActivateAbilitiesModifier(GetGame(), &m_CardFilter));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CPoeticIngenuityCard::CPoeticIngenuityCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Poetic Ingenuity"), CardType::GlobalEnchantment, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_nTurn(-1)
{
	// Whenever one or more Dinosaurs you control attack, create that many Treasure tokens. (a trigger after the attackers are
	// declared, as Legion's Landing)
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CPoeticIngenuityCard::SetAttackContext,
		&CPoeticIngenuityCard::BeforeTreasures);

	{
		// Whenever you cast an artifact spell, create a 3/1 red Dinosaur creature token. This ability triggers only once each turn.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPoeticIngenuityCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPoeticIngenuityCard::BeforeDinosaur));
		AddAbility(cpAbility.GetPointer());
	}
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

bool CPoeticIngenuityCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return LciCountAttackingDinosaurs(GetController()) > 0;
}

bool CPoeticIngenuityCard::BeforeTreasures(CAbilityAction* pAction)
{
	int nCount = LciCountAttackingDinosaurs(pAction->GetController());
	if (nCount > 0)
		CreateTreasure(GetGame(), pAction->GetController(), nCount);
	return true;
}

bool CPoeticIngenuityCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nTurn == nTurn)
		return false;
	m_nTurn = nTurn;
	return true;
}

bool CPoeticIngenuityCard::BeforeDinosaur(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), DINOSAUR_C_TOKEN_NAME, DINOSAUR_C_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSongOfStupefactionCard::CSongOfStupefactionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Song of Stupefaction"), CardType::EnchantCreature, nID)
{
	// Enchant creature or Vehicle
	// Partial: only creatures (a Vehicle that isn't crewed can't be enchanted)
	// Fathomless descent - Enchanted permanent gets -X/-0, where X is the number of permanent cards in your graveyard. (as Blanchwood
	// Armor, counting the permanent cards in the graveyard of the Aura's controller)
	counted_ptr<CCreatureAbilityEnchant> cpSpell(
		::CreateObject<CCreatureAbilityEnchant>(this,
			_T("1") BLUE_MANA_TEXT,
			CAbilityEnchant::CreateAbilityCallback(this, &CSongOfStupefactionCard::CreateEnchantAbility),
			CAbilityEnchant::AdditionType::ToEnchantCard,
			CAbilityEnchant::PostEnchantCallback(this, &CSongOfStupefactionCard::PostEnchant)));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddSpell(cpSpell.GetPointer());

	// When this Aura enters, you may mill two cards.
	AddEnterTrigger(this, &CSongOfStupefactionCard::BeforeMill, true);
}

counted_ptr<CAbility> CSongOfStupefactionCard::CreateEnchantAbility(CCard* pEnchantedCard, CCard* pEnchantCard, ContextValue_& contextValue)
{
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpEnchantAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(pEnchantCard, ZoneId::Graveyard,
			NewPermanentCardComparer(), (CCreatureCard*)pEnchantedCard));
	cpEnchantAbility->SetChangePowerOnly();
	cpEnchantAbility->SetPowerMultiplier(Power(-1));

	return counted_ptr<CAbility>(cpEnchantAbility.GetPointer());
}

void CSongOfStupefactionCard::PostEnchant(CAbility* pAbility)
{
	((CTriggeredChgPwrTghWhenCardPlayedAbility*)pAbility)->StartListening(pAbility->GetCard()->GetZone()->GetPlayer());
}

bool CSongOfStupefactionCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CSpelunkingCard::CSpelunkingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Spelunking"), CardType::GlobalEnchantment, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, draw a card, then you may put a land card from your hand onto the battlefield. If you put a Cave
	// onto the battlefield this way, you gain 4 life.
	AddEnterTrigger(this, &CSpelunkingCard::BeforeDraw);

	{
		// Lands you control enter untapped.
		// Partial: no replacement effects; a land that enters tapped under your control untaps at once (as Amulet of Vigor, without
		// the stack).
		typedef
			TTriggeredAbility< CTriggeredTapCardAbility, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetTapCardOption(CTriggeredTapCardAbility::TapCardOption::UntapSingleCard);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSpelunkingCard::SetLandContext));
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TappedComparer);
		cpAbility->AddAbilityTag(AbilityTag::OrientationChange);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSpelunkingCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);

	int nCaves = LciCountBattlefieldCaves(pController, FALSE);
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("lands")), ZoneId::Battlefield, MoveType::Others);
	if (LciCountBattlefieldCaves(pController, FALSE) > nCaves)
		GainLife(this, pController, 4);
	return true;
}

bool CSpelunkingCard::SetLandContext(CTriggeredTapCardAbility::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	triggerContext.m_pCard = pCard;
	return true;
}

//____________________________________________________________________________
//
CTwistsAndTurnsCard::CTwistsAndTurnsCard(CGame* pGame, UINT nID)
	: CLciTransformEnchantmentBase(pGame, _T("Twists and Turns"), CardType::GlobalEnchantment, nID,
		GREEN_MANA_TEXT, _T("Mycoid Maze"), CardType::Cave)
{
	// If a creature you control would explore, instead you scry 1, then that creature explores.
	// Not implemented: there are no replacement effects on explore.

	// When this enchantment enters, target creature you control explores.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CTwistsAndTurnsCard::BeforeExplore, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	{
		// When a land you control enters, if you control seven or more lands, transform this enchantment.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("lands")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTwistsAndTurnsCard::SetLandContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTwistsAndTurnsCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// Mycoid Maze: {T}: Add {G}.
	AddBackManaAbility(GREEN_MANA_TEXT);
	{
		// Mycoid Maze: {3}{G}, {T}: Look at the top four cards of your library. You may reveal a creature card from among them and put
		// that card into your hand. Put the rest on the bottom of your library in a random order.
		// (the rest go to the bottom in any order, as Growing Rites of Itlimoc)
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("3") GREEN_MANA_TEXT));

		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Look at the top four cards of your library."));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTwistsAndTurnsCard::BeforeLook));
		SetFace(cpAbility.GetPointer(), FALSE);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTwistsAndTurnsCard::BeforeExplore(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CExploreSupport::Explore(pTarget);
	return false;
}

bool CTwistsAndTurnsCard::SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return IsFirstFaceInPlay() && LciCountLands(GetController()) >= 7;
}

bool CTwistsAndTurnsCard::BeforeTransform(CAbilityAction* pAction)
{
	DoTransform();
	return true;
}

bool CTwistsAndTurnsCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHand(GetGame(), pAction->GetController(), 4, CCardFilter::GetFilter(_T("creatures")));
	return true;
}

//____________________________________________________________________________
//
CMycoidMazeCard::CMycoidMazeCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Mycoid Maze"), nID, CardType::Cave)
{
	// The back face of Twists and Turns (its abilities are in that card)
	AddTapManaAbility(this, GREEN_MANA_TEXT);
}

//____________________________________________________________________________
//
CZoeticGlyphCard::CZoeticGlyphCard(CGame* pGame, UINT nID)
	: CEnchantCard(pGame, _T("Zoetic Glyph"), CardType::EnchantArtifact, nID, _T("2") BLUE_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact, false))
	, m_Discover(this)
	, m_pAnimated(NULL)
{
	// Enchant artifact
	m_pEnchantSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// Enchanted artifact is a Golem creature with base power and toughness 5/4 in addition to its other types. (an IsAlsoA token of
	// ATokens, applied as the Aura enters and removed as it leaves the battlefield, as CNeoEmergenceBase)
	// Partial: an artifact that is already a creature doesn't change.
	AddEnterTrigger(this, &CZoeticGlyphCard::BeforeAnimate);
	AddLeaveTrigger(this, &CZoeticGlyphCard::BeforeRemove);

	// When this Aura is put into a graveyard from the battlefield, discover 3.
	AddDiesTrigger(this, &CZoeticGlyphCard::BeforeDiscover);
}

bool CZoeticGlyphCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pArtifact = GetEnchantedOn();
	if (!pArtifact || pArtifact->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield ||
		pArtifact->GetCardType().IsCreature() || pArtifact->GetIsAlsoA() || m_apAnimate.get())
		return true;

	m_apAnimate.reset(new CCardIsAlsoAModifier(GOLEM_GLYPH_TOKEN_NAME, GOLEM_GLYPH_TOKEN_ID, pAction->GetController()));
	m_apAnimate->ApplyTo(pArtifact);
	m_pAnimated = pArtifact;
	return true;
}

bool CZoeticGlyphCard::BeforeRemove(CAbilityAction* pAction)
{
	if (m_apAnimate.get() && m_pAnimated && m_pAnimated->GetZoneId() == ZoneId::Battlefield)
		m_apAnimate->RemoveFrom(m_pAnimated);
	m_apAnimate.reset();
	m_pAnimated = NULL;
	return true;
}

bool CZoeticGlyphCard::BeforeDiscover(CAbilityAction* pAction)
{
	m_Discover.Discover(3);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
CLciTransformArtifactBase::CLciTransformArtifactBase(CGame* pGame, LPCTSTR strCardName, CardType cardType, UINT nID,
	LPCTSTR strCostText, LPCTSTR strBackName, CardType backAddTypes, CardType backRemoveTypes)
	: CDoubleFacedInPlaySpellCard(pGame, strCardName, cardType, nID,
		strCostText, strBackName, AbilityType::Artifact)
{
	AddCardModifier(new CCardTypeModifier(backAddTypes, FALSE, backRemoveTypes));
}

void CLciTransformArtifactBase::SetFace(CAbility* pAbility, BOOL bFirstFace)
{
	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(pAbility,
			CPlayableIfTrait::PlayableCallback(this,
				bFirstFace ? &CDoubleFacedInPlaySpellCard::CanPlayFirstFace : &CDoubleFacedInPlaySpellCard::CanPlaySecondFace)));
	pAbility->Add(cpTrait.GetPointer());
}

void CLciTransformArtifactBase::AddBackManaAbility(LPCTSTR strMana)
{
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, strMana));
	cpAbility->AddTapCost();
	SetFace(cpAbility.GetPointer(), FALSE);
	AddAbility(cpAbility.GetPointer());
}

void CLciTransformArtifactBase::DoTransform()
{
	if (IsFirstFaceInPlay())
	{
		CFaceTransformModifier pModifier = CFaceTransformModifier();
		pModifier.ApplyTo(this);
	}
}

BOOL CLciTransformArtifactBase::IsFirstFaceInPlay() const
{
	return GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced();
}

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
CBloodthornFlailCard::CBloodthornFlailCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bloodthorn Flail"), CardType::Artifact | CardType::Equipment, nID,
		BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +2/+1. Equip-Pay {3} or discard a card.
	AddSimpleEquip(this, _T("3"), 2, 1, CreatureKeyword::Null);

	counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("")));
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	AddEquipBonus(cpAbility.GetPointer(), this, 2, 1, CreatureKeyword::Null);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBuriedTreasureCard::CBuriedTreasureCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Buried Treasure"), CardType::Artifact | CardType::Treasure, nID,
		_T("2"), AbilityType::Artifact)
	, m_Discover(this)
{
	// {T}, Sacrifice this artifact: Add one mana of any color.
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		AddAbility(cpAbility.GetPointer());
	}

	// {5}, Exile this card from your graveyard: Discover 5. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5")));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->AddExileCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Discover 5. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBuriedTreasureCard::BeforeDiscover));
	AddAbility(cpAbility.GetPointer());
}

bool CBuriedTreasureCard::BeforeDiscover(CAbilityAction* pAction)
{
	m_Discover.Discover(5);
	return true;
}

//____________________________________________________________________________
//
CChimilTheInnerSunCard::CChimilTheInnerSunCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Chimil, the Inner Sun"), CardType::Artifact | CardType::Legendary, nID,
		_T("6"), AbilityType::Artifact)
	, m_Discover(this)
{
	{
		// Spells you control can't be countered. (as Prowling Serpopard)
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this,
				PlayerEffectType::SpellsCantBeCountered,
				reinterpret_cast<int>(CCardFilter::GetFilter(_T("cards")))));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, discover 5.
	AddStepTrigger<CChimilTheInnerSunCard>(this, NodeId::EndStep, false, NULL, &CChimilTheInnerSunCard::BeforeDiscover);
}

bool CChimilTheInnerSunCard::BeforeDiscover(CAbilityAction* pAction)
{
	m_Discover.Discover(5);
	return true;
}

//____________________________________________________________________________
//
CContestedGameBallCard::CContestedGameBallCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Contested Game Ball"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	{
		// Whenever you're dealt combat damage, the attacking player gains control of this artifact and untaps it.
		counted_ptr<DamageAbility> cpAbility(::CreateObject<DamageAbility>(this));
		cpAbility->SetOptionalType(DamageAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(DamageAbility::ContextFunction(this, &CContestedGameBallCard::SetDamageContext));
		cpAbility->SetBeforeResolveSelectionCallback(DamageAbility::BeforeResolveSelectionCallback(this, &CContestedGameBallCard::BeforeControl));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}, {T}: Draw a card and put a point counter on this artifact. Then if it has five or more point counters on it, sacrifice
		// it and create a Treasure token.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Draw a card and put a point counter on this artifact. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CContestedGameBallCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CContestedGameBallCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	if (pToPlayer != GetController() || !pFromCard || pFromCard->GetController() == GetController())
		return false;
	triggerContext.nValue1 = (DWORD)pFromCard->GetController();
	return true;
}

bool CContestedGameBallCard::BeforeControl(DamageAbility::TriggeredActionType* pAction)
{
	CPlayer* pAttacker = (CPlayer*)pAction->GetTriggerContext().nValue1;
	if (!pAttacker || GetZoneId() != ZoneId::Battlefield)
		return true;

	if (GetController() != pAttacker)
		CTransferControlModifier(GetGame(), this, this).ApplyTo(pAttacker);
	CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

bool CContestedGameBallCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CCardCounterModifier(POINT_COUNTER, +1).ApplyTo(this);
	if (GetCounterContainer()->GetCounter(POINT_COUNTER)->GetCount() >= 5)
	{
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pController).ApplyTo(this);
		CreateTreasure(GetGame(), pController, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CDeconstructionHammerCard::CDeconstructionHammerCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Deconstruction Hammer"), CardType::Null, nID, WHITE_MANA_TEXT)
{
	// Equipped creature gets +1/+1. Equip {1}
	AddSimpleEquip(this, _T("1"), 1, 1, CreatureKeyword::Null);

	// Equipped creature has "{3}, {T}, Sacrifice Deconstruction Hammer: Destroy target artifact or enchantment."
	// Partial: the ability is the Equipment's, with the equipped creature tapped as a cost.
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this, _T("3"),
			new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false),
			ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));
	cpAbility->GetCost().AddTapCardCost(1, &m_EquippedFilter);
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CDiamondPickAxeCard::CDiamondPickAxeCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Diamond Pick-Axe"), CardType::Null, nID, RED_MANA_TEXT)
{
	// Indestructible
	GetCardKeyword()->AddIndestructible(FALSE);

	// Equipped creature gets +1/+1. Equip {2}
	AddSimpleEquip(this, _T("2"), 1, 1, CreatureKeyword::Null);

	// Equipped creature has "Whenever this creature attacks, create a Treasure token." (the trigger is the Equipment's)
	counted_ptr<LciEquippedAttackAbility> cpAbility(::CreateObject<LciEquippedAttackAbility>(this));
	cpAbility->SetOptionalType(LciEquippedAttackAbility::OptionalType::Required);
	cpAbility->SetContextFunction(LciEquippedAttackAbility::ContextFunction(this, &CDiamondPickAxeCard::SetEquippedAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDiamondPickAxeCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());
}

bool CDiamondPickAxeCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CDuskRoseReliquaryCard::CDuskRoseReliquaryCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dusk Rose Reliquary"), CardType::Artifact, nID,
		WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false))
	, m_Ward(this)
{
	// As an additional cost to cast this spell, sacrifice an artifact or creature.
	GetSpells().GetAt(0)->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);

	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// When this artifact enters, exile target artifact or creature an opponent controls until this artifact leaves the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CDuskRoseReliquaryCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CDuskRoseReliquaryCard::BeforeReturn);
}

bool CDuskRoseReliquaryCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CDuskRoseReliquaryCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CExplorersCacheCard::CExplorersCacheCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Explorer's Cache"), CardType::Artifact, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Artifact)
{
	// This artifact enters with two +1/+1 counters on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 2, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	{
		// (keeps the +1/+1 counters of your creatures as they change, as Skyclave Shadowcat: the engine removes the counters before
		// the moved event)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CExplorersCacheCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a creature you control with a +1/+1 counter on it dies, put a +1/+1 counter on this artifact.
	AddAnotherCreatureDiesTrigger(this, &CExplorersCacheCard::SetDiesContext, &CExplorersCacheCard::BeforeCounter);

	{
		// {T}: Move a +1/+1 counter from this artifact onto target creature. Activate only as a sorcery.
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(_T("+1/+1")), -1);
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CExplorersCacheCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name,
	int old, int n_value)
{
	if (pFromCard && pFromCard != this && pFromCard->GetZoneId() == ZoneId::Battlefield && (CString)name == _T("+1/+1"))
		m_Counters[pFromCard] = n_value;
	return false;
}

bool CExplorersCacheCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	std::map<CCard*, int>::iterator it = m_Counters.find(pCard);
	if (it == m_Counters.end())
		return false;
	int nCounters = it->second;
	m_Counters.erase(it);
	return nCounters > 0;
}

bool CExplorersCacheCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CFabricationFoundryCard::CFabricationFoundryCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Fabrication Foundry"), CardType::Artifact, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// {T}: Add {W}. Spend this mana only to cast an artifact spell or activate an ability of an artifact source.
	// Partial: the engine has no restricted mana; the mana can be spent on anything.
	AddTapManaAbility(this, WHITE_MANA_TEXT);

	// {2}{W}, {T}, Exile one or more other artifacts you control with total mana value X: Return target artifact card with mana value
	// X or less from your graveyard to the battlefield. Activate only as a sorcery.
	// Not implemented: a cost with a total mana value chosen as it's paid.
}

//____________________________________________________________________________
//
CGlowcapLanternCard::CGlowcapLanternCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Glowcap Lantern"), CardType::Null, nID, GREEN_MANA_TEXT)
{
	// Equip {2}
	AddSimpleEquip(this, _T("2"), 0, 0, CreatureKeyword::Null);

	// Equipped creature has "You may look at the top card of your library any time"
	// Not implemented: looking at the top card of the library.

	// and "Whenever this creature attacks, it explores." (the trigger is the Equipment's)
	counted_ptr<LciEquippedAttackAbility> cpAbility(::CreateObject<LciEquippedAttackAbility>(this));
	cpAbility->SetOptionalType(LciEquippedAttackAbility::OptionalType::Required);
	cpAbility->SetContextFunction(LciEquippedAttackAbility::ContextFunction(this, &CGlowcapLanternCard::SetEquippedAttackContext));
	cpAbility->SetBeforeResolveSelectionCallback(LciEquippedAttackAbility::BeforeResolveSelectionCallback(this, &CGlowcapLanternCard::BeforeExplore));
	AddAbility(cpAbility.GetPointer());
}

bool CGlowcapLanternCard::BeforeExplore(LciEquippedAttackAbility::TriggeredActionType* pAction)
{
	CCard* pCreature = (CCard*)pAction->GetTriggerContext().nValue1;
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CExploreSupport::Explore(pCreature);
	return true;
}

//____________________________________________________________________________
//
CHuntersBlowgunCard::CHuntersBlowgunCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Hunter's Blowgun"), CardType::Null, nID, _T("1"))
	, m_DuringYourTurn(this)
{
	// Equipped creature gets +1/+1. Equip {2}
	// Equipped creature has deathtouch during your turn. Otherwise, it has reach.
	// (reach only matters when it blocks, in the opponents' turns: the equipped creature always has reach)
	AddSimpleEquip(this, _T("2"), 1, 1, CreatureKeyword::Reach);

	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new EquippedByComparer(this),
			Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Deathtouch);
	m_DuringYourTurn.Add(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
	m_DuringYourTurn.AddTurnTriggers();
}

//____________________________________________________________________________
//
CMephiticDraughtCard::CMephiticDraughtCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mephitic Draught"), CardType::Artifact, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// When this artifact enters or is put into a graveyard from the battlefield, you draw a card and you lose 1 life.
	AddEnterTrigger(this, &CMephiticDraughtCard::BeforeDraw);
	AddDiesTrigger(this, &CMephiticDraughtCard::BeforeDraw);
}

bool CMephiticDraughtCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
COrazcaPuzzleDoorCard::COrazcaPuzzleDoorCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Orazca Puzzle-Door"), CardType::Artifact, nID,
		BLUE_MANA_TEXT, AbilityType::Artifact)
{
	// {1}, {T}, Sacrifice this artifact: Look at the top two cards of your library. Put one of those cards into your hand and the
	// other into your graveyard. (as Ral, Izzet Viceroy)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Look at the top two cards of your library. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COrazcaPuzzleDoorCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool COrazcaPuzzleDoorCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = pController->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > 2)
		nCount = 2;
	if (nCount <= 0)
		return true;

	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nCount, CZoneModifier::RoleType::PrimaryPlayer);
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
	pModifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CPirateHatCard::CPirateHatCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Pirate Hat"), CardType::Null, nID, _T("1") BLUE_MANA_TEXT)
{
	// Equipped creature gets +1/+1. Equip Pirate {1}. Equip {2}
	{
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("1"),
			new CreatureTypeComparer(CREATURE_TYPE(Pirate), false)));
		AddEquipBonus(cpAbility.GetPointer(), this, 1, 1, CreatureKeyword::Null);
		AddAbility(cpAbility.GetPointer());
	}
	AddSimpleEquip(this, _T("2"), 1, 1, CreatureKeyword::Null);

	// Equipped creature has "Whenever this creature attacks, draw a card, then discard a card." (the trigger is the Equipment's)
	counted_ptr<LciEquippedAttackAbility> cpAbility(::CreateObject<LciEquippedAttackAbility>(this));
	cpAbility->SetOptionalType(LciEquippedAttackAbility::OptionalType::Required);
	cpAbility->SetContextFunction(LciEquippedAttackAbility::ContextFunction(this, &CPirateHatCard::SetEquippedAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPirateHatCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CPirateHatCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRunawayBoulderCard::CRunawayBoulderCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Runaway Boulder"), CardType::Artifact, nID,
		_T("6"), AbilityType::Artifact)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this artifact enters, it deals 6 damage to target creature an opponent controls.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRunawayBoulderCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CRunawayBoulderCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreature(this, pAction->GetAssociatedCard(), 6);
	return false;
}

//____________________________________________________________________________
//
CSunfireTorchCard::CSunfireTorchCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Sunfire Torch"), CardType::Null, nID, RED_MANA_TEXT)
{
	// Equipped creature gets +1/+0. Equip {1}
	AddSimpleEquip(this, _T("1"), 1, 0, CreatureKeyword::Null);

	// Equipped creature has "Whenever this creature attacks, you may sacrifice Sunfire Torch. When you do, this creature deals 2
	// damage to any target." (the trigger is the Equipment's: an optional trigger with the target, that sacrifices it as it resolves)
	counted_ptr<LciEquippedAttackTargetAbility> cpAbility(::CreateObject<LciEquippedAttackTargetAbility>(this));
	cpAbility->SetOptionalType(LciEquippedAttackTargetAbility::OptionalType::Optional);
	SetAnyTarget(&cpAbility->GetTargeting());
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(LciEquippedAttackTargetAbility::ContextFunction(this, &CSunfireTorchCard::SetEquippedAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSunfireTorchCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CSunfireTorchCard::BeforeDamage(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = GetEquippedCreature();
	if (!pCreature || GetZoneId() != ZoneId::Battlefield)
		return false;

	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pAction->GetController()).ApplyTo(this);
	if (GetZoneId() != ZoneId::Battlefield)
		DealDamageToAnyTarget(pCreature, pAction, 2);
	return false;
}

//____________________________________________________________________________
//
CSwashbucklersWhipCard::CSwashbucklersWhipCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Swashbuckler's Whip"), CardType::Null, nID, _T("1"))
	, m_Discover(this)
{
	// Equipped creature has reach. Equip {1}
	AddSimpleEquip(this, _T("1"), 0, 0, CreatureKeyword::Reach);

	// Equipped creature has "{2}, {T}: Tap target artifact or creature," and "{8}, {T}: Discover 10."
	// Partial: the abilities are the Equipment's, with the equipped creature tapped as a cost.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"),
				new CardTypeComparer(CardType::Artifact | CardType::Creature, false), FALSE));
		cpAbility->GetCost().AddTapCardCost(1, &m_EquippedFilter);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(TRUE));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("8")));
		cpAbility->GetCost().AddTapCardCost(1, &m_EquippedFilter);
		cpAbility->SetAbilityText(_T("Discover 10. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSwashbucklersWhipCard::BeforeDiscover));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSwashbucklersWhipCard::BeforeDiscover(CAbilityAction* pAction)
{
	m_Discover.Discover(10);
	return true;
}

//____________________________________________________________________________
//
CTarriansSoulcleaverCard::CTarriansSoulcleaverCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Tarrian's Soulcleaver"), CardType::Legendary, nID, _T("1"))
{
	// Equipped creature has vigilance. Equip {2}
	AddSimpleEquip(this, _T("2"), 0, 0, CreatureKeyword::Vigilance);

	// Whenever another artifact or creature is put into a graveyard from the battlefield, put a +1/+1 counter on equipped creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTarriansSoulcleaverCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTarriansSoulcleaverCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CTarriansSoulcleaverCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard != this;
}

bool CTarriansSoulcleaverCard::BeforeCounter(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = GetEquippedCreature();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCreature, 1);
	return true;
}

//____________________________________________________________________________
//
CTinkersToteCard::CTinkersToteCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Tinker's Tote"), CardType::Artifact, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// When this artifact enters, create two 1/1 colorless Gnome artifact creature tokens.
	AddEnterTrigger(this, &CTinkersToteCard::BeforeGnomes);

	// {W}, Sacrifice this artifact: You gain 3 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, WHITE_MANA_TEXT));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("You gain 3 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTinkersToteCard::BeforeLife));
	AddAbility(cpAbility.GetPointer());
}

bool CTinkersToteCard::BeforeGnomes(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), GNOME_TOKEN_NAME, GNOME_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return true;
}

bool CTinkersToteCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CTheMillenniumCalendarCard::CTheMillenniumCalendarCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Millennium Calendar"), CardType::Artifact | CardType::Legendary, nID,
		_T("1"), AbilityType::Artifact)
{
	{
		// Whenever you untap one or more permanents during your untap step, put that many time counters on The Millennium Calendar.
		// (the counters are put without the stack, one for each permanent that untaps)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenOrientationChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetFromOrientation(Orientation::Tap);
		cpAbility->GetTrigger().SetToOrientation(Orientation::Untap);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTheMillenniumCalendarCard::SetUntapContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}, {T}: Double the number of time counters on The Millennium Calendar.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Double the number of time counters. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheMillenniumCalendarCard::BeforeDouble));
		AddAbility(cpAbility.GetPointer());
	}

	// When there are 1,000 or more time counters on The Millennium Calendar, sacrifice it and each opponent loses 1,000 life. (checked
	// each time counters are put on it)
}

bool CTheMillenniumCalendarCard::SetUntapContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, Orientation fromOrientation, Orientation toOrientation) const
{
	CNode* pNode = GetGame()->GetCurrentNode();
	if (!pCard || GetZoneId() != ZoneId::Battlefield || GetGame()->GetActivePlayer() != GetController() ||
		!pNode || pNode->GetNodeId() != NodeId::UntapStep)
		return false;

	CCardCounterModifier(TIME_COUNTER_LCI, +1).ApplyTo(const_cast<CTheMillenniumCalendarCard*>(this));
	CheckThousand();
	return false;
}

bool CTheMillenniumCalendarCard::BeforeDouble(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	int nCount = GetCounterContainer()->GetCounter(TIME_COUNTER_LCI)->GetCount();
	if (nCount > 0)
		CCardCounterModifier(TIME_COUNTER_LCI, nCount).ApplyTo(this);
	CheckThousand();
	return true;
}

void CTheMillenniumCalendarCard::CheckThousand() const
{
	CTheMillenniumCalendarCard* pThis = const_cast<CTheMillenniumCalendarCard*>(this);
	if (GetZoneId() != ZoneId::Battlefield || pThis->GetCounterContainer()->GetCounter(TIME_COUNTER_LCI)->GetCount() < 1000)
		return;

	CPlayer* pController = GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pController).ApplyTo(pThis);
	DrainOpponents(pThis, pController, 1000, FALSE);
}

//____________________________________________________________________________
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

CTheSkullsporeNexusCard::CTheSkullsporeNexusCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Skullspore Nexus"), CardType::Artifact | CardType::Legendary, nID,
		_T("6") GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Artifact)
{
	// This spell costs {X} less to cast, where X is the greatest power among creatures you control. (as Ghalta)
	AddCountReductionSpells(this, m_Reductions, 6, GREEN_MANA_TEXT GREEN_MANA_TEXT, 1, &LciGreatestPower);

	{
		// Whenever one or more nontoken creatures you control die, create a green Fungus Dinosaur creature token with base power and
		// toughness each equal to the total power of those creatures.
		// Partial: one token for each creature that dies.
		counted_ptr<DiesAbility> cpAbility(::CreateObject<DiesAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(DiesAbility::OptionalType::Required);
		cpAbility->SetContextFunction(DiesAbility::ContextFunction(this, &CTheSkullsporeNexusCard::SetDiesContext));
		cpAbility->SetBeforeResolveSelectionCallback(DiesAbility::BeforeResolveSelectionCallback(this, &CTheSkullsporeNexusCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}, {T}: Double target creature's power until end of turn.
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new AnyCreatureComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheSkullsporeNexusCard::BeforeDouble));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTheSkullsporeNexusCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || pCreature->GetCardType().IsToken())
		return false;
	int nPower = (int)pCreature->GetLastKnownPower();
	triggerContext.nValue1 = (DWORD)(nPower > 0 ? nPower : 0);
	return true;
}

bool CTheSkullsporeNexusCard::BeforeToken(DiesAbility::TriggeredActionType* pAction)
{
	int nPower = (int)pAction->GetTriggerContext().nValue1;
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), FUNGUS_DINOSAUR_A_TOKEN_NAME, FUNGUS_DINOSAUR_A_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens)
		.ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		SetBasePowerToughness(tokens.GetAt(i), nPower, nPower, FALSE);
	return true;
}

bool CTheSkullsporeNexusCard::BeforeDouble(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pCreature)
		pCreature = dynamic_cast<CCreatureCard*>(GetFirstCardTarget(pAction));
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield && (int)pCreature->GetPower() > 0)
		PumpCreature(pCreature, (int)pCreature->GetPower(), 0);
	return false;
}

//____________________________________________________________________________
//
CBrasssTunnelGrinderCard::CBrasssTunnelGrinderCard(CGame* pGame, UINT nID)
	: CLciTransformArtifactBase(pGame, _T("Brass's Tunnel-Grinder"), CardType::Artifact | CardType::Legendary, nID,
		_T("2") RED_MANA_TEXT, _T("Tecutlan, the Searing Rift"), CardType::NonbasicLand | CardType::Cave, CardType::Artifact)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBrasssTunnelGrinderCard::OnSelected))
{
	// When Brass's Tunnel-Grinder enters, discard any number of cards, then draw that many cards plus one.
	AddEnterTrigger(this, &CBrasssTunnelGrinderCard::BeforeRummage);

	// At the beginning of your end step, if you descended this turn, put a bore counter on Brass's Tunnel-Grinder. Then if there are
	// three or more bore counters on it, remove those counters and transform it.
	AddStepTrigger(this, NodeId::EndStep, false, &CBrasssTunnelGrinderCard::SetDescendContext, &CBrasssTunnelGrinderCard::BeforeBore);

	// Tecutlan, the Searing Rift: {T}: Add {R}.
	AddBackManaAbility(RED_MANA_TEXT);

	// Tecutlan, the Searing Rift: Whenever you cast a permanent spell using mana produced by Tecutlan, discover X, where X is that
	// spell's mana value.
	// Not implemented: the engine doesn't know where the mana came from.
}

bool CBrasssTunnelGrinderCard::BeforeRummage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	if (pHand->GetSize() == 0)
	{
		DrawCards(GetGame(), pController, 1);
		return true;
	}

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)pHand->GetAt(i);
		entry.cpAssociatedCard = pHand->GetAt(i);
		entry.strText.Format(_T("Discard %s"), pHand->GetAt(i)->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pController);
	return true;
}

void CBrasssTunnelGrinderCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nDiscarded = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard && pCard->GetZoneId() == ZoneId::Hand)
		{
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);
			if (pCard->GetZoneId() != ZoneId::Hand)
				++nDiscarded;
		}
	}
	DrawCards(GetGame(), pSelectionPlayer, nDiscarded + 1);
}

bool CBrasssTunnelGrinderCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsFirstFaceInPlay() && GetController()->HasDescended();
}

bool CBrasssTunnelGrinderCard::BeforeBore(CAbilityAction* pAction)
{
	if (!IsFirstFaceInPlay())
		return true;

	CCardCounterModifier(BORE_COUNTER, +1).ApplyTo(this);
	int nCount = GetCounterContainer()->GetCounter(BORE_COUNTER)->GetCount();
	if (nCount >= 3)
	{
		CCardCounterModifier(BORE_COUNTER, -nCount).ApplyTo(this);
		DoTransform();
	}
	return true;
}

CTecutlanTheSearingRiftCard::CTecutlanTheSearingRiftCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Tecutlan, the Searing Rift"), nID, CardType::Legendary | CardType::Cave)
{
	// The back face of Brass's Tunnel-Grinder (its abilities are in that card)
	AddTapManaAbility(this, RED_MANA_TEXT);
}

//____________________________________________________________________________
//
CDowsingDeviceCard::CDowsingDeviceCard(CGame* pGame, UINT nID)
	: CLciTransformArtifactBase(pGame, _T("Dowsing Device"), CardType::Artifact, nID,
		_T("1") RED_MANA_TEXT, _T("Geode Grotto"), CardType::NonbasicLand | CardType::Cave, CardType::Artifact)
{
	{
		// Whenever this artifact or another artifact you control enters, up to one target creature you control gets +1/+0 and gains
		// haste until end of turn. Then transform this artifact if you control four or more artifacts.
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("artifacts")));
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDowsingDeviceCard::SetEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDowsingDeviceCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}

	// Geode Grotto: {T}: Add {R}.
	AddBackManaAbility(RED_MANA_TEXT);
	{
		// Geode Grotto: {2}{R}, {T}: Until end of turn, target creature gains haste and gets +X/+0, where X is the number of artifacts
		// you control. Activate only as a sorcery.
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") RED_MANA_TEXT, new AnyCreatureComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDowsingDeviceCard::BeforeGrotto));
		SetFace(cpAbility.GetPointer(), FALSE);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDowsingDeviceCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return IsFirstFaceInPlay();
}

bool CDowsingDeviceCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pTarget, 1, 0, CreatureKeyword::Haste);
	if (IsFirstFaceInPlay() && CountYourArtifacts(this) >= 4)
		DoTransform();
	return false;
}

bool CDowsingDeviceCard::BeforeGrotto(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget)
		pTarget = GetFirstCardTarget(pAction);
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pTarget, CountYourArtifacts(this), 0, CreatureKeyword::Haste);
	return false;
}

CGeodeGrottoCard::CGeodeGrottoCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Geode Grotto"), nID, CardType::Cave)
{
	// The back face of Dowsing Device (its abilities are in that card)
	AddTapManaAbility(this, RED_MANA_TEXT);
}

//____________________________________________________________________________
//
CMatzalantliTheGreatDoorCard::CMatzalantliTheGreatDoorCard(CGame* pGame, UINT nID)
	: CLciTransformArtifactBase(pGame, _T("Matzalantli, the Great Door"), CardType::Artifact | CardType::Legendary, nID,
		_T("3"), _T("The Core"), CardType::NonbasicLand, CardType::Artifact)
{
	{
		// {T}: Draw a card, then discard a card.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Draw a card, then discard a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMatzalantliTheGreatDoorCard::BeforeLoot));
		SetFace(cpAbility.GetPointer(), TRUE);
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {4}, {T}: Transform Matzalantli. Activate only if there are four or more permanent types among cards in your graveyard.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Transform Matzalantli. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMatzalantliTheGreatDoorCard::BeforeTransform));
		SetFace(cpAbility.GetPointer(), TRUE);
		AddPlayableIf(this, cpAbility.GetPointer(), &CMatzalantliTheGreatDoorCard::CanTransform);
		AddAbility(cpAbility.GetPointer());
	}

	// The Core: Fathomless descent - {T}: Add X mana of any one color, where X is the number of permanent cards in your graveyard.
	// (one mana ability for each color; the mana is added in its resolution, as Nyx Lotus)
	typedef bool (CMatzalantliTheGreatDoorCard::*Callback)(CAbilityAction*);
	Callback callbacks[] = { &CMatzalantliTheGreatDoorCard::BeforeWhite, &CMatzalantliTheGreatDoorCard::BeforeBlue,
		&CMatzalantliTheGreatDoorCard::BeforeBlack, &CMatzalantliTheGreatDoorCard::BeforeRed, &CMatzalantliTheGreatDoorCard::BeforeGreen };
	LPCTSTR texts[] = { _T("Add {W} for each permanent card in your graveyard"), _T("Add {U} for each permanent card in your graveyard"),
		_T("Add {B} for each permanent card in your graveyard"), _T("Add {R} for each permanent card in your graveyard"),
		_T("Add {G} for each permanent card in your graveyard") };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(texts[i]);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, callbacks[i]));
		SetFace(cpAbility.GetPointer(), FALSE);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMatzalantliTheGreatDoorCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

BOOL CMatzalantliTheGreatDoorCard::CanTransform(BOOL bIncludeTricks)
{
	CardType types[] = { CardType::Artifact, CardType::Battle, CardType::Creature, CardType::_Enchantment, CardType::_Land,
		CardType::Planeswalker };
	CZone* pGraveyard = GetController()->GetZoneById(ZoneId::Graveyard);
	int nTypes = 0;
	for (int t = 0; t < 6; ++t)
	{
		CardTypeComparer comparer(types[t], false);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			if (comparer(pGraveyard->GetAt(i)))
			{
				++nTypes;
				break;
			}
	}
	return nTypes >= 4;
}

bool CMatzalantliTheGreatDoorCard::BeforeTransform(CAbilityAction* pAction)
{
	DoTransform();
	return true;
}

void CMatzalantliTheGreatDoorCard::AddCoreMana(CPlayer* pPlayer, LPCTSTR strMana)
{
	int nCount = LciCountPermanentCardsInGraveyard(pPlayer);
	CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(strMana));
	for (int i = 0; i < nCount; ++i)
		pModifier.ApplyTo(pPlayer);
}

bool CMatzalantliTheGreatDoorCard::BeforeWhite(CAbilityAction* pAction)
{
	AddCoreMana(pAction->GetController(), WHITE_MANA_TEXT);
	return true;
}

bool CMatzalantliTheGreatDoorCard::BeforeBlue(CAbilityAction* pAction)
{
	AddCoreMana(pAction->GetController(), BLUE_MANA_TEXT);
	return true;
}

bool CMatzalantliTheGreatDoorCard::BeforeBlack(CAbilityAction* pAction)
{
	AddCoreMana(pAction->GetController(), BLACK_MANA_TEXT);
	return true;
}

bool CMatzalantliTheGreatDoorCard::BeforeRed(CAbilityAction* pAction)
{
	AddCoreMana(pAction->GetController(), RED_MANA_TEXT);
	return true;
}

bool CMatzalantliTheGreatDoorCard::BeforeGreen(CAbilityAction* pAction)
{
	AddCoreMana(pAction->GetController(), GREEN_MANA_TEXT);
	return true;
}

CTheCoreCard::CTheCoreCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("The Core"), nID, CardType::Legendary)
{
	// The back face of Matzalantli, the Great Door (its abilities are in that card)
}

//____________________________________________________________________________
//
CTarriansJournalCard::CTarriansJournalCard(CGame* pGame, UINT nID)
	: CLciTransformArtifactBase(pGame, _T("Tarrian's Journal"), CardType::Artifact | CardType::Legendary, nID,
		_T("1") BLACK_MANA_TEXT, _T("The Tomb of Aclazotz"), CardType::NonbasicLand | CardType::Cave, CardType::Artifact)
	, m_SacrificeFilter(_T("another artifact or creature"), _T("other artifacts or creatures"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	{
		// {T}, Sacrifice another artifact or creature: Draw a card. Activate only as a sorcery.
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T(""), 1));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		SetFace(cpAbility.GetPointer(), TRUE);
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}, {T}, Discard your hand: Transform Tarrian's Journal.
		// Partial: the hand is discarded as the ability resolves.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Discard your hand: Transform Tarrian's Journal. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTarriansJournalCard::BeforeTransform));
		SetFace(cpAbility.GetPointer(), TRUE);
		AddAbility(cpAbility.GetPointer());
	}

	// The Tomb of Aclazotz: {T}: Add {B}.
	AddBackManaAbility(BLACK_MANA_TEXT);

	// The Tomb of Aclazotz: {T}: You may cast a creature spell from your graveyard this turn. If you do, it enters with a finality
	// counter on it and is a Vampire in addition to its other types.
	// Not implemented: casting a creature spell from the graveyard.
}

bool CTarriansJournalCard::BeforeTransform(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCountedCardContainer hand;
	for (int i = 0; i < pHand->GetSize(); ++i)
		hand.AddCard(pHand->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < hand.GetSize(); ++i)
		if (hand.GetAt(i)->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pController).ApplyTo(hand.GetAt(i));
	DoTransform();
	return true;
}

CTheTombOfAclazotzCard::CTheTombOfAclazotzCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("The Tomb of Aclazotz"), nID, CardType::Legendary | CardType::Cave)
{
	// The back face of Tarrian's Journal (its abilities are in that card)
	AddTapManaAbility(this, BLACK_MANA_TEXT);
}

//____________________________________________________________________________
//
CTheEverflowingWellCard::CTheEverflowingWellCard(CGame* pGame, UINT nID)
	: CLciTransformArtifactBase(pGame, _T("The Everflowing Well"), CardType::Artifact | CardType::Legendary, nID,
		_T("2") BLUE_MANA_TEXT, _T("The Myriad Pools"), CardType::NonbasicLand, CardType::Null)
{
	// When The Everflowing Well enters, mill two cards, then draw two cards.
	AddEnterTrigger(this, &CTheEverflowingWellCard::BeforeMillDraw);

	// Descend 8 - At the beginning of your upkeep, if there are eight or more permanent cards in your graveyard, transform The
	// Everflowing Well.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CTheEverflowingWellCard::SetDescendContext, &CTheEverflowingWellCard::BeforeTransform);

	// The Myriad Pools: {T}: Add {U}.
	AddBackManaAbility(BLUE_MANA_TEXT);

	// The Myriad Pools: Whenever you cast a permanent spell using mana produced by The Myriad Pools, up to one other target permanent
	// you control becomes a copy of that spell until end of turn.
	// Not implemented: the engine doesn't know where the mana came from.
}

bool CTheEverflowingWellCard::BeforeMillDraw(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

bool CTheEverflowingWellCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsFirstFaceInPlay() && LciCountPermanentCardsInGraveyard(GetController()) >= 8;
}

bool CTheEverflowingWellCard::BeforeTransform(CAbilityAction* pAction)
{
	if (LciCountPermanentCardsInGraveyard(pAction->GetController()) >= 8)
		DoTransform();
	return true;
}

CTheMyriadPoolsCard::CTheMyriadPoolsCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("The Myriad Pools"), nID, CardType::Artifact | CardType::Legendary)
{
	// The back face of The Everflowing Well (its abilities are in that card)
	AddTapManaAbility(this, BLUE_MANA_TEXT);
}

//____________________________________________________________________________
//
CThousandMoonsSmithyCard::CThousandMoonsSmithyCard(CGame* pGame, UINT nID)
	: CLciTransformArtifactBase(pGame, _T("Thousand Moons Smithy"), CardType::Artifact | CardType::Legendary, nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, _T("Barracks of the Thousand"), CardType::NonbasicLand, CardType::Null)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CThousandMoonsSmithyCard::OnSelected))
{
	// When Thousand Moons Smithy enters, create a white Gnome Soldier artifact creature token with "This token's power and toughness
	// are each equal to the number of artifacts and/or creatures you control."
	AddEnterTrigger(this, &CThousandMoonsSmithyCard::BeforeToken);

	// At the beginning of your first main phase, you may tap five untapped artifacts and/or creatures you control. If you do,
	// transform Thousand Moons Smithy.
	AddStepTrigger(this, NodeId::MainPhaseStep, true, &CThousandMoonsSmithyCard::SetMainContext, &CThousandMoonsSmithyCard::BeforeTap);

	// Barracks of the Thousand: {T}: Add {W}.
	AddBackManaAbility(WHITE_MANA_TEXT);

	// Barracks of the Thousand: Whenever you cast an artifact or creature spell using mana produced by Barracks of the Thousand, create
	// a white Gnome Soldier artifact creature token with "..."
	// Not implemented: the engine doesn't know where the mana came from.
}

bool CThousandMoonsSmithyCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), GNOME_SOLDIER_A_TOKEN_NAME, GNOME_SOLDIER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CThousandMoonsSmithyCard::SetMainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (!IsFirstFaceInPlay() || !GetGame()->IsFirstMainPhase())
		return false;
	CCountedCardContainer cards;
	LciGetUntappedArtifactsCreatures(GetController(), cards);
	return cards.GetSize() >= 5;
}

bool CThousandMoonsSmithyCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	LciGetUntappedArtifactsCreatures(pAction->GetController(), cards);
	if (cards.GetSize() < 5 || !IsFirstFaceInPlay())
		return true;

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)cards.GetAt(i);
		entry.cpAssociatedCard = cards.GetAt(i);
		entry.strText.Format(_T("Tap %s"), cards.GetAt(i)->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 5, 5, this, pAction->GetController());
	return true;
}

void CThousandMoonsSmithyCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nTapped = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard && pCard->GetZoneId() == ZoneId::Battlefield && !pCard->GetOrientation()->IsTapped())
		{
			CCardOrientationModifier(TRUE).ApplyTo(pCard);
			++nTapped;
		}
	}
	if (nTapped >= 5)
		DoTransform();
}

CBarracksOfTheThousandCard::CBarracksOfTheThousandCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Barracks of the Thousand"), nID, CardType::Artifact | CardType::Legendary)
{
	// The back face of Thousand Moons Smithy (its abilities are in that card)
	AddTapManaAbility(this, WHITE_MANA_TEXT);
}

//____________________________________________________________________________
//
//____________________________________________________________________________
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

// The materials exiled to craft the back face pBack (NULL if it wasn't crafted)
static const CCountedCardContainer_* LciGetCraftMaterials(CCard* pBack)
{
	CCard* pFront = LciGetFrontFace(pBack);
	if (!pFront)
		return NULL;
	if (CJadeSeedstonesCard* pSeedstones = dynamic_cast<CJadeSeedstonesCard*>(pFront))
		return &pSeedstones->GetCraft().GetMaterials();
	if (CSaheelisLatticeCard* pLattice = dynamic_cast<CSaheelisLatticeCard*>(pFront))
		return &pLattice->GetCraft().GetMaterials();
	return NULL;
}

//____________________________________________________________________________
//
CBraidedNetCard::CBraidedNetCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Braided Net"), CardType::Artifact, nID,
		_T("2") BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Craft(this)
{
	// This artifact enters with three net counters on it.
	GetCounterContainer()->ScheduleCounter(NET_COUNTER, 3, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// {T}, Remove a net counter from this artifact: Tap another target nonland permanent. Its activated abilities can't be activated
	// for as long as it remains tapped.
	// Partial: its activated abilities can still be activated.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
				new NegateCardComparer(new SpecificCardComparer(this))), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(NET_COUNTER), -1);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(TRUE));
	AddAbility(cpAbility.GetPointer());

	// Craft with artifact {1}{U}
	m_Craft.AddCraft(_T("1") BLUE_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), 1, _T("Braided Quipu"),
		_T("Craft with artifact. Activates"));
}

CBraidedQuipuCard::CBraidedQuipuCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Braided Quipu"), CardType::Artifact, nID, CardType::Blue)
{
	// {3}{U}, {T}: Draw a card for each artifact you control, then put this artifact into its owner's library third from the top.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLUE_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Draw a card for each artifact you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBraidedQuipuCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CBraidedQuipuCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), CountYourArtifacts(this));
	// (as a back face that entered as another object, the card that goes to the library is the front face)
	if (GetZoneId() == ZoneId::Battlefield)
		PutThirdFromTop(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CClayFiredBricksCard::CClayFiredBricksCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Clay-Fired Bricks"), CardType::Artifact, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_PlainsFilter(_T("a basic Plains card"), _T("basic Plains cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Plains, false)))
	, m_Craft(this)
{
	// When this artifact enters, search your library for a basic Plains card, reveal it, put it into your hand, then shuffle. You
	// gain 2 life.
	AddEnterTrigger(this, &CClayFiredBricksCard::BeforeSearch);

	// Craft with artifact {5}{W}{W}
	m_Craft.AddCraft(_T("5") WHITE_MANA_TEXT WHITE_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), 1, _T("Cosmium Kiln"),
		_T("Craft with artifact. Activates"));
}

bool CClayFiredBricksCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_PlainsFilter);
	GainLife(this, pAction->GetController(), 2);
	return true;
}

CCosmiumKilnCard::CCosmiumKilnCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Cosmium Kiln"), CardType::Artifact, nID, CardType::White)
{
	// When this artifact enters, create two 1/1 colorless Gnome artifact creature tokens.
	AddEnterTrigger(this, &CCosmiumKilnCard::BeforeGnomes);

	// Creatures you control get +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new AnyCreatureComparer, Power(+1), Life(+1), CreatureKeyword::Null));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CCosmiumKilnCard::BeforeGnomes(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), GNOME_TOKEN_NAME, GNOME_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDireFlailCard::CDireFlailCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dire Flail"), CardType::Artifact | CardType::Equipment, nID,
		RED_MANA_TEXT, AbilityType::Artifact)
	, m_Craft(this)
{
	// Equipped creature gets +2/+0. Equip {1}
	AddSimpleEquip(this, _T("1"), 2, 0, CreatureKeyword::Null);

	// Craft with artifact {3}{R}{R}
	m_Craft.AddCraft(_T("3") RED_MANA_TEXT RED_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), 1, _T("Dire Blunderbuss"),
		_T("Craft with artifact. Activates"));
}

CDireBlunderbussCard::CDireBlunderbussCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Dire Blunderbuss"), CardType::Artifact | CardType::Equipment, nID, CardType::Red)
	, m_OtherArtifactFilter(_T("an artifact other than Dire Blunderbuss"), _T("artifacts other than Dire Blunderbuss"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact, false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Equipped creature gets +3/+0. Equip {1}
	AddSimpleEquip(this, _T("1"), 3, 0, CreatureKeyword::Null);

	// Equipped creature has "Whenever this creature attacks, you may sacrifice an artifact other than Dire Blunderbuss. When you do,
	// this creature deals damage equal to its power to target creature." (the trigger is the Equipment's: an optional trigger with
	// the target, that sacrifices the artifact as it resolves)
	counted_ptr<LciEquippedAttackTargetAbility> cpAbility(::CreateObject<LciEquippedAttackTargetAbility>(this));
	cpAbility->SetOptionalType(LciEquippedAttackTargetAbility::OptionalType::Optional);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(LciEquippedAttackTargetAbility::ContextFunction(this, &CDireBlunderbussCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDireBlunderbussCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CDireBlunderbussCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	if (!pCreature || !EquippedByComparer(this)(pCreature))
		return false;
	// (there must be another artifact to sacrifice)
	return m_OtherArtifactFilter.CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0;
}

bool CDireBlunderbussCard::BeforeDamage(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = LciGetEquippedCreature(this);
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pCreature || !pTarget)
		return false;

	CPlayer* pController = pAction->GetController();
	int nBefore = m_OtherArtifactFilter.CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_OtherArtifactFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	int nAfter = m_OtherArtifactFilter.CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nAfter < nBefore && pCreature->GetZoneId() == ZoneId::Battlefield && (int)pCreature->GetPower() > 0)
		DealDamageToCreature(pCreature, pTarget, (int)pCreature->GetPower());
	return false;
}

//____________________________________________________________________________
//
CIdolOfTheDeepKingCard::CIdolOfTheDeepKingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Idol of the Deep King"), CardType::Artifact, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Artifact)
	, m_Craft(this)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this artifact enters, it deals 2 damage to any target.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CIdolOfTheDeepKingCard::BeforeDamage, false, Characteristic::Negative);
	SetAnyTarget(pTargeting);

	// Craft with artifact {2}{R}
	m_Craft.AddCraft(_T("2") RED_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), 1, _T("Sovereign's Macuahuitl"),
		_T("Craft with artifact. Activates"));
}

bool CIdolOfTheDeepKingCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	return false;
}

CSovereignsMacuahuitlCard::CSovereignsMacuahuitlCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Sovereign's Macuahuitl"), CardType::Artifact | CardType::Equipment, nID, CardType::Red)
{
	// When this Equipment enters, attach it to target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSovereignsMacuahuitlCard::BeforeAttach, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Equipped creature gets +2/+0. Equip {2}
	AddSimpleEquip(this, _T("2"), 2, 0, CreatureKeyword::Null);
}

bool CSovereignsMacuahuitlCard::BeforeAttach(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		AttachEquipment(this, pTarget);
	return false;
}

//____________________________________________________________________________
//
CInvertedIcebergCard::CInvertedIcebergCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Inverted Iceberg"), CardType::Artifact, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Craft(this)
{
	// When this artifact enters, mill a card, then draw a card.
	AddEnterTrigger(this, &CInvertedIcebergCard::BeforeMillDraw);

	// Craft with artifact {4}{U}{U}
	m_Craft.AddCraft(_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), 1, _T("Iceberg Titan"),
		_T("Craft with artifact. Activates"));
}

bool CInvertedIcebergCard::BeforeMillDraw(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

CIcebergTitanCard::CIcebergTitanCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Iceberg Titan"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		Power(6), Life(6), CardType::Blue)
{
	// Whenever this creature attacks, you may tap or untap target artifact or creature.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CIcebergTitanCard::BeforeTapUntap, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	pTargeting->SetSubjectCount(0, 1);
}

bool CIcebergTitanCard::BeforeTapUntap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(pTarget->GetOrientation()->IsTapped() ? FALSE : TRUE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CJadeSeedstonesCard::CJadeSeedstonesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Jade Seedstones"), CardType::Artifact, nID,
		_T("3") GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CJadeSeedstonesCard::OnSelected))
	, m_Craft(this)
{
	// When this artifact enters, distribute three +1/+1 counters among one, two, or three target creatures you control.
	// Partial: the creatures are chosen as it resolves (one counter at a time), not targeted.
	AddEnterTrigger(this, &CJadeSeedstonesCard::BeforeCounters);

	// Craft with creature {5}{G}{G}
	m_Craft.AddCraft(_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, new AnyCreatureComparer, 1, _T("Jadeheart Attendant"),
		_T("Craft with creature. Activates"));
}

bool CJadeSeedstonesCard::BeforeCounters(CAbilityAction* pAction)
{
	OnSelected(std::vector<SelectionEntry>(), 0, pAction->GetController(), 4, 0, 0, 0, 0);
	return true;
}

void CJadeSeedstonesCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	// dwContext1: the counters left (4 is the first call, before any selection)
	int nLeft = (int)dwContext1;
	if (nLeft == 4)
		nLeft = 3;
	else
	{
		for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (it->bSelected && pCard && pCard->GetZoneId() == ZoneId::Battlefield)
				CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
		}
		--nLeft;
	}
	if (nLeft <= 0)
		return;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pSelectionPlayer, TRUE, creatures);
	if (creatures.GetSize() == 0)
		return;

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)creatures.GetAt(i);
		entry.cpAssociatedCard = creatures.GetAt(i);
		entry.strText.Format(_T("Put a +1/+1 counter on %s"), creatures.GetAt(i)->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pSelectionPlayer, (DWORD)nLeft);
}

CJadeheartAttendantCard::CJadeheartAttendantCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Jadeheart Attendant"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		Power(7), Life(7), CardType::Green)
{
	// When this creature enters, you gain life equal to the mana value of the exiled card used to craft it.
	AddEnterTrigger(this, &CJadeheartAttendantCard::BeforeLife);
}

bool CJadeheartAttendantCard::BeforeLife(CAbilityAction* pAction)
{
	const CCountedCardContainer_* pMaterials = LciGetCraftMaterials(this);
	int nLife = 0;
	if (pMaterials)
		for (int i = 0; i < pMaterials->GetSize(); ++i)
			nLife += (int)pMaterials->GetAt(i)->GetConvertedManaCost();
	if (nLife > 0)
		GainLife(this, pAction->GetController(), nLife);
	return true;
}

//____________________________________________________________________________
//
CKaslemsStonetreeCard::CKaslemsStonetreeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Kaslem's Stonetree"), CardType::Artifact, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_Craft(this)
{
	// When this artifact enters, look at the top six cards of your library. You may put a land card from among them onto the
	// battlefield tapped. Put the rest on the bottom in a random order.
	AddEnterTrigger(this, &CKaslemsStonetreeCard::BeforeLook);

	// Craft with Cave {5}{G}
	m_Craft.AddCraft(_T("5") GREEN_MANA_TEXT, new CardTypeComparer(CardType::Cave, false), 1, _T("Kaslem's Strider"),
		_T("Craft with Cave. Activates"));
}

bool CKaslemsStonetreeCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);

	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 6,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("lands")),
		ZoneId::Battlefield, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);

	// (the land enters tapped)
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!before.HasCard(pCard) && CardTypeComparer(CardType::_Land, false)(pCard))
			CCardOrientationModifier(TRUE).ApplyTo(pCard);
	}
	return true;
}

CKaslemsStriderCard::CKaslemsStriderCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Kaslem's Strider"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		Power(5), Life(5), CardType::Green)
{
}

//____________________________________________________________________________
//
CLodestoneNeedleCard::CLodestoneNeedleCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Lodestone Needle"), CardType::Artifact, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Craft(this)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this artifact enters, tap up to one target artifact or creature and put two stun counters on it.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CLodestoneNeedleCard::BeforeStun, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	pTargeting->SetSubjectCount(0, 1);

	// Craft with artifact {2}{U}
	m_Craft.AddCraft(_T("2") BLUE_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), 1, _T("Guidestone Compass"),
		_T("Craft with artifact. Activates"));
}

bool CLodestoneNeedleCard::BeforeStun(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
		CCardCounterModifier(STUN_COUNTER, +2).ApplyTo(pTarget);
	}
	return false;
}

CGuidestoneCompassCard::CGuidestoneCompassCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Guidestone Compass"), CardType::Artifact, nID, CardType::Blue)
{
	// {1}, {T}: Target creature you control explores. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGuidestoneCompassCard::BeforeExplore));
	AddAbility(cpAbility.GetPointer());
}

bool CGuidestoneCompassCard::BeforeExplore(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget)
		pTarget = GetFirstCardTarget(pAction);
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CExploreSupport::Explore(pTarget);
	return false;
}

//____________________________________________________________________________
//
CMastersGuideMuralCard::CMastersGuideMuralCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Master's Guide-Mural"), CardType::Artifact, nID,
		_T("3") WHITE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Craft(this)
{
	// When this artifact enters, create a 4/4 white and blue Golem artifact creature token.
	AddEnterTrigger(this, &CMastersGuideMuralCard::BeforeGolem);

	// Craft with artifact {4}{W}{W}{U}
	m_Craft.AddCraft(_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), 1,
		_T("Master's Manufactory"), _T("Craft with artifact. Activates"));
}

bool CMastersGuideMuralCard::BeforeGolem(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), GOLEM_H_TOKEN_NAME, GOLEM_H_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

CMastersManufactoryCard::CMastersManufactoryCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Master's Manufactory"), CardType::Artifact, nID, CardType::White | CardType::Blue)
	, m_nTurn(-1)
{
	{
		// (remembers the turn in which this artifact or another artifact entered under your control)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("artifacts")));
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMastersManufactoryCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Create a 4/4 white and blue Golem artifact creature token. Activate only if this artifact or another artifact entered the
	// battlefield under your control this turn.
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T(""), GOLEM_H_TOKEN_NAME, GOLEM_H_TOKEN_ID, 1));
	cpAbility->AddTapCost();
	AddPlayableIf(this, cpAbility.GetPointer(), &CMastersManufactoryCard::CanCreate);
	AddAbility(cpAbility.GetPointer());
}

bool CMastersManufactoryCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

BOOL CMastersManufactoryCard::CanCreate(BOOL bIncludeTricks)
{
	return m_nTurn == GetGame()->GetGameTurnNumber();
}

//____________________________________________________________________________
//
COteclanLandmarkCard::COteclanLandmarkCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Oteclan Landmark"), CardType::Artifact, nID,
		WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Craft(this)
{
	// When this artifact enters, scry 2.
	AddEnterTrigger(this, &COteclanLandmarkCard::BeforeScry);

	// Craft with artifact {2}{W}
	m_Craft.AddCraft(_T("2") WHITE_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), 1, _T("Oteclan Levitator"),
		_T("Craft with artifact. Activates"));
}

bool COteclanLandmarkCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

COteclanLevitatorCard::COteclanLevitatorCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Oteclan Levitator"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		Power(1), Life(4), CardType::White)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever this creature attacks, target attacking creature without flying gains flying until end of turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &COteclanLevitatorCard::BeforeFlying, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	pTargeting->GetSubjectCardFilter().AddComparer(
		new NegateCardComparer(new CreatureKeywordComparer(CreatureKeyword::Flying, false)));
}

bool COteclanLevitatorCard::BeforeFlying(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pTarget, 0, 0, CreatureKeyword::Flying);
	return false;
}

//____________________________________________________________________________
//
CSaheelisLatticeCard::CSaheelisLatticeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Saheeli's Lattice"), CardType::Artifact, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Artifact)
	, m_Craft(this)
{
	// When this artifact enters, you may discard a card. If you do, draw two cards.
	AddEnterTrigger(this, &CSaheelisLatticeCard::BeforeDiscard, true);

	// Craft with one or more Dinosaurs {4}{R}
	// Partial: exactly one Dinosaur.
	m_Craft.AddCraft(_T("4") RED_MANA_TEXT, new CreatureTypeComparer(CREATURE_TYPE(Dinosaur), false), 1, _T("Mastercraft Raptor"),
		_T("Craft with a Dinosaur. Activates"));
}

bool CSaheelisLatticeCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	if (nBefore == 0)
		return true;
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() < nBefore)
		DrawCards(GetGame(), pController, 2);
	return true;
}

CMastercraftRaptorCard::CMastercraftRaptorCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Mastercraft Raptor"), CardType::_ArtifactCreature, CREATURE_TYPE(Dinosaur), nID,
		Power(0), Life(4), CardType::Red)
{
	// Mastercraft Raptor's power is equal to the total power of the exiled cards used to craft it. (set as it enters, without the
	// stack)
	AddEnterIfTrigger(this, &CMastercraftRaptorCard::SetEnterContext, &CMastercraftRaptorCard::BeforeNothing);
}

bool CMastercraftRaptorCard::BeforeNothing(CAbilityAction* pAction)
{
	return true;
}

bool CMastercraftRaptorCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CMastercraftRaptorCard* pThis = const_cast<CMastercraftRaptorCard*>(this);
	const CCountedCardContainer_* pMaterials = LciGetCraftMaterials(pThis);
	int nPower = 0;
	if (pMaterials)
		for (int i = 0; i < pMaterials->GetSize(); ++i)
			if (CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pMaterials->GetAt(i)))
				nPower += (int)pCreature->GetPower();
	SetBasePowerToughness(pThis, nPower, 4, FALSE);
	return false;
}

//____________________________________________________________________________
//
CSpringLoadedSawbladesCard::CSpringLoadedSawbladesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Spring-Loaded Sawblades"), CardType::Artifact, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Craft(this)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this artifact enters, it deals 5 damage to target tapped creature an opponent controls.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSpringLoadedSawbladesCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new TappedComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Craft with artifact {3}{W}
	m_Craft.AddCraft(_T("3") WHITE_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), 1, _T("Bladewheel Chariot"),
		_T("Craft with artifact. Activates"));
}

bool CSpringLoadedSawbladesCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreature(this, pAction->GetAssociatedCard(), 5);
	return false;
}

CBladewheelChariotCard::CBladewheelChariotCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Bladewheel Chariot"), CardType::Artifact, nID, CardType::White)
	, m_Crew(this)
	, m_OtherArtifactFilter(_T("another untapped artifact"), _T("other untapped artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact, false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Crew 1
	m_Crew.AddCrewAbility(1, BLADEWHEEL_CHARIOT_VEHICLE_NAME, BLADEWHEEL_CHARIOT_VEHICLE_ID);

	// Tap two other untapped artifacts you control: This Vehicle becomes an artifact creature until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddTapCardCost(2, &m_OtherArtifactFilter);
	cpAbility->SetAbilityText(_T("This Vehicle becomes an artifact creature until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBladewheelChariotCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());
}

bool CBladewheelChariotCard::BeforeAnimate(CAbilityAction* pAction)
{
	m_Crew.Animate(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTithingBladeCard::CTithingBladeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Tithing Blade"), CardType::Artifact, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_Craft(this)
{
	// When this artifact enters, each opponent sacrifices a creature of their choice.
	AddEnterTrigger(this, &CTithingBladeCard::BeforeSacrifice);

	// Craft with creature {4}{B}
	m_Craft.AddCraft(_T("4") BLACK_MANA_TEXT, new AnyCreatureComparer, 1, _T("Consuming Sepulcher"),
		_T("Craft with creature. Activates"));
}

bool CTithingBladeCard::BeforeSacrifice(CAbilityAction* pAction)
{
	EachOpponentSacrifices(GetGame(), pAction->GetController(), CCardFilter::GetFilter(_T("creatures")));
	return true;
}

CConsumingSepulcherCard::CConsumingSepulcherCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Consuming Sepulcher"), CardType::Artifact, nID, CardType::Black)
{
	// At the beginning of your upkeep, each opponent loses 1 life and you gain 1 life.
	AddStepTrigger<CConsumingSepulcherCard>(this, NodeId::UpkeepStep, false, NULL, &CConsumingSepulcherCard::BeforeDrain);
}

bool CConsumingSepulcherCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

//____________________________________________________________________________
//
CUnstableGlyphbridgeCard::CUnstableGlyphbridgeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Unstable Glyphbridge"), CardType::Artifact, nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CUnstableGlyphbridgeCard::OnSelected))
	, m_Craft(this)
{
	// When this artifact enters, if you cast it, for each player, choose a creature with power 2 or less that player controls. Then
	// destroy all creatures except creatures chosen this way.
	AddEnterIfTrigger(this, &CUnstableGlyphbridgeCard::SetCastContext, &CUnstableGlyphbridgeCard::BeforeChoose);

	// Craft with artifact {3}{W}{W}
	m_Craft.AddCraft(_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), 1,
		_T("Sandswirl Wanderglyph"), _T("Craft with artifact. Activates"));
}

bool CUnstableGlyphbridgeCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CUnstableGlyphbridgeCard::BeforeChoose(CAbilityAction* pAction)
{
	while (m_Chosen.GetSize() > 0)
		m_Chosen.RemoveCard(m_Chosen.GetAt(0));
	ChooseFor(0, pAction->GetController());
	return true;
}

void CUnstableGlyphbridgeCard::ChooseFor(int nPlayer, CPlayer* pController)
{
	// Chained selections, one for each player (dwContext1: the player index)
	for (; nPlayer < GetGame()->GetPlayerCount(); ++nPlayer)
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), GetGame()->GetPlayer(nPlayer), TRUE, creatures);

		std::vector<SelectionEntry> entries;
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
			if (!pCreature || (int)pCreature->GetPower() > 2)
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCreature;
			entry.cpAssociatedCard = pCreature;
			entry.strText.Format(_T("Choose %s"), pCreature->GetCardName(TRUE));
			entries.push_back(entry);
		}
		if (!entries.empty())
		{
			m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)nPlayer);
			return;
		}
	}
	DestroyUnchosen(pController);
}

void CUnstableGlyphbridgeCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext)
			m_Chosen.AddCard((CCard*)it->dwContext, CardPlacement::Top);
	ChooseFor((int)dwContext1 + 1, pSelectionPlayer);
}

void CUnstableGlyphbridgeCard::DestroyUnchosen(CPlayer* pController)
{
	CCountedCardContainer creatures;
	for (int p = 0; p < GetGame()->GetPlayerCount(); ++p)
		GetCreatures(GetGame(), GetGame()->GetPlayer(p), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		BOOL bChosen = FALSE;
		for (int j = 0; j < m_Chosen.GetSize(); ++j)
			if (m_Chosen.GetAt(j) == creatures.GetAt(i))
				bChosen = TRUE;
		if (!bChosen && creatures.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(creatures.GetAt(i), pController);
	}
	while (m_Chosen.GetSize() > 0)
		m_Chosen.RemoveCard(m_Chosen.GetAt(0));
}

CSandswirlWanderglyphCard::CSandswirlWanderglyphCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Sandswirl Wanderglyph"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		Power(5), Life(3), CardType::White)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever an opponent casts a spell during their turn, they can't attack you or planeswalkers you control this turn.
	// Each opponent who attacked you or a planeswalker you control this turn can't cast spells.
	// Not implemented: attack and casting restrictions for a player.
}

//____________________________________________________________________________
//
CVisageOfDreadCard::CVisageOfDreadCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Visage of Dread"), CardType::Artifact, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CVisageOfDreadCard::OnSelected))
	, m_Craft(this)
{
	// When this artifact enters, target opponent reveals their hand. You choose an artifact or creature card from it. That player
	// discards that card.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVisageOfDreadCard::BeforeReveal));
	AddAbility(cpAbility.GetPointer());

	// Craft with two creatures {5}{B}
	m_Craft.AddCraft(_T("5") BLACK_MANA_TEXT, new AnyCreatureComparer, 2, _T("Dread Osseosaur"),
		_T("Craft with two creatures. Activates"));
}

bool CVisageOfDreadCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	CPlayer* pController = pAction->GetController();
	if (!pOpponent || pOpponent == pController)
		return false;

	CardTypeComparer comparer(CardType::Artifact | CardType::Creature, false);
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

void CVisageOfDreadCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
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

CDreadOsseosaurCard::CDreadOsseosaurCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Dread Osseosaur"), CardType::Creature, CREATURE_TYPE3(Dinosaur, Skeleton, Horror), nID,
		Power(5), Life(4), CardType::Black)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever this creature enters or attacks, you may mill two cards.
	AddEnterTrigger(this, &CDreadOsseosaurCard::BeforeMill, true);
	AddSelfAttackTrigger(this, &CDreadOsseosaurCard::BeforeMill, true);
}

bool CDreadOsseosaurCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CWaterloggedHulkCard::CWaterloggedHulkCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Waterlogged Hulk"), CardType::Artifact, nID,
		BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Craft(this)
{
	// {T}: Mill a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Mill a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWaterloggedHulkCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());

	// Craft with Island {3}{U}
	m_Craft.AddCraft(_T("3") BLUE_MANA_TEXT, new CardTypeComparer(CardType::Island, false), 1, _T("Watertight Gondola"),
		_T("Craft with Island. Activates"));
}

bool CWaterloggedHulkCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 1);
	return true;
}

CWatertightGondolaCard::CWatertightGondolaCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Watertight Gondola"), CardType::Artifact, nID, CardType::Blue)
	, m_Crew(this)
{
	// Vigilance (in the crewed creature)
	// Descend 8 - This Vehicle can't be blocked as long as there are eight or more permanent cards in your graveyard.
	// Not implemented: Descend 8.

	// Crew 1
	m_Crew.AddCrewAbility(1, WATERTIGHT_GONDOLA_VEHICLE_NAME, WATERTIGHT_GONDOLA_VEHICLE_ID);
}

//____________________________________________________________________________
//
CSunbirdStandardCard::CSunbirdStandardCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sunbird Standard"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// {T}: Add one mana of any color.
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
		AddTapManaAbility(this, colors[i]);

	// Craft with one or more {5}
	// Not implemented: Sunbird Effigy depends on the colors of any number of exiled cards.
}

CSunbirdEffigyCard::CSunbirdEffigyCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Sunbird Effigy"), CardType::_ArtifactCreature, CREATURE_TYPE2(Bird, Construct), nID,
		Power(0), Life(0), CardType::Null)
{
	// The back face of Sunbird Standard (not crafted)
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
}

//____________________________________________________________________________
//
CThroneOfTheGrimCaptainCard::CThroneOfTheGrimCaptainCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Throne of the Grim Captain"), CardType::Artifact | CardType::Legendary, nID,
		_T("2"), AbilityType::Artifact)
{
	// {T}: Mill two cards.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Mill two cards. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThroneOfTheGrimCaptainCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());

	// Craft with a Dinosaur, a Merfolk, a Pirate, and a Vampire {4}
	// Not implemented: four materials of different types.
}

bool CThroneOfTheGrimCaptainCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return true;
}

CTheGrimCaptainCard::CTheGrimCaptainCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("The Grim Captain"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Skeleton, Spirit, Pirate), nID, Power(7), Life(7), CardType::Black)
{
	// The back face of Throne of the Grim Captain (not crafted)
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
	GetCardKeyword()->AddHexproof(FALSE);
}

//____________________________________________________________________________
//
CTheEnigmaJewelCard::CTheEnigmaJewelCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Enigma Jewel"), CardType::Artifact | CardType::Legendary, nID,
		BLUE_MANA_TEXT, AbilityType::Artifact)
{
	// The Enigma Jewel enters tapped.
	SetIntoPlayTapped();

	// {T}: Add {C}{C}. Spend this mana only to activate abilities.
	// Partial: the engine has no restricted mana; the mana can be spent on anything.
	AddTapManaAbility(this, COLORLESS_MANA_TEXT COLORLESS_MANA_TEXT);

	// Craft with four or more nonlands with activated abilities {8}{U}
	// Not implemented: Locus of Enlightenment has the activated abilities of other cards.
}

CLocusOfEnlightenmentCard::CLocusOfEnlightenmentCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Locus of Enlightenment"), CardType::Artifact | CardType::Legendary, nID, CardType::Blue)
{
	// The back face of The Enigma Jewel (not crafted)
}

//____________________________________________________________________________
//
//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAbuelosAwakeningCard::CAbuelosAwakeningCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Abuelo's Awakening"), CardType::Sorcery, nID)
{
	// Return target artifact or non-Aura enchantment card from your graveyard to the battlefield with X additional +1/+1 counters
	// on it. It's a 1/1 Spirit creature with flying in addition to its other types.
	// Partial: it isn't a Spirit.
	CTargetSpell* pSpell = AddGraveyardSorcery(this, _T("3") WHITE_MANA_TEXT,
		new OrCardComparer(new CardTypeComparer(CardType::Artifact, false),
			new AndCardComparer(new CardTypeComparer(CardType::_Enchantment, false),
				new NegateCardComparer(new CardTypeComparer(CardType::_Aura, false)))),
		&CAbuelosAwakeningCard::BeforeReturn);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

bool CAbuelosAwakeningCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = GetX(pAction);
	CCard* pCard = LciGetSpellCardTarget(pAction);
	LciReturnFromGraveyard(pCard, pController, FALSE);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	if (pCard->GetCardType().IsCreature())
	{
		// (a creature already: base 1/1, flying and the counters)
		SetBasePowerToughness(pCard, 1, 1, FALSE);
		if (CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard))
			pCreature->GetCreatureKeyword()->AddFlying(FALSE);
		AddPlusCounter(pCard, nX);
		return false;
	}

	// (as Karn, the Great Creator: an "Animated Artifact B" that is 1/1 with flying)
	CCardIsAlsoAModifier(ANIMATED_ARTIFACT_B_TOKEN_NAME, ANIMATED_ARTIFACT_B_TOKEN_ID, pController).ApplyTo(pCard);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard->GetIsAlsoA());
	if (pCreature)
	{
		pCreature->SetPrintedPower(Power(1));
		pCreature->SetPrintedToughness(Life(1));
		pCreature->GetCreatureKeyword()->AddFlying(FALSE);
		AddPlusCounter(pCreature, nX);
	}
	return false;
}

//____________________________________________________________________________
//
CAncestralReminiscenceCard::CAncestralReminiscenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ancestral Reminiscence"), CardType::Sorcery, nID)
{
	// Draw three cards, then discard a card.
	AddSorcery(this, _T("3") BLUE_MANA_TEXT, &CAncestralReminiscenceCard::BeforeDraw);
}

bool CAncestralReminiscenceCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCalamitousCaveInCard::CCalamitousCaveInCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Calamitous Cave-In"), CardType::Sorcery, nID)
{
	// Calamitous Cave-In deals X damage to each creature and each planeswalker, where X is the number of Caves you control plus
	// the number of Cave cards in your graveyard.
	AddSorcery(this, _T("3") RED_MANA_TEXT, &CCalamitousCaveInCard::BeforeDamage);
}

bool CCalamitousCaveInCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = LciCountCaves(pAction->GetController(), NULL);
	if (nX <= 0)
		return true;

	CardTypeComparer comparer(CardType::Creature | CardType::Planeswalker, false);
	CCountedCardContainer cards;
	for (int p = 0; p < GetGame()->GetPlayerCount(); ++p)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(p)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (comparer(pBattlefield->GetAt(i)))
				cards.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(i), nX);
	return true;
}

//____________________________________________________________________________
//
CCosmiumConfluenceCard::CCosmiumConfluenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cosmium Confluence"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CCosmiumConfluenceCard::OnSelected))
{
	// Choose three. You may choose the same mode more than once.
	// - Search your library for a Cave card, put it onto the battlefield tapped, then shuffle.
	// - Put three +1/+1 counters on a Cave you control. It becomes a 0/0 Elemental creature with haste. It's still a land.
	// - Destroy target enchantment.
	// (a spell for each combination; the targets of the third mode must be different enchantments)
	for (int nSearch = 3; nSearch >= 0; --nSearch)
		for (int nCounters = 3 - nSearch; nCounters >= 0; --nCounters)
		{
			int nDestroy = 3 - nSearch - nCounters;
			CSpell* pSpell;
			if (nDestroy > 0)
			{
				counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
					_T("4") GREEN_MANA_TEXT, new CardTypeComparer(CardType::_Enchantment, false), FALSE));
				cpSpell->GetTargeting()->SetSubjectCount(nDestroy, nDestroy);
				cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
				pSpell = cpSpell.GetPointer();
				AddSpell(pSpell);
			}
			else
			{
				counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("4") GREEN_MANA_TEXT));
				pSpell = cpSpell.GetPointer();
				AddSpell(pSpell);
			}

			CString strText;
			strText.Format(_T("Search for a Cave x%d, counters on a Cave x%d, destroy an enchantment x%d. Casts"),
				nSearch, nCounters, nDestroy);
			pSpell->SetAbilityText(strText);
			if (nSearch != 3)
				pSpell->SetMainSpell(FALSE);
			pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCosmiumConfluenceCard::BeforeModes));
			m_Modes.push_back(std::make_pair((CAbility*)pSpell, nSearch * 100 + nCounters * 10 + nDestroy));
		}
}

bool CCosmiumConfluenceCard::BeforeModes(CAbilityAction* pAction)
{
	int nModes = 0;
	for (size_t i = 0; i < m_Modes.size(); ++i)
		if (m_Modes[i].first == pAction->GetAbility())
			nModes = m_Modes[i].second;
	int nSearch = nModes / 100, nCounters = (nModes / 10) % 10, nDestroy = nModes % 10;
	CPlayer* pController = pAction->GetController();

	// (the modes in the printed order)
	for (int i = 0; i < nSearch; ++i)
		SearchToBattlefield(GetGame(), pController, 1, CCardFilter::GetFilter(_T("Caves")), TRUE);

	if (nDestroy > 0)
	{
		CCountedCardContainer cards;
		GetCardTargets(pAction, cards);
		for (int i = 0; i < cards.GetSize(); ++i)
			if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
				DestroyPermanent(cards.GetAt(i), pController);
	}

	if (nCounters > 0)
		ChooseCave(pController, nCounters);
	return false;
}

void CCosmiumConfluenceCard::ChooseCave(CPlayer* pPlayer, int nLeft)
{
	CardTypeComparer caveComparer(CardType::Cave, false);
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!caveComparer(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put three +1/+1 counters on %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pPlayer, (DWORD)nLeft);
}

void CCosmiumConfluenceCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCave = (CCard*)it->dwContext;
		if (!it->bSelected || !pCave || pCave->GetZoneId() != ZoneId::Battlefield)
			continue;
		// (as Waker of the Wilds)
		AddPlusCounter(pCave, 3);
		if (!pCave->GetIsAlsoA())
			CCardIsAlsoAModifier(ELEMENTAL_AW_TOKEN_NAME, ELEMENTAL_AW_TOKEN_ID, pSelectionPlayer).ApplyTo(pCave);
	}

	int nLeft = (int)dwContext1 - 1;
	if (nLeft > 0)
		ChooseCave(pSelectionPlayer, nLeft);
}

//____________________________________________________________________________
//
CDaringDiscoveryCard::CDaringDiscoveryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Daring Discovery"), CardType::Sorcery, nID)
	, m_Discover(this)
{
	// Up to three target creatures can't block this turn. Discover 4.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("4") RED_MANA_TEXT, Characteristic::Negative, &CDaringDiscoveryCard::BeforeDiscover);
	pSpell->GetTargeting()->SetSubjectCount(0, 3);
}

bool CDaringDiscoveryCard::BeforeDiscover(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(cards.GetAt(i), 0, 0, CreatureKeyword::CantBlock);
	m_Discover.Discover(4);
	return false;
}

//____________________________________________________________________________
//
CDefossilizeCard::CDefossilizeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Defossilize"), CardType::Sorcery, nID)
{
	// Return target creature card from your graveyard to the battlefield. That creature explores, then it explores again.
	AddGraveyardSorcery(this, _T("4") BLACK_MANA_TEXT, new AnyCreatureComparer, &CDefossilizeCard::BeforeReturn);
}

bool CDefossilizeCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = LciGetSpellCardTarget(pAction);
	LciReturnFromGraveyard(pCard, pAction->GetController(), FALSE);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CExploreSupport::Explore(pCard);
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			CExploreSupport::Explore(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CGlimpseTheCoreCard::CGlimpseTheCoreCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Glimpse the Core"), CardType::Sorcery, nID)
	, m_ForestFilter(_T("a basic Forest card"), _T("basic Forest cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Forest, false)))
{
	// Choose one -
	// - Search your library for a basic Forest card, put that card onto the battlefield tapped, then shuffle.
	CGenericSpell* pSearch = AddSorcery(this, _T("1") GREEN_MANA_TEXT, &CGlimpseTheCoreCard::BeforeSearch);
	pSearch->SetAbilityText(_T("Search your library for a basic Forest card. Casts"));

	// - Return target Cave card from your graveyard to the battlefield tapped.
	CTargetSpell* pReturn = AddGraveyardSorcery(this, _T("1") GREEN_MANA_TEXT, new CardTypeComparer(CardType::Cave, false),
		&CGlimpseTheCoreCard::BeforeReturn);
	pReturn->SetAbilityText(_T("Return target Cave card from your graveyard to the battlefield tapped. Casts"));
	pReturn->SetMainSpell(FALSE);
}

bool CGlimpseTheCoreCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_ForestFilter, TRUE);
	return true;
}

bool CGlimpseTheCoreCard::BeforeReturn(CAbilityAction* pAction)
{
	LciReturnFromGraveyard(LciGetSpellCardTarget(pAction), pAction->GetController(), TRUE);
	return false;
}

//____________________________________________________________________________
//
CHelpingHandCard::CHelpingHandCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Helping Hand"), CardType::Sorcery, nID)
{
	// Return target creature card with mana value 3 or less from your graveyard to the battlefield tapped.
	AddGraveyardSorcery(this, WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(3)),
		&CHelpingHandCard::BeforeReturn);
}

bool CHelpingHandCard::BeforeReturn(CAbilityAction* pAction)
{
	LciReturnFromGraveyard(LciGetSpellCardTarget(pAction), pAction->GetController(), TRUE);
	return false;
}

//____________________________________________________________________________
//
CHitTheMotherLodeCard::CHitTheMotherLodeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hit the Mother Lode"), CardType::Sorcery, nID)
	, m_Discover(this)
{
	// Discover 10. If the discovered card's mana value is less than 10, create a number of tapped Treasure tokens equal to the
	// difference.
	AddSorcery(this, _T("4") RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT, &CHitTheMotherLodeCard::BeforeDiscover);
	m_Discover.SetDiscoveredCallback(CTriggeredDiscoverAbility::DiscoveredCallback(this, &CHitTheMotherLodeCard::OnDiscovered));
}

bool CHitTheMotherLodeCard::BeforeDiscover(CAbilityAction* pAction)
{
	m_Discover.Discover(10);
	return true;
}

void CHitTheMotherLodeCard::OnDiscovered(CCard* pDiscovered, CPlayer* pPlayer)
{
	if (!pDiscovered)
		return;
	int nTreasures = 10 - (int)pDiscovered->GetConvertedManaCost();
	if (nTreasures <= 0)
		return;

	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), TREASURE_TOKEN_NAME, TREASURE_TOKEN_ID, nTreasures, FALSE, ZoneId::Battlefield, &tokens)
		.ApplyTo(pPlayer);
	for (int i = 0; i < tokens.GetSize(); ++i)
		CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
}

//____________________________________________________________________________
//
CMalametBattleGlyphCard::CMalametBattleGlyphCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Malamet Battle Glyph"), CardType::Sorcery, nID)
{
	// Choose target creature you control and target creature you don't control. If the creature you control entered this turn,
	// put a +1/+1 counter on it. Then those creatures fight each other.
	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, GREEN_MANA_TEXT,
		new AnyCreatureComparer, FALSE, new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMalametBattleGlyphCard::BeforeFight));
	AddSpell(cpSpell.GetPointer());
}

bool CMalametBattleGlyphCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pYours;
	CCard* pTheirs;
	GetDoubleTargets(pAction, pYours, pTheirs);
	if (pYours && CameThisTurnIntoPlayComparer()(pYours))
		AddPlusCounter(pYours, 1);
	if (pYours && pTheirs && pYours->GetZoneId() == ZoneId::Battlefield)
		Fight(pYours, pTheirs);
	return false;
}

//____________________________________________________________________________
//
CMaliciousEclipseCard::CMaliciousEclipseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Malicious Eclipse"), CardType::Sorcery, nID)
{
	// All creatures get -2/-2 until end of turn. If a creature an opponent controls would die this turn, exile it instead.
	// Partial: only the creatures the opponents control as it resolves are exiled instead.
	AddSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CMaliciousEclipseCard::BeforeShrink);
}

bool CMaliciousEclipseCard::BeforeShrink(CAbilityAction* pAction)
{
	std::vector<CPlayer*> opponents;
	GetOpponents(GetGame(), pAction->GetController(), opponents);
	for (size_t p = 0; p < opponents.size(); ++p)
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), opponents[p], TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			// (as Necrotic Wound in Guilds of Ravnica)
			CReplacementKeywordModifier pModifier;
			pModifier.GetModifier().SetOneTurnOnly(TRUE);
			pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
			pModifier.ApplyTo(creatures.GetAt(i));
		}
	}
	PumpAllCreatures(GetGame(), -2, -2);
	return true;
}

//____________________________________________________________________________
//
CMoltenCollapseCard::CMoltenCollapseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Molten Collapse"), CardType::Sorcery, nID)
{
	// Choose one. If you descended this turn, you may choose both instead.
	// - Destroy target creature or planeswalker.
	CTargetMoveCardSpell* pSpell1 = AddMoveSorcery(this, BLACK_MANA_TEXT RED_MANA_TEXT,
		new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false), ZoneId::Graveyard, MoveType::Destroy);
	pSpell1->SetAbilityText(_T("Destroy target creature or planeswalker. Casts"));

	// - Destroy target noncreature, nonland permanent with mana value 1 or less.
	CTargetMoveCardSpell* pSpell2 = AddMoveSorcery(this, BLACK_MANA_TEXT RED_MANA_TEXT,
		new AndCardComparer(
			new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)),
				new NegateCardComparer(new CardTypeComparer(CardType::_Land, false))),
			new ConvertedManaCostComparer<std::less_equal<int>>(1)),
		ZoneId::Graveyard, MoveType::Destroy);
	pSpell2->SetAbilityText(_T("Destroy target noncreature, nonland permanent with mana value 1 or less. Casts"));
	pSpell2->SetMainSpell(FALSE);

	// (both, if you descended this turn)
	counted_ptr<CDoubleTargetSpell> cpBoth(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
		BLACK_MANA_TEXT RED_MANA_TEXT,
		new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false), FALSE,
		new AndCardComparer(
			new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)),
				new NegateCardComparer(new CardTypeComparer(CardType::_Land, false))),
			new ConvertedManaCostComparer<std::less_equal<int>>(1)), FALSE,
		_T("")));
	cpBoth->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
	cpBoth->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpBoth->SetAbilityText(_T("Choose both. Casts"));
	cpBoth->SetMainSpell(FALSE);
	cpBoth->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMoltenCollapseCard::BeforeBoth));
	AddPlayableIf(this, cpBoth.GetPointer(), &CMoltenCollapseCard::CanChooseBoth);
	AddSpell(cpBoth.GetPointer());
}

BOOL CMoltenCollapseCard::CanChooseBoth(BOOL bIncludeTricks)
{
	return GetController()->HasDescended();
}

bool CMoltenCollapseCard::BeforeBoth(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (pCard1)
		DestroyPermanent(pCard1, pAction->GetController());
	if (pCard2 && pCard2->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard2, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
COverTheEdgeCard::COverTheEdgeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Over the Edge"), CardType::Sorcery, nID)
{
	// Choose one -
	// - Destroy target artifact or enchantment.
	CTargetMoveCardSpell* pDestroy = AddMoveSorcery(this, _T("1") GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target artifact or enchantment. Casts"));

	// - Target creature you control explores, then it explores again.
	CTargetSpell* pExplore = AddCreatureSorcery(this, _T("1") GREEN_MANA_TEXT, Characteristic::Positive, &COverTheEdgeCard::BeforeExplore);
	pExplore->GetTargeting()->SetIncludeControllerCardsOnly();
	pExplore->SetAbilityText(_T("Target creature you control explores twice. Casts"));
	pExplore->SetMainSpell(FALSE);
}

bool COverTheEdgeCard::BeforeExplore(CAbilityAction* pAction)
{
	CCard* pCard = LciGetSpellCardTarget(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CExploreSupport::Explore(pCard);
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			CExploreSupport::Explore(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CRayOfRuinCard::CRayOfRuinCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ray of Ruin"), CardType::Sorcery, nID)
{
	// Exile target creature, Vehicle, or nonbasic land. Scry 1.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("4") BLACK_MANA_TEXT,
		new OrCardComparer(new OrCardComparer(new AnyCreatureComparer, new VehicleComparer),
			new AndCardComparer(new CardTypeComparer(CardType::_Land, false),
				new NegateCardComparer(new CardTypeComparer(CardType::BasicLand, false)))), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRayOfRuinCard::BeforeExile));
	AddSpell(cpSpell.GetPointer());
}

bool CRayOfRuinCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = LciGetSpellCardTarget(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	CScryModifier(GetGame(), 1, this).ApplyTo(pController);
	return false;
}

//____________________________________________________________________________
//
CSelfReflectionCard::CSelfReflectionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Self-Reflection"), CardType::Sorcery, nID)
{
	// Create a token that's a copy of target creature you control.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Characteristic::Positive,
		&CSelfReflectionCard::BeforeCopy);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();

	// Flashback {3}{U}
	CTargetSpell* pFlashback = AddCreatureSorcery(this, _T("3") BLUE_MANA_TEXT, Characteristic::Positive,
		&CSelfReflectionCard::BeforeCopy);
	pFlashback->GetTargeting()->SetIncludeControllerCardsOnly();
	SetFlashback(pFlashback);
}

bool CSelfReflectionCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCard = LciGetSpellCardTarget(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCopyModifier(GetGame(), this).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSquirmingEmergenceCard::CSquirmingEmergenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Squirming Emergence"), CardType::Sorcery, nID)
{
	// Fathomless descent - Return to the battlefield target nonland permanent card in your graveyard with mana value less than or
	// equal to the number of permanent cards in your graveyard.
	AddGraveyardSorcery(this, _T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT,
		new AndCardComparer(
			new AndCardComparer(new CardTypeComparer(CardType::_Permanent, false),
				new NegateCardComparer(new CardTypeComparer(CardType::_Land, false))),
			new LciFathomlessManaValueComparer),
		&CSquirmingEmergenceCard::BeforeReturn);
}

bool CSquirmingEmergenceCard::BeforeReturn(CAbilityAction* pAction)
{
	LciReturnFromGraveyard(LciGetSpellCardTarget(pAction), pAction->GetController(), FALSE);
	return false;
}

//____________________________________________________________________________
//
CTectonicHazardCard::CTectonicHazardCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tectonic Hazard"), CardType::Sorcery, nID)
{
	// Tectonic Hazard deals 1 damage to each opponent and each creature they control.
	AddSorcery(this, RED_MANA_TEXT, &CTectonicHazardCard::BeforeDamage);
}

bool CTectonicHazardCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<CPlayer*> opponents;
	GetOpponents(GetGame(), pController, opponents);
	for (size_t p = 0; p < opponents.size(); ++p)
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), opponents[p], TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			if (creatures.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
				DealDamageToCreature(this, creatures.GetAt(i), 1);
	}
	DamageEachOpponent(this, pController, 1);
	return true;
}

//____________________________________________________________________________
//
CTerrorTideCard::CTerrorTideCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Terror Tide"), CardType::Sorcery, nID)
{
	// Fathomless descent - All creatures get -X/-X until end of turn, where X is the number of permanent cards in your graveyard.
	AddSorcery(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CTerrorTideCard::BeforeShrink);
}

bool CTerrorTideCard::BeforeShrink(CAbilityAction* pAction)
{
	int nX = LciCountPermanentCardsInGraveyard(pAction->GetController());
	if (nX > 0)
		PumpAllCreatures(GetGame(), -nX, -nX);
	return true;
}

//____________________________________________________________________________
//
CTriumphantChompCard::CTriumphantChompCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Triumphant Chomp"), CardType::Sorcery, nID)
{
	// Triumphant Chomp deals damage to target creature equal to 2 or the greatest power among Dinosaurs you control, whichever is
	// greater.
	AddCreatureSorcery(this, RED_MANA_TEXT, Characteristic::Negative, &CTriumphantChompCard::BeforeDamage);
}

bool CTriumphantChompCard::BeforeDamage(CAbilityAction* pAction)
{
	int nDamage = 2;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && CreatureTypeComparer(CREATURE_TYPE(Dinosaur), false)(pCreature) && (int)pCreature->GetPower() > nDamage)
			nDamage = (int)pCreature->GetPower();
	}

	CCard* pTarget = LciGetSpellCardTarget(pAction);
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pTarget, nDamage);
	return false;
}

//____________________________________________________________________________
//
CWailOfTheForgottenCard::CWailOfTheForgottenCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wail of the Forgotten"), CardType::Sorcery, nID)
{
	// Descend 8 - Choose one. If there are eight or more permanent cards in your graveyard as you cast this spell, choose one or more
	// instead.
	// - Return target nonland permanent to its owner's hand.
	// - Target opponent discards a card.
	// - Look at the top three cards of your library. Put one of them into your hand and the rest into your graveyard.
	// (a spell for each combination of modes; the combinations of two or three only with Descend 8)
	int combinations[] = { 1, 2, 4, 3, 5, 6, 7 };
	for (int i = 0; i < 7; ++i)
		AddModeSpell(combinations[i]);
}

void CWailOfTheForgottenCard::AddModeSpell(int nModes)
{
	LPCTSTR strCost = BLUE_MANA_TEXT BLACK_MANA_TEXT;
	BOOL bBounce = (nModes & 1) != 0, bDiscard = (nModes & 2) != 0, bLook = (nModes & 4) != 0;

	CSpell* pSpell;
	if (bBounce && bDiscard)
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, strCost,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE,
			FALSE_CARD_COMPARER, TRUE, _T("")));
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->GetTargeting2()->SetIncludeOpponentPlayersOnly();
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		pSpell = cpSpell.GetPointer();
		AddSpell(pSpell);
	}
	else if (bBounce || bDiscard)
	{
		counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, strCost,
			bBounce ? (CardComparer*)new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)) : FALSE_CARD_COMPARER,
			bBounce ? FALSE : TRUE));
		if (bDiscard)
			cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		pSpell = cpSpell.GetPointer();
		AddSpell(pSpell);
	}
	else
	{
		counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, strCost));
		pSpell = cpSpell.GetPointer();
		AddSpell(pSpell);
	}

	CString strText;
	strText.Format(_T("%s%s%sCasts"), bBounce ? _T("Return target nonland permanent. ") : _T(""),
		bDiscard ? _T("Target opponent discards a card. ") : _T(""), bLook ? _T("Look at the top three cards. ") : _T(""));
	pSpell->SetAbilityText(strText);
	if (nModes != 1)
		pSpell->SetMainSpell(FALSE);
	if (nModes != 1 && nModes != 2 && nModes != 4)
		AddPlayableIf(this, pSpell, &CWailOfTheForgottenCard::CanChooseMore);
	pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWailOfTheForgottenCard::BeforeModes));
	m_Modes.push_back(std::make_pair((CAbility*)pSpell, nModes));
}

BOOL CWailOfTheForgottenCard::CanChooseMore(BOOL bIncludeTricks)
{
	return LciCountPermanentCardsInGraveyard(GetController()) >= 8;
}

bool CWailOfTheForgottenCard::BeforeModes(CAbilityAction* pAction)
{
	int nModes = 0;
	for (size_t i = 0; i < m_Modes.size(); ++i)
		if (m_Modes[i].first == pAction->GetAbility())
			nModes = m_Modes[i].second;
	CPlayer* pController = pAction->GetController();

	CCard* pBounce = NULL;
	CPlayer* pOpponent = NULL;
	if (CDoubleTargetSpellAction* pDouble = dynamic_cast<CDoubleTargetSpellAction*>(pAction))
	{
		pBounce = GetGroupCard(pDouble->GetTargetGroup1());
		pOpponent = GetGroupPlayer(pDouble->GetTargetGroup2());
	}
	else if (CTargetSpellAction* pTarget = dynamic_cast<CTargetSpellAction*>(pAction))
	{
		pBounce = GetGroupCard(pTarget->GetTargetGroup());
		pOpponent = GetGroupPlayer(pTarget->GetTargetGroup());
	}

	if ((nModes & 1) && pBounce && pBounce->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pBounce);
	if ((nModes & 2) && pOpponent)
		DiscardCards(GetGame(), pOpponent, 1);
	if (nModes & 4)
		LciLookTopOneToHandRestGraveyard(GetGame(), pController, 3);
	return false;
}

//____________________________________________________________________________
//
CWalkWithTheAncestorsCard::CWalkWithTheAncestorsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Walk with the Ancestors"), CardType::Sorcery, nID)
	, m_Discover(this)
{
	// Return up to one target permanent card from your graveyard to your hand. Discover 4.
	CTargetSpell* pSpell = AddGraveyardSorcery(this, _T("4") GREEN_MANA_TEXT, new CardTypeComparer(CardType::_Permanent, false),
		&CWalkWithTheAncestorsCard::BeforeReturn);
	pSpell->GetTargeting()->SetSubjectCount(0, 1);
}

bool CWalkWithTheAncestorsCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = LciGetSpellCardTarget(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	m_Discover.Discover(4);
	return false;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
#define DINOSAUR_SLUMBER_TOKEN_NAME		_T("Dinosaur (Slumber)")
#define DINOSAUR_SLUMBER_TOKEN_ID		64230
#define DINOSAUR_ROAR_TOKEN_NAME		_T("Dinosaur (Roar)")
#define DINOSAUR_ROAR_TOKEN_ID			64231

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

//____________________________________________________________________________
//
CAcrobaticLeapCard::CAcrobaticLeapCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Acrobatic Leap"), CardType::Instant, nID)
{
	// Target creature gets +1/+3 and gains flying until end of turn. Untap it.
	AddCreatureInstant(this, WHITE_MANA_TEXT, Characteristic::Positive, &CAcrobaticLeapCard::BeforePump);
}

bool CAcrobaticLeapCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = LciGetSpellCardTarget(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(pCard, 1, 3, CreatureKeyword::Flying);
		CCardOrientationModifier(FALSE).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CAncestorsAidCard::CAncestorsAidCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ancestors' Aid"), CardType::Instant, nID)
{
	// Target creature gets +2/+0 and gains first strike until end of turn. Create a Treasure token.
	AddCreatureInstant(this, _T("1") RED_MANA_TEXT, Characteristic::Positive, &CAncestorsAidCard::BeforePump);
}

bool CAncestorsAidCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = LciGetSpellCardTarget(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 2, 0, CreatureKeyword::FirstStrike);
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CAnotherChanceCard::CAnotherChanceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Another Chance"), CardType::Instant, nID)
{
	// You may mill two cards. Then return up to two creature cards from your graveyard to your hand.
	// (two versions: with and without milling)
	CGenericSpell* pMill = AddInstant(this, _T("2") BLACK_MANA_TEXT, &CAnotherChanceCard::BeforeMill);
	pMill->SetAbilityText(_T("Mill two cards, then return up to two creature cards. Casts"));

	CGenericSpell* pReturn = AddInstant(this, _T("2") BLACK_MANA_TEXT, &CAnotherChanceCard::BeforeReturn);
	pReturn->SetAbilityText(_T("Return up to two creature cards without milling. Casts"));
	pReturn->SetMainSpell(FALSE);
}

bool CAnotherChanceCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return BeforeReturn(pAction);
}

bool CAnotherChanceCard::BeforeReturn(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Graveyard, 0, 2, CCardFilter::GetFilter(_T("creatures")),
		ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CBitterTriumphCard::CBitterTriumphCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bitter Triumph"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, discard a card or pay 3 life.
	// Destroy target creature or planeswalker.
	CTargetMoveCardSpell* pDiscard = AddMoveInstant(this, _T("1") BLACK_MANA_TEXT,
		new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false), ZoneId::Graveyard, MoveType::Destroy);
	pDiscard->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	pDiscard->SetAbilityText(_T("Discard a card: Destroy target creature or planeswalker. Casts"));

	CTargetMoveCardSpell* pLife = AddMoveInstant(this, _T("1") BLACK_MANA_TEXT,
		new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false), ZoneId::Graveyard, MoveType::Destroy);
	pLife->AddPayLifeDeltaCost(Life(-3));
	pLife->SetAbilityText(_T("Pay 3 life: Destroy target creature or planeswalker. Casts"));
	pLife->SetMainSpell(FALSE);
}

//____________________________________________________________________________
//
CBrackishBlunderCard::CBrackishBlunderCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Brackish Blunder"), CardType::Instant, nID)
{
	// Return target creature to its owner's hand. If it was tapped, create a Map token.
	AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT, Characteristic::Negative, &CBrackishBlunderCard::BeforeBounce);
}

bool CBrackishBlunderCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = LciGetSpellCardTarget(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	BOOL bTapped = pCard->GetOrientation()->IsTapped();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (bTapped)
		CTokenCreationModifier(GetGame(), MAP_TOKEN_NAME, MAP_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CConfoundingRiddleCard::CConfoundingRiddleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Confounding Riddle"), CardType::Instant, nID)
{
	// Choose one -
	// - Look at the top four cards of your library. Put one of them into your hand and the rest into your graveyard.
	CGenericSpell* pLook = AddInstant(this, _T("2") BLUE_MANA_TEXT, &CConfoundingRiddleCard::BeforeLook);
	pLook->SetAbilityText(_T("Look at the top four cards of your library. Casts"));

	// - Counter target spell unless its controller pays {4}. (as Mana Leak)
	counted_ptr<CCounterSpell> cpCounter(::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("2") BLUE_MANA_TEXT,
		new TrueCardComparer));
	cpCounter->SetCanBeDenied();
	cpCounter->GetDenialCost().SetManaCost(_T("4"));
	cpCounter->SetAbilityText(_T("Counter target spell unless its controller pays {4}. Casts"));
	cpCounter->SetMainSpell(FALSE);
	AddSpell(cpCounter.GetPointer());
}

bool CConfoundingRiddleCard::BeforeLook(CAbilityAction* pAction)
{
	LciLookTopOneToHandRestGraveyard(GetGame(), pAction->GetController(), 4);
	return true;
}

//____________________________________________________________________________
//
CCosmiumBlastCard::CCosmiumBlastCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cosmium Blast"), CardType::Instant, nID)
{
	// Cosmium Blast deals 4 damage to target attacking or blocking creature.
	AddDamageInstant(this, _T("1") WHITE_MANA_TEXT, 4, new AttackingBlockingCreatureComparer, FALSE);
}

//____________________________________________________________________________
//
CDisturbedSlumberCard::CDisturbedSlumberCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Disturbed Slumber"), CardType::Instant, nID)
{
	// Until end of turn, target land you control becomes a 4/4 Dinosaur creature with reach and haste. It's still a land. It must
	// be blocked this turn if able.
	// Partial: it doesn't have to be blocked.
	CTargetSpell* pSpell = AddTargetInstant(this, _T("1") GREEN_MANA_TEXT, new CardTypeComparer(CardType::_Land, false),
		Characteristic::Positive, &CDisturbedSlumberCard::BeforeAnimate);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CDisturbedSlumberCard::BeforeAnimate(CAbilityAction* pAction)
{
	LciAnimateUntilEndOfTurn(LciGetSpellCardTarget(pAction), DINOSAUR_SLUMBER_TOKEN_NAME, DINOSAUR_SLUMBER_TOKEN_ID,
		pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CDreadmawsIreCard::CDreadmawsIreCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dreadmaw's Ire"), CardType::Instant, nID)
{
	// Until end of turn, target attacking creature gets +2/+2 and gains trample and "Whenever this creature deals combat damage to
	// a player, destroy target artifact that player controls."
	// Partial: without the granted trigger.
	CTargetChgPwrTghAttrSpell* pSpell = AddPumpInstant(this, RED_MANA_TEXT, 2, 2, CreatureKeyword::Trample);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
}

//____________________________________________________________________________
//
CFamilyReunionCard::CFamilyReunionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Family Reunion"), CardType::Instant, nID)
{
	// Choose one -
	// - Creatures you control get +1/+1 until end of turn.
	CGenericSpell* pPump = AddInstant(this, _T("1") WHITE_MANA_TEXT, &CFamilyReunionCard::BeforePump);
	pPump->SetAbilityText(_T("Creatures you control get +1/+1 until end of turn. Casts"));

	// - Creatures you control gain hexproof until end of turn.
	CGenericSpell* pHexproof = AddInstant(this, _T("1") WHITE_MANA_TEXT, &CFamilyReunionCard::BeforeHexproof);
	pHexproof->SetAbilityText(_T("Creatures you control gain hexproof until end of turn. Casts"));
	pHexproof->SetMainSpell(FALSE);
}

bool CFamilyReunionCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1);
	return true;
}

bool CFamilyReunionCard::BeforeHexproof(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		GainCardKeyword(creatures.GetAt(i), CardKeyword::Hexproof);
	return true;
}

//____________________________________________________________________________
//
CFanaticalOfferingCard::CFanaticalOfferingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fanatical Offering"), CardType::Instant, nID)
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false))
{
	// As an additional cost to cast this spell, sacrifice an artifact or creature.
	// Draw two cards and create a Map token.
	CGenericSpell* pSpell = AddInstant(this, _T("1") BLACK_MANA_TEXT, &CFanaticalOfferingCard::BeforeDraw);
	pSpell->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
}

bool CFanaticalOfferingCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	CTokenCreationModifier(GetGame(), MAP_TOKEN_NAME, MAP_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGetLostCard::CGetLostCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Get Lost"), CardType::Instant, nID)
{
	// Destroy target creature, enchantment, or planeswalker. Its controller creates two Map tokens.
	AddTargetInstant(this, _T("1") WHITE_MANA_TEXT,
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment | CardType::Planeswalker, false),
		Characteristic::Negative, &CGetLostCard::BeforeDestroy);
}

bool CGetLostCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = LciGetSpellCardTarget(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pController = pCard->GetController();
	DestroyPermanent(pCard, pAction->GetController());
	CTokenCreationModifier(GetGame(), MAP_TOKEN_NAME, MAP_TOKEN_ID, 2).ApplyTo(pController);
	return false;
}

//____________________________________________________________________________
//
CHuatlisFinalStrikeCard::CHuatlisFinalStrikeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Huatli's Final Strike"), CardType::Instant, nID)
{
	// Target creature you control gets +1/+0 until end of turn. It deals damage equal to its power to target creature an opponent
	// controls.
	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
		_T("2") GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE, new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHuatlisFinalStrikeCard::BeforeStrike));
	AddSpell(cpSpell.GetPointer());
}

bool CHuatlisFinalStrikeCard::BeforeStrike(CAbilityAction* pAction)
{
	CCard* pYours;
	CCard* pTheirs;
	GetDoubleTargets(pAction, pYours, pTheirs);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pYours);
	if (!pCreature)
		return false;

	PumpCreature(pCreature, 1, 0);
	if (pTheirs && (int)pCreature->GetPower() > 0)
		DealDamageToCreature(pCreature, pTheirs, (int)pCreature->GetPower());
	return false;
}

//____________________________________________________________________________
//
CHurlIntoHistoryCard::CHurlIntoHistoryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hurl into History"), CardType::Instant, nID)
	, m_Discover(this)
{
	// Counter target artifact or creature spell. Discover X, where X is that spell's mana value.
	counted_ptr<CCounterSpell> cpSpell(::CreateObject<CCounterSpell>(this, AbilityType::Instant,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, new CardTypeComparer(CardType::Artifact | CardType::Creature, false)));
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHurlIntoHistoryCard::BeforeCounter));
	AddSpell(cpSpell.GetPointer());
}

bool CHurlIntoHistoryCard::BeforeCounter(CAbilityAction* pAction)
{
	// (as Ionize: the spell is countered after this callback returns true)
	CCard* pSpell = pAction->GetAssociatedCard();
	if (pSpell)
		m_Discover.Discover((int)pSpell->GetConvertedManaCost());
	return true;
}

//____________________________________________________________________________
//
CInThePresenceOfAgesCard::CInThePresenceOfAgesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("In the Presence of Ages"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInThePresenceOfAgesCard::OnSelected))
{
	// Reveal the top four cards of your library. You may put a creature card and/or a land card from among them into your hand.
	// Put the rest into your graveyard.
	AddInstant(this, _T("2") GREEN_MANA_TEXT, &CInThePresenceOfAgesCard::BeforeReveal);
}

bool CInThePresenceOfAgesCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	while (m_Revealed.GetSize() > 0)
		m_Revealed.RemoveCard(m_Revealed.GetAt(0));

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 4 && i < pLibrary->GetSize(); ++i)
	{
		CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1 - i);
		m_Revealed.AddCard(pCard, CardPlacement::Top);

		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		if (CardTypeComparer(CardType::Creature | CardType::_Land, false)(pCard))
			entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		else
		{
			entry.strText.Format(_T("%s (into your graveyard)"), pCard->GetCardName(TRUE));
			entry.dwContext = 0;
		}
		entries.push_back(entry);
	}
	if (entries.empty())
		return true;

	m_Selection.AddSelectionRequest(entries, 0, 2, this, pController);
	return true;
}

void CInThePresenceOfAgesCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	// (at most one creature card and one land card: a card that is both counts as either)
	BOOL bCreature = FALSE, bLand = FALSE;
	CCountedCardContainer toHand;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || !pCard || pCard->GetZoneId() != ZoneId::Library)
			continue;
		BOOL bIsCreature = CardTypeComparer(CardType::Creature, false)(pCard);
		BOOL bIsLand = CardTypeComparer(CardType::_Land, false)(pCard);
		if (bIsCreature && !bCreature)
			bCreature = TRUE;
		else if (bIsLand && !bLand)
			bLand = TRUE;
		else
			continue;
		toHand.AddCard(pCard, CardPlacement::Top);
	}

	for (int i = 0; i < m_Revealed.GetSize(); ++i)
	{
		CCard* pCard = m_Revealed.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Library)
			continue;
		CMoveCardModifier(ZoneId::Library, toHand.HasCard(pCard) ? ZoneId::Hand : ZoneId::Graveyard, TRUE, MoveType::Others,
			pSelectionPlayer).ApplyTo(pCard);
	}
	while (m_Revealed.GetSize() > 0)
		m_Revealed.RemoveCard(m_Revealed.GetAt(0));
}

//____________________________________________________________________________
//
CJoinTheDeadCard::CJoinTheDeadCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Join the Dead"), CardType::Instant, nID)
{
	// Target creature gets -5/-5 until end of turn.
	// Descend 4 - That creature gets -10/-10 until end of turn instead if there are four or more permanent cards in your graveyard.
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Characteristic::Negative, &CJoinTheDeadCard::BeforeShrink);
}

bool CJoinTheDeadCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = LciGetSpellCardTarget(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	int n = LciCountPermanentCardsInGraveyard(pAction->GetController()) >= 4 ? 10 : 5;
	PumpCreature(pCard, -n, -n);
	return false;
}

//____________________________________________________________________________
//
COutOfAirCard::COutOfAirCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Out of Air"), CardType::Instant, nID)
{
	// Counter target spell.
	counted_ptr<CCounterSpell> cpSpell(::CreateObject<CCounterSpell>(this, AbilityType::Instant,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, new TrueCardComparer));
	AddSpell(cpSpell.GetPointer());

	// This spell costs {2} less to cast if it targets a creature spell.
	counted_ptr<CCounterSpell> cpCheaper(::CreateObject<CCounterSpell>(this, AbilityType::Instant,
		BLUE_MANA_TEXT BLUE_MANA_TEXT, new AnyCreatureComparer));
	cpCheaper->SetAbilityText(_T("Counter target creature spell. Casts"));
	cpCheaper->SetMainSpell(FALSE);
	AddSpell(cpCheaper.GetPointer());
}

//____________________________________________________________________________
//
CQuicksandWhirlpoolCard::CQuicksandWhirlpoolCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Quicksand Whirlpool"), CardType::Instant, nID)
{
	// Exile target creature.
	AddMoveInstant(this, _T("5") WHITE_MANA_TEXT, new AnyCreatureComparer, ZoneId::Exile, MoveType::Others);

	// This spell costs {3} less to cast if it targets a tapped creature.
	CTargetMoveCardSpell* pCheaper = AddMoveInstant(this, _T("2") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new TappedComparer), ZoneId::Exile, MoveType::Others);
	pCheaper->SetAbilityText(_T("Exile target tapped creature. Casts"));
	pCheaper->SetMainSpell(FALSE);
}

//____________________________________________________________________________
//
CRelicsRoarCard::CRelicsRoarCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Relic's Roar"), CardType::Instant, nID)
{
	// Until end of turn, target artifact or creature becomes a Dinosaur artifact creature with base power and toughness 4/3 in
	// addition to its other types.
	// Partial: a creature only gets base power and toughness 4/3 (it isn't a Dinosaur or an artifact).
	AddTargetInstant(this, BLUE_MANA_TEXT, new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
		Characteristic::Positive, &CRelicsRoarCard::BeforeAnimate);
}

bool CRelicsRoarCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pCard = LciGetSpellCardTarget(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	if (pCard->GetCardType().IsCreature())
		SetBasePowerToughness(pCard, 4, 3, TRUE);
	else
		LciAnimateUntilEndOfTurn(pCard, DINOSAUR_ROAR_TOKEN_NAME, DINOSAUR_ROAR_TOKEN_ID, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CStaggeringSizeCard::CStaggeringSizeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Staggering Size"), CardType::Instant, nID)
{
	// Target creature gets +3/+3 and gains trample until end of turn.
	AddPumpInstant(this, _T("1") GREEN_MANA_TEXT, 3, 3, CreatureKeyword::Trample);
}

//____________________________________________________________________________
//
CUnluckyDropCard::CUnluckyDropCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unlucky Drop"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CUnluckyDropCard::OnSelected))
{
	// Target artifact or creature's owner puts it on their choice of the top or bottom of their library.
	AddTargetInstant(this, _T("3") BLUE_MANA_TEXT, new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
		Characteristic::Negative, &CUnluckyDropCard::BeforeDrop);
}

bool CUnluckyDropCard::BeforeDrop(CAbilityAction* pAction)
{
	CCard* pCard = LciGetSpellCardTarget(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	std::vector<SelectionEntry> entries;
	SelectionEntry top;
	top.dwContext = 1;
	top.strText.Format(_T("Put %s on the top of your library"), pCard->GetCardName(TRUE));
	entries.push_back(top);
	SelectionEntry bottom;
	bottom.dwContext = 0;
	bottom.strText.Format(_T("Put %s on the bottom of your library"), pCard->GetCardName(TRUE));
	entries.push_back(bottom);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pCard->GetOwner(), (DWORD)pCard);
	return false;
}

void CUnluckyDropCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others,
				pSelectionPlayer);
			if (!it->dwContext)
				pModifier.SetToTop(FALSE);
			pModifier.ApplyTo(pCard);
		}
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
#define CAREENING_MINE_CART_VEHICLE_NAME	_T("Careening Mine Cart (Vehicle)")
#define CAREENING_MINE_CART_VEHICLE_ID		64232
#define MAGMATIC_GALLEON_VEHICLE_NAME		_T("Magmatic Galleon (Vehicle)")
#define MAGMATIC_GALLEON_VEHICLE_ID			64233
#define SUBTERRANEAN_SCHOONER_VEHICLE_NAME	_T("Subterranean Schooner (Vehicle)")
#define SUBTERRANEAN_SCHOONER_VEHICLE_ID	64234
#define THE_BELLIGERENT_VEHICLE_NAME		_T("The Belligerent (Vehicle)")
#define THE_BELLIGERENT_VEHICLE_ID			64235

// The attacking creature is the Vehicle or the creature it is also
static bool LciIsVehicleAttacking(const CCard* pVehicle, const CCreatureCard* pCreature)
{
	const CCard* pAttacker = pCreature;
	return pAttacker && (pAttacker == pVehicle || pAttacker == pVehicle->GetIsAlsoA());
}

//____________________________________________________________________________
//
CCareeningMineCartCard::CCareeningMineCartCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Careening Mine Cart"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_Crew(this)
{
	// Whenever this Vehicle attacks, create a Treasure token.
	counted_ptr<LciVehicleAttackAbility> cpAbility(::CreateObject<LciVehicleAttackAbility>(this));
	cpAbility->SetOptionalType(LciVehicleAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(LciVehicleAttackAbility::ContextFunction(this, &CCareeningMineCartCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCareeningMineCartCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());

	// Crew 1
	m_Crew.AddCrewAbility(1, CAREENING_MINE_CART_VEHICLE_NAME, CAREENING_MINE_CART_VEHICLE_ID);
}

bool CCareeningMineCartCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return LciIsVehicleAttacking(this, pCreature);
}

bool CCareeningMineCartCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMagmaticGalleonCard::CMagmaticGalleonCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Magmatic Galleon"), CardType::Artifact, nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// When this Vehicle enters, it deals 5 damage to target creature an opponent controls.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMagmaticGalleonCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Whenever one or more creatures your opponents control are dealt excess noncombat damage, create a Treasure token.
	// Not implemented: the engine doesn't report excess damage.

	// Crew 2
	m_Crew.AddCrewAbility(2, MAGMATIC_GALLEON_VEHICLE_NAME, MAGMATIC_GALLEON_VEHICLE_ID);
}

bool CMagmaticGalleonCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreature(this, pAction->GetAssociatedCard(), 5);
	return false;
}

//____________________________________________________________________________
//
CSubterraneanSchoonerCard::CSubterraneanSchoonerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Subterranean Schooner"), CardType::Artifact, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
	, m_nCrewTurn(-1)
{
	// Whenever this Vehicle attacks, target creature that crewed it this turn explores.
	counted_ptr<LciVehicleAttackTargetAbility> cpAbility(::CreateObject<LciVehicleAttackTargetAbility>(this));
	cpAbility->SetOptionalType(LciVehicleAttackTargetAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new LciCrewedComparer(this));
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(LciVehicleAttackTargetAbility::ContextFunction(this, &CSubterraneanSchoonerCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSubterraneanSchoonerCard::BeforeExplore));
	AddAbility(cpAbility.GetPointer());

	// Crew 1 (its resolution also remembers the creatures that crewed it)
	CAbility* pCrew = m_Crew.AddCrewAbility(1, SUBTERRANEAN_SCHOONER_VEHICLE_NAME, SUBTERRANEAN_SCHOONER_VEHICLE_ID);
	pCrew->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSubterraneanSchoonerCard::OnCrewed));
}

bool CSubterraneanSchoonerCard::OnCrewed(CAbilityAction* pAction)
{
	if (m_nCrewTurn != GetGame()->GetGameTurnNumber())
	{
		m_nCrewTurn = GetGame()->GetGameTurnNumber();
		while (m_Crewed.GetSize() > 0)
			m_Crewed.RemoveCard(m_Crewed.GetAt(0));
	}

	const CCountedCardContainer* pCards = pAction->GetCostConfigEntry().find<CCrewCostEntry>()->GetCards();
	if (pCards)
		for (int i = 0; i < pCards->GetSize(); ++i)
			m_Crewed.AddCard(pCards->GetAt(i), CardPlacement::Top);

	// (what CCrewSupport::OnCrewResolving does)
	m_Crew.Animate(pAction->GetController());
	return true;
}

BOOL CSubterraneanSchoonerCard::CrewedThisTurn(const CCard* pCard) const
{
	if (m_nCrewTurn != GetGame()->GetGameTurnNumber())
		return FALSE;
	for (int i = 0; i < m_Crewed.GetSize(); ++i)
		if (m_Crewed.GetAt(i) == pCard)
			return TRUE;
	return FALSE;
}

bool CSubterraneanSchoonerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return LciIsVehicleAttacking(this, pCreature);
}

bool CSubterraneanSchoonerCard::BeforeExplore(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CExploreSupport::Explore(pCard);
	return false;
}

//____________________________________________________________________________
//
CTheBelligerentCard::CTheBelligerentCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Belligerent"), CardType::Artifact | CardType::Legendary, nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// Whenever The Belligerent attacks, create a Treasure token. Until end of turn, you may look at the top card of your library
	// any time, and you may play lands and cast spells from the top of your library.
	// Partial: only the Treasure token (the engine can't play cards from the top of the library).
	counted_ptr<LciVehicleAttackAbility> cpAbility(::CreateObject<LciVehicleAttackAbility>(this));
	cpAbility->SetOptionalType(LciVehicleAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(LciVehicleAttackAbility::ContextFunction(this, &CTheBelligerentCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheBelligerentCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());

	// Crew 3
	m_Crew.AddCrewAbility(3, THE_BELLIGERENT_VEHICLE_NAME, THE_BELLIGERENT_VEHICLE_ID);
}

bool CTheBelligerentCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return LciIsVehicleAttacking(this, pCreature);
}

bool CTheBelligerentCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAdaptiveGemguardCard::CAdaptiveGemguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Adaptive Gemguard"), CardType::_ArtifactCreature, CREATURE_TYPE(Gnome), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
	, m_TapFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false))
{
	// Tap two untapped artifacts and/or creatures you control: Put a +1/+1 counter on this creature. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddTapCardCost(2, &m_TapFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on this creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAdaptiveGemguardCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CAdaptiveGemguardCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CAttentiveSunscribeCard::CAttentiveSunscribeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Attentive Sunscribe"), CardType::_ArtifactCreature, CREATURE_TYPE(Gnome), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature becomes tapped, scry 1. (as Emmara, Soul of the Accord)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
						   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAttentiveSunscribeCard::BeforeScry));
	AddAbility(cpAbility.GetPointer());
}

bool CAttentiveSunscribeCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDauntlessDismantlerCard::CDauntlessDismantlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dauntless Dismantler"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(4))
{
	{
		// Artifacts your opponents control enter tapped. (as Kismet)
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this,
				PlayerEffectType::InPlayTapped,
				reinterpret_cast<int>(CCardFilter::GetFilter(_T("artifacts")))));
		cpAbility->SetAffectOpponentsOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {X}{X}{W}, Sacrifice this creature: Destroy each artifact with mana value X.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, WHITE_MANA_TEXT));
		cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, TRUE);
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("Destroy each artifact with mana value X. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDauntlessDismantlerCard::BeforeDestroy));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDauntlessDismantlerCard::BeforeDestroy(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	DestroyAll(GetGame(), AndCardComparer(new CardTypeComparer(CardType::Artifact, false),
		new ConvertedManaCostComparer<std::equal_to<int>>(nX)));
	return true;
}

//____________________________________________________________________________
//
CEnvoyOfOkinecAhauCard::CEnvoyOfOkinecAhauCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Envoy of Okinec Ahau"), CardType::Creature, CREATURE_TYPE2(Cat, Advisor), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// {4}{W}: Create a 1/1 colorless Gnome artifact creature token.
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T("4") WHITE_MANA_TEXT, GNOME_TOKEN_NAME, GNOME_TOKEN_ID, 1));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGlorifierOfSufferingCard::CGlorifierOfSufferingCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Glorifier of Suffering"), CardType::Creature, CREATURE_TYPE2(Vampire, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
	, m_SacrificeFilter(_T("another creature or artifact"), _T("other creatures or artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// When this creature enters, you may sacrifice another creature or artifact. When you do, put a +1/+1 counter on each of up to
	// two target creatures.
	// Partial: an optional trigger with the targets, that sacrifices as it resolves.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGlorifierOfSufferingCard::BeforeSacrifice, true, Characteristic::Positive);
	pTargeting->SetSubjectCount(0, 2);
}

bool CGlorifierOfSufferingCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return false;
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer()) >= nBefore)
		return false;

	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(cards.GetAt(i), 1);
	return false;
}

//____________________________________________________________________________
//
CGuardianOfTheGreatDoorCard::CGuardianOfTheGreatDoorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Guardian of the Great Door"), CardType::Creature, CREATURE_TYPE(Angel), nID,
		WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
	, m_TapFilter(_T("an artifact, creature or land"), _T("artifacts, creatures or lands"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature | CardType::_Land, false))
{
	// As an additional cost to cast this spell, tap four untapped artifacts, creatures, and/or lands you control.
	GetSpells().GetAt(0)->GetCost().AddTapCardCost(4, &m_TapFilter);
}

//____________________________________________________________________________
//
CIronpawAspirantCard::CIronpawAspirantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ironpaw Aspirant"), CardType::Creature, CREATURE_TYPE2(Cat, Warrior), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(2))
{
	// When this creature enters, put a +1/+1 counter on target creature.
	AddEnterTargetTrigger(this, &CIronpawAspirantCard::BeforeCounter, false, Characteristic::Positive);
}

bool CIronpawAspirantCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CKellanDaringTravelerCard::CKellanDaringTravelerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kellan, Daring Traveler"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Human, Faerie, Scout), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_Adventure(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKellanDaringTravelerCard::OnSelected))
{
	// Whenever Kellan attacks, reveal the top card of your library. If it's a creature card with mana value 3 or less, put it into
	// your hand. Otherwise, you may put it into your graveyard.
	AddSelfAttackTrigger(this, &CKellanDaringTravelerCard::BeforeReveal);

	// Journey On {G}, Sorcery - Adventure: Create X Map tokens, where X is one plus the number of opponents who control an artifact.
	counted_ptr<CGenericSpell> cpJourney(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, GREEN_MANA_TEXT));
	cpJourney->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKellanDaringTravelerCard::BeforeJourney));
	m_Adventure.SetAdventureSpell(cpJourney.GetPointer(), _T("Journey On"));
	AddSpell(cpJourney.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") WHITE_MANA_TEXT);
}

bool CKellanDaringTravelerCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if (CardTypeComparer(CardType::Creature, false)(pTop) && (int)pTop->GetConvertedManaCost() <= 3)
	{
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pTop);
		return true;
	}

	std::vector<SelectionEntry> entries;
	SelectionEntry graveyard;
	graveyard.dwContext = (DWORD)pTop;
	graveyard.cpAssociatedCard = pTop;
	graveyard.strText.Format(_T("Put %s into your graveyard"), pTop->GetCardName(TRUE));
	entries.push_back(graveyard);
	SelectionEntry keep;
	keep.dwContext = 0;
	keep.strText.Format(_T("Leave %s on top of your library"), pTop->GetCardName(TRUE));
	entries.push_back(keep);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CKellanDaringTravelerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard && pCard->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

bool CKellanDaringTravelerCard::BeforeJourney(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<CPlayer*> opponents;
	GetOpponents(GetGame(), pController, opponents);
	int nMaps = 1;
	for (size_t i = 0; i < opponents.size(); ++i)
		if (CCardFilter::GetFilter(_T("artifacts"))->CountIncluded(opponents[i]->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
			++nMaps;
	CTokenCreationModifier(GetGame(), MAP_TOKEN_NAME, MAP_TOKEN_ID, nMaps).ApplyTo(pController);
	// (the Adventure's callback returns true: the card goes to exile)
	return true;
}

//____________________________________________________________________________
//
CKinjallisDawnrunnerCard::CKinjallisDawnrunnerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kinjalli's Dawnrunner"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(1))
	, m_Explore(this)
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// When this creature enters, it explores.
	m_Explore.AddExploreEnterAbility();
}

//____________________________________________________________________________
//
CKutzilsFlankerCard::CKutzilsFlankerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kutzil's Flanker"), CardType::Creature, CREATURE_TYPE2(Cat, Warrior), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKutzilsFlankerCard::OnSelected))
	, m_nTurn(-1)
	, m_nLeft(0)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	{
		// (counts the creatures that leave the battlefield under your control this turn, in any zone)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::_AllZones, FALSE, TRUE, FALSE));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKutzilsFlankerCard::SetLeftContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// When this creature enters, choose one -
		// - Put a +1/+1 counter on this creature for each creature that left the battlefield under your control this turn.
		// - You gain 2 life and scry 2.
		// - Exile target player's graveyard.
		// (the mode is chosen as it resolves; the third mode uses the target player, if one was chosen)
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
									 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKutzilsFlankerCard::BeforeChoose));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKutzilsFlankerCard::SetLeftContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nTurn != nTurn)
	{
		m_nTurn = nTurn;
		m_nLeft = 0;
	}
	++m_nLeft;
	return false;
}

bool CKutzilsFlankerCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	int nLeft = m_nTurn == GetGame()->GetGameTurnNumber() ? m_nLeft : 0;

	std::vector<SelectionEntry> entries;
	SelectionEntry counters;
	counters.dwContext = 1;
	counters.strText.Format(_T("Put %d +1/+1 counters on this creature"), nLeft);
	entries.push_back(counters);
	SelectionEntry life;
	life.dwContext = 2;
	life.strText = _T("Gain 2 life and scry 2");
	entries.push_back(life);
	if (pPlayer)
	{
		SelectionEntry exile;
		exile.dwContext = 3;
		exile.strText = _T("Exile the target player's graveyard");
		entries.push_back(exile);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pPlayer, (DWORD)nLeft);
	return false;
}

void CKutzilsFlankerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
		{
			if (GetZoneId() == ZoneId::Battlefield && (int)dwContext2 > 0)
				AddPlusCounter(this, (int)dwContext2);
		}
		else if (it->dwContext == 2)
		{
			GainLife(this, pSelectionPlayer, 2);
			CScryModifier(GetGame(), 2, this).ApplyTo(pSelectionPlayer);
		}
		else if (it->dwContext == 3)
		{
			CPlayer* pPlayer = (CPlayer*)dwContext1;
			CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
			CCountedCardContainer cards;
			for (int i = 0; i < pGraveyard->GetSize(); ++i)
				cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
			for (int i = 0; i < cards.GetSize(); ++i)
				if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
					CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(cards.GetAt(i));
		}
	}
}

//____________________________________________________________________________
//
CMalametWarScribeCard::CMalametWarScribeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Malamet War Scribe"), CardType::Creature, CREATURE_TYPE2(Cat, Warrior), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(3))
{
	// When this creature enters, creatures you control get +2/+1 until end of turn.
	AddEnterTrigger(this, &CMalametWarScribeCard::BeforePump);
}

bool CMalametWarScribeCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 2, 1);
	return true;
}

//____________________________________________________________________________
//
CMarketGnomeCard::CMarketGnomeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Market Gnome"), CardType::_ArtifactCreature, CREATURE_TYPE(Gnome), nID,
		WHITE_MANA_TEXT, Power(0), Life(3))
{
	// When this creature dies, you gain 1 life and draw a card.
	AddDiesTrigger(this, &CMarketGnomeCard::BeforeDraw);

	// When this creature is exiled from the battlefield while you're activating a craft ability, you gain 1 life and draw a card.
	// Not implemented: the engine doesn't know that the exile is part of a craft ability.
}

bool CMarketGnomeCard::BeforeDraw(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMinersGuidewingCard::CMinersGuidewingCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Miner's Guidewing"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature dies, target creature you control explores.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CMinersGuidewingCard::BeforeExplore, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CMinersGuidewingCard::BeforeExplore(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CExploreSupport::Explore(pCard);
	return false;
}

//____________________________________________________________________________
//
CMischievousPupCard::CMischievousPupCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mischievous Pup"), CardType::Creature, CREATURE_TYPE(Dog), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, return up to one other target permanent you control to its owner's hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMischievousPupCard::BeforeBounce, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Permanent, false));
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CMischievousPupCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
COjerTaqDeepestFoundationCard::COjerTaqDeepestFoundationCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ojer Taq, Deepest Foundation"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(6), Life(6))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// If one or more creature tokens would be created under your control, three times that many of those tokens are created
	// instead.
	// Not implemented: a replacement effect on token creation.

	// When Ojer Taq dies, return it to the battlefield tapped and transformed under its owner's control.
	AddDiesTrigger(this, &COjerTaqDeepestFoundationCard::BeforeReturn);
}

bool COjerTaqDeepestFoundationCard::BeforeReturn(CAbilityAction* pAction)
{
	LciOjerReturnAsLand(this, _T("Temple of Civilization"));
	return true;
}

CTempleOfCivilizationCard::CTempleOfCivilizationCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceLandCard(pGame, _T("Temple of Civilization"), nID)
{
	// {T}: Add {W}.
	AddTapManaAbility(this, WHITE_MANA_TEXT);

	// {2}{W}, {T}: Transform this land. Activate only if you attacked with three or more creatures this turn and only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") WHITE_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Transform this land. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTempleOfCivilizationCard::BeforeTransform));
	AddPlayableIf(this, cpAbility.GetPointer(), &CTempleOfCivilizationCard::CanTransform);
	AddAbility(cpAbility.GetPointer());
}

BOOL CTempleOfCivilizationCard::CanTransform(BOOL bIncludeTricks)
{
	// (the creatures that attacked this turn, counted by the attack ability)
	return GetFrontFace() != NULL && GetController()->GetAttackCount() >= 3;
}

bool CTempleOfCivilizationCard::BeforeTransform(CAbilityAction* pAction)
{
	LciOjerTransformToCreature(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
COltecArchaeologistsCard::COltecArchaeologistsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Oltec Archaeologists"), CardType::Creature, CREATURE_TYPE3(Human, Artificer, Scout), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, choose one -
	// - Return target artifact card from your graveyard to your hand.
	// - Scry 3.
	// (the first mode if a target is chosen, the second one if not)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &COltecArchaeologistsCard::BeforeMode, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool COltecArchaeologistsCard::BeforeMode(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard)
	{
		if (pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	}
	else
		CScryModifier(GetGame(), 3, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
COltecCloudGuardCard::COltecCloudGuardCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Oltec Cloud Guard"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, create a 1/1 colorless Gnome artifact creature token.
	AddEnterTrigger(this, &COltecCloudGuardCard::BeforeGnome);
}

bool COltecCloudGuardCard::BeforeGnome(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), GNOME_TOKEN_NAME, GNOME_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRuinLurkerBatCard::CRuinLurkerBatCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Ruin-Lurker Bat"), CardType::Creature, CREATURE_TYPE(Bat), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// At the beginning of your end step, if you descended this turn, scry 1.
	AddStepTrigger(this, NodeId::EndStep, false, &CRuinLurkerBatCard::SetDescendContext, &CRuinLurkerBatCard::BeforeScry);
}

bool CRuinLurkerBatCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->HasDescended() == TRUE;
}

bool CRuinLurkerBatCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSanguineEvangelistCard::CSanguineEvangelistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sanguine Evangelist"), CardType::Creature, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(1))
{
	{
		// Battle cry (as Signal Pest)
		typedef
			TTriggeredAbility< CTriggeredModifyCreatureAbility, CWhenSelfAttackedBlocked,
									CWhenSelfAttackedBlocked::AttackEventCallback,
									&CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetModifyCreatureOption(TriggeredAbility::ModifyCreatureOption::ModifyTriggeredPlayersCreatures);
		cpAbility->GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetCardFilterHelper().GetCustomFilter().AddComparer(new AttackingCreatureComparer);
		cpAbility->GetCardFilterHelper().GetCustomFilter().AddNegateComparer(new SpecificCardComparer(this));
		cpAbility->GetPowerModifier().SetPowerDelta(Power(+1));
		cpAbility->SetAbilityName(_T("Battle Cry ability"));
		cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature enters or dies, create a 1/1 black Bat creature token with flying.
	AddEnterTrigger(this, &CSanguineEvangelistCard::BeforeBat);
	AddDiesTrigger(this, &CSanguineEvangelistCard::BeforeBat);
}

bool CSanguineEvangelistCard::BeforeBat(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), BAT_A_TOKEN_NAME, BAT_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSoaringSandwingCard::CSoaringSandwingCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Soaring Sandwing"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(5))
{
	// When this creature enters, you gain 3 life.
	AddEnterTrigger(this, &CSoaringSandwingCard::BeforeLife);

	// Plainscycling {2}
	AddTypeCycling(this, _T("2"), _T("Plains"));
}

bool CSoaringSandwingCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CThousandMoonsCrackshotCard::CThousandMoonsCrackshotCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thousand Moons Crackshot"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature attacks, you may pay {2}{W}. When you do, tap target creature. (as Skyrider Patrol)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("2") WHITE_MANA_TEXT);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThousandMoonsCrackshotCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CThousandMoonsCrackshotCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CThousandMoonsInfantryCard::CThousandMoonsInfantryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thousand Moons Infantry"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(4))
{
	// Untap this creature during each other player's untap step. (as Seedborn Muse: without the stack, in the context function)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UntapStep));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CThousandMoonsInfantryCard::SetUntapContext));
	AddAbility(cpAbility.GetPointer());
}

bool CThousandMoonsInfantryCard::SetUntapContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CThousandMoonsInfantryCard* pThis = const_cast<CThousandMoonsInfantryCard*>(this);
	if (GetZoneId() == ZoneId::Battlefield && GetOrientation()->IsTapped())
		CCardOrientationModifier(FALSE).ApplyTo(pThis);
	return false;
}

//____________________________________________________________________________
//
CVanguardOfTheRoseCard::CVanguardOfTheRoseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vanguard of the Rose"), CardType::Creature, CREATURE_TYPE2(Vampire, Knight), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
	, m_SacrificeFilter(_T("another creature or artifact"), _T("other creatures or artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {1}, Sacrifice another creature or artifact: This creature gains indestructible until end of turn. Tap it.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("This creature gains indestructible until end of turn. Tap it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVanguardOfTheRoseCard::BeforeIndestructible));
	AddAbility(cpAbility.GetPointer());
}

bool CVanguardOfTheRoseCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	GainCardKeyword(this, CardKeyword::Indestructible);
	CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CWardenOfTheInnerSkyCard::CWardenOfTheInnerSkyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Warden of the Inner Sky"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		WHITE_MANA_TEXT, Power(1), Life(2))
	, m_TapFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false))
{
	{
		// As long as this creature has three or more counters on it, it has flying and vigilance.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new LciCountersAtLeastComparer(3)),
				Power(+0), Life(+0), CreatureKeyword::Flying | CreatureKeyword::Vigilance));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Tap three untapped artifacts and/or creatures you control: Put a +1/+1 counter on this creature. Scry 1. Activate only as
		// a sorcery.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddTapCardCost(3, &m_TapFilter);
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("Put a +1/+1 counter on this creature. Scry 1. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWardenOfTheInnerSkyCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CWardenOfTheInnerSkyCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
#define DINOSAUR_D_TOKEN_NAME			_T("Dinosaur (D)")
#define DINOSAUR_D_TOKEN_ID				55295
#define FUNGUS_MYCOTYRANT_TOKEN_NAME	_T("Fungus (Mycotyrant)")
#define FUNGUS_MYCOTYRANT_TOKEN_ID		64236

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

//____________________________________________________________________________
//
CArmoredKincallerCard::CArmoredKincallerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Armored Kincaller"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, you may reveal a Dinosaur card from your hand. If you do or if you control another Dinosaur, you
	// gain 3 life. (partial: a Dinosaur card in your hand is revealed automatically)
	AddEnterTrigger(this, &CArmoredKincallerCard::BeforeLife);
}

bool CArmoredKincallerCard::BeforeLife(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	BOOL bGain = LciControlsAnotherDinosaur(this, pController);
	if (!bGain)
	{
		CreatureTypeComparer dinosaur(CREATURE_TYPE(Dinosaur), false);
		CZone* pHand = pController->GetZoneById(ZoneId::Hand);
		for (int i = 0; i < pHand->GetSize() && !bGain; ++i)
			if (dinosaur(pHand->GetAt(i)))
				bGain = TRUE;
	}
	if (bGain)
		GainLife(this, pController, 3);
	return true;
}

//____________________________________________________________________________
//
CBaskingCapybaraCard::CBaskingCapybaraCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Basking Capybara"), CardType::Creature, CREATURE_TYPE(Capybara), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
{
	// Descend 4 - This creature gets +3/+0 as long as there are four or more permanent cards in your graveyard. (as Threshold)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+3), Life(+0)));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(NewPermanentCardComparer());
	cpAbility->SetConditionCheckZone(ZoneId::Graveyard);
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(4);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBedrockTortoiseCard::CBedrockTortoiseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bedrock Tortoise"), CardType::Creature, CREATURE_TYPE(Turtle), nID,
		_T("3") GREEN_MANA_TEXT, Power(0), Life(6))
	, m_DuringYourTurn(this)
{
	// During your turn, creatures you control have hexproof.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AnyCreatureComparer,
			Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
	m_DuringYourTurn.Add(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
	m_DuringYourTurn.AddTurnTriggers();

	// Each creature you control with toughness greater than its power assigns combat damage equal to its toughness rather than its
	// power.
	// Not implemented: the engine's effect (Assault Formation) applies to all your creatures, also those with greater power.
}

//____________________________________________________________________________
//
CCavernStomperCard::CCavernStomperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cavern Stomper"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(7))
	, m_BlockerFilter(_T("a creature with power 3 or greater"), _T("creatures with power 3 or greater"),
		new CreaturePowerComparer<std::greater_equal<int>>(3))
{
	// When this creature enters, scry 2.
	AddEnterTrigger(this, &CCavernStomperCard::BeforeScry);

	// {3}{G}: This creature can't be blocked by creatures with power 2 or less this turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("This creature can't be blocked by creatures with power 2 or less this turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCavernStomperCard::BeforeEvade));
	AddAbility(cpAbility.GetPointer());
}

bool CCavernStomperCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CCavernStomperCard::BeforeEvade(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE, &m_BlockerFilter);
	return true;
}

//____________________________________________________________________________
//
CCenoteScoutCard::CCenoteScoutCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cenote Scout"), CardType::Creature, CREATURE_TYPE2(Merfolk, Scout), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
	, m_Explore(this)
{
	// When this creature enters, it explores.
	m_Explore.AddExploreEnterAbility();
}

//____________________________________________________________________________
//
CCoatiScavengerCard::CCoatiScavengerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Coati Scavenger"), CardType::Creature, CREATURE_TYPE(Raccoon), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
{
	// Descend 4 - When this creature enters, if there are four or more permanent cards in your graveyard, return target permanent
	// card from your graveyard to your hand.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CCoatiScavengerCard::SetDescendContext, &CCoatiScavengerCard::BeforeReturn,
		Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewPermanentCardComparer());
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CCoatiScavengerCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return LciCountPermanentCardsInGraveyard(GetController()) >= 4;
}

bool CCoatiScavengerCard::BeforeReturn(CAbilityAction* pAction)
{
	if (LciCountPermanentCardsInGraveyard(pAction->GetController()) < 4)
		return false;
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CColossadactylCard::CColossadactylCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Colossadactyl"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(5))
{
	// Reach, trample
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CEarthshakerDreadmawCard::CEarthshakerDreadmawCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Earthshaker Dreadmaw"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, draw a card for each other Dinosaur you control.
	AddEnterTrigger(this, &CEarthshakerDreadmawCard::BeforeDraw);
}

bool CEarthshakerDreadmawCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreatureTypeComparer dinosaur(CREATURE_TYPE(Dinosaur), false);
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nCount = 0;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* p = pBattlefield->GetAt(i);
		if (p != this && AnyCreatureComparer()(p) && dinosaur(p))
			++nCount;
	}
	if (nCount > 0)
		DrawCards(GetGame(), pController, nCount);
	return true;
}

//____________________________________________________________________________
//
CGhaltaStampedeTyrantCard::CGhaltaStampedeTyrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ghalta, Stampede Tyrant"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elder, Dinosaur), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(12), Life(12))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When Ghalta enters, put any number of creature cards from your hand onto the battlefield.
	AddEnterTrigger(this, &CGhaltaStampedeTyrantCard::BeforePut);
}

bool CGhaltaStampedeTyrantCard::BeforePut(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nHand = pController->GetZoneById(ZoneId::Hand)->GetSize();
	if (nHand > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, nHand, CCardFilter::GetFilter(_T("creatures")),
			ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CHuatliPoetOfUnityCard::CHuatliPoetOfUnityCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Huatli, Poet of Unity"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Human, Warrior, Bard), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// When Huatli enters, search your library for a basic land card, reveal it, put it into your hand, then shuffle.
	AddEnterTrigger(this, &CHuatliPoetOfUnityCard::BeforeSearch);

	// {3}{R/W}{R/W}: Exile Huatli, then return her to the battlefield transformed under her owner's control. Activate only as a
	// sorcery. (an ability for each combination of the hybrid symbols)
	std::vector<CString> costs;
	GetHybridCosts(_T("3"), 2, RED_MANA_TEXT, WHITE_MANA_TEXT, costs);
	for (size_t i = 0; i < costs.size(); ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, (LPCTSTR)costs[i]));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("Exile Huatli, then return her to the battlefield transformed. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHuatliPoetOfUnityCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHuatliPoetOfUnityCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

bool CHuatliPoetOfUnityCard::BeforeTransform(CAbilityAction* pAction)
{
	ExileAndReturnPermanentBackFace(this, _T("Roar of the Fifth People"), GetOwner());
	return true;
}

CRoarOfTheFifthPeopleCard::CRoarOfTheFifthPeopleCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Roar of the Fifth People"), CardType::GlobalEnchantment, nID,
		CardType::Red | CardType::Green | CardType::White)
	, m_Saga(this, 4)
	, m_DinosaurFilter(_T("a Dinosaur card"), _T("Dinosaur cards"), new CreatureTypeComparer(CREATURE_TYPE(Dinosaur), false))
{
	// I - Create two 3/3 green Dinosaur creature tokens.
	SAGA_CHAPTER(1, CRoarOfTheFifthPeopleCard, BeforeChapter1);

	// II - This Saga gains "Creatures you control have '{T}: Add {R}, {G}, or {W}.'"
	// Not implemented: granting a mana ability to the creatures (the chapter does nothing).
	SAGA_CHAPTER(2, CRoarOfTheFifthPeopleCard, BeforeChapter2);

	// III - Search your library for a Dinosaur card, reveal it, put it into your hand, then shuffle.
	SAGA_CHAPTER(3, CRoarOfTheFifthPeopleCard, BeforeChapter3);

	// IV - Dinosaurs you control gain double strike and trample until end of turn.
	SAGA_CHAPTER(4, CRoarOfTheFifthPeopleCard, BeforeChapter4);
}

bool CRoarOfTheFifthPeopleCard::BeforeChapter1(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), DINOSAUR_D_TOKEN_NAME, DINOSAUR_D_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return true;
}

bool CRoarOfTheFifthPeopleCard::BeforeChapter2(CAbilityAction* pAction)
{
	return true;
}

bool CRoarOfTheFifthPeopleCard::BeforeChapter3(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_DinosaurFilter);
	return true;
}

bool CRoarOfTheFifthPeopleCard::BeforeChapter4(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	CreatureTypeComparer dinosaur(CREATURE_TYPE(Dinosaur), false);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (dinosaur(creatures.GetAt(i)))
			PumpCreature(creatures.GetAt(i), 0, 0, CreatureKeyword::DoubleStrike | CreatureKeyword::Trample);
	return true;
}

//____________________________________________________________________________
//
CHulkingRaptorCard::CHulkingRaptorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hulking Raptor"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(3))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// At the beginning of your first main phase, add {G}{G}.
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CHulkingRaptorCard::SetMainPhaseContext, &CHulkingRaptorCard::BeforeMana);
}

bool CHulkingRaptorCard::SetMainPhaseContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->IsFirstMainPhase();
}

bool CHulkingRaptorCard::BeforeMana(CAbilityAction* pAction)
{
	CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(GREEN_MANA_TEXT GREEN_MANA_TEXT));
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CIntrepidPaleontologistCard::CIntrepidPaleontologistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Intrepid Paleontologist"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// {2}: Exile target card from a graveyard. (as Honored Heirloom)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new TrueCardComparer, FALSE));
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIntrepidPaleontologistCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());

	// You may cast Dinosaur creature spells from among cards you own exiled with this creature. If you cast a spell this way, that
	// creature enters with a finality counter on it.
	// Not implemented: casting spells from exile.
}

bool CIntrepidPaleontologistCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CIxallisLorekeeperCard::CIxallisLorekeeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ixalli's Lorekeeper"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// {T}: Add one mana of any color. Spend this mana only to cast a Dinosaur spell or activate an ability of a Dinosaur source.
	// Partial: the engine has no restricted mana (the mana can be spent on anything).
	AddAnyColorManaAbility(this);
}

//____________________________________________________________________________
//
CJadelightSpelunkerCard::CJadelightSpelunkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jadelight Spelunker"), CardType::Creature, CREATURE_TYPE2(Merfolk, Scout), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
	, m_nX(0)
{
	// {X}{G} (as Hooded Hydra)
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// When this creature enters, it explores X times.
	AddEnterIfTrigger(this, &CJadelightSpelunkerCard::SetCastContext, &CJadelightSpelunkerCard::BeforeExplore);
}

bool CJadelightSpelunkerCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	m_nX = GetLastCastingCostConfigEntry().GetExtraValue();
	return m_nX > 0;
}

bool CJadelightSpelunkerCard::BeforeExplore(CAbilityAction* pAction)
{
	int nX = m_nX;
	for (int i = 0; i < nX && GetZoneId() == ZoneId::Battlefield; ++i)
		CExploreSupport::Explore(this);
	return true;
}

//____________________________________________________________________________
//
CMalametBrawlerCard::CMalametBrawlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Malamet Brawler"), CardType::Creature, CREATURE_TYPE2(Cat, Warrior), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature attacks, target attacking creature gains trample until end of turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CMalametBrawlerCard::BeforeTrample, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
}

bool CMalametBrawlerCard::BeforeTrample(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddTrample(TRUE);
	return false;
}

//____________________________________________________________________________
//
CMalametVeteranCard::CMalametVeteranCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Malamet Veteran"), CardType::Creature, CREATURE_TYPE2(Cat, Warrior), nID,
		_T("4") GREEN_MANA_TEXT, Power(5), Life(4))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Descend 4 - Whenever this creature attacks, if there are four or more permanent cards in your graveyard, put a +1/+1 counter
	// on target creature.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMalametVeteranCard::SetDescendContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMalametVeteranCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CMalametVeteranCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return LciCountPermanentCardsInGraveyard(GetController()) >= 4;
}

bool CMalametVeteranCard::BeforeCounter(CAbilityAction* pAction)
{
	if (LciCountPermanentCardsInGraveyard(pAction->GetController()) < 4)
		return false;
	AddPlusCounter(pAction->GetAssociatedCard(), 1);
	return false;
}

//____________________________________________________________________________
//
CMineshaftSpiderCard::CMineshaftSpiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mineshaft Spider"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(4))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, you may mill two cards.
	AddEnterTrigger(this, &CMineshaftSpiderCard::BeforeMill, true);
}

bool CMineshaftSpiderCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CNurturingBristlebackCard::CNurturingBristlebackCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nurturing Bristleback"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(5))
{
	// When this creature enters, create a 3/3 green Dinosaur creature token.
	AddEnterTrigger(this, &CNurturingBristlebackCard::BeforeToken);

	// Forestcycling {2}
	AddTypeCycling(this, _T("2"), _T("Forests"));
}

bool CNurturingBristlebackCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), DINOSAUR_D_TOKEN_NAME, DINOSAUR_D_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
COjerKaslemDeepestGrowthCard::COjerKaslemDeepestGrowthCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ojer Kaslem, Deepest Growth"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(5))
	, m_PutFilter(_T("a creature or land card"), _T("creature or land cards"),
		new CardTypeComparer(CardType::Creature | CardType::_Land, false))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever Ojer Kaslem deals combat damage to a player, reveal that many cards from the top of your library. You may put a
	// creature card and/or a land card from among them onto the battlefield. Put the rest on the bottom in a random order.
	// (as Gishath, Sun's Avatar; partial: up to two creature or land cards, of any of those types)
	counted_ptr<DamageTriggeredAbility> cpAbility(::CreateObject<DamageTriggeredAbility>(this));
	cpAbility->SetOptionalType(DamageTriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetContextFunction(DamageTriggeredAbility::ContextFunction(this, &COjerKaslemDeepestGrowthCard::SetDamageContext));
	cpAbility->SetBeforeResolveSelectionCallback(
		DamageTriggeredAbility::BeforeResolveSelectionCallback(this, &COjerKaslemDeepestGrowthCard::BeforeReveal));
	AddAbility(cpAbility.GetPointer());

	// When Ojer Kaslem dies, return it to the battlefield tapped and transformed under its owner's control.
	AddDiesTrigger(this, &COjerKaslemDeepestGrowthCard::BeforeReturn);
}

bool COjerKaslemDeepestGrowthCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
	Damage damage) const
{
	int nDamage = -(int)damage.m_nLifeDelta;
	if (nDamage <= 0)
		return false;

	triggerContext.nValue1 = (DWORD)nDamage;
	return true;
}

bool COjerKaslemDeepestGrowthCard::BeforeReveal(DamageTriggeredAbility::TriggeredActionType* pAction)
{
	CPlayer* pController = GetController();
	int nCount = (int)pAction->GetTriggerContext().nValue1;
	int nLibrary = pController->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > nLibrary)
		nCount = nLibrary;
	if (nCount <= 0)
		return true;

	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nCount,
		CZoneModifier::RoleType::AllPlayers,
		CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(nCount < 2 ? nCount : 2), // a creature card and/or a land card
		CZoneModifier::RoleType::PrimaryPlayer, // select by
		CZoneModifier::RoleType::AllPlayers, // reveal to
		&m_PutFilter, // what cards
		ZoneId::Battlefield, // if selected, move cards to
		CZoneModifier::RoleType::PrimaryPlayer, // select by this player
		CardPlacement::Top, // placement
		MoveType::Others, // move type
		CZoneModifier::RoleType::PrimaryPlayer); // order selected cards by this player
	pModifier.ApplyTo(pController);
	return true;
}

bool COjerKaslemDeepestGrowthCard::BeforeReturn(CAbilityAction* pAction)
{
	LciOjerReturnAsLand(this, _T("Temple of Cultivation"));
	return true;
}

CTempleOfCultivationCard::CTempleOfCultivationCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceLandCard(pGame, _T("Temple of Cultivation"), nID)
{
	// {T}: Add {G}.
	AddTapManaAbility(this, GREEN_MANA_TEXT);

	// {2}{G}, {T}: Transform this land. Activate only if you control ten or more permanents and only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Transform this land. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTempleOfCultivationCard::BeforeTransform));
	AddPlayableIf(this, cpAbility.GetPointer(), &CTempleOfCultivationCard::CanTransform);
	AddAbility(cpAbility.GetPointer());
}

BOOL CTempleOfCultivationCard::CanTransform(BOOL bIncludeTricks)
{
	return GetFrontFace() != NULL && GetController()->GetZoneById(ZoneId::Battlefield)->GetSize() >= 10;
}

bool CTempleOfCultivationCard::BeforeTransform(CAbilityAction* pAction)
{
	LciOjerTransformToCreature(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPathfindingAxejawCard::CPathfindingAxejawCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pathfinding Axejaw"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(3))
	, m_Explore(this)
{
	// When this creature enters, it explores.
	m_Explore.AddExploreEnterAbility();
}

//____________________________________________________________________________
//
CPoisonDartFrogCard::CPoisonDartFrogCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Poison Dart Frog"), CardType::Creature, CREATURE_TYPE(Frog), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// {2}: This creature gains deathtouch until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->SetAbilityText(_T("This creature gains deathtouch until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPoisonDartFrogCard::BeforeDeathtouch));
	AddAbility(cpAbility.GetPointer());
}

bool CPoisonDartFrogCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GainCardKeyword(this, CardKeyword::Deathtouch);
	return true;
}

//____________________________________________________________________________
//
CPugnaciousHammerskullCard::CPugnaciousHammerskullCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pugnacious Hammerskull"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("2") GREEN_MANA_TEXT, Power(6), Life(6))
{
	// Whenever this creature attacks while you don't control another Dinosaur, put a stun counter on it. (checked as it resolves)
	AddSelfAttackTrigger(this, &CPugnaciousHammerskullCard::BeforeStun);
}

bool CPugnaciousHammerskullCard::BeforeStun(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !LciControlsAnotherDinosaur(this, GetController()))
		CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CRiverHeraldGuideCard::CRiverHeraldGuideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("River Herald Guide"), CardType::Creature, CREATURE_TYPE2(Merfolk, Scout), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(1))
	, m_Explore(this)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, it explores.
	m_Explore.AddExploreEnterAbility();
}

//____________________________________________________________________________
//
CSeekerOfSunlightCard::CSeekerOfSunlightCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Seeker of Sunlight"), CardType::Creature, CREATURE_TYPE2(Merfolk, Scout), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// {2}{G}: This creature explores. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") GREEN_MANA_TEXT));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("This creature explores. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSeekerOfSunlightCard::BeforeExplore));
	AddAbility(cpAbility.GetPointer());
}

bool CSeekerOfSunlightCard::BeforeExplore(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CExploreSupport::Explore(this);
	return true;
}

//____________________________________________________________________________
//
CSentinelOfTheNamelessCityCard::CSentinelOfTheNamelessCityCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sentinel of the Nameless City"), CardType::Creature, CREATURE_TYPE3(Merfolk, Warrior, Scout), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature enters or attacks, create a Map token.
	AddEnterTrigger(this, &CSentinelOfTheNamelessCityCard::BeforeMap);
	AddSelfAttackTrigger(this, &CSentinelOfTheNamelessCityCard::BeforeMap);
}

bool CSentinelOfTheNamelessCityCard::BeforeMap(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), MAP_TOKEN_NAME, MAP_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTendrilOfTheMycotyrantCard::CTendrilOfTheMycotyrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tendril of the Mycotyrant"), CardType::Creature, CREATURE_TYPE2(Fungus, Wizard), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// {5}{G}{G}: Put seven +1/+1 counters on target noncreature land you control. It becomes a 0/0 Fungus creature with haste. It's
	// still a land. (as Waker of the Wilds)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT,
			new AndCardComparer(new CardTypeComparer(CardType::_Land, false),
				new NegateCardComparer(new AnyCreatureComparer)), FALSE));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTendrilOfTheMycotyrantCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());
}

bool CTendrilOfTheMycotyrantCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pLand = pAction->GetAssociatedCard();
	if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield)
		return false;
	// (the land becomes a creature first: the +1/+1 counters only change the power and toughness of a creature)
	if (!pLand->GetIsAlsoA())
	{
		CCardIsAlsoAModifier pModifier = CCardIsAlsoAModifier(FUNGUS_MYCOTYRANT_TOKEN_NAME, FUNGUS_MYCOTYRANT_TOKEN_ID, pAction->GetController());
		pModifier.ApplyTo(pLand);
	}
	AddPlusCounter(pLand, 7);
	return false;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CBelligerentYearlingCard::CBelligerentYearlingCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Belligerent Yearling"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("1") RED_MANA_TEXT, Power(3), Life(2))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever another Dinosaur you control enters, you may have this creature's base power become equal to that creature's power
	// until end of turn. (the entering creature in nValue1)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Dinosaur), false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBelligerentYearlingCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBelligerentYearlingCard::BeforePower));
	AddAbility(cpAbility.GetPointer());
}

bool CBelligerentYearlingCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard == this)
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CBelligerentYearlingCard::BeforePower(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>((CCard*)GetTriggerValue1(pAction));
	if (!pCreature || GetZoneId() != ZoneId::Battlefield)
		return true;
	// (the power it has now, or its last known power if it left the battlefield)
	int nPower = pCreature->GetZoneId() == ZoneId::Battlefield ? (int)pCreature->GetPower() : (int)pCreature->GetLastKnownPower();
	// (only the base power changes: the base toughness stays the printed one)
	SetBasePowerToughness(this, nPower, 2, TRUE);
	return true;
}

//____________________________________________________________________________
//
CBrazenBlademasterCard::CBrazenBlademasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brazen Blademaster"), CardType::Creature, CREATURE_TYPE2(Orc, Pirate), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
{
	// Whenever this creature attacks while you control two or more artifacts, it gets +2/+1 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBrazenBlademasterCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrazenBlademasterCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CBrazenBlademasterCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return CountYourArtifacts(const_cast<CBrazenBlademasterCard*>(this)) >= 2;
}

bool CBrazenBlademasterCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 1);
	return true;
}

//____________________________________________________________________________
//
CBurningSunCavalryCard::CBurningSunCavalryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Burning Sun Cavalry"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature attacks or blocks while you control a Dinosaur, this creature gets +1/+1 until end of turn.
	// (as Inferno Hellion)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::EventCallback, &CWhenSelfAttackedBlocked::SetAttackingOrBlockingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBurningSunCavalryCard::SetCombatContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBurningSunCavalryCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CBurningSunCavalryCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature) const
{
	return ControlsDinosaur(GetController()) == TRUE;
}

bool CBurningSunCavalryCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 1);
	return true;
}

//____________________________________________________________________________
//
CChildOfTheVolcanoCard::CChildOfTheVolcanoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Child of the Volcano"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// At the beginning of your end step, if you descended this turn, put a +1/+1 counter on this creature.
	AddStepTrigger(this, NodeId::EndStep, false, &CChildOfTheVolcanoCard::SetDescendContext, &CChildOfTheVolcanoCard::BeforeCounter);
}

bool CChildOfTheVolcanoCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->HasDescended() == TRUE;
}

bool CChildOfTheVolcanoCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CDinotomatonCard::CDinotomatonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dinotomaton"), CardType::_ArtifactCreature, CREATURE_TYPE2(Dinosaur, Gnome), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, target creature you control gains menace until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CDinotomatonCard::BeforeMenace, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CDinotomatonCard::BeforeMenace(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddCantBeBlockedByOne(TRUE);
	return false;
}

//____________________________________________________________________________
//
CEnterprisingScallywagCard::CEnterprisingScallywagCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Enterprising Scallywag"), CardType::Creature, CREATURE_TYPE2(Goblin, Pirate), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// At the beginning of your end step, if you descended this turn, create a Treasure token.
	AddStepTrigger(this, NodeId::EndStep, false, &CEnterprisingScallywagCard::SetDescendContext, &CEnterprisingScallywagCard::BeforeTreasure);
}

bool CEnterprisingScallywagCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->HasDescended() == TRUE;
}

bool CEnterprisingScallywagCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGeologicalAppraiserCard::CGeologicalAppraiserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Geological Appraiser"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(2))
	, m_Discover(this)
{
	// When this creature enters, if you cast it, discover 3.
	AddEnterIfTrigger(this, &CGeologicalAppraiserCard::SetCastContext, &CGeologicalAppraiserCard::BeforeDiscover);
}

bool CGeologicalAppraiserCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CGeologicalAppraiserCard::BeforeDiscover(CAbilityAction* pAction)
{
	m_Discover.Discover(3);
	return true;
}

//____________________________________________________________________________
//
CGoblinTombRaiderCard::CGoblinTombRaiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goblin Tomb Raider"), CardType::Creature, CREATURE_TYPE2(Goblin, Pirate), nID,
		RED_MANA_TEXT, Power(1), Life(2))
{
	// As long as you control an artifact, this creature gets +1/+0 and has haste.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+1), Life(+0), CreatureKeyword::Haste));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetConditionCheckZone(ZoneId::Battlefield);
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(1);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGoldfuryStriderCard::CGoldfuryStriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goldfury Strider"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("4") RED_MANA_TEXT, Power(3), Life(5))
	, m_TapFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Tap two untapped artifacts and/or creatures you control: Target creature gets +2/+0 until end of turn. Activate only as a
	// sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));
	cpAbility->GetCost().AddTapCardCost(2, &m_TapFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoldfuryStriderCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CGoldfuryStriderCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 2, 0);
	return false;
}

//____________________________________________________________________________
//
CHotfootGnomeCard::CHotfootGnomeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hotfoot Gnome"), CardType::_ArtifactCreature, CREATURE_TYPE(Gnome), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(1))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// {T}: Another target creature gains haste until end of turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHotfootGnomeCard::BeforeHaste));
	AddAbility(cpAbility.GetPointer());
}

bool CHotfootGnomeCard::BeforeHaste(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddHaste(TRUE);
	return false;
}

//____________________________________________________________________________
//
CIntiSeneschalOfTheSunCard::CIntiSeneschalOfTheSunCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Inti, Seneschal of the Sun"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you attack, you may discard a card. When you do, put a +1/+1 counter on target attacking creature. It gains trample
	// until end of turn.
	// Partial: the target is chosen as the ability triggers; the discard is chosen as it resolves.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CIntiSeneschalOfTheSunCard::SetAttackContext,
		&CIntiSeneschalOfTheSunCard::BeforeDiscard, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);

	// Whenever you discard one or more cards, exile the top card of your library. You may play that card until your next end step.
	// Not implemented: playing cards from exile.
}

bool CIntiSeneschalOfTheSunCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	return attackers.GetSize() > 0;
}

bool CIntiSeneschalOfTheSunCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	if (nBefore == 0)
		return false;
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() >= nBefore)
		return false;

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		AddPlusCounter(pCreature, 1);
		pCreature->GetCreatureKeyword()->AddTrample(TRUE);
	}
	return false;
}

//____________________________________________________________________________
//
COjerAxonilDeepestMightCard::COjerAxonilDeepestMightCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ojer Axonil, Deepest Might"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// If a red source you control would deal an amount of noncombat damage less than Ojer Axonil's power to an opponent, that
	// source deals damage equal to Ojer Axonil's power instead.
	// Not implemented: a replacement effect on damage.

	// When Ojer Axonil dies, return it to the battlefield tapped and transformed under its owner's control.
	AddDiesTrigger(this, &COjerAxonilDeepestMightCard::BeforeReturn);
}

bool COjerAxonilDeepestMightCard::BeforeReturn(CAbilityAction* pAction)
{
	LciOjerReturnAsLand(this, _T("Temple of Power"));
	return true;
}

CTempleOfPowerCard::CTempleOfPowerCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceLandCard(pGame, _T("Temple of Power"), nID)
	, m_nTurn(-1)
	, m_nDamage(0)
{
	// {T}: Add {R}.
	AddTapManaAbility(this, RED_MANA_TEXT);

	// (counts the noncombat damage red sources you control deal this turn, without triggering; partial: only while this land is
	// on the battlefield, and not the damage to planeswalkers)
	{
		counted_ptr<PlayerDamageAbility> cpAbility(::CreateObject<PlayerDamageAbility>(this));
		cpAbility->SetOptionalType(PlayerDamageAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(PlayerDamageAbility::ContextFunction(this, &CTempleOfPowerCard::SetPlayerDamageContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CreatureDamageAbility> cpAbility(::CreateObject<CreatureDamageAbility>(this));
		cpAbility->SetOptionalType(CreatureDamageAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(CreatureDamageAbility::ContextFunction(this, &CTempleOfPowerCard::SetCreatureDamageContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{R}, {T}: Transform this land. Activate only if red sources you controlled dealt 4 or more noncombat damage this turn and
	// only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") RED_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Transform this land. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTempleOfPowerCard::BeforeTransform));
	AddPlayableIf(this, cpAbility.GetPointer(), &CTempleOfPowerCard::CanTransform);
	AddAbility(cpAbility.GetPointer());
}

void CTempleOfPowerCard::CountDamage(CCard* pFromCard, Damage damage) const
{
	if (!pFromCard || !(damage.m_DamageType & DamageType::NonCombatDamage).Any())
		return;
	if (!CardTypeComparer(CardType::Red, false)(pFromCard))
		return;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nTurn != nTurn)
	{
		m_nTurn = nTurn;
		m_nDamage = 0;
	}
	m_nDamage += -(int)damage.m_nLifeDelta;
}

bool CTempleOfPowerCard::SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	CountDamage(pFromCard, damage);
	return false;
}

bool CTempleOfPowerCard::SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	CountDamage(pFromCard, damage);
	return false;
}

BOOL CTempleOfPowerCard::CanTransform(BOOL bIncludeTricks)
{
	return GetFrontFace() != NULL && m_nTurn == GetGame()->GetGameTurnNumber() && m_nDamage >= 4;
}

bool CTempleOfPowerCard::BeforeTransform(CAbilityAction* pAction)
{
	LciOjerTransformToCreature(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPanickedAltisaurCard::CPanickedAltisaurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Panicked Altisaur"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(5))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {T}: This creature deals 2 damage to each opponent.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("This creature deals 2 damage to each opponent. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPanickedAltisaurCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CPanickedAltisaurCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CPlunderingPirateCard::CPlunderingPirateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Plundering Pirate"), CardType::Creature, CREATURE_TYPE2(Orc, Pirate), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, create a Treasure token.
	AddEnterTrigger(this, &CPlunderingPirateCard::BeforeTreasure);
}

bool CPlunderingPirateCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRampagingCeratopsCard::CRampagingCeratopsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rampaging Ceratops"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("4") RED_MANA_TEXT, Power(5), Life(4))
{
	// This creature can't be blocked except by three or more creatures. (as Phyrexian Colossus)
	GetCreatureKeyword()->AddCantBeBlockedByOneOrTwo(FALSE);
}

//____________________________________________________________________________
//
CScytheclawRaptorCard::CScytheclawRaptorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scytheclaw Raptor"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("2") RED_MANA_TEXT, Power(4), Life(3))
{
	// Whenever a player casts a spell, if it's not their turn, this creature deals 4 damage to them. (the player in nValue1)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CScytheclawRaptorCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CScytheclawRaptorCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CScytheclawRaptorCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	CPlayer* pCaster = pCard->GetController();
	if (!pCaster || pCaster == GetGame()->GetActivePlayer())
		return false;
	triggerContext.nValue1 = (DWORD)pCaster;
	return true;
}

bool CScytheclawRaptorCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (pPlayer)
		DealDamageToPlayer(this, pPlayer, 4);
	return true;
}

//____________________________________________________________________________
//
CSeismicMonstrosaurCard::CSeismicMonstrosaurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Seismic Monstrosaur"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(6), Life(5))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// {2}{R}, Sacrifice a land: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("2") RED_MANA_TEXT, 1));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("lands")));
	AddAbility(cpAbility.GetPointer());

	// Mountaincycling {2}
	AddTypeCycling(this, _T("2"), _T("Mountains"));
}

//____________________________________________________________________________
//
CSunshotMilitiaCard::CSunshotMilitiaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sunshot Militia"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
	, m_TapFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false))
{
	// Tap two untapped artifacts and/or creatures you control: This creature deals 1 damage to each opponent. Activate only as a
	// sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddTapCardCost(2, &m_TapFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("This creature deals 1 damage to each opponent. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSunshotMilitiaCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CSunshotMilitiaCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTrumpetingCarnosaurCard::CTrumpetingCarnosaurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Trumpeting Carnosaur"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(7), Life(6))
	, m_Discover(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, discover 5.
	AddEnterTrigger(this, &CTrumpetingCarnosaurCard::BeforeDiscover);

	// {2}{R}, Discard this card: It deals 3 damage to target creature or planeswalker. (as Channel)
	AddTargetChannelAbility(this, _T("2") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), Characteristic::Negative,
		_T("It deals 3 damage to target creature or planeswalker. Activates"), &CTrumpetingCarnosaurCard::BeforeDamage);
}

bool CTrumpetingCarnosaurCard::BeforeDiscover(CAbilityAction* pAction)
{
	m_Discover.Discover(5);
	return true;
}

bool CTrumpetingCarnosaurCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 3);
	return false;
}

//____________________________________________________________________________
//
CVolatileWanderglyphCard::CVolatileWanderglyphCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Volatile Wanderglyph"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature becomes tapped, you may discard a card. If you do, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
						   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVolatileWanderglyphCard::BeforeRummage));
	AddAbility(cpAbility.GetPointer());
}

bool CVolatileWanderglyphCard::BeforeRummage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	if (nBefore == 0)
		return true;
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() < nBefore)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
#define FUNGUS_A_TOKEN_NAME				_T("Fungus (A)")
#define FUNGUS_A_TOKEN_ID				55296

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

//____________________________________________________________________________
//
CAbyssalGorestalkerCard::CAbyssalGorestalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Abyssal Gorestalker"), CardType::Creature, CREATURE_TYPE(Horror), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(6))
{
	// When this creature enters, each player sacrifices two creatures of their choice.
	AddEnterTrigger(this, &CAbyssalGorestalkerCard::BeforeSacrifice);
}

bool CAbyssalGorestalkerCard::BeforeSacrifice(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		int nCreatures = CountCreatures(GetGame(), pPlayer);
		int nCount = nCreatures < 2 ? nCreatures : 2;
		if (nCount > 0)
			ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, nCount, nCount, CCardFilter::GetFilter(_T("creatures")),
				ZoneId::Graveyard, MoveType::Sacrifice);
	}
	return true;
}

//____________________________________________________________________________
//
CAclazotzDeepestBetrayalCard::CAclazotzDeepestBetrayalCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Aclazotz, Deepest Betrayal"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Bat, God), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Whenever Aclazotz attacks, each opponent discards a card. For each opponent who can't, you draw a card.
	AddSelfAttackTrigger(this, &CAclazotzDeepestBetrayalCard::BeforeDiscard);

	{
		// Whenever an opponent discards a land card, create a 1/1 black Bat creature token with flying. (as Fell Specter)
		counted_ptr<DiscardAbility> cpAbility(::CreateObject<DiscardAbility>(this));
		cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
		cpAbility->SetOptionalType(DiscardAbility::OptionalType::Required);
		cpAbility->SetContextFunction(DiscardAbility::ContextFunction(this, &CAclazotzDeepestBetrayalCard::SetDiscardContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAclazotzDeepestBetrayalCard::BeforeBat));
		AddAbility(cpAbility.GetPointer());
	}

	// When Aclazotz dies, return it to the battlefield tapped and transformed under its owner's control.
	AddDiesTrigger(this, &CAclazotzDeepestBetrayalCard::BeforeReturn);
}

bool CAclazotzDeepestBetrayalCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nDraw = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pController)
			continue;
		if (pPlayer->GetZoneById(ZoneId::Hand)->GetSize() == 0)
			++nDraw;
		else
			DiscardCards(GetGame(), pPlayer, 1);
	}
	if (nDraw > 0)
		DrawCards(GetGame(), pController, nDraw);
	return true;
}

bool CAclazotzDeepestBetrayalCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	return pCard && CardTypeComparer(CardType::_Land, false)(pCard);
}

bool CAclazotzDeepestBetrayalCard::BeforeBat(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), BAT_A_TOKEN_NAME, BAT_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CAclazotzDeepestBetrayalCard::BeforeReturn(CAbilityAction* pAction)
{
	LciOjerReturnAsLand(this, _T("Temple of the Dead"));
	return true;
}

CTempleOfTheDeadCard::CTempleOfTheDeadCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceLandCard(pGame, _T("Temple of the Dead"), nID)
{
	// {T}: Add {B}.
	AddTapManaAbility(this, BLACK_MANA_TEXT);

	// {2}{B}, {T}: Transform this land. Activate only if a player has one or fewer cards in hand and only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Transform this land. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTempleOfTheDeadCard::BeforeTransform));
	AddPlayableIf(this, cpAbility.GetPointer(), &CTempleOfTheDeadCard::CanTransform);
	AddAbility(cpAbility.GetPointer());
}

BOOL CTempleOfTheDeadCard::CanTransform(BOOL bIncludeTricks)
{
	if (GetFrontFace() == NULL)
		return FALSE;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Hand)->GetSize() <= 1)
			return TRUE;
	return FALSE;
}

bool CTempleOfTheDeadCard::BeforeTransform(CAbilityAction* pAction)
{
	LciOjerTransformToCreature(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CAcolyteOfAclazotzCard::CAcolyteOfAclazotzCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Acolyte of Aclazotz"), CardType::Creature, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(4))
	, m_SacrificeFilter(_T("another creature or artifact"), _T("other creatures or artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {T}, Sacrifice another creature or artifact: Each opponent loses 1 life and you gain 1 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("Each opponent loses 1 life and you gain 1 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAcolyteOfAclazotzCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CAcolyteOfAclazotzCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			LoseLife(this, GetGame()->GetPlayer(ip), 1);
	GainLife(this, pController, 1);
	return true;
}

//____________________________________________________________________________
//
CBringerOfTheLastGiftCard::CBringerOfTheLastGiftCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Bringer of the Last Gift"), CardType::Creature, CREATURE_TYPE2(Vampire, Demon), nID,
		_T("6") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(6))
{
	// When this creature enters, if you cast it, each player sacrifices all other creatures they control. Then each player returns
	// all creature cards from their graveyard that weren't put there this way to the battlefield.
	AddEnterIfTrigger(this, &CBringerOfTheLastGiftCard::SetCastContext, &CBringerOfTheLastGiftCard::BeforeSacrifice);
}

bool CBringerOfTheLastGiftCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CBringerOfTheLastGiftCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CGame* pGame = GetGame();
	AnyCreatureComparer creature;

	// (the creature cards that are in the graveyards before the sacrifices)
	CCountedCardContainer returning;
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			if (creature(pGraveyard->GetAt(i)))
				returning.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	}

	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = pGame->GetPlayer(ip);
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		CCountedCardContainer creatures;
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i) != this && creature(pBattlefield->GetAt(i)))
				creatures.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
		for (int i = 0; i < creatures.GetSize(); ++i)
			if (creatures.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
				CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pPlayer).ApplyTo(creatures.GetAt(i));
	}

	for (int i = 0; i < returning.GetSize(); ++i)
	{
		CCard* pCard = returning.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pCard->GetOwner()).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CBroodrageMycoidCard::CBroodrageMycoidCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Broodrage Mycoid"), CardType::Creature, CREATURE_TYPE(Fungus), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(3))
{
	// At the beginning of your end step, if you descended this turn, create a 1/1 black Fungus creature token with "This token
	// can't block."
	AddStepTrigger(this, NodeId::EndStep, false, &CBroodrageMycoidCard::SetDescendContext, &CBroodrageMycoidCard::BeforeFungus);
}

bool CBroodrageMycoidCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->HasDescended() == TRUE;
}

bool CBroodrageMycoidCard::BeforeFungus(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), FUNGUS_A_TOKEN_NAME, FUNGUS_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CChupacabraEchoCard::CChupacabraEchoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chupacabra Echo"), CardType::Creature, CREATURE_TYPE3(Beast, Horror, Spirit), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(2))
{
	// Fathomless descent - When this creature enters, target creature an opponent controls gets -X/-X until end of turn, where X
	// is the number of permanent cards in your graveyard.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CChupacabraEchoCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CChupacabraEchoCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nX = LciCountPermanentCardsInGraveyard(pAction->GetController());
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		PumpCreature(pCard, -nX, -nX);
	return false;
}

//____________________________________________________________________________
//
CDeathcapMarionetteCard::CDeathcapMarionetteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Deathcap Marionette"), CardType::Creature, CREATURE_TYPE(Fungus), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When this creature enters, you may mill two cards.
	AddEnterTrigger(this, &CDeathcapMarionetteCard::BeforeMill, true);
}

bool CDeathcapMarionetteCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CDeepCavernBatCard::CDeepCavernBatCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Deep-Cavern Bat"), CardType::Creature, CREATURE_TYPE(Bat), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDeepCavernBatCard::OnSelected))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	{
		// When this creature enters, look at target opponent's hand. You may exile a nonland card from it until this creature
		// leaves the battlefield.
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
									 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDeepCavernBatCard::BeforeLook));
		AddAbility(cpAbility.GetPointer());
	}

	// (the exiled card returns to its owner's hand when this creature leaves the battlefield)
	AddLeaveTrigger(this, &CDeepCavernBatCard::BeforeReturn);
}

bool CDeepCavernBatCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent || GetZoneId() != ZoneId::Battlefield)
		return false;

	CZone* pHand = pOpponent->GetZoneById(ZoneId::Hand);
	CardTypeComparer land(CardType::_Land, false);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = land(pCard) ? 0 : (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		if (land(pCard))
			entry.strText.Format(_T("%s (a land card)"), pCard->GetCardName(TRUE));
		else
			entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't exile a card");
	entries.push_back(none);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return false;
}

void CDeepCavernBatCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || !pCard || pCard->GetZoneId() != ZoneId::Hand || GetZoneId() != ZoneId::Battlefield)
			continue;
		CMoveCardModifier(ZoneId::Hand, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			m_Exiled.AddCard(pCard, CardPlacement::Top);
	}
}

bool CDeepCavernBatCard::BeforeReturn(CAbilityAction* pAction)
{
	while (m_Exiled.GetSize() > 0)
	{
		CCard* pCard = m_Exiled.GetAt(0);
		m_Exiled.RemoveCard(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			CMoveCardModifier(ZoneId::Exile, ZoneId::Hand, TRUE, MoveType::Others, pCard->GetOwner()).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CDeepGoblinSkulltakerCard::CDeepGoblinSkulltakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Deep Goblin Skulltaker"), CardType::Creature, CREATURE_TYPE2(Goblin, Warrior), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// At the beginning of your end step, if you descended this turn, put a +1/+1 counter on this creature.
	AddStepTrigger(this, NodeId::EndStep, false, &CDeepGoblinSkulltakerCard::SetDescendContext, &CDeepGoblinSkulltakerCard::BeforeCounter);
}

bool CDeepGoblinSkulltakerCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->HasDescended() == TRUE;
}

bool CDeepGoblinSkulltakerCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CEchoOfDuskCard::CEchoOfDuskCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Echo of Dusk"), CardType::Creature, CREATURE_TYPE2(Vampire, Spirit), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Descend 4 - As long as there are four or more permanent cards in your graveyard, this creature gets +1/+1 and has lifelink.
	// (as Threshold)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+1), Life(+1)));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(NewPermanentCardComparer());
	cpAbility->SetConditionCheckZone(ZoneId::Graveyard);
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(4);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGargantuanLeechCard::CGargantuanLeechCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gargantuan Leech"), CardType::Creature, CREATURE_TYPE(Leech), nID,
		_T("7") BLACK_MANA_TEXT, Power(5), Life(5))
{
	// This spell costs {1} less to cast for each Cave you control and each Cave card in your graveyard. (as Ghalta)
	AddCountReductionSpells(this, m_Reductions, 7, BLACK_MANA_TEXT, 1, &LciCountYourCaves);

	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CGreedyFreebooterCard::CGreedyFreebooterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Greedy Freebooter"), CardType::Creature, CREATURE_TYPE2(Human, Pirate), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature dies, scry 1 and create a Treasure token.
	AddDiesTrigger(this, &CGreedyFreebooterCard::BeforeTreasure);
}

bool CGreedyFreebooterCard::BeforeTreasure(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CPreacherOfTheSchismCard::CPreacherOfTheSchismCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Preacher of the Schism"), CardType::Creature, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(4))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever this creature attacks the player with the most life or tied for most life, create a 1/1 white Vampire creature
	// token with lifelink.
	// Whenever this creature attacks while you have the most life or are tied for most life, you draw a card and you lose 1 life.
	// (one triggered ability for both; the attacked player in nValue1, the life totals checked as it resolves)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPreacherOfTheSchismCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPreacherOfTheSchismCard::BeforeAttack));
	AddAbility(cpAbility.GetPointer());
}

bool CPreacherOfTheSchismCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	triggerContext.nValue1 = (DWORD)attacked.pPlayer;
	return true;
}

bool CPreacherOfTheSchismCard::BeforeAttack(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CPlayer* pAttacked = (CPlayer*)GetTriggerValue1(pAction);

	Life nMost = pController->GetLife();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip)->GetLife() > nMost)
			nMost = GetGame()->GetPlayer(ip)->GetLife();

	if (pAttacked && pAttacked->GetLife() >= nMost)
		CTokenCreationModifier(GetGame(), VAMPIRE_E_TOKEN_NAME, VAMPIRE_E_TOKEN_ID, 1).ApplyTo(pController);
	if (pController->GetLife() >= nMost)
	{
		DrawCards(GetGame(), pController, 1);
		LoseLife(this, pController, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CPrimordialGnawerCard::CPrimordialGnawerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Primordial Gnawer"), CardType::Creature, CREATURE_TYPE2(Insect, Horror), nID,
		_T("4") BLACK_MANA_TEXT, Power(5), Life(2))
	, m_Discover(this)
{
	// When this creature dies, discover 3.
	AddDiesTrigger(this, &CPrimordialGnawerCard::BeforeDiscover);
}

bool CPrimordialGnawerCard::BeforeDiscover(CAbilityAction* pAction)
{
	m_Discover.Discover(3);
	return true;
}

//____________________________________________________________________________
//
CQueensBayPaladinCard::CQueensBayPaladinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Queen's Bay Paladin"), CardType::Creature, CREATURE_TYPE2(Vampire, Knight), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(4))
{
	// Whenever this creature enters or attacks, return up to one target Vampire card from your graveyard to the battlefield with a
	// finality counter on it. You lose life equal to its mana value.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CQueensBayPaladinCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Vampire), false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);

	pTargeting = AddSelfAttackTargetTrigger(this, &CQueensBayPaladinCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Vampire), false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CQueensBayPaladinCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CPlayer* pController = pAction->GetController();
	int nManaValue = (int)pCard->GetConvertedManaCost();
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	LciAddFinality(pCard);
	LoseLife(this, pController, nManaValue);
	return false;
}

//____________________________________________________________________________
//
CRampagingSpiketailCard::CRampagingSpiketailCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rampaging Spiketail"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(6))
{
	// When this creature enters, target creature you control gets +2/+0 and gains indestructible until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRampagingSpiketailCard::BeforePump, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Swampcycling {2}
	AddTypeCycling(this, _T("2"), _T("Swamps"));
}

bool CRampagingSpiketailCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(pCard, 2, 0);
		GainCardKeyword(pCard, CardKeyword::Indestructible);
	}
	return false;
}

//____________________________________________________________________________
//
CScreamingPhantomCard::CScreamingPhantomCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Screaming Phantom"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature attacks, mill a card.
	AddSelfAttackTrigger(this, &CScreamingPhantomCard::BeforeMill);
}

bool CScreamingPhantomCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSkullcapSnailCard::CSkullcapSnailCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skullcap Snail"), CardType::Creature, CREATURE_TYPE2(Fungus, Snail), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, target opponent exiles a card from their hand.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkullcapSnailCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CSkullcapSnailCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent && pOpponent->GetZoneById(ZoneId::Hand)->GetSize() > 0)
		ChooseAndMove(GetGame(), pOpponent, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Exile, MoveType::Others);
	return false;
}

//____________________________________________________________________________
//
CSoulcoilViperCard::CSoulcoilViperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Soulcoil Viper"), CardType::Creature, CREATURE_TYPE(Snake), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// {B}, {T}, Sacrifice this creature: Return target creature card from your graveyard to the battlefield with a finality
	// counter on it. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSoulcoilViperCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CSoulcoilViperCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	LciAddFinality(pCard);
	return false;
}

//____________________________________________________________________________
//
CSoulsOfTheLostCard::CSoulsOfTheLostCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Souls of the Lost"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") BLACK_MANA_TEXT, Power(0), Life(1))
{
	// As an additional cost to cast this spell, discard a card or sacrifice a permanent. (two versions of the spell)
	GetSpells().GetAt(0)->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	counted_ptr<CSpell> cpSacrifice(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(),
		_T("1") BLACK_MANA_TEXT, TRUE));
	cpSacrifice->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("permanents")));
	cpSacrifice->SetMainSpell(FALSE);
	AddSpell(cpSacrifice.GetPointer());

	// Fathomless descent - Souls of the Lost's power is equal to the number of permanent cards in your graveyard and its toughness
	// is equal to that number plus 1. (as Urborg Lhurgoyf)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Graveyard, NewPermanentCardComparer()));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CStalactiteStalkerCard::CStalactiteStalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stalactite Stalker"), CardType::Creature, CREATURE_TYPE2(Goblin, Rogue), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// At the beginning of your end step, if you descended this turn, put a +1/+1 counter on this creature.
	AddStepTrigger(this, NodeId::EndStep, false, &CStalactiteStalkerCard::SetDescendContext, &CStalactiteStalkerCard::BeforeCounter);

	// {2}{B}, Sacrifice this creature: Target creature gets -X/-X until end of turn, where X is this creature's power.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStalactiteStalkerCard::BeforeShrink));
	AddAbility(cpAbility.GetPointer());
}

bool CStalactiteStalkerCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->HasDescended() == TRUE;
}

bool CStalactiteStalkerCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

bool CStalactiteStalkerCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	// (sacrificed as a cost: its last known power)
	int nX = (int)GetLastKnownPower();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		PumpCreature(pCard, -nX, -nX);
	return false;
}

//____________________________________________________________________________
//
CStarvingRevenantCard::CStarvingRevenantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Starving Revenant"), CardType::Creature, CREATURE_TYPE2(Spirit, Horror), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, surveil 2. Then for each card you put on top of your library, you draw a card and you lose 3 life.
	// Partial: only surveil 2 (the engine doesn't tell which cards were kept on top).
	AddEnterTrigger(this, &CStarvingRevenantCard::BeforeSurveil);

	// Descend 8 - Whenever you draw a card, if there are eight or more permanent cards in your graveyard, target opponent loses 1
	// life and you gain 1 life.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStarvingRevenantCard::SetDrawContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStarvingRevenantCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CStarvingRevenantCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CStarvingRevenantCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	return LciCountPermanentCardsInGraveyard(GetController()) >= 8;
}

bool CStarvingRevenantCard::BeforeDrain(CAbilityAction* pAction)
{
	if (LciCountPermanentCardsInGraveyard(pAction->GetController()) < 8)
		return false;
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		LoseLife(this, pOpponent, 1);
	GainLife(this, pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CStingingCaveCrawlerCard::CStingingCaveCrawlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stinging Cave Crawler"), CardType::Creature, CREATURE_TYPE2(Insect, Horror), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(3))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Descend 4 - Whenever this creature attacks, if there are four or more permanent cards in your graveyard, you draw a card and
	// you lose 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStingingCaveCrawlerCard::SetDescendContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStingingCaveCrawlerCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CStingingCaveCrawlerCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return LciCountPermanentCardsInGraveyard(GetController()) >= 4;
}

bool CStingingCaveCrawlerCard::BeforeDraw(CAbilityAction* pAction)
{
	if (LciCountPermanentCardsInGraveyard(pAction->GetController()) < 4)
		return true;
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSynapseNecromageCard::CSynapseNecromageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Synapse Necromage"), CardType::Creature, CREATURE_TYPE2(Fungus, Wizard), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// When this creature dies, create two 1/1 black Fungus creature tokens with "This token can't block."
	AddDiesTrigger(this, &CSynapseNecromageCard::BeforeFungus);
}

bool CSynapseNecromageCard::BeforeFungus(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), FUNGUS_A_TOKEN_NAME, FUNGUS_A_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CVitosInquisitorCard::CVitosInquisitorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vito's Inquisitor"), CardType::Creature, CREATURE_TYPE2(Vampire, Knight), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_SacrificeFilter(_T("another creature or artifact"), _T("other creatures or artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {B}, Sacrifice another creature or artifact: Put a +1/+1 counter on this creature. It gains menace until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLACK_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on this creature. It gains menace until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVitosInquisitorCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CVitosInquisitorCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	AddPlusCounter(this, 1);
	GetCreatureKeyword()->AddCantBeBlockedByOne(TRUE);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CAkalPakalFirstAmongEqualsCard::CAkalPakalFirstAmongEqualsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Akal Pakal, First Among Equals"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Advisor), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(5))
	, m_nArtifactTurn(-1)
{
	{
		// (remembers the turn an artifact entered the battlefield under your control, without triggering; partial: only while
		// this creature is on the battlefield)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAkalPakalFirstAmongEqualsCard::SetArtifactContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// At the beginning of each player's end step, if an artifact entered the battlefield under your control this turn, look at
		// the top two cards of your library. Put one of them into your hand and the other into your graveyard.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAkalPakalFirstAmongEqualsCard::SetEndStepContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAkalPakalFirstAmongEqualsCard::BeforeLook));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAkalPakalFirstAmongEqualsCard::SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nArtifactTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CAkalPakalFirstAmongEqualsCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nArtifactTurn == GetGame()->GetGameTurnNumber();
}

bool CAkalPakalFirstAmongEqualsCard::BeforeLook(CAbilityAction* pAction)
{
	LciLookTopOneToHandRestGraveyard(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CCogworkWrestlerCard::CCogworkWrestlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cogwork Wrestler"), CardType::_ArtifactCreature, CREATURE_TYPE(Gnome), nID,
		BLUE_MANA_TEXT, Power(1), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, target creature an opponent controls gets -2/-0 until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCogworkWrestlerCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CCogworkWrestlerCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -2, 0);
	return false;
}

//____________________________________________________________________________
//
CCouncilOfEchoesCard::CCouncilOfEchoesCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Council of Echoes"), CardType::Creature, CREATURE_TYPE2(Spirit, Advisor), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
{
	// Descend 4 - When this creature enters, if there are four or more permanent cards in your graveyard, return up to one target
	// nonland permanent other than this creature to its owner's hand.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CCouncilOfEchoesCard::SetDescendContext, &CCouncilOfEchoesCard::BeforeBounce,
		Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetSubjectCount(0, 1);
}

bool CCouncilOfEchoesCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return LciCountPermanentCardsInGraveyard(GetController()) >= 4;
}

bool CCouncilOfEchoesCard::BeforeBounce(CAbilityAction* pAction)
{
	if (LciCountPermanentCardsInGraveyard(pAction->GetController()) < 4)
		return false;
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CDidactEchoCard::CDidactEchoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Didact Echo"), CardType::Creature, CREATURE_TYPE2(Spirit, Cleric), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, draw a card.
	AddEnterTrigger(this, &CDidactEchoCard::BeforeDraw);

	// Descend 4 - This creature has flying as long as there are four or more permanent cards in your graveyard. (as Threshold)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+0), Life(+0), CreatureKeyword::Flying));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(NewPermanentCardComparer());
	cpAbility->SetConditionCheckZone(ZoneId::Graveyard);
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(4);
	AddAbility(cpAbility.GetPointer());
}

bool CDidactEchoCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFrilledCaveWurmCard::CFrilledCaveWurmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frilled Cave-Wurm"), CardType::Creature, CREATURE_TYPE2(Salamander, Wurm), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(5))
{
	// Descend 4 - This creature gets +2/+0 as long as there are four or more permanent cards in your graveyard. (as Threshold)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+2), Life(+0)));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(NewPermanentCardComparer());
	cpAbility->SetConditionCheckZone(ZoneId::Graveyard);
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(4);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CHermiticNautilusCard::CHermiticNautilusCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hermitic Nautilus"), CardType::_ArtifactCreature, CREATURE_TYPE(Nautilus), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {1}{U}: This creature gets +3/-3 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("This creature gets +3/-3 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHermiticNautilusCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CHermiticNautilusCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 3, -3);
	return true;
}

//____________________________________________________________________________
//
CMalcolmAlluringScoundrelCard::CMalcolmAlluringScoundrelCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Malcolm, Alluring Scoundrel"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Siren, Pirate), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Whenever Malcolm deals combat damage to a player, put a chorus counter on it. Draw a card, then discard a card. If there are
	// four or more chorus counters on Malcolm, you may cast the discarded card without paying its mana cost.
	// Partial: casting the discarded card isn't implemented.
	AddCombatDamagePlayerTrigger(this, &CMalcolmAlluringScoundrelCard::BeforeLoot);
}

bool CMalcolmAlluringScoundrelCard::BeforeLoot(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("chorus counter"), +1).ApplyTo(this);
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMaraudingBrinefangCard::CMaraudingBrinefangCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Marauding Brinefang"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(7))
	, m_Ward(this)
{
	// Ward {3}
	m_Ward.SetManaCost(_T("3"));

	// Islandcycling {2}
	AddTypeCycling(this, _T("2"), _T("Islands"));
}

//____________________________________________________________________________
//
CMerfolkCaveDiverCard::CMerfolkCaveDiverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Merfolk Cave-Diver"), CardType::Creature, CREATURE_TYPE2(Merfolk, Scout), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(4))
{
	// Whenever a creature you control explores, this creature gets +1/+0 until end of turn and can't be blocked this turn.
	AddWheneverExploresTrigger(this, &CMerfolkCaveDiverCard::BeforePump);
}

bool CMerfolkCaveDiverCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	PumpCreature(this, 1, 0);
	GetCreatureKeyword()->AddUnblockable(TRUE);
	return true;
}

//____________________________________________________________________________
//
COakenSirenCard::COakenSirenCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Oaken Siren"), CardType::_ArtifactCreature, CREATURE_TYPE2(Siren, Pirate), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {T}: Add {U}. Spend this mana only to cast an artifact spell or activate an ability of an artifact source.
	// Partial: the engine has no restricted mana (the mana can be spent on anything).
	AddTapManaAbility(this, BLUE_MANA_TEXT);
}

//____________________________________________________________________________
//
COjerPakpatiqDeepestEpochCard::COjerPakpatiqDeepestEpochCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Ojer Pakpatiq, Deepest Epoch"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(3))
{
	// Whenever you cast an instant spell from your hand, it gains rebound.
	// Not implemented: granting rebound to a spell.

	// When Ojer Pakpatiq dies, return it to the battlefield tapped and transformed under its owner's control with three time
	// counters on it.
	AddDiesTrigger(this, &COjerPakpatiqDeepestEpochCard::BeforeReturn);
}

bool COjerPakpatiqDeepestEpochCard::BeforeReturn(CAbilityAction* pAction)
{
	LciOjerReturnAsLand(this, _T("Temple of Cyclical Time"));

	// (the land object whose front face is this card)
	CZone* pBattlefield = GetOwner()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CMdfcBackFaceLandCard* pLand = dynamic_cast<CMdfcBackFaceLandCard*>(pBattlefield->GetAt(i));
		if (pLand && pLand->GetFrontFace() == this)
		{
			CCardCounterModifier(TIME_COUNTER_LCI, +3).ApplyTo(pLand);
			break;
		}
	}
	return true;
}

CTempleOfCyclicalTimeCard::CTempleOfCyclicalTimeCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceLandCard(pGame, _T("Temple of Cyclical Time"), nID)
{
	{
		// {T}: Add {U}. Remove a time counter from this land. (the counter is removed in its resolution, as Altar of the Pantheon)
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, BLUE_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTempleOfCyclicalTimeCard::BeforeRemoveCounter));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}{U}, {T}: Transform this land. Activate only if it has no time counters on it and only as a sorcery.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLUE_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("Transform this land. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTempleOfCyclicalTimeCard::BeforeTransform));
		AddPlayableIf(this, cpAbility.GetPointer(), &CTempleOfCyclicalTimeCard::CanTransform);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTempleOfCyclicalTimeCard::BeforeRemoveCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && GetCounterContainer()->GetCount(TIME_COUNTER_LCI) > 0)
		CCardCounterModifier(TIME_COUNTER_LCI, -1).ApplyTo(this);
	return true;
}

BOOL CTempleOfCyclicalTimeCard::CanTransform(BOOL bIncludeTricks)
{
	return GetFrontFace() != NULL && GetCounterContainer()->GetCount(TIME_COUNTER_LCI) == 0;
}

bool CTempleOfCyclicalTimeCard::BeforeTransform(CAbilityAction* pAction)
{
	LciOjerTransformToCreature(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRiverHeraldScoutCard::CRiverHeraldScoutCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("River Herald Scout"), CardType::Creature, CREATURE_TYPE2(Merfolk, Scout), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(2))
	, m_Explore(this)
{
	// When this creature enters, it explores.
	m_Explore.AddExploreEnterAbility();
}

//____________________________________________________________________________
//
CSageOfDaysCard::CSageOfDaysCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sage of Days"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, look at the top three cards of your library. You may put one of those cards back on top of your
	// library. Put the rest into your graveyard.
	AddEnterTrigger(this, &CSageOfDaysCard::BeforeLook);
}

bool CSageOfDaysCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = pController->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > 3)
		nCount = 3;
	if (nCount <= 0)
		return true;

	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nCount, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::PrimaryPlayer,
		CCardFilter::GetFilter(_T("cards")),
		ZoneId::Library,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CShipwreckSentryCard::CShipwreckSentryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shipwreck Sentry"), CardType::Creature, CREATURE_TYPE2(Human, Pirate), nID,
		_T("1") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// As long as an artifact entered the battlefield under your control this turn, this creature can attack as though it didn't
	// have defender. (when an artifact enters under your control, it can attack as though it didn't have defender this turn;
	// partial: only the artifacts that enter while this creature is on the battlefield)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CShipwreckSentryCard::SetArtifactContext));
	AddAbility(cpAbility.GetPointer());
}

bool CShipwreckSentryCard::SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CShipwreckSentryCard* pThis = const_cast<CShipwreckSentryCard*>(this);
	if (GetZoneId() == ZoneId::Battlefield && !pThis->GetCreatureKeyword()->CanDefenderAttack())
		pThis->GetCreatureKeyword()->AddDefenderMayAttack(TRUE);
	return false;
}

//____________________________________________________________________________
//
CSinuousBenthisaurCard::CSinuousBenthisaurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sinuous Benthisaur"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("5") BLUE_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, look at the top X cards of your library, where X is the number of Caves you control plus the
	// number of Cave cards in your graveyard. Put two of those cards into your hand and the rest on the bottom of your library in
	// a random order.
	AddEnterTrigger(this, &CSinuousBenthisaurCard::BeforeLook);
}

bool CSinuousBenthisaurCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = LciCountYourCaves(this);
	int nLibrary = pController->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > nLibrary)
		nCount = nLibrary;
	if (nCount <= 0)
		return true;
	int nPut = nCount < 2 ? nCount : 2;

	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nCount,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(nPut), MaximumValue(nPut),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::PrimaryPlayer,
		CCardFilter::GetFilter(_T("cards")),
		ZoneId::Hand,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CSpyglassSirenCard::CSpyglassSirenCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Spyglass Siren"), CardType::Creature, CREATURE_TYPE2(Siren, Pirate), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, create a Map token.
	AddEnterTrigger(this, &CSpyglassSirenCard::BeforeMap);
}

bool CSpyglassSirenCard::BeforeMap(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), MAP_TOKEN_NAME, MAP_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CStaunchCrewmateCard::CStaunchCrewmateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Staunch Crewmate"), CardType::Creature, CREATURE_TYPE2(Human, Pirate), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_RevealFilter(_T("an artifact or Pirate card"), _T("artifact or Pirate cards"),
		new OrCardComparer(new CardTypeComparer(CardType::Artifact, false), new CreatureTypeComparer(CREATURE_TYPE(Pirate), false)))
{
	// When this creature enters, look at the top four cards of your library. You may reveal an artifact or Pirate card from among
	// them and put it into your hand. Put the rest on the bottom of your library in a random order.
	AddEnterTrigger(this, &CStaunchCrewmateCard::BeforeLook);
}

bool CStaunchCrewmateCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = pController->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > 4)
		nCount = 4;
	if (nCount <= 0)
		return true;

	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nCount,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::AllPlayers,
		&m_RevealFilter,
		ZoneId::Hand,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CWaterwindScoutCard::CWaterwindScoutCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Waterwind Scout"), CardType::Creature, CREATURE_TYPE2(Merfolk, Scout), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, create a Map token.
	AddEnterTrigger(this, &CWaterwindScoutCard::BeforeMap);
}

bool CWaterwindScoutCard::BeforeMap(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), MAP_TOKEN_NAME, MAP_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CWaylayingPiratesCard::CWaylayingPiratesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Waylaying Pirates"), CardType::Creature, CREATURE_TYPE2(Human, Pirate), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, if you control an artifact, tap target artifact or creature an opponent controls and put a stun
	// counter on it.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CWaylayingPiratesCard::SetArtifactContext, &CWaylayingPiratesCard::BeforeStun,
		Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CWaylayingPiratesCard::SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return CountYourArtifacts(const_cast<CWaylayingPiratesCard*>(this)) > 0;
}

bool CWaylayingPiratesCard::BeforeStun(CAbilityAction* pAction)
{
	if (CountYourArtifacts(this) == 0)
		return false;
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
		CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
#define DINOSAUR_EGG_A_TOKEN_NAME		_T("Dinosaur Egg (A)")
#define DINOSAUR_EGG_A_TOKEN_ID			55297

//____________________________________________________________________________
//
CAbueloAncestralEchoCard::CAbueloAncestralEchoCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Abuelo, Ancestral Echo"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Spirit), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// {1}{W}{U}: Exile another target creature or artifact you control. Return it to the battlefield under its owner's control at
	// the beginning of the next end step. (as Nezahal)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT,
			new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
				new NegateCardComparer(new SpecificCardComparer(this))), FALSE));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAbueloAncestralEchoCard::BeforeFlicker));
	AddAbility(cpAbility.GetPointer());
}

bool CAbueloAncestralEchoCard::BeforeFlicker(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Exile || pCard->GetCardType().IsToken())
		return false;

	CMoveCardModifier* pReturn = new CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others);
	CScheduledCardModifier pModifier = CScheduledCardModifier(GetGame(), pReturn,
		TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
	pModifier.ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CAkawalliTheSeethingTowerCard::CAkawalliTheSeethingTowerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Akawalli, the Seething Tower"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Fungus), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Descend 4 - As long as there are four or more permanent cards in your graveyard, Akawalli gets +2/+2 and has trample.
	// Descend 8 - As long as there are eight or more permanent cards in your graveyard, Akawalli gets an additional +2/+2 and can't
	// be blocked by more than one creature. (as Threshold)
	int values[] = { 4, 8 };
	CreatureKeyword keywords[] = { CreatureKeyword::Trample, CreatureKeyword::CantBeBlockedByMultiple };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+2), Life(+2), keywords[i]));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(NewPermanentCardComparer());
		cpAbility->SetConditionCheckZone(ZoneId::Graveyard);
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(values[i]);
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CAmaliaBenavidesAguirreCard::CAmaliaBenavidesAguirreCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Amalia Benavides Aguirre"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Scout), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
	, m_Ward(this)
{
	// Ward-Pay 3 life.
	m_Ward.SetLifeCost(3);

	// Whenever you gain life, Amalia Benavides Aguirre explores. Then destroy all other creatures if its power is exactly 20.
	// (as Ajani's Pridemate)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAmaliaBenavidesAguirreCard::SetLifeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAmaliaBenavidesAguirreCard::BeforeExplore));
	AddAbility(cpAbility.GetPointer());
}

bool CAmaliaBenavidesAguirreCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer,
	Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife;
}

bool CAmaliaBenavidesAguirreCard::BeforeExplore(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CExploreSupport::Explore(this);
	if (GetZoneId() == ZoneId::Battlefield && (int)GetPower() == 20)
	{
		CCountedCardContainer creatures;
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			if (creatures.GetAt(i) != this)
				DestroyPermanent(creatures.GetAt(i), pAction->GetController());
	}
	return true;
}

//____________________________________________________________________________
//
CAnimPakalThousandthMoonCard::CAnimPakalThousandthMoonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Anim Pakal, Thousandth Moon"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, Power(1), Life(2))
{
	// Whenever you attack with one or more non-Gnome creatures, put a +1/+1 counter on Anim Pakal, then create X 1/1 colorless Gnome
	// artifact creature tokens that are tapped and attacking, where X is the number of +1/+1 counters on Anim Pakal.
	// Partial: the tokens enter tapped but not attacking (a token can't enter attacking).
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CAnimPakalThousandthMoonCard::SetAttackContext,
		&CAnimPakalThousandthMoonCard::BeforeGnomes);
}

bool CAnimPakalThousandthMoonCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	CreatureTypeComparer gnome(CREATURE_TYPE(Gnome), false);
	for (int i = 0; i < attackers.GetSize(); ++i)
		if (!gnome(attackers.GetAt(i)))
			return true;
	return false;
}

bool CAnimPakalThousandthMoonCard::BeforeGnomes(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	AddPlusCounter(this, 1);
	int nX = GetCounterContainer()->GetCount(_T("+1/+1"));
	if (nX <= 0)
		return true;
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), GNOME_TOKEN_NAME, GNOME_TOKEN_ID, nX, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CBartolomeDelPresidioCard::CBartolomeDelPresidioCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bartolome del Presidio"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Knight), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(1))
	, m_SacrificeFilter(_T("another creature or artifact"), _T("other creatures or artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Sacrifice another creature or artifact: Put a +1/+1 counter on Bartolome del Presidio.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on this creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBartolomeDelPresidioCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CBartolomeDelPresidioCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CCaparoctiSunbornCard::CCaparoctiSunbornCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Caparocti Sunborn"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CCaparoctiSunbornCard::OnSelected))
	, m_Discover(this)
{
	// Whenever Caparocti Sunborn attacks, you may tap two untapped artifacts and/or creatures you control. If you do, discover 3.
	AddSelfAttackTrigger(this, &CCaparoctiSunbornCard::BeforeTap, true);
}

bool CCaparoctiSunbornCard::BeforeTap(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CardTypeComparer artifactOrCreature(CardType::Artifact | CardType::Creature, false);
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!artifactOrCreature(pCard) || pCard->GetOrientation()->IsTapped())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Tap %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.size() < 2)
		return true;
	m_Selection.AddSelectionRequest(entries, 2, 2, this, pController);
	return true;
}

void CCaparoctiSunbornCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nTapped = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard && pCard->GetZoneId() == ZoneId::Battlefield && !pCard->GetOrientation()->IsTapped())
		{
			CCardOrientationModifier(TRUE).ApplyTo(pCard);
			++nTapped;
		}
	}
	if (nTapped == 2)
		m_Discover.Discover(3);
}

//____________________________________________________________________________
//
CCaptainStormCosmiumRaiderCard::CCaptainStormCosmiumRaiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Captain Storm, Cosmium Raider"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Pirate), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
{
	// Whenever an artifact you control enters, put a +1/+1 counter on target Pirate you control.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Pirate), false));
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCaptainStormCosmiumRaiderCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CCaptainStormCosmiumRaiderCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(pAction->GetAssociatedCard(), 1);
	return false;
}

//____________________________________________________________________________
//
CCartographersCompanionCard::CCartographersCompanionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cartographer's Companion"), CardType::_ArtifactCreature, CREATURE_TYPE(Gnome), nID,
		_T("3"), Power(2), Life(1))
{
	// When this creature enters, create a Map token.
	AddEnterTrigger(this, &CCartographersCompanionCard::BeforeMap);
}

bool CCartographersCompanionCard::BeforeMap(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), MAP_TOKEN_NAME, MAP_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCompassGnomeCard::CCompassGnomeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Compass Gnome"), CardType::_ArtifactCreature, CREATURE_TYPE(Gnome), nID,
		_T("2"), Power(2), Life(1))
	, m_SearchFilter(_T("a basic land card or Cave card"), _T("basic land cards or Cave cards"),
		new OrCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Cave, false)))
{
	// When this creature enters, you may search your library for a basic land card or Cave card, reveal it, then shuffle and put
	// that card on top.
	AddEnterTrigger(this, &CCompassGnomeCard::BeforeSearch, true);
}

bool CCompassGnomeCard::BeforeSearch(CAbilityAction* pAction)
{
	// (as SearchToHand: the card is found, the library is shuffled and the card goes on top)
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer cards;
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer, &cards);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::AllPlayers,
		&m_SearchFilter,
		ZoneId::Hand,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);
	pController->GetZoneById(ZoneId::Library)->Shuffle();
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Library, TRUE, MoveType::Others, pController).ApplyTo(cards.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CDeepfathomEchoCard::CDeepfathomEchoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Deepfathom Echo"), CardType::Creature, CREATURE_TYPE2(Merfolk, Spirit), nID,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
{
	// At the beginning of combat on your turn, this creature explores. Then you may have it become a copy of another creature you
	// control until end of turn.
	// Partial: the copy isn't implemented.
	AddStepTrigger<CDeepfathomEchoCard>(this, NodeId::BeginningOfCombatStep, false, NULL, &CDeepfathomEchoCard::BeforeExplore);
}

bool CDeepfathomEchoCard::BeforeExplore(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CExploreSupport::Explore(this);
	return true;
}

//____________________________________________________________________________
//
CDigsiteConservatorCard::CDigsiteConservatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Digsite Conservator"), CardType::_ArtifactCreature, CREATURE_TYPE(Gnome), nID,
		_T("2"), Power(2), Life(1))
	, m_Discover(this)
{
	{
		// Sacrifice this creature: Exile up to four target cards from a single graveyard. Activate only as a sorcery.
		// (partial: the cards can be from different graveyards)
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new TrueCardComparer, FALSE));
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting()->SetSubjectCount(0, 4);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDigsiteConservatorCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// When this creature dies, you may pay {4}. If you do, discover 4.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetResolutionCost(_T("4"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDigsiteConservatorCard::BeforeDiscover));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDigsiteConservatorCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	return false;
}

bool CDigsiteConservatorCard::BeforeDiscover(CAbilityAction* pAction)
{
	m_Discover.Discover(4);
	return true;
}

//____________________________________________________________________________
//
CDisruptorWanderglyphCard::CDisruptorWanderglyphCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Disruptor Wanderglyph"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("4"), Power(3), Life(4))
{
	// Whenever this creature attacks, exile target card from an opponent's graveyard.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CDisruptorWanderglyphCard::BeforeExile, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CDisruptorWanderglyphCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CHoverstonePilgrimCard::CHoverstonePilgrimCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Hoverstone Pilgrim"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("5"), Power(2), Life(5))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// {2}: Put target card from a graveyard on the bottom of its owner's library.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new TrueCardComparer, FALSE));
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHoverstonePilgrimCard::BeforeBottom));
	AddAbility(cpAbility.GetPointer());
}

bool CHoverstonePilgrimCard::BeforeBottom(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pCard->GetOwner());
		pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CItzquinthFirstbornOfGishathCard::CItzquinthFirstbornOfGishathCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Itzquinth, Firstborn of Gishath"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Dinosaur), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CItzquinthFirstbornOfGishathCard::OnSelected))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// When Itzquinth enters, you may pay {2}. When you do, target Dinosaur you control deals damage equal to its power to another
	// target creature.
	// Partial: the creature is targeted; the Dinosaur you control is chosen as the ability resolves.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("2"));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CItzquinthFirstbornOfGishathCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CItzquinthFirstbornOfGishathCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	CreatureTypeComparer dinosaur(CREATURE_TYPE(Dinosaur), false);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		if (pCard == pTarget || !dinosaur(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("%s deals damage"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pTarget);
	return false;
}

void CItzquinthFirstbornOfGishathCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTarget = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCreatureCard* pDinosaur = dynamic_cast<CCreatureCard*>((CCard*)it->dwContext);
		if (it->bSelected && pDinosaur && pDinosaur->GetZoneId() == ZoneId::Battlefield && pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreature(pDinosaur, pTarget, (int)pDinosaur->GetPower());
	}
}

//____________________________________________________________________________
//
CKutzilMalametExemplarCard::CKutzilMalametExemplarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kutzil, Malamet Exemplar"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Cat, Warrior), nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
	, m_DuringYourTurn(this)
	, m_nTurn(-1)
{
	{
		// Your opponents can't cast spells during your turn. (as Gaddock Teeg)
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::CantPlaySpells, (int)CCardFilter::GetFilter(_T("cards"))));
		cpAbility->SetAffectOpponentsOnly();
		m_DuringYourTurn.Add(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
		m_DuringYourTurn.AddTurnTriggers();
	}
	{
		// Whenever one or more creatures you control each with power greater than its base power deals combat damage to a player,
		// draw a card. (partial: the base power is the printed power; once each turn)
		counted_ptr<DamageTriggeredAbility> cpAbility(::CreateObject<DamageTriggeredAbility>(this));
		cpAbility->SetOptionalType(DamageTriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(DamageTriggeredAbility::ContextFunction(this, &CKutzilMalametExemplarCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKutzilMalametExemplarCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKutzilMalametExemplarCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pFromCard);
	if (!pCreature || pCreature->GetPower() <= pCreature->GetPrintedPower())
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nTurn == nTurn)
		return false;
	m_nTurn = nTurn;
	return true;
}

bool CKutzilMalametExemplarCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CPalanisHatcherCard::CPalanisHatcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Palani's Hatcher"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("3") RED_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(3))
	, m_EggFilter(_T("an Egg"), _T("Eggs"),
		new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Egg), false)))
{
	{
		// Other Dinosaurs you control have haste.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Dinosaur), false),
					new NegateCardComparer(new SpecificCardComparer(this))),
				Power(+0), Life(+0), CreatureKeyword::Haste));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature enters, create two 0/1 green Dinosaur Egg creature tokens.
	AddEnterTrigger(this, &CPalanisHatcherCard::BeforeEggs);

	// At the beginning of combat on your turn, if you control one or more Eggs, sacrifice an Egg, then create a 3/3 green Dinosaur
	// creature token.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CPalanisHatcherCard::SetEggContext, &CPalanisHatcherCard::BeforeHatch);
}

bool CPalanisHatcherCard::BeforeEggs(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), DINOSAUR_EGG_A_TOKEN_NAME, DINOSAUR_EGG_A_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return true;
}

bool CPalanisHatcherCard::SetEggContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_EggFilter.CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0;
}

bool CPalanisHatcherCard::BeforeHatch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = m_EggFilter.CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return true;
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_EggFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (m_EggFilter.CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
		CTokenCreationModifier(GetGame(), DINOSAUR_D_TOKEN_NAME, DINOSAUR_D_TOKEN_ID, 1).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CSaheeliTheSunsBrillianceCard::CSaheeliTheSunsBrillianceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Saheeli, the Sun's Brilliance"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Artificer), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
{
	// {U}{R}, {T}: Create a token that's a copy of another target creature or artifact you control, except it's an artifact in
	// addition to its other types. It gains haste. Sacrifice it at the beginning of the next end step. (as Kiki-Jiki)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, BLUE_MANA_TEXT RED_MANA_TEXT,
			new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
				new NegateCardComparer(new SpecificCardComparer(this))), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSaheeliTheSunsBrillianceCard::BeforeCopy));
	AddAbility(cpAbility.GetPointer());
}

bool CSaheeliTheSunsBrillianceCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCountedCardContainer tokens;
	CCreatureKeywordModifier* pHaste = new CCreatureKeywordModifier();
	pHaste->GetModifier().SetOneTurnOnly(FALSE);
	pHaste->GetModifier().SetToAdd(CreatureKeyword::Haste);
	CCardCopyModifier pCopy = CCardCopyModifier(GetGame(), pCard, NULL, pHaste, &tokens);
	pCopy.ApplyTo(pCard);

	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardTypeModifier(CardType::Artifact).ApplyTo(tokens.GetAt(i));

	CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &tokens).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CScamperingSurveyorCard::CScamperingSurveyorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scampering Surveyor"), CardType::_ArtifactCreature, CREATURE_TYPE(Gnome), nID,
		_T("4"), Power(3), Life(2))
	, m_SearchFilter(_T("a basic land card or Cave card"), _T("basic land cards or Cave cards"),
		new OrCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Cave, false)))
{
	// When this creature enters, search your library for a basic land card or Cave card, put it onto the battlefield tapped, then
	// shuffle.
	AddEnterTrigger(this, &CScamperingSurveyorCard::BeforeSearch);
}

bool CScamperingSurveyorCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_SearchFilter, TRUE);
	return true;
}

//____________________________________________________________________________
//
CSovereignOkinecAhauCard::CSovereignOkinecAhauCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sovereign Okinec Ahau"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Cat, Noble), nID,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(4))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// Whenever Sovereign Okinec Ahau attacks, for each creature you control with power greater than that creature's base power, put
	// a number of +1/+1 counters on that creature equal to the difference. (partial: the base power is the printed power)
	AddSelfAttackTrigger(this, &CSovereignOkinecAhauCard::BeforeCounters);
}

bool CSovereignOkinecAhauCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (!pCreature)
			continue;
		int nDifference = (int)pCreature->GetPower() - (int)pCreature->GetPrintedPower();
		if (nDifference > 0)
			AddPlusCounter(pCreature, nDifference);
	}
	return true;
}

//____________________________________________________________________________
//
CTheAncientOneCard::CTheAncientOneCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("The Ancient One"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Spirit, God), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(8), Life(8))
{
	{
		// Descend 8 - The Ancient One can't attack or block unless there are eight or more permanent cards in your graveyard.
		// (as Lovestruck Beast)
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new LciGraveyardBelowComparer(8)),
				Power(+0), Life(+0), CreatureKeyword::CantAttack | CreatureKeyword::CantBlock));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}{U}{B}: Draw a card, then discard a card. When you discard a card this way, target player mills cards equal to its mana
		// value. (partial: the player is targeted as the ability is activated)
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT, new FalseCardComparer, TRUE));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheAncientOneCard::BeforeLoot));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTheAncientOneCard::BeforeLoot(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	if (pHand->GetSize() == 0)
		return false;

	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nBefore = pGraveyard->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pGraveyard->GetSize() <= nBefore)
		return false;

	CCard* pDiscarded = pGraveyard->GetAt(pGraveyard->GetSize() - 1);
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	int nManaValue = (int)pDiscarded->GetConvertedManaCost();
	if (pPlayer && nManaValue > 0)
		Mill(pPlayer, nManaValue);
	return false;
}

//____________________________________________________________________________
//
CTheMycotyrantCard::CTheMycotyrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("The Mycotyrant"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elder, Fungus), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(0), Life(0))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// The Mycotyrant's power and toughness are each equal to the number of creatures you control that are Fungi and/or Saprolings.
	// (as Tishana)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield,
			new AndCardComparer(new AnyCreatureComparer,
				new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Fungus), false),
					new CreatureTypeComparer(CREATURE_TYPE(Saproling), false)))));
	AddAbility(cpAbility.GetPointer());

	// At the beginning of your end step, create X 1/1 black Fungus creature tokens with "This token can't block," where X is the
	// number of times you descended this turn.
	AddStepTrigger<CTheMycotyrantCard>(this, NodeId::EndStep, false, NULL, &CTheMycotyrantCard::BeforeFungus);
}

bool CTheMycotyrantCard::BeforeFungus(CAbilityAction* pAction)
{
	int nX = pAction->GetController()->GetDescendedThisTurn();
	if (nX > 0)
		CTokenCreationModifier(GetGame(), FUNGUS_A_TOKEN_NAME, FUNGUS_A_TOKEN_ID, nX).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CThreefoldThunderhulkCard::CThreefoldThunderhulkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Threefold Thunderhulk"), CardType::_ArtifactCreature, CREATURE_TYPE(Gnome), nID,
		_T("7"), Power(0), Life(0))
	, m_SacrificeFilter(_T("another artifact"), _T("other artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact, false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// This creature enters with three +1/+1 counters on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 3, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Whenever this creature enters or attacks, create a number of 1/1 colorless Gnome artifact creature tokens equal to its power.
	AddEnterTrigger(this, &CThreefoldThunderhulkCard::BeforeGnomes);
	AddSelfAttackTrigger(this, &CThreefoldThunderhulkCard::BeforeGnomes);

	// {2}, Sacrifice another artifact: Put a +1/+1 counter on this creature.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on this creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThreefoldThunderhulkCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CThreefoldThunderhulkCard::BeforeGnomes(CAbilityAction* pAction)
{
	int nPower = GetZoneId() == ZoneId::Battlefield ? (int)GetPower() : (int)GetLastKnownPower();
	if (nPower > 0)
		CTokenCreationModifier(GetGame(), GNOME_TOKEN_NAME, GNOME_TOKEN_ID, nPower).ApplyTo(pAction->GetController());
	return true;
}

bool CThreefoldThunderhulkCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CUchbenbakTheGreatMistakeCard::CUchbenbakTheGreatMistakeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Uchbenbak, the Great Mistake"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Skeleton, Horror), nID,
		_T("3") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(4))
{
	// Vigilance, menace
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Descend 8 - {4}{U}{B}: Return this card from your graveyard to the battlefield with a finality counter on it. Activate only if
	// there are eight or more permanent cards in your graveyard and only as a sorcery. (as Jungle Creeper)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") BLUE_MANA_TEXT BLACK_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to the battlefield. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUchbenbakTheGreatMistakeCard::BeforeReturn));
	AddPlayableIf(this, cpAbility.GetPointer(), &CUchbenbakTheGreatMistakeCard::CanReturn);
	AddAbility(cpAbility.GetPointer());
}

BOOL CUchbenbakTheGreatMistakeCard::CanReturn(BOOL bIncludeTricks)
{
	return GetZoneId() == ZoneId::Graveyard && LciCountPermanentCardsInGraveyard(GetController()) >= 8;
}

bool CUchbenbakTheGreatMistakeCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return true;
	LciReturnFromGraveyard(this, pAction->GetController(), FALSE);
	LciAddFinality(this);
	return true;
}

//____________________________________________________________________________
//
CVitoFanaticOfAclazotzCard::CVitoFanaticOfAclazotzCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Vito, Fanatic of Aclazotz"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Demon), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
	, m_nTurn(-1)
	, m_nResolved(0)
{
	// Whenever you sacrifice another permanent, you gain 2 life if this is the first time this ability has resolved this turn. If
	// it's the second time, each opponent loses 2 life. If it's the third time, create a 4/3 white and black Vampire Demon creature
	// token with flying.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVitoFanaticOfAclazotzCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVitoFanaticOfAclazotzCard::BeforeResolve));
	AddAbility(cpAbility.GetPointer());
}

bool CVitoFanaticOfAclazotzCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && moveType == MoveType::Sacrifice;
}

bool CVitoFanaticOfAclazotzCard::BeforeResolve(CAbilityAction* pAction)
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nTurn != nTurn)
	{
		m_nTurn = nTurn;
		m_nResolved = 0;
	}
	++m_nResolved;

	CPlayer* pController = pAction->GetController();
	if (m_nResolved == 1)
		GainLife(this, pController, 2);
	else if (m_nResolved == 2)
	{
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			if (GetGame()->GetPlayer(ip) != pController)
				LoseLife(this, GetGame()->GetPlayer(ip), 2);
	}
	else if (m_nResolved == 3)
		CTokenCreationModifier(GetGame(), VAMPIRE_DEMON_A_TOKEN_NAME, VAMPIRE_DEMON_A_TOKEN_ID, 1).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CZoyowaLavaTongueCard::CZoyowaLavaTongueCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zoyowa Lava-Tongue"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Goblin, Warlock), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CZoyowaLavaTongueCard::OnSelected))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// At the beginning of your end step, if you descended this turn, each opponent may discard a card or sacrifice a permanent of
	// their choice. Zoyowa deals 3 damage to each opponent who didn't. (as Demanding Dragon)
	AddStepTrigger(this, NodeId::EndStep, false, &CZoyowaLavaTongueCard::SetDescendContext, &CZoyowaLavaTongueCard::BeforePunish);
}

bool CZoyowaLavaTongueCard::SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->HasDescended() == TRUE;
}

bool CZoyowaLavaTongueCard::BeforePunish(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;

		std::vector<SelectionEntry> entries;
		if (pOpponent->GetZoneById(ZoneId::Hand)->GetSize() > 0)
		{
			SelectionEntry discard;
			discard.dwContext = 1;
			discard.strText = _T("Discard a card");
			entries.push_back(discard);
		}
		if (pOpponent->GetZoneById(ZoneId::Battlefield)->GetSize() > 0)
		{
			SelectionEntry sacrifice;
			sacrifice.dwContext = 2;
			sacrifice.strText = _T("Sacrifice a permanent");
			entries.push_back(sacrifice);
		}
		SelectionEntry damage;
		damage.dwContext = 3;
		damage.strText.Format(_T("%s deals 3 damage to you"), GetCardName(TRUE));
		entries.push_back(damage);
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pOpponent);
	}
	return true;
}

void CZoyowaLavaTongueCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard,
				MoveType::Discard);
		else if (it->dwContext == 2)
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("permanents")),
				ZoneId::Graveyard, MoveType::Sacrifice);
		else
			DealDamageToPlayer(this, pSelectionPlayer, 3);
	}
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CMalametScytheCard::CMalametScytheCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Malamet Scythe"), CardType::Null, nID, _T("2") GREEN_MANA_TEXT)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Equipped creature gets +2/+2. Equip {4}
	AddSimpleEquip(this, _T("4"), 2, 2, CreatureKeyword::Null);

	// When this Equipment enters, attach it to target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMalametScytheCard::BeforeAttach, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CMalametScytheCard::BeforeAttach(CAbilityAction* pAction)
{
	CCard* pCreature = pAction->GetAssociatedCard();
	if (pCreature && pCreature->GetController() == GetController())
		AttachEquipment(this, pCreature);
	return false;
}

//____________________________________________________________________________
//
