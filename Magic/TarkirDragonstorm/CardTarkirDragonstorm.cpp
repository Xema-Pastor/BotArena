#include "stdafx.h"
#include "CardTarkirDragonstorm.h"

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


BOOL CColorMaskCondition::IsPlayable(BOOL bIncludeTricks)
{
	return GetColorsAmongPermanents(m_pCard->GetController()) == m_nMask;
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


CSnowDualBase::CSnowDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strMana1, LPCTSTR strMana2)
	: CNonbasicLandCard(pGame, strCardName, nID, CardType::NonbasicLand | CardType::Snow | landTypes)
{
	// ({T}: Add {C1} or {C2}.)
	AddTapManaAbility(this, strMana1);
	AddTapManaAbility(this, strMana2);

	// This land enters tapped.
	SetIntoPlayTapped();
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
		DEFINE_CARD(CCoriMountainMonasteryCard);
		DEFINE_CARD(CDalkovanEncampmentCard);
		DEFINE_CARD(CGreatArashinCityCard);
		DEFINE_CARD(CKishlaVillageCard);
		DEFINE_CARD(CMaelstromoftheSpiritDragonCard);
		DEFINE_CARD(CMistriseVillageCard);
		DEFINE_CARD(CElspethStormSlayerCard);
		DEFINE_CARD(CUginEyeoftheStormsCard);
		DEFINE_CARD(CAggressiveNegotiationsCard);
		DEFINE_CARD(CChanneledDragonfireCard);
		DEFINE_CARD(CDeathBegetsLifeCard);
		DEFINE_CARD(CDefibrillatingCurrentCard);
		DEFINE_CARD(CDragonclawStrikeCard);
		DEFINE_CARD(CGlacialDragonhuntCard);
		DEFINE_CARD(CKnockoutManeuverCard);
		DEFINE_CARD(CLieinWaitCard);
		DEFINE_CARD(CMammothBellowCard);
		DEFINE_CARD(CMoltenExhaleCard);
		DEFINE_CARD(CNaturesRhythmCard);
		DEFINE_CARD(CPerennationCard);
		DEFINE_CARD(CRiteofRenewalCard);
		DEFINE_CARD(CRiverwheelSweepCard);
		DEFINE_CARD(CRoamersRoutineCard);
		DEFINE_CARD(CSaltRoadSkirmishCard);
		DEFINE_CARD(CStrategicBetrayalCard);
		DEFINE_CARD(CSynchronizedChargeCard);
		DEFINE_CARD(CUnendingWhisperCard);
		DEFINE_CARD(CUnitedBattlefrontCard);
		DEFINE_CARD(CUrenisRebuffCard);
		DEFINE_CARD(CWildRideCard);
		DEFINE_CARD(CWinternightStoriesCard);
		DEFINE_CARD(CWorthyCostCard);
		DEFINE_CARD(CAleshasLegacyCard);
		DEFINE_CARD(CAuroralProcessionCard);
		DEFINE_CARD(CBewilderingBlizzardCard);
		DEFINE_CARD(CCausticExhaleCard);
		DEFINE_CARD(CCoordinatedManeuverCard);
		DEFINE_CARD(CCruelTruthsCard);
		DEFINE_CARD(CDesperateMeasuresCard);
		DEFINE_CARD(CDispellingExhaleCard);
		DEFINE_CARD(CDragonsPreyCard);
		DEFINE_CARD(CDutyBeyondDeathCard);
		DEFINE_CARD(CFocustheMindCard);
		DEFINE_CARD(CFrontlineRushCard);
		DEFINE_CARD(CHeritageReclamationCard);
		DEFINE_CARD(CInevitableDefeatCard);
		DEFINE_CARD(CJeskaiRevelationCard);
		DEFINE_CARD(CKinTreeSeveranceCard);
		DEFINE_CARD(CLightfootTechniqueCard);
		DEFINE_CARD(CNarsetsRebukeCard);
		DEFINE_CARD(COsseousExhaleCard);
		DEFINE_CARD(COverwhelmingSurgeCard);
		DEFINE_CARD(CPiercingExhaleCard);
		DEFINE_CARD(CRakshasasBargainCard);
		DEFINE_CARD(CRallytheMonasteryCard);
		DEFINE_CARD(CRebelliousStrikeCard);
		DEFINE_CARD(CRiverwalkTechniqueCard);
		DEFINE_CARD(CSarkhansResolveCard);
		DEFINE_CARD(CSeizeOpportunityCard);
		DEFINE_CARD(CSpectralDenialCard);
		DEFINE_CARD(CWailofWarCard);
		DEFINE_CARD(CAllOutAssaultCard);
		DEFINE_CARD(CAwakentheHonoredDeadCard);
		DEFINE_CARD(CBarrensteppeSiegeCard);
		DEFINE_CARD(CBreachingDragonstormCard);
		DEFINE_CARD(CCalltheSpiritDragonsCard);
		DEFINE_CARD(CCorrodingDragonstormCard);
		DEFINE_CARD(CDragonbackAssaultCard);
		DEFINE_CARD(CEncroachingDragonstormCard);
		DEFINE_CARD(CFireRimFormCard);
		DEFINE_CARD(CFreshStartCard);
		DEFINE_CARD(CFrostcliffSiegeCard);
		DEFINE_CARD(CGlacierwoodSiegeCard);
		DEFINE_CARD(CHollowmurkSiegeCard);
		DEFINE_CARD(CRediscovertheWayCard);
		DEFINE_CARD(CReverberatingSummonsCard);
		DEFINE_CARD(CRevivaloftheAncestorsCard);
		DEFINE_CARD(CRingingStrikeMasteryCard);
		DEFINE_CARD(CRoarofEndlessSongCard);
		DEFINE_CARD(CRoilingDragonstormCard);
		DEFINE_CARD(CSmileatDeathCard);
		DEFINE_CARD(CStaticSnareCard);
		DEFINE_CARD(CStillnessinMotionCard);
		DEFINE_CARD(CStormplainDetainmentCard);
		DEFINE_CARD(CTeemingDragonstormCard);
		DEFINE_CARD(CTheSibsigCeremonyCard);
		DEFINE_CARD(CThunderofUnityCard);
		DEFINE_CARD(CWarEffortCard);
		DEFINE_CARD(CWindcragSiegeCard);
		DEFINE_CARD(CWingspanStrideCard);
		DEFINE_CARD(CAbzanMonumentCard);
		DEFINE_CARD(CCoriSteelCutterCard);
		DEFINE_CARD(CDragonbroodsRelicCard);
		DEFINE_CARD(CDragonfireBladeCard);
		DEFINE_CARD(CDragonstormGlobeCard);
		DEFINE_CARD(CEssenceAnchorCard);
		DEFINE_CARD(CHerdHeirloomCard);
		DEFINE_CARD(CJeskaiMonumentCard);
		DEFINE_CARD(CMarduMonumentCard);
		DEFINE_CARD(CMoxJasperCard);
		DEFINE_CARD(CStormbeaconBladeCard);
		DEFINE_CARD(CSultaiMonumentCard);
		DEFINE_CARD(CTemurMonumentCard);
		DEFINE_CARD(CAnafenzaUnyieldingLineageCard);
		DEFINE_CARD(CArashinSunshieldCard);
		DEFINE_CARD(CBearerofGloryCard);
		DEFINE_CARD(CClarionConquerorCard);
		DEFINE_CARD(CDalkovanPackbeastsCard);
		DEFINE_CARD(CDescendantofStormsCard);
		DEFINE_CARD(CDragonbackLancerCard);
		DEFINE_CARD(CFortressKinGuardCard);
		DEFINE_CARD(CFuriousForebearCard);
		DEFINE_CARD(CLoxodonBattlePriestCard);
		DEFINE_CARD(CMarduDevoteeCard);
		DEFINE_CARD(CPoisedPractitionerCard);
		DEFINE_CARD(CRilingDawnbreakerCard);
		DEFINE_CARD(CSageoftheSkiesCard);
		DEFINE_CARD(CSaltRoadPackbeastCard);
		DEFINE_CARD(CStarryEyedSkyriderCard);
		DEFINE_CARD(CSunpearlKirinCard);
		DEFINE_CARD(CTempestHawkCard);
		DEFINE_CARD(CTwinmawStormbroodCard);
		DEFINE_CARD(CVoiceofVictoryCard);
		DEFINE_CARD(CWayspeakerBodyguardCard);
		DEFINE_CARD(CAinokWayfarerCard);
		DEFINE_CARD(CAttunedHunterCard);
		DEFINE_CARD(CBloomvineRegentCard);
		DEFINE_CARD(CChampionofDusanCard);
		DEFINE_CARD(CDisruptiveStormbroodCard);
		DEFINE_CARD(CDragonSniperCard);
		DEFINE_CARD(CDusyutEarthcarverCard);
		DEFINE_CARD(CFormationBreakerCard);
		DEFINE_CARD(CInspiritedVanguardCard);
		DEFINE_CARD(CKrotiqNestguardCard);
		DEFINE_CARD(CLasydProwlerCard);
		DEFINE_CARD(CRainveilRejuvenatorCard);
		DEFINE_CARD(CSageoftheFangCard);
		DEFINE_CARD(CSaguPummelerCard);
		DEFINE_CARD(CSaguWildlingCard);
		DEFINE_CARD(CSultaiDevoteeCard);
		DEFINE_CARD(CSurrakElusiveHunterCard);
		DEFINE_CARD(CTradeRouteEnvoyCard);
		DEFINE_CARD(CTravelingBotanistCard);
		DEFINE_CARD(CUndergrowthLeopardCard);
		DEFINE_CARD(CWardenoftheGroveCard);
		DEFINE_CARD(CDevotedDuelistCard);
		DEFINE_CARD(CEquilibriumAdeptCard);
		DEFINE_CARD(CFleetingEffigyCard);
		DEFINE_CARD(CIridescentTigerCard);
		DEFINE_CARD(CJeskaiDevoteeCard);
		DEFINE_CARD(CMagmaticHellkiteCard);
		DEFINE_CARD(CMeticulousArtisanCard);
		DEFINE_CARD(CRescueLeopardCard);
		DEFINE_CARD(CRunescaleStormbroodCard);
		DEFINE_CARD(CSarkhanDragonAscendantCard);
		DEFINE_CARD(CShockBrigadeCard);
		DEFINE_CARD(CShockingSharpshooterCard);
		DEFINE_CARD(CStadiumHeadlinerCard);
		DEFINE_CARD(CStormscaleScionCard);
		DEFINE_CARD(CStormshriekFeralCard);
		DEFINE_CARD(CSummitIntimidatorCard);
		DEFINE_CARD(CSunsetStrikemasterCard);
		DEFINE_CARD(CTersaLightshatterCard);
		DEFINE_CARD(CUnderfootUnderdogsCard);
		DEFINE_CARD(CUnsparingBoltcasterCard);
		DEFINE_CARD(CZurgosVanguardCard);
		DEFINE_CARD(CAbzanDevoteeCard);
		DEFINE_CARD(CAdornedCrocodileCard);
		DEFINE_CARD(CAlchemistsAssistantCard);
		DEFINE_CARD(CAvengeroftheFallenCard);
		DEFINE_CARD(CDeltaBloodfliesCard);
		DEFINE_CARD(CFeralDeathgorgerCard);
		DEFINE_CARD(CGurmagRakshasaCard);
		DEFINE_CARD(CHundredBattleVeteranCard);
		DEFINE_CARD(CKinTreeNurturerCard);
		DEFINE_CARD(CKrumarInitiateCard);
		DEFINE_CARD(CNightbladeBrigadeCard);
		DEFINE_CARD(CPurgingStormbroodCard);
		DEFINE_CARD(CQarsiRevenantCard);
		DEFINE_CARD(CRotCurseRakshasaCard);
		DEFINE_CARD(CSandskitterOutriderCard);
		DEFINE_CARD(CScavengerRegentCard);
		DEFINE_CARD(CSidisiRegentoftheMireCard);
		DEFINE_CARD(CSinkholeSurveyorCard);
		DEFINE_CARD(CUnburiedEarthcarverCard);
		DEFINE_CARD(CUnrootedAncestorCard);
		DEFINE_CARD(CVeneratedStormsingerCard);
		DEFINE_CARD(CYathanTombguardCard);
		DEFINE_CARD(CAegisSculptorCard);
		DEFINE_CARD(CAgentofKotisCard);
		DEFINE_CARD(CAmblingStormshellCard);
		DEFINE_CARD(CConstrictorSageCard);
		DEFINE_CARD(CDirgurIslandDragonCard);
		DEFINE_CARD(CDragonologistCard);
		DEFINE_CARD(CDragonstormForecasterCard);
		DEFINE_CARD(CHighspireBellRingerCard);
		DEFINE_CARD(CHumblingElderCard);
		DEFINE_CARD(CIceridgeSerpentCard);
		DEFINE_CARD(CKishlaTrawlersCard);
		DEFINE_CARD(CMarangRiverRegentCard);
		DEFINE_CARD(CSibsigAppraiserCard);
		DEFINE_CARD(CSnowmeltStagCard);
		DEFINE_CARD(CTemurDevoteeCard);
		DEFINE_CARD(CVeteranIceClimberCard);
		DEFINE_CARD(CWhirlwingStormbroodCard);
		DEFINE_CARD(CWingbladeDiscipleCard);
		DEFINE_CARD(CArmamentDragonCard);
		DEFINE_CARD(CBetorKintoAllCard);
		DEFINE_CARD(CBoneCairnButcherCard);
		DEFINE_CARD(CCoriMountainStalwartCard);
		DEFINE_CARD(CEffortlessMasterCard);
		DEFINE_CARD(CEshkiDragonclawCard);
		DEFINE_CARD(CFangkeepersFamiliarCard);
		DEFINE_CARD(CFelotharDawnoftheAbzanCard);
		DEFINE_CARD(CFlameholdGrapplerCard);
		DEFINE_CARD(CGurmagNightwatchCard);
		DEFINE_CARD(CHardenedTacticianCard);
		DEFINE_CARD(CHostoftheHereafterCard);
		DEFINE_CARD(CJeskaiBrushmasterCard);
		DEFINE_CARD(CJeskaiShrinekeeperCard);
		DEFINE_CARD(CKarakykGuardianCard);
		DEFINE_CARD(CKheruGoldkeeperCard);
		DEFINE_CARD(CKishlaSkimmerCard);
		DEFINE_CARD(CKotistheFangkeeperCard);
		DEFINE_CARD(CLotuslightDancersCard);
		DEFINE_CARD(CMarduSiegebreakerCard);
		DEFINE_CARD(CMarshaloftheLostCard);
		DEFINE_CARD(CMonasteryMessengerCard);
		DEFINE_CARD(CNarsetJeskaiWaymasterCard);
		DEFINE_CARD(CNerivHeartoftheStormCard);
		DEFINE_CARD(CReigningVictorCard);
		DEFINE_CARD(CReputableMerchantCard);
		DEFINE_CARD(CSeverancePriestCard);
		DEFINE_CARD(CShikoParagonoftheWayCard);
		DEFINE_CARD(CSkirmishRhinoCard);
		DEFINE_CARD(CSongcrafterMageCard);
		DEFINE_CARD(CSonicShriekerCard);
		DEFINE_CARD(CStalwartSuccessorCard);
		DEFINE_CARD(CTemurBattlecrierCard);
		DEFINE_CARD(CTemurTawnybackCard);
		DEFINE_CARD(CTevalArbiterofVirtueCard);
		DEFINE_CARD(CUrenitheSongUnendingCard);
		DEFINE_CARD(CYathanRoadwatcherCard);
		DEFINE_CARD(CZurgoThundersDecreeCard);
		DEFINE_CARD(CBoulderbornDragonCard);
		DEFINE_CARD(CEmbermouthSentinelCard);
		DEFINE_CARD(CJadeCastSentinelCard);
		DEFINE_CARD(CWatcheroftheWaysideCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
// Tarkir: Dragonstorm (TDM): lands and planeswalkers

CTdmVillageBase::CTdmVillageBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana, LPCTSTR strFilter1, LPCTSTR strFilter2)
	: CNonbasicLandCard(pGame, strCardName, nID)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CTdmVillageBase::OnZoneChanged))
	, m_strFilter1(strFilter1)
	, m_strFilter2(strFilter2)
{
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// {T}: Add <mana>.
	AddTapManaAbility(this, strMana);
}

void CTdmVillageBase::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	// This land enters tapped unless you control a <type 1> or a <type 2>.
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	if (CCardFilter::GetFilter(m_strFilter1)->CountIncluded(pBattlefield->GetCardContainer()) +
		CCardFilter::GetFilter(m_strFilter2)->CountIncluded(pBattlefield->GetCardContainer()) == 0)
		GetOrientation()->Tap();
}

//____________________________________________________________________________
//
CCoriMountainMonasteryCard::CCoriMountainMonasteryCard(CGame* pGame, UINT nID)
	: CTdmVillageBase(pGame, _T("Cori Mountain Monastery"), nID, RED_MANA_TEXT, _T("Plains"), _T("Islands"))
{
	// {3}{R}, {T}: Exile the top card of your library. Until the end of your next turn, you may play that card.
	// Not implemented: cards can't be played from exile.
}

//____________________________________________________________________________
//
CDalkovanEncampmentCard::CDalkovanEncampmentCard(CGame* pGame, UINT nID)
	: CTdmVillageBase(pGame, _T("Dalkovan Encampment"), nID, WHITE_MANA_TEXT, _T("Swamps"), _T("Mountains"))
	, m_nTurn(-1)
	, m_nActivations(0)
{
	// {2}{W}, {T}: Whenever you attack this turn, create two 1/1 red Warrior creature tokens that are tapped and attacking.
	// Sacrifice them at the beginning of the next end step.
	// (the "whenever you attack this turn" trigger is a trigger of this land, so it only works while the land is on the
	// battlefield)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") WHITE_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Whenever you attack this turn, create two 1/1 red Warrior tokens tapped and attacking. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDalkovanEncampmentCard::BeforeActivate));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// (as Mobilize: the tokens enter tapped and attacking, as Hero of Bladehold in Mirrodin Besieged)
		typedef
			TTriggeredAbility< CAttackingTokenCreationAbility, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::DeclareAttackersStep2));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetTokenName(_T("Warrior (Mobilize)"));
		cpAbility->SetTokenuID(55337);
		cpAbility->SetTokenNumber(2);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDalkovanEncampmentCard::SetAttackContext));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDalkovanEncampmentCard::BeforeActivate(CAbilityAction* pAction)
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nTurn != nTurn)
	{
		m_nTurn = nTurn;
		m_nActivations = 0;
	}
	++m_nActivations;
	return true;
}

bool CDalkovanEncampmentCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (m_nTurn != GetGame()->GetGameTurnNumber() || m_nActivations <= 0 || !BlbIsAttacking(GetController()))
		return false;

	// Two tokens for each activation this turn
	triggerContext.nValue1 = 2 * m_nActivations;
	return true;
}

//____________________________________________________________________________
//
CGreatArashinCityCard::CGreatArashinCityCard(CGame* pGame, UINT nID)
	: CTdmVillageBase(pGame, _T("Great Arashin City"), nID, BLACK_MANA_TEXT, _T("Forests"), _T("Plains"))
{
	// {1}{B}, {T}, Exile a creature card from your graveyard: Create a 1/1 white Spirit creature token.
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this,
			_T("1") BLACK_MANA_TEXT,
			_T("Spirit (AP)"), 55338,
			1));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CKishlaVillageCard::CKishlaVillageCard(CGame* pGame, UINT nID)
	: CTdmVillageBase(pGame, _T("Kishla Village"), nID, GREEN_MANA_TEXT, _T("Islands"), _T("Swamps"))
{
	// {3}{G}, {T}: Surveil 2.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Surveil 2. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKishlaVillageCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CKishlaVillageCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMaelstromoftheSpiritDragonCard::CMaelstromoftheSpiritDragonCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Maelstrom of the Spirit Dragon"), nID)
	, m_DragonFilter(_T("a Dragon card"), _T("Dragon cards"), new CreatureTypeComparer(CREATURE_TYPE(Dragon), false))
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {T}: Add one mana of any color. Spend this mana only to cast a Dragon spell or an Omen spell.
	// Not implemented: the engine has no restricted mana (an unrestricted version would make it a land of every color; as
	// Bucolic Ranch in Outlaws of Thunder Junction)

	// {4}, {T}, Sacrifice this land: Search your library for a Dragon card, reveal it, put it into your hand, then shuffle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Search your library for a Dragon card and put it into your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMaelstromoftheSpiritDragonCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CMaelstromoftheSpiritDragonCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_DragonFilter);
	return true;
}

//____________________________________________________________________________
//
CMistriseVillageCard::CMistriseVillageCard(CGame* pGame, UINT nID)
	: CTdmVillageBase(pGame, _T("Mistrise Village"), nID, BLUE_MANA_TEXT, _T("Mountains"), _T("Forests"))
	, m_nTurn(-1)
{
	// {U}, {T}: The next spell you cast this turn can't be countered.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLUE_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("The next spell you cast this turn can't be countered. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMistriseVillageCard::BeforeActivate));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// The cast spell gets "can't be countered" in the context function, without triggering (as Fraying Sanity: the
		// context function does the work and returns false)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMistriseVillageCard::SetCastContext));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMistriseVillageCard::BeforeActivate(CAbilityAction* pAction)
{
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CMistriseVillageCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (m_nTurn == GetGame()->GetGameTurnNumber() && pCard)
	{
		pCard->GetCardKeyword()->AddCantBeCountered(TRUE);
		m_nTurn = -1;
	}
	return false;
}

//____________________________________________________________________________
//
CElspethStormSlayerCard::CElspethStormSlayerCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Elspeth, Storm Slayer"), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, PlaneswalkerType::Elspeth, 5)
{
	// If one or more tokens would be created under your control, twice that many of those tokens are created instead.
	// (as Anointed Procession in Amonkhet)
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this,
				PlayerEffectType::DoubleTokens, 1, TRUE));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// +1: Create a 1/1 white Soldier creature token.
	{
		counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this,
				_T(""),
				_T("Soldier (R)"), 55034,
				1));
		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), +1);
		cpAbility->SetAbilityText(_T("+1: Create a 1/1 white Soldier creature token."));
		AddAbility(cpAbility.GetPointer());
	}

	// 0: Put a +1/+1 counter on each creature you control. Those creatures gain flying until your next turn.
	AddLoyaltyAbility(this, 0, _T("0: Put a +1/+1 counter on each creature you control. Those creatures gain flying until your next turn."),
		&CElspethStormSlayerCard::BeforeCounters);

	// -3: Destroy target creature an opponent controls with mana value 3 or greater.
	{
		CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, -3,
			new ConvertedManaCostComparer<std::greater_equal<int>>(3), FALSE, Characteristic::Negative,
			&CElspethStormSlayerCard::BeforeDestroy);
		pAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		pAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();
	}
}

bool CElspethStormSlayerCard::BeforeCounters(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);

	std::vector<CCard*> creatures;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
			creatures.push_back(pBattlefield->GetAt(i));

	for (size_t i = 0; i < creatures.size(); ++i)
	{
		AddPlusCounter(creatures[i], 1);
		CreatureKeywordUntilYourNextTurn(creatures[i], CreatureKeyword::Flying, pController);
	}
	return true;
}

bool CElspethStormSlayerCard::BeforeDestroy(CAbilityAction* pAction)
{
	DestroyPermanent(pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CUginEyeoftheStormsCard::CUginEyeoftheStormsCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Ugin, Eye of the Storms"), nID,
		_T("7"), PlaneswalkerType::Ugin, 7)
{
	// When you cast this spell, exile up to one target permanent that's one or more colors. (as Ulamog, the Ceaseless Hunger in
	// Battle for Zendikar)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredMoveCardAbility, CWhenSelfMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(
			::CreateObject<TriggeredAbility>(this,
				ZoneId::_AllZones, ZoneId::Stack));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new NegateCardComparer(new ColorlessComparer));
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetMoveCardModifier().SetFromZone(ZoneId::Battlefield);
		cpAbility->GetMoveCardModifier().SetToZone(ZoneId::Exile);
		cpAbility->GetMoveCardModifier().SetMoveType(MoveType::Others);

		cpAbility->AddAbilityTag(AbilityTag(ZoneId::Battlefield, ZoneId::Exile));

		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you cast a colorless spell, exile up to one target permanent that's one or more colors.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new ColorlessComparer);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new NegateCardComparer(new ColorlessComparer));
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUginEyeoftheStormsCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// +2: You gain 3 life and draw a card.
	AddLoyaltyAbility(this, +2, _T("+2: You gain 3 life and draw a card."), &CUginEyeoftheStormsCard::BeforeLifeDraw);

	// 0: Add {C}{C}{C}.
	// (a loyalty ability that uses the stack and adds the mana when it resolves, as Chandra, Dressed to Kill in Crimson Vow)
	AddLoyaltyAbility(this, 0, _T("0: Add {C}{C}{C}."), &CUginEyeoftheStormsCard::BeforeMana);

	// -11: Search your library for any number of colorless nonland cards, exile them, then shuffle. Until end of turn, you may
	// cast those cards without paying their mana costs.
	// Not implemented: cards can't be cast from exile without paying their mana costs.
}

bool CUginEyeoftheStormsCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return false;
}

bool CUginEyeoftheStormsCard::BeforeLifeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	GainLife(this, pController, 3);
	DrawCards(GetGame(), pController, 1);
	return true;
}

bool CUginEyeoftheStormsCard::BeforeMana(CAbilityAction* pAction)
{
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(_T("3"))).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
// Tarkir: Dragonstorm (TDM): sorceries, and the support of Harmonize and Behold

// The filter of the Harmonize tap cost: a creature with power N or greater (one filter for each N, kept for the whole game)
static const CCardFilter* TdmHarmonizeFilter(int nPower)
{
	static CCardFilter* filters[21] = { NULL };
	if (nPower < 1)
		nPower = 1;
	if (nPower > 20)
		nPower = 20;
	if (!filters[nPower])
		filters[nPower] = new CCardFilter(_T("a creature with enough power"), _T("creatures with enough power"),
			new TdmPowerAtLeastComparer(nPower));
	return filters[nPower];
}

// Harmonize <nGeneric><strColored> (You may cast this card from your graveyard for its harmonize cost. You may tap a creature
// you control to reduce that cost by {X}, where X is its power. Then exile this spell.)
// As Flashback (SetFlashback) and Convoke (AddConvokeSpells): one version for each reduction k, with the cost of tapping a
// creature with power k or greater; create makes the spell for a cost (and adds it to the card).
template <class T>
static void TdmAddHarmonize(T* pCard, int nGeneric, LPCTSTR strColored, CSpell* (T::*create)(LPCTSTR))
{
	for (int k = 0; k <= nGeneric; ++k)
	{
		CSpell* pSpell = SetFlashback((pCard->*create)(MakeCost(nGeneric - k, strColored)));
		CString strText;
		if (k == 0)
			strText = _T("Harmonize. Casts");
		else
			strText.Format(_T("Harmonize, tapping a creature with power %d or greater. Casts"), k);
		pSpell->SetAbilityText(strText);
		if (k > 0)
			pSpell->GetCost().AddTapCardCost(1, TdmHarmonizeFilter(k));
	}
}

// The versions of a spell with three monocolored hybrid symbols {2/C1}{2/C2}{2/C3}: each symbol paid with its color or with
// {2} (as the Lockets of GRN, AddCostVariants, but each version made by create so that it keeps its targets and effect).
// The main version (all the colors) is the first one.
template <class T>
static void TdmAddMonoHybridSpells(T* pCard, LPCTSTR strColor1, LPCTSTR strColor2, LPCTSTR strColor3, CSpell* (T::*create)(LPCTSTR))
{
	LPCTSTR colors[3] = { strColor1, strColor2, strColor3 };
	for (int nMask = 7; nMask >= 0; --nMask)
	{
		CString strColored;
		int nGeneric = 0;
		for (int i = 0; i < 3; ++i)
		{
			if (nMask & (1 << i))
				strColored += colors[i];
			else
				nGeneric += 2;
		}
		CSpell* pSpell = (pCard->*create)(MakeCost(nGeneric, strColored));
		if (nMask != 7)
			pSpell->SetMainSpell(FALSE);
	}
}

//____________________________________________________________________________
//
CTdmBeholdSupport::CTdmBeholdSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_DragonFilter(_T("a Dragon card"), _T("Dragon cards"), new CreatureTypeComparer(CREATURE_TYPE(Dragon), false))
	, m_pControlSpell(NULL)
	, m_pRevealSpell(NULL)
{
}

void CTdmBeholdSupport::SetBeholdSpells(CSpell* pControlSpell, CSpell* pRevealSpell, LPCTSTR strText)
{
	m_pControlSpell = pControlSpell;
	m_pRevealSpell = pRevealSpell;

	// Choose a Dragon you control: castable only if you control a Dragon (as CAdventureSupport::AddCastFromExileSpell)
	CString strControl;
	strControl.Format(_T("%s (behold a Dragon you control). Casts"), strText);
	pControlSpell->SetMainSpell(FALSE);
	pControlSpell->SetAbilityText(strControl);
	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(pControlSpell,
			CPlayableIfTrait::PlayableCallback(this, &CTdmBeholdSupport::ControlsDragon)));
	pControlSpell->Add(cpTrait.GetPointer());

	// Reveal a Dragon card from your hand
	CString strReveal;
	strReveal.Format(_T("%s (behold: reveal a Dragon card from your hand). Casts"), strText);
	pRevealSpell->SetMainSpell(FALSE);
	pRevealSpell->SetAbilityText(strReveal);
	pRevealSpell->GetCost().AddRevealCardCost(1, &m_DragonFilter);
}

BOOL CTdmBeholdSupport::WasBeheld(CAbilityAction* pAction) const
{
	const CAbility* pAbility = pAction->GetAbility();
	return pAbility && (pAbility == (const CAbility*)m_pControlSpell || pAbility == (const CAbility*)m_pRevealSpell);
}

BOOL CTdmBeholdSupport::CanBehold(CPlayer* pPlayer) const
{
	if (!pPlayer)
		return FALSE;
	return m_DragonFilter.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0 ||
		m_DragonFilter.CountIncluded(pPlayer->GetZoneById(ZoneId::Hand)->GetCardContainer()) > 0;
}

BOOL CTdmBeholdSupport::ControlsDragon(BOOL bIncludeTricks)
{
	CPlayer* pController = m_pCard->GetController();
	return pController &&
		m_DragonFilter.CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0;
}

//____________________________________________________________________________
//
CAggressiveNegotiationsCard::CAggressiveNegotiationsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Aggressive Negotiations"), CardType::Sorcery, nID)
	, m_NonlandFilter(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAggressiveNegotiationsCard::OnCreatureSelected))
{
	// Target opponent reveals their hand. You choose a nonland card from it and exile that card. Put a +1/+1 counter on up to
	// one target creature you control. (as Thoughtseize in Lorwyn; the creature is chosen as the spell resolves)
	counted_ptr<CTargetPlayerDiscardCardSpell> cpSpell(
		::CreateObject<CTargetPlayerDiscardCardSpell>(this, AbilityType::Sorcery,
			_T("2") BLACK_MANA_TEXT,
			1, MoveType::Others, ZoneId::Exile, TRUE,
			FALSE,	// the caster chooses
			&m_NonlandFilter));
	cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAggressiveNegotiationsCard::BeforeExile));
	AddSpell(cpSpell.GetPointer());
}

bool CAggressiveNegotiationsCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't put a +1/+1 counter");
		entries.push_back(entry);
	}
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.strText.Format(_T("Put a +1/+1 counter on %s"), (LPCTSTR)pCard->GetCardName());
		entries.push_back(entry);
	}
	if (entries.size() > 1)
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);

	// The normal resolution exiles the chosen card
	return true;
}

void CAggressiveNegotiationsCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext)
			AddPlusCounter((CCard*)it->dwContext, 1);
}

//____________________________________________________________________________
//
CChanneledDragonfireCard::CChanneledDragonfireCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Channeled Dragonfire"), CardType::Sorcery, nID)
{
	// Channeled Dragonfire deals 2 damage to any target.
	CreateSpell(RED_MANA_TEXT);

	// Harmonize {5}{R}{R}
	TdmAddHarmonize(this, 5, RED_MANA_TEXT RED_MANA_TEXT, &CChanneledDragonfireCard::CreateSpell);
}

CSpell* CChanneledDragonfireCard::CreateSpell(LPCTSTR strCost)
{
	return AddOneTargetSpell(this, AbilityType::Sorcery, strCost, NewAnyTargetComparer(), TRUE, Characteristic::Negative,
		&CChanneledDragonfireCard::BeforeDamage);
}

bool CChanneledDragonfireCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	return false;
}

//____________________________________________________________________________
//
CDeathBegetsLifeCard::CDeathBegetsLifeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Death Begets Life"), CardType::Sorcery, nID)
{
	// Destroy all creatures and enchantments. Draw a card for each permanent destroyed this way.
	AddSorcery(this, _T("5") BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, &CDeathBegetsLifeCard::BeforeDestroy);
}

bool CDeathBegetsLifeCard::BeforeDestroy(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer cards;
	GetAllPermanents(GetGame(), CardTypeComparer(CardType::Creature | CardType::_Enchantment, false), cards);

	int nDestroyed = 0;
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		DestroyPermanent(pCard, pController);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			++nDestroyed;
	}
	if (nDestroyed > 0)
		DrawCards(GetGame(), pController, nDestroyed);
	return true;
}

//____________________________________________________________________________
//
CDefibrillatingCurrentCard::CDefibrillatingCurrentCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Defibrillating Current"), CardType::Sorcery, nID)
{
	// {2/R}{2/W}{2/B}
	// Defibrillating Current deals 4 damage to target creature or planeswalker and you gain 2 life.
	TdmAddMonoHybridSpells(this, RED_MANA_TEXT, WHITE_MANA_TEXT, BLACK_MANA_TEXT, &CDefibrillatingCurrentCard::CreateSpell);
}

CSpell* CDefibrillatingCurrentCard::CreateSpell(LPCTSTR strCost)
{
	return AddOneTargetSpell(this, AbilityType::Sorcery, strCost, NewCreatureOrPlaneswalkerComparer(), FALSE,
		Characteristic::Negative, &CDefibrillatingCurrentCard::BeforeDamage);
}

bool CDefibrillatingCurrentCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DealDamageToCreatureOrPlaneswalker(this, pTarget, 4);
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CDragonclawStrikeCard::CDragonclawStrikeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dragonclaw Strike"), CardType::Sorcery, nID)
{
	// {2/G}{2/U}{2/R}
	// Double the power and toughness of target creature you control until end of turn. Then it fights up to one target creature
	// an opponent controls.
	TdmAddMonoHybridSpells(this, GREEN_MANA_TEXT, BLUE_MANA_TEXT, RED_MANA_TEXT, &CDragonclawStrikeCard::CreateSpell);
}

CSpell* CDragonclawStrikeCard::CreateSpell(LPCTSTR strCost)
{
	CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Sorcery, strCost,
		new AnyCreatureComparer, new AnyCreatureComparer,
		_T("Double the power and toughness of target creature you control, then it fights up to one target creature an opponent controls. Casts"),
		&CDragonclawStrikeCard::BeforeFight);
	pSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	pSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	pSpell->GetTargeting2()->SetSubjectCount(0, 1);
	return pSpell;
}

bool CDragonclawStrikeCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard1);
	if (!pCreature)
		return false;
	DoublePowerToughness(pCreature);
	if (pCard2)
		Fight(pCard1, pCard2);
	return false;
}

//____________________________________________________________________________
//
CGlacialDragonhuntCard::CGlacialDragonhuntCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Glacial Dragonhunt"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGlacialDragonhuntCard::OnDiscardSelected))
{
	// Draw a card, then you may discard a card. When you discard a nonland card this way, Glacial Dragonhunt deals 3 damage to
	// target creature.
	// (the creature is chosen as the spell is cast: up to one target creature)
	CreateSpell(BLUE_MANA_TEXT RED_MANA_TEXT);

	// Harmonize {4}{U}{R}
	TdmAddHarmonize(this, 4, BLUE_MANA_TEXT RED_MANA_TEXT, &CGlacialDragonhuntCard::CreateSpell);
}

CSpell* CGlacialDragonhuntCard::CreateSpell(LPCTSTR strCost)
{
	CTargetSpell* pSpell = AddOneTargetSpell(this, AbilityType::Sorcery, strCost, new AnyCreatureComparer, FALSE,
		Characteristic::Negative, &CGlacialDragonhuntCard::BeforeDraw);
	pSpell->GetTargeting()->SetSubjectCount(0, 1);
	return pSpell;
}

bool CGlacialDragonhuntCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pTarget = GetFirstCardTarget(pAction);
	DrawCards(GetGame(), pController, 1);

	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't discard a card");
		entries.push_back(entry);
	}
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.strText.Format(_T("Discard %s"), (LPCTSTR)pCard->GetCardName());
		entries.push_back(entry);
	}
	if (entries.size() > 1)
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)pTarget);
	return false;
}

void CGlacialDragonhuntCard::OnDiscardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || !it->dwContext)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Hand)
			return;
		BOOL bNonland = !pCard->GetCardType().IsLand();
		CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);

		CCard* pTarget = (CCard*)dwContext1;
		if (bNonland && pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreature(this, pTarget, 3);
	}
}

//____________________________________________________________________________
//
CKnockoutManeuverCard::CKnockoutManeuverCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Knockout Maneuver"), CardType::Sorcery, nID)
{
	// Put a +1/+1 counter on target creature you control, then it deals damage equal to its power to target creature an opponent
	// controls.
	CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Sorcery, _T("2") GREEN_MANA_TEXT,
		new AnyCreatureComparer, new AnyCreatureComparer,
		_T("Put a +1/+1 counter on target creature you control, then it deals damage equal to its power to target creature an opponent controls. Casts"),
		&CKnockoutManeuverCard::BeforeDamage);
	pSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	pSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
}

bool CKnockoutManeuverCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard1);
	if (!pCreature)
		return false;
	AddPlusCounter(pCreature, 1);
	if (pCard2)
		DealDamageToCreature(pCreature, pCard2, (int)pCreature->GetPower());
	return false;
}

//____________________________________________________________________________
//
CLieinWaitCard::CLieinWaitCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lie in Wait"), CardType::Sorcery, nID)
{
	// Return target creature card from your graveyard to your hand. Lie in Wait deals damage equal to that card's power to
	// target creature.
	CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Sorcery, BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT,
		new CardTypeComparer(CardType::Creature, false), new AnyCreatureComparer,
		_T("Return target creature card from your graveyard to your hand and deal damage equal to its power to target creature. Casts"),
		&CLieinWaitCard::BeforeReturn);
	pSpell->GetTargeting1()->SetSubjectZoneId(ZoneId::Graveyard);
	pSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
}

bool CLieinWaitCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);	// the first target isn't on the battlefield: only the second one

	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;
	CCountedCardContainer cards;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(cards);
	CCreatureCard* pCreatureCard = cards.GetSize() > 0 ? dynamic_cast<CCreatureCard*>(cards.GetAt(0)) : NULL;
	if (!pCreatureCard || pCreatureCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	int nPower = (int)pCreatureCard->GetPower();
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCreatureCard);
	if (pCard2 && nPower > 0)
		DealDamageToCreature(this, pCard2, nPower);
	return false;
}

//____________________________________________________________________________
//
CMammothBellowCard::CMammothBellowCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mammoth Bellow"), CardType::Sorcery, nID)
{
	// Create a 5/5 green Elephant creature token.
	CreateSpell(_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT);

	// Harmonize {5}{G}{U}{R}
	TdmAddHarmonize(this, 5, GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, &CMammothBellowCard::CreateSpell);
}

CSpell* CMammothBellowCard::CreateSpell(LPCTSTR strCost)
{
	return AddSorcery(this, strCost, &CMammothBellowCard::BeforeToken);
}

bool CMammothBellowCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Elephant (F)"), 55339, 1);
	return true;
}

//____________________________________________________________________________
//
CMoltenExhaleCard::CMoltenExhaleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Molten Exhale"), CardType::Sorcery, nID)
	, m_Behold(this)
{
	// Molten Exhale deals 4 damage to target creature or planeswalker.
	CreateSpell(AbilityType::Sorcery);

	// You may cast this spell as though it had flash if you behold a Dragon as an additional cost to cast it.
	CSpell* pControlSpell = CreateSpell(AbilityType::Instant);
	CSpell* pRevealSpell = CreateSpell(AbilityType::Instant);
	m_Behold.SetBeholdSpells(pControlSpell, pRevealSpell, _T("Deal 4 damage to target creature or planeswalker as an instant"));
}

CSpell* CMoltenExhaleCard::CreateSpell(AbilityType abilityType)
{
	return AddOneTargetSpell(this, abilityType, _T("1") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE,
		Characteristic::Negative, &CMoltenExhaleCard::BeforeDamage);
}

bool CMoltenExhaleCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DealDamageToCreatureOrPlaneswalker(this, pTarget, 4);
	return false;
}

//____________________________________________________________________________
//
CNaturesRhythmCard::CNaturesRhythmCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Nature's Rhythm"), CardType::Sorcery, nID)
	, m_nX(0)
	, m_CreatureFilter(_T("a creature card with mana value X or less"), _T("creature cards with mana value X or less"),
		new CardTypeComparer(CardType::Creature, false))
{
	m_CreatureFilter.AddComparer(new ManaValueAtMostComparer(&m_nX));

	// Search your library for a creature card with mana value X or less, put it onto the battlefield, then shuffle.
	CreateSpell(GREEN_MANA_TEXT GREEN_MANA_TEXT);

	// Harmonize {X}{G}{G}{G}{G}
	// Partial: without the reduction of tapping a creature (the cost has {X})
	CSpell* pSpell = SetFlashback(CreateSpell(GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT));
	pSpell->SetAbilityText(_T("Harmonize. Casts"));
}

CSpell* CNaturesRhythmCard::CreateSpell(LPCTSTR strCost)
{
	CSpell* pSpell = AddSorcery(this, strCost, &CNaturesRhythmCard::BeforeSearch);
	SetX(pSpell);
	return pSpell;
}

bool CNaturesRhythmCard::BeforeSearch(CAbilityAction* pAction)
{
	m_nX = GetX(pAction);
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_CreatureFilter, FALSE);
	return true;
}

//____________________________________________________________________________
//
CPerennationCard::CPerennationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Perennation"), CardType::Sorcery, nID)
{
	// Return target permanent card from your graveyard to the battlefield with a hexproof counter and an indestructible
	// counter on it.
	AddGraveyardSorcery(this, _T("3") WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, NewPermanentCardComparer(),
		&CPerennationCard::BeforeReturn);
}

bool CPerennationCard::BeforeReturn(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	if (cards.GetSize() == 0)
		return false;
	CCard* pCard = cards.GetAt(0);
	if (pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier(HEXPROOF_COUNTER, +1).ApplyTo(pCard);
		CCardCounterModifier(INDESTRUCTIBLE_COUNTER, +1).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CRiteofRenewalCard::CRiteofRenewalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rite of Renewal"), CardType::Sorcery, nID)
{
	// Return up to two target permanent cards from your graveyard to your hand. Target player shuffles up to four target cards
	// from their graveyard into their library. Exile Rite of Renewal.
	// Partial: you shuffle up to four cards from your own graveyard (chosen as it resolves, not targeted)
	CTargetSpell* pSpell = AddGraveyardSorcery(this, _T("3") GREEN_MANA_TEXT, NewPermanentCardComparer(),
		&CRiteofRenewalCard::BeforeReturn);
	pSpell->GetTargeting()->SetSubjectCount(0, 2);
	pSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
}

bool CRiteofRenewalCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(cards.GetAt(i));

	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 4, CCardFilter::GetFilter(_T("cards")), ZoneId::Library,
		MoveType::Others);
	pController->GetZoneById(ZoneId::Library)->Shuffle();
	return false;
}

//____________________________________________________________________________
//
CRiverwheelSweepCard::CRiverwheelSweepCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Riverwheel Sweep"), CardType::Sorcery, nID)
{
	// {2/U}{2/R}{2/W}
	// Tap target creature. Put three stun counters on it.
	// Exile the top two cards of your library. Choose one of them. Until the end of your next turn, you may play that card.
	// Partial: the second paragraph isn't implemented (cards can't be played from exile).
	TdmAddMonoHybridSpells(this, BLUE_MANA_TEXT, RED_MANA_TEXT, WHITE_MANA_TEXT, &CRiverwheelSweepCard::CreateSpell);
}

CSpell* CRiverwheelSweepCard::CreateSpell(LPCTSTR strCost)
{
	return AddOneTargetSpell(this, AbilityType::Sorcery, strCost, new AnyCreatureComparer, FALSE, Characteristic::Negative,
		&CRiverwheelSweepCard::BeforeTap);
}

bool CRiverwheelSweepCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;
	if (!pTarget->GetOrientation()->IsTapped())
		CCardOrientationModifier().ApplyTo(pTarget);
	CCardCounterModifier(STUN_COUNTER, +3).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CRoamersRoutineCard::CRoamersRoutineCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Roamer's Routine"), CardType::Sorcery, nID)
{
	// Search your library for a basic land card, put it onto the battlefield tapped, then shuffle.
	CreateSpell(_T("2") GREEN_MANA_TEXT);

	// Harmonize {4}{G}
	TdmAddHarmonize(this, 4, GREEN_MANA_TEXT, &CRoamersRoutineCard::CreateSpell);
}

CSpell* CRoamersRoutineCard::CreateSpell(LPCTSTR strCost)
{
	return AddSorcery(this, strCost, &CRoamersRoutineCard::BeforeSearch);
}

bool CRoamersRoutineCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

//____________________________________________________________________________
//
CSaltRoadSkirmishCard::CSaltRoadSkirmishCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Salt Road Skirmish"), CardType::Sorcery, nID)
{
	// Destroy target creature. Create two 1/1 red Warrior creature tokens. They gain haste until end of turn. Sacrifice them at
	// the beginning of the next end step. (the Warrior tokens of Mobilize sacrifice themselves)
	AddCreatureSorcery(this, _T("3") BLACK_MANA_TEXT, Characteristic::Negative, &CSaltRoadSkirmishCard::BeforeDestroy);
}

bool CSaltRoadSkirmishCard::BeforeDestroy(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DestroyPermanent(pTarget, pController);

	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Warrior (Mobilize)"), 55337, 2, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	for (int i = 0; i < tokens.GetSize(); ++i)
	{
		CCreatureCard* pToken = dynamic_cast<CCreatureCard*>(tokens.GetAt(i));
		if (pToken)
			pToken->GetCreatureKeyword()->AddHaste(TRUE);
	}
	return false;
}

//____________________________________________________________________________
//
CStrategicBetrayalCard::CStrategicBetrayalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Strategic Betrayal"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CStrategicBetrayalCard::OnCreatureSelected))
{
	// Target opponent exiles a creature they control and their graveyard.
	CTargetSpell* pSpell = AddPlayerSorcery(this, _T("1") BLACK_MANA_TEXT, &CStrategicBetrayalCard::BeforeExile);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CStrategicBetrayalCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	// The opponent chooses the creature
	CZone* pBattlefield = pOpponent->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.strText.Format(_T("Exile %s"), (LPCTSTR)pCard->GetCardName());
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pOpponent);

	// Their graveyard
	CZone* pGraveyard = pOpponent->GetZoneById(ZoneId::Graveyard);
	std::vector<CCard*> cards;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		cards.push_back(pGraveyard->GetAt(i));
	for (size_t i = 0; i < cards.size(); ++i)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pOpponent).ApplyTo(cards[i]);
	return false;
}

void CStrategicBetrayalCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || !it->dwContext)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CSynchronizedChargeCard::CSynchronizedChargeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Synchronized Charge"), CardType::Sorcery, nID)
{
	// Distribute two +1/+1 counters among one or two target creatures you control. Creatures you control with counters on them
	// gain vigilance and trample until end of turn.
	CreateSpell(_T("1") GREEN_MANA_TEXT);

	// Harmonize {4}{G}
	TdmAddHarmonize(this, 4, GREEN_MANA_TEXT, &CSynchronizedChargeCard::CreateSpell);
}

CSpell* CSynchronizedChargeCard::CreateSpell(LPCTSTR strCost)
{
	CTargetSpell* pSpell = AddOneTargetSpell(this, AbilityType::Sorcery, strCost, new AnyCreatureComparer, FALSE,
		Characteristic::Positive, &CSynchronizedChargeCard::BeforeCounters);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting()->SetSubjectCount(1, 2);
	return pSpell;
}

bool CSynchronizedChargeCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	std::vector<CCard*> targets;
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			targets.push_back(cards.GetAt(i));

	// Two counters on one target, or one on each of two targets
	if (targets.size() == 1)
		AddPlusCounter(targets[0], 2);
	else
		for (size_t i = 0; i < targets.size(); ++i)
			AddPlusCounter(targets[i], 1);

	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	CardAnyCountersComparer withCounters;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && withCounters(pCreature))
		{
			pCreature->GetCreatureKeyword()->AddVigilance(TRUE);
			pCreature->GetCreatureKeyword()->AddTrample(TRUE);
		}
	}
	return false;
}

//____________________________________________________________________________
//
CUnendingWhisperCard::CUnendingWhisperCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unending Whisper"), CardType::Sorcery, nID)
{
	// Draw a card.
	CreateSpell(BLUE_MANA_TEXT);

	// Harmonize {5}{U}
	TdmAddHarmonize(this, 5, BLUE_MANA_TEXT, &CUnendingWhisperCard::CreateSpell);
}

CSpell* CUnendingWhisperCard::CreateSpell(LPCTSTR strCost)
{
	return AddSorcery(this, strCost, &CUnendingWhisperCard::BeforeDraw);
}

bool CUnendingWhisperCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CUnitedBattlefrontCard::CUnitedBattlefrontCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("United Battlefront"), CardType::Sorcery, nID)
	, m_PermanentFilter(_T("a noncreature, nonland permanent card with mana value 3 or less"),
		_T("noncreature, nonland permanent cards with mana value 3 or less"), NewPermanentCardComparer())
{
	m_PermanentFilter.AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)));
	m_PermanentFilter.AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	m_PermanentFilter.AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(3));

	// Look at the top seven cards of your library. Put up to two noncreature, nonland permanent cards with mana value 3 or less
	// from among them onto the battlefield. Put the rest on the bottom of your library in a random order.
	// (the rest go to the bottom in the order chosen by the zone modifier, as LookTopToHandRestBottom)
	AddSorcery(this, _T("3") WHITE_MANA_TEXT, &CUnitedBattlefrontCard::BeforeLook);
}

bool CUnitedBattlefrontCard::BeforeLook(CAbilityAction* pAction)
{
	// (as Born of the Gods and The Brothers' War: a CZoneModifier selection onto the battlefield)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 7,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(2),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, &m_PermanentFilter,
		ZoneId::Battlefield, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CUrenisRebuffCard::CUrenisRebuffCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ureni's Rebuff"), CardType::Sorcery, nID)
{
	// Return target creature to its owner's hand.
	CreateSpell(_T("1") BLUE_MANA_TEXT);

	// Harmonize {5}{U}
	TdmAddHarmonize(this, 5, BLUE_MANA_TEXT, &CUrenisRebuffCard::CreateSpell);
}

CSpell* CUrenisRebuffCard::CreateSpell(LPCTSTR strCost)
{
	return AddMoveSorcery(this, strCost, new AnyCreatureComparer, ZoneId::Hand, MoveType::Others);
}

//____________________________________________________________________________
//
CWildRideCard::CWildRideCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wild Ride"), CardType::Sorcery, nID)
{
	// Target creature gets +3/+0 and gains haste until end of turn.
	CreateSpell(RED_MANA_TEXT);

	// Harmonize {4}{R}
	TdmAddHarmonize(this, 4, RED_MANA_TEXT, &CWildRideCard::CreateSpell);
}

CSpell* CWildRideCard::CreateSpell(LPCTSTR strCost)
{
	return AddCreatureSorcery(this, strCost, Characteristic::Positive, &CWildRideCard::BeforePump);
}

bool CWildRideCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		PumpCreature(pTarget, 3, 0, CreatureKeyword::Haste);
	return false;
}

//____________________________________________________________________________
//
CWinternightStoriesCard::CWinternightStoriesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Winternight Stories"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CWinternightStoriesCard::OnDiscardSelected))
{
	// Draw three cards. Then discard two cards unless you discard a creature card.
	CreateSpell(_T("2") BLUE_MANA_TEXT);

	// Harmonize {4}{U}
	TdmAddHarmonize(this, 4, BLUE_MANA_TEXT, &CWinternightStoriesCard::CreateSpell);
}

CSpell* CWinternightStoriesCard::CreateSpell(LPCTSTR strCost)
{
	return AddSorcery(this, strCost, &CWinternightStoriesCard::BeforeDraw);
}

bool CWinternightStoriesCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 3);

	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Discard two cards");
		entries.push_back(entry);
	}
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.strText.Format(_T("Discard %s"), (LPCTSTR)pCard->GetCardName());
		entries.push_back(entry);
	}
	if (entries.size() > 1)
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	else
		DiscardCards(GetGame(), pController, 2);
	return true;
}

void CWinternightStoriesCard::OnDiscardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (!pCard)
			DiscardCards(GetGame(), pSelectionPlayer, 2);
		else if (pCard->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CWorthyCostCard::CWorthyCostCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Worthy Cost"), CardType::Sorcery, nID)
{
	// As an additional cost to cast this spell, sacrifice a creature.
	// Exile target creature or planeswalker.
	CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, BLACK_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), ZoneId::Exile,
		MoveType::Others);
	pSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
}

//____________________________________________________________________________
//
// Tarkir: Dragonstorm (TDM): instants

CAleshasLegacyCard::CAleshasLegacyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Alesha's Legacy"), CardType::Instant, nID)
{
	// Target creature you control gains deathtouch and indestructible until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Positive,
		&CAleshasLegacyCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CAleshasLegacyCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
	{
		pTarget->GetCardKeyword()->AddDeathtouch(TRUE);
		pTarget->GetCardKeyword()->AddIndestructible(TRUE);
	}
	return false;
}

//____________________________________________________________________________
//
CAuroralProcessionCard::CAuroralProcessionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Auroral Procession"), CardType::Instant, nID)
{
	// Return target card from your graveyard to your hand.
	AddGraveyardInstant(this, GREEN_MANA_TEXT BLUE_MANA_TEXT, new TrueCardComparer, &CAuroralProcessionCard::BeforeReturn);
}

bool CAuroralProcessionCard::BeforeReturn(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	if (cards.GetSize() > 0 && cards.GetAt(0)->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(0));
	return false;
}

//____________________________________________________________________________
//
CBewilderingBlizzardCard::CBewilderingBlizzardCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bewildering Blizzard"), CardType::Instant, nID)
{
	// Draw three cards. Creatures your opponents control get -3/-0 until end of turn.
	AddInstant(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CBewilderingBlizzardCard::BeforeResolution);
}

bool CBewilderingBlizzardCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 3);
	PumpOpponentsCreatures(GetGame(), pController, -3, 0);
	return true;
}

//____________________________________________________________________________
//
CCausticExhaleCard::CCausticExhaleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Caustic Exhale"), CardType::Instant, nID)
	, m_Behold(this)
{
	// As an additional cost to cast this spell, behold a Dragon or pay {1}.
	// Target creature gets -3/-3 until end of turn.
	CreateSpell(_T("1") BLACK_MANA_TEXT);
	CSpell* pControlSpell = CreateSpell(BLACK_MANA_TEXT);
	CSpell* pRevealSpell = CreateSpell(BLACK_MANA_TEXT);
	m_Behold.SetBeholdSpells(pControlSpell, pRevealSpell, _T("Target creature gets -3/-3 until end of turn"));
}

CSpell* CCausticExhaleCard::CreateSpell(LPCTSTR strCost)
{
	return AddCreatureInstant(this, strCost, Characteristic::Negative, &CCausticExhaleCard::BeforeResolution);
}

bool CCausticExhaleCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		PumpCreature(pTarget, -3, -3);
	return false;
}

//____________________________________________________________________________
//
CCoordinatedManeuverCard::CCoordinatedManeuverCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Coordinated Maneuver"), CardType::Instant, nID)
{
	// Choose one -
	// - Coordinated Maneuver deals damage equal to the number of creatures you control to target creature or planeswalker.
	CTargetSpell* pDamage = AddCreatureOrPlaneswalkerInstant(this, _T("1") WHITE_MANA_TEXT, &CCoordinatedManeuverCard::BeforeDamage);
	pDamage->SetAbilityText(_T("Deal damage equal to the number of creatures you control to target creature or planeswalker. Casts"));

	// - Destroy target enchantment.
	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, _T("1") WHITE_MANA_TEXT, new CardTypeComparer(CardType::_Enchantment, false),
		ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetMainSpell(FALSE);
	pDestroy->SetAbilityText(_T("Destroy target enchantment. Casts"));
}

bool CCoordinatedManeuverCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DealDamageToCreatureOrPlaneswalker(this, pTarget, CountCreatures(GetGame(), pAction->GetController()));
	return false;
}

//____________________________________________________________________________
//
CCruelTruthsCard::CCruelTruthsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cruel Truths"), CardType::Instant, nID)
{
	// Surveil 2, then draw two cards. You lose 2 life. (as Diresight in Bloomburrow)
	AddInstant(this, _T("3") BLACK_MANA_TEXT, &CCruelTruthsCard::BeforeResolution);
}

bool CCruelTruthsCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pController);
	DrawCards(GetGame(), pController, 2);
	LoseLife(this, pController, 2);
	return true;
}

//____________________________________________________________________________
//
CDesperateMeasuresCard::CDesperateMeasuresCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Desperate Measures"), CardType::Instant, nID)
{
	// Target creature gets +1/-1 until end of turn. When it dies under your control this turn, draw two cards.
	// Partial: you draw two cards only if the creature you control dies because of the -1 toughness (as it resolves).
	AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Negative, &CDesperateMeasuresCard::BeforeResolution);
}

bool CDesperateMeasuresCard::BeforeResolution(CAbilityAction* pAction)
{
	CCreatureCard* pTarget = dynamic_cast<CCreatureCard*>(GetFirstCardTarget(pAction));
	if (!pTarget)
		return false;
	PumpCreature(pTarget, 1, -1);
	CPlayer* pController = pAction->GetController();
	if (pTarget->GetController() == pController && (int)pTarget->GetToughness() <= 0)
		DrawCards(GetGame(), pController, 2);
	return false;
}

//____________________________________________________________________________
//
CDispellingExhaleCard::CDispellingExhaleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dispelling Exhale"), CardType::Instant, nID)
	, m_Behold(this)
{
	// As an additional cost to cast this spell, you may behold a Dragon.
	// Counter target spell unless its controller pays {2}. If a Dragon was beheld, counter that spell unless its controller pays
	// {4} instead. (as Mana Leak)
	CreateSpell(_T("2"));
	CSpell* pControlSpell = CreateSpell(_T("4"));
	CSpell* pRevealSpell = CreateSpell(_T("4"));
	m_Behold.SetBeholdSpells(pControlSpell, pRevealSpell, _T("Counter target spell unless its controller pays {4}"));
}

CSpell* CDispellingExhaleCard::CreateSpell(LPCTSTR strDenialCost)
{
	CCounterSpell* pSpell = AddCounterInstant(this, _T("1") BLUE_MANA_TEXT);
	pSpell->SetCanBeDenied();
	pSpell->GetDenialCost().SetManaCost(strDenialCost);
	return pSpell;
}

//____________________________________________________________________________
//
CDragonsPreyCard::CDragonsPreyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dragon's Prey"), CardType::Instant, nID)
{
	// This spell costs {2} more to cast if it targets a Dragon.
	// Destroy target creature.
	// (a version for creatures that aren't Dragons and a version for any creature with the higher cost)
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("2") BLACK_MANA_TEXT, new AnyCreatureComparer, ZoneId::Graveyard,
		MoveType::Destroy);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(
		new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Dragon), false)));
	pSpell->SetAbilityText(_T("Destroy target creature that isn't a Dragon. Casts"));

	CTargetMoveCardSpell* pDragonSpell = AddMoveInstant(this, _T("4") BLACK_MANA_TEXT, new AnyCreatureComparer, ZoneId::Graveyard,
		MoveType::Destroy);
	pDragonSpell->SetMainSpell(FALSE);
	pDragonSpell->SetAbilityText(_T("Destroy target creature (a Dragon). Casts"));
}

//____________________________________________________________________________
//
CDutyBeyondDeathCard::CDutyBeyondDeathCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Duty Beyond Death"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, sacrifice a creature.
	// Creatures you control gain indestructible until end of turn. Put a +1/+1 counter on each creature you control.
	CGenericSpell* pSpell = AddInstant(this, _T("1") WHITE_MANA_TEXT, &CDutyBeyondDeathCard::BeforeResolution);
	pSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
}

bool CDutyBeyondDeathCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		creatures.GetAt(i)->GetCardKeyword()->AddIndestructible(TRUE);
		AddPlusCounter(creatures.GetAt(i), 1);
	}
	return true;
}

//____________________________________________________________________________
//
CFocustheMindCard::CFocustheMindCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Focus the Mind"), CardType::Instant, nID)
{
	// This spell costs {2} less to cast if you've cast another spell this turn.
	// Draw three cards, then discard a card.
	AddInstant(this, _T("4") BLUE_MANA_TEXT, &CFocustheMindCard::BeforeResolution);

	CGenericSpell* pReduced = AddInstant(this, _T("2") BLUE_MANA_TEXT, &CFocustheMindCard::BeforeResolution);
	pReduced->SetMainSpell(FALSE);
	pReduced->SetAbilityText(_T("Draw three cards, then discard a card (you've cast another spell this turn). Casts"));
	AddPlayableIf(this, pReduced, &CFocustheMindCard::CastAnotherSpell);
}

BOOL CFocustheMindCard::CastAnotherSpell(BOOL bIncludeTricks)
{
	CPlayer* pController = GetController();
	return pController && pController->GetTurnCastedSpellCount() > 0;
}

bool CFocustheMindCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 3);
	DiscardCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CFrontlineRushCard::CFrontlineRushCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Frontline Rush"), CardType::Instant, nID)
{
	// Choose one -
	// - Create two 1/1 red Goblin creature tokens.
	CGenericSpell* pTokens = AddInstant(this, RED_MANA_TEXT WHITE_MANA_TEXT, &CFrontlineRushCard::BeforeTokens);
	pTokens->SetAbilityText(_T("Create two 1/1 red Goblin creature tokens. Casts"));

	// - Target creature gets +X/+X until end of turn, where X is the number of creatures you control.
	CTargetSpell* pPump = AddCreatureInstant(this, RED_MANA_TEXT WHITE_MANA_TEXT, Characteristic::Positive, &CFrontlineRushCard::BeforePump);
	pPump->SetMainSpell(FALSE);
	pPump->SetAbilityText(_T("Target creature gets +X/+X until end of turn, where X is the number of creatures you control. Casts"));
}

bool CFrontlineRushCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Goblin (N)"), 55020, 2);
	return true;
}

bool CFrontlineRushCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
	{
		int nX = CountCreatures(GetGame(), pAction->GetController());
		PumpCreature(pTarget, nX, nX);
	}
	return false;
}

//____________________________________________________________________________
//
CHeritageReclamationCard::CHeritageReclamationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Heritage Reclamation"), CardType::Instant, nID)
{
	// Choose one -
	// - Destroy target artifact.
	CTargetMoveCardSpell* pArtifact = AddMoveInstant(this, _T("1") GREEN_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false),
		ZoneId::Graveyard, MoveType::Destroy);
	pArtifact->SetAbilityText(_T("Destroy target artifact. Casts"));

	// - Destroy target enchantment.
	CTargetMoveCardSpell* pEnchantment = AddMoveInstant(this, _T("1") GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::_Enchantment, false), ZoneId::Graveyard, MoveType::Destroy);
	pEnchantment->SetMainSpell(FALSE);
	pEnchantment->SetAbilityText(_T("Destroy target enchantment. Casts"));

	// - Exile up to one target card from a graveyard. Draw a card.
	CTargetSpell* pExile = AddOneTargetSpell(this, AbilityType::Instant, _T("1") GREEN_MANA_TEXT, new TrueCardComparer, FALSE,
		Characteristic::Negative, &CHeritageReclamationCard::BeforeExile);
	pExile->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	pExile->GetTargeting()->SetSubjectCount(0, 1);
	pExile->SetMainSpell(FALSE);
	pExile->SetAbilityText(_T("Exile up to one target card from a graveyard. Draw a card. Casts"));
}

bool CHeritageReclamationCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	if (cards.GetSize() > 0 && cards.GetAt(0)->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(0));
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CInevitableDefeatCard::CInevitableDefeatCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Inevitable Defeat"), CardType::Instant, nID)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Exile target nonland permanent. Its controller loses 3 life and you gain 3 life.
	AddOneTargetSpell(this, AbilityType::Instant, _T("1") RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE, Characteristic::Negative,
		&CInevitableDefeatCard::BeforeExile);
}

bool CInevitableDefeatCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;
	CPlayer* pTargetController = pTarget->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	LoseLife(this, pTargetController, 3);
	GainLife(this, pAction->GetController(), 3);
	return false;
}

//____________________________________________________________________________
//
CJeskaiRevelationCard::CJeskaiRevelationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Jeskai Revelation"), CardType::Instant, nID)
{
	// Return target spell or permanent to its owner's hand. Jeskai Revelation deals 4 damage to any target. Create two 1/1 white
	// Monk creature tokens with prowess. Draw two cards. You gain 4 life.
	// Partial: the first target can only be a permanent (not a spell)
	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
		_T("4") BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT,
		new TrueCardComparer, FALSE, NewAnyTargetComparer(), TRUE,
		_T("Return target permanent to its owner's hand and deal 4 damage to any target. Casts")));
	cpSpell->SetAbilityText(_T("Return target permanent to its owner's hand and deal 4 damage to any target. Casts"));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJeskaiRevelationCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CJeskaiRevelationCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (pDoubleAction)
	{
		CCard* pPermanent = GetGroupCard(pDoubleAction->GetTargetGroup1());
		CCard* pCard = GetGroupCard(pDoubleAction->GetTargetGroup2());
		CPlayer* pPlayer = GetGroupPlayer(pDoubleAction->GetTargetGroup2());

		if (pPermanent && pPermanent->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pPermanent);
		if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreatureOrPlaneswalker(this, pCard, 4);
		else if (pPlayer)
			DealDamageToPlayer(this, pPlayer, 4);
	}

	CreateTokens(GetGame(), pController, _T("Monk (A)"), 55024, 2);
	DrawCards(GetGame(), pController, 2);
	GainLife(this, pController, 4);
	return false;
}

//____________________________________________________________________________
//
CKinTreeSeveranceCard::CKinTreeSeveranceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Kin-Tree Severance"), CardType::Instant, nID)
{
	// {2/W}{2/B}{2/G}
	// Exile target permanent with mana value 3 or greater.
	TdmAddMonoHybridSpells(this, WHITE_MANA_TEXT, BLACK_MANA_TEXT, GREEN_MANA_TEXT, &CKinTreeSeveranceCard::CreateSpell);
}

CSpell* CKinTreeSeveranceCard::CreateSpell(LPCTSTR strCost)
{
	return AddOneTargetSpell(this, AbilityType::Instant, strCost, new ConvertedManaCostComparer<std::greater_equal<int>>(3), FALSE,
		Characteristic::Negative, &CKinTreeSeveranceCard::BeforeExile);
}

bool CKinTreeSeveranceCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CLightfootTechniqueCard::CLightfootTechniqueCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lightfoot Technique"), CardType::Instant, nID)
{
	// Put a +1/+1 counter on target creature. It gains flying and indestructible until end of turn.
	AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CLightfootTechniqueCard::BeforeResolution);
}

bool CLightfootTechniqueCard::BeforeResolution(CAbilityAction* pAction)
{
	CCreatureCard* pTarget = dynamic_cast<CCreatureCard*>(GetFirstCardTarget(pAction));
	if (!pTarget)
		return false;
	AddPlusCounter(pTarget, 1);
	pTarget->GetCreatureKeyword()->AddFlying(TRUE);
	pTarget->GetCardKeyword()->AddIndestructible(TRUE);
	return false;
}

//____________________________________________________________________________
//
CNarsetsRebukeCard::CNarsetsRebukeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Narset's Rebuke"), CardType::Instant, nID)
{
	// Narset's Rebuke deals 5 damage to target creature. Add {U}{R}{W}. If that creature would die this turn, exile it instead.
	// (as Scorching Dragonfire in Throne of Eldraine)
	AddCreatureInstant(this, _T("4") RED_MANA_TEXT, Characteristic::Negative, &CNarsetsRebukeCard::BeforeResolution);
}

bool CNarsetsRebukeCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
	{
		CReplacementKeywordModifier pModifier;
		pModifier.GetModifier().SetOneTurnOnly(TRUE);
		pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
		pModifier.ApplyTo(pTarget);

		DealDamageToCreature(this, pTarget, 5);
	}
	CManaPoolModifier(CManaPoolModifier::Operation::Add,
		CManaPool::CManaPool(BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT)).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
COsseousExhaleCard::COsseousExhaleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Osseous Exhale"), CardType::Instant, nID)
	, m_Behold(this)
{
	// As an additional cost to cast this spell, you may behold a Dragon.
	// Osseous Exhale deals 5 damage to target attacking or blocking creature. If a Dragon was beheld, you gain 2 life.
	CreateSpell(_T("1") WHITE_MANA_TEXT);
	CSpell* pControlSpell = CreateSpell(_T("1") WHITE_MANA_TEXT);
	CSpell* pRevealSpell = CreateSpell(_T("1") WHITE_MANA_TEXT);
	m_Behold.SetBeholdSpells(pControlSpell, pRevealSpell,
		_T("Deal 5 damage to target attacking or blocking creature and gain 2 life"));
}

CSpell* COsseousExhaleCard::CreateSpell(LPCTSTR strCost)
{
	return AddOneTargetSpell(this, AbilityType::Instant, strCost, new AttackingBlockingCreatureComparer, FALSE,
		Characteristic::Negative, &COsseousExhaleCard::BeforeResolution);
}

bool COsseousExhaleCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DealDamageToCreature(this, pTarget, 5);
	if (m_Behold.WasBeheld(pAction))
		GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
COverwhelmingSurgeCard::COverwhelmingSurgeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Overwhelming Surge"), CardType::Instant, nID)
{
	// Choose one or both -
	// - Overwhelming Surge deals 3 damage to target creature.
	CTargetChgLifeSpell* pDamage = AddDamageInstant(this, _T("2") RED_MANA_TEXT, 3, new AnyCreatureComparer, FALSE);
	pDamage->SetAbilityText(_T("Deal 3 damage to target creature. Casts"));

	// - Destroy target noncreature artifact.
	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, _T("2") RED_MANA_TEXT, NewNoncreatureArtifactComparer(),
		ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetMainSpell(FALSE);
	pDestroy->SetAbilityText(_T("Destroy target noncreature artifact. Casts"));

	// (both)
	CDoubleTargetSpell* pBoth = AddTwoTargetsSpell(this, AbilityType::Instant, _T("2") RED_MANA_TEXT,
		new AnyCreatureComparer, NewNoncreatureArtifactComparer(),
		_T("Deal 3 damage to target creature and destroy target noncreature artifact. Casts"),
		&COverwhelmingSurgeCard::BeforeBoth);
	pBoth->SetMainSpell(FALSE);
	pBoth->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
	pBoth->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
}

bool COverwhelmingSurgeCard::BeforeBoth(CAbilityAction* pAction)
{
	CCard* pCreature;
	CCard* pArtifact;
	GetDoubleTargets(pAction, pCreature, pArtifact);
	if (pCreature)
		DealDamageToCreature(this, pCreature, 3);
	if (pArtifact)
		DestroyPermanent(pArtifact, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CPiercingExhaleCard::CPiercingExhaleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Piercing Exhale"), CardType::Instant, nID)
	, m_Behold(this)
{
	// As an additional cost to cast this spell, you may behold a Dragon.
	// Target creature you control deals damage equal to its power to target creature or planeswalker. If a Dragon was beheld,
	// surveil 2.
	CreateSpell(_T("1") GREEN_MANA_TEXT);
	CSpell* pControlSpell = CreateSpell(_T("1") GREEN_MANA_TEXT);
	CSpell* pRevealSpell = CreateSpell(_T("1") GREEN_MANA_TEXT);
	m_Behold.SetBeholdSpells(pControlSpell, pRevealSpell,
		_T("Target creature you control deals damage equal to its power to target creature or planeswalker, then surveil 2"));
}

CSpell* CPiercingExhaleCard::CreateSpell(LPCTSTR strCost)
{
	CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Instant, strCost,
		new AnyCreatureComparer, NewCreatureOrPlaneswalkerComparer(),
		_T("Target creature you control deals damage equal to its power to target creature or planeswalker. Casts"),
		&CPiercingExhaleCard::BeforeResolution);
	pSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	return pSpell;
}

bool CPiercingExhaleCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard1);
	if (pCreature && pCard2)
		DealDamageToCreatureOrPlaneswalker(pCreature, pCard2, (int)pCreature->GetPower());
	if (m_Behold.WasBeheld(pAction))
		CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CRakshasasBargainCard::CRakshasasBargainCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rakshasa's Bargain"), CardType::Instant, nID)
{
	// {2/B}{2/G}{2/U}
	// Look at the top four cards of your library. Put two of them into your hand and the rest into your graveyard.
	TdmAddMonoHybridSpells(this, BLACK_MANA_TEXT, GREEN_MANA_TEXT, BLUE_MANA_TEXT, &CRakshasasBargainCard::CreateSpell);
}

CSpell* CRakshasasBargainCard::CreateSpell(LPCTSTR strCost)
{
	return AddInstant(this, strCost, &CRakshasasBargainCard::BeforeLook);
}

bool CRakshasasBargainCard::BeforeLook(CAbilityAction* pAction)
{
	// (as LciLookTopOneToHandRestGraveyard, with two cards into the hand)
	CPlayer* pController = pAction->GetController();
	int nCount = pController->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > 4)
		nCount = 4;
	if (nCount <= 0)
		return true;
	int nToHand = nCount < 2 ? nCount : 2;

	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nCount, CZoneModifier::RoleType::PrimaryPlayer);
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
	pModifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CRallytheMonasteryCard::CRallytheMonasteryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rally the Monastery"), CardType::Instant, nID)
{
	// This spell costs {2} less to cast if you've cast another spell this turn.
	// Choose one -
	// - Create two 1/1 white Monk creature tokens with prowess.
	// - Up to two target creatures you control each get +2/+2 until end of turn.
	// - Destroy target creature with power 4 or greater.
	AddModes(_T("3") WHITE_MANA_TEXT, FALSE);
	AddModes(_T("1") WHITE_MANA_TEXT, TRUE);
}

void CRallytheMonasteryCard::AddModes(LPCTSTR strCost, BOOL bReduced)
{
	LPCTSTR strReduced = bReduced ? _T(" (you've cast another spell this turn)") : _T("");
	CString strText;

	CGenericSpell* pTokens = AddInstant(this, strCost, &CRallytheMonasteryCard::BeforeTokens);
	strText.Format(_T("Create two 1/1 white Monk creature tokens with prowess%s. Casts"), strReduced);
	pTokens->SetAbilityText(strText);

	CTargetSpell* pPump = AddOneTargetSpell(this, AbilityType::Instant, strCost, new AnyCreatureComparer, FALSE,
		Characteristic::Positive, &CRallytheMonasteryCard::BeforePump);
	pPump->GetTargeting()->SetIncludeControllerCardsOnly();
	pPump->GetTargeting()->SetSubjectCount(0, 2);
	pPump->SetMainSpell(FALSE);
	strText.Format(_T("Up to two target creatures you control each get +2/+2 until end of turn%s. Casts"), strReduced);
	pPump->SetAbilityText(strText);

	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, strCost, new AnyCreatureComparer, ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->GetTargeting()->GetSubjectCardFilter().AddComparer(new TdmPowerAtLeastComparer(4));
	pDestroy->SetMainSpell(FALSE);
	strText.Format(_T("Destroy target creature with power 4 or greater%s. Casts"), strReduced);
	pDestroy->SetAbilityText(strText);

	if (bReduced)
	{
		pTokens->SetMainSpell(FALSE);
		AddPlayableIf(this, pTokens, &CRallytheMonasteryCard::CastAnotherSpell);
		AddPlayableIf(this, pPump, &CRallytheMonasteryCard::CastAnotherSpell);
		AddPlayableIf(this, pDestroy, &CRallytheMonasteryCard::CastAnotherSpell);
	}
}

BOOL CRallytheMonasteryCard::CastAnotherSpell(BOOL bIncludeTricks)
{
	CPlayer* pController = GetController();
	return pController && pController->GetTurnCastedSpellCount() > 0;
}

bool CRallytheMonasteryCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Monk (A)"), 55024, 2);
	return true;
}

bool CRallytheMonasteryCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(cards.GetAt(i), 2, 2);
	return false;
}

//____________________________________________________________________________
//
CRebelliousStrikeCard::CRebelliousStrikeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rebellious Strike"), CardType::Instant, nID)
{
	// Target creature gets +3/+0 until end of turn.
	// Draw a card.
	AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CRebelliousStrikeCard::BeforeResolution);
}

bool CRebelliousStrikeCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		PumpCreature(pTarget, 3, 0);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CRiverwalkTechniqueCard::CRiverwalkTechniqueCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Riverwalk Technique"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRiverwalkTechniqueCard::OnPlaceSelected))
{
	// Choose one -
	// - The owner of target nonland permanent puts it on their choice of the top or bottom of their library.
	CTargetSpell* pTuck = AddOneTargetSpell(this, AbilityType::Instant, _T("3") BLUE_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE, Characteristic::Negative,
		&CRiverwalkTechniqueCard::BeforeTuck);
	pTuck->SetAbilityText(_T("The owner of target nonland permanent puts it on the top or bottom of their library. Casts"));

	// - Counter target noncreature spell.
	counted_ptr<CCounterSpell> cpCounter(::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("3") BLUE_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::Creature, false))));
	cpCounter->SetMainSpell(FALSE);
	cpCounter->SetAbilityText(_T("Counter target noncreature spell. Casts"));
	AddSpell(cpCounter.GetPointer());
}

bool CRiverwalkTechniqueCard::BeforeTuck(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText.Format(_T("Put %s on top of your library"), (LPCTSTR)pTarget->GetCardName());
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("Put %s on the bottom of your library"), (LPCTSTR)pTarget->GetCardName());
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pTarget->GetOwner(), (DWORD)pTarget);
	return false;
}

void CRiverwalkTechniqueCard::OnPlaceSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTarget = (CCard*)dwContext1;
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return;

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pTarget);
		if (it->dwContext == 1 && pTarget->GetZoneId() == ZoneId::Library)
		{
			// (as PutOnBottomRandomly)
			CCountedCardContainer cards;
			cards.AddCard(pTarget, CardPlacement::Top);
			pTarget->GetOwner()->GetZoneById(ZoneId::Library)->ReorderCards(cards, CardPlacement::Bottom);
		}
	}
}

//____________________________________________________________________________
//
CSarkhansResolveCard::CSarkhansResolveCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sarkhan's Resolve"), CardType::Instant, nID)
{
	// Choose one -
	// - Target creature gets +3/+3 until end of turn.
	CTargetChgPwrTghAttrSpell* pPump = AddPumpInstant(this, _T("1") GREEN_MANA_TEXT, 3, 3);
	pPump->SetAbilityText(_T("Target creature gets +3/+3 until end of turn. Casts"));

	// - Destroy target creature with flying.
	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, _T("1") GREEN_MANA_TEXT,
		new CreatureKeywordComparer(CreatureKeyword::Flying, false), ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetMainSpell(FALSE);
	pDestroy->SetAbilityText(_T("Destroy target creature with flying. Casts"));
}

//____________________________________________________________________________
//
CSeizeOpportunityCard::CSeizeOpportunityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Seize Opportunity"), CardType::Instant, nID)
{
	// Choose one -
	// - Exile the top two cards of your library. Until the end of your next turn, you may play those cards.
	//   Not implemented: cards can't be played from exile.
	// - Up to two target creatures each get +2/+1 until end of turn.
	CTargetSpell* pPump = AddOneTargetSpell(this, AbilityType::Instant, _T("2") RED_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Positive, &CSeizeOpportunityCard::BeforePump);
	pPump->GetTargeting()->SetSubjectCount(0, 2);
	pPump->SetAbilityText(_T("Up to two target creatures each get +2/+1 until end of turn. Casts"));
}

bool CSeizeOpportunityCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(cards.GetAt(i), 2, 1);
	return false;
}

//____________________________________________________________________________
//
CSpectralDenialCard::CSpectralDenialCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Spectral Denial"), CardType::Instant, nID)
{
	// This spell costs {1} less to cast for each creature you control with power 4 or greater.
	// Counter target spell unless its controller pays {X}. (as Condescend in Fifth Dawn)
	// Partial: without the cost reduction
	CCounterSpell* pSpell = AddCounterInstant(this, BLUE_MANA_TEXT);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, FALSE, CManaCost::AllCostColors);
	pSpell->SetExtraActionValueVector();
	pSpell->SetCanBeDenied();
	pSpell->SetExtraCostToDenialCost();
}

//____________________________________________________________________________
//
CWailofWarCard::CWailofWarCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wail of War"), CardType::Instant, nID)
{
	// Choose one -
	// - Creatures target opponent controls get -1/-1 until end of turn.
	CTargetSpell* pShrink = AddPlayerInstant(this, _T("2") BLACK_MANA_TEXT, &CWailofWarCard::BeforeShrink);
	pShrink->GetTargeting()->SetIncludeOpponentPlayersOnly();
	pShrink->SetAbilityText(_T("Creatures target opponent controls get -1/-1 until end of turn. Casts"));

	// - Return up to two target creature cards from your graveyard to your hand.
	CTargetSpell* pReturn = AddGraveyardInstant(this, _T("2") BLACK_MANA_TEXT, new CardTypeComparer(CardType::Creature, false),
		&CWailofWarCard::BeforeReturn);
	pReturn->GetTargeting()->SetSubjectCount(0, 2);
	pReturn->SetMainSpell(FALSE);
	pReturn->SetAbilityText(_T("Return up to two target creature cards from your graveyard to your hand. Casts"));
}

bool CWailofWarCard::BeforeShrink(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pOpponent, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), -1, -1);
	return false;
}

bool CWailofWarCard::BeforeReturn(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CTdmSiegeBase::CTdmSiegeBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strMode1, LPCTSTR strMode2)
	: CInPlaySpellCard(pGame, strCardName, CardType::GlobalEnchantment, nID, strCost, AbilityType::Enchantment)
	, m_ModeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CTdmSiegeBase::OnModeSelected))
	, m_strMode1(strMode1)
	, m_strMode2(strMode2)
	, m_nMode(0)
	, m_nStaticMode(0)
	, m_bStaticAdded(FALSE)
{
}

void CTdmSiegeBase::SetStaticMode(int nMode, CCardAbilityModifier::CreateAbilityCallback callback)
{
	m_nStaticMode = nMode;
	m_StaticCallback = callback;
}

void CTdmSiegeBase::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType,
	CardPlacement cardPlacement, BOOL can_dredge)
{
	bool bBattlefield = (GetZoneId() == ZoneId::Battlefield) || (GetZoneId() == ZoneId::_PhasedOut);

	if (!bBattlefield && pToZone->GetZoneId() == ZoneId::Battlefield)
	{
		// As this enchantment enters, choose <clan> or <clan>.
		m_nMode = 0;
		std::vector<SelectionEntry> entries;
		for (int i = 1; i <= 2; ++i)
		{
			SelectionEntry entry;
			entry.dwContext = i;
			entry.strText.Format(_T("Choose %s for %s"), i == 1 ? (LPCTSTR)m_strMode1 : (LPCTSTR)m_strMode2, GetCardName(TRUE));
			entries.push_back(entry);
		}
		m_ModeSelection.AddSelectionRequest(entries, 1, 1, NULL, GetController());
	}

	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);

	if (bBattlefield && pToZone->GetZoneId() != ZoneId::Battlefield)
	{
		EndStaticMode();
		m_nMode = 0;
	}
}

void CTdmSiegeBase::OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			m_nMode = (int)it->dwContext;

			// The static ability of the chosen mode (as the bonus of Rally the Ranks)
			if (m_nStaticMode != 0 && m_nMode == m_nStaticMode && !m_bStaticAdded)
			{
				CCardAbilityModifier pStatic = CCardAbilityModifier(m_StaticCallback);
				pStatic.ApplyTo(this);
				m_bStaticAdded = TRUE;

				for (int i = 0; i < GetAbilities().GetSize(); ++i)
				{
					CEnchantment* pEnchantment = dynamic_cast<CEnchantment*>(GetAbilities().GetAt(i).GetPointer());
					if (pEnchantment)
						pEnchantment->StartEnchantment();
				}
			}
			break;
		}
}

void CTdmSiegeBase::EndStaticMode()
{
	if (!m_bStaticAdded)
		return;

	for (int i = 0; i < GetAbilities().GetSize(); ++i)
	{
		CEnchantment* pEnchantment = dynamic_cast<CEnchantment*>(GetAbilities().GetAt(i).GetPointer());
		if (pEnchantment)
			pEnchantment->EndEnchantment();
	}

	CCardAbilityModifier pStatic = CCardAbilityModifier(m_StaticCallback);
	pStatic.RemoveFrom(this);
	m_bStaticAdded = FALSE;
}

//____________________________________________________________________________
//
CTdmDragonstormBase::CTdmDragonstormBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost)
	: CInPlaySpellCard(pGame, strCardName, CardType::GlobalEnchantment, nID, strCost, AbilityType::Enchantment)
{
	// When a Dragon you control enters, return this enchantment to its owner's hand.
	AddAnotherTypeEntersTrigger(this, CREATURE_TYPE(Dragon), FALSE, &CTdmDragonstormBase::BeforeReturnToHand);
}

bool CTdmDragonstormBase::BeforeReturnToHand(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CAllOutAssaultCard::CAllOutAssaultCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("All-Out Assault"), CardType::GlobalEnchantment, nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// Creatures you control get +1/+1 and have deathtouch.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AnyCreatureComparer,
			Power(+1), Life(+1)));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Deathtouch);
	cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
	AddAbility(cpAbility.GetPointer());

	// When this enchantment enters, if it's your main phase, there is an additional combat phase after this phase followed by an
	// additional main phase. When you next attack this turn, untap each creature you control.
	// Not implemented: the engine has no additional combat phases
}

//____________________________________________________________________________
//
CAwakentheHonoredDeadCard::CAwakentheHonoredDeadCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Awaken the Honored Dead"), CardType::GlobalEnchantment, nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_ReturnFilter(_T("a creature or land card"), _T("creature or land cards"),
		new OrCardComparer(new CardTypeComparer(CardType::Creature, false), new CardTypeComparer(CardType::_Land, false)))
{
	// I - Destroy target nonland permanent.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(1,
		CAbility::ResolutionStartedCallback(this, &CAwakentheHonoredDeadCard::BeforeChapter1), Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));

	// II - Mill three cards.
	SAGA_CHAPTER(2, CAwakentheHonoredDeadCard, BeforeChapter2);

	// III - You may discard a card. When you do, return target creature or land card from your graveyard to your hand.
	// (the card is chosen as the chapter resolves, after the discard)
	SAGA_CHAPTER(3, CAwakentheHonoredDeadCard, BeforeChapter3);
}

bool CAwakentheHonoredDeadCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

bool CAwakentheHonoredDeadCard::BeforeChapter2(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	return true;
}

bool CAwakentheHonoredDeadCard::BeforeChapter3(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	if (nBefore == 0)
		return true;

	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() < nBefore &&
		m_ReturnFilter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &m_ReturnFilter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CBarrensteppeSiegeCard::CBarrensteppeSiegeCard(CGame* pGame, UINT nID)
	: CTdmSiegeBase(pGame, _T("Barrensteppe Siege"), nID, _T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, _T("Abzan"), _T("Mardu"))
	, m_nDeathTurn(-1)
{
	// Abzan - At the beginning of your end step, put a +1/+1 counter on each creature you control.
	// Mardu - At the beginning of your end step, if a creature died under your control this turn, each opponent sacrifices a
	// creature of their choice.
	AddStepTrigger(this, NodeId::EndStep, false, &CBarrensteppeSiegeCard::SetEndContext, &CBarrensteppeSiegeCard::BeforeEnd);

	// (remembers the turn a creature died under your control)
	AddDeathCounter(this, &CBarrensteppeSiegeCard::SetDeathContext, TRUE);
}

bool CBarrensteppeSiegeCard::SetDeathContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDeathTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CBarrensteppeSiegeCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (m_nMode == 1)
		return true;
	return m_nMode == 2 && m_nDeathTurn == GetGame()->GetGameTurnNumber();
}

bool CBarrensteppeSiegeCard::BeforeEnd(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (m_nMode == 1)
	{
		CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
		CCountedCardContainer creatures;
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
				creatures.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
		for (int i = 0; i < creatures.GetSize(); ++i)
			AddPlusCounter(creatures.GetAt(i), 1);
	}
	else if (m_nMode == 2)
		EachOpponentSacrifices(GetGame(), pController, CCardFilter::GetFilter(_T("creatures")));
	return true;
}

//____________________________________________________________________________
//
CBreachingDragonstormCard::CBreachingDragonstormCard(CGame* pGame, UINT nID)
	: CTdmDragonstormBase(pGame, _T("Breaching Dragonstorm"), nID, _T("4") RED_MANA_TEXT)
{
	// When this enchantment enters, exile cards from the top of your library until you exile a nonland card. You may cast it
	// without paying its mana cost if that spell's mana value is 8 or less. If you don't, put that card into your hand.
	// Partial: the engine can't cast a card without paying its mana cost; the nonland card is put into your hand.
	AddEnterTrigger(this, &CBreachingDragonstormCard::BeforeExile);
}

bool CBreachingDragonstormCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	while (pLibrary->GetSize() > 0)
	{
		CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
		CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pTop);
		if (pTop->GetZoneId() != ZoneId::Exile)
			break;
		if (!pTop->GetCardType().IsLand())
		{
			CMoveCardModifier(ZoneId::Exile, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pTop);
			break;
		}
	}
	return true;
}

//____________________________________________________________________________
//
// The color (0-4: white, blue, black, red, green) of Call the Spirit Dragons
static BOOL TdmHasColor(CCard* pCard, int nColor)
{
	switch (nColor)
	{
	case 0: return CardTypeComparer(CardType::White, false)(pCard);
	case 1: return CardTypeComparer(CardType::Blue, false)(pCard);
	case 2: return CardTypeComparer(CardType::Black, false)(pCard);
	case 3: return CardTypeComparer(CardType::Red, false)(pCard);
	default: return CardTypeComparer(CardType::Green, false)(pCard);
	}
}

// Looks for a different Dragon for the color nColor (an augmenting path of a bipartite matching)
static bool TdmMatchColor(int nColor, const std::vector<std::vector<bool> >& colors, std::vector<int>& dragonColor,
	std::vector<bool>& seen)
{
	for (size_t d = 0; d < dragonColor.size(); ++d)
	{
		if (!colors[nColor][d] || seen[d])
			continue;
		seen[d] = true;
		if (dragonColor[d] < 0 || TdmMatchColor(dragonColor[d], colors, dragonColor, seen))
		{
			dragonColor[d] = nColor;
			return true;
		}
	}
	return false;
}

CCalltheSpiritDragonsCard::CCalltheSpiritDragonsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Call the Spirit Dragons"), CardType::GlobalEnchantment, nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// Dragons you control have indestructible.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Dragon), false),
				Power(+0), Life(+0)));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Indestructible);
		cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your upkeep, for each color, put a +1/+1 counter on a Dragon you control of that color. If you put
	// +1/+1 counters on five Dragons this way, you win the game.
	// (the Dragons are chosen to put the counters on as many different Dragons as possible)
	AddStepTrigger<CCalltheSpiritDragonsCard>(this, NodeId::UpkeepStep, false, NULL, &CCalltheSpiritDragonsCard::BeforeCounters);
}

bool CCalltheSpiritDragonsCard::BeforeCounters(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer dragons;
	GetCreaturesOfType(GetGame(), pController, CREATURE_TYPE(Dragon), dragons);
	int nDragons = dragons.GetSize();
	if (nDragons == 0)
		return true;

	std::vector<std::vector<bool> > colors(5, std::vector<bool>(nDragons, false));
	for (int c = 0; c < 5; ++c)
		for (int d = 0; d < nDragons; ++d)
			colors[c][d] = TdmHasColor(dragons.GetAt(d), c) ? true : false;

	// The most different Dragons for the colors
	std::vector<int> dragonColor(nDragons, -1);
	for (int c = 0; c < 5; ++c)
	{
		std::vector<bool> seen(nDragons, false);
		TdmMatchColor(c, colors, dragonColor, seen);
	}

	std::vector<bool> counted(nDragons, false);
	for (int c = 0; c < 5; ++c)
	{
		int nChosen = -1;
		for (int d = 0; d < nDragons && nChosen < 0; ++d)
			if (dragonColor[d] == c)
				nChosen = d;
		for (int d = 0; d < nDragons && nChosen < 0; ++d)
			if (colors[c][d])
				nChosen = d;
		if (nChosen < 0)
			continue;

		CCard* pDragon = dragons.GetAt(nChosen);
		if (pDragon->GetZoneId() == ZoneId::Battlefield)
		{
			AddPlusCounter(pDragon, 1);
			counted[nChosen] = true;
		}
	}

	int nCounted = 0;
	for (int d = 0; d < nDragons; ++d)
		if (counted[d])
			++nCounted;

	if (nCounted >= 5)
	{
		// You win the game.
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			if (GetGame()->GetPlayer(ip) != pController)
				GetGame()->GetPlayer(ip)->SetLostByOtherReasons();
	}
	return true;
}

//____________________________________________________________________________
//
CCorrodingDragonstormCard::CCorrodingDragonstormCard(CGame* pGame, UINT nID)
	: CTdmDragonstormBase(pGame, _T("Corroding Dragonstorm"), nID, _T("1") BLACK_MANA_TEXT)
{
	// When this enchantment enters, each opponent loses 2 life and you gain 2 life. Surveil 2.
	AddEnterTrigger(this, &CCorrodingDragonstormCard::BeforeDrain);
}

bool CCorrodingDragonstormCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrainOpponentsAndGain(this, pController, 2);
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CDragonbackAssaultCard::CDragonbackAssaultCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dragonback Assault"), CardType::GlobalEnchantment, nID,
		_T("3") GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, it deals 3 damage to each creature and each planeswalker.
	AddEnterTrigger(this, &CDragonbackAssaultCard::BeforeDamage);

	// Landfall - Whenever a land you control enters, create a 4/4 red Dragon creature token with flying.
	AddLandfallTrigger(this, &CDragonbackAssaultCard::BeforeDragon);
}

bool CDragonbackAssaultCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCreaturesAndPlaneswalkers(GetGame(), cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(i), 3);
	return true;
}

bool CDragonbackAssaultCard::BeforeDragon(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Dragon (H)"), 55027, 1);
	return true;
}

//____________________________________________________________________________
//
CEncroachingDragonstormCard::CEncroachingDragonstormCard(CGame* pGame, UINT nID)
	: CTdmDragonstormBase(pGame, _T("Encroaching Dragonstorm"), nID, _T("3") GREEN_MANA_TEXT)
{
	// When this enchantment enters, search your library for up to two basic land cards, put them onto the battlefield tapped,
	// then shuffle.
	AddEnterTrigger(this, &CEncroachingDragonstormCard::BeforeSearch);
}

bool CEncroachingDragonstormCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 2, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

//____________________________________________________________________________
//
CFireRimFormCard::CFireRimFormCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Fire-Rim Form"), nID,
		_T("1") RED_MANA_TEXT,
		Power(+2), Life(+0))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this Aura enters, enchanted creature gains first strike until end of turn.
	AddEnterTrigger(this, &CFireRimFormCard::BeforeFirstStrike);

	// Enchanted creature gets +2/+0.
}

bool CFireRimFormCard::BeforeFirstStrike(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetEnchantedOn());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddFirstStrike(TRUE);
	return true;
}

//____________________________________________________________________________
//
CFreshStartCard::CFreshStartCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Fresh Start"), nID,
		_T("1") BLUE_MANA_TEXT,
		Power(-5), Life(+0))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Enchanted creature gets -5/-0 and loses all abilities.
	// Partial: the engine can't remove all the abilities of a creature
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
}

//____________________________________________________________________________
//
CFrostcliffSiegeCard::CFrostcliffSiegeCard(CGame* pGame, UINT nID)
	: CTdmSiegeBase(pGame, _T("Frostcliff Siege"), nID, _T("1") BLUE_MANA_TEXT RED_MANA_TEXT, _T("Jeskai"), _T("Temur"))
	, m_nDrawTurn(-1)
{
	// Jeskai - Whenever one or more creatures you control deal combat damage to a player, draw a card.
	// (as Storm the Vault in Rivals of Ixalan: once each turn)
	{
		counted_ptr<DamageTriggeredAbility> cpAbility(::CreateObject<DamageTriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->SetOptionalType(DamageTriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(DamageTriggeredAbility::ContextFunction(this, &CFrostcliffSiegeCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFrostcliffSiegeCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// Temur - Creatures you control get +1/+0 and have trample and haste.
	SetStaticMode(2, CCardAbilityModifier::CreateAbilityCallback(this, &CFrostcliffSiegeCard::CreateTemurAbility));
}

bool CFrostcliffSiegeCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (m_nMode != 1 || !pToPlayer || pToPlayer == GetController())
		return false;

	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn == m_nDrawTurn)
		return false;

	m_nDrawTurn = nTurn;
	return true;
}

bool CFrostcliffSiegeCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

counted_ptr<CAbility> CFrostcliffSiegeCard::CreateTemurAbility(CCard* pCard)
{
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AnyCreatureComparer,
			Power(+1), Life(+0), CreatureKeyword::Trample | CreatureKeyword::Haste));

	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->SetAbilityName(_T("Frostcliff Siege Temur"));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGlacierwoodSiegeCard::CGlacierwoodSiegeCard(CGame* pGame, UINT nID)
	: CTdmSiegeBase(pGame, _T("Glacierwood Siege"), nID, _T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, _T("Temur"), _T("Sultai"))
{
	// Temur - Whenever you cast an instant or sorcery spell, target player mills four cards.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		SetChapterPlayerTarget(&cpAbility->GetTargeting(), FALSE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGlacierwoodSiegeCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGlacierwoodSiegeCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}

	// Sultai - You may play lands from your graveyard.
	SetStaticMode(2, CCardAbilityModifier::CreateAbilityCallback(this, &CGlacierwoodSiegeCard::CreateSultaiAbility));
}

bool CGlacierwoodSiegeCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return m_nMode == 1;
}

bool CGlacierwoodSiegeCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 4);
	return false;
}

counted_ptr<CAbility> CGlacierwoodSiegeCard::CreateSultaiAbility(CCard* pCard)
{
	// (as Crucible of Worlds)
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this,
			PlayerEffectType::PlayCardsFromGraveyard,
			(int)CCardFilter::GetFilter(_T("lands"))));
	cpAbility->SetAffectControllerOnly();
	cpAbility->SetAbilityName(_T("Glacierwood Siege Sultai"));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CHollowmurkSiegeCard::CHollowmurkSiegeCard(CGame* pGame, UINT nID)
	: CTdmSiegeBase(pGame, _T("Hollowmurk Siege"), nID, BLACK_MANA_TEXT GREEN_MANA_TEXT, _T("Sultai"), _T("Abzan"))
	, m_nDrawTurn(-1)
{
	// Sultai - Whenever a counter is put on a creature you control, draw a card. This ability triggers only once each turn.
	// (as Simic Ascendancy in Ravnica Allegiance)
	{
		counted_ptr<CounterTriggeredAbility> cpAbility(::CreateObject<CounterTriggeredAbility>(this));

		cpAbility->SetOptionalType(CounterTriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
		cpAbility->SetContextFunction(CounterTriggeredAbility::ContextFunction(this, &CHollowmurkSiegeCard::SetCounterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHollowmurkSiegeCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// Abzan - Whenever you attack, put a +1/+1 counter on target attacking creature. It gains menace until end of turn.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::DeclareAttackersStep2));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHollowmurkSiegeCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHollowmurkSiegeCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHollowmurkSiegeCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (m_nMode != 1 || !pFromCard || !pFromCard->GetCardType().IsCreature() || pFromCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (n_value <= old)
		return false;

	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn == m_nDrawTurn)
		return false;

	m_nDrawTurn = nTurn;
	return true;
}

bool CHollowmurkSiegeCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CHollowmurkSiegeCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nMode == 2 && BlbIsAttacking(GetController());
}

bool CHollowmurkSiegeCard::BeforeCounter(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		AddPlusCounter(pCreature, 1);
		pCreature->GetCreatureKeyword()->AddCantBeBlockedByOne(TRUE);
	}
	return false;
}

//____________________________________________________________________________
//
CRediscovertheWayCard::CRediscovertheWayCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Rediscover the Way"), CardType::GlobalEnchantment, nID,
		BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_nTurn(-1)
{
	// I, II - Look at the top three cards of your library. Put one of them into your hand and the rest on the bottom of your
	// library in any order.
	SAGA_CHAPTER(1, CRediscovertheWayCard, BeforeChapter12);
	SAGA_CHAPTER(2, CRediscovertheWayCard, BeforeChapter12);

	// III - Whenever you cast a noncreature spell this turn, target creature you control gains double strike until end of turn.
	// (the Saga is sacrificed after this chapter: a trigger that works from the graveyard during the turn the chapter resolved,
	// as Battle of Frost and Fire in Kaldheim)
	SAGA_CHAPTER(3, CRediscovertheWayCard, BeforeChapter3);

	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCastAny > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRediscovertheWayCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRediscovertheWayCard::BeforeDoubleStrike));
	AddAbility(cpAbility.GetPointer());
}

bool CRediscovertheWayCard::BeforeChapter12(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 3, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

bool CRediscovertheWayCard::BeforeChapter3(CAbilityAction* pAction)
{
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CRediscovertheWayCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetZoneId() == ZoneId::Graveyard && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CRediscovertheWayCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddDoubleStrike(TRUE);
	return false;
}

//____________________________________________________________________________
//
CReverberatingSummonsCard::CReverberatingSummonsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Reverberating Summons"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of each combat, if you've cast two or more spells this turn, this enchantment becomes a 3/3 Monk creature
	// with haste in addition to its other types until end of turn.
	// (as Crawling Barrens in Zendikar Rising: the creature it becomes is the ATokens token Reverberating Summons (Monk))
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CReverberatingSummonsCard::SetCombatContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReverberatingSummonsCard::BeforeAnimate));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{R}, Discard your hand, Sacrifice this enchantment: Draw two cards.
	// (the hand is discarded as the ability resolves)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") RED_MANA_TEXT));
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("Discard your hand, draw two cards. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReverberatingSummonsCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CReverberatingSummonsCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController() && GetController()->GetTurnCastedSpellCount() >= 2;
}

bool CReverberatingSummonsCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || GetIsAlsoA())
		return true;

	// Until end of turn (as Reptilian Reflection in Ikoria)
	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(_T("Reverberating Summons (Monk)"), 64292, pAction->GetController());
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(this);
	pRemove.ApplyTo(this);
	return true;
}

bool CReverberatingSummonsCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	while (pHand->GetSize() > 0)
	{
		int nBefore = pHand->GetSize();
		CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pController).ApplyTo(pHand->GetAt(nBefore - 1));
		if (pHand->GetSize() >= nBefore)
			break;
	}
	DrawCards(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CRevivaloftheAncestorsCard::CRevivaloftheAncestorsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Revival of the Ancestors"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Create three 1/1 white Spirit creature tokens.
	SAGA_CHAPTER(1, CRevivaloftheAncestorsCard, BeforeChapter1);

	// II - Distribute three +1/+1 counters among one, two, or three target creatures you control.
	// (with two targets, the first one gets two counters)
	CTargeting* pTargeting = m_Saga.AddChapterTarget(2,
		CAbility::ResolutionStartedCallback(this, &CRevivaloftheAncestorsCard::BeforeChapter2), Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(1, 3);

	// III - Creatures you control gain trample and lifelink until end of turn.
	SAGA_CHAPTER(3, CRevivaloftheAncestorsCard, BeforeChapter3);
}

bool CRevivaloftheAncestorsCard::BeforeChapter1(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Spirit (AP)"), 55338, 3);
	return true;
}

bool CRevivaloftheAncestorsCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetAnyCardTargets(pAction, targets);

	CCountedCardContainer creatures;
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			creatures.AddCard(targets.GetAt(i), CardPlacement::Top);

	int nCount = creatures.GetSize();
	for (int i = 0; i < nCount; ++i)
	{
		int nCounters = 1;
		if (nCount == 1)
			nCounters = 3;
		else if (nCount == 2 && i == 0)
			nCounters = 2;
		AddPlusCounter(creatures.GetAt(i), nCounters);
	}
	return false;
}

bool CRevivaloftheAncestorsCard::BeforeChapter3(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature())
		{
			pCreature->GetCreatureKeyword()->AddTrample(TRUE);
			pCreature->GetCardKeyword()->AddLifelink(TRUE);
		}
	}
	return true;
}

//____________________________________________________________________________
//
CRingingStrikeMasteryCard::CRingingStrikeMasteryCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Ringing Strike Mastery"), nID,
		BLUE_MANA_TEXT,
		Power(+0), Life(+0))
{
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// When this Aura enters, tap enchanted creature.
	AddEnterTrigger(this, &CRingingStrikeMasteryCard::BeforeTap);

	// Enchanted creature doesn't untap during its controller's untap step.
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);

	// Enchanted creature has "{5}: Untap this creature." (as Compulsory Rest in Amonkhet)
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().LinkCardModifier(
		new CCardAbilityModifier(CCardAbilityModifier::CreateAbilityCallback(this, &CRingingStrikeMasteryCard::CreateUntapAbility)));
}

bool CRingingStrikeMasteryCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCreature);
	return true;
}

counted_ptr<CAbility> CRingingStrikeMasteryCard::CreateUntapAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(pCard,
			_T("5")));

	cpAbility->SetAbilityText(_T("Untap this creature (Ringing Strike Mastery). Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRingingStrikeMasteryCard::BeforeUntap));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CRingingStrikeMasteryCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CRoarofEndlessSongCard::CRoarofEndlessSongCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Roar of Endless Song"), CardType::GlobalEnchantment, nID,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I, II - Create a 5/5 green Elephant creature token.
	SAGA_CHAPTER(1, CRoarofEndlessSongCard, BeforeElephant);
	SAGA_CHAPTER(2, CRoarofEndlessSongCard, BeforeElephant);

	// III - Double the power and toughness of each creature you control until end of turn.
	SAGA_CHAPTER(3, CRoarofEndlessSongCard, BeforeChapter3);
}

bool CRoarofEndlessSongCard::BeforeElephant(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Elephant (F)"), 55339, 1);
	return true;
}

bool CRoarofEndlessSongCard::BeforeChapter3(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer creatures;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
			creatures.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature)
			DoublePowerToughness(pCreature);
	}
	return true;
}

//____________________________________________________________________________
//
CRoilingDragonstormCard::CRoilingDragonstormCard(CGame* pGame, UINT nID)
	: CTdmDragonstormBase(pGame, _T("Roiling Dragonstorm"), nID, _T("1") BLUE_MANA_TEXT)
{
	// When this enchantment enters, draw two cards, then discard a card.
	AddEnterTrigger(this, &CRoilingDragonstormCard::BeforeLoot);
}

bool CRoilingDragonstormCard::BeforeLoot(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	DiscardCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CSmileatDeathCard::CSmileatDeathCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Smile at Death"), CardType::GlobalEnchantment, nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_ReturnFilter(_T("a creature card with power 2 or less"), _T("creature cards with power 2 or less"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new NegateCardComparer(new TdmPowerAtLeastComparer(3))))
{
	// At the beginning of your upkeep, return up to two target creature cards with power 2 or less from your graveyard to the
	// battlefield. Put a +1/+1 counter on each of those creatures.
	// (the cards are chosen as the ability resolves)
	AddStepTrigger<CSmileatDeathCard>(this, NodeId::UpkeepStep, false, NULL, &CSmileatDeathCard::BeforeReturn);
}

bool CSmileatDeathCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);

	CCountedCardContainer candidates;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (m_ReturnFilter.IsCardIncluded(pGraveyard->GetAt(i)))
			candidates.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	if (candidates.GetSize() == 0)
		return true;

	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 2, &m_ReturnFilter, ZoneId::Battlefield, MoveType::Others);

	for (int i = 0; i < candidates.GetSize(); ++i)
		if (candidates.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(candidates.GetAt(i), 1);
	return true;
}

//____________________________________________________________________________
//
// The attacking creatures of every player (the cost reduction of Static Snare)
static int TdmCountAllAttacking(CCard* pCard)
{
	CGame* pGame = pCard->GetGame();
	int nCount = 0;
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		nCount += CountAttackingCreatures(pGame, pGame->GetPlayer(ip));
	return nCount;
}

CStaticSnareCard::CStaticSnareCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Static Snare"), CardType::GlobalEnchantment, nID,
		_T("4") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// This spell costs {1} less to cast for each attacking creature.
	AddCountReductionSpells(this, m_Reductions, 4, WHITE_MANA_TEXT, 1, &TdmCountAllAttacking);

	// When this enchantment enters, exile target artifact or creature an opponent controls until this enchantment leaves the
	// battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CStaticSnareCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CStaticSnareCard::BeforeReturn);
}

bool CStaticSnareCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CStaticSnareCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CStillnessinMotionCard::CStillnessinMotionCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Stillness in Motion"), CardType::GlobalEnchantment, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of your upkeep, mill three cards. Then if your library has no cards in it, exile this enchantment and put
	// five cards from your graveyard on top of your library in any order.
	AddStepTrigger<CStillnessinMotionCard>(this, NodeId::UpkeepStep, false, NULL, &CStillnessinMotionCard::BeforeMill);
}

bool CStillnessinMotionCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 3);

	if (pController->GetZoneById(ZoneId::Library)->GetSize() > 0)
		return true;

	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(this);

	int nCount = pController->GetZoneById(ZoneId::Graveyard)->GetSize();
	if (nCount > 5)
		nCount = 5;
	if (nCount > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, nCount, nCount, CCardFilter::GetFilter(_T("cards")), ZoneId::Library, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CStormplainDetainmentCard::CStormplainDetainmentCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Stormplain Detainment"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, exile target nonland permanent an opponent controls until this enchantment leaves the
	// battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CStormplainDetainmentCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CStormplainDetainmentCard::BeforeReturn);
}

bool CStormplainDetainmentCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CStormplainDetainmentCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTeemingDragonstormCard::CTeemingDragonstormCard(CGame* pGame, UINT nID)
	: CTdmDragonstormBase(pGame, _T("Teeming Dragonstorm"), nID, _T("3") WHITE_MANA_TEXT)
{
	// When this enchantment enters, create two 2/2 white Soldier creature tokens.
	AddEnterTrigger(this, &CTeemingDragonstormCard::BeforeSoldiers);
}

bool CTeemingDragonstormCard::BeforeSoldiers(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Soldier (V)"), 55340, 2);
	return true;
}

//____________________________________________________________________________
//
CTheSibsigCeremonyCard::CTheSibsigCeremonyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Sibsig Ceremony"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// Creature spells you cast cost {2} less to cast.
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this,
				new CardTypeComparer(CardType::Creature, false), _T("2")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a creature you control enters, if you cast it, destroy that creature, then create a 2/2 black Zombie Druid
	// creature token. (as Gatekeeper of Malakir: "you cast it" is a move of type Cast)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTheSibsigCeremonyCard::SetEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheSibsigCeremonyCard::BeforeDestroy));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTheSibsigCeremonyCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || moveType != MoveType::Cast)
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CTheSibsigCeremonyCard::BeforeDestroy(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pController);
	CreateTokens(GetGame(), pController, _T("Zombie Druid (A)"), 55341, 1);
	return true;
}

//____________________________________________________________________________
//
CThunderofUnityCard::CThunderofUnityCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Thunder of Unity"), CardType::GlobalEnchantment, nID,
		RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_nTurn2(-1)
	, m_nTurn3(-1)
{
	// I - You draw two cards and you lose 2 life.
	SAGA_CHAPTER(1, CThunderofUnityCard, BeforeChapter1);

	// II, III - Whenever a creature you control enters this turn, each opponent loses 1 life and you gain 1 life.
	// (the Saga is sacrificed after chapter III: a second trigger works from the graveyard during the turn it resolved, as
	// Harald Unites the Elves in Kaldheim)
	SAGA_CHAPTER(2, CThunderofUnityCard, BeforeChapter2);
	SAGA_CHAPTER(3, CThunderofUnityCard, BeforeChapter3);

	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CThunderofUnityCard::SetEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThunderofUnityCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetPlayableFrom(ZoneId::Graveyard);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CThunderofUnityCard::SetGraveyardEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThunderofUnityCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CThunderofUnityCard::BeforeChapter1(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	LoseLife(this, pController, 2);
	return true;
}

bool CThunderofUnityCard::BeforeChapter2(CAbilityAction* pAction)
{
	m_nTurn2 = GetGame()->GetGameTurnNumber();
	return true;
}

bool CThunderofUnityCard::BeforeChapter3(CAbilityAction* pAction)
{
	m_nTurn3 = GetGame()->GetGameTurnNumber();
	return true;
}

bool CThunderofUnityCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	return GetZoneId() == ZoneId::Battlefield && (nTurn == m_nTurn2 || nTurn == m_nTurn3);
}

bool CThunderofUnityCard::SetGraveyardEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetZoneId() == ZoneId::Graveyard && GetGame()->GetGameTurnNumber() == m_nTurn3;
}

bool CThunderofUnityCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponentsAndGain(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CWarEffortCard::CWarEffortCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("War Effort"), CardType::GlobalEnchantment, nID,
		_T("3") RED_MANA_TEXT, AbilityType::Enchantment)
{
	// Creatures you control get +1/+0.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+1), Life(+0)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you attack, create a 1/1 red Warrior creature token that's tapped and attacking. Sacrifice it at the beginning of
	// the next end step. (as Mobilize and Dalkovan Encampment)
	{
		typedef
			TTriggeredAbility< CAttackingTokenCreationAbility, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::DeclareAttackersStep2));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetTokenName(_T("Warrior (Mobilize)"));
		cpAbility->SetTokenuID(55337);
		cpAbility->SetTokenNumber(1);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWarEffortCard::SetAttackContext));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CWarEffortCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (!BlbIsAttacking(GetController()))
		return false;
	triggerContext.nValue1 = 1;
	return true;
}

//____________________________________________________________________________
//
CWindcragSiegeCard::CWindcragSiegeCard(CGame* pGame, UINT nID)
	: CTdmSiegeBase(pGame, _T("Windcrag Siege"), nID, _T("1") RED_MANA_TEXT WHITE_MANA_TEXT, _T("Mardu"), _T("Jeskai"))
{
	// Mardu - If a creature attacking causes a triggered ability of a permanent you control to trigger, that ability triggers an
	// additional time.
	// Not implemented: the engine can't make an ability trigger an additional time

	// Jeskai - At the beginning of your upkeep, create a 1/1 red Goblin creature token. It gains lifelink and haste until end of
	// turn.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CWindcragSiegeCard::SetUpkeepContext, &CWindcragSiegeCard::BeforeGoblin);
}

bool CWindcragSiegeCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nMode == 2;
}

bool CWindcragSiegeCard::BeforeGoblin(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Goblin (N)"), 55020, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
	{
		CCreatureCard* pGoblin = dynamic_cast<CCreatureCard*>(tokens.GetAt(i));
		if (pGoblin && pGoblin->GetZoneId() == ZoneId::Battlefield)
		{
			pGoblin->GetCardKeyword()->AddLifelink(TRUE);
			pGoblin->GetCreatureKeyword()->AddHaste(TRUE);
		}
	}
	return true;
}

//____________________________________________________________________________
//
CWingspanStrideCard::CWingspanStrideCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Wingspan Stride"), nID,
		BLUE_MANA_TEXT,
		Power(+1), Life(+1), CreatureKeyword::Flying)
{
	// Enchanted creature gets +1/+1 and has flying.

	// {2}{U}: Return this Aura to its owner's hand.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Return this Aura to its owner's hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWingspanStrideCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CWingspanStrideCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CTdmMonumentBase::CTdmMonumentBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strFilterName)
	: CInPlaySpellCard(pGame, strCardName, CardType::Artifact, nID, _T("2"), AbilityType::Artifact)
{
	// (as Esper Panorama in Shards of Alara)
	m_LandFilter.AddComparer(new CardTypeComparer(landTypes, false));
	m_LandFilter.AddComparer(new CardTypeComparer(CardType::BasicLand, false));
	m_LandFilter.SetFilterName(strFilterName, strFilterName);

	// When this artifact enters, search your library for a basic <land type> card, reveal it, put it into your hand, then
	// shuffle.
	AddEnterTrigger(this, &CTdmMonumentBase::BeforeSearch);
}

bool CTdmMonumentBase::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_LandFilter);
	return true;
}

// "<cost>, {T}, Sacrifice this artifact: <effect>. Activate only as a sorcery." of the Monuments
static void TdmSetMonumentCosts(CAbility* pAbility)
{
	pAbility->AddTapCost();
	pAbility->AddSacrificeCost();
	pAbility->SetAbilityType((pAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
}

// "<cost>, {T}, Sacrifice this artifact: Create <n> <token>. Activate only as a sorcery."
static void TdmAddMonumentTokenAbility(CCard* pCard, LPCTSTR strCost, LPCTSTR strToken, UINT uTokenID, int nCount)
{
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(pCard,
			strCost,
			strToken, uTokenID,
			nCount));
	TdmSetMonumentCosts(cpAbility.GetPointer());
	pCard->AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CAbzanMonumentCard::CAbzanMonumentCard(CGame* pGame, UINT nID)
	: CTdmMonumentBase(pGame, _T("Abzan Monument"), nID, CardType::Plains | CardType::Swamp | CardType::Forest,
		_T("a basic Plains, Swamp, or Forest card"))
{
	// {1}{W}{B}{G}, {T}, Sacrifice this artifact: Create an X/X white Spirit creature token, where X is the greatest toughness
	// among creatures you control. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT));
	TdmSetMonumentCosts(cpAbility.GetPointer());
	cpAbility->SetAbilityText(_T("Create an X/X white Spirit token (X: the greatest toughness among your creatures). Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAbzanMonumentCard::BeforeSpirit));
	AddAbility(cpAbility.GetPointer());
}

bool CAbzanMonumentCard::BeforeSpirit(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	int nX = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && (int)pCreature->GetToughness() > nX)
			nX = (int)pCreature->GetToughness();
	}

	// (a 0/0 token whose base power and toughness are set, as Manaform Hellkite in Innistrad: Crimson Vow)
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Spirit (AQ)"), 55342, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	for (int i = 0; i < tokens.GetSize(); ++i)
		SetBasePowerToughness(tokens.GetAt(i), nX, nX, FALSE);
	return true;
}

//____________________________________________________________________________
//
CCoriSteelCutterCard::CCoriSteelCutterCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Cori-Steel Cutter"), CardType::Null, nID, _T("1") RED_MANA_TEXT)
{
	// Equipped creature gets +1/+1 and has trample and haste. Equip {1}{R}
	AddSimpleEquip(this, _T("1") RED_MANA_TEXT, 1, 1, CreatureKeyword::Trample | CreatureKeyword::Haste);

	// Flurry - Whenever you cast your second spell each turn, create a 1/1 white Monk creature token with prowess. You may attach
	// this Equipment to it. (the Equipment is attached to the token)
	AddSecondSpellTrigger(this, &CCoriSteelCutterCard::SetSecondSpellContext, &CCoriSteelCutterCard::BeforeMonk);
}

bool CCoriSteelCutterCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CCoriSteelCutterCard::BeforeMonk(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Monk (A)"), 55024, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	if (tokens.GetSize() > 0 && GetZoneId() == ZoneId::Battlefield)
		AttachEquipment(this, tokens.GetAt(0));
	return true;
}

//____________________________________________________________________________
//
CDragonbroodsRelicCard::CDragonbroodsRelicCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dragonbroods' Relic"), CardType::Artifact, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Artifact)
{
	// {T}, Tap an untapped creature you control: Add one mana of any color.
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddTapCardCost(1, CCardFilter::GetFilter(_T("creatures")));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{W}{U}{B}{R}{G}, Sacrifice this artifact: Create a 4/4 Dragon creature token named Reliquary Dragon that's all colors.
	// It has flying, lifelink, and "When this token enters, it deals 3 damage to any target." Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this,
				_T("3") WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT,
				_T("Reliquary Dragon (A)"), 55344,
				1));
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CDragonfireBladeCard::CDragonfireBladeCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Dragonfire Blade"), CardType::Null, nID, _T("1"))
{
	// Equipped creature gets +2/+2 and has hexproof from monocolored.
	// Partial: "hexproof from" can't be granted to another permanent (CHexproofFromSupport is the permanent's own)

	// Equip {4}. This ability costs {1} less to activate for each color of the creature it targets.
	// (one equip ability for each number of colors, as the two equip abilities of Blackblade Reforged in Dominaria)
	LPCTSTR costs[] = { _T("4"), _T("3"), _T("2"), _T("1"), _T("") };
	for (int k = 0; k <= 4; ++k)
	{
		counted_ptr<CEquipAbility> cpAbility(
			::CreateObject<CEquipAbility>(this, costs[k],
				k == 0 ? (CardComparer*)new AnyCreatureComparer : (CardComparer*)new TdmColorCountComparer(k)));
		AddEquipBonus(cpAbility.GetPointer(), this, 2, 2, CreatureKeyword::Null);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDragonfireBladeCard::BeforeEquip));
		if (k > 0)
		{
			CString strText;
			strText.Format(_T("Equip a creature with %d or more colors. Activates"), k);
			cpAbility->SetAbilityText(strText);
		}
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDragonfireBladeCard::BeforeEquip(CAbilityAction* pAction)
{
	UnequipAll(this);
	return true;
}

//____________________________________________________________________________
//
CDragonstormGlobeCard::CDragonstormGlobeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dragonstorm Globe"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// Each Dragon you control enters with an additional +1/+1 counter on it.
	// (a trigger without the stack as the Dragon enters)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Dragon), false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDragonstormGlobeCard::SetDragonContext));
		cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CDragonstormGlobeCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);
}

bool CDragonstormGlobeCard::SetDragonContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || !pCard->GetCardType().IsCreature())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CDragonstormGlobeCard::BeforeCounter(CTriggeredAbility<>::TriggeredActionType* pAction)
{
	CCard* pCard = (CCard*)pAction->GetTriggerContext().nValue1;
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return true;
}

//____________________________________________________________________________
//
CEssenceAnchorCard::CEssenceAnchorCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Essence Anchor"), CardType::Artifact, nID,
		_T("2") BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_nLeftTurn(-1)
{
	// At the beginning of your upkeep, surveil 1.
	AddStepTrigger<CEssenceAnchorCard>(this, NodeId::UpkeepStep, false, NULL, &CEssenceAnchorCard::BeforeSurveil);

	// (remembers the turn a card left your graveyard)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));

		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEssenceAnchorCard::SetLeftGraveyardContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Create a 2/2 black Zombie Druid creature token. Activate only during your turn and only if a card left your graveyard
	// this turn.
	{
		counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this,
				_T(""),
				_T("Zombie Druid (A)"), 55341,
				1));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), &CEssenceAnchorCard::CanCreateZombie);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CEssenceAnchorCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

bool CEssenceAnchorCard::SetLeftGraveyardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nLeftTurn = GetGame()->GetGameTurnNumber();
	return false;
}

BOOL CEssenceAnchorCard::CanCreateZombie(BOOL bIncludeTricks)
{
	return GetGame()->GetActivePlayer() == GetController() && m_nLeftTurn == GetGame()->GetGameTurnNumber();
}

//____________________________________________________________________________
//
CHerdHeirloomCard::CHerdHeirloomCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Herd Heirloom"), CardType::Artifact, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_nChosenTurn(-1)
{
	// {T}: Add one mana of any color. Spend this mana only to cast a creature spell.
	// Partial: the engine has no restricted mana (as Maelstrom of the Spirit Dragon)
	AddAnyColorManaAbility(this);

	// {T}: Until end of turn, target creature you control with power 4 or greater gains trample and "Whenever this creature deals
	// combat damage to a player, draw a card." (the damage trigger is this artifact's, for the creatures chosen this turn)
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T(""),
				new TdmPowerAtLeastComparer(4), FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHerdHeirloomCard::BeforeTrample));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<DamageTriggeredAbility> cpAbility(::CreateObject<DamageTriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->SetOptionalType(DamageTriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(DamageTriggeredAbility::ContextFunction(this, &CHerdHeirloomCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHerdHeirloomCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHerdHeirloomCard::BeforeTrample(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;

	pCreature->GetCreatureKeyword()->AddTrample(TRUE);

	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nChosenTurn != nTurn)
	{
		m_Chosen.RemoveAll();
		m_nChosenTurn = nTurn;
	}
	if (!m_Chosen.HasCard(pCreature))
		m_Chosen.AddCard(pCreature, CardPlacement::Top);
	return false;
}

bool CHerdHeirloomCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (!pFromCard || !pToPlayer || pToPlayer == GetController())
		return false;
	return m_nChosenTurn == GetGame()->GetGameTurnNumber() && m_Chosen.HasCard(pFromCard);
}

bool CHerdHeirloomCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CJeskaiMonumentCard::CJeskaiMonumentCard(CGame* pGame, UINT nID)
	: CTdmMonumentBase(pGame, _T("Jeskai Monument"), nID, CardType::Island | CardType::Mountain | CardType::Plains,
		_T("a basic Island, Mountain, or Plains card"))
{
	// {1}{U}{R}{W}, {T}, Sacrifice this artifact: Create two 1/1 white Bird creature tokens with flying. Activate only as a
	// sorcery.
	TdmAddMonumentTokenAbility(this, _T("1") BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, _T("Bird (A)"), 2770, 2);
}

//____________________________________________________________________________
//
CMarduMonumentCard::CMarduMonumentCard(CGame* pGame, UINT nID)
	: CTdmMonumentBase(pGame, _T("Mardu Monument"), nID, CardType::Mountain | CardType::Plains | CardType::Swamp,
		_T("a basic Mountain, Plains, or Swamp card"))
{
	// {2}{R}{W}{B}, {T}, Sacrifice this artifact: Create three 1/1 red Warrior creature tokens. They gain menace and haste until
	// end of turn. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT));
	TdmSetMonumentCosts(cpAbility.GetPointer());
	cpAbility->SetAbilityText(_T("Create three 1/1 red Warrior tokens with menace and haste until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMarduMonumentCard::BeforeWarriors));
	AddAbility(cpAbility.GetPointer());
}

bool CMarduMonumentCard::BeforeWarriors(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Warrior (G)"), 55343, 3, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
	{
		CCreatureCard* pWarrior = dynamic_cast<CCreatureCard*>(tokens.GetAt(i));
		if (pWarrior && pWarrior->GetZoneId() == ZoneId::Battlefield)
		{
			pWarrior->GetCreatureKeyword()->AddCantBeBlockedByOne(TRUE);
			pWarrior->GetCreatureKeyword()->AddHaste(TRUE);
		}
	}
	return true;
}

//____________________________________________________________________________
//
CMoxJasperCard::CMoxJasperCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mox Jasper"), CardType::Artifact | CardType::Legendary, nID,
		_T("0"), AbilityType::Artifact)
{
	// {T}: Add one mana of any color. Activate only if you control a Dragon. (as Mox Amber in Dominaria)
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), &CMoxJasperCard::ControlsDragon);
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CMoxJasperCard::ControlsDragon(BOOL bIncludeTricks)
{
	CCountedCardContainer dragons;
	GetCreaturesOfType(GetGame(), GetController(), CREATURE_TYPE(Dragon), dragons);
	return dragons.GetSize() > 0;
}

//____________________________________________________________________________
//
CStormbeaconBladeCard::CStormbeaconBladeCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Stormbeacon Blade"), CardType::Null, nID, _T("1") WHITE_MANA_TEXT)
{
	// Equipped creature gets +3/+0. Equip {2}
	AddSimpleEquip(this, _T("2"), 3, 0, CreatureKeyword::Null);

	// Whenever equipped creature attacks, draw a card if you control three or more attacking creatures. (the trigger is the
	// Equipment's, as Baseball Bat in Duskmourn)
	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &CStormbeaconBladeCard::SetEquippedAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStormbeaconBladeCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CStormbeaconBladeCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (CountAttackingCreatures(GetGame(), pController) >= 3)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CSultaiMonumentCard::CSultaiMonumentCard(CGame* pGame, UINT nID)
	: CTdmMonumentBase(pGame, _T("Sultai Monument"), nID, CardType::Swamp | CardType::Forest | CardType::Island,
		_T("a basic Swamp, Forest, or Island card"))
{
	// {2}{B}{G}{U}, {T}, Sacrifice this artifact: Create two 2/2 black Zombie Druid creature tokens. Activate only as a sorcery.
	TdmAddMonumentTokenAbility(this, _T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, _T("Zombie Druid (A)"), 55341, 2);
}

//____________________________________________________________________________
//
CTemurMonumentCard::CTemurMonumentCard(CGame* pGame, UINT nID)
	: CTdmMonumentBase(pGame, _T("Temur Monument"), nID, CardType::Forest | CardType::Island | CardType::Mountain,
		_T("a basic Forest, Island, or Mountain card"))
{
	// {3}{G}{U}{R}, {T}, Sacrifice this artifact: Create a 5/5 green Elephant creature token. Activate only as a sorcery.
	TdmAddMonumentTokenAbility(this, _T("3") GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, _T("Elephant (F)"), 55339, 1);
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Mobilize N - "Whenever this creature attacks, create N tapped and attacking 1/1 red Warrior creature tokens. Sacrifice them at
// the beginning of the next end step." (as Hero of Bladehold in Mirrodin Besieged; the token sacrifices itself)
static void TdmAddMobilize(CCard* pCard, int nCount)
{
	typedef
		TTriggeredAbility< CAttackingTokenCreationAbility, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetTokenName(_T("Warrior (Mobilize)"));
	cpAbility->SetTokenuID(55337);
	cpAbility->SetTokenNumber(nCount);
	pCard->AddAbility(cpAbility.GetPointer());
}

// Omen (Tarkir: Dragonstorm): the Omen spell of a creature card, cast only from the hand; if it resolves, the card is shuffled
// into its owner's library (as the Adventures, CAdventureSupport::SetAdventureSpell)
static void TdmSetOmenSpell(CSpell* pSpell, LPCTSTR strName)
{
	pSpell->SetHandOnly();
	pSpell->SetMainSpell(FALSE);
	pSpell->SetToZoneIfSuccess(ZoneId::Library, TRUE, CardPlacement::Top, TRUE);

	CString strText;
	strText.Format(_T("%s (Omen). Casts"), strName);
	pSpell->SetAbilityText(strText);
}

//____________________________________________________________________________
//
CTdmEndureSupport::CTdmEndureSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_Selection(pCard->GetGame(), CSelectionSupport::SelectionCallback(this, &CTdmEndureSupport::OnSelected))
{
}

void CTdmEndureSupport::Endure(CPlayer* pController, int nCount)
{
	EndureCreature(pController, nCount, m_pCard);
}

void CTdmEndureSupport::EndureCreature(CPlayer* pController, int nCount, CCard* pCreature)
{
	if (nCount <= 0 || !pController || !pCreature)
		return;

	if (pCreature->GetZoneId() != ZoneId::Battlefield || !pCreature->GetCardType().IsCreature())
	{
		CreateSpirit(pController, nCount);
		return;
	}

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText.Format(_T("Put %d +1/+1 counter(s) on %s"), nCount, pCreature->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("Create a %d/%d white Spirit creature token"), nCount, nCount);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, m_pCard, pController, (DWORD)nCount, (DWORD)pCreature);
}

void CTdmEndureSupport::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nCount = (int)dwContext1;
	CCard* pCreature = dwContext2 ? (CCard*)dwContext2 : m_pCard;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 0 && pCreature->GetZoneId() == ZoneId::Battlefield)
				AddPlusCounter(pCreature, nCount);
			else
				CreateSpirit(pSelectionPlayer, nCount);
			break;
		}
}

void CTdmEndureSupport::CreateSpirit(CPlayer* pController, int nCount)
{
	// (a 0/0 token whose base power and toughness are set, as Abzan Monument)
	CCountedCardContainer tokens;
	CTokenCreationModifier(m_pCard->GetGame(), _T("Spirit (AQ)"), 55342, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	for (int i = 0; i < tokens.GetSize(); ++i)
		SetBasePowerToughness(tokens.GetAt(i), nCount, nCount, FALSE);
}

//____________________________________________________________________________
//
CAnafenzaUnyieldingLineageCard::CAnafenzaUnyieldingLineageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Anafenza, Unyielding Lineage"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Spirit, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Endure(this)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// Whenever another nontoken creature you control dies, Anafenza endures 2.
	AddAnotherCreatureDiesTrigger(this, &CAnafenzaUnyieldingLineageCard::SetDiesContext, &CAnafenzaUnyieldingLineageCard::BeforeEndure);
}

bool CAnafenzaUnyieldingLineageCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard != this && !pCard->GetCardType().IsToken();
}

bool CAnafenzaUnyieldingLineageCard::BeforeEndure(CAbilityAction* pAction)
{
	m_Endure.Endure(pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CArashinSunshieldCard::CArashinSunshieldCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Arashin Sunshield"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, exile up to two target cards from a single graveyard.
	// (if the targets are in different graveyards, only the cards of the first one's graveyard are exiled)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CArashinSunshieldCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetSubjectCount(0, 2);

	// {W}, {T}: Tap target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			WHITE_MANA_TEXT,
			new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(TRUE));
	AddAbility(cpAbility.GetPointer());
}

bool CArashinSunshieldCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetAnyCardTargets(pAction, targets);

	CPlayer* pOwner = NULL;
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		if (!pOwner)
			pOwner = pCard->GetOwner();
		if (pCard->GetOwner() == pOwner)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CBearerofGloryCard::CBearerofGloryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bearer of Glory"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// During your turn, this creature has first strike. (as Ratcatcher Trainee in Wilds of Eldraine)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new WoeSelfYourTurnComparer(this), Power(+0), Life(+0), CreatureKeyword::FirstStrike));
		AddAbility(cpAbility.GetPointer());
	}

	// {4}{W}: Creatures you control get +1/+1 until end of turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") WHITE_MANA_TEXT));
		cpAbility->SetAbilityText(_T("Creatures you control get +1/+1 until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBearerofGloryCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBearerofGloryCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1);
	return true;
}

//____________________________________________________________________________
//
CClarionConquerorCard::CClarionConquerorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Clarion Conqueror"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
	, m_PermanentFilter(_T("an artifact, creature, or planeswalker"), _T("artifacts, creatures, and planeswalkers"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature | CardType::Planeswalker, false))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Activated abilities of artifacts, creatures, and planeswalkers can't be activated. (as Myrel, Shield of Argive in The
	// Brothers' War, for every player)
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::CantPlayActivatedAbilities, (int)&m_PermanentFilter));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CDalkovanPackbeastsCard::CDalkovanPackbeastsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dalkovan Packbeasts"), CardType::Creature, CREATURE_TYPE(Ox), nID,
		_T("2") WHITE_MANA_TEXT, Power(0), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Mobilize 3
	TdmAddMobilize(this, 3);
}

//____________________________________________________________________________
//
CDescendantofStormsCard::CDescendantofStormsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Descendant of Storms"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		WHITE_MANA_TEXT, Power(2), Life(1))
	, m_Endure(this)
{
	// Whenever this creature attacks, you may pay {1}{W}. If you do, it endures 1.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1") WHITE_MANA_TEXT);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDescendantofStormsCard::BeforeEndure));
	AddAbility(cpAbility.GetPointer());
}

bool CDescendantofStormsCard::BeforeEndure(CAbilityAction* pAction)
{
	m_Endure.Endure(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CDragonbackLancerCard::CDragonbackLancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dragonback Lancer"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Mobilize 1
	TdmAddMobilize(this, 1);
}

//____________________________________________________________________________
//
CFortressKinGuardCard::CFortressKinGuardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fortress Kin-Guard"), CardType::Creature, CREATURE_TYPE2(Dog, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(2))
	, m_Endure(this)
{
	// When this creature enters, it endures 1.
	AddEnterTrigger(this, &CFortressKinGuardCard::BeforeEndure);
}

bool CFortressKinGuardCard::BeforeEndure(CAbilityAction* pAction)
{
	m_Endure.Endure(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFuriousForebearCard::CFuriousForebearCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Furious Forebear"), CardType::Creature, CREATURE_TYPE2(Spirit, Warrior), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
{
	// Whenever a creature you control dies while this card is in your graveyard, you may pay {1}{W}. If you do, return this card
	// from your graveyard to your hand. (a trigger that works from the graveyard, as Harald Unites the Elves in Kaldheim)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1") WHITE_MANA_TEXT);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFuriousForebearCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFuriousForebearCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CFuriousForebearCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard != this && GetZoneId() == ZoneId::Graveyard;
}

bool CFuriousForebearCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CLoxodonBattlePriestCard::CLoxodonBattlePriestCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Loxodon Battle Priest"), CardType::Creature, CREATURE_TYPE2(Elephant, Cleric), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(5))
{
	// At the beginning of combat on your turn, put a +1/+1 counter on another target creature you control.
	CTargeting* pTargeting = AddStepTargetTrigger<CLoxodonBattlePriestCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CLoxodonBattlePriestCard::BeforeCounter, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CLoxodonBattlePriestCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CMarduDevoteeCard::CMarduDevoteeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mardu Devotee"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		WHITE_MANA_TEXT, Power(1), Life(2))
	, m_nManaTurn(-1)
{
	// When this creature enters, scry 2.
	AddEnterTrigger(this, &CMarduDevoteeCard::BeforeScry);

	// {1}: Add {R}, {W}, or {B}. Activate only once each turn.
	// (three mana abilities; the resolution remembers the turn, as the "Activate only if" of Mox Amber)
	LPCTSTR mana[] = { RED_MANA_TEXT, WHITE_MANA_TEXT, BLACK_MANA_TEXT };
	for (int i = 0; i < 3; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->GetCost().AddManaCost(_T("1"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CMarduDevoteeCard::CanAddMana);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMarduDevoteeCard::BeforeMana));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMarduDevoteeCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CMarduDevoteeCard::BeforeMana(CAbilityAction* pAction)
{
	m_nManaTurn = GetGame()->GetGameTurnNumber();
	return true;
}

BOOL CMarduDevoteeCard::CanAddMana(BOOL bIncludeTricks)
{
	return m_nManaTurn != GetGame()->GetGameTurnNumber();
}

//____________________________________________________________________________
//
CPoisedPractitionerCard::CPoisedPractitionerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Poised Practitioner"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Flurry - Whenever you cast your second spell each turn, put a +1/+1 counter on this creature. Scry 1.
	AddSecondSpellTrigger(this, &CPoisedPractitionerCard::SetSecondSpellContext, &CPoisedPractitionerCard::BeforeCounter);
}

bool CPoisedPractitionerCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CPoisedPractitionerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRilingDawnbreakerCard::CRilingDawnbreakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Riling Dawnbreaker"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// At the beginning of combat on your turn, another target creature you control gets +1/+0 until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger<CRilingDawnbreakerCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CRilingDawnbreakerCard::BeforePump, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();

	// Signaling Roar {1}{W}, Sorcery - Omen: Create a 2/2 white Soldier creature token. (Then shuffle this card into its owner's
	// library.)
	counted_ptr<CGenericSpell> cpRoar(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("1") WHITE_MANA_TEXT));
	cpRoar->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRilingDawnbreakerCard::BeforeRoar));
	TdmSetOmenSpell(cpRoar.GetPointer(), _T("Signaling Roar"));
	AddSpell(cpRoar.GetPointer());
}

bool CRilingDawnbreakerCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 1, 0);
	return false;
}

bool CRilingDawnbreakerCard::BeforeRoar(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Soldier (V)"), 55340, 1);
	return true;
}

//____________________________________________________________________________
//
CSageoftheSkiesCard::CSageoftheSkiesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sage of the Skies"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// When you cast this spell, if you've cast another spell this turn, copy this spell.
	// Not implemented: a creature spell can't be copied

	// Flying, lifelink
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CSaltRoadPackbeastCard::CSaltRoadPackbeastCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Salt Road Packbeast"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("5") WHITE_MANA_TEXT, Power(4), Life(3))
{
	// Affinity for creatures (as Argivian Phalanx in Dominaria United: one spell for each count)
	AddCountReductionSpells(this, m_Reductions, 5, WHITE_MANA_TEXT, 1, &CountYourCreaturesDmu);

	// When this creature enters, draw a card.
	AddEnterTrigger(this, &CSaltRoadPackbeastCard::BeforeDraw);
}

bool CSaltRoadPackbeastCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CStarryEyedSkyriderCard::CStarryEyedSkyriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Starry-Eyed Skyrider"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(3))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever this creature attacks, another target creature you control gains flying until end of turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CStarryEyedSkyriderCard::BeforeFlying, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();

	// Attacking tokens you control have flying.
	// (the attacking tokens gain flying once the attackers are declared; the tokens that enter attacking later don't)
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CStarryEyedSkyriderCard::SetAttackContext,
		&CStarryEyedSkyriderCard::BeforeTokensFlying);
}

bool CStarryEyedSkyriderCard::BeforeFlying(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddFlying(TRUE);
	return false;
}

bool CStarryEyedSkyriderCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return BlbIsAttacking(GetController());
}

bool CStarryEyedSkyriderCard::BeforeTokensFlying(CAbilityAction* pAction)
{
	CCountedCardContainer attackers;
	GetYourAttackers(pAction->GetController(), attackers);
	for (int i = 0; i < attackers.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(attackers.GetAt(i));
		if (pCreature && pCreature->GetCardType().IsToken())
			pCreature->GetCreatureKeyword()->AddFlying(TRUE);
	}
	return true;
}

//____________________________________________________________________________
//
CSunpearlKirinCard::CSunpearlKirinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sunpearl Kirin"), CardType::Creature, CREATURE_TYPE(Kirin), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, return up to one other target nonland permanent you control to its owner's hand. If it was a
	// token, draw a card.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSunpearlKirinCard::BeforeBounce, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
		new NegateCardComparer(new SpecificCardComparer(this))));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CSunpearlKirinCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	BOOL bToken = pCard->GetCardType().IsToken();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (bToken)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CTempestHawkCard::CTempestHawkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tempest Hawk"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_HawkFilter(_T("a card named Tempest Hawk"), _T("cards named Tempest Hawk"), new CardNameComparer(_T("Tempest Hawk")))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever this creature deals combat damage to a player, you may search your library for a card named Tempest Hawk, reveal
	// it, put it into your hand, then shuffle. (up to one card)
	AddCombatDamagePlayerTrigger(this, &CTempestHawkCard::BeforeSearch);

	// A deck can have any number of cards named Tempest Hawk. (deck building, not implemented)
}

bool CTempestHawkCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_HawkFilter);
	return true;
}

//____________________________________________________________________________
//
CTwinmawStormbroodCard::CTwinmawStormbroodCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Twinmaw Stormbrood"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("5") WHITE_MANA_TEXT, Power(5), Life(4))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, you gain 5 life.
	AddEnterTrigger(this, &CTwinmawStormbroodCard::BeforeLife);

	// Charring Bite {1}{R}, Sorcery - Omen: Charring Bite deals 5 damage to target creature without flying. (Then shuffle this
	// card into its owner's library.)
	counted_ptr<CTargetChgLifeSpell> cpBite(
		::CreateObject<CTargetChgLifeSpell>(this, AbilityType::Sorcery,
			_T("1") RED_MANA_TEXT,
			new TdmWithoutFlyingComparer, FALSE,
			Life(-5), PreventableType::Preventable));
	cpBite->SetDamageType(DamageType::NonCombatDamage | DamageType::SpellDamage);
	cpBite->AddAbilityTag(AbilityTag::DamageSource);
	cpBite->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	TdmSetOmenSpell(cpBite.GetPointer(), _T("Charring Bite"));
	AddSpell(cpBite.GetPointer());
}

bool CTwinmawStormbroodCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 5);
	return true;
}

//____________________________________________________________________________
//
CVoiceofVictoryCard::CVoiceofVictoryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voice of Victory"), CardType::Creature, CREATURE_TYPE2(Human, Bard), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(3))
	, m_DuringYourTurn(this)
{
	// Mobilize 2
	TdmAddMobilize(this, 2);

	// Your opponents can't cast spells during your turn. (as Myrel, Shield of Argive in The Brothers' War)
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::CantPlaySpells, (int)CCardFilter::GetFilter(_T("cards"))));
	cpAbility->SetAffectOpponentsOnly();
	AddAbility(cpAbility.GetPointer());
	m_DuringYourTurn.Add(cpAbility.GetPointer());
	m_DuringYourTurn.AddTurnTriggers();
}

//____________________________________________________________________________
//
CWayspeakerBodyguardCard::CWayspeakerBodyguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wayspeaker Bodyguard"), CardType::Creature, CREATURE_TYPE2(Orc, Monk), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, return target nonland permanent card with mana value 2 or less from your graveyard to your hand.
	{
		CTargeting* pTargeting = AddEnterTargetTrigger(this, &CWayspeakerBodyguardCard::BeforeReturn, false, Characteristic::Positive);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(
			new NegateCardComparer(new CardTypeComparer(CardType::_Land | CardType::Instant | CardType::Sorcery, false)));
		pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(2));
		pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
		pTargeting->SetIncludeControllerCardsOnly();
	}

	// Flurry - Whenever you cast your second spell each turn, tap target creature an opponent controls.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWayspeakerBodyguardCard::SetSecondSpellContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWayspeakerBodyguardCard::BeforeTap));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CWayspeakerBodyguardCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

bool CWayspeakerBodyguardCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CWayspeakerBodyguardCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CTdmRenewSupport::CTdmRenewSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_SelfFilter(_T("this card"), _T("this card"), new SpecificCardComparer(pCard))
{
}

CTargeting* CTdmRenewSupport::AddRenew(LPCTSTR strCost, CAbility::ResolutionStartedCallback callback)
{
	// (as Unearth, CBroUnearthSupport: an ability activated only from the graveyard, at sorcery speed)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(m_pCard, strCost,
			new AnyCreatureComparer, FALSE));
	cpAbility->SetGraveyardOnly();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Renew"));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(callback);
	m_pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility->GetTargeting();
}

//____________________________________________________________________________
//
CTdmCounterConditionSupport::CTdmCounterConditionSupport(CCard* pCard)
	: m_Condition(&CTdmCounterConditionSupport::ControlsCreatureWithCounter)
	, m_pCard(pCard)
{
}

void CTdmCounterConditionSupport::Add(CEnchantment* pEnchantment)
{
	m_Enchantments.push_back(pEnchantment);
}

void CTdmCounterConditionSupport::AddTriggers()
{
	{
		// When the counters of a creature you control change (without the stack)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTdmCounterConditionSupport::SetCounterContext));
		m_pCard->AddAbility(cpAbility.GetPointer());
	}
	{
		// When it enters
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTdmCounterConditionSupport::SetEnterContext));
		m_pCard->AddAbility(cpAbility.GetPointer());
	}
	{
		// When a permanent enters or leaves the battlefield
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard, ZoneId::Battlefield, ZoneId::_AllZones));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTdmCounterConditionSupport::SetMovedContext));
		m_pCard->AddAbility(cpAbility.GetPointer());
	}
}

BOOL CTdmCounterConditionSupport::ControlsCreatureWithCounter(CPlayer* pPlayer)
{
	if (!pPlayer)
		return FALSE;
	CardAnyCountersComparer withCounters;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsCreature() && withCounters(pCard))
			return TRUE;
	}
	return FALSE;
}

bool CTdmCounterConditionSupport::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	Update();
	return false;
}

bool CTdmCounterConditionSupport::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	Update();
	return false;
}

bool CTdmCounterConditionSupport::SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	Update();
	return false;
}

void CTdmCounterConditionSupport::Update() const
{
	if (m_pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	BOOL bCondition = m_Condition(m_pCard->GetController());
	for (size_t i = 0; i < m_Enchantments.size(); ++i)
	{
		if (bCondition)
			m_Enchantments[i]->StartEnchantment();
		else
			m_Enchantments[i]->EndEnchantment();
	}
}

//____________________________________________________________________________
//
CAinokWayfarerCard::CAinokWayfarerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ainok Wayfarer"), CardType::Creature, CREATURE_TYPE2(Dog, Scout), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, mill three cards. You may put a land card from among them into your hand. If you don't, put a
	// +1/+1 counter on this creature.
	AddEnterTrigger(this, &CAinokWayfarerCard::BeforeMill);
}

bool CAinokWayfarerCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);

	// The cards milled: the top three cards of the library
	std::vector<const CCard*> milled;
	for (int i = 0; i < 3 && i < pLibrary->GetSize(); ++i)
		milled.push_back(pLibrary->GetAt(pLibrary->GetSize() - 1 - i));
	Mill(pController, 3);

	CCardFilter landFilter(_T("a land card milled this way"), _T("land cards milled this way"),
		new AndCardComparer(new CardTypeComparer(CardType::_Land, false), new TdmInListComparer(milled)));

	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &landFilter, ZoneId::Hand, MoveType::Others);

	if (pHand->GetSize() <= nBefore && GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CAttunedHunterCard::CAttunedHunterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Attuned Hunter"), CardType::Creature, CREATURE_TYPE2(Human, Ranger), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever one or more cards leave your graveyard during your turn, put a +1/+1 counter on this creature.
	// (it triggers for each card that leaves your graveyard)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAttunedHunterCard::SetLeaveContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAttunedHunterCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CAttunedHunterCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetGame()->GetActivePlayer() == GetController();
}

bool CAttunedHunterCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CBloomvineRegentCard::CBloomvineRegentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bloomvine Regent"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(5))
	, m_ForestFilter(_T("a basic Forest card"), _T("basic Forest cards"),
		new AndCardComparer(new CardTypeComparer(CardType::Forest, false), new CardTypeComparer(CardType::BasicLand, false)))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever this creature or another Dragon you control enters, you gain 3 life.
	AddEnterTrigger(this, &CBloomvineRegentCard::BeforeLife);
	AddAnotherTypeEntersTrigger(this, CREATURE_TYPE(Dragon), FALSE, &CBloomvineRegentCard::BeforeLife);

	// Claim Territory {2}{G}, Sorcery - Omen: Search your library for up to two basic Forest cards, reveal them, put one onto the
	// battlefield tapped and the other into your hand, then shuffle. (Also shuffle this card.)
	counted_ptr<CGenericSpell> cpClaim(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("2") GREEN_MANA_TEXT));
	cpClaim->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloomvineRegentCard::BeforeClaim));
	TdmSetOmenSpell(cpClaim.GetPointer(), _T("Claim Territory"));
	AddSpell(cpClaim.GetPointer());
}

bool CBloomvineRegentCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

bool CBloomvineRegentCard::BeforeClaim(CAbilityAction* pAction)
{
	// (two searches: the first one for the battlefield, the second one for the hand)
	CPlayer* pController = pAction->GetController();
	SearchToBattlefield(GetGame(), pController, 1, &m_ForestFilter, TRUE);
	SearchToHand(GetGame(), pController, 1, &m_ForestFilter);
	return true;
}

//____________________________________________________________________________
//
CChampionofDusanCard::CChampionofDusanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Champion of Dusan"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(2))
	, m_Renew(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Renew - {1}{G}, Exile this card from your graveyard: Put a +1/+1 counter and a trample counter on target creature.
	m_Renew.AddRenew(_T("1") GREEN_MANA_TEXT, CAbility::ResolutionStartedCallback(this, &CChampionofDusanCard::BeforeRenew));
}

bool CChampionofDusanCard::BeforeRenew(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		AddPlusCounter(pCard, 1);
		CCardCounterModifier(TRAMPLE_COUNTER, +1).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CDisruptiveStormbroodCard::CDisruptiveStormbroodCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Disruptive Stormbrood"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, destroy up to one target artifact or enchantment.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CDisruptiveStormbroodCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false));
	pTargeting->SetSubjectCount(0, 1);

	// Petty Revenge {1}{B}, Sorcery - Omen: Destroy target creature with power 3 or less. (Then shuffle this card into its owner's
	// library.)
	counted_ptr<CTargetMoveCardSpell> cpRevenge(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			_T("1") BLACK_MANA_TEXT,
			new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new TdmPowerAtLeastComparer(4))),
			ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));
	cpRevenge->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	TdmSetOmenSpell(cpRevenge.GetPointer(), _T("Petty Revenge"));
	AddSpell(cpRevenge.GetPointer());
}

bool CDisruptiveStormbroodCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CDragonSniperCard::CDragonSniperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dragon Sniper"), CardType::Creature, CREATURE_TYPE2(Human, Archer), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Reach, vigilance, deathtouch
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);
}

//____________________________________________________________________________
//
CDusyutEarthcarverCard::CDusyutEarthcarverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dusyut Earthcarver"), CardType::Creature, CREATURE_TYPE2(Elephant, Druid), nID,
		_T("5") GREEN_MANA_TEXT, Power(4), Life(4))
	, m_Endure(this)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, it endures 3.
	AddEnterTrigger(this, &CDusyutEarthcarverCard::BeforeEndure);
}

bool CDusyutEarthcarverCard::BeforeEndure(CAbilityAction* pAction)
{
	m_Endure.Endure(pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CFormationBreakerCard::CFormationBreakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Formation Breaker"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(1))
	, m_BlockerFilter(_T("a creature with power greater than or equal to this creature's power"),
		_T("creatures with power greater than or equal to this creature's power"), new TdmPowerAtLeastSourceComparer(this))
	, m_CounterCondition(this)
{
	// Creatures with power less than this creature's power can't block it. (only the others can block it)
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);

	// As long as you control a creature with a counter on it, this creature gets +1/+2.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new SpecificCardComparer(this), Power(+1), Life(+2)));
	AddAbility(cpAbility.GetPointer());
	m_CounterCondition.Add(cpAbility.GetPointer());
	m_CounterCondition.AddTriggers();
}

//____________________________________________________________________________
//
CInspiritedVanguardCard::CInspiritedVanguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Inspirited Vanguard"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("4") GREEN_MANA_TEXT, Power(3), Life(2))
	, m_Endure(this)
{
	// Whenever this creature enters or attacks, it endures 2.
	AddEnterTrigger(this, &CInspiritedVanguardCard::BeforeEndure);
	AddSelfAttackTrigger(this, &CInspiritedVanguardCard::BeforeEndure);
}

bool CInspiritedVanguardCard::BeforeEndure(CAbilityAction* pAction)
{
	m_Endure.Endure(pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CKrotiqNestguardCard::CKrotiqNestguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Krotiq Nestguard"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// {2}{G}: This creature can attack this turn as though it didn't have defender.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("This creature can attack this turn as though it didn't have defender. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKrotiqNestguardCard::BeforeAttack));
	AddAbility(cpAbility.GetPointer());
}

bool CKrotiqNestguardCard::BeforeAttack(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddDefenderMayAttack(TRUE);
	return true;
}

//____________________________________________________________________________
//
CLasydProwlerCard::CLasydProwlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lasyd Prowler"), CardType::Creature, CREATURE_TYPE2(Snake, Ranger), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(5))
	, m_Renew(this)
{
	// When this creature enters, you may mill cards equal to the number of lands you control.
	AddEnterTrigger(this, &CLasydProwlerCard::BeforeMill, true);

	// Renew - {1}{G}, Exile this card from your graveyard: Put X +1/+1 counters on target creature, where X is the number of land
	// cards in your graveyard.
	m_Renew.AddRenew(_T("1") GREEN_MANA_TEXT, CAbility::ResolutionStartedCallback(this, &CLasydProwlerCard::BeforeRenew));
}

bool CLasydProwlerCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nLands = CCardFilter::GetFilter(_T("lands"))->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nLands > 0)
		Mill(pController, nLands);
	return true;
}

bool CLasydProwlerCard::BeforeRenew(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nX = CCardFilter::GetFilter(_T("lands"))->CountIncluded(pAction->GetController()->GetZoneById(ZoneId::Graveyard)->GetCardContainer());
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		AddPlusCounter(pCard, nX);
	return false;
}

//____________________________________________________________________________
//
// The power of the card (the mana of Rainveil Rejuvenator)
static int TdmGetOwnPower(CCard* pCard)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	return pCreature ? (int)pCreature->GetPower() : 0;
}

CRainveilRejuvenatorCard::CRainveilRejuvenatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rainveil Rejuvenator"), CardType::Creature, CREATURE_TYPE2(Elephant, Druid), nID,
		_T("3") GREEN_MANA_TEXT, Power(2), Life(4))
{
	// When this creature enters, you may mill three cards.
	AddEnterTrigger(this, &CRainveilRejuvenatorCard::BeforeMill, true);

	// {T}: Add an amount of {G} equal to this creature's power.
	// (as Powerstone Shard: one mana ability for each power from 1 to 8, playable only with that power; with power 9 or more, it
	// adds eight {G})
	LPCTSTR mana[] = {
		GREEN_MANA_TEXT,
		GREEN_MANA_TEXT GREEN_MANA_TEXT,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT };
	for (int k = 1; k <= 8; ++k)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[k - 1]));
		cpAbility->AddTapCost();

		m_ManaChecks.push_back(CCountReduction(this, &TdmGetOwnPower, k, k == 8));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(cpAbility.GetPointer(),
				CPlayableIfTrait::PlayableCallback(&m_ManaChecks.back(), &CCountReduction::IsPlayable)));
		cpAbility->Add(cpTrait.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRainveilRejuvenatorCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CSageoftheFangCard::CSageoftheFangCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sage of the Fang"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_Renew(this)
{
	// When this creature enters, put a +1/+1 counter on target creature.
	AddEnterTargetTrigger(this, &CSageoftheFangCard::BeforeCounter, false, Characteristic::Positive);

	// Renew - {3}{G}, Exile this card from your graveyard: Put a +1/+1 counter on target creature, then double the number of
	// +1/+1 counters on that creature.
	m_Renew.AddRenew(_T("3") GREEN_MANA_TEXT, CAbility::ResolutionStartedCallback(this, &CSageoftheFangCard::BeforeRenew));
}

bool CSageoftheFangCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

bool CSageoftheFangCard::BeforeRenew(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	AddPlusCounter(pCard, 1);
	int nCounters = CountCounters(pCard, _T("+1/+1"));
	if (nCounters > 0)
		AddPlusCounter(pCard, nCounters);
	return false;
}

//____________________________________________________________________________
//
CSaguPummelerCard::CSaguPummelerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sagu Pummeler"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(4))
	, m_Renew(this)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Renew - {4}{G}, Exile this card from your graveyard: Put two +1/+1 counters and a reach counter on target creature.
	m_Renew.AddRenew(_T("4") GREEN_MANA_TEXT, CAbility::ResolutionStartedCallback(this, &CSaguPummelerCard::BeforeRenew));
}

bool CSaguPummelerCard::BeforeRenew(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		AddPlusCounter(pCard, 2);
		CCardCounterModifier(REACH_COUNTER, +1).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CSaguWildlingCard::CSaguWildlingCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sagu Wildling"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, you gain 3 life.
	AddEnterTrigger(this, &CSaguWildlingCard::BeforeLife);

	// Roost Seek {G}, Sorcery - Omen: Search your library for a basic land card, reveal it, put it into your hand, then shuffle.
	// (Also shuffle this card.)
	counted_ptr<CGenericSpell> cpSeek(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, GREEN_MANA_TEXT));
	cpSeek->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSaguWildlingCard::BeforeSeek));
	TdmSetOmenSpell(cpSeek.GetPointer(), _T("Roost Seek"));
	AddSpell(cpSeek.GetPointer());
}

bool CSaguWildlingCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

bool CSaguWildlingCard::BeforeSeek(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

//____________________________________________________________________________
//
CSultaiDevoteeCard::CSultaiDevoteeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sultai Devotee"), CardType::Creature, CREATURE_TYPE3(Zombie, Snake, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(1))
	, m_nManaTurn(-1)
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// {1}: Add {B}, {G}, or {U}. Activate only once each turn. (as Mardu Devotee)
	LPCTSTR mana[] = { BLACK_MANA_TEXT, GREEN_MANA_TEXT, BLUE_MANA_TEXT };
	for (int i = 0; i < 3; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->GetCost().AddManaCost(_T("1"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CSultaiDevoteeCard::CanAddMana);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSultaiDevoteeCard::BeforeMana));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSultaiDevoteeCard::BeforeMana(CAbilityAction* pAction)
{
	m_nManaTurn = GetGame()->GetGameTurnNumber();
	return true;
}

BOOL CSultaiDevoteeCard::CanAddMana(BOOL bIncludeTricks)
{
	return m_nManaTurn != GetGame()->GetGameTurnNumber();
}

//____________________________________________________________________________
//
CSurrakElusiveHunterCard::CSurrakElusiveHunterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Surrak, Elusive Hunter"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(3))
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever a creature you control or a creature spell you control becomes the target of a spell or ability an opponent
	// controls, draw a card. (as the heroic triggers, CWhenSubjectTargeted)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, TRUE));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSurrakElusiveHunterCard::SetTargetedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSurrakElusiveHunterCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CSurrakElusiveHunterCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pByPlayer) const
{
	return pCard && pCard->GetController() == GetController() && pByPlayer && pByPlayer != GetController();
}

bool CSurrakElusiveHunterCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTradeRouteEnvoyCard::CTradeRouteEnvoyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Trade Route Envoy"), CardType::Creature, CREATURE_TYPE2(Dog, Soldier), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(3))
{
	// When this creature enters, draw a card if you control a creature with a counter on it. If you don't draw a card this way,
	// put a +1/+1 counter on this creature.
	AddEnterTrigger(this, &CTradeRouteEnvoyCard::BeforeEnter);
}

bool CTradeRouteEnvoyCard::BeforeEnter(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (CTdmCounterConditionSupport::ControlsCreatureWithCounter(pController))
		DrawCards(GetGame(), pController, 1);
	else if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CTravelingBotanistCard::CTravelingBotanistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Traveling Botanist"), CardType::Creature, CREATURE_TYPE2(Dog, Scout), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(3))
	, m_TopSelection(pGame, CSelectionSupport::SelectionCallback(this, &CTravelingBotanistCard::OnTopSelected))
{
	// Whenever this creature becomes tapped, look at the top card of your library. If it's a land card, you may reveal it and put
	// it into your hand. If you don't put the card into your hand, you may put it into your graveyard.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
						   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTravelingBotanistCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool CTravelingBotanistCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);

	std::vector<SelectionEntry> entries;
	if (pTop->GetCardType().IsLand())
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("Reveal %s and put it into your hand"), pTop->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText.Format(_T("Put %s into your graveyard"), pTop->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText.Format(_T("Leave %s on top of your library"), pTop->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_TopSelection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)pTop);
	return true;
}

void CTravelingBotanistCard::OnTopSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTop = (CCard*)dwContext1;
	if (!pTop || pTop->GetZoneId() != ZoneId::Library)
		return;

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 1)
				CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pTop);
			else if (it->dwContext == 2)
				CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pTop);
			break;
		}
}

//____________________________________________________________________________
//
CUndergrowthLeopardCard::CUndergrowthLeopardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Undergrowth Leopard"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {1}, Sacrifice this creature: Destroy target artifact or enchantment.
	AddSacrificeDestroyArtifactAbility(this, _T("1"));
}

//____________________________________________________________________________
//
CWardenoftheGroveCard::CWardenoftheGroveCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Warden of the Grove"), CardType::Creature, CREATURE_TYPE(Hydra), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_Endure(this)
{
	// At the beginning of your end step, put a +1/+1 counter on this creature.
	AddStepTrigger<CWardenoftheGroveCard>(this, NodeId::EndStep, false, NULL, &CWardenoftheGroveCard::BeforeEndCounter);

	// Whenever another nontoken creature you control enters, it endures X, where X is the number of counters on this creature.
	// (X counts the +1/+1 counters)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWardenoftheGroveCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWardenoftheGroveCard::BeforeEndure));
	AddAbility(cpAbility.GetPointer());
}

bool CWardenoftheGroveCard::BeforeEndCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

bool CWardenoftheGroveCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this || pCard->GetCardType().IsToken())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CWardenoftheGroveCard::BeforeEndure(CAbilityAction* pAction)
{
	CCard* pCreature = (CCard*)GetTriggerValue1(pAction);
	int nX = GetZoneId() == ZoneId::Battlefield ? CountCounters(this, _T("+1/+1")) : 0;
	if (pCreature && nX > 0)
		m_Endure.EndureCreature(pAction->GetController(), nX, pCreature);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CDevotedDuelistCard::CDevotedDuelistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Devoted Duelist"), CardType::Creature, CREATURE_TYPE2(Goblin, Monk), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Flurry - Whenever you cast your second spell each turn, this creature deals 1 damage to each opponent.
	AddSecondSpellTrigger(this, &CDevotedDuelistCard::SetSecondSpellContext, &CDevotedDuelistCard::BeforeDamage);
}

bool CDevotedDuelistCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CDevotedDuelistCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CEquilibriumAdeptCard::CEquilibriumAdeptCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Equilibrium Adept"), CardType::Creature, CREATURE_TYPE2(Dog, Monk), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(4))
{
	// When this creature enters, exile the top card of your library. Until the end of your next turn, you may play that card.
	// Not implemented: the engine can't play the exiled cards.

	// Flurry - Whenever you cast your second spell each turn, this creature gains double strike until end of turn.
	AddSecondSpellTrigger(this, &CEquilibriumAdeptCard::SetSecondSpellContext, &CEquilibriumAdeptCard::BeforeDoubleStrike);
}

bool CEquilibriumAdeptCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CEquilibriumAdeptCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 0, CreatureKeyword::DoubleStrike);
	return true;
}

//____________________________________________________________________________
//
CFleetingEffigyCard::CFleetingEffigyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fleeting Effigy"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		RED_MANA_TEXT, Power(2), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// At the beginning of your end step, return this creature to its owner's hand.
	AddStepTrigger<CFleetingEffigyCard>(this, NodeId::EndStep, false, NULL, &CFleetingEffigyCard::BeforeReturn);

	// {2}{R}: This creature gets +2/+0 until end of turn.
	AddPumpAbility(this, _T("2") RED_MANA_TEXT, _T("This creature gets +2/+0 until end of turn. Activates"),
		&CFleetingEffigyCard::BeforePump);
}

bool CFleetingEffigyCard::BeforeReturn(CAbilityAction* pAction)
{
	BounceCreature(this);
	return true;
}

bool CFleetingEffigyCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
//
CIridescentTigerCard::CIridescentTigerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Iridescent Tiger"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("4") RED_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, if you cast it, add {W}{U}{B}{R}{G}. (as Gatekeeper of Malakir: MoveType::Cast)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CIridescentTigerCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIridescentTigerCard::BeforeMana));
	AddAbility(cpAbility.GetPointer());
}

bool CIridescentTigerCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CIridescentTigerCard::BeforeMana(CAbilityAction* pAction)
{
	CManaPoolModifier(CManaPoolModifier::Operation::Add,
		CManaPool::CManaPool(WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT)).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CJeskaiDevoteeCard::CJeskaiDevoteeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jeskai Devotee"), CardType::Creature, CREATURE_TYPE2(Orc, Monk), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_nManaTurn(-1)
{
	// Flurry - Whenever you cast your second spell each turn, this creature gets +1/+1 until end of turn.
	AddSecondSpellTrigger(this, &CJeskaiDevoteeCard::SetSecondSpellContext, &CJeskaiDevoteeCard::BeforePump);

	// {1}: Add {U}, {R}, or {W}. Activate only once each turn. (as Mardu Devotee)
	LPCTSTR mana[] = { BLUE_MANA_TEXT, RED_MANA_TEXT, WHITE_MANA_TEXT };
	for (int i = 0; i < 3; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->GetCost().AddManaCost(_T("1"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CJeskaiDevoteeCard::CanAddMana);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJeskaiDevoteeCard::BeforeMana));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CJeskaiDevoteeCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CJeskaiDevoteeCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 1);
	return true;
}

bool CJeskaiDevoteeCard::BeforeMana(CAbilityAction* pAction)
{
	m_nManaTurn = GetGame()->GetGameTurnNumber();
	return true;
}

BOOL CJeskaiDevoteeCard::CanAddMana(BOOL bIncludeTricks)
{
	return m_nManaTurn != GetGame()->GetGameTurnNumber();
}

//____________________________________________________________________________
//
CMagmaticHellkiteCard::CMagmaticHellkiteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Magmatic Hellkite"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(5))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, destroy target nonbasic land an opponent controls. Its controller searches their library for a
	// basic land card, puts it onto the battlefield tapped with a stun counter on it, then shuffles.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMagmaticHellkiteCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(new CardTypeComparer(CardType::_Land, false),
		new NegateCardComparer(new CardTypeComparer(CardType::BasicLand, false))));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CMagmaticHellkiteCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pLand = pAction->GetAssociatedCard();
	if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pLandController = pLand->GetController();
	DestroyPermanent(pLand, pAction->GetController());

	// (as SearchToBattlefield, with a stun counter on the land)
	CCountedCardContainer cards;
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer, &cards);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1), // up to one card
		CZoneModifier::RoleType::PrimaryPlayer, // select by
		CZoneModifier::RoleType::AllPlayers, // reveal to
		CCardFilter::GetFilter(_T("basic lands")), // what cards
		ZoneId::Battlefield, // if selected, move cards to
		CZoneModifier::RoleType::PrimaryPlayer, // under this player's control
		CardPlacement::Top, // placement
		MoveType::Others, // move type
		CZoneModifier::RoleType::PrimaryPlayer); // order selected cards by this player
	pModifier.ApplyTo(pLandController);

	CCardOrientationModifier pTapModifier = CCardOrientationModifier(TRUE);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
		{
			pTapModifier.ApplyTo(cards.GetAt(i));
			CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(cards.GetAt(i));
		}

	pLandController->GetZoneById(ZoneId::Library)->Shuffle();
	return false;
}

//____________________________________________________________________________
//
CMeticulousArtisanCard::CMeticulousArtisanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Meticulous Artisan"), CardType::Creature, CREATURE_TYPE2(Djinn, Artificer), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(3))
{
	// Prowess
	AddProwess(this);

	// When this creature enters, create a Treasure token.
	AddEnterTrigger(this, &CMeticulousArtisanCard::BeforeTreasure);
}

bool CMeticulousArtisanCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRescueLeopardCard::CRescueLeopardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rescue Leopard"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("2") RED_MANA_TEXT, Power(4), Life(2))
{
	// Whenever this creature becomes tapped, you may discard a card. If you do, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
						   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRescueLeopardCard::BeforeRummage));
	AddAbility(cpAbility.GetPointer());
}

bool CRescueLeopardCard::BeforeRummage(CAbilityAction* pAction)
{
	Rummage(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRunescaleStormbroodCard::CRunescaleStormbroodCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Runescale Stormbrood"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(4))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever you cast a noncreature spell or a Dragon spell, this creature gets +2/+0 until end of turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new OrCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)),
				new CreatureTypeComparer(CREATURE_TYPE(Dragon), false)));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRunescaleStormbroodCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}

	// Chilling Screech {1}{U}, Instant - Omen: Counter target spell with mana value 2 or less. (Then shuffle this card into its
	// owner's library.)
	counted_ptr<CCounterSpell> cpScreech(::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT,
		new ConvertedManaCostComparer<std::less_equal<int>>(2)));
	TdmSetOmenSpell(cpScreech.GetPointer(), _T("Chilling Screech"));
	AddSpell(cpScreech.GetPointer());
}

bool CRunescaleStormbroodCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
//
CSarkhanDragonAscendantCard::CSarkhanDragonAscendantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sarkhan, Dragon Ascendant"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Druid), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// When Sarkhan enters, you may behold a Dragon. If you do, create a Treasure token.
	// (the controller beholds a Dragon whenever they control one or have one in their hand)
	AddEnterTrigger(this, &CSarkhanDragonAscendantCard::BeforeBehold);

	// Whenever a Dragon you control enters, put a +1/+1 counter on Sarkhan. Until end of turn, Sarkhan becomes a Dragon in addition
	// to his other types and gains flying.
	// Not implemented: Sarkhan doesn't become a Dragon (only the counter and flying).
	AddAnotherTypeEntersTrigger(this, CREATURE_TYPE(Dragon), FALSE, &CSarkhanDragonAscendantCard::BeforeDragon);
}

bool CSarkhanDragonAscendantCard::BeforeBehold(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCardFilter dragons(_T("a Dragon"), _T("Dragons"), new CreatureTypeComparer(CREATURE_TYPE(Dragon), false));
	if (dragons.CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0 ||
		dragons.CountIncluded(pController->GetZoneById(ZoneId::Hand)->GetCardContainer()) > 0)
		CreateTreasure(GetGame(), pController, 1);
	return true;
}

bool CSarkhanDragonAscendantCard::BeforeDragon(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	AddPlusCounter(this, 1);
	PumpCreature(this, 0, 0, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CShockBrigadeCard::CShockBrigadeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shock Brigade"), CardType::Creature, CREATURE_TYPE2(Goblin, Soldier), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Mobilize 1
	TdmAddMobilize(this, 1);
}

//____________________________________________________________________________
//
CShockingSharpshooterCard::CShockingSharpshooterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shocking Sharpshooter"), CardType::Creature, CREATURE_TYPE2(Human, Archer), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever another creature you control enters, this creature deals 1 damage to target opponent.
	CTargeting* pTargeting = BlbAddYourEntersTargetTrigger(this, new AnyCreatureComparer, FALSE,
		&CShockingSharpshooterCard::BeforeDamage, Characteristic::Negative);
	MkmSetTargetOpponent(pTargeting);
}

bool CShockingSharpshooterCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CStadiumHeadlinerCard::CStadiumHeadlinerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stadium Headliner"), CardType::Creature, CREATURE_TYPE2(Goblin, Warrior), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// Mobilize 1
	TdmAddMobilize(this, 1);

	// {1}{R}, Sacrifice this creature: It deals damage equal to the number of creatures you control to target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") RED_MANA_TEXT,
			new AnyCreatureComparer, FALSE));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStadiumHeadlinerCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CStadiumHeadlinerCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	int nCreatures = CCardFilter::GetFilter(_T("creatures"))->CountIncluded(
		pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && nCreatures > 0)
		DealDamageToCreature(this, pTarget, nCreatures);
	return false;
}

//____________________________________________________________________________
//
CStormscaleScionCard::CStormscaleScionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stormscale Scion"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Other Dragons you control get +1/+1.
	AddOtherTypeLord(this, CREATURE_TYPE(Dragon), 1, CreatureKeyword::Null);

	// Storm (When you cast this spell, copy it for each spell cast before it this turn. Copies become tokens.)
	// Not implemented: the engine can't copy permanent spells.
}

//____________________________________________________________________________
//
CStormshriekFeralCard::CStormshriekFeralCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stormshriek Feral"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") RED_MANA_TEXT, Power(3), Life(3))
{
	// Flying, haste
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// {1}{R}: This creature gets +1/+0 until end of turn.
	AddPumpAbility(this, _T("1") RED_MANA_TEXT, _T("This creature gets +1/+0 until end of turn. Activates"),
		&CStormshriekFeralCard::BeforePump);

	// Flush Out {1}{R}, Sorcery - Omen: Discard a card. If you do, draw two cards. (Then shuffle this card into its owner's
	// library.)
	counted_ptr<CGenericSpell> cpFlush(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("1") RED_MANA_TEXT));
	cpFlush->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStormshriekFeralCard::BeforeFlushOut));
	TdmSetOmenSpell(cpFlush.GetPointer(), _T("Flush Out"));
	AddSpell(cpFlush.GetPointer());
}

bool CStormshriekFeralCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 0);
	return true;
}

bool CStormshriekFeralCard::BeforeFlushOut(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	if (nBefore == 0)
		return true;

	DiscardCards(GetGame(), pController, 1);
	if (pHand->GetSize() < nBefore)
		DrawCards(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CSummitIntimidatorCard::CSummitIntimidatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Summit Intimidator"), CardType::Creature, CREATURE_TYPE(Yeti), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, target creature can't block this turn.
	AddEnterTargetTrigger(this, &CSummitIntimidatorCard::BeforeCantBlock, false, Characteristic::Negative);
}

bool CSummitIntimidatorCard::BeforeCantBlock(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddCantBlock(TRUE);
	return false;
}

//____________________________________________________________________________
//
CSunsetStrikemasterCard::CSunsetStrikemasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sunset Strikemaster"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		_T("1") RED_MANA_TEXT, Power(3), Life(1))
{
	// {T}: Add {R}.
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, RED_MANA_TEXT));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{R}, {T}, Sacrifice this creature: It deals 6 damage to target creature with flying.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") RED_MANA_TEXT,
				new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new TdmWithoutFlyingComparer)), FALSE));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSunsetStrikemasterCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSunsetStrikemasterCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pTarget, 6);
	return false;
}

//____________________________________________________________________________
//
CTersaLightshatterCard::CTersaLightshatterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tersa Lightshatter"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Orc, Wizard), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(3))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// When Tersa Lightshatter enters, discard up to two cards, then draw that many cards.
	AddEnterTrigger(this, &CTersaLightshatterCard::BeforeDiscard);

	// Whenever Tersa Lightshatter attacks, if there are seven or more cards in your graveyard, exile a card at random from your
	// graveyard. You may play that card this turn.
	// Not implemented: the engine can't play the exiled cards.
}

bool CTersaLightshatterCard::BeforeDiscard(CAbilityAction* pAction)
{
	DiscardUpToTwoThenDraw(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CUnderfootUnderdogsCard::CUnderfootUnderdogsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Underfoot Underdogs"), CardType::Creature, CREATURE_TYPE2(Goblin, Warrior), nID,
		_T("2") RED_MANA_TEXT, Power(1), Life(2))
{
	// When this creature enters, create a 1/1 red Goblin creature token.
	AddEnterTrigger(this, &CUnderfootUnderdogsCard::BeforeGoblin);

	// {1}, {T}: Target creature you control with power 2 or less can't be blocked this turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"),
			new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new TdmPowerAtLeastComparer(3))), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUnderfootUnderdogsCard::BeforeUnblockable));
	AddAbility(cpAbility.GetPointer());
}

bool CUnderfootUnderdogsCard::BeforeGoblin(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Goblin (N)"), 55020, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CUnderfootUnderdogsCard::BeforeUnblockable(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddUnblockable(TRUE);
	return false;
}

//____________________________________________________________________________
//
CUnsparingBoltcasterCard::CUnsparingBoltcasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unsparing Boltcaster"), CardType::Creature, CREATURE_TYPE2(Ogre, Wizard), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, it deals 5 damage to target creature an opponent controls that was dealt damage this turn.
	// (the creatures with damage marked on them)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CUnsparingBoltcasterCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new TdmDamagedComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CUnsparingBoltcasterCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pTarget, 5);
	return false;
}

//____________________________________________________________________________
//
CZurgosVanguardCard::CZurgosVanguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zurgo's Vanguard"), CardType::Creature, CREATURE_TYPE2(Dog, Soldier), nID,
		_T("2") RED_MANA_TEXT, Power(0), Life(3))
{
	// Mobilize 1
	TdmAddMobilize(this, 1);

	// Zurgo's Vanguard's power is equal to the number of creatures you control. (as Nim Shrieker in Mirrodin)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
			ZoneId::Battlefield,
			new AnyCreatureComparer));
	cpAbility->SetChangePowerOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CAbzanDevoteeCard::CAbzanDevoteeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Abzan Devotee"), CardType::Creature, CREATURE_TYPE2(Dog, Cleric), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_nManaTurn(-1)
{
	// {1}: Add {W}, {B}, or {G}. Activate only once each turn. (as Mardu Devotee)
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLACK_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 3; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->GetCost().AddManaCost(_T("1"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CAbzanDevoteeCard::CanAddMana);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAbzanDevoteeCard::BeforeMana));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{B}: Return this card from your graveyard to your hand. (as Deathless Pilot in Aetherdrift)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
	cpAbility->SetGraveyardOnly();
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAbzanDevoteeCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CAbzanDevoteeCard::BeforeMana(CAbilityAction* pAction)
{
	m_nManaTurn = GetGame()->GetGameTurnNumber();
	return true;
}

BOOL CAbzanDevoteeCard::CanAddMana(BOOL bIncludeTricks)
{
	return m_nManaTurn != GetGame()->GetGameTurnNumber();
}

bool CAbzanDevoteeCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, GetOwner()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CAdornedCrocodileCard::CAdornedCrocodileCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Adorned Crocodile"), CardType::Creature, CREATURE_TYPE(Crocodile), nID,
		_T("4") BLACK_MANA_TEXT, Power(5), Life(3))
	, m_Renew(this)
{
	// When this creature dies, create a 2/2 black Zombie Druid creature token.
	AddDiesTrigger(this, &CAdornedCrocodileCard::BeforeZombie);

	// Renew - {B}, Exile this card from your graveyard: Put a +1/+1 counter on target creature.
	m_Renew.AddRenew(BLACK_MANA_TEXT, CAbility::ResolutionStartedCallback(this, &CAdornedCrocodileCard::BeforeRenew));
}

bool CAdornedCrocodileCard::BeforeZombie(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Zombie Druid (A)"), 55341, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CAdornedCrocodileCard::BeforeRenew(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CAlchemistsAssistantCard::CAlchemistsAssistantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Alchemist's Assistant"), CardType::Creature, CREATURE_TYPE(Monkey), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_Renew(this)
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Renew - {1}{B}, Exile this card from your graveyard: Put a lifelink counter on target creature.
	m_Renew.AddRenew(_T("1") BLACK_MANA_TEXT, CAbility::ResolutionStartedCallback(this, &CAlchemistsAssistantCard::BeforeRenew));
}

bool CAlchemistsAssistantCard::BeforeRenew(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(LIFELINK_COUNTER, +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CAvengeroftheFallenCard::CAvengeroftheFallenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Avenger of the Fallen"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(4))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Mobilize X, where X is the number of creature cards in your graveyard. (as TdmAddMobilize, with the number of tokens in
	// nValue1 of the trigger context)
	typedef
		TTriggeredAbility< CAttackingTokenCreationAbility, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetTokenName(_T("Warrior (Mobilize)"));
	cpAbility->SetTokenuID(55337);
	cpAbility->SetTokenNumber(0);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAvengeroftheFallenCard::SetMobilizeContext));
	AddAbility(cpAbility.GetPointer());
}

bool CAvengeroftheFallenCard::SetMobilizeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	int nX = CCardFilter::GetFilter(_T("creatures"))->CountIncluded(
		GetController()->GetZoneById(ZoneId::Graveyard)->GetCardContainer());
	triggerContext.nValue1 = nX;
	return nX > 0;
}

//____________________________________________________________________________
//
CDeltaBloodfliesCard::CDeltaBloodfliesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Delta Bloodflies"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(2))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever this creature attacks, if you control a creature with a counter on it, each opponent loses 1 life.
	// (the condition is checked on resolution)
	AddSelfAttackTrigger(this, &CDeltaBloodfliesCard::BeforeLoseLife);
}

bool CDeltaBloodfliesCard::BeforeLoseLife(CAbilityAction* pAction)
{
	if (CTdmCounterConditionSupport::ControlsCreatureWithCounter(pAction->GetController()))
		EachOpponentLosesLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFeralDeathgorgerCard::CFeralDeathgorgerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Feral Deathgorger"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("5") BLACK_MANA_TEXT, Power(3), Life(5))
{
	// Flying, deathtouch
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When this creature enters, exile up to two target cards from a single graveyard. (as Arashin Sunshield: if the targets are
	// in different graveyards, only the cards of the first one's graveyard are exiled)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CFeralDeathgorgerCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetSubjectCount(0, 2);

	// Dusk Sight {1}{B}, Sorcery - Omen: Put a +1/+1 counter on up to one target creature. Draw a card. (Then shuffle this card
	// into its owner's library.)
	counted_ptr<CTargetSpell> cpDusk(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpDusk->GetTargeting()->SetSubjectCount(0, 1);
	cpDusk->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpDusk->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFeralDeathgorgerCard::BeforeDuskSight));
	TdmSetOmenSpell(cpDusk.GetPointer(), _T("Dusk Sight"));
	AddSpell(cpDusk.GetPointer());
}

bool CFeralDeathgorgerCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetAnyCardTargets(pAction, targets);

	CPlayer* pOwner = NULL;
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		if (!pOwner)
			pOwner = pCard->GetOwner();
		if (pCard->GetOwner() == pOwner)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	}
	return false;
}

bool CFeralDeathgorgerCard::BeforeDuskSight(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CGurmagRakshasaCard::CGurmagRakshasaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gurmag Rakshasa"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(5))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, target creature an opponent controls gets -2/-2 until end of turn and target creature you control
	// gets +2/+2 until end of turn. (two triggers, one for each target)
	{
		CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGurmagRakshasaCard::BeforeShrink, false, Characteristic::Negative);
		pTargeting->SetIncludeNonControllerCardsOnly();
	}
	{
		CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGurmagRakshasaCard::BeforePump, false, Characteristic::Positive);
		pTargeting->SetIncludeControllerCardsOnly();
	}
}

bool CGurmagRakshasaCard::BeforeShrink(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), -2, -2);
	return false;
}

bool CGurmagRakshasaCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 2, 2);
	return false;
}

//____________________________________________________________________________
//
// "Three or more different kinds of counters among creatures you control" (Hundred-Battle Veteran)
static BOOL TdmThreeKindsOfCounters(CPlayer* pPlayer)
{
	if (!pPlayer)
		return FALSE;
	std::set<CString> kinds;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;
		pCard->GetCounterContainer()->ForEachCounter([&kinds](Counter* pCounter)
		{
			if (pCounter->GetCount() > 0)
				kinds.insert(pCounter->GetName());
		});
	}
	return kinds.size() >= 3;
}

CHundredBattleVeteranCard::CHundredBattleVeteranCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hundred-Battle Veteran"), CardType::Creature, CREATURE_TYPE2(Zombie, Warrior), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(2))
	, m_CounterCondition(this)
	, m_bFromGraveyard(FALSE)
	, m_cpListener(VAR_NAME(m_cpListener), CardMovementEventSource::Listener::EventCallback(this, &CHundredBattleVeteranCard::OnZoneChanged))
{
	// As long as there are three or more different kinds of counters among creatures you control, this creature gets +2/+4.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new SpecificCardComparer(this), Power(+2), Life(+4)));
	AddAbility(cpAbility.GetPointer());
	m_CounterCondition.SetCondition(&TdmThreeKindsOfCounters);
	m_CounterCondition.Add(cpAbility.GetPointer());
	m_CounterCondition.AddTriggers();

	// You may cast this card from your graveyard. If you do, it enters with a finality counter on it. (as Undead Sprinter in
	// Duskmourn; the finality counter as LciAddFinality)
	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(this, AbilityType::Creature, _T("3") BLACK_MANA_TEXT));
	cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpSpell->SetGraveyardOnly();
	cpSpell->SetAbilityText(_T("Casts from your graveyard"));
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHundredBattleVeteranCard::OnGraveyardCast));
	AddSpell(cpSpell.GetPointer());

	GetMovedEventSource()->AddListener(m_cpListener.GetPointer());
}

bool CHundredBattleVeteranCard::OnGraveyardCast(CAbilityAction* pAction)
{
	m_bFromGraveyard = TRUE;
	return true;
}

void CHundredBattleVeteranCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone || pToZone->GetZoneId() == ZoneId::Stack)
		return;
	if (pToZone->GetZoneId() == ZoneId::Battlefield && pFromZone->GetZoneId() != ZoneId::Battlefield && m_bFromGraveyard)
		LciAddFinality(this);
	m_bFromGraveyard = FALSE;
}

//____________________________________________________________________________
//
CKinTreeNurturerCard::CKinTreeNurturerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kin-Tree Nurturer"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_Endure(this)
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature enters, it endures 1.
	AddEnterTrigger(this, &CKinTreeNurturerCard::BeforeEndure);
}

bool CKinTreeNurturerCard::BeforeEndure(CAbilityAction* pAction)
{
	m_Endure.Endure(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKrumarInitiateCard::CKrumarInitiateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Krumar Initiate"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_Endure(this)
{
	// {X}{B}, {T}, Pay X life: This creature endures X. Activate only as a sorcery.
	// (the X life is paid when the ability resolves)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLACK_MANA_TEXT));
	SetX(cpAbility.GetPointer());
	cpAbility->AddTapCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Pay X life: This creature endures X. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKrumarInitiateCard::BeforeEndure));
	AddAbility(cpAbility.GetPointer());
}

bool CKrumarInitiateCard::BeforeEndure(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX <= 0)
		return true;
	LoseLife(this, pAction->GetController(), nX);
	m_Endure.Endure(pAction->GetController(), nX);
	return true;
}

//____________________________________________________________________________
//
CNightbladeBrigadeCard::CNightbladeBrigadeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nightblade Brigade"), CardType::Creature, CREATURE_TYPE2(Goblin, Soldier), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(3))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Mobilize 1
	TdmAddMobilize(this, 1);

	// When this creature enters, surveil 1.
	AddEnterTrigger(this, &CNightbladeBrigadeCard::BeforeSurveil);
}

bool CNightbladeBrigadeCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPurgingStormbroodCard::CPurgingStormbroodCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Purging Stormbrood"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") BLACK_MANA_TEXT, Power(4), Life(4))
	, m_Ward(this)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Ward-Pay 2 life.
	m_Ward.SetLifeCost(2);

	// When this creature enters, remove all counters from up to one target creature.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CPurgingStormbroodCard::BeforeRemove, false, Characteristic::Negative);
	pTargeting->SetSubjectCount(0, 1);

	// Absorb Essence {1}{W}, Instant - Omen: Target creature gets +2/+2 and gains lifelink and hexproof until end of turn. (Then
	// shuffle this card into its owner's library.)
	counted_ptr<CTargetSpell> cpAbsorb(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbsorb->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbsorb->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPurgingStormbroodCard::BeforeAbsorb));
	TdmSetOmenSpell(cpAbsorb.GetPointer(), _T("Absorb Essence"));
	AddSpell(cpAbsorb.GetPointer());
}

bool CPurgingStormbroodCard::BeforeRemove(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		RemoveAllCounters(pCard);
	return false;
}

bool CPurgingStormbroodCard::BeforeAbsorb(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pCreature, 2, 2);
	pCreature->GetCardKeyword()->AddLifelink(TRUE);
	pCreature->GetCardKeyword()->AddHexproof(TRUE);
	return false;
}

//____________________________________________________________________________
//
CQarsiRevenantCard::CQarsiRevenantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Qarsi Revenant"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Renew(this)
{
	// Flying, deathtouch, lifelink
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// Renew - {2}{B}, Exile this card from your graveyard: Put a flying counter, a deathtouch counter, and a lifelink counter on
	// target creature.
	m_Renew.AddRenew(_T("2") BLACK_MANA_TEXT, CAbility::ResolutionStartedCallback(this, &CQarsiRevenantCard::BeforeRenew));
}

bool CQarsiRevenantCard::BeforeRenew(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier(FLYING_COUNTER, +1).ApplyTo(pCard);
		CCardCounterModifier(DEATHTOUCH_COUNTER, +1).ApplyTo(pCard);
		CCardCounterModifier(LIFELINK_COUNTER, +1).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CRotCurseRakshasaCard::CRotCurseRakshasaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rot-Curse Rakshasa"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("1") BLACK_MANA_TEXT, Power(5), Life(5))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Decayed (This creature can't block. When it attacks, sacrifice it at end of combat.) (as the Zombie (W) token)
	GetCreatureKeyword()->AddCantBlock(FALSE);
	AddSelfAttackTrigger(this, &CRotCurseRakshasaCard::BeforeSchedule);

	// Renew - {X}{B}{B}, Exile this card from your graveyard: Put a decayed counter on each of X target creatures.
	// Not implemented: the engine has no decayed counters.
}

bool CRotCurseRakshasaCard::BeforeSchedule(CAbilityAction* pAction)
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

//____________________________________________________________________________
//
CSandskitterOutriderCard::CSandskitterOutriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sandskitter Outrider"), CardType::Creature, CREATURE_TYPE2(Goblin, Soldier), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_Endure(this)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, it endures 2.
	AddEnterTrigger(this, &CSandskitterOutriderCard::BeforeEndure);
}

bool CSandskitterOutriderCard::BeforeEndure(CAbilityAction* pAction)
{
	m_Endure.Endure(pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CScavengerRegentCard::CScavengerRegentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scavenger Regent"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(4))
	, m_Ward(this)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Ward-Discard a card.
	m_Ward.SetDiscardCost(1, CCardFilter::GetFilter(_T("cards")));

	// Exude Toxin {X}{B}{B}, Sorcery - Omen: Each non-Dragon creature gets -X/-X until end of turn. (Then shuffle this card into
	// its owner's library.)
	counted_ptr<CGenericSpell> cpToxin(
		::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, BLACK_MANA_TEXT BLACK_MANA_TEXT));
	SetX(cpToxin.GetPointer());
	cpToxin->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CScavengerRegentCard::BeforeToxin));
	TdmSetOmenSpell(cpToxin.GetPointer(), _T("Exude Toxin"));
	AddSpell(cpToxin.GetPointer());
}

bool CScavengerRegentCard::BeforeToxin(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX <= 0)
		return true;

	CreatureTypeComparer dragon(CREATURE_TYPE(Dragon), false);
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsCreature() && !dragon(pCard))
				creatures.AddCard(pCard, CardPlacement::Top);
		}
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), -nX, -nX);
	return true;
}

//____________________________________________________________________________
//
CSidisiRegentoftheMireCard::CSidisiRegentoftheMireCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sidisi, Regent of the Mire"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Zombie, Snake, Warlock), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(3))
{
	// {T}, Sacrifice a creature you control with mana value X other than Sidisi: Return target creature card with mana value X
	// plus 1 from your graveyard to the battlefield. Activate only as a sorcery.
	// (the creature with mana value X is sacrificed when the ability resolves; without it, nothing returns)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSidisiRegentoftheMireCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CSidisiRegentoftheMireCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Graveyard)
		return false;

	int nX = pTarget->GetConvertedManaCost() - 1;
	if (nX < 0)
		return false;

	CPlayer* pController = pAction->GetController();
	CCardFilter sacrificeFilter(_T("a creature with that mana value other than Sidisi"), _T("creatures with that mana value other than Sidisi"),
		new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::equal_to<int>>(nX)));
	sacrificeFilter.AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));

	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = sacrificeFilter.CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return false;
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &sacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (sacrificeFilter.CountIncluded(pBattlefield->GetCardContainer()) < nBefore && pTarget->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CSinkholeSurveyorCard::CSinkholeSurveyorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sinkhole Surveyor"), CardType::Creature, CREATURE_TYPE2(Bird, Scout), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(3))
	, m_Endure(this)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever this creature attacks, you lose 1 life and this creature endures 1.
	AddSelfAttackTrigger(this, &CSinkholeSurveyorCard::BeforeEndure);
}

bool CSinkholeSurveyorCard::BeforeEndure(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetController(), 1);
	m_Endure.Endure(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CUnburiedEarthcarverCard::CUnburiedEarthcarverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unburied Earthcarver"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_SacrificeFilter(_T("another creature"), _T("other creatures"), new AnyCreatureComparer)
{
	m_SacrificeFilter.AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));

	// {2}, Sacrifice another creature: Put a +1/+1 counter on this creature.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on this creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUnburiedEarthcarverCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CUnburiedEarthcarverCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CUnrootedAncestorCard::CUnrootedAncestorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unrooted Ancestor"), CardType::Creature, CREATURE_TYPE2(Spirit, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_SacrificeFilter(_T("another creature"), _T("other creatures"), new AnyCreatureComparer)
{
	m_SacrificeFilter.AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));

	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// {1}, Sacrifice another creature: This creature gains indestructible until end of turn. Tap it.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("This creature gains indestructible until end of turn. Tap it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUnrootedAncestorCard::BeforeIndestructible));
	AddAbility(cpAbility.GetPointer());
}

bool CUnrootedAncestorCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	GetCardKeyword()->AddIndestructible(TRUE);
	CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CVeneratedStormsingerCard::CVeneratedStormsingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Venerated Stormsinger"), CardType::Creature, CREATURE_TYPE2(Orc, Cleric), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Mobilize 1
	TdmAddMobilize(this, 1);

	// Whenever this creature or another creature you control dies, each opponent loses 1 life and you gain 1 life.
	AddDiesTrigger(this, &CVeneratedStormsingerCard::BeforeDrain);
	AddAnotherCreatureDiesTrigger<CVeneratedStormsingerCard>(this, NULL, &CVeneratedStormsingerCard::BeforeDrain);
}

bool CVeneratedStormsingerCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

//____________________________________________________________________________
//
CYathanTombguardCard::CYathanTombguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yathan Tombguard"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever a creature you control with a counter on it deals combat damage to a player, you draw a card and you lose 1 life.
	// (as the Jeskai mode of Frostcliff Siege)
	counted_ptr<DamageTriggeredAbility> cpAbility(::CreateObject<DamageTriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new CardAnyCountersComparer);
	cpAbility->SetOptionalType(DamageTriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(DamageTriggeredAbility::ContextFunction(this, &CYathanTombguardCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CYathanTombguardCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CYathanTombguardCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	return pToPlayer && pToPlayer != GetController();
}

bool CYathanTombguardCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CAegisSculptorCard::CAegisSculptorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Aegis Sculptor"), CardType::Creature, CREATURE_TYPE2(Bird, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(3))
	, m_Ward(this)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// At the beginning of your upkeep, you may exile two cards from your graveyard. If you do, put a +1/+1 counter on this
	// creature.
	AddStepTrigger<CAegisSculptorCard>(this, NodeId::UpkeepStep, true, NULL, &CAegisSculptorCard::BeforeExile);
}

bool CAegisSculptorCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	if (pGraveyard->GetSize() < 2)
		return true;

	int nBefore = pGraveyard->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 2, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Exile, MoveType::Others);
	if (pGraveyard->GetSize() <= nBefore - 2 && GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CAgentofKotisCard::CAgentofKotisCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Agent of Kotis"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_Renew(this)
{
	// Renew - {3}{U}, Exile this card from your graveyard: Put two +1/+1 counters on target creature.
	m_Renew.AddRenew(_T("3") BLUE_MANA_TEXT, CAbility::ResolutionStartedCallback(this, &CAgentofKotisCard::BeforeRenew));
}

bool CAgentofKotisCard::BeforeRenew(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 2);
	return false;
}

//____________________________________________________________________________
//
CAmblingStormshellCard::CAmblingStormshellCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ambling Stormshell"), CardType::Creature, CREATURE_TYPE(Turtle), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(9))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// Whenever this creature attacks, put three stun counters on it and draw three cards.
	AddSelfAttackTrigger(this, &CAmblingStormshellCard::BeforeAttack);

	// Whenever you cast a Turtle spell, untap this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Turtle), false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAmblingStormshellCard::BeforeUntap));
	AddAbility(cpAbility.GetPointer());
}

bool CAmblingStormshellCard::BeforeAttack(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(STUN_COUNTER, +3).ApplyTo(this);
	DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

bool CAmblingStormshellCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CConstrictorSageCard::CConstrictorSageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Constrictor Sage"), CardType::Creature, CREATURE_TYPE2(Snake, Wizard), nID,
		_T("4") BLUE_MANA_TEXT, Power(4), Life(4))
	, m_Renew(this)
{
	// When this creature enters, tap target creature an opponent controls and put a stun counter on it.
	{
		CTargeting* pTargeting = AddEnterTargetTrigger(this, &CConstrictorSageCard::BeforeStun, false, Characteristic::Negative);
		pTargeting->SetIncludeNonControllerCardsOnly();
	}

	// Renew - {2}{U}, Exile this card from your graveyard: Tap target creature an opponent controls and put a stun counter on it.
	{
		CTargeting* pTargeting = m_Renew.AddRenew(_T("2") BLUE_MANA_TEXT,
			CAbility::ResolutionStartedCallback(this, &CConstrictorSageCard::BeforeStun));
		pTargeting->SetIncludeNonControllerCardsOnly();
		pTargeting->SetDefaultCharacteristic(Characteristic::Negative);
	}
}

bool CConstrictorSageCard::BeforeStun(CAbilityAction* pAction)
{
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
CDirgurIslandDragonCard::CDirgurIslandDragonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dirgur Island Dragon"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("5") BLUE_MANA_TEXT, Power(4), Life(4))
	, m_Ward(this)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// Skimming Strike {1}{U}, Instant - Omen: Tap up to one target creature. Draw a card. (Then shuffle this card into its owner's
	// library.)
	counted_ptr<CTargetSpell> cpStrike(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpStrike->GetTargeting()->SetSubjectCount(0, 1);
	cpStrike->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpStrike->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDirgurIslandDragonCard::BeforeStrike));
	TdmSetOmenSpell(cpStrike.GetPointer(), _T("Skimming Strike"));
	AddSpell(cpStrike.GetPointer());
}

bool CDirgurIslandDragonCard::BeforeStrike(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CDragonologistCard::CDragonologistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dragonologist"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// When this creature enters, look at the top six cards of your library. You may reveal an instant, sorcery, or Dragon card
	// from among them and put it into your hand. Put the rest on the bottom of your library in a random order.
	AddEnterTrigger(this, &CDragonologistCard::BeforeLook);

	// Untapped Dragons you control have hexproof. (as the static card keywords of Aetherdrift)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Dragon), false), new TdmUntappedComparer),
			Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
	cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CDragonologistCard::BeforeLook(CAbilityAction* pAction)
{
	CCardFilter filter(_T("an instant, sorcery, or Dragon card"), _T("instant, sorcery, or Dragon cards"),
		new OrCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false),
			new CreatureTypeComparer(CREATURE_TYPE(Dragon), false)));
	BlbLookTopToZoneRestBottom(GetGame(), pAction->GetController(), 6, &filter, ZoneId::Hand);
	return true;
}

//____________________________________________________________________________
//
CDragonstormForecasterCard::CDragonstormForecasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dragonstorm Forecaster"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		BLUE_MANA_TEXT, Power(0), Life(3))
{
	// {2}, {T}: Search your library for a card named Dragonstorm Globe or Boulderborn Dragon, reveal it, put it into your hand,
	// then shuffle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Search your library for a card named Dragonstorm Globe or Boulderborn Dragon. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDragonstormForecasterCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CDragonstormForecasterCard::BeforeSearch(CAbilityAction* pAction)
{
	CCardFilter filter(_T("a card named Dragonstorm Globe or Boulderborn Dragon"), _T("cards named Dragonstorm Globe or Boulderborn Dragon"),
		new OrCardComparer(new CardNameComparer(_T("Dragonstorm Globe")), new CardNameComparer(_T("Boulderborn Dragon"))));
	SearchToHand(GetGame(), pAction->GetController(), 1, &filter);
	return true;
}

//____________________________________________________________________________
//
CHighspireBellRingerCard::CHighspireBellRingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Highspire Bell-Ringer"), CardType::Creature, CREATURE_TYPE2(Djinn, Monk), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(4))
	, m_pReduction(NULL)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// The second spell you cast each turn costs {1} less to cast. (as Monk Class in Forgotten Realms: the reduction is active only
	// while you've cast exactly one spell this turn)
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new TrueCardComparer, _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
		m_pReduction = cpAbility.GetPointer();
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHighspireBellRingerCard::SetCastContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UntapStep));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHighspireBellRingerCard::SetNodeContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHighspireBellRingerCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}
}

void CHighspireBellRingerCard::UpdateReduction() const
{
	if (!m_pReduction || GetZoneId() != ZoneId::Battlefield || !GetController())
		return;
	if (GetController()->GetTurnCastedSpellCount() == 1)
		m_pReduction->StartEnchantment();
	else
		m_pReduction->EndEnchantment();
}

bool CHighspireBellRingerCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	UpdateReduction();
	return false;
}

bool CHighspireBellRingerCard::SetNodeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	UpdateReduction();
	return false;
}

bool CHighspireBellRingerCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	UpdateReduction();
	return false;
}

//____________________________________________________________________________
//
CHumblingElderCard::CHumblingElderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Humbling Elder"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		BLUE_MANA_TEXT, Power(1), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, target creature an opponent controls gets -2/-0 until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CHumblingElderCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CHumblingElderCard::BeforeShrink(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), -2, 0);
	return false;
}

//____________________________________________________________________________
//
CIceridgeSerpentCard::CIceridgeSerpentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Iceridge Serpent"), CardType::Creature, CREATURE_TYPE(Serpent), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, return target creature an opponent controls to its owner's hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CIceridgeSerpentCard::BeforeBounce, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CIceridgeSerpentCard::BeforeBounce(CAbilityAction* pAction)
{
	BounceCreature(pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CKishlaTrawlersCard::CKishlaTrawlersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kishla Trawlers"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, you may exile a creature card from your graveyard. When you do, return target instant or sorcery
	// card from your graveyard to your hand. (the instant or sorcery card is chosen on resolution, without targeting)
	AddEnterTrigger(this, &CKishlaTrawlersCard::BeforeExile, true);
}

bool CKishlaTrawlersCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	const CCardFilter* pCreatures = CCardFilter::GetFilter(_T("creatures"));
	int nBefore = pCreatures->CountIncluded(pGraveyard->GetCardContainer());
	if (nBefore == 0)
		return true;

	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, pCreatures, ZoneId::Exile, MoveType::Others);
	if (pCreatures->CountIncluded(pGraveyard->GetCardContainer()) >= nBefore)
		return true;

	CCardFilter spells(_T("an instant or sorcery card"), _T("instant or sorcery cards"),
		new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
	if (spells.CountIncluded(pGraveyard->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &spells, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CMarangRiverRegentCard::CMarangRiverRegentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Marang River Regent"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(7))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, return up to two other target nonland permanents to their owners' hands.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMarangRiverRegentCard::BeforeBounce, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetExcludeOwnerCard();
	pTargeting->SetSubjectCount(0, 2);

	// Coil and Catch {3}{U}, Instant - Omen: Draw three cards, then discard a card. (Then shuffle this card into its owner's
	// library.)
	counted_ptr<CGenericSpell> cpCoil(::CreateObject<CGenericSpell>(this, AbilityType::Instant, _T("3") BLUE_MANA_TEXT));
	cpCoil->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMarangRiverRegentCard::BeforeCoil));
	TdmSetOmenSpell(cpCoil.GetPointer(), _T("Coil and Catch"));
	AddSpell(cpCoil.GetPointer());
}

bool CMarangRiverRegentCard::BeforeBounce(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetAnyCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	}
	return false;
}

bool CMarangRiverRegentCard::BeforeCoil(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSibsigAppraiserCard::CSibsigAppraiserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sibsig Appraiser"), CardType::Creature, CREATURE_TYPE2(Zombie, Advisor), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, look at the top two cards of your library. Put one of them into your hand and the other into
	// your graveyard.
	AddEnterTrigger(this, &CSibsigAppraiserCard::BeforeLook);
}

bool CSibsigAppraiserCard::BeforeLook(CAbilityAction* pAction)
{
	LciLookTopOneToHandRestGraveyard(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CSnowmeltStagCard::CSnowmeltStagCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Snowmelt Stag"), CardType::Creature, CREATURE_TYPE2(Elemental, Elk), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(5))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// During your turn, this creature has base power and toughness 5/2. (as +3/-3 during your turn, with the static ability of
	// Ratcatcher Trainee in Wilds of Eldraine)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new WoeSelfYourTurnComparer(this), Power(+3), Life(-3)));
	AddAbility(cpAbility.GetPointer());

	// {5}{U}{U}: This creature can't be blocked this turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpUnblockable(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT));
	cpUnblockable->SetAbilityText(_T("This creature can't be blocked this turn. Activates"));
	cpUnblockable->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSnowmeltStagCard::BeforeUnblockable));
	AddAbility(cpUnblockable.GetPointer());
}

bool CSnowmeltStagCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE);
	return true;
}

//____________________________________________________________________________
//
CTemurDevoteeCard::CTemurDevoteeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Temur Devotee"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("1") BLUE_MANA_TEXT, Power(3), Life(3))
	, m_nManaTurn(-1)
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// {1}: Add {G}, {U}, or {R}. Activate only once each turn. (as Mardu Devotee)
	LPCTSTR mana[] = { GREEN_MANA_TEXT, BLUE_MANA_TEXT, RED_MANA_TEXT };
	for (int i = 0; i < 3; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->GetCost().AddManaCost(_T("1"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CTemurDevoteeCard::CanAddMana);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTemurDevoteeCard::BeforeMana));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTemurDevoteeCard::BeforeMana(CAbilityAction* pAction)
{
	m_nManaTurn = GetGame()->GetGameTurnNumber();
	return true;
}

BOOL CTemurDevoteeCard::CanAddMana(BOOL bIncludeTricks)
{
	return m_nManaTurn != GetGame()->GetGameTurnNumber();
}

//____________________________________________________________________________
//
CVeteranIceClimberCard::CVeteranIceClimberCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Veteran Ice Climber"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// This creature can't be blocked.
	GetCreatureKeyword()->AddUnblockable(FALSE);

	// Whenever this creature attacks, up to one target player mills cards equal to this creature's power.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CVeteranIceClimberCard::BeforeMill, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
	pTargeting->SetSubjectCount(0, 1);
}

bool CVeteranIceClimberCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	int nPower = (GetZoneId() == ZoneId::Battlefield) ? (int)GetPower() : (int)GetLastKnownPower();
	if (pPlayer && nPower > 0)
		Mill(pPlayer, nPower);
	return false;
}

//____________________________________________________________________________
//
CWhirlwingStormbroodCard::CWhirlwingStormbroodCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Whirlwing Stormbrood"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") BLUE_MANA_TEXT, Power(4), Life(3))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// You may cast sorcery spells and Dragon spells as though they had flash. (as the noncreature spells of Bloomburrow)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new OrCardComparer(new CardTypeComparer(CardType::Sorcery, false), new CreatureTypeComparer(CREATURE_TYPE(Dragon), false)),
			Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Pflash);
	cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
	cpAbility->SetAffectCardsInTheseZones(ZoneId::Hand | ZoneId::Stack | ZoneId::Graveyard | ZoneId::Library | ZoneId::Exile);
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());

	// Dynamic Soar {2}{G}, Sorcery - Omen: Put three +1/+1 counters on target creature you control. (Then shuffle this card into
	// its owner's library.)
	counted_ptr<CTargetSpell> cpSoar(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSoar->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSoar->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSoar->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWhirlwingStormbroodCard::BeforeSoar));
	TdmSetOmenSpell(cpSoar.GetPointer(), _T("Dynamic Soar"));
	AddSpell(cpSoar.GetPointer());
}

bool CWhirlwingStormbroodCard::BeforeSoar(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 3);
	return false;
}

//____________________________________________________________________________
//
CWingbladeDiscipleCard::CWingbladeDiscipleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wingblade Disciple"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Flurry - Whenever you cast your second spell each turn, create a 1/1 white Bird creature token with flying.
	AddSecondSpellTrigger(this, &CWingbladeDiscipleCard::SetSecondSpellContext, &CWingbladeDiscipleCard::BeforeBird);
}

bool CWingbladeDiscipleCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CWingbladeDiscipleCard::BeforeBird(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Bird (A)"), 2770, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// The other costs of a creature with three monocolored hybrid symbols {2/C1}{2/C2}{2/C3}: the main spell has the cost with all
// the colors; the other seven combinations are added with AddCostVariants (as the Lockets of GRN)
static void TdmAddMonoHybridCreatureCosts(CCard* pCard, LPCTSTR strColor1, LPCTSTR strColor2, LPCTSTR strColor3)
{
	LPCTSTR colors[3] = { strColor1, strColor2, strColor3 };
	CString costs[7];
	LPCTSTR costTexts[7];
	int nCount = 0;
	for (int nMask = 6; nMask >= 0; --nMask)
	{
		CString strColored;
		int nGeneric = 0;
		for (int i = 0; i < 3; ++i)
		{
			if (nMask & (1 << i))
				strColored += colors[i];
			else
				nGeneric += 2;
		}
		costs[nCount] = MakeCost(nGeneric, strColored);
		costTexts[nCount] = costs[nCount];
		++nCount;
	}
	AddCostVariants(pCard, costTexts, nCount);
}

//____________________________________________________________________________
//
CArmamentDragonCard::CArmamentDragonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Armament Dragon"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("3") WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(4))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, distribute three +1/+1 counters among one, two, or three target creatures you control.
	// (with one target it gets three counters; with two, the first one gets two; with three, one each)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CArmamentDragonCard::BeforeCounters, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(1, 3);
}

bool CArmamentDragonCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetAnyCardTargets(pAction, targets);
	CCountedCardContainer creatures;
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			creatures.AddCard(targets.GetAt(i), CardPlacement::Bottom);

	int nTargets = creatures.GetSize();
	for (int i = 0; i < nTargets; ++i)
	{
		int nCounters = (nTargets == 1) ? 3 : (nTargets == 2 && i == 0) ? 2 : 1;
		AddPlusCounter(creatures.GetAt(i), nCounters);
	}
	return false;
}

//____________________________________________________________________________
//
// The total toughness of the creatures pPlayer controls (Betor, Kin to All)
static int TdmTotalToughness(CPlayer* pPlayer)
{
	int nTotal = 0;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature())
			nTotal += (int)pCreature->GetToughness();
	}
	return nTotal;
}

CBetorKintoAllCard::CBetorKintoAllCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Betor, Kin to All"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Spirit, Dragon), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(7))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// At the beginning of your end step, if creatures you control have total toughness 10 or greater, draw a card. Then if
	// creatures you control have total toughness 20 or greater, untap each creature you control. Then if creatures you control
	// have total toughness 40 or greater, each opponent loses half their life, rounded up.
	AddStepTrigger<CBetorKintoAllCard>(this, NodeId::EndStep, false, NULL, &CBetorKintoAllCard::BeforeEndStep);
}

bool CBetorKintoAllCard::BeforeEndStep(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (TdmTotalToughness(pController) < 10)
		return true;
	DrawCards(GetGame(), pController, 1);

	if (TdmTotalToughness(pController) < 20)
		return true;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer creatures;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
			creatures.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < creatures.GetSize(); ++i)
		CCardOrientationModifier(FALSE).ApplyTo(creatures.GetAt(i));

	if (TdmTotalToughness(pController) < 40)
		return true;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pController)
			continue;
		int nLife = (int)pPlayer->GetLife();
		if (nLife > 0)
			LoseLife(this, pPlayer, (nLife + 1) / 2);
	}
	return true;
}

//____________________________________________________________________________
//
CBoneCairnButcherCard::CBoneCairnButcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bone-Cairn Butcher"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Mobilize 2
	TdmAddMobilize(this, 2);

	// Attacking tokens you control have deathtouch.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new TdmAttackingTokenComparer, Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Deathtouch);
	cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CCoriMountainStalwartCard::CCoriMountainStalwartCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cori Mountain Stalwart"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Flurry - Whenever you cast your second spell each turn, this creature deals 2 damage to each opponent and you gain 2 life.
	AddSecondSpellTrigger(this, &CCoriMountainStalwartCard::SetSecondSpellContext, &CCoriMountainStalwartCard::BeforeDrain);
}

bool CCoriMountainStalwartCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CCoriMountainStalwartCard::BeforeDrain(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 2);
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CEffortlessMasterCard::CEffortlessMasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Effortless Master"), CardType::Creature, CREATURE_TYPE2(Orc, Monk), nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT, Power(4), Life(3))
	, m_cpListener(VAR_NAME(m_cpListener), CardMovementEventSource::Listener::EventCallback(this, &CEffortlessMasterCard::OnZoneChanged))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// This creature enters with two +1/+1 counters on it if you've cast two or more spells this turn. (a listener of its
	// movements, as Golgari Raiders)
	GetMovedEventSource()->AddListener(m_cpListener.GetPointer());
}

void CEffortlessMasterCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pToZone->GetZoneId() == ZoneId::Battlefield && pFromZone->GetZoneId() != ZoneId::Battlefield &&
		GetController() && GetController()->GetTurnCastedSpellCount() >= 2)
		AddPlusCounter(this, 2);
}

//____________________________________________________________________________
//
CEshkiDragonclawCard::CEshkiDragonclawCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Eshki Dragonclaw"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
	, m_Ward(this)
	, m_nCreatureTurn(-1)
	, m_nNoncreatureTurn(-1)
{
	// Vigilance, trample, ward {1}
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
	m_Ward.SetManaCost(_T("1"));

	// (the creature and noncreature spells you cast are noted without the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEshkiDragonclawCard::SetCastContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of combat on your turn, if you've cast both a creature spell and a noncreature spell this turn, draw a card
	// and put two +1/+1 counters on Eshki Dragonclaw.
	AddStepTrigger<CEshkiDragonclawCard>(this, NodeId::BeginningOfCombatStep, false,
		&CEshkiDragonclawCard::SetCombatContext, &CEshkiDragonclawCard::BeforeDraw);
}

bool CEshkiDragonclawCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (!pCard)
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (pCard->GetCardType().IsCreature())
		m_nCreatureTurn = nTurn;
	else
		m_nNoncreatureTurn = nTurn;
	return false;
}

bool CEshkiDragonclawCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	return m_nCreatureTurn == nTurn && m_nNoncreatureTurn == nTurn;
}

bool CEshkiDragonclawCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 2);
	return true;
}

//____________________________________________________________________________
//
CFangkeepersFamiliarCard::CFangkeepersFamiliarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fangkeeper's Familiar"), CardType::Creature, CREATURE_TYPE(Snake), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
	, m_ModeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CFangkeepersFamiliarCard::OnModeSelected))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, choose one -
	// - You gain 3 life and surveil 3.
	// - Destroy target enchantment.
	// - Counter target creature spell.
	// (the mode, the enchantment and the creature spell are chosen on resolution, without targeting)
	AddEnterTrigger(this, &CFangkeepersFamiliarCard::BeforeChoose);
}

bool CFangkeepersFamiliarCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("You gain 3 life and surveil 3");
		entries.push_back(entry);
	}

	// The enchantments on the battlefield
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (!CardTypeComparer(CardType::_Enchantment, false)(pCard))
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.strText.Format(_T("Destroy %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}

	// The creature spells on the stack
	const CStack& stack = GetGame()->GetStack();
	for (int l = 0; l < stack.GetStackSize(); ++l)
	{
		const CStackAbilityAction* pStackAction = stack.GetStackAction(l).GetPointer();
		if (!pStackAction || !pStackAction->IsSpell())
			continue;
		CCard* pSpell = pStackAction->GetAbility()->GetCard();
		if (!pSpell || pSpell == this || !pSpell->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pSpell;
		entry.strText.Format(_T("Counter %s"), pSpell->GetCardName(TRUE));
		entries.push_back(entry);
	}

	m_ModeSelection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CFangkeepersFamiliarCard::OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 0)
		{
			GainLife(this, pSelectionPlayer, 3);
			CSurveilModifier(GetGame(), 3, this).ApplyTo(pSelectionPlayer);
			break;
		}

		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(pCard, pSelectionPlayer);
		else if (pCard->GetZoneId() == ZoneId::Stack)
		{
			CStack& stack = GetGame()->GetStack();
			if (stack.CanCounterSpell(pSelectionPlayer, pCard, TRUE, ZoneId::Graveyard, CardPlacement::Top))
				stack.CounterSpell(pSelectionPlayer, pCard, TRUE, ZoneId::Graveyard, CardPlacement::Top);
		}
		break;
	}
}

//____________________________________________________________________________
//
CFelotharDawnoftheAbzanCard::CFelotharDawnoftheAbzanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Felothar, Dawn of the Abzan"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warrior), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever Felothar enters or attacks, you may sacrifice a nonland permanent. When you do, put a +1/+1 counter on each creature
	// you control.
	AddEnterTrigger(this, &CFelotharDawnoftheAbzanCard::BeforeSacrifice, true);
	AddSelfAttackTrigger(this, &CFelotharDawnoftheAbzanCard::BeforeSacrifice, true);
}

bool CFelotharDawnoftheAbzanCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	CCardFilter nonland(_T("a nonland permanent"), _T("nonland permanents"),
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	int nBefore = nonland.CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return true;

	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &nonland, ZoneId::Graveyard, MoveType::Sacrifice);
	if (nonland.CountIncluded(pBattlefield->GetCardContainer()) >= nBefore)
		return true;

	CCountedCardContainer creatures;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
			creatures.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < creatures.GetSize(); ++i)
		AddPlusCounter(creatures.GetAt(i), 1);
	return true;
}

//____________________________________________________________________________
//
CFlameholdGrapplerCard::CFlameholdGrapplerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Flamehold Grappler"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
	, m_nArmedTurn(-1)
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// When this creature enters, copy the next spell you cast this turn when you cast it. You may choose new targets for the copy.
	// (as Cloven Casting: only instant and sorcery spells are copied; the engine can't copy permanent spells)
	AddEnterTrigger(this, &CFlameholdGrapplerCard::BeforeArm);

	typedef
		TTriggeredAbility< CTriggeredCopyCastAbility1, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFlameholdGrapplerCard::SetCopyContext));
	AddAbility(cpAbility.GetPointer());
}

bool CFlameholdGrapplerCard::BeforeArm(CAbilityAction* pAction)
{
	m_nArmedTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CFlameholdGrapplerCard::SetCopyContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard) const
{
	// The next spell cast this turn, whatever its type
	if (m_nArmedTurn != GetGame()->GetGameTurnNumber() || !pCard)
		return false;
	m_nArmedTurn = -1;

	if (!CardTypeComparer(CardType::Instant | CardType::Sorcery, false)(pCard))
		return false;
	SetCopiedSpell(GetGame(), triggerContext, pCard);
	return triggerContext.m_pStackAction != NULL;
}

//____________________________________________________________________________
//
CGurmagNightwatchCard::CGurmagNightwatchCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gurmag Nightwatch"), CardType::Creature, CREATURE_TYPE2(Human, Ranger), nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
{
	// {2/B}{2/G}{2/U}
	TdmAddMonoHybridCreatureCosts(this, BLACK_MANA_TEXT, GREEN_MANA_TEXT, BLUE_MANA_TEXT);

	// When this creature enters, look at the top three cards of your library. You may put one of those cards back on top of your
	// library. Put the rest into your graveyard. (the player chooses the cards that go to the graveyard: two or three)
	AddEnterTrigger(this, &CGurmagNightwatchCard::BeforeLook);
}

bool CGurmagNightwatchCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = pController->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > 3)
		nCount = 3;
	if (nCount <= 0)
		return true;

	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nCount, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(nCount - 1), MaximumValue(nCount),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::PrimaryPlayer,
		CCardFilter::GetFilter(_T("cards")),
		ZoneId::Graveyard,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Library, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CHardenedTacticianCard::CHardenedTacticianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hardened Tactician"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(4))
	, m_TokenFilter(_T("a token"), _T("tokens"), new CardTypeComparer(CardType::Token, false))
{
	// {1}, Sacrifice a token: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("1"), 1));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_TokenFilter);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CHostoftheHereafterCard::CHostoftheHereafterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Host of the Hereafter"), CardType::Creature, CREATURE_TYPE2(Zombie, Warlock), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
	, m_cpListener(VAR_NAME(m_cpListener), CardMovementEventSource::Listener::EventCallback(this, &CHostoftheHereafterCard::OnZoneChanged))
{
	// This creature enters with two +1/+1 counters on it. (a listener of its movements, as Golgari Raiders)
	GetMovedEventSource()->AddListener(m_cpListener.GetPointer());

	// Whenever this creature or another creature you control dies, if it had counters on it, put its counters on up to one target
	// creature you control.
	// Not implemented: the engine doesn't keep the counters of a creature that has left the battlefield.
}

void CHostoftheHereafterCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pToZone->GetZoneId() == ZoneId::Battlefield && pFromZone->GetZoneId() != ZoneId::Battlefield)
		AddPlusCounter(this, 2);
}

//____________________________________________________________________________
//
CJeskaiBrushmasterCard::CJeskaiBrushmasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jeskai Brushmaster"), CardType::Creature, CREATURE_TYPE2(Orc, Monk), nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(4))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Prowess
	AddProwess(this);
}

//____________________________________________________________________________
//
CJeskaiShrinekeeperCard::CJeskaiShrinekeeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jeskai Shrinekeeper"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Flying, haste
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature deals combat damage to a player, you gain 1 life and draw a card.
	AddCombatDamagePlayerTrigger(this, &CJeskaiShrinekeeperCard::BeforeDraw);
}

bool CJeskaiShrinekeeperCard::BeforeDraw(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKarakykGuardianCard::CKarakykGuardianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Karakyk Guardian"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("3") GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, Power(6), Life(5))
	, m_bHexproofLost(FALSE)
	, m_cpListener(VAR_NAME(m_cpListener), CardMovementEventSource::Listener::EventCallback(this, &CKarakykGuardianCard::OnZoneChanged))
{
	// Flying, vigilance, trample
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// This creature has hexproof as long as it hasn't dealt damage yet.
	// (it loses hexproof the first time it deals damage to a player or a creature; it gets it back when it enters again)
	GetCardKeyword()->AddHexproof(FALSE);
	{
		counted_ptr<PlayerDamageTriggeredAbility> cpAbility(::CreateObject<PlayerDamageTriggeredAbility>(this));
		cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
		cpAbility->SetOptionalType(PlayerDamageTriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(PlayerDamageTriggeredAbility::ContextFunction(this, &CKarakykGuardianCard::SetPlayerDamageContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CreatureDamageTriggeredAbility> cpAbility(::CreateObject<CreatureDamageTriggeredAbility>(this));
		cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
		cpAbility->SetOptionalType(CreatureDamageTriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(CreatureDamageTriggeredAbility::ContextFunction(this, &CKarakykGuardianCard::SetCreatureDamageContext));
		AddAbility(cpAbility.GetPointer());
	}
	GetMovedEventSource()->AddListener(m_cpListener.GetPointer());
}

void CKarakykGuardianCard::LoseHexproof() const
{
	if (m_bHexproofLost || GetZoneId() != ZoneId::Battlefield)
		return;
	m_bHexproofLost = TRUE;
	const_cast<CKarakykGuardianCard*>(this)->GetCardKeyword()->RemoveHexproof(FALSE);
}

bool CKarakykGuardianCard::SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (pFromCard == this)
		LoseHexproof();
	return false;
}

bool CKarakykGuardianCard::SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	if (pFromCard == this)
		LoseHexproof();
	return false;
}

void CKarakykGuardianCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pToZone->GetZoneId() == ZoneId::Battlefield && pFromZone->GetZoneId() != ZoneId::Battlefield && m_bHexproofLost)
	{
		m_bHexproofLost = FALSE;
		GetCardKeyword()->AddHexproof(FALSE);
	}
}

//____________________________________________________________________________
//
CKheruGoldkeeperCard::CKheruGoldkeeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kheru Goldkeeper"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
	, m_Renew(this)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever one or more cards leave your graveyard during your turn, create a Treasure token. (as Attuned Hunter: it triggers
	// for each card that leaves your graveyard)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKheruGoldkeeperCard::SetLeaveContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKheruGoldkeeperCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());

	// Renew - {2}{B}{G}{U}, Exile this card from your graveyard: Put two +1/+1 counters and a flying counter on target creature.
	m_Renew.AddRenew(_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CKheruGoldkeeperCard::BeforeRenew));
}

bool CKheruGoldkeeperCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetGame()->GetActivePlayer() == GetController();
}

bool CKheruGoldkeeperCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CKheruGoldkeeperCard::BeforeRenew(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		AddPlusCounter(pCard, 2);
		CCardCounterModifier(FLYING_COUNTER, +1).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CKishlaSkimmerCard::CKishlaSkimmerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kishla Skimmer"), CardType::Creature, CREATURE_TYPE2(Bird, Scout), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
	, m_nDrawTurn(-1)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever a card leaves your graveyard during your turn, draw a card. This ability triggers only once each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKishlaSkimmerCard::SetLeaveContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKishlaSkimmerCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CKishlaSkimmerCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (GetGame()->GetActivePlayer() != GetController() || m_nDrawTurn == nTurn)
		return false;
	m_nDrawTurn = nTurn;
	return true;
}

bool CKishlaSkimmerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKotistheFangkeeperCard::CKotistheFangkeeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kotis, the Fangkeeper"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Zombie, Warrior), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Indestructible
	GetCardKeyword()->AddIndestructible(FALSE);

	// Whenever Kotis deals combat damage to a player, exile the top X cards of their library, where X is the amount of damage
	// dealt. You may cast any number of spells with mana value X or less from among them without paying their mana costs.
	// Not implemented: the engine can't cast cards from exile without paying their mana costs.
}

//____________________________________________________________________________
//
CLotuslightDancersCard::CLotuslightDancersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lotuslight Dancers"), CardType::Creature, CREATURE_TYPE2(Zombie, Bard), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(6))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature enters, search your library for a black card, a green card, and a blue card. Put those cards into your
	// graveyard, then shuffle. (three searches)
	AddEnterTrigger(this, &CLotuslightDancersCard::BeforeSearch);
}

bool CLotuslightDancersCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCardFilter black(_T("a black card"), _T("black cards"), new CardTypeComparer(CardType::Black, false));
	CCardFilter green(_T("a green card"), _T("green cards"), new CardTypeComparer(CardType::Green, false));
	CCardFilter blue(_T("a blue card"), _T("blue cards"), new CardTypeComparer(CardType::Blue, false));
	SearchToGraveyard(GetGame(), pController, 1, &black);
	SearchToGraveyard(GetGame(), pController, 1, &green);
	SearchToGraveyard(GetGame(), pController, 1, &blue);
	return true;
}

//____________________________________________________________________________
//
CMarduSiegebreakerCard::CMarduSiegebreakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mardu Siegebreaker"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Deathtouch, haste
	GetCardKeyword()->AddDeathtouch(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature enters, exile up to one other target creature you control until this creature leaves the battlefield.
	// (as Static Snare)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMarduSiegebreakerCard::BeforeExile, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetExcludeOwnerCard();
	pTargeting->SetSubjectCount(0, 1);
	AddLeaveTrigger(this, &CMarduSiegebreakerCard::BeforeReturn);

	// Whenever this creature attacks, for each opponent, create a tapped token that's a copy of the exiled card attacking that
	// opponent. At the beginning of your next end step, sacrifice those tokens.
	// Not implemented: the engine can't create token copies of cards.
}

bool CMarduSiegebreakerCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CMarduSiegebreakerCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMarshaloftheLostCard::CMarshaloftheLostCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Marshal of the Lost"), CardType::Creature, CREATURE_TYPE2(Orc, Warrior), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever you attack, target creature gets +X/+X until end of turn, where X is the number of attacking creatures.
	// (a trigger at the end of the attacker declaration)
	AddStepTargetTrigger<CMarshaloftheLostCard>(this, NodeId::DeclareAttackersStep2,
		&CMarshaloftheLostCard::SetAttackContext, &CMarshaloftheLostCard::BeforePump, Characteristic::Positive);
}

bool CMarshaloftheLostCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController() && BlbIsAttacking(GetController());
}

bool CMarshaloftheLostCard::BeforePump(CAbilityAction* pAction)
{
	int nX = TdmCountAllAttacking(this);
	if (nX > 0)
		PumpCreature(pAction->GetAssociatedCard(), nX, nX);
	return false;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CMonasteryMessengerCard::CMonasteryMessengerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Monastery Messenger"), CardType::Creature, CREATURE_TYPE2(Bird, Scout), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(3))
{
	// {2/U}{2/R}{2/W}
	TdmAddMonoHybridCreatureCosts(this, BLUE_MANA_TEXT, RED_MANA_TEXT, WHITE_MANA_TEXT);

	// Flying, vigilance
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, put up to one target noncreature, nonland card from your graveyard on top of your library.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMonasteryMessengerCard::BeforeTop, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(
		new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)),
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false))));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CMonasteryMessengerCard::BeforeTop(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CNarsetJeskaiWaymasterCard::CNarsetJeskaiWaymasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Narset, Jeskai Waymaster"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Monk), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(4))
{
	// At the beginning of your end step, you may discard your hand. If you do, draw cards equal to the number of spells you've
	// cast this turn.
	AddStepTrigger<CNarsetJeskaiWaymasterCard>(this, NodeId::EndStep, true, NULL, &CNarsetJeskaiWaymasterCard::BeforeDiscard);
}

bool CNarsetJeskaiWaymasterCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCountedCardContainer cards;
	for (int i = 0; i < pHand->GetSize(); ++i)
		cards.AddCard(pHand->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pController).ApplyTo(cards.GetAt(i));

	int nSpells = pController->GetTurnCastedSpellCount();
	if (nSpells > 0)
		DrawCards(GetGame(), pController, nSpells);
	return true;
}

//____________________________________________________________________________
//
CNerivHeartoftheStormCard::CNerivHeartoftheStormCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Neriv, Heart of the Storm"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Spirit, Dragon), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(5))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// If a creature you control that entered this turn would deal damage, it deals twice that much damage instead.
	// Not implemented: the engine has no replacement effects on damage.
}

//____________________________________________________________________________
//
CReigningVictorCard::CReigningVictorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reigning Victor"), CardType::Creature, CREATURE_TYPE2(Orc, Warrior), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// {2/R}{2/W}{2/B}
	TdmAddMonoHybridCreatureCosts(this, RED_MANA_TEXT, WHITE_MANA_TEXT, BLACK_MANA_TEXT);

	// Mobilize 1
	TdmAddMobilize(this, 1);

	// When this creature enters, target creature gets +1/+0 and gains indestructible until end of turn.
	AddEnterTargetTrigger(this, &CReigningVictorCard::BeforePump, false, Characteristic::Positive);
}

bool CReigningVictorCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(pCard, 1, 0);
		pCard->GetCardKeyword()->AddIndestructible(TRUE);
	}
	return false;
}

//____________________________________________________________________________
//
CReputableMerchantCard::CReputableMerchantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reputable Merchant"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
{
	// {2/W}{2/B}{2/G}
	TdmAddMonoHybridCreatureCosts(this, WHITE_MANA_TEXT, BLACK_MANA_TEXT, GREEN_MANA_TEXT);

	// When this creature enters or dies, put a +1/+1 counter on target creature you control.
	{
		CTargeting* pTargeting = AddEnterTargetTrigger(this, &CReputableMerchantCard::BeforeCounter, false, Characteristic::Positive);
		pTargeting->SetIncludeControllerCardsOnly();
	}
	{
		CTargeting* pTargeting = AddDiesTargetTrigger(this, &CReputableMerchantCard::BeforeCounter, Characteristic::Positive);
		pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		pTargeting->SetIncludeControllerCardsOnly();
	}
}

bool CReputableMerchantCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CSeverancePriestCard::CSeverancePriestCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Severance Priest"), CardType::Creature, CREATURE_TYPE2(Djinn, Cleric), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CSeverancePriestCard::OnCardSelected))
	, m_pExiled(NULL)
	, m_nExiledValue(0)
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When this creature enters, target opponent reveals their hand. You may choose a nonland card from it. If you do, exile that
	// card.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSeverancePriestCard::BeforeReveal, false, Characteristic::Negative);
	MkmSetTargetOpponent(pTargeting);

	// When this creature leaves the battlefield, the exiled card's owner creates an X/X white Spirit creature token, where X is
	// the mana value of the exiled card. (the token is the 0/0 Spirit (AQ) with base power and toughness X/X)
	AddLeaveTrigger(this, &CSeverancePriestCard::BeforeSpirit);
}

bool CSeverancePriestCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	std::vector<SelectionEntry> entries;
	CZone* pHand = pOpponent->GetZoneById(ZoneId::Hand);
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (pCard->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't exile a card");
		entries.push_back(entry);
	}
	m_CardSelection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return false;
}

void CSeverancePriestCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext == 0)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Hand)
			break;
		CMoveCardModifier(ZoneId::Hand, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
		{
			m_pExiled = pCard;
			m_nExiledValue = pCard->GetConvertedManaCost();
		}
		break;
	}
}

bool CSeverancePriestCard::BeforeSpirit(CAbilityAction* pAction)
{
	if (!m_pExiled)
		return true;
	CPlayer* pOwner = m_pExiled->GetOwner();
	int nX = m_nExiledValue;
	m_pExiled = NULL;
	if (!pOwner)
		return true;

	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Spirit (AQ)"), 55342, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pOwner);
	for (int i = 0; i < tokens.GetSize(); ++i)
		SetBasePowerToughness(tokens.GetAt(i), nX, nX, FALSE);
	return true;
}

//____________________________________________________________________________
//
CShikoParagonoftheWayCard::CShikoParagonoftheWayCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shiko, Paragon of the Way"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Spirit, Dragon), nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(5))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When Shiko enters, exile target nonland card with mana value 3 or less from your graveyard. Copy it, then you may cast the
	// copy without paying its mana cost.
	// Not implemented: the engine can't cast a copy of a card without paying its mana cost.
}

//____________________________________________________________________________
//
CSkirmishRhinoCard::CSkirmishRhinoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skirmish Rhino"), CardType::Creature, CREATURE_TYPE(Rhino), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(4))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, each opponent loses 2 life and you gain 2 life.
	AddEnterTrigger(this, &CSkirmishRhinoCard::BeforeDrain);
}

bool CSkirmishRhinoCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 2, TRUE);
	return true;
}

//____________________________________________________________________________
//
CSongcrafterMageCard::CSongcrafterMageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Songcrafter Mage"), CardType::Creature, CREATURE_TYPE2(Human, Bard), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, Power(3), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, target instant or sorcery card in your graveyard gains harmonize until end of turn. Its
	// harmonize cost is equal to its mana cost.
	// Not implemented: the engine can't give a spell to another card.
}

//____________________________________________________________________________
//
CSonicShriekerCard::CSonicShriekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sonic Shrieker"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, it deals 2 damage to any target and you gain 2 life. If a player is dealt damage this way, they
	// discard a card.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSonicShriekerCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludePlayers(TRUE);
}

bool CSonicShriekerCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	GainLife(this, pAction->GetController(), 2);
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		DiscardCards(GetGame(), pPlayer, 1);
	return false;
}

//____________________________________________________________________________
//
CStalwartSuccessorCard::CStalwartSuccessorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stalwart Successor"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(2))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever one or more counters are put on a creature you control, if it's the first time counters have been put on that
	// creature this turn, put a +1/+1 counter on that creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStalwartSuccessorCard::SetCounterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStalwartSuccessorCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CStalwartSuccessorCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (!pFromCard || n_value <= old || pFromCard->GetZoneId() != ZoneId::Battlefield ||
		!pFromCard->GetCardType().IsCreature() || pFromCard->GetController() != GetController())
		return false;

	int nTurn = GetGame()->GetGameTurnNumber();
	for (size_t i = 0; i < m_CounterTurns.size(); ++i)
	{
		if (m_CounterTurns[i].first != pFromCard)
			continue;
		if (m_CounterTurns[i].second == nTurn)
			return false;
		m_CounterTurns[i].second = nTurn;
		triggerContext.nValue1 = (DWORD)pFromCard;
		return true;
	}
	m_CounterTurns.push_back(std::make_pair(pFromCard, nTurn));
	triggerContext.nValue1 = (DWORD)pFromCard;
	return true;
}

bool CStalwartSuccessorCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return true;
}

//____________________________________________________________________________
//
CTemurBattlecrierCard::CTemurBattlecrierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Temur Battlecrier"), CardType::Creature, CREATURE_TYPE2(Orc, Ranger), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, Power(4), Life(3))
{
	// During your turn, spells you cast cost {1} less to cast for each creature you control with power 4 or greater.
	// Not implemented: the engine has no variable cost reduction for other spells.
}

//____________________________________________________________________________
//
CTemurTawnybackCard::CTemurTawnybackCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Temur Tawnyback"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, Power(4), Life(3))
{
	// {2/G}{2/U}{2/R}
	TdmAddMonoHybridCreatureCosts(this, GREEN_MANA_TEXT, BLUE_MANA_TEXT, RED_MANA_TEXT);

	// When this creature enters, draw a card, then discard a card.
	AddEnterTrigger(this, &CTemurTawnybackCard::BeforeLoot);
}

bool CTemurTawnybackCard::BeforeLoot(CAbilityAction* pAction)
{
	MkmLoot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTevalArbiterofVirtueCard::CTevalArbiterofVirtueCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Teval, Arbiter of Virtue"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Spirit, Dragon), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(6))
{
	// Flying, lifelink
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// Spells you cast have delve.
	// Not implemented: the engine can't give delve to other spells.

	// Whenever you cast a spell, you lose life equal to its mana value.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTevalArbiterofVirtueCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTevalArbiterofVirtueCard::BeforeLoseLife));
	AddAbility(cpAbility.GetPointer());
}

bool CTevalArbiterofVirtueCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (!pCard)
		return false;
	int nValue = pCard->GetConvertedManaCost();
	triggerContext.nValue1 = nValue;
	return nValue > 0;
}

bool CTevalArbiterofVirtueCard::BeforeLoseLife(CAbilityAction* pAction)
{
	int nLife = GetTriggerValue1(pAction);
	if (nLife > 0)
		LoseLife(this, pAction->GetController(), nLife);
	return true;
}

//____________________________________________________________________________
//
CUrenitheSongUnendingCard::CUrenitheSongUnendingCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ureni, the Song Unending"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Spirit, Dragon), nID,
		_T("5") GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, Power(10), Life(10))
{
	// Flying, protection from white and from black
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddProtection(CardKeyword::ProtectionFromWhite | CardKeyword::ProtectionFromBlack, FALSE);

	// When Ureni enters, it deals X damage divided as you choose among any number of target creatures and/or planeswalkers your
	// opponents control, where X is the number of lands you control. (all the damage to one target)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CUrenitheSongUnendingCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CUrenitheSongUnendingCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = CCardFilter::GetFilter(_T("lands"))->CountIncluded(
		pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		DealDamageToCreatureOrPlaneswalker(this, pCard, nX);
	return false;
}

//____________________________________________________________________________
//
CYathanRoadwatcherCard::CYathanRoadwatcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yathan Roadwatcher"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, if you cast it, mill four cards. When you do, return target creature card with mana value 3 or
	// less from your graveyard to the battlefield. (the creature card is chosen on resolution, after milling)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CYathanRoadwatcherCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CYathanRoadwatcherCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());
}

bool CYathanRoadwatcherCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CYathanRoadwatcherCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 4);

	CCardFilter filter(_T("a creature card with mana value 3 or less"), _T("creature cards with mana value 3 or less"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new ConvertedManaCostComparer<std::less_equal<int>>(3)));
	if (filter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &filter, ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CZurgoThundersDecreeCard::CZurgoThundersDecreeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zurgo, Thunder's Decree"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Orc, Warrior), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(4))
{
	// Mobilize 2
	TdmAddMobilize(this, 2);

	// During your end step, Warrior tokens you control have "This token can't be sacrificed."
	// Not implemented: the engine has no "can't be sacrificed" (the Mobilize tokens are sacrificed).
}

//____________________________________________________________________________
//
CBoulderbornDragonCard::CBoulderbornDragonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Boulderborn Dragon"), CardType::_ArtifactCreature, CREATURE_TYPE(Dragon), nID,
		_T("5"), Power(3), Life(3))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature attacks, surveil 1.
	AddSelfAttackTrigger(this, &CBoulderbornDragonCard::BeforeSurveil);
}

bool CBoulderbornDragonCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CEmbermouthSentinelCard::CEmbermouthSentinelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Embermouth Sentinel"), CardType::_ArtifactCreature, CREATURE_TYPE(Chimera), nID,
		_T("2"), Power(2), Life(1))
{
	// When this creature enters, you may search your library for a basic land card, reveal it, then shuffle and put that card on
	// top. If you control a Dragon, put that card onto the battlefield tapped instead.
	AddEnterTrigger(this, &CEmbermouthSentinelCard::BeforeSearch, true);
}

bool CEmbermouthSentinelCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCardFilter dragons(_T("a Dragon"), _T("Dragons"), new CreatureTypeComparer(CREATURE_TYPE(Dragon), false));
	if (dragons.CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
		SearchToBattlefield(GetGame(), pController, 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	else
		SearchToTop(GetGame(), pController, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

//____________________________________________________________________________
//
CJadeCastSentinelCard::CJadeCastSentinelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jade-Cast Sentinel"), CardType::_ArtifactCreature, CREATURE_TYPE2(Ape, Snake), nID,
		_T("4"), Power(1), Life(5))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {2}, {T}: Put target card from a graveyard on the bottom of its owner's library.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new TrueCardComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJadeCastSentinelCard::BeforeBottom));
	AddAbility(cpAbility.GetPointer());
}

bool CJadeCastSentinelCard::BeforeBottom(CAbilityAction* pAction)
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
CWatcheroftheWaysideCard::CWatcheroftheWaysideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Watcher of the Wayside"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("3"), Power(3), Life(2))
{
	// When this creature enters, target player mills two cards. You gain 2 life.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CWatcheroftheWaysideCard::BeforeMill, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
}

bool CWatcheroftheWaysideCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 2);
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
