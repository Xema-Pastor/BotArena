#include "stdafx.h"
#include "CardOutlawsOfThunderJunction.h"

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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CAbradedBluffsCard);
		DEFINE_CARD(CBristlingBackwoodsCard);
		DEFINE_CARD(CCreosoteHeathCard);
		DEFINE_CARD(CErodedCanyonCard);
		DEFINE_CARD(CFesteringGulchCard);
		DEFINE_CARD(CForlornFlatsCard);
		DEFINE_CARD(CJaggedBarrensCard);
		DEFINE_CARD(CLonelyArroyoCard);
		DEFINE_CARD(CLushOasisCard);
		DEFINE_CARD(CSouredSpringsCard);
		DEFINE_CARD(CAridArchwayCard);
		DEFINE_CARD(CBucolicRanchCard);
		DEFINE_CARD(CConduitPylonsCard);
		DEFINE_CARD(CMirageMesaCard);
		DEFINE_CARD(CSandstormVergeCard);
		DEFINE_CARD(CJaceReawakenedCard);
		DEFINE_CARD(COkotheRingleaderCard);
		DEFINE_CARD(CBanditsHaulCard);
		DEFINE_CARD(CBoomBoxCard);
		DEFINE_CARD(CGoldPanCard);
		DEFINE_CARD(CLavaspurBootsCard);
		DEFINE_CARD(CThunderLassoCard);
		DEFINE_CARD(CLuxuriousLocomotiveCard);
		DEFINE_CARD(CMobileHomesteadCard);
		DEFINE_CARD(CAnnieJoinsUpCard);
		DEFINE_CARD(CAtKnifepointCard);
		DEFINE_CARD(CBrimstoneRoundupCard);
		DEFINE_CARD(CDemonicRuckusCard);
		DEFINE_CARD(CEmergentHauntingCard);
		DEFINE_CARD(CFerocificationCard);
		DEFINE_CARD(CHighNoonCard);
		DEFINE_CARD(CIntimidationCampaignCard);
		DEFINE_CARD(CKellanJoinsUpCard);
		DEFINE_CARD(CLassoedbytheLawCard);
		DEFINE_CARD(CMysticalTetherCard);
		DEFINE_CARD(CRakdosJoinsUpCard);
		DEFINE_CARD(CRakishCrewCard);
		DEFINE_CARD(CReachfortheSkyCard);
		DEFINE_CARD(CStopColdCard);
		DEFINE_CARD(CTinybonesJoinsUpCard);
		DEFINE_CARD(CVraskaJoinsUpCard);
		DEFINE_CARD(CAnotherRoundCard);
		DEFINE_CARD(CBadlandsRevivalCard);
		DEFINE_CARD(CBindingNegotiationCard);
		DEFINE_CARD(CDanceoftheTumbleweedsCard);
		DEFINE_CARD(CEriettesLullabyCard);
		DEFINE_CARD(CFormaPosseCard);
		DEFINE_CARD(CFullSteamAheadCard);
		DEFINE_CARD(CHelltoPayCard);
		DEFINE_CARD(CHighwayRobberyCard);
		DEFINE_CARD(CInsatiableAvariceCard);
		DEFINE_CARD(CJailbreakSchemeCard);
		DEFINE_CARD(CLivelyDirgeCard);
		DEFINE_CARD(CMakeYourOwnLuckCard);
		DEFINE_CARD(CMaptheFrontierCard);
		DEFINE_CARD(CMournersSurpriseCard);
		DEFINE_CARD(COneLastJobCard);
		DEFINE_CARD(CPillagetheBogCard);
		DEFINE_CARD(CPitilessCarnageCard);
		DEFINE_CARD(CPlantheHeistCard);
		DEFINE_CARD(CRequisitionRaidCard);
		DEFINE_CARD(CRiseoftheVarmintsCard);
		DEFINE_CARD(CRushofDreadCard);
		DEFINE_CARD(CScorchingShotCard);
		DEFINE_CARD(CSeizetheSecretsCard);
		DEFINE_CARD(CShiftingGriftCard);
		DEFINE_CARD(CStepBetweenWorldsCard);
		DEFINE_CARD(CTakeforaRideCard);
		DEFINE_CARD(CThrowfromtheSaddleCard);
		DEFINE_CARD(CTumbleweedRisingCard);
		DEFINE_CARD(CBetrayalattheVaultCard);
		DEFINE_CARD(CBovineInterventionCard);
		DEFINE_CARD(CCaughtintheCrossfireCard);
		DEFINE_CARD(CConsumingAshesCard);
		DEFINE_CARD(CDesertsDueCard);
		DEFINE_CARD(CExplosiveDerailmentCard);
		DEFINE_CARD(CFailedFordingCard);
		DEFINE_CARD(CFinalShowdownCard);
		DEFINE_CARD(CGetawayGlamerCard);
		DEFINE_CARD(CGoldRushCard);
		DEFINE_CARD(CGreatTrainHeistCard);
		DEFINE_CARD(CMetamorphicBlastCard);
		DEFINE_CARD(CNeutralizetheGuardsCard);
		DEFINE_CARD(COutlawsFuryCard);
		DEFINE_CARD(CPhantomInterferenceCard);
		DEFINE_CARD(CQuickDrawCard);
		DEFINE_CARD(CRustlerRampageCard);
		DEFINE_CARD(CShoottheSheriffCard);
		DEFINE_CARD(CSlickSequenceCard);
		DEFINE_CARD(CSmugglersSurpriseCard);
		DEFINE_CARD(CSteerClearCard);
		DEFINE_CARD(CTaketheFallCard);
		DEFINE_CARD(CThisTownAintBigEnoughCard);
		DEFINE_CARD(CThreeStepsAheadCard);
		DEFINE_CARD(CThunderSalvoCard);
		DEFINE_CARD(CTrashtheTownCard);
		DEFINE_CARD(CTrickShotCard);
		DEFINE_CARD(CUnfortunateAccidentCard);
		DEFINE_CARD(CArmoredArmadilloCard);
		DEFINE_CARD(CBoundingFelidarCard);
		DEFINE_CARD(CBridledBighornCard);
		DEFINE_CARD(CClaimJumperCard);
		DEFINE_CARD(CDustAnimusCard);
		DEFINE_CARD(CFortuneLoyalSteedCard);
		DEFINE_CARD(CFrontierSeekerCard);
		DEFINE_CARD(CHolyCowCard);
		DEFINE_CARD(CInventiveWingsmithCard);
		DEFINE_CARD(CNurturingPixieCard);
		DEFINE_CARD(COmenportVigilanteCard);
		DEFINE_CARD(COutlawMedicCard);
		DEFINE_CARD(CPrairieDogCard);
		DEFINE_CARD(CProsperityTycoonCard);
		DEFINE_CARD(CShepherdoftheCloudsCard);
		DEFINE_CARD(CSheriffofSafePassageCard);
		DEFINE_CARD(CStagecoachSecurityCard);
		DEFINE_CARD(CSterlingKeykeeperCard);
		DEFINE_CARD(CSterlingSupplierCard);
		DEFINE_CARD(CTrainedArynxCard);
		DEFINE_CARD(CVengefulTownsfolkCard);
		DEFINE_CARD(CWantedGriffinCard);
		DEFINE_CARD(CAloeAlchemistCard);
		DEFINE_CARD(CAnkleBiterCard);
		DEFINE_CARD(CBeastbondOutcasterCard);
		DEFINE_CARD(CBristlepackSentryCard);
		DEFINE_CARD(CBristlyBillSpineSowerCard);
		DEFINE_CARD(CCactarantulaCard);
		DEFINE_CARD(CColossalRattlewurmCard);
		DEFINE_CARD(CDroverGrizzlyCard);
		DEFINE_CARD(CFreestriderCommandoCard);
		DEFINE_CARD(CFreestriderLookoutCard);
		DEFINE_CARD(CGiantBeaverCard);
		DEFINE_CARD(CGoldveinHydraCard);
		DEFINE_CARD(CHardbristleBanditCard);
		DEFINE_CARD(CIntrepidStablemasterCard);
		DEFINE_CARD(COrneryTumblewaggCard);
		DEFINE_CARD(COutcasterGreenbladeCard);
		DEFINE_CARD(COutcasterTrailblazerCard);
		DEFINE_CARD(CPatientNaturalistCard);
		DEFINE_CARD(CRailwayBrawlerCard);
		DEFINE_CARD(CRamblingPossumCard);
		DEFINE_CARD(CRaucousEntertainerCard);
		DEFINE_CARD(CSpinewoodsArmadilloCard);
		DEFINE_CARD(CSpinewoodsPaladinCard);
		DEFINE_CARD(CStubbornBurrowfiendCard);
		DEFINE_CARD(CVoraciousVarmintCard);
		DEFINE_CARD(CCunningCoyoteCard);
		DEFINE_CARD(CDeadeyeDuelistCard);
		DEFINE_CARD(CDiscerningPeddlerCard);
		DEFINE_CARD(CGilaCourserCard);
		DEFINE_CARD(CHellspurBruteCard);
		DEFINE_CARD(CHellspurPosseBossCard);
		DEFINE_CARD(CIrascibleWolverineCard);
		DEFINE_CARD(CIronFistPulverizerCard);
		DEFINE_CARD(CLonghornSharpshooterCard);
		DEFINE_CARD(CMagdatheHoardmasterCard);
		DEFINE_CARD(CMagebaneLizardCard);
		DEFINE_CARD(CMineRaiderCard);
		DEFINE_CARD(CPricklyPairCard);
		DEFINE_CARD(CQuilledChargerCard);
		DEFINE_CARD(CRecklessLackeyCard);
		DEFINE_CARD(CResilientRoadrunnerCard);
		DEFINE_CARD(CRodeoPyromancersCard);
		DEFINE_CARD(CScalestormSummonerCard);
		DEFINE_CARD(CSlickshotShowOffCard);
		DEFINE_CARD(CStingerbackTerrorCard);
		DEFINE_CARD(CAmbushGigapedeCard);
		DEFINE_CARD(CBlacksnagBuzzardCard);
		DEFINE_CARD(CBloodHustlerCard);
		DEFINE_CARD(CBoneyardDesecratorCard);
		DEFINE_CARD(CCausticBroncoCard);
		DEFINE_CARD(CDesperateBloodseekerCard);
		DEFINE_CARD(CForsakenMinerCard);
		DEFINE_CARD(CGisatheHellraiserCard);
		DEFINE_CARD(CHollowMarauderCard);
		DEFINE_CARD(CNezumiLinkbreakerCard);
		DEFINE_CARD(COverzealousMuscleCard);
		DEFINE_CARD(CRattlebackApothecaryCard);
		DEFINE_CARD(CRavenofFellOmensCard);
		DEFINE_CARD(CRictusRobberCard);
		DEFINE_CARD(CRooftopAssassinCard);
		DEFINE_CARD(CServantoftheStingerCard);
		DEFINE_CARD(CTreasureDredgerCard);
		DEFINE_CARD(CUnscrupulousContractorCard);
		DEFINE_CARD(CVadmirNewBloodCard);
		DEFINE_CARD(CVaultPlundererCard);
		DEFINE_CARD(CCanyonCrabCard);
		DEFINE_CARD(CDaringThunderThiefCard);
		DEFINE_CARD(CDeepmuckDesperadoCard);
		DEFINE_CARD(CDjinnofFoolsFallCard);
		DEFINE_CARD(CDuelistoftheMindCard);
		DEFINE_CARD(CGeralftheFleshwrightCard);
		DEFINE_CARD(CGeyserDrakeCard);
		DEFINE_CARD(CHarrierStrixCard);
		DEFINE_CARD(CLoanSharkCard);
		DEFINE_CARD(CMaraudingSphinxCard);
		DEFINE_CARD(CNimbleBrigandCard);
		DEFINE_CARD(COutlawStitcherCard);
		DEFINE_CARD(CPeerlessRopemasterCard);
		DEFINE_CARD(CRazzleDazzlerCard);
		DEFINE_CARD(CShackleSlingerCard);
		DEFINE_CARD(CSlickshotVaultBusterCard);
		DEFINE_CARD(CSpringSplasherCard);
		DEFINE_CARD(CStoicSphinxCard);
		DEFINE_CARD(CAkultheUnrepentantCard);
		DEFINE_CARD(CAnnieFlashtheVeteranCard);
		DEFINE_CARD(CBaronBertramGraywaterCard);
		DEFINE_CARD(CBonnyPallClearcutterCard);
		DEFINE_CARD(CBruseTarlRovingRancherCard);
		DEFINE_CARD(CCactusfolkSureshotCard);
		DEFINE_CARD(CCongregationGryffCard);
		DEFINE_CARD(CDocAurlockGrizzledGeniusCard);
		DEFINE_CARD(CHonestRutsteinCard);
		DEFINE_CARD(CJemLightfooteSkyExplorerCard);
		DEFINE_CARD(CJolenePlunderingPugilistCard);
		DEFINE_CARD(CKambalProfiteeringMayorCard);
		DEFINE_CARD(CKraumViolentCacophonyCard);
		DEFINE_CARD(CLazavFamiliarStrangerCard);
		DEFINE_CARD(CMalcolmtheEyesCard);
		DEFINE_CARD(CMarchesaDealerofDeathCard);
		DEFINE_CARD(CMiriamHerdWhispererCard);
		DEFINE_CARD(CRakdostheMuscleCard);
		DEFINE_CARD(CRuthlessLawbringerCard);
		DEFINE_CARD(CSatorutheInfiltratorCard);
		DEFINE_CARD(CSelvalaEagerTrailblazerCard);
		DEFINE_CARD(CSeraphicSteedCard);
		DEFINE_CARD(CTheGitrogRavenousRideCard);
		DEFINE_CARD(CVialSmasherGleefulGrenadierCard);
		DEFINE_CARD(CWrangleroftheDamnedCard);
		DEFINE_CARD(CWylieDukeAtiinHeroCard);
		DEFINE_CARD(COasisGardenerCard);
		DEFINE_CARD(CRedrockSentinelCard);
		DEFINE_CARD(CSilverDeputyCard);
		DEFINE_CARD(CSterlingHoundCard);
		DEFINE_CARD(CTombTrawlerCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
CAbradedBluffsCard::CAbradedBluffsCard(CGame* pGame, UINT nID)
	: COtjDesertDualBase(pGame, _T("Abraded Bluffs"), nID, RED_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CBristlingBackwoodsCard::CBristlingBackwoodsCard(CGame* pGame, UINT nID)
	: COtjDesertDualBase(pGame, _T("Bristling Backwoods"), nID, RED_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CCreosoteHeathCard::CCreosoteHeathCard(CGame* pGame, UINT nID)
	: COtjDesertDualBase(pGame, _T("Creosote Heath"), nID, GREEN_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CErodedCanyonCard::CErodedCanyonCard(CGame* pGame, UINT nID)
	: COtjDesertDualBase(pGame, _T("Eroded Canyon"), nID, BLUE_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CFesteringGulchCard::CFesteringGulchCard(CGame* pGame, UINT nID)
	: COtjDesertDualBase(pGame, _T("Festering Gulch"), nID, BLACK_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CForlornFlatsCard::CForlornFlatsCard(CGame* pGame, UINT nID)
	: COtjDesertDualBase(pGame, _T("Forlorn Flats"), nID, WHITE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CJaggedBarrensCard::CJaggedBarrensCard(CGame* pGame, UINT nID)
	: COtjDesertDualBase(pGame, _T("Jagged Barrens"), nID, BLACK_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CLonelyArroyoCard::CLonelyArroyoCard(CGame* pGame, UINT nID)
	: COtjDesertDualBase(pGame, _T("Lonely Arroyo"), nID, WHITE_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CLushOasisCard::CLushOasisCard(CGame* pGame, UINT nID)
	: COtjDesertDualBase(pGame, _T("Lush Oasis"), nID, GREEN_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CSouredSpringsCard::CSouredSpringsCard(CGame* pGame, UINT nID)
	: COtjDesertDualBase(pGame, _T("Soured Springs"), nID, BLUE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CAridArchwayCard::CAridArchwayCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Arid Archway"), nID, CardType::_DesertLand)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAridArchwayCard::OnSelected))
{
	// This land enters tapped.
	SetIntoPlayTapped();

	// When this land enters, return a land you control to its owner's hand. If another Desert was returned this way, surveil 1.
	AddEnterTrigger(this, &CAridArchwayCard::BeforeReturn);

	// {T}: Add {C}{C}.
	AddTapManaAbility(this, _T("2"));
}

bool CAridArchwayCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s to its owner's hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CAridArchwayCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;

		BOOL bAnotherDesert = pCard != this && CardTypeComparer(CardType::Desert, false)(pCard);
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (bAnotherDesert && pCard->GetZoneId() == ZoneId::Hand)
			CSurveilModifier(GetGame(), 1, this).ApplyTo(pSelectionPlayer);
	}
}

//____________________________________________________________________________
//
CBucolicRanchCard::CBucolicRanchCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Bucolic Ranch"), nID, CardType::_DesertLand)
	, m_MountFilter(_T("a Mount card"), _T("Mount cards"), new CreatureTypeComparer(CREATURE_TYPE(Mount), false))
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {T}: Add one mana of any color. Spend this mana only to cast a Mount spell.
	// Not implemented: the engine has no restricted mana (an unrestricted version would make it a land of every color; as Plaza
	// of Heroes)

	// {3}, {T}: Look at the top card of your library. If it's a Mount card, you may reveal it and put it into your hand. If you
	// don't put it into your hand, you may put it on the bottom of your library.
	// (partial: a Mount card that isn't put into the hand goes to the bottom)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Look at the top card of your library (a Mount card into your hand). Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBucolicRanchCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool CBucolicRanchCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if (m_MountFilter.IsCardIncluded(pTop))
		LookTopToHandRestBottom(GetGame(), pController, 1, 0, 1, &m_MountFilter);
	else
		LookTopToTopRestBottom(GetGame(), pController, 1, 0, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CConduitPylonsCard::CConduitPylonsCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Conduit Pylons"), nID, CardType::_DesertLand)
{
	// When this land enters, surveil 1.
	AddEnterTrigger(this, &CConduitPylonsCard::BeforeSurveil);

	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {1}, {T}: Add one mana of any color. (as Shimmering Grotto)
	LPCTSTR manas[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, manas[i]));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddManaCost(_T("1"));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CConduitPylonsCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMirageMesaCard::CMirageMesaCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Mirage Mesa"), nID, CardType::_DesertLand)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMirageMesaCard::OnSelected))
	, m_nColor(-1)
{
	// This land enters tapped. As it enters, choose a color. (the color is chosen by a trigger as it enters, as Uncharted Haven)
	SetIntoPlayTapped();
	AddEnterTrigger(this, &CMirageMesaCard::BeforeChoose);

	// {T}: Add one mana of the chosen color.
	LPCTSTR manas[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	BOOL (CMirageMesaCard::*conditions[])(BOOL) = { &CMirageMesaCard::IsWhite, &CMirageMesaCard::IsBlue,
		&CMirageMesaCard::IsBlack, &CMirageMesaCard::IsRed, &CMirageMesaCard::IsGreen };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, manas[i]));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), conditions[i]);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMirageMesaCard::BeforeChoose(CAbilityAction* pAction)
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

void CMirageMesaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_nColor = (int)it->dwContext;
}

//____________________________________________________________________________
//
CSandstormVergeCard::CSandstormVergeCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Sandstorm Verge"), nID, CardType::_DesertLand)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {3}, {T}: Target creature can't block this turn. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3"), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Target creature can't block this turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSandstormVergeCard::BeforeCantBlock));
	AddAbility(cpAbility.GetPointer());
}

bool CSandstormVergeCard::BeforeCantBlock(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddCantBlock(TRUE);
	return false;
}

//____________________________________________________________________________
//
CJaceReawakenedCard::CJaceReawakenedCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Jace Reawakened"), nID,
		BLUE_MANA_TEXT BLUE_MANA_TEXT,
		PlaneswalkerType::Jace, 3)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CJaceReawakenedCard::OnPlotSelected))
{
	// You can't cast Jace Reawakened during your first, second, or third turns of the game. (as Serra Avenger in M13)
	AddPlayableIf(this, GetSpells().GetAt(0), &CJaceReawakenedCard::CanCast);

	// +1: Draw a card, then discard a card.
	AddLoyaltyAbility(this, +1, _T("+1: Draw a card, then discard a card."), &CJaceReawakenedCard::BeforeLoot);

	// +1: You may exile a nonland card with mana value 3 or less from your hand. If you do, it becomes plotted.
	// Partial: only cards with plot (the engine can't give plot to other cards; CPlotSupport::MakePlotted)
	AddLoyaltyAbility(this, +1, _T("+1: You may exile a nonland card with plot and mana value 3 or less from your hand. It becomes plotted."),
		&CJaceReawakenedCard::BeforePlot);

	// -6: Until end of turn, whenever you cast a spell, copy it. You may choose new targets for the copy.
	// Not implemented: Jace usually dies activating it, and the engine can't create a delayed "whenever you cast" trigger.
}

BOOL CJaceReawakenedCard::CanCast(BOOL bIncludeTricks)
{
	CPlayer* pController = GetController();
	if (pController && GetGame()->GetActivePlayer() == pController && pController->GetPlayerTurnNumber() < 4)
		return FALSE;
	return TRUE;
}

bool CJaceReawakenedCard::BeforeLoot(CAbilityAction* pAction)
{
	MkmLoot(GetGame(), pAction->GetController());
	return true;
}

bool CJaceReawakenedCard::BeforePlot(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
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
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CJaceReawakenedCard::OnPlotSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		CPlotSupport* pPlot = CPlotSupport::Find(pCard);
		if (pPlot && pCard->GetZoneId() == ZoneId::Hand)
			pPlot->MakePlotted(pSelectionPlayer);
	}
}

//____________________________________________________________________________
//
COkotheRingleaderCard::COkotheRingleaderCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Oko, the Ringleader"), nID,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT,
		PlaneswalkerType::Oko, 3)
{
	// At the beginning of combat on your turn, Oko becomes a copy of up to one target creature you control until end of turn,
	// except he has hexproof.
	// Not implemented: the engine can't turn a permanent into a copy of another one.

	// +1: Draw two cards. If you've committed a crime this turn, discard a card. Otherwise, discard two cards.
	AddLoyaltyAbility(this, +1, _T("+1: Draw two cards. Then discard a card if you've committed a crime this turn, otherwise two."),
		&COkotheRingleaderCard::BeforeDraw);

	// -1: Create a 3/3 green Elk creature token.
	AddLoyaltyAbility(this, -1, _T("-1: Create a 3/3 green Elk creature token."), &COkotheRingleaderCard::BeforeElk);

	// -5: For each other nonland permanent you control, create a token that's a copy of that permanent.
	AddLoyaltyAbility(this, -5, _T("-5: For each other nonland permanent you control, create a token that's a copy of it."),
		&COkotheRingleaderCard::BeforeCopies);
}

bool COkotheRingleaderCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	DiscardCards(GetGame(), pController, CCrimeSupport::HasCommittedCrimeThisTurn(pController) ? 1 : 2);
	return true;
}

bool COkotheRingleaderCard::BeforeElk(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ELK_A_TOKEN_NAME, ELK_A_TOKEN_ID, 1);
	return true;
}

bool COkotheRingleaderCard::BeforeCopies(CAbilityAction* pAction)
{
	// The permanents are chosen before creating the copies (the new tokens aren't copied)
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<CCard*> permanents;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard != this && !pCard->GetCardType().IsLand())
			permanents.push_back(pCard);
	}
	for (size_t i = 0; i < permanents.size(); ++i)
		if (permanents[i]->GetZoneId() == ZoneId::Battlefield)
			CCardCopyModifier(GetGame(), this).ApplyTo(permanents[i]);
	return true;
}

//____________________________________________________________________________
//
#define MERCENARY_A_TOKEN_NAME					_T("Mercenary (A)")
#define MERCENARY_A_TOKEN_ID					55304
#define LUXURIOUS_LOCOMOTIVE_VEHICLE_NAME		_T("Luxurious Locomotive (Vehicle)")
#define LUXURIOUS_LOCOMOTIVE_VEHICLE_ID			64239
#define MOBILE_HOMESTEAD_VEHICLE_NAME			_T("Mobile Homestead (Vehicle)")
#define MOBILE_HOMESTEAD_VEHICLE_ID				64240
#define SPIRIT_HAUNTING_TOKEN_NAME				_T("Spirit (Haunting)")
#define SPIRIT_HAUNTING_TOKEN_ID				64241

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

// The attack trigger of a Vehicle card (as Mysterious Limousine in The Lost Caverns of Ixalan)
typedef
	TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
					   CWhenAttackedBlocked::PlayerEventCallback,
					   &CWhenAttackedBlocked::SetAttackingEventCallback > OtjAttackAbility;

typedef
	TTriggeredTargetAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							 CWhenAttackedBlocked::PlayerEventCallback,
							 &CWhenAttackedBlocked::SetAttackingEventCallback > OtjAttackTargetAbility;

//____________________________________________________________________________
//
CBanditsHaulCard::CBanditsHaulCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bandit's Haul"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_nCrimeTurn(-1)
{
	// Whenever you commit a crime, put a loot counter on this artifact. This ability triggers only once each turn.
	OtjAddCrimeTrigger(this, &CBanditsHaulCard::BeforeLootCounter);

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// {2}, {T}, Remove two loot counters from this artifact: Draw a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(_T("Loot")), -2);
	cpAbility->SetAbilityText(_T("Draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBanditsHaulCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CBanditsHaulCard::BeforeLootCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn))
		CCardCounterModifier(_T("Loot"), +1).ApplyTo(this);
	return true;
}

bool CBanditsHaulCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBoomBoxCard::CBoomBoxCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Boom Box"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBoomBoxCard::OnSelected))
{
	// {6}, {T}, Sacrifice this artifact: Destroy up to one target artifact, up to one target creature, and up to one target land.
	// Partial: the permanents are chosen as the ability resolves (they aren't targets).
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("6")));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Destroy up to one artifact, up to one creature and up to one land. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBoomBoxCard::BeforeDestroy));
	AddAbility(cpAbility.GetPointer());
}

bool CBoomBoxCard::BeforeDestroy(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (!pCard->GetCardType().IsArtifact() && !pCard->GetCardType().IsCreature() && !pCard->GetCardType().IsLand())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Destroy %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 3, this, pAction->GetController());
	return true;
}

void CBoomBoxCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	// At most one artifact, one creature and one land (a permanent of two types uses the first free one)
	BOOL bArtifact = FALSE, bCreature = FALSE, bLand = FALSE;
	std::vector<CCard*> destroyed;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (!bArtifact && pCard->GetCardType().IsArtifact())
			bArtifact = TRUE;
		else if (!bCreature && pCard->GetCardType().IsCreature())
			bCreature = TRUE;
		else if (!bLand && pCard->GetCardType().IsLand())
			bLand = TRUE;
		else
			continue;
		destroyed.push_back(pCard);
	}
	for (size_t i = 0; i < destroyed.size(); ++i)
		DestroyPermanent(destroyed[i], pSelectionPlayer);
}

//____________________________________________________________________________
//
CGoldPanCard::CGoldPanCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Gold Pan"), CardType::Artifact | CardType::Equipment, nID,
		_T("2"), AbilityType::Artifact)
{
	// When this Equipment enters, create a Treasure token.
	AddEnterTrigger(this, &CGoldPanCard::BeforeTreasure);

	// Equipped creature gets +1/+1. Equip {1}
	AddSimpleEquip(this, _T("1"), +1, +1, CreatureKeyword::Null);
}

bool CGoldPanCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLavaspurBootsCard::CLavaspurBootsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Lavaspur Boots"), CardType::Artifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
{
	// Equipped creature gets +1/+0 and has haste and ward {1}. Equip {1}
	// Partial: the equipped creature doesn't have ward (ward can't be given to other cards, as Leather Armor).
	AddSimpleEquip(this, _T("1"), +1, 0, CreatureKeyword::Haste);
}

//____________________________________________________________________________
//
CThunderLassoCard::CThunderLassoCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Thunder Lasso"), CardType::Artifact | CardType::Equipment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// When this Equipment enters, attach it to target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CThunderLassoCard::BeforeAttach, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Equipped creature gets +1/+1. Equip {2}
	AddSimpleEquip(this, _T("2"), +1, +1, CreatureKeyword::Null);

	// Whenever equipped creature attacks, tap target creature defending player controls.
	counted_ptr<OtjAttackTargetAbility> cpAbility(::CreateObject<OtjAttackTargetAbility>(this));
	cpAbility->SetOptionalType(OtjAttackTargetAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(OtjAttackTargetAbility::ContextFunction(this, &CThunderLassoCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThunderLassoCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CThunderLassoCard::BeforeAttach(CAbilityAction* pAction)
{
	AttachEquipment(this, pAction->GetAssociatedCard());
	return false;
}

bool CThunderLassoCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return pCreature && pCreature == LciGetEquippedCreature(const_cast<CThunderLassoCard*>(this));
}

bool CThunderLassoCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(true).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CLuxuriousLocomotiveCard::CLuxuriousLocomotiveCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Luxurious Locomotive"), CardType::Artifact, nID,
		_T("5"), AbilityType::Artifact)
	, m_Crew(this)
	, m_nCrewTurn(-1)
	, m_nCrewedCount(0)
{
	// Whenever this Vehicle attacks, create a Treasure token for each creature that crewed it this turn.
	counted_ptr<OtjAttackAbility> cpAbility(::CreateObject<OtjAttackAbility>(this));
	cpAbility->SetOptionalType(OtjAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(OtjAttackAbility::ContextFunction(this, &CLuxuriousLocomotiveCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLuxuriousLocomotiveCard::BeforeTreasures));
	AddAbility(cpAbility.GetPointer());

	// Crew 1. Activate only once each turn. (its resolution also counts the creatures that crewed it, as Subterranean Schooner)
	CAbility* pCrew = m_Crew.AddCrewAbility(1, LUXURIOUS_LOCOMOTIVE_VEHICLE_NAME, LUXURIOUS_LOCOMOTIVE_VEHICLE_ID);
	pCrew->SetMaxTurnUsageCount(1);
	pCrew->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLuxuriousLocomotiveCard::OnCrewed));
}

bool CLuxuriousLocomotiveCard::OnCrewed(CAbilityAction* pAction)
{
	if (m_nCrewTurn != GetGame()->GetGameTurnNumber())
	{
		m_nCrewTurn = GetGame()->GetGameTurnNumber();
		m_nCrewedCount = 0;
	}

	const CCountedCardContainer* pCards = pAction->GetCostConfigEntry().find<CCrewCostEntry>()->GetCards();
	if (pCards)
		m_nCrewedCount += pCards->GetSize();

	// (what CCrewSupport::OnCrewResolving does)
	m_Crew.Animate(pAction->GetController());
	return true;
}

bool CLuxuriousLocomotiveCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return LciIsVehicleAttacking(this, pCreature);
}

bool CLuxuriousLocomotiveCard::BeforeTreasures(CAbilityAction* pAction)
{
	int nCount = (m_nCrewTurn == GetGame()->GetGameTurnNumber()) ? m_nCrewedCount : 0;
	if (nCount > 0)
		CreateTreasure(GetGame(), pAction->GetController(), nCount);
	return true;
}

//____________________________________________________________________________
//
CMobileHomesteadCard::CMobileHomesteadCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mobile Homestead"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
	, m_Crew(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMobileHomesteadCard::OnSelected))
{
	// This Vehicle has haste as long as you control a Mount.
	// Not implemented: the crewed creature can't get a conditional keyword.

	// Whenever this Vehicle attacks, look at the top card of your library. If it's a land card, you may put it onto the battlefield
	// tapped.
	counted_ptr<OtjAttackAbility> cpAbility(::CreateObject<OtjAttackAbility>(this));
	cpAbility->SetOptionalType(OtjAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(OtjAttackAbility::ContextFunction(this, &CMobileHomesteadCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMobileHomesteadCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());

	// Crew 2
	m_Crew.AddCrewAbility(2, MOBILE_HOMESTEAD_VEHICLE_NAME, MOBILE_HOMESTEAD_VEHICLE_ID);
}

bool CMobileHomesteadCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return LciIsVehicleAttacking(this, pCreature);
}

bool CMobileHomesteadCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if (!pTop->GetCardType().IsLand())
		return true;

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = (DWORD)pTop;
	entry.cpAssociatedCard = pTop;
	entry.strText.Format(_T("Put %s onto the battlefield tapped"), pTop->GetCardName(TRUE));
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CMobileHomesteadCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Library)
			continue;
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer);
		pModifier.SetTapped(TRUE);
		pModifier.ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CAnnieJoinsUpCard::CAnnieJoinsUpCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Annie Joins Up"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When Annie Joins Up enters, it deals 5 damage to target creature or planeswalker an opponent controls.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CAnnieJoinsUpCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludeNonControllerCardsOnly();

	// If a triggered ability of a legendary creature you control triggers, that ability triggers an additional time.
	// Not implemented: the engine can't make an ability trigger an additional time.
}

bool CAnnieJoinsUpCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreatureOrPlaneswalker(this, pCard, 5);
	return false;
}

//____________________________________________________________________________
//
CAtKnifepointCard::CAtKnifepointCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("At Knifepoint"), CardType::GlobalEnchantment, nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_DuringYourTurn(this)
	, m_nCrimeTurn(-1)
{
	// During your turn, outlaws you control have first strike. (as Nahiri, Storm of Stone)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new OutlawComparer(),
			Power(+0), Life(+0), CreatureKeyword::FirstStrike));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
	m_DuringYourTurn.Add(cpAbility.GetPointer());
	m_DuringYourTurn.AddTurnTriggers();

	// Whenever you commit a crime, create a 1/1 red Mercenary creature token with "{T}: Target creature you control gets +1/+0 until
	// end of turn. Activate only as a sorcery." This ability triggers only once each turn.
	OtjAddCrimeTrigger(this, &CAtKnifepointCard::BeforeMercenary);
}

bool CAtKnifepointCard::BeforeMercenary(CAbilityAction* pAction)
{
	if (OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn))
		OtjCreateMercenaries(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBrimstoneRoundupCard::CBrimstoneRoundupCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Brimstone Roundup"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Plot(this)
{
	// Whenever you cast your second spell each turn, create a 1/1 red Mercenary creature token with "{T}: Target creature you
	// control gets +1/+0 until end of turn. Activate only as a sorcery." (as Clarion Spirit)
	AddSecondSpellTrigger(this, &CBrimstoneRoundupCard::SetSecondSpellContext, &CBrimstoneRoundupCard::BeforeMercenary);

	// Plot {2}{R}
	m_Plot.AddPlot(_T("2") RED_MANA_TEXT);
}

bool CBrimstoneRoundupCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CBrimstoneRoundupCard::BeforeMercenary(CAbilityAction* pAction)
{
	OtjCreateMercenaries(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CDemonicRuckusCard::CDemonicRuckusCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Demonic Ruckus"), nID,
		_T("1") RED_MANA_TEXT,
		Power(+1), Life(+1), CreatureKeyword::CantBeBlockedBy1 | CreatureKeyword::Trample)
{
	// Enchant creature. Enchanted creature gets +1/+1 and has menace and trample.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// When this Aura is put into a graveyard from the battlefield, draw a card.
	OtjAddGraveyardDrawTrigger(this);

	// Plot {R}
	// Not implemented: the plotted spell of an Aura would need its own targeting (CPlotSupport copies only plain spells).
}

//____________________________________________________________________________
//
CEmergentHauntingCard::CEmergentHauntingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Emergent Haunting"), CardType::GlobalEnchantment, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of your end step, if you haven't cast a spell from your hand this turn and this enchantment isn't a creature,
	// it becomes a 3/3 Spirit creature with flying in addition to its other types.
	// Partial: "if you haven't cast a spell this turn" (the engine doesn't keep where the spells were cast from).
	AddStepTrigger(this, NodeId::EndStep, false, &CEmergentHauntingCard::SetEndContext, &CEmergentHauntingCard::BeforeAnimate);

	// {2}{U}: Surveil 1.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Surveil 1. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEmergentHauntingCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CEmergentHauntingCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController() && GetController()->GetTurnCastedSpellCount() == 0 &&
		!GetCardType().IsCreature() && !GetIsAlsoA();
}

bool CEmergentHauntingCard::BeforeAnimate(CAbilityAction* pAction)
{
	// It becomes the creature permanently (the IsAlsoA token, without a scheduled removal)
	if (GetZoneId() == ZoneId::Battlefield && !GetCardType().IsCreature() && !GetIsAlsoA())
		CCardIsAlsoAModifier(SPIRIT_HAUNTING_TOKEN_NAME, SPIRIT_HAUNTING_TOKEN_ID, pAction->GetController()).ApplyTo(this);
	return true;
}

bool CEmergentHauntingCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFerocificationCard::CFerocificationCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ferocification"), CardType::GlobalEnchantment, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CFerocificationCard::OnSelected))
{
	// At the beginning of combat on your turn, choose one -
	// * Target creature you control gets +2/+0 until end of turn.
	// * Target creature you control gains menace and haste until end of turn.
	// (the target is chosen when it triggers and the mode as it resolves)
	CTargeting* pTargeting = AddStepTargetTrigger<CFerocificationCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CFerocificationCard::BeforeChoose, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CFerocificationCard::BeforeChoose(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText.Format(_T("%s gets +2/+0 until end of turn"), pCard->GetCardName(TRUE));
	entries.push_back(entry);
	entry.dwContext = 1;
	entry.strText.Format(_T("%s gains menace and haste until end of turn"), pCard->GetCardName(TRUE));
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pCard);
	return false;
}

void CFerocificationCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 0)
			PumpCreature(pCard, +2, 0);
		else
			PumpCreature(pCard, 0, 0, CreatureKeyword::CantBeBlockedBy1 | CreatureKeyword::Haste);
	}
}

//____________________________________________________________________________
//
CHighNoonCard::CHighNoonCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("High Noon"), CardType::GlobalEnchantment, nID)
{
	// Each player can't cast more than one spell each turn. (as Arcane Laboratory)
	counted_ptr<CPlayerEffectEnchantment> cpEnchantment(
		::CreateObject<CPlayerEffectEnchantment>(this,
			_T("1") WHITE_MANA_TEXT,
			PlayerEffectType::SpellCastLimit, 1, TRUE));
	AddSpell(cpEnchantment.GetPointer());

	// {4}{R}, Sacrifice this enchantment: It deals 5 damage to any target.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("4") RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("It deals 5 damage to any target. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHighNoonCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CHighNoonCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 5);
	return false;
}

//____________________________________________________________________________
//
CIntimidationCampaignCard::CIntimidationCampaignCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Intimidation Campaign"), CardType::GlobalEnchantment, nID,
		_T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, each opponent loses 1 life, you gain 1 life, and you draw a card.
	AddEnterTrigger(this, &CIntimidationCampaignCard::BeforeDrain);

	// Whenever you commit a crime, you may return this enchantment to its owner's hand.
	OtjAddCrimeTrigger(this, &CIntimidationCampaignCard::BeforeReturn, true);
}

bool CIntimidationCampaignCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	EachOpponentLosesLife(this, pController, 1);
	GainLife(this, pController, 1);
	DrawCards(GetGame(), pController, 1);
	return true;
}

bool CIntimidationCampaignCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CKellanJoinsUpCard::CKellanJoinsUpCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Kellan Joins Up"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKellanJoinsUpCard::OnPlotSelected))
{
	// When Kellan Joins Up enters, you may exile a nonland card with mana value 3 or less from your hand. If you do, it becomes
	// plotted. (partial: only cards with plot, see CPlotSupport::MakePlotted)
	AddEnterTrigger(this, &CKellanJoinsUpCard::BeforePlot);

	// Whenever a legendary creature you control enters, put a +1/+1 counter on each creature you control.
	WoeAddYourCardEntersTrigger(this,
		new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Legendary, false)),
		&CKellanJoinsUpCard::BeforeCounters);
}

bool CKellanJoinsUpCard::BeforePlot(CAbilityAction* pAction)
{
	OtjRequestPlotFromHand(m_Selection, this, pAction->GetController());
	return true;
}

void CKellanJoinsUpCard::OnPlotSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	OtjPlotSelected(selection, pSelectionPlayer);
}

bool CKellanJoinsUpCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		AddPlusCounter(creatures.GetAt(i), 1);
	return true;
}

//____________________________________________________________________________
//
CLassoedbytheLawCard::CLassoedbytheLawCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Lassoed by the Law"), CardType::GlobalEnchantment, nID,
		_T("3") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, exile target nonland permanent an opponent controls until this enchantment leaves the
	// battlefield. (as Thopter Arrest in Aether Revolt)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CLassoedbytheLawCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CLassoedbytheLawCard::BeforeReturn);

	// When this enchantment enters, create a 1/1 red Mercenary creature token with "{T}: Target creature you control gets +1/+0
	// until end of turn. Activate only as a sorcery."
	AddEnterTrigger(this, &CLassoedbytheLawCard::BeforeMercenary);
}

bool CLassoedbytheLawCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CLassoedbytheLawCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

bool CLassoedbytheLawCard::BeforeMercenary(CAbilityAction* pAction)
{
	OtjCreateMercenaries(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMysticalTetherCard::CMysticalTetherCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mystical Tether"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// You may cast this spell as though it had flash if you pay {2} more to cast it. (a second spell at instant speed)
	counted_ptr<CSpell> cpFlash(
		::CreateObject<CSpell>(this, AbilityType::Instant, _T("4") WHITE_MANA_TEXT, TRUE));
	cpFlash->SetMainSpell(FALSE);
	cpFlash->SetAbilityText(_T("Casts as though it had flash, paying {2} more"));
	AddSpell(cpFlash.GetPointer());

	// When this enchantment enters, exile target artifact or creature an opponent controls until this enchantment leaves the
	// battlefield. (as Thopter Arrest in Aether Revolt)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMysticalTetherCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CMysticalTetherCard::BeforeReturn);
}

bool CMysticalTetherCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CMysticalTetherCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRakdosJoinsUpCard::CRakdosJoinsUpCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Rakdos Joins Up"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		_T("3") BLACK_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_nDiedPower(0)
{
	// When Rakdos Joins Up enters, return target creature card from your graveyard to the battlefield with two additional +1/+1
	// counters on it.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRakdosJoinsUpCard::BeforeReturn, false, Characteristic::Positive);
	SetGraveyardCreatureTarget(pTargeting);

	// Whenever a legendary creature you control dies, Rakdos Joins Up deals damage equal to that creature's power to target
	// opponent. (the power is kept by the context)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRakdosJoinsUpCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRakdosJoinsUpCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CRakdosJoinsUpCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	LciReturnFromGraveyard(pCard, pAction->GetController(), FALSE);
	if (pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 2);
	return false;
}

bool CRakdosJoinsUpCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || !pCard->GetCardType().IsLegendary())
		return false;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	m_nDiedPower = pCreature ? pCreature->GetPower() : 0;
	return true;
}

bool CRakdosJoinsUpCard::BeforeDamage(CAbilityAction* pAction)
{
	if (m_nDiedPower > 0)
		DealDamageToTarget(this, pAction, m_nDiedPower);
	return false;
}

//____________________________________________________________________________
//
CRakishCrewCard::CRakishCrewCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Rakish Crew"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, create a 1/1 red Mercenary creature token with "{T}: Target creature you control gets +1/+0
	// until end of turn. Activate only as a sorcery."
	AddEnterTrigger(this, &CRakishCrewCard::BeforeMercenary);

	// Whenever an outlaw you control dies, each opponent loses 1 life and you gain 1 life.
	AddAnotherCreatureDiesTrigger(this, &CRakishCrewCard::SetOutlawDiesContext, &CRakishCrewCard::BeforeDrain);
}

bool CRakishCrewCard::BeforeMercenary(CAbilityAction* pAction)
{
	OtjCreateMercenaries(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CRakishCrewCard::SetOutlawDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && OutlawComparer()(pCard);
}

bool CRakishCrewCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

//____________________________________________________________________________
//
CReachfortheSkyCard::CReachfortheSkyCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Reach for the Sky"), nID,
		_T("3") GREEN_MANA_TEXT,
		Power(+3), Life(+2), CreatureKeyword::Reach)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Enchant creature. Enchanted creature gets +3/+2 and has reach.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// When this Aura is put into a graveyard from the battlefield, draw a card.
	OtjAddGraveyardDrawTrigger(this);
}

//____________________________________________________________________________
//
CStopColdCard::CStopColdCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Stop Cold"), nID,
		_T("3") BLUE_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::Null)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Enchant artifact or creature. Enchanted permanent loses all abilities and doesn't untap during its controller's untap step.
	// Partial: only creatures, and they don't lose their abilities. (as Claustrophobia)
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);

	// When this Aura enters, tap enchanted permanent.
	AddEnterTrigger(this, &CStopColdCard::BeforeTap);
}

bool CStopColdCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = GetEnchantedOn();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(true).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CTinybonesJoinsUpCard::CTinybonesJoinsUpCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Tinybones Joins Up"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// When Tinybones Joins Up enters, any number of target players each discard a card.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
									 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetSubjectCount(0, SpecialNumber::Any);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTinybonesJoinsUpCard::BeforeDiscard));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a legendary creature you control enters, any number of target players each mill a card and lose 1 life.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Legendary, false)));
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetSubjectCount(0, SpecialNumber::Any);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTinybonesJoinsUpCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTinybonesJoinsUpCard::BeforeDiscard(CAbilityAction* pAction)
{
	CTargetActionCommon* pTargetAction = dynamic_cast<CTargetActionCommon*>(pAction);
	if (!pTargetAction)
		return false;
	const CSubjectGroup& group = pTargetAction->GetTargetGroup();
	for (CSubjectGroup::PlayerSubjectIterator it = group.PlayerSubjectBegin(); it != group.PlayerSubjectEnd(); ++it)
		DiscardCards(GetGame(), const_cast<CPlayer*>((const CPlayer*)*it), 1);
	return false;
}

bool CTinybonesJoinsUpCard::BeforeMill(CAbilityAction* pAction)
{
	CTargetActionCommon* pTargetAction = dynamic_cast<CTargetActionCommon*>(pAction);
	if (!pTargetAction)
		return false;
	const CSubjectGroup& group = pTargetAction->GetTargetGroup();
	for (CSubjectGroup::PlayerSubjectIterator it = group.PlayerSubjectBegin(); it != group.PlayerSubjectEnd(); ++it)
	{
		CPlayer* pPlayer = const_cast<CPlayer*>((const CPlayer*)*it);
		Mill(pPlayer, 1);
		LoseLife(this, pPlayer, 1);
	}
	return false;
}

//____________________________________________________________________________
//
CVraskaJoinsUpCard::CVraskaJoinsUpCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Vraska Joins Up"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// When Vraska Joins Up enters, put a deathtouch counter on each creature you control.
	AddEnterTrigger(this, &CVraskaJoinsUpCard::BeforeCounters);

	// Whenever a legendary creature you control deals combat damage to a player, draw a card. (as the enchanted creature of the
	// Streets of New Capenna Auras)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(
		new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Legendary, false)));
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVraskaJoinsUpCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CVraskaJoinsUpCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		CCardCounterModifier(DEATHTOUCH_COUNTER, +1).ApplyTo(creatures.GetAt(i));
	return true;
}

bool CVraskaJoinsUpCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
#define OX_B_TOKEN_NAME							_T("Ox (B)")
#define OX_B_TOKEN_ID							55305
#define VARMINT_A_TOKEN_NAME					_T("Varmint (A)")
#define VARMINT_A_TOKEN_ID						55306
#define ELEMENTAL_BJ_TOKEN_NAME					_T("Elemental (BJ)")
#define ELEMENTAL_BJ_TOKEN_ID					55307
#define SPIRIT_Z_TOKEN_NAME						_T("Spirit (Z)")
#define SPIRIT_Z_TOKEN_ID						55246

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

//____________________________________________________________________________
//
CAnotherRoundCard::CAnotherRoundCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Another Round"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAnotherRoundCard::OnSelected))
{
	// Exile any number of creatures you control, then return them to the battlefield under their owner's control. Then repeat this
	// process X more times.
	CGenericSpell* pSpell = AddSorcery(this, _T("2") WHITE_MANA_TEXT, &CAnotherRoundCard::BeforeChoose);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, TRUE);
}

bool CAnotherRoundCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)creatures.GetAt(i);
		entry.cpAssociatedCard = creatures.GetAt(i);
		entry.strText.Format(_T("Exile and return %s"), creatures.GetAt(i)->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pController, (DWORD)GetX(pAction));
	return true;
}

void CAnotherRoundCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	std::vector<CCard*> cards;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			cards.push_back((CCard*)it->dwContext);

	// The process happens X + 1 times
	int nTimes = (int)dwContext1 + 1;
	for (int n = 0; n < nTimes; ++n)
		for (size_t i = 0; i < cards.size(); ++i)
		{
			CCard* pCard = cards[i];
			if (pCard->GetZoneId() != ZoneId::Battlefield)
				continue;
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
			if (pCard->GetZoneId() == ZoneId::Exile)
				CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		}
}

//____________________________________________________________________________
//
CBadlandsRevivalCard::CBadlandsRevivalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Badlands Revival"), CardType::Sorcery, nID)
{
	// Return up to one target creature card from your graveyard to the battlefield. Return up to one target permanent card from
	// your graveyard to your hand.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			_T("3") BLACK_MANA_TEXT GREEN_MANA_TEXT,
			new CardTypeComparer(CardType::Creature, false), FALSE,
			new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)), FALSE, _T("")));
	cpSpell->GetTargeting1()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting2()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBadlandsRevivalCard::BeforeReturn));
	AddSpell(cpSpell.GetPointer());
}

bool CBadlandsRevivalCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCreature = WoeTargetCard(pAction, 1);
	CCard* pPermanent = WoeTargetCard(pAction, 2);

	LciReturnFromGraveyard(pCreature, pController, FALSE);
	if (pPermanent && pPermanent->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pPermanent);
	return false;
}

//____________________________________________________________________________
//
CBindingNegotiationCard::CBindingNegotiationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Binding Negotiation"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBindingNegotiationCard::OnSelected))
{
	// Target opponent reveals their hand. You may choose a nonland card from it. If you do, they discard it. Otherwise, you may put
	// a face-up exiled card they own into their graveyard.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("1") BLACK_MANA_TEXT,
			new FalseCardComparer, TRUE));
	MkmSetTargetOpponent(cpSpell->GetTargeting());
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBindingNegotiationCard::BeforeReveal));
	AddSpell(cpSpell.GetPointer());
}

bool CBindingNegotiationCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pOpponent = OtjGetTargetPlayer(pAction);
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
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	// (choosing no card from the hand: an exiled card instead)
	CZone* pExile = pOpponent->GetZoneById(ZoneId::Exile);
	for (int i = 0; i < pExile->GetSize(); ++i)
	{
		CCard* pCard = pExile->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put exiled %s into its owner's graveyard"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pAction->GetController(), (DWORD)pOpponent);
	return false;
}

void CBindingNegotiationCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pOpponent = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pOpponent).ApplyTo(pCard);
		else if (pCard->GetZoneId() == ZoneId::Exile)
			CMoveCardModifier(ZoneId::Exile, ZoneId::Graveyard, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CDanceoftheTumbleweedsCard::CDanceoftheTumbleweedsCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Dance of the Tumbleweeds"), nID, FALSE)
	, m_BasicOrDesertFilter(_T("a basic land card or a Desert card"), _T("basic land cards or Desert cards"),
		OtjNewBasicOrDesertComparer())
{
	// Spree
	// + {1} - Search your library for a basic land card or a Desert card, put it onto the battlefield, then shuffle.
	// + {3} - Create an X/X green Elemental creature token, where X is the number of lands you control. (a 0/0 with X +1/+1
	//   counters)
	AddSpreeSpells(_T("1") GREEN_MANA_TEXT, 2);
}

LPCTSTR CDanceoftheTumbleweedsCard::GetModeCost(int nMode) const
{
	return nMode == 0 ? _T("1") : _T("3");
}

LPCTSTR CDanceoftheTumbleweedsCard::GetModeText(int nMode) const
{
	return nMode == 0 ? _T("Search for a basic land or Desert card and put it onto the battlefield")
		: _T("Create an X/X Elemental (X: the lands you control)");
}

void CDanceoftheTumbleweedsCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (nMode == 0)
	{
		SearchToBattlefield(GetGame(), pController, 1, &m_BasicOrDesertFilter, FALSE);
	}
	else
		CreateTokensWithCounters(this, pController, ELEMENTAL_BJ_TOKEN_NAME, ELEMENTAL_BJ_TOKEN_ID, 1, LciCountLands(pController));
}

//____________________________________________________________________________
//
CEriettesLullabyCard::CEriettesLullabyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Eriette's Lullaby"), CardType::Sorcery, nID)
{
	// Destroy target tapped creature. You gain 2 life.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("1") WHITE_MANA_TEXT, Characteristic::Negative,
		&CEriettesLullabyCard::BeforeDestroy);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new TappedComparer);
}

bool CEriettesLullabyCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		DestroyPermanent(pCard, pAction->GetController());
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CFormaPosseCard::CFormaPosseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Form a Posse"), CardType::Sorcery, nID)
{
	// Create X 1/1 red Mercenary creature tokens with "{T}: Target creature you control gets +1/+0 until end of turn. Activate only
	// as a sorcery."
	CGenericSpell* pSpell = AddSorcery(this, RED_MANA_TEXT WHITE_MANA_TEXT, &CFormaPosseCard::BeforeMercenaries);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

bool CFormaPosseCard::BeforeMercenaries(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
		OtjCreateMercenaries(GetGame(), pAction->GetController(), nX);
	return true;
}

//____________________________________________________________________________
//
CFullSteamAheadCard::CFullSteamAheadCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Full Steam Ahead"), CardType::Sorcery, nID)
{
	// Until end of turn, each creature you control gets +2/+2 and gains trample and "This creature can't be blocked by more than one
	// creature."
	AddSorcery(this, _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, &CFullSteamAheadCard::BeforePump);
}

bool CFullSteamAheadCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 2, 2, CreatureKeyword::Trample | CreatureKeyword::CantBeBlockedByMultiple);
	return true;
}

//____________________________________________________________________________
//
CHelltoPayCard::CHelltoPayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hell to Pay"), CardType::Sorcery, nID)
{
	// Hell to Pay deals X damage to target creature. Create a number of tapped Treasure tokens equal to the amount of excess damage
	// dealt to that creature this way. (as Lacerate Flesh)
	CTargetSpell* pSpell = AddCreatureSorcery(this, RED_MANA_TEXT, Characteristic::Negative, &CHelltoPayCard::BeforeDamage);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

bool CHelltoPayCard::BeforeDamage(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetFirstCardTarget(pAction));
	if (!pCreature)
		return false;
	int nX = GetX(pAction);
	int nExcess = nX - GET_INTEGER(pCreature->GetToughness());
	DealDamageToCreature(this, pCreature, nX);
	if (nExcess > 0)
		OtjCreateTappedTreasures(GetGame(), pAction->GetController(), nExcess);
	return false;
}

//____________________________________________________________________________
//
CHighwayRobberyCard::CHighwayRobberyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Highway Robbery"), CardType::Sorcery, nID)
	, m_Plot(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CHighwayRobberyCard::OnSelected))
{
	// You may discard a card or sacrifice a land. If you do, draw two cards.
	AddSorcery(this, _T("1") RED_MANA_TEXT, &CHighwayRobberyCard::BeforeChoose);

	// Plot {1}{R}
	OtjAddPlottedSorcery(this, m_Plot, _T("1") RED_MANA_TEXT, &CHighwayRobberyCard::BeforeChoose);
}

bool CHighwayRobberyCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<SelectionEntry> entries;

	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s and draw two cards"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Sacrifice %s and draw two cards"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CHighwayRobberyCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	BOOL bDone = FALSE;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Hand)
		{
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);
			bDone = TRUE;
		}
		else if (pCard->GetZoneId() == ZoneId::Battlefield)
		{
			SacrificeSelf(pCard, pSelectionPlayer);
			bDone = TRUE;
		}
	}
	if (bDone)
		DrawCards(GetGame(), pSelectionPlayer, 2);
}

//____________________________________________________________________________
//
CInsatiableAvariceCard::CInsatiableAvariceCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Insatiable Avarice"), nID, FALSE)
{
	// Spree
	// + {2} - Search your library for a card, then shuffle and put that card on top.
	// + {B}{B} - Target player draws three cards and loses 3 life.
	AddSpreeSpells(BLACK_MANA_TEXT, 2);
}

LPCTSTR CInsatiableAvariceCard::GetModeCost(int nMode) const
{
	return nMode == 0 ? _T("2") : BLACK_MANA_TEXT BLACK_MANA_TEXT;
}

LPCTSTR CInsatiableAvariceCard::GetModeText(int nMode) const
{
	return nMode == 0 ? _T("Search for a card and put it on top of your library")
		: _T("Target player draws three cards and loses 3 life");
}

void CInsatiableAvariceCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	if (nMode == 0)
		SearchToTop(GetGame(), pAction->GetController(), CCardFilter::GetFilter(_T("cards")));
	else
	{
		CPlayer* pPlayer = GetGroupPlayer(group);
		if (pPlayer)
		{
			DrawCards(GetGame(), pPlayer, 3);
			LoseLife(this, pPlayer, 3);
		}
	}
}

//____________________________________________________________________________
//
CJailbreakSchemeCard::CJailbreakSchemeCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Jailbreak Scheme"), nID, FALSE)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CJailbreakSchemeCard::OnSelected))
{
	// Spree
	// + {3} - Put a +1/+1 counter on target creature. It can't be blocked this turn.
	// + {2} - Target artifact or creature's owner puts it on their choice of the top or bottom of their library.
	AddSpreeSpells(BLUE_MANA_TEXT, 2);
}

LPCTSTR CJailbreakSchemeCard::GetModeCost(int nMode) const
{
	return nMode == 0 ? _T("3") : _T("2");
}

LPCTSTR CJailbreakSchemeCard::GetModeText(int nMode) const
{
	return nMode == 0 ? _T("+1/+1 counter on target creature, it can't be blocked this turn")
		: _T("Target artifact or creature goes on top or bottom of its owner's library");
}

CardComparer* CJailbreakSchemeCard::NewModeComparer(int nMode) const
{
	return nMode == 0 ? (CardComparer*)new AnyCreatureComparer : NewArtifactOrCreatureComparer();
}

void CJailbreakSchemeCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetDefaultCharacteristic(nMode == 0 ? Characteristic::Positive : Characteristic::Negative);
}

void CJailbreakSchemeCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CCard* pCard = GetGroupCard(group);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	if (nMode == 0)
	{
		AddPlusCounter(pCard, 1);
		PumpCreature(pCard, 0, 0, CreatureKeyword::Unblockable);
	}
	else
	{
		std::vector<SelectionEntry> entries;
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("Put %s on top of its owner's library"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
		entry.dwContext = 2;
		entry.strText.Format(_T("Put %s on the bottom of its owner's library"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pCard->GetOwner(), (DWORD)pCard);
	}
}

void CJailbreakSchemeCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer);
		if (it->dwContext == 2)
			pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CLivelyDirgeCard::CLivelyDirgeCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Lively Dirge"), nID, FALSE)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CLivelyDirgeCard::OnSelected))
{
	// Spree
	// + {1} - Search your library for a card, put it into your graveyard, then shuffle.
	// + {2} - Return up to two creature cards with total mana value 4 or less from your graveyard to the battlefield.
	AddSpreeSpells(_T("1") BLACK_MANA_TEXT, 2);
}

LPCTSTR CLivelyDirgeCard::GetModeCost(int nMode) const
{
	return nMode == 0 ? _T("1") : _T("2");
}

LPCTSTR CLivelyDirgeCard::GetModeText(int nMode) const
{
	return nMode == 0 ? _T("Search for a card and put it into your graveyard")
		: _T("Return up to two creature cards with total mana value 4 or less from your graveyard to the battlefield");
}

void CLivelyDirgeCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (nMode == 0)
	{
		SearchToGraveyard(GetGame(), pController, 1, CCardFilter::GetFilter(_T("cards")));
		return;
	}

	std::vector<SelectionEntry> entries;
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (!pCard->GetCardType().IsCreature() || (int)pCard->GetConvertedManaCost() > 4)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s to the battlefield"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 2, this, pController);
}

void CLivelyDirgeCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	// Total mana value 4 or less (a card that would exceed it isn't returned)
	int nTotal = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		int nValue = (int)pCard->GetConvertedManaCost();
		if (nTotal + nValue > 4)
			continue;
		nTotal += nValue;
		LciReturnFromGraveyard(pCard, pSelectionPlayer, FALSE);
	}
}

//____________________________________________________________________________
//
CMakeYourOwnLuckCard::CMakeYourOwnLuckCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Make Your Own Luck"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMakeYourOwnLuckCard::OnSelected))
{
	// Look at the top three cards of your library. You may exile a nonland card from among them. If you do, it becomes plotted. Put
	// the rest into your hand.
	// Partial: only cards with plot can become plotted (CPlotSupport::MakePlotted).
	AddSorcery(this, _T("3") GREEN_MANA_TEXT BLUE_MANA_TEXT, &CMakeYourOwnLuckCard::BeforeLook);
}

bool CMakeYourOwnLuckCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);

	DWORD looked[3] = { 0, 0, 0 };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3 && i < pLibrary->GetSize(); ++i)
	{
		CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1 - i);
		looked[i] = (DWORD)pCard;
		if (pCard->GetCardType().IsLand() || !CPlotSupport::Find(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile %s and plot it"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController, looked[0], looked[1], looked[2]);
	else
		for (int i = 0; i < 3; ++i)
		{
			CCard* pCard = (CCard*)looked[i];
			if (pCard && pCard->GetZoneId() == ZoneId::Library)
				CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
		}
	return true;
}

void CMakeYourOwnLuckCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		CPlotSupport* pPlot = CPlotSupport::Find(pCard);
		if (pPlot && pCard->GetZoneId() == ZoneId::Library)
			pPlot->MakePlotted(pSelectionPlayer);
	}

	// The rest into your hand
	DWORD looked[3] = { dwContext1, dwContext2, dwContext3 };
	for (int i = 0; i < 3; ++i)
	{
		CCard* pCard = (CCard*)looked[i];
		if (pCard && pCard->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CMaptheFrontierCard::CMaptheFrontierCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Map the Frontier"), CardType::Sorcery, nID)
	, m_BasicOrDesertFilter(_T("a basic land card or a Desert card"), _T("basic land cards or Desert cards"),
		OtjNewBasicOrDesertComparer())
{
	// Search your library for up to two basic land cards and/or Desert cards, put them onto the battlefield tapped, then shuffle.
	AddSorcery(this, _T("3") GREEN_MANA_TEXT, &CMaptheFrontierCard::BeforeSearch);
}

bool CMaptheFrontierCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 2, &m_BasicOrDesertFilter, TRUE);
	return true;
}

//____________________________________________________________________________
//
CMournersSurpriseCard::CMournersSurpriseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mourner's Surprise"), CardType::Sorcery, nID)
{
	// Return up to one target creature card from your graveyard to your hand. Create a 1/1 red Mercenary creature token with "{T}:
	// Target creature you control gets +1/+0 until end of turn. Activate only as a sorcery."
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("1") BLACK_MANA_TEXT,
			new AnyCreatureComparer, FALSE));
	SetGraveyardCreatureTarget(cpSpell->GetTargeting());
	cpSpell->GetTargeting()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMournersSurpriseCard::BeforeReturn));
	AddSpell(cpSpell.GetPointer());
}

bool CMournersSurpriseCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	OtjCreateMercenaries(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
COneLastJobCard::COneLastJobCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("One Last Job"), nID, FALSE)
{
	// Spree
	// + {2} - Return target creature card from your graveyard to the battlefield.
	// + {1} - Return target Mount or Vehicle card from your graveyard to the battlefield.
	// + {1} - Return target Aura or Equipment card from your graveyard to the battlefield attached to a creature you control.
	// Partial: the third mode isn't implemented (attaching the returned Aura or Equipment).
	AddSpreeSpells(_T("2") WHITE_MANA_TEXT, 3);
}

LPCTSTR COneLastJobCard::GetModeCost(int nMode) const
{
	return nMode == 0 ? _T("2") : _T("1");
}

LPCTSTR COneLastJobCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0:		return _T("Return target creature card from your graveyard to the battlefield");
	case 1:		return _T("Return target Mount or Vehicle card from your graveyard to the battlefield");
	default:	return _T("Return target Aura or Equipment card from your graveyard to the battlefield");
	}
}

CardComparer* COneLastJobCard::NewModeComparer(int nMode) const
{
	if (nMode == 0)
		return new CardTypeComparer(CardType::Creature, false);
	if (nMode == 1)
		return new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Mount), false), new VehicleComparer);
	return new FalseCardComparer;
}

void COneLastJobCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetDefaultCharacteristic(Characteristic::Positive);
}

void COneLastJobCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	LciReturnFromGraveyard(GetGroupCard(group), pAction->GetController(), FALSE);
}

//____________________________________________________________________________
//
CPillagetheBogCard::CPillagetheBogCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pillage the Bog"), CardType::Sorcery, nID)
	, m_Plot(this)
{
	// Look at the top X cards of your library, where X is twice the number of lands you control. Put one of them into your hand and
	// the rest on the bottom of your library in a random order.
	AddSorcery(this, BLACK_MANA_TEXT GREEN_MANA_TEXT, &CPillagetheBogCard::BeforeLook);

	// Plot {1}{B}{G}
	OtjAddPlottedSorcery(this, m_Plot, _T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, &CPillagetheBogCard::BeforeLook);
}

bool CPillagetheBogCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = 2 * LciCountLands(pController);
	if (nCount > 0)
		LookTopToHandRestBottom(GetGame(), pController, nCount, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CPitilessCarnageCard::CPitilessCarnageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pitiless Carnage"), CardType::Sorcery, nID)
	, m_Plot(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CPitilessCarnageCard::OnSelected))
{
	// Sacrifice any number of permanents you control, then draw that many cards.
	AddSorcery(this, _T("3") BLACK_MANA_TEXT, &CPitilessCarnageCard::BeforeChoose);

	// Plot {1}{B}{B}
	OtjAddPlottedSorcery(this, m_Plot, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CPitilessCarnageCard::BeforeChoose);
}

bool CPitilessCarnageCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Sacrifice %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pController);
	return true;
}

void CPitilessCarnageCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	std::vector<CCard*> cards;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			cards.push_back((CCard*)it->dwContext);

	int nSacrificed = 0;
	for (size_t i = 0; i < cards.size(); ++i)
	{
		if (cards[i]->GetZoneId() != ZoneId::Battlefield)
			continue;
		SacrificeSelf(cards[i], pSelectionPlayer);
		if (cards[i]->GetZoneId() != ZoneId::Battlefield)
			++nSacrificed;
	}
	if (nSacrificed > 0)
		DrawCards(GetGame(), pSelectionPlayer, nSacrificed);
}

//____________________________________________________________________________
//
CPlantheHeistCard::CPlantheHeistCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Plan the Heist"), CardType::Sorcery, nID)
	, m_Plot(this)
{
	// Surveil 3 if you have no cards in hand. Then draw three cards.
	AddSorcery(this, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CPlantheHeistCard::BeforeDraw);

	// Plot {3}{U}
	OtjAddPlottedSorcery(this, m_Plot, _T("3") BLUE_MANA_TEXT, &CPlantheHeistCard::BeforeDraw);
}

bool CPlantheHeistCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (pController->GetZoneById(ZoneId::Hand)->GetSize() == 0)
		CSurveilModifier(GetGame(), 3, this).ApplyTo(pController);
	DrawCards(GetGame(), pController, 3);
	return true;
}

//____________________________________________________________________________
//
CRequisitionRaidCard::CRequisitionRaidCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Requisition Raid"), nID, FALSE)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRequisitionRaidCard::OnSelected))
{
	// Spree
	// + {1} - Destroy target artifact.
	// + {1} - Destroy target enchantment.
	// + {1} - Put a +1/+1 counter on each creature target player controls.
	// (with the three modes, the player is chosen as it resolves)
	AddSpreeSpells(WHITE_MANA_TEXT, 3);
}

LPCTSTR CRequisitionRaidCard::GetModeCost(int nMode) const
{
	return _T("1");
}

LPCTSTR CRequisitionRaidCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0:		return _T("Destroy target artifact");
	case 1:		return _T("Destroy target enchantment");
	default:	return _T("+1/+1 counter on each creature target player controls");
	}
}

CardComparer* CRequisitionRaidCard::NewModeComparer(int nMode) const
{
	if (nMode == 0)
		return new CardTypeComparer(CardType::Artifact, false);
	if (nMode == 1)
		return new CardTypeComparer(CardType::_Enchantment, false);
	return new FalseCardComparer;
}

void CRequisitionRaidCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetDefaultCharacteristic(nMode == 2 ? Characteristic::Positive : Characteristic::Negative);
}

void CRequisitionRaidCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	if (nMode == 2)
	{
		PutCounters(GetGroupPlayer(group));
		return;
	}
	CCard* pCard = GetGroupCard(group);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
}

void CRequisitionRaidCard::ApplyModeWithoutTarget(int nMode, CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pPlayer;
		entry.strText = pPlayer == pAction->GetController() ? _T("+1/+1 counter on each creature you control")
			: _T("+1/+1 counter on each creature an opponent controls");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
}

void CRequisitionRaidCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			PutCounters((CPlayer*)it->dwContext);
}

void CRequisitionRaidCard::PutCounters(CPlayer* pPlayer)
{
	if (!pPlayer)
		return;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pPlayer, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		AddPlusCounter(creatures.GetAt(i), 1);
}

//____________________________________________________________________________
//
CRiseoftheVarmintsCard::CRiseoftheVarmintsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rise of the Varmints"), CardType::Sorcery, nID)
	, m_Plot(this)
{
	// Create X 2/1 green Varmint creature tokens, where X is the number of creature cards in your graveyard.
	AddSorcery(this, _T("3") GREEN_MANA_TEXT, &CRiseoftheVarmintsCard::BeforeTokens);

	// Plot {2}{G}
	OtjAddPlottedSorcery(this, m_Plot, _T("2") GREEN_MANA_TEXT, &CRiseoftheVarmintsCard::BeforeTokens);
}

bool CRiseoftheVarmintsCard::BeforeTokens(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = CountCreatureCardsInGraveyard(pController);
	if (nCount > 0)
		CreateTokens(GetGame(), pController, VARMINT_A_TOKEN_NAME, VARMINT_A_TOKEN_ID, nCount);
	return true;
}

//____________________________________________________________________________
//
CRushofDreadCard::CRushofDreadCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Rush of Dread"), nID, FALSE)
{
	// Spree
	// + {1} - Target opponent sacrifices half the creatures they control of their choice, rounded up.
	// + {2} - Target opponent discards half the cards in their hand, rounded up.
	// + {2} - Target opponent loses half their life, rounded up.
	AddSpreeSpells(_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, 3);
}

LPCTSTR CRushofDreadCard::GetModeCost(int nMode) const
{
	return nMode == 0 ? _T("1") : _T("2");
}

LPCTSTR CRushofDreadCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0:		return _T("Target opponent sacrifices half their creatures");
	case 1:		return _T("Target opponent discards half their hand");
	default:	return _T("Target opponent loses half their life");
	}
}

void CRushofDreadCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetIncludeOpponentPlayersOnly();
	pTargeting->SetDefaultCharacteristic(Characteristic::Negative);
}

void CRushofDreadCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetGroupPlayer(group);
	if (!pOpponent)
		return;

	if (nMode == 0)
	{
		int nCreatures = CCardFilter::GetFilter(_T("creatures"))->CountIncluded(
			pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
		int nCount = (nCreatures + 1) / 2;
		if (nCount > 0)
			ChooseAndMove(GetGame(), pOpponent, ZoneId::Battlefield, nCount, nCount, CCardFilter::GetFilter(_T("creatures")),
				ZoneId::Graveyard, MoveType::Sacrifice);
	}
	else if (nMode == 1)
	{
		int nCount = (pOpponent->GetZoneById(ZoneId::Hand)->GetSize() + 1) / 2;
		if (nCount > 0)
			DiscardCards(GetGame(), pOpponent, nCount);
	}
	else
	{
		int nLife = GET_INTEGER(pOpponent->GetLife());
		if (nLife > 0)
			LoseLife(this, pOpponent, (nLife + 1) / 2);
	}
}

//____________________________________________________________________________
//
CScorchingShotCard::CScorchingShotCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Scorching Shot"), CardType::Sorcery, nID)
{
	// Scorching Shot deals 5 damage to target creature.
	AddDamageSorcery(this, RED_MANA_TEXT RED_MANA_TEXT, 5, new AnyCreatureComparer, FALSE);
}

//____________________________________________________________________________
//
CSeizetheSecretsCard::CSeizetheSecretsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Seize the Secrets"), CardType::Sorcery, nID)
{
	// Draw two cards.
	AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CSeizetheSecretsCard::BeforeDraw);

	// This spell costs {1} less to cast if you've committed a crime this turn. (a second version, as Hour of Revelation)
	CGenericSpell* pCheaper = AddSorcery(this, _T("1") BLUE_MANA_TEXT, &CSeizetheSecretsCard::BeforeDraw);
	pCheaper->SetMainSpell(FALSE);
	pCheaper->SetAbilityText(_T("Costs {1} less (you've committed a crime this turn). Casts"));
	AddPlayableIf(this, pCheaper, &CSeizetheSecretsCard::HasCommittedCrime);
}

bool CSeizetheSecretsCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

BOOL CSeizetheSecretsCard::HasCommittedCrime(BOOL bIncludeTricks)
{
	return CCrimeSupport::HasCommittedCrimeThisTurn(GetController());
}

//____________________________________________________________________________
//
CShiftingGriftCard::CShiftingGriftCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Shifting Grift"), nID, FALSE)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CShiftingGriftCard::OnSelected))
{
	// Spree
	// + {2} - Exchange control of two target creatures.
	// + {1} - Exchange control of two target artifacts.
	// + {1} - Exchange control of two target enchantments.
	// (with the three modes, the enchantments are chosen as it resolves)
	AddSpreeSpells(BLUE_MANA_TEXT BLUE_MANA_TEXT, 3);
}

LPCTSTR CShiftingGriftCard::GetModeCost(int nMode) const
{
	return nMode == 0 ? _T("2") : _T("1");
}

LPCTSTR CShiftingGriftCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0:		return _T("Exchange control of two target creatures");
	case 1:		return _T("Exchange control of two target artifacts");
	default:	return _T("Exchange control of two target enchantments");
	}
}

CardComparer* CShiftingGriftCard::NewModeComparer(int nMode) const
{
	if (nMode == 0)
		return new AnyCreatureComparer;
	if (nMode == 1)
		return new CardTypeComparer(CardType::Artifact, false);
	return new CardTypeComparer(CardType::_Enchantment, false);
}

void CShiftingGriftCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetSubjectCount(2, 2);
}

void CShiftingGriftCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	group.GetCardSubjects(cards);
	if (cards.GetSize() == 2 && cards.GetAt(0)->GetZoneId() == ZoneId::Battlefield &&
		cards.GetAt(1)->GetZoneId() == ZoneId::Battlefield)
		ExchangeControl(GetGame(), cards.GetAt(0), cards.GetAt(1));
}

void CShiftingGriftCard::ApplyModeWithoutTarget(int nMode, CAbilityAction* pAction)
{
	CCountedCardContainer enchantments;
	GetAllPermanents(GetGame(), CardTypeComparer(CardType::_Enchantment, false), enchantments);
	if (enchantments.GetSize() < 2)
		return;

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < enchantments.GetSize(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)enchantments.GetAt(i);
		entry.cpAssociatedCard = enchantments.GetAt(i);
		entry.strText.Format(_T("Exchange control of %s"), enchantments.GetAt(i)->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 2, 2, this, pAction->GetController());
}

void CShiftingGriftCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	std::vector<CCard*> cards;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			cards.push_back((CCard*)it->dwContext);
	if (cards.size() == 2 && cards[0]->GetZoneId() == ZoneId::Battlefield && cards[1]->GetZoneId() == ZoneId::Battlefield)
		ExchangeControl(GetGame(), cards[0], cards[1]);
}

//____________________________________________________________________________
//
CStepBetweenWorldsCard::CStepBetweenWorldsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Step Between Worlds"), CardType::Sorcery, nID)
	, m_Plot(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CStepBetweenWorldsCard::OnSelected))
{
	// Each player may shuffle their hand and graveyard into their library. Each player who does draws seven cards. Exile Step
	// Between Worlds.
	CGenericSpell* pSpell = AddSorcery(this, _T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CStepBetweenWorldsCard::BeforeChoose);
	pSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);

	// Plot {4}{U}{U}
	CGenericSpell* pPlotted = OtjAddPlottedSorcery(this, m_Plot, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT,
		&CStepBetweenWorldsCard::BeforeChoose);
	pPlotted->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
}

bool CStepBetweenWorldsCard::BeforeChoose(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		std::vector<SelectionEntry> entries;
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Shuffle your hand and graveyard into your library and draw seven cards");
		entries.push_back(entry);
		entry.dwContext = 0;
		entry.strText = _T("Keep your hand and graveyard");
		entries.push_back(entry);
		m_Selection.AddSelectionRequest(entries, 1, 1, this, GetGame()->GetPlayer(ip));
	}
	return true;
}

void CStepBetweenWorldsCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext != 1)
			continue;

		CZone* pHand = pSelectionPlayer->GetZoneById(ZoneId::Hand);
		for (int i = pHand->GetSize() - 1; i >= 0; --i)
			if (i < pHand->GetSize())
				CMoveCardModifier(ZoneId::Hand, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pHand->GetAt(i));
		CZone* pGraveyard = pSelectionPlayer->GetZoneById(ZoneId::Graveyard);
		for (int i = pGraveyard->GetSize() - 1; i >= 0; --i)
			if (i < pGraveyard->GetSize())
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pGraveyard->GetAt(i));
		pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
		DrawCards(GetGame(), pSelectionPlayer, 7);
	}
}

//____________________________________________________________________________
//
CTakeforaRideCard::CTakeforaRideCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Take for a Ride"), CardType::Sorcery, nID)
{
	// Gain control of target creature until end of turn. Untap that creature. It gains haste until end of turn.
	AddCreatureSorcery(this, _T("2") RED_MANA_TEXT, Characteristic::Negative, &CTakeforaRideCard::BeforeControl);

	// Take for a Ride has flash as long as you've committed a crime this turn. (a second version at instant speed)
	CTargetSpell* pFlash = AddCreatureInstant(this, _T("2") RED_MANA_TEXT, Characteristic::Negative,
		&CTakeforaRideCard::BeforeControl);
	pFlash->SetMainSpell(FALSE);
	pFlash->SetAbilityText(_T("Has flash (you've committed a crime this turn). Casts"));
	AddPlayableIf(this, pFlash, &CTakeforaRideCard::HasCommittedCrime);
}

bool CTakeforaRideCard::BeforeControl(CAbilityAction* pAction)
{
	GainControlUntilEndOfTurn(this, GetFirstCardTarget(pAction));
	return false;
}

BOOL CTakeforaRideCard::HasCommittedCrime(BOOL bIncludeTricks)
{
	return CCrimeSupport::HasCommittedCrimeThisTurn(GetController());
}

//____________________________________________________________________________
//
CThrowfromtheSaddleCard::CThrowfromtheSaddleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Throw from the Saddle"), CardType::Sorcery, nID)
{
	// Target creature you control gets +1/+1 until end of turn. Put a +1/+1 counter on it instead if it's a Mount. Then it deals
	// damage equal to its power to target creature you don't control.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			_T("1") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThrowfromtheSaddleCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CThrowfromtheSaddleCard::BeforeDamage(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(WoeTargetCard(pAction, 1));
	CCard* pTarget = WoeTargetCard(pAction, 2);
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;

	if (CreatureTypeComparer(CREATURE_TYPE(Mount), false)(pCreature))
		AddPlusCounter(pCreature, 1);
	else
		PumpCreature(pCreature, 1, 1);

	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(pCreature, pTarget, (int)pCreature->GetPower());
	return false;
}

//____________________________________________________________________________
//
CTumbleweedRisingCard::CTumbleweedRisingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tumbleweed Rising"), CardType::Sorcery, nID)
	, m_Plot(this)
{
	// Create an X/X green Elemental creature token, where X is the greatest power among creatures you control. (a 0/0 with X +1/+1
	// counters)
	AddSorcery(this, _T("1") GREEN_MANA_TEXT, &CTumbleweedRisingCard::BeforeToken);

	// Plot {2}{G}
	OtjAddPlottedSorcery(this, m_Plot, _T("2") GREEN_MANA_TEXT, &CTumbleweedRisingCard::BeforeToken);
}

bool CTumbleweedRisingCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokensWithCounters(this, pAction->GetController(), ELEMENTAL_BJ_TOKEN_NAME, ELEMENTAL_BJ_TOKEN_ID, 1,
		LciGreatestPower(this));
	return true;
}

//____________________________________________________________________________
//
CBetrayalattheVaultCard::CBetrayalattheVaultCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Betrayal at the Vault"), CardType::Instant, nID)
{
	// Target creature you control deals damage equal to its power to each of two other target creatures.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetSubjectCount(2, 2);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBetrayalattheVaultCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CBetrayalattheVaultCard::BeforeDamage(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(WoeTargetCard(pAction, 1));
	const CSubjectGroup* pGroup = WoeTargetGroup(pAction, 2);
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield || !pGroup)
		return false;

	int nPower = (int)pCreature->GetPower();
	CCountedCardContainer targets;
	pGroup->GetCardSubjects(targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i) != pCreature && targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreature(pCreature, targets.GetAt(i), nPower);
	return false;
}

//____________________________________________________________________________
//
CBovineInterventionCard::CBovineInterventionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bovine Intervention"), CardType::Instant, nID)
{
	// Destroy target artifact or creature. Its controller creates a 2/2 white Ox creature token.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("1") WHITE_MANA_TEXT,
			NewArtifactOrCreatureComparer(), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBovineInterventionCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CBovineInterventionCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;
	CPlayer* pController = pCard->GetController();
	DestroyPermanent(pCard, pAction->GetController());
	CreateTokens(GetGame(), pController, OX_B_TOKEN_NAME, OX_B_TOKEN_ID, 1);
	return false;
}

//____________________________________________________________________________
//
CCaughtintheCrossfireCard::CCaughtintheCrossfireCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Caught in the Crossfire"), nID, TRUE)
{
	// Spree
	// + {1} - Caught in the Crossfire deals 2 damage to each outlaw creature.
	// + {1} - Caught in the Crossfire deals 2 damage to each non-outlaw creature.
	AddSpreeSpells(RED_MANA_TEXT RED_MANA_TEXT, 2);
}

LPCTSTR CCaughtintheCrossfireCard::GetModeCost(int nMode) const
{
	return _T("1");
}

LPCTSTR CCaughtintheCrossfireCard::GetModeText(int nMode) const
{
	return nMode == 0 ? _T("2 damage to each outlaw creature") : _T("2 damage to each non-outlaw creature");
}

void CCaughtintheCrossfireCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	OtjGetAllCreatures(GetGame(), creatures);
	OutlawComparer outlaw;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCreature = creatures.GetAt(i);
		bool bOutlaw = outlaw(pCreature);
		if (bOutlaw == (nMode == 0))
			DealDamageToCreature(this, pCreature, 2);
	}
}

//____________________________________________________________________________
//
CConsumingAshesCard::CConsumingAshesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Consuming Ashes"), CardType::Instant, nID)
{
	// Exile target creature. If it had mana value 3 or less, surveil 2.
	AddCreatureInstant(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Characteristic::Negative, &CConsumingAshesCard::BeforeExile);
}

bool CConsumingAshesCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;
	int nValue = (int)pCard->GetConvertedManaCost();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (nValue <= 3)
		CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CDesertsDueCard::CDesertsDueCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Desert's Due"), CardType::Instant, nID)
{
	// Target creature gets -2/-2 until end of turn. It gets an additional -1/-1 until end of turn for each Desert you control.
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &CDesertsDueCard::BeforeShrink);
}

bool CDesertsDueCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;
	int nDeserts = OtjCountPermanents(pAction->GetController(), CardTypeComparer(CardType::Desert, false));
	PumpCreature(pCard, -2 - nDeserts, -2 - nDeserts);
	return false;
}

//____________________________________________________________________________
//
CExplosiveDerailmentCard::CExplosiveDerailmentCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Explosive Derailment"), nID, TRUE)
{
	// Spree
	// + {2} - Explosive Derailment deals 4 damage to target creature.
	// + {2} - Destroy target artifact.
	AddSpreeSpells(RED_MANA_TEXT, 2);
}

LPCTSTR CExplosiveDerailmentCard::GetModeCost(int nMode) const
{
	return _T("2");
}

LPCTSTR CExplosiveDerailmentCard::GetModeText(int nMode) const
{
	return nMode == 0 ? _T("4 damage to target creature") : _T("Destroy target artifact");
}

CardComparer* CExplosiveDerailmentCard::NewModeComparer(int nMode) const
{
	return nMode == 0 ? (CardComparer*)new AnyCreatureComparer : new CardTypeComparer(CardType::Artifact, false);
}

void CExplosiveDerailmentCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetDefaultCharacteristic(Characteristic::Negative);
}

void CExplosiveDerailmentCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CCard* pCard = GetGroupCard(group);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	if (nMode == 0)
		DealDamageToCreature(this, pCard, 4);
	else
		DestroyPermanent(pCard, pAction->GetController());
}

//____________________________________________________________________________
//
CFailedFordingCard::CFailedFordingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Failed Fording"), CardType::Instant, nID)
{
	// Return target nonland permanent to its owner's hand. If you control a Desert, surveil 1.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("1") BLUE_MANA_TEXT,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFailedFordingCard::BeforeBounce));
	AddSpell(cpSpell.GetPointer());
}

bool CFailedFordingCard::BeforeBounce(CAbilityAction* pAction)
{
	BounceCreature(GetFirstCardTarget(pAction));
	CPlayer* pController = pAction->GetController();
	if (OtjCountPermanents(pController, CardTypeComparer(CardType::Desert, false)) > 0)
		CSurveilModifier(GetGame(), 1, this).ApplyTo(pController);
	return false;
}

//____________________________________________________________________________
//
CFinalShowdownCard::CFinalShowdownCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Final Showdown"), nID, TRUE)
{
	// Spree
	// + {1} - All creatures lose all abilities until end of turn.
	// + {1} - Choose a creature you control. It gains indestructible until end of turn.
	// + {3}{W}{W} - Destroy all creatures.
	// Partial: the first mode isn't implemented (creatures can't lose their abilities) and the creature of the second mode is a
	// target (it must be chosen before the third mode destroys the creatures).
	AddSpreeSpells(WHITE_MANA_TEXT, 3);
}

LPCTSTR CFinalShowdownCard::GetModeCost(int nMode) const
{
	return nMode == 2 ? _T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT : _T("1");
}

LPCTSTR CFinalShowdownCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0:		return _T("All creatures lose all abilities");
	case 1:		return _T("A creature you control gains indestructible");
	default:	return _T("Destroy all creatures");
	}
}

CardComparer* CFinalShowdownCard::NewModeComparer(int nMode) const
{
	return new AnyCreatureComparer;
}

void CFinalShowdownCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetDefaultCharacteristic(Characteristic::Positive);
}

void CFinalShowdownCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	if (nMode == 1)
		GainCardKeyword(GetGroupCard(group), CardKeyword::Indestructible);
	else if (nMode == 2)
		DestroyAll(GetGame(), AnyCreatureComparer());
}

//____________________________________________________________________________
//
CGetawayGlamerCard::CGetawayGlamerCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Getaway Glamer"), nID, TRUE)
{
	// Spree
	// + {1} - Exile target nontoken creature. Return it to the battlefield under its owner's control at the beginning of the next end
	//   step.
	// + {2} - Destroy target creature if no other creature has greater power.
	AddSpreeSpells(WHITE_MANA_TEXT, 2);
}

LPCTSTR CGetawayGlamerCard::GetModeCost(int nMode) const
{
	return nMode == 0 ? _T("1") : _T("2");
}

LPCTSTR CGetawayGlamerCard::GetModeText(int nMode) const
{
	return nMode == 0 ? _T("Exile target nontoken creature and return it at the beginning of the next end step")
		: _T("Destroy target creature if no other creature has greater power");
}

CardComparer* CGetawayGlamerCard::NewModeComparer(int nMode) const
{
	if (nMode == 0)
		return new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CardTypeComparer(CardType::Token, false)));
	return new AnyCreatureComparer;
}

void CGetawayGlamerCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	if (nMode == 1)
		pTargeting->SetDefaultCharacteristic(Characteristic::Negative);
}

void CGetawayGlamerCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetGroupCard(group));
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return;

	if (nMode == 0)
	{
		// (as Fleeting Spirit)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCreature);
		if (pCreature->GetZoneId() != ZoneId::Exile)
			return;
		CScheduledCardModifier pModifier = CScheduledCardModifier(GetGame(),
			new CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others),
			TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
		pModifier.ApplyTo(pCreature);
		return;
	}

	int nPower = (int)pCreature->GetPower();
	CCountedCardContainer creatures;
	OtjGetAllCreatures(GetGame(), creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pOther = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pOther && pOther != pCreature && (int)pOther->GetPower() > nPower)
			return;
	}
	DestroyPermanent(pCreature, pAction->GetController());
}

//____________________________________________________________________________
//
CGoldRushCard::CGoldRushCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Gold Rush"), CardType::Instant, nID)
{
	// Create a Treasure token. Until end of turn, up to one target creature gets +2/+2 for each Treasure you control.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("1") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoldRushCard::BeforePump));
	AddSpell(cpSpell.GetPointer());
}

bool CGoldRushCard::BeforePump(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreateTreasure(GetGame(), pController, 1);

	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		int nTreasures = CCardFilter::GetFilter(_T("Treasures"))->CountIncluded(
			pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
		PumpCreature(pCard, 2 * nTreasures, 2 * nTreasures);
	}
	return false;
}

//____________________________________________________________________________
//
CGreatTrainHeistCard::CGreatTrainHeistCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Great Train Heist"), nID, TRUE)
{
	// Spree
	// + {2}{R} - Untap all creatures you control. If it's your combat phase, there is an additional combat phase after this phase.
	// + {2} - Creatures you control get +1/+0 and gain first strike until end of turn.
	// + {R} - Choose target opponent. Whenever a creature you control deals combat damage to that player this turn, create a tapped
	//   Treasure token.
	// Partial: the first mode only untaps the creatures (no additional combat phase) and the third mode isn't implemented (a
	// trigger until end of turn).
	AddSpreeSpells(RED_MANA_TEXT, 3);
}

LPCTSTR CGreatTrainHeistCard::GetModeCost(int nMode) const
{
	switch (nMode)
	{
	case 0:		return _T("2") RED_MANA_TEXT;
	case 1:		return _T("2");
	default:	return RED_MANA_TEXT;
	}
}

LPCTSTR CGreatTrainHeistCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0:		return _T("Untap all creatures you control");
	case 1:		return _T("Creatures you control get +1/+0 and first strike");
	default:	return _T("Treasures for combat damage to target opponent");
	}
}

void CGreatTrainHeistCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	if (nMode == 0)
		OtjUntapCreatures(GetGame(), pAction->GetController());
	else if (nMode == 1)
		PumpCreatures(GetGame(), pAction->GetController(), 1, 0, CreatureKeyword::FirstStrike);
}

//____________________________________________________________________________
//
CMetamorphicBlastCard::CMetamorphicBlastCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Metamorphic Blast"), nID, TRUE)
{
	// Spree
	// + {1} - Until end of turn, target creature becomes a white Rabbit with base power and toughness 0/1.
	// + {3} - Target player draws two cards.
	// Partial: the first mode isn't implemented (the engine can't set the base power and toughness).
	AddSpreeSpells(BLUE_MANA_TEXT, 2);
}

LPCTSTR CMetamorphicBlastCard::GetModeCost(int nMode) const
{
	return nMode == 0 ? _T("1") : _T("3");
}

LPCTSTR CMetamorphicBlastCard::GetModeText(int nMode) const
{
	return nMode == 0 ? _T("Target creature becomes a 0/1 Rabbit") : _T("Target player draws two cards");
}

void CMetamorphicBlastCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CPlayer* pPlayer = GetGroupPlayer(group);
	if (nMode == 1 && pPlayer)
		DrawCards(GetGame(), pPlayer, 2);
}

//____________________________________________________________________________
//
CNeutralizetheGuardsCard::CNeutralizetheGuardsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Neutralize the Guards"), CardType::Instant, nID)
{
	// Creatures target opponent controls get -1/-1 until end of turn. Surveil 2.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("2") BLACK_MANA_TEXT,
			new FalseCardComparer, TRUE));
	MkmSetTargetOpponent(cpSpell->GetTargeting());
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNeutralizetheGuardsCard::BeforeShrink));
	AddSpell(cpSpell.GetPointer());
}

bool CNeutralizetheGuardsCard::BeforeShrink(CAbilityAction* pAction)
{
	CPlayer* pOpponent = OtjGetTargetPlayer(pAction);
	if (pOpponent)
		PumpCreatures(GetGame(), pOpponent, -1, -1);
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
COutlawsFuryCard::COutlawsFuryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Outlaws' Fury"), CardType::Instant, nID)
{
	// Creatures you control get +2/+0 until end of turn.
	AddInstant(this, _T("2") RED_MANA_TEXT, &COutlawsFuryCard::BeforePump);

	// If you control an outlaw, exile the top card of your library. Until the end of your next turn, you may play that card.
	// Not implemented: cards can't be played from exile (as Blazing Crescendo).
}

bool COutlawsFuryCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 2, 0);
	return true;
}

//____________________________________________________________________________
//
CPhantomInterferenceCard::CPhantomInterferenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Phantom Interference"), CardType::Instant, nID)
{
	// Spree (one spell for each combination of modes, as COtjSpreeBase; the counterspells are CCounterSpell)
	// + {3} - Create a 2/2 white Spirit creature token with flying.
	CGenericSpell* pSpirit = AddInstant(this, _T("3") BLUE_MANA_TEXT, &CPhantomInterferenceCard::BeforeSpirit);
	pSpirit->SetAbilityText(_T("Spree: Create a 2/2 white Spirit creature token with flying"));

	// + {1} - Counter target spell unless its controller pays {2}. (as Mana Leak)
	CCounterSpell* pCounter = AddCounterInstant(this, _T("1") BLUE_MANA_TEXT);
	pCounter->SetCanBeDenied();
	pCounter->GetDenialCost().SetManaCost(_T("2"));
	pCounter->SetMainSpell(FALSE);
	pCounter->SetAbilityText(_T("Spree: Counter target spell unless its controller pays {2}"));

	// Both modes
	CCounterSpell* pBoth = AddCounterInstant(this, _T("4") BLUE_MANA_TEXT);
	pBoth->SetCanBeDenied();
	pBoth->GetDenialCost().SetManaCost(_T("2"));
	pBoth->SetMainSpell(FALSE);
	pBoth->SetAbilityText(_T("Spree: Create a 2/2 Spirit + Counter target spell unless its controller pays {2}"));
	pBoth->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPhantomInterferenceCard::BeforeSpirit));
}

bool CPhantomInterferenceCard::BeforeSpirit(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_Z_TOKEN_NAME, SPIRIT_Z_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CQuickDrawCard::CQuickDrawCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Quick Draw"), CardType::Instant, nID)
{
	// Target creature you control gets +1/+1 and gains first strike until end of turn. Creatures target opponent controls lose first
	// strike and double strike until end of turn.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			RED_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new FalseCardComparer, TRUE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	MkmSetTargetOpponent(cpSpell->GetTargeting2());
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CQuickDrawCard::BeforePump));
	AddSpell(cpSpell.GetPointer());
}

bool CQuickDrawCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCreature = WoeTargetCard(pAction, 1);
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCreature, 1, 1, CreatureKeyword::FirstStrike);

	const CSubjectGroup* pGroup = WoeTargetGroup(pAction, 2);
	CPlayer* pOpponent = pGroup ? GetGroupPlayer(*pGroup) : NULL;
	if (!pOpponent)
		return false;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pOpponent, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pOther = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (!pOther)
			continue;
		CCreatureKeywordModifier pModifier;
		pModifier.GetModifier().SetToRemove(CreatureKeyword::FirstStrike | CreatureKeyword::DoubleStrike);
		pModifier.GetModifier().SetOneTurnOnly(TRUE);
		pModifier.ApplyTo(pOther);
	}
	return false;
}

//____________________________________________________________________________
//
CRustlerRampageCard::CRustlerRampageCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Rustler Rampage"), nID, TRUE)
{
	// Spree
	// + {1} - Untap all creatures target player controls.
	// + {1} - Target creature gains double strike until end of turn.
	AddSpreeSpells(WHITE_MANA_TEXT, 2);
}

LPCTSTR CRustlerRampageCard::GetModeCost(int nMode) const
{
	return _T("1");
}

LPCTSTR CRustlerRampageCard::GetModeText(int nMode) const
{
	return nMode == 0 ? _T("Untap all creatures target player controls") : _T("Target creature gains double strike");
}

CardComparer* CRustlerRampageCard::NewModeComparer(int nMode) const
{
	return nMode == 0 ? (CardComparer*)new FalseCardComparer : new AnyCreatureComparer;
}

void CRustlerRampageCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetDefaultCharacteristic(Characteristic::Positive);
}

void CRustlerRampageCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	if (nMode == 0)
	{
		CPlayer* pPlayer = GetGroupPlayer(group);
		if (pPlayer)
			OtjUntapCreatures(GetGame(), pPlayer);
	}
	else
		PumpCreature(GetGroupCard(group), 0, 0, CreatureKeyword::DoubleStrike);
}

//____________________________________________________________________________
//
CShoottheSheriffCard::CShoottheSheriffCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shoot the Sheriff"), CardType::Instant, nID)
{
	// Destroy target non-outlaw creature.
	AddDestroySpell(this, _T("1") BLACK_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new OutlawComparer())));
}

//____________________________________________________________________________
//
CSlickSequenceCard::CSlickSequenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Slick Sequence"), CardType::Instant, nID)
{
	// Slick Sequence deals 2 damage to any target. If you've cast another spell this turn, draw a card.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			BLUE_MANA_TEXT RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSlickSequenceCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CSlickSequenceCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	// (this spell is one of the spells cast this turn)
	if (pAction->GetController()->GetTurnCastedSpellCount() >= 2)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CSmugglersSurpriseCard::CSmugglersSurpriseCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Smuggler's Surprise"), nID, TRUE)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSmugglersSurpriseCard::OnSelected))
{
	// Spree
	// + {2} - Mill four cards. You may put up to two creature and/or land cards from among the milled cards into your hand.
	// + {4}{G} - You may put up to two creature cards from your hand onto the battlefield.
	// + {1} - Creatures you control with power 4 or greater gain hexproof and indestructible until end of turn.
	AddSpreeSpells(GREEN_MANA_TEXT, 3);
}

LPCTSTR CSmugglersSurpriseCard::GetModeCost(int nMode) const
{
	switch (nMode)
	{
	case 0:		return _T("2");
	case 1:		return _T("4") GREEN_MANA_TEXT;
	default:	return _T("1");
	}
}

LPCTSTR CSmugglersSurpriseCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0:		return _T("Mill four, up to two creature and/or land cards milled into your hand");
	case 1:		return _T("Up to two creature cards from your hand onto the battlefield");
	default:	return _T("Your creatures with power 4 or greater gain hexproof and indestructible");
	}
}

void CSmugglersSurpriseCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<SelectionEntry> entries;

	if (nMode == 0)
	{
		CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
		std::vector<CCard*> milled;
		for (int i = 0; i < 4 && i < pLibrary->GetSize(); ++i)
			milled.push_back(pLibrary->GetAt(pLibrary->GetSize() - 1 - i));
		Mill(pController, 4);

		for (size_t i = 0; i < milled.size(); ++i)
		{
			CCard* pCard = milled[i];
			if (pCard->GetZoneId() != ZoneId::Graveyard || (!pCard->GetCardType().IsCreature() && !pCard->GetCardType().IsLand()))
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		if (!entries.empty())
			m_Selection.AddSelectionRequest(entries, 0, 2, this, pController, 0);
	}
	else if (nMode == 1)
	{
		CZone* pHand = pController->GetZoneById(ZoneId::Hand);
		for (int i = 0; i < pHand->GetSize(); ++i)
		{
			CCard* pCard = pHand->GetAt(i);
			if (!pCard->GetCardType().IsCreature())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		if (!entries.empty())
			m_Selection.AddSelectionRequest(entries, 0, 2, this, pController, 1);
	}
	else
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pController, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
			if (pCreature && (int)pCreature->GetPower() >= 4)
				GainCardKeyword(pCreature, CardKeyword::Hexproof | CardKeyword::Indestructible);
		}
	}
}

void CSmugglersSurpriseCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (dwContext1 == 0 && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		else if (dwContext1 == 1 && pCard->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CSteerClearCard::CSteerClearCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Steer Clear"), CardType::Instant, nID)
{
	// Steer Clear deals 2 damage to target attacking or blocking creature. Steer Clear deals 4 damage to that creature instead if you
	// controlled a Mount as you cast this spell. (checked as it resolves)
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			WHITE_MANA_TEXT,
			new AttackingBlockingCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSteerClearCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CSteerClearCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		DealDamageToCreature(this, pCard, ControlsType(pAction->GetController(), CREATURE_TYPE(Mount)) ? 4 : 2);
	return false;
}

//____________________________________________________________________________
//
CTaketheFallCard::CTaketheFallCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Take the Fall"), CardType::Instant, nID)
{
	// Target creature gets -1/-0 until end of turn. It gets -4/-0 until end of turn instead if you control an outlaw. Draw a card.
	AddCreatureInstant(this, BLUE_MANA_TEXT, Characteristic::Negative, &CTaketheFallCard::BeforeShrink);
}

bool CTaketheFallCard::BeforeShrink(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		PumpCreature(pCard, OtjCountPermanents(pController, OutlawComparer()) > 0 ? -4 : -1, 0);
	DrawCards(GetGame(), pController, 1);
	return false;
}

//____________________________________________________________________________
//
CThisTownAintBigEnoughCard::CThisTownAintBigEnoughCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("This Town Ain't Big Enough"), CardType::Instant, nID)
{
	// Return up to two target nonland permanents to their owners' hands.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("4") BLUE_MANA_TEXT,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(0, 2);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThisTownAintBigEnoughCard::BeforeBounce));
	AddSpell(cpSpell.GetPointer());

	// This spell costs {3} less to cast if it targets a permanent you control. (a second version whose first target is a nonland
	// permanent you control)
	counted_ptr<CDoubleTargetSpell> cpCheaper(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			_T("1") BLUE_MANA_TEXT,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE, _T("")));
	cpCheaper->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpCheaper->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpCheaper->GetTargeting2()->SetSubjectCount(0, 1);
	cpCheaper->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpCheaper->SetMainSpell(FALSE);
	cpCheaper->SetAbilityText(_T("Costs {3} less (targets a permanent you control). Casts"));
	cpCheaper->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThisTownAintBigEnoughCard::BeforeBounce));
	AddSpell(cpCheaper.GetPointer());
}

bool CThisTownAintBigEnoughCard::BeforeBounce(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (pDoubleAction)
	{
		OtjBounceGroup(pDoubleAction->GetTargetGroup1());
		OtjBounceGroup(pDoubleAction->GetTargetGroup2());
		return false;
	}
	CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
	if (pTargetAction)
		OtjBounceGroup(pTargetAction->GetTargetGroup());
	return false;
}

//____________________________________________________________________________
//
CThreeStepsAheadCard::CThreeStepsAheadCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Three Steps Ahead"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CThreeStepsAheadCard::OnSelected))
{
	// Spree (one spell for each combination of modes, as COtjSpreeBase; the ones with the first mode are CCounterSpell, and with it
	// the artifact or creature to copy is chosen as it resolves)
	// + {1}{U} - Counter target spell.
	// + {3} - Create a token that's a copy of target artifact or creature you control.
	// + {2} - Draw two cards, then discard a card.
	for (int nMask = 1; nMask < 8; ++nMask)
		AddModes(nMask);
}

CSpell* CThreeStepsAheadCard::AddModes(int nMask)
{
	int nGeneric = ((nMask & 1) ? 1 : 0) + ((nMask & 2) ? 3 : 0) + ((nMask & 4) ? 2 : 0);
	CString strCost;
	strCost.Format(_T("%d"), nGeneric);
	strCost += BLUE_MANA_TEXT;
	if (nMask & 1)
		strCost += BLUE_MANA_TEXT;

	CString strText(_T("Spree: "));
	if (nMask & 1)
		strText += _T("Counter target spell. ");
	if (nMask & 2)
		strText += _T("Copy an artifact or creature you control. ");
	if (nMask & 4)
		strText += _T("Draw two cards, then discard a card.");

	CSpell* pSpell = NULL;
	if (nMask & 1)
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, (LPCTSTR)strCost, new TrueCardComparer));
		pSpell = cpSpell.GetPointer();
		AddSpell(pSpell);
	}
	else if (nMask & 2)
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, (LPCTSTR)strCost,
				NewArtifactOrCreatureComparer(), FALSE));
		cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		pSpell = cpSpell.GetPointer();
		AddSpell(pSpell);
	}
	else
	{
		counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Instant, (LPCTSTR)strCost));
		pSpell = cpSpell.GetPointer();
		AddSpell(pSpell);
	}

	pSpell->SetAbilityText(strText);
	pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThreeStepsAheadCard::BeforeModes));
	if (nMask != 1)
		pSpell->SetMainSpell(FALSE);
	m_Modes.push_back(std::make_pair((const CAbility*)pSpell, nMask));
	return pSpell;
}

bool CThreeStepsAheadCard::BeforeModes(CAbilityAction* pAction)
{
	int nMask = 0;
	for (size_t i = 0; i < m_Modes.size(); ++i)
		if (m_Modes[i].first == pAction->GetAbility())
			nMask = m_Modes[i].second;

	CPlayer* pController = pAction->GetController();
	if (nMask & 2)
	{
		if (nMask & 1)
		{
			// The artifact or creature to copy, chosen as it resolves
			CCountedCardContainer cards;
			GetAllPermanents(GetGame(), CardTypeComparer(CardType::Artifact | CardType::Creature, false), cards);
			std::vector<SelectionEntry> entries;
			for (int i = 0; i < cards.GetSize(); ++i)
			{
				if (cards.GetAt(i)->GetController() != pController)
					continue;
				SelectionEntry entry;
				entry.dwContext = (DWORD)cards.GetAt(i);
				entry.cpAssociatedCard = cards.GetAt(i);
				entry.strText.Format(_T("Create a token that's a copy of %s"), cards.GetAt(i)->GetCardName(TRUE));
				entries.push_back(entry);
			}
			if (!entries.empty())
				m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
		}
		else
		{
			CCard* pCard = GetFirstCardTarget(pAction);
			if (pCard)
				CCardCopyModifier(GetGame(), this).ApplyTo(pCard);
		}
	}
	if (nMask & 4)
	{
		DrawCards(GetGame(), pController, 2);
		DiscardCards(GetGame(), pController, 1);
	}

	// The counterspell versions go on to counter the target spell
	return (nMask & 1) != 0;
}

void CThreeStepsAheadCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			CCardCopyModifier(GetGame(), this).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CThunderSalvoCard::CThunderSalvoCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Thunder Salvo"), CardType::Instant, nID)
{
	// Thunder Salvo deals X damage to target creature, where X is 2 plus the number of other spells you've cast this turn.
	AddCreatureInstant(this, _T("1") RED_MANA_TEXT, Characteristic::Negative, &CThunderSalvoCard::BeforeDamage);
}

bool CThunderSalvoCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;
	// (this spell is one of the spells cast this turn)
	int nOthers = pAction->GetController()->GetTurnCastedSpellCount() - 1;
	DealDamageToCreature(this, pCard, 2 + (nOthers > 0 ? nOthers : 0));
	return false;
}

//____________________________________________________________________________
//
CTrashtheTownCard::CTrashtheTownCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Trash the Town"), nID, TRUE)
{
	// Spree
	// + {2} - Put two +1/+1 counters on target creature.
	// + {1} - Target creature gains trample until end of turn.
	// + {1} - Until end of turn, target creature gains "Whenever this creature deals combat damage to a player, draw two cards."
	// Partial: the third mode isn't implemented (abilities can't be given to other cards).
	AddSpreeSpells(GREEN_MANA_TEXT, 3);
}

LPCTSTR CTrashtheTownCard::GetModeCost(int nMode) const
{
	return nMode == 0 ? _T("2") : _T("1");
}

LPCTSTR CTrashtheTownCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0:		return _T("Two +1/+1 counters on target creature");
	case 1:		return _T("Target creature gains trample");
	default:	return _T("Target creature gains \"combat damage to a player: draw two cards\"");
	}
}

CardComparer* CTrashtheTownCard::NewModeComparer(int nMode) const
{
	return new AnyCreatureComparer;
}

void CTrashtheTownCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetDefaultCharacteristic(Characteristic::Positive);
}

void CTrashtheTownCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CCard* pCard = GetGroupCard(group);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	if (nMode == 0)
		AddPlusCounter(pCard, 2);
	else if (nMode == 1)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Trample);
}

//____________________________________________________________________________
//
CTrickShotCard::CTrickShotCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Trick Shot"), CardType::Instant, nID)
{
	// Trick Shot deals 6 damage to target creature and 2 damage to up to one other target creature token.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			_T("4") RED_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Token, false)), FALSE, _T("")));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTrickShotCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CTrickShotCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pFirst = WoeTargetCard(pAction, 1);
	CCard* pSecond = WoeTargetCard(pAction, 2);
	if (pFirst && pFirst->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pFirst, 6);
	if (pSecond && pSecond != pFirst && pSecond->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pSecond, 2);
	return false;
}

//____________________________________________________________________________
//
CUnfortunateAccidentCard::CUnfortunateAccidentCard(CGame* pGame, UINT nID)
	: COtjSpreeBase(pGame, _T("Unfortunate Accident"), nID, TRUE)
{
	// Spree
	// + {2}{B} - Destroy target creature.
	// + {1} - Create a 1/1 red Mercenary creature token with "{T}: Target creature you control gets +1/+0 until end of turn. Activate
	//   only as a sorcery."
	AddSpreeSpells(BLACK_MANA_TEXT, 2);
}

LPCTSTR CUnfortunateAccidentCard::GetModeCost(int nMode) const
{
	return nMode == 0 ? _T("2") BLACK_MANA_TEXT : _T("1");
}

LPCTSTR CUnfortunateAccidentCard::GetModeText(int nMode) const
{
	return nMode == 0 ? _T("Destroy target creature") : _T("Create a 1/1 Mercenary token");
}

CardComparer* CUnfortunateAccidentCard::NewModeComparer(int nMode) const
{
	return new AnyCreatureComparer;
}

void CUnfortunateAccidentCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetDefaultCharacteristic(Characteristic::Negative);
}

void CUnfortunateAccidentCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	if (nMode == 0)
	{
		CCard* pCard = GetGroupCard(group);
		if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(pCard, pAction->GetController());
	}
	else
		OtjCreateMercenaries(GetGame(), pAction->GetController(), 1);
}

//____________________________________________________________________________
//
#define SHEEP_A_TOKEN_NAME						_T("Sheep (A)")
#define SHEEP_A_TOKEN_ID						55308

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

//____________________________________________________________________________
//
CArmoredArmadilloCard::CArmoredArmadilloCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Armored Armadillo"), CardType::Creature, CREATURE_TYPE(Armadillo), nID,
		WHITE_MANA_TEXT, Power(0), Life(4))
	, m_Ward(this)
{
	// Ward {1}
	m_Ward.SetManaCost(_T("1"));

	// {3}{W}: This creature gets +X/+0 until end of turn, where X is its toughness.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") WHITE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("This creature gets +X/+0 (X: its toughness). Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArmoredArmadilloCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CArmoredArmadilloCard::BeforePump(CAbilityAction* pAction)
{
	int nToughness = GET_INTEGER(GetToughness());
	if (nToughness > 0)
		PumpCreature(this, nToughness, 0);
	return true;
}

//____________________________________________________________________________
//
CBoundingFelidarCard::CBoundingFelidarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bounding Felidar"), CardType::Creature, CREATURE_TYPE3(Cat, Beast, Mount), nID,
		_T("5") WHITE_MANA_TEXT, Power(4), Life(7))
	, m_Saddle(this)
{
	// Whenever this creature attacks while saddled, put a +1/+1 counter on each other creature you control. You gain 1 life for
	// each of those creatures.
	OtjAddSaddledAttackTrigger(this, &CBoundingFelidarCard::SetSaddledContext, &CBoundingFelidarCard::BeforeCounters);

	// Saddle 2
	m_Saddle.AddSaddleAbility(2);
}

bool CBoundingFelidarCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CBoundingFelidarCard::BeforeCounters(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	int nCount = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		if (creatures.GetAt(i) == this)
			continue;
		AddPlusCounter(creatures.GetAt(i), 1);
		++nCount;
	}
	if (nCount > 0)
		GainLife(this, pController, nCount);
	return true;
}

//____________________________________________________________________________
//
CBridledBighornCard::CBridledBighornCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bridled Bighorn"), CardType::Creature, CREATURE_TYPE2(Sheep, Mount), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(4))
	, m_Saddle(this)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature attacks while saddled, create a 1/1 white Sheep creature token.
	OtjAddSaddledAttackTrigger(this, &CBridledBighornCard::SetSaddledContext, &CBridledBighornCard::BeforeSheep);

	// Saddle 2
	m_Saddle.AddSaddleAbility(2);
}

bool CBridledBighornCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CBridledBighornCard::BeforeSheep(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SHEEP_A_TOKEN_NAME, SHEEP_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CClaimJumperCard::CClaimJumperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Claim Jumper"), CardType::Creature, CREATURE_TYPE2(Rabbit, Mercenary), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
	, m_PlainsFilter(_T("a Plains card"), _T("Plains cards"), new CardTypeComparer(CardType::Plains, false))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, if an opponent controls more lands than you, you may search your library for a Plains card and put
	// it onto the battlefield tapped. Then if an opponent controls more lands than you, repeat this process once. If you search
	// your library this way, shuffle. (one search for up to two Plains: one, or two if the difference is two or more)
	AddEnterTrigger(this, &CClaimJumperCard::BeforeSearch);
}

bool CClaimJumperCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nYours = LciCountLands(pController);
	int nMost = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pController && LciCountLands(pPlayer) > nMost)
			nMost = LciCountLands(pPlayer);
	}
	int nCount = nMost - nYours;
	if (nCount > 2)
		nCount = 2;
	if (nCount > 0)
		SearchToBattlefield(GetGame(), pController, nCount, &m_PlainsFilter, TRUE);
	return true;
}

//____________________________________________________________________________
//
CDustAnimusCard::CDustAnimusCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Dust Animus"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_Plot(this)
	, m_cpListener(VAR_NAME(m_cpListener), CardMovementEventSource::Listener::EventCallback(this, &CDustAnimusCard::OnZoneChanged))
{
	// If you control five or more untapped lands, this creature enters with two +1/+1 counters and a lifelink counter on it. (as
	// Golgari Raiders: a listener of its movements)
	GetMovedEventSource()->AddListener(m_cpListener.GetPointer());

	// Plot {1}{W}
	m_Plot.AddPlot(_T("1") WHITE_MANA_TEXT);
}

void CDustAnimusCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone || pFromZone->GetZoneId() == ZoneId::Battlefield ||
		pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	if (OtjCountUntappedLands(GetController()) >= 5)
	{
		AddPlusCounter(this, 2);
		CCardCounterModifier(LIFELINK_COUNTER, +1).ApplyTo(this);
	}
}

//____________________________________________________________________________
//
CFortuneLoyalSteedCard::CFortuneLoyalSteedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fortune, Loyal Steed"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Beast, Mount), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(4))
	, m_Saddle(this)
{
	// When Fortune enters, scry 2.
	AddEnterTrigger(this, &CFortuneLoyalSteedCard::BeforeScry);

	// Whenever Fortune attacks while saddled, at end of combat, exile it and up to one creature that saddled it this turn, then
	// return those cards to the battlefield under their owner's control.
	// Not implemented: a delayed trigger at end of combat.

	// Saddle 1
	m_Saddle.AddSaddleAbility(1);
}

bool CFortuneLoyalSteedCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFrontierSeekerCard::CFrontierSeekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frontier Seeker"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
	, m_MountOrPlainsFilter(_T("a Mount creature card or a Plains card"), _T("Mount creature cards or Plains cards"),
		new OrCardComparer(
			new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new CreatureTypeComparer(CREATURE_TYPE(Mount), false)),
			new CardTypeComparer(CardType::Plains, false)))
{
	// When this creature enters, look at the top five cards of your library. You may reveal a Mount creature card or a Plains card
	// from among them and put it into your hand. Put the rest on the bottom of your library in a random order.
	AddEnterTrigger(this, &CFrontierSeekerCard::BeforeLook);
}

bool CFrontierSeekerCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 5, 0, 1, &m_MountOrPlainsFilter);
	return true;
}

//____________________________________________________________________________
//
CHolyCowCard::CHolyCowCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Holy Cow"), CardType::Creature, CREATURE_TYPE2(Ox, Angel), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, you gain 2 life and scry 1.
	AddEnterTrigger(this, &CHolyCowCard::BeforeLife);
}

bool CHolyCowCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CInventiveWingsmithCard::CInventiveWingsmithCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Inventive Wingsmith"), CardType::Creature, CREATURE_TYPE2(Dwarf, Artificer), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(4))
{
	// At the beginning of your end step, if you haven't cast a spell from your hand this turn and this creature doesn't have a flying
	// counter on it, put a flying counter on it.
	// Partial: "if you haven't cast a spell this turn" (the engine doesn't keep where the spells were cast from).
	AddStepTrigger(this, NodeId::EndStep, false, &CInventiveWingsmithCard::SetEndContext, &CInventiveWingsmithCard::BeforeCounter);
}

bool CInventiveWingsmithCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController() && GetController()->GetTurnCastedSpellCount() == 0 && CountCounters(this, FLYING_COUNTER) == 0;
}

bool CInventiveWingsmithCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && CountCounters(this, FLYING_COUNTER) == 0)
		CCardCounterModifier(FLYING_COUNTER, +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CNurturingPixieCard::CNurturingPixieCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Nurturing Pixie"), CardType::Creature, CREATURE_TYPE2(Faerie, Rogue), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, return up to one target non-Faerie, nonland permanent you control to its owner's hand. If a
	// permanent was returned this way, put a +1/+1 counter on this creature.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CNurturingPixieCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
		new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Faerie), false))));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CNurturingPixieCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	BounceCreature(pCard);
	if (pCard->GetZoneId() != ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return false;
}

//____________________________________________________________________________
//
COmenportVigilanteCard::COmenportVigilanteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Omenport Vigilante"), CardType::Creature, CREATURE_TYPE2(Human, Mercenary), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// This creature has double strike as long as you've committed a crime this turn.
	// Partial: it gains double strike until end of turn whenever you commit a crime while it's on the battlefield.
	OtjAddCrimeTrigger(this, &COmenportVigilanteCard::BeforeDoubleStrike);
}

bool COmenportVigilanteCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::DoubleStrike);
	return true;
}

//____________________________________________________________________________
//
COutlawMedicCard::COutlawMedicCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Outlaw Medic"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(3))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature dies, draw a card.
	AddDiesTrigger(this, &COutlawMedicCard::BeforeDraw);
}

bool COutlawMedicCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CPrairieDogCard::CPrairieDogCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Prairie Dog"), CardType::Creature, CREATURE_TYPE(Squirrel), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// At the beginning of your end step, if you haven't cast a spell from your hand this turn, put a +1/+1 counter on this creature.
	// Partial: "if you haven't cast a spell this turn" (the engine doesn't keep where the spells were cast from).
	AddStepTrigger(this, NodeId::EndStep, false, &CPrairieDogCard::SetEndContext, &CPrairieDogCard::BeforeCounter);

	// {4}{W}: Until end of turn, if you would put one or more +1/+1 counters on a creature you control, put that many plus one
	// +1/+1 counters on it instead.
	// Not implemented: the engine has no replacement effects on counters.
}

bool CPrairieDogCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController() && GetController()->GetTurnCastedSpellCount() == 0;
}

bool CPrairieDogCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CProsperityTycoonCard::CProsperityTycoonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Prosperity Tycoon"), CardType::Creature, CREATURE_TYPE2(Human, Noble), nID,
		_T("3") WHITE_MANA_TEXT, Power(4), Life(2))
	, m_TokenFilter(_T("a token"), _T("tokens"), new CardTypeComparer(CardType::Token, false))
{
	// When this creature enters, create a 1/1 red Mercenary creature token with "{T}: Target creature you control gets +1/+0 until
	// end of turn. Activate only as a sorcery."
	AddEnterTrigger(this, &CProsperityTycoonCard::BeforeMercenary);

	// {2}, Sacrifice a token: This creature gains indestructible until end of turn. Tap it.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_TokenFilter);
	cpAbility->SetAbilityText(_T("This creature gains indestructible. Tap it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CProsperityTycoonCard::BeforeIndestructible));
	AddAbility(cpAbility.GetPointer());
}

bool CProsperityTycoonCard::BeforeMercenary(CAbilityAction* pAction)
{
	OtjCreateMercenaries(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CProsperityTycoonCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	GainCardKeyword(this, CardKeyword::Indestructible);
	if (!GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CShepherdoftheCloudsCard::CShepherdoftheCloudsCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Shepherd of the Clouds"), CardType::Creature, CREATURE_TYPE(Pegasus), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, return target permanent card with mana value 3 or less from your graveyard to your hand. Return that
	// card to the battlefield instead if you control a Mount.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CShepherdoftheCloudsCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(
		new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)),
		new ConvertedManaCostComparer<std::less_equal<int> >(3)));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CShepherdoftheCloudsCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	CPlayer* pController = pAction->GetController();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	if (ControlsType(pController, CREATURE_TYPE(Mount)))
		LciReturnFromGraveyard(pCard, pController, FALSE);
	else
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSheriffofSafePassageCard::CSheriffofSafePassageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sheriff of Safe Passage"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") WHITE_MANA_TEXT, Power(0), Life(0))
	, m_Plot(this)
	, m_cpListener(VAR_NAME(m_cpListener),
		CardMovementEventSource::Listener::EventCallback(this, &CSheriffofSafePassageCard::OnZoneChanged))
{
	// This creature enters with a +1/+1 counter on it plus an additional +1/+1 counter on it for each other creature you control.
	// (as Golgari Raiders: a listener of its movements)
	GetMovedEventSource()->AddListener(m_cpListener.GetPointer());

	// Plot {1}{W}
	m_Plot.AddPlot(_T("1") WHITE_MANA_TEXT);
}

void CSheriffofSafePassageCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer,
	MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone || pFromZone->GetZoneId() == ZoneId::Battlefield ||
		pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), GetController(), TRUE, creatures);
	int nOthers = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i) != this)
			++nOthers;
	AddPlusCounter(this, 1 + nOthers);
}

//____________________________________________________________________________
//
CStagecoachSecurityCard::CStagecoachSecurityCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stagecoach Security"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(5))
	, m_Plot(this)
{
	// When this creature enters, creatures you control get +1/+1 and gain vigilance until end of turn.
	AddEnterTrigger(this, &CStagecoachSecurityCard::BeforePump);

	// Plot {3}{W}
	m_Plot.AddPlot(_T("3") WHITE_MANA_TEXT);
}

bool CStagecoachSecurityCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1, CreatureKeyword::Vigilance);
	return true;
}

//____________________________________________________________________________
//
CSterlingKeykeeperCard::CSterlingKeykeeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sterling Keykeeper"), CardType::Creature, CREATURE_TYPE2(Human, Mercenary), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// {2}, {T}: Tap target non-Mount creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"),
			new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Mount), false))),
			FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Tap target non-Mount creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSterlingKeykeeperCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CSterlingKeykeeperCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard && !pCard->GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSterlingSupplierCard::CSterlingSupplierCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Sterling Supplier"), CardType::Creature, CREATURE_TYPE2(Bird, Soldier), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, put a +1/+1 counter on another target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSterlingSupplierCard::BeforeCounter, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CSterlingSupplierCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CTrainedArynxCard::CTrainedArynxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Trained Arynx"), CardType::Creature, CREATURE_TYPE3(Cat, Beast, Mount), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
	, m_Saddle(this)
{
	// Whenever this creature attacks while saddled, it gains first strike until end of turn. Scry 1.
	OtjAddSaddledAttackTrigger(this, &CTrainedArynxCard::SetSaddledContext, &CTrainedArynxCard::BeforeFirstStrike);

	// Saddle 2
	m_Saddle.AddSaddleAbility(2);
}

bool CTrainedArynxCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CTrainedArynxCard::BeforeFirstStrike(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 0, CreatureKeyword::FirstStrike);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CVengefulTownsfolkCard::CVengefulTownsfolkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vengeful Townsfolk"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Whenever one or more other creatures you control die, put a +1/+1 counter on this creature.
	// Partial: it triggers for each creature (the engine has no "one or more" batch).
	AddAnotherCreatureDiesTrigger(this, &CVengefulTownsfolkCard::SetDiesContext, &CVengefulTownsfolkCard::BeforeCounter);
}

bool CVengefulTownsfolkCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this;
}

bool CVengefulTownsfolkCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CWantedGriffinCard::CWantedGriffinCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Wanted Griffin"), CardType::Creature, CREATURE_TYPE(Griffin), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature dies, create a 1/1 red Mercenary creature token with "{T}: Target creature you control gets +1/+0 until end
	// of turn. Activate only as a sorcery."
	AddDiesTrigger(this, &CWantedGriffinCard::BeforeMercenary);
}

bool CWantedGriffinCard::BeforeMercenary(CAbilityAction* pAction)
{
	OtjCreateMercenaries(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAloeAlchemistCard::CAloeAlchemistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Aloe Alchemist"), CardType::Creature, CREATURE_TYPE2(Plant, Warlock), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(2))
	, m_Plot(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this card becomes plotted, target creature gets +3/+2 and gains trample until end of turn. (PLOT_TRIGGER_ID, in exile)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(PLOT_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Exile);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAloeAlchemistCard::BeforePump));
	AddAbility(cpAbility.GetPointer());

	// Plot {1}{G}
	m_Plot.AddPlot(_T("1") GREEN_MANA_TEXT);
}

bool CAloeAlchemistCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 3, 2, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CAnkleBiterCard::CAnkleBiterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ankle Biter"), CardType::Creature, CREATURE_TYPE(Snake), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);
}

//____________________________________________________________________________
//
CBeastbondOutcasterCard::CBeastbondOutcasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Beastbond Outcaster"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Plot(this)
{
	// When this creature enters, if you control a creature with power 4 or greater, draw a card. (checked as it resolves)
	AddEnterTrigger(this, &CBeastbondOutcasterCard::BeforeDraw);

	// Plot {1}{G}
	m_Plot.AddPlot(_T("1") GREEN_MANA_TEXT);
}

bool CBeastbondOutcasterCard::BeforeDraw(CAbilityAction* pAction)
{
	if (ControlsPowerFourCreature(pAction->GetController()))
		DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBristlepackSentryCard::CBristlepackSentryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bristlepack Sentry"), CardType::Creature, CREATURE_TYPE2(Plant, Wolf), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// As long as you control a creature with power 4 or greater, this creature can attack as though it didn't have defender.
	// Not implemented: the engine can't make defender conditional.
}

//____________________________________________________________________________
//
CBristlyBillSpineSowerCard::CBristlyBillSpineSowerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bristly Bill, Spine Sower"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Plant, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Landfall - Whenever a land you control enters, put a +1/+1 counter on target creature.
	AddLandfallTargetTrigger(this, &CBristlyBillSpineSowerCard::BeforeCounter, Characteristic::Positive);

	// {3}{G}{G}: Double the number of +1/+1 counters on each creature you control.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Double the +1/+1 counters on each creature you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBristlyBillSpineSowerCard::BeforeDouble));
	AddAbility(cpAbility.GetPointer());
}

bool CBristlyBillSpineSowerCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

bool CBristlyBillSpineSowerCard::BeforeDouble(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		DoublePlusCounters(creatures.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CCactarantulaCard::CCactarantulaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cactarantula"), CardType::Creature, CREATURE_TYPE2(Plant, Spider), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(5))
{
	// This spell costs {1} less to cast if you control a Desert. (a second version, as the Blitz spell of CSncBlitzSupport)
	counted_ptr<CGenericSpell> cpCheaper(
		::CreateObject<CGenericSpell>(this, AbilityType::Creature, _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpCheaper->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpCheaper->SetMainSpell(FALSE);
	cpCheaper->SetAbilityText(_T("Costs {1} less (you control a Desert). Casts"));
	AddPlayableIf(this, cpCheaper.GetPointer(), &CCactarantulaCard::ControlsDesert);
	AddSpell(cpCheaper.GetPointer());

	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever this creature becomes the target of a spell or ability an opponent controls, you may draw a card. (as Battle
	// Mammoth)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, TRUE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCactarantulaCard::SetTargetedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCactarantulaCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

BOOL CCactarantulaCard::ControlsDesert(BOOL bIncludeTricks)
{
	return OtjControlsDesert(GetController());
}

bool CCactarantulaCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	return pCard == this && GetZoneId() == ZoneId::Battlefield && pPlayer && pPlayer != GetController();
}

bool CCactarantulaCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CColossalRattlewurmCard::CColossalRattlewurmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Colossal Rattlewurm"), CardType::Creature, CREATURE_TYPE(Wurm), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(5))
	, m_SelfFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
	, m_DesertFilter(_T("a Desert card"), _T("Desert cards"), new CardTypeComparer(CardType::Desert, false))
{
	// Colossal Rattlewurm has flash as long as you control a Desert.
	// Not implemented: the engine has no conditional flash for a creature spell.

	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// {1}{G}, Exile this card from your graveyard: Search your library for a Desert card, put it onto the battlefield tapped, then
	// shuffle. (the exile cost as Valiant Veteran)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") GREEN_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
	cpAbility->SetAbilityText(_T("Search for a Desert card and put it onto the battlefield tapped. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CColossalRattlewurmCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CColossalRattlewurmCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_DesertFilter, TRUE);
	return true;
}

//____________________________________________________________________________
//
CDroverGrizzlyCard::CDroverGrizzlyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Drover Grizzly"), CardType::Creature, CREATURE_TYPE2(Bear, Mount), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(2))
	, m_Saddle(this)
{
	// Whenever this creature attacks while saddled, creatures you control gain trample until end of turn.
	OtjAddSaddledAttackTrigger(this, &CDroverGrizzlyCard::SetSaddledContext, &CDroverGrizzlyCard::BeforeTrample);

	// Saddle 1
	m_Saddle.AddSaddleAbility(1);
}

bool CDroverGrizzlyCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CDroverGrizzlyCard::BeforeTrample(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 0, 0, CreatureKeyword::Trample);
	return true;
}

//____________________________________________________________________________
//
CFreestriderCommandoCard::CFreestriderCommandoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Freestrider Commando"), CardType::Creature, CREATURE_TYPE2(Centaur, Mercenary), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Plot(this)
	, m_cpListener(VAR_NAME(m_cpListener),
		CardMovementEventSource::Listener::EventCallback(this, &CFreestriderCommandoCard::OnZoneChanged))
{
	// This creature enters with two +1/+1 counters on it if it wasn't cast or no mana was spent to cast it. (a listener of its
	// movements, as Golgari Raiders; "no mana spent": cast plotted)
	GetMovedEventSource()->AddListener(m_cpListener.GetPointer());

	// Plot {3}{G}
	m_Plot.AddPlot(_T("3") GREEN_MANA_TEXT);
}

void CFreestriderCommandoCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone || pFromZone->GetZoneId() == ZoneId::Battlefield ||
		pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	if (moveType != MoveType::Cast || m_Plot.IsCastPlotted())
		AddPlusCounter(this, 2);
}

//____________________________________________________________________________
//
CFreestriderLookoutCard::CFreestriderLookoutCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Freestrider Lookout"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CFreestriderLookoutCard::OnSelected))
	, m_nCrimeTurn(-1)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever you commit a crime, look at the top five cards of your library. You may put a land card from among them onto the
	// battlefield tapped. Put the rest on the bottom of your library in a random order. This ability triggers only once each turn.
	OtjAddCrimeTrigger(this, &CFreestriderLookoutCard::BeforeLook);
}

bool CFreestriderLookoutCard::BeforeLook(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || !OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn))
		return true;

	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	m_Looked.clear();
	for (int i = 0; i < 5 && i < pLibrary->GetSize(); ++i)
		m_Looked.push_back(pLibrary->GetAt(pLibrary->GetSize() - 1 - i));

	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < m_Looked.size(); ++i)
	{
		if (!m_Looked[i]->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)m_Looked[i];
		entry.cpAssociatedCard = m_Looked[i];
		entry.strText.Format(_T("Put %s onto the battlefield tapped"), m_Looked[i]->GetCardName(TRUE));
		entries.push_back(entry);
	}

	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	else
	{
		std::vector<SelectionEntry> none;
		OnSelected(none, 0, pController, 0, 0, 0, 0, 0);
	}
	return true;
}

void CFreestriderLookoutCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Library)
			continue;
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer);
		pModifier.SetTapped(TRUE);
		pModifier.ApplyTo(pCard);
	}

	// The rest on the bottom in a random order
	CCountedCardContainer rest;
	for (size_t i = 0; i < m_Looked.size(); ++i)
		if (m_Looked[i]->GetZoneId() == ZoneId::Library)
			rest.AddCard(m_Looked[i], CardPlacement::Top);
	m_Looked.clear();
	if (rest.GetSize() > 0)
		PutOnBottomRandomly(pSelectionPlayer, rest);
}

//____________________________________________________________________________
//
CGiantBeaverCard::CGiantBeaverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Giant Beaver"), CardType::Creature, CREATURE_TYPE2(Beaver, Mount), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(4))
	, m_Saddle(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGiantBeaverCard::OnSelected))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature attacks while saddled, put a +1/+1 counter on target creature that saddled it this turn.
	// Partial: the creature is chosen as it resolves (it isn't a target).
	OtjAddSaddledAttackTrigger(this, &CGiantBeaverCard::SetSaddledContext, &CGiantBeaverCard::BeforeCounter);

	// Saddle 3
	m_Saddle.AddSaddleAbility(3);
}

bool CGiantBeaverCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CGiantBeaverCard::BeforeCounter(CAbilityAction* pAction)
{
	std::vector<CCard*> saddlers;
	m_Saddle.GetSaddlers(saddlers);
	if (saddlers.empty())
		return true;
	if (saddlers.size() == 1)
	{
		AddPlusCounter(saddlers[0], 1);
		return true;
	}

	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < saddlers.size(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)saddlers[i];
		entry.cpAssociatedCard = saddlers[i];
		entry.strText.Format(_T("Put a +1/+1 counter on %s"), saddlers[i]->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CGiantBeaverCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && ((CCard*)it->dwContext)->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter((CCard*)it->dwContext, 1);
}

//____________________________________________________________________________
//
CGoldveinHydraCard::CGoldveinHydraCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goldvein Hydra"), CardType::Creature, CREATURE_TYPE(Hydra), nID,
		GREEN_MANA_TEXT, Power(0), Life(0))
	, m_cpListener(VAR_NAME(m_cpListener), CardMovementEventSource::Listener::EventCallback(this, &CGoldveinHydraCard::OnZoneChanged))
{
	// Vigilance, trample, haste
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// {X}{G}. This creature enters with X +1/+1 counters on it. (as Hooded Hydra)
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	GetMovedEventSource()->AddListener(m_cpListener.GetPointer());

	// When this creature dies, create a number of tapped Treasure tokens equal to its power.
	// Partial: its power is the X it was cast with (the creature in the graveyard doesn't keep its counters).
	AddDiesTrigger(this, &CGoldveinHydraCard::BeforeTreasures);
}

void CGoldveinHydraCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this || moveType != MoveType::Cast)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;
	int nX = GetLastCastingCostConfigEntry().GetExtraValue();
	if (nX > 0)
		AddPlusCounter(this, nX);
}

bool CGoldveinHydraCard::BeforeTreasures(CAbilityAction* pAction)
{
	int nX = GetLastCastingCostConfigEntry().GetExtraValue();
	if (nX < 0)
		nX = -nX;
	OtjCreateTappedTreasures(GetGame(), pAction->GetController(), nX);
	return true;
}

//____________________________________________________________________________
//
CHardbristleBanditCard::CHardbristleBanditCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hardbristle Bandit"), CardType::Creature, CREATURE_TYPE2(Plant, Rogue), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
	, m_nCrimeTurn(-1)
{
	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// Whenever you commit a crime, untap this creature. This ability triggers only once each turn.
	OtjAddCrimeTrigger(this, &CHardbristleBanditCard::BeforeUntap);
}

bool CHardbristleBanditCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn) && GetOrientation()->IsTapped())
		CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CIntrepidStablemasterCard::CIntrepidStablemasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Intrepid Stablemaster"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {T}: Add {G}.
	AddTapManaAbility(this, GREEN_MANA_TEXT);

	// {T}: Add two mana of any one color. Spend this mana only to cast Mount or Vehicle spells.
	// Not implemented: the engine can't restrict how mana is spent.
}

//____________________________________________________________________________
//
COrneryTumblewaggCard::COrneryTumblewaggCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ornery Tumblewagg"), CardType::Creature, CREATURE_TYPE2(Brushwagg, Mount), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_Saddle(this)
{
	// At the beginning of combat on your turn, put a +1/+1 counter on target creature.
	AddStepTargetTrigger<COrneryTumblewaggCard>(this, NodeId::BeginningOfCombatStep, NULL, &COrneryTumblewaggCard::BeforeCounter,
		Characteristic::Positive);

	// Whenever this creature attacks while saddled, double the number of +1/+1 counters on target creature.
	OtjAddSaddledAttackTargetTrigger(this, &COrneryTumblewaggCard::SetSaddledContext, &COrneryTumblewaggCard::BeforeDouble,
		Characteristic::Positive);

	// Saddle 2
	m_Saddle.AddSaddleAbility(2);
}

bool COrneryTumblewaggCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

bool COrneryTumblewaggCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool COrneryTumblewaggCard::BeforeDouble(CAbilityAction* pAction)
{
	DoublePlusCounters(pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
COutcasterGreenbladeCard::COutcasterGreenbladeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Outcaster Greenblade"), CardType::Creature, CREATURE_TYPE2(Human, Mercenary), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(2))
	, m_BasicOrDesertFilter(_T("a basic land card or a Desert card"), _T("basic land cards or Desert cards"),
		OtjNewBasicOrDesertComparer())
{
	// When this creature enters, search your library for a basic land card or a Desert card, reveal it, put it into your hand, then
	// shuffle.
	AddEnterTrigger(this, &COutcasterGreenbladeCard::BeforeSearch);

	// This creature gets +1/+1 for each Desert you control. (as Grim Strider)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
			ZoneId::Battlefield,
			new CardTypeComparer(CardType::Desert, false)));
	AddAbility(cpAbility.GetPointer());
}

bool COutcasterGreenbladeCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_BasicOrDesertFilter);
	return true;
}

//____________________________________________________________________________
//
COutcasterTrailblazerCard::COutcasterTrailblazerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Outcaster Trailblazer"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(2))
	, m_Plot(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &COutcasterTrailblazerCard::OnSelected))
{
	// When this creature enters, add one mana of any color.
	AddEnterTrigger(this, &COutcasterTrailblazerCard::BeforeMana);

	// Whenever another creature you control with power 4 or greater enters, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COutcasterTrailblazerCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COutcasterTrailblazerCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());

	// Plot {2}{G}
	m_Plot.AddPlot(_T("2") GREEN_MANA_TEXT);
}

bool COutcasterTrailblazerCard::BeforeMana(CAbilityAction* pAction)
{
	static LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	static LPCTSTR names[] = { _T("Add {W}"), _T("Add {U}"), _T("Add {B}"), _T("Add {R}"), _T("Add {G}") };

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 5; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)colors[i];
		entry.strText = names[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void COutcasterTrailblazerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CString strMana((LPCTSTR)it->dwContext);
		CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(strMana));
		pModifier.ApplyTo(pSelectionPlayer);
	}
}

bool COutcasterTrailblazerCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	return pCreature && pCreature != this && GET_INTEGER(pCreature->GetPower()) >= 4;
}

bool COutcasterTrailblazerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CPatientNaturalistCard::CPatientNaturalistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Patient Naturalist"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CPatientNaturalistCard::OnSelected))
{
	// When this creature enters, mill three cards. Put a land card from among the milled cards into your hand. If you can't,
	// create a Treasure token.
	AddEnterTrigger(this, &CPatientNaturalistCard::BeforeMill);
}

bool CPatientNaturalistCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	std::vector<CCard*> milled;
	for (int i = 0; i < 3 && i < pLibrary->GetSize(); ++i)
		milled.push_back(pLibrary->GetAt(pLibrary->GetSize() - 1 - i));
	Mill(pController, 3);

	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < milled.size(); ++i)
	{
		CCard* pCard = milled[i];
		if (pCard->GetZoneId() != ZoneId::Graveyard || !pCard->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	if (entries.empty())
		CreateTreasure(GetGame(), pController, 1);
	else
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CPatientNaturalistCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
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
CRailwayBrawlerCard::CRailwayBrawlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Railway Brawler"), CardType::Creature, CREATURE_TYPE2(Rhino, Warrior), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(5))
	, m_Plot(this)
{
	// Reach, trample
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever another creature you control enters, put X +1/+1 counters on it, where X is its power. (the creature is kept by the
	// context)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRailwayBrawlerCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRailwayBrawlerCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());

	// Plot {3}{G}
	m_Plot.AddPlot(_T("3") GREEN_MANA_TEXT);
}

bool CRailwayBrawlerCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this)
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CRailwayBrawlerCard::BeforeCounters(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(reinterpret_cast<CCard*>(GetTriggerValue1(pAction)));
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return true;
	int nPower = GET_INTEGER(pCreature->GetPower());
	if (nPower > 0)
		AddPlusCounter(pCreature, nPower);
	return true;
}

//____________________________________________________________________________
//
CRamblingPossumCard::CRamblingPossumCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rambling Possum"), CardType::Creature, CREATURE_TYPE2(Possum, Mount), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Saddle(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRamblingPossumCard::OnSelected))
{
	// Whenever this creature attacks while saddled, it gets +1/+2 until end of turn. Then you may return any number of creatures
	// that saddled it this turn to their owner's hand.
	OtjAddSaddledAttackTrigger(this, &CRamblingPossumCard::SetSaddledContext, &CRamblingPossumCard::BeforePump);

	// Saddle 1
	m_Saddle.AddSaddleAbility(1);
}

bool CRamblingPossumCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CRamblingPossumCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 2);

	std::vector<CCard*> saddlers;
	m_Saddle.GetSaddlers(saddlers);
	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < saddlers.size(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)saddlers[i];
		entry.cpAssociatedCard = saddlers[i];
		entry.strText.Format(_T("Return %s to its owner's hand"), saddlers[i]->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pAction->GetController());
	return true;
}

void CRamblingPossumCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			BounceCreature((CCard*)it->dwContext);
}

//____________________________________________________________________________
//
CRaucousEntertainerCard::CRaucousEntertainerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Raucous Entertainer"), CardType::Creature, CREATURE_TYPE2(Plant, Bard), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_nEnteredTurn(-1)
{
	// (the creatures that entered this turn are kept by a trigger that never fires, as Park Heights Pegasus)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpTrigger(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));
	cpTrigger->GetTrigger().SetReportSelfMoves(TRUE);
	cpTrigger->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpTrigger->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRaucousEntertainerCard::SetEnterContext));
	AddAbility(cpTrigger.GetPointer());

	// {1}, {T}: Put a +1/+1 counter on each creature you control that entered this turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("+1/+1 counter on each creature you control that entered this turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRaucousEntertainerCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CRaucousEntertainerCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nEnteredTurn != nTurn)
	{
		m_nEnteredTurn = nTurn;
		m_Entered.clear();
	}
	if (pCard)
		m_Entered.push_back(pCard);
	return false;
}

bool CRaucousEntertainerCard::BeforeCounters(CAbilityAction* pAction)
{
	if (m_nEnteredTurn != GetGame()->GetGameTurnNumber())
		return true;
	for (size_t i = 0; i < m_Entered.size(); ++i)
	{
		CCard* pCard = m_Entered[i];
		if (pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetController() == pAction->GetController() &&
			pCard->GetCardType().IsCreature())
			AddPlusCounter(pCard, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CSpinewoodsArmadilloCard::CSpinewoodsArmadilloCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spinewoods Armadillo"), CardType::Creature, CREATURE_TYPE(Armadillo), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(7))
	, m_Ward(this)
	, m_BasicOrDesertFilter(_T("a basic land card or a Desert card"), _T("basic land cards or Desert cards"),
		OtjNewBasicOrDesertComparer())
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Ward {3}
	m_Ward.SetManaCost(_T("3"));

	// {1}{G}, Discard this card: Search your library for a basic land card or a Desert card, reveal it, put it into your hand, then
	// shuffle. You gain 3 life. (from the hand, as Cycling)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") GREEN_MANA_TEXT));
	cpAbility->SetHandOnly();
	cpAbility->AddDiscardCost();
	cpAbility->SetAbilityText(_T("Search for a basic land or Desert card, put it into your hand and gain 3 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpinewoodsArmadilloCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CSpinewoodsArmadilloCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_BasicOrDesertFilter);
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CSpinewoodsPaladinCard::CSpinewoodsPaladinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spinewoods Paladin"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("4") GREEN_MANA_TEXT, Power(5), Life(4))
	, m_Plot(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, you gain 3 life.
	AddEnterTrigger(this, &CSpinewoodsPaladinCard::BeforeLife);

	// Plot {3}{G}
	m_Plot.AddPlot(_T("3") GREEN_MANA_TEXT);
}

bool CSpinewoodsPaladinCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CStubbornBurrowfiendCard::CStubbornBurrowfiendCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stubborn Burrowfiend"), CardType::Creature, CREATURE_TYPE3(Badger, Beast, Mount), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_Saddle(this)
{
	// Whenever this creature becomes saddled for the first time each turn, mill two cards, then this creature gets +X/+X until end
	// of turn, where X is the number of creature cards in your graveyard. (SADDLE_TRIGGER_ID; the first time: checked as it
	// resolves)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(SADDLE_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStubbornBurrowfiendCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());

	// Saddle 2
	m_Saddle.AddSaddleAbility(2);
}

bool CStubbornBurrowfiendCard::BeforeMill(CAbilityAction* pAction)
{
	if (m_Saddle.GetSaddledCountThisTurn() != 1)
		return true;
	CPlayer* pController = pAction->GetController();
	Mill(pController, 2);
	int nCreatures = CountCreatureCardsInGraveyard(pController);
	if (nCreatures > 0)
		PumpCreature(this, nCreatures, nCreatures);
	return true;
}

//____________________________________________________________________________
//
CVoraciousVarmintCard::CVoraciousVarmintCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voracious Varmint"), CardType::Creature, CREATURE_TYPE(Varmint), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {1}, Sacrifice this creature: Destroy target artifact or enchantment.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"),
			new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), FALSE));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Destroy target artifact or enchantment. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVoraciousVarmintCard::BeforeDestroy));
	AddAbility(cpAbility.GetPointer());
}

bool CVoraciousVarmintCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
#define SCORPION_DRAGON_A_TOKEN_NAME	_T("Scorpion Dragon (A)")
#define SCORPION_DRAGON_A_TOKEN_ID		55309

// Affinity for outlaws: the outlaws the controller of pCard controls
static int OtjCountYourOutlaws(CCard* pCard)
{
	return pCard->GetController() ? OtjCountPermanents(pCard->GetController(), OutlawComparer()) : 0;
}

//____________________________________________________________________________
//
CCunningCoyoteCard::CCunningCoyoteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cunning Coyote"), CardType::Creature, CREATURE_TYPE(Coyote), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_Plot(this)
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature enters, another target creature you control gets +1/+1 and gains haste until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCunningCoyoteCard::BeforePump, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();

	// Plot {1}{R}
	m_Plot.AddPlot(_T("1") RED_MANA_TEXT);
}

bool CCunningCoyoteCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 1, 1, CreatureKeyword::Haste);
	return false;
}

//____________________________________________________________________________
//
CDeadeyeDuelistCard::CDeadeyeDuelistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Deadeye Duelist"), CardType::Creature, CREATURE_TYPE2(Human, Assassin), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {1}, {T}: This creature deals 1 damage to target opponent.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), new FalseCardComparer, TRUE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("1 damage to target opponent. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDeadeyeDuelistCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CDeadeyeDuelistCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CDiscerningPeddlerCard::CDiscerningPeddlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Discerning Peddler"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, you may discard a card. If you do, draw a card.
	AddEnterTrigger(this, &CDiscerningPeddlerCard::BeforeRummage);
}

bool CDiscerningPeddlerCard::BeforeRummage(CAbilityAction* pAction)
{
	Rummage(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGilaCourserCard::CGilaCourserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gila Courser"), CardType::Creature, CREATURE_TYPE2(Lizard, Mount), nID,
		_T("2") RED_MANA_TEXT, Power(4), Life(2))
	, m_Saddle(this)
{
	// Whenever this creature attacks while saddled, exile the top card of your library. Until the end of your next turn, you may
	// play that card.
	// Not implemented: cards can't be played from exile.

	// Saddle 1
	m_Saddle.AddSaddleAbility(1);
}

//____________________________________________________________________________
//
CHellspurBruteCard::CHellspurBruteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hellspur Brute"), CardType::Creature, CREATURE_TYPE2(Minotaur, Mercenary), nID,
		_T("4") RED_MANA_TEXT, Power(5), Life(4))
{
	// Affinity for outlaws (as the affinity for Citizens of Angelic Observer in SNC)
	AddCountReductionSpells(this, m_Reductions, 4, RED_MANA_TEXT, 1, &OtjCountYourOutlaws);

	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CHellspurPosseBossCard::CHellspurPosseBossCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hellspur Posse Boss"), CardType::Creature, CREATURE_TYPE2(Lizard, Rogue), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(2), Life(4))
{
	// Other outlaws you control have haste. (as Grand Warlord Radha's static ability in DOM)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new OutlawComparer, new NegateCardComparer(new SpecificCardComparer(this))),
			Power(+0), Life(+0), CreatureKeyword::Haste));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());

	// When this creature enters, create two 1/1 red Mercenary creature tokens with "{T}: Target creature you control gets +1/+0
	// until end of turn. Activate only as a sorcery."
	AddEnterTrigger(this, &CHellspurPosseBossCard::BeforeMercenaries);
}

bool CHellspurPosseBossCard::BeforeMercenaries(CAbilityAction* pAction)
{
	OtjCreateMercenaries(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CIrascibleWolverineCard::CIrascibleWolverineCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Irascible Wolverine"), CardType::Creature, CREATURE_TYPE(Wolverine), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
	, m_Plot(this)
{
	// When this creature enters, exile the top card of your library. Until end of turn, you may play that card.
	// Not implemented: cards can't be played from exile.

	// Plot {2}{R}
	m_Plot.AddPlot(_T("2") RED_MANA_TEXT);
}

//____________________________________________________________________________
//
CIronFistPulverizerCard::CIronFistPulverizerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Iron-Fist Pulverizer"), CardType::Creature, CREATURE_TYPE2(Giant, Warrior), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(5))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever you cast your second spell each turn, this creature deals 2 damage to target opponent. Scry 1. (as
	// AddSecondSpellTrigger, with a target)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CIronFistPulverizerCard::SetSecondSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIronFistPulverizerCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CIronFistPulverizerCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CIronFistPulverizerCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToTarget(this, pAction, 2);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CLonghornSharpshooterCard::CLonghornSharpshooterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Longhorn Sharpshooter"), CardType::Creature, CREATURE_TYPE2(Minotaur, Rogue), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(3))
	, m_Plot(this)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this card becomes plotted, it deals 2 damage to any target. (PLOT_TRIGGER_ID, in exile)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(PLOT_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Exile);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	SetAnyTarget(&cpAbility->GetTargeting());
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLonghornSharpshooterCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());

	// Plot {3}{R}
	m_Plot.AddPlot(_T("3") RED_MANA_TEXT);
}

bool CLonghornSharpshooterCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	return false;
}

//____________________________________________________________________________
//
CMagdatheHoardmasterCard::CMagdatheHoardmasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Magda, the Hoardmaster"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dwarf, Berserker), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_nCrimeTurn(-1)
	, m_TreasureFilter(_T("a Treasure"), _T("Treasures"), new CardTypeComparer(CardType::Treasure, false))
{
	// Whenever you commit a crime, create a tapped Treasure token. This ability triggers only once each turn.
	OtjAddCrimeTrigger(this, &CMagdatheHoardmasterCard::BeforeTreasure);

	// Sacrifice three Treasures: Create a 4/4 red Scorpion Dragon creature token with flying and haste. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddSacrificeCardCost(3, &m_TreasureFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Create a 4/4 red Scorpion Dragon with flying and haste. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMagdatheHoardmasterCard::BeforeDragon));
	AddAbility(cpAbility.GetPointer());
}

bool CMagdatheHoardmasterCard::BeforeTreasure(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn))
		OtjCreateTappedTreasures(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CMagdatheHoardmasterCard::BeforeDragon(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SCORPION_DRAGON_A_TOKEN_NAME, SCORPION_DRAGON_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CMagebaneLizardCard::CMagebaneLizardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Magebane Lizard"), CardType::Creature, CREATURE_TYPE(Lizard), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(4))
	, m_nCountTurn(-1)
{
	// Whenever a player casts a noncreature spell, this creature deals damage to that player equal to the number of noncreature
	// spells they've cast this turn. (the context counts the noncreature spells of each player this turn)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMagebaneLizardCard::SetSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMagebaneLizardCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CMagebaneLizardCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	CPlayer* pCaster = pCard ? pCard->GetController() : NULL;
	if (!pCaster)
		return false;

	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nCountTurn != nTurn)
	{
		m_nCountTurn = nTurn;
		m_Casters.clear();
	}
	m_Casters.push_back(pCaster);
	int nCount = 0;
	for (size_t i = 0; i < m_Casters.size(); ++i)
		if (m_Casters[i] == pCaster)
			++nCount;
	triggerContext.nValue1 = (int)pCaster;
	triggerContext.nValue2 = nCount;
	return true;
}

bool CMagebaneLizardCard::BeforeDamage(CAbilityAction* pAction)
{
	CTriggeredAbility<>::TriggeredActionType* pTriggeredAction = dynamic_cast<CTriggeredAbility<>::TriggeredActionType*>(pAction);
	if (!pTriggeredAction)
		return true;
	CPlayer* pCaster = reinterpret_cast<CPlayer*>(pTriggeredAction->GetTriggerContext().nValue1);
	int nDamage = (int)pTriggeredAction->GetTriggerContext().nValue2;
	if (pCaster && nDamage > 0)
		DealDamageToPlayer(this, pCaster, nDamage);
	return true;
}

//____________________________________________________________________________
//
CMineRaiderCard::CMineRaiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mine Raider"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, if you control another outlaw, create a Treasure token. (it is a Rogue: two outlaws)
	AddEnterIfTrigger(this, &CMineRaiderCard::SetEnterContext, &CMineRaiderCard::BeforeTreasure);
}

bool CMineRaiderCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return OtjCountPermanents(GetController(), OutlawComparer()) >= 2;
}

bool CMineRaiderCard::BeforeTreasure(CAbilityAction* pAction)
{
	if (OtjCountPermanents(pAction->GetController(), OutlawComparer()) >= 2)
		CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CPricklyPairCard::CPricklyPairCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Prickly Pair"), CardType::Creature, CREATURE_TYPE2(Plant, Mercenary), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, create a 1/1 red Mercenary creature token with "{T}: Target creature you control gets +1/+0
	// until end of turn. Activate only as a sorcery."
	AddEnterTrigger(this, &CPricklyPairCard::BeforeMercenary);
}

bool CPricklyPairCard::BeforeMercenary(CAbilityAction* pAction)
{
	OtjCreateMercenaries(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CQuilledChargerCard::CQuilledChargerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Quilled Charger"), CardType::Creature, CREATURE_TYPE2(Porcupine, Mount), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
	, m_Saddle(this)
{
	// Whenever this creature attacks while saddled, it gets +1/+2 and gains menace until end of turn.
	OtjAddSaddledAttackTrigger(this, &CQuilledChargerCard::SetSaddledContext, &CQuilledChargerCard::BeforePump);

	// Saddle 2
	m_Saddle.AddSaddleAbility(2);
}

bool CQuilledChargerCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CQuilledChargerCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 2, CreatureKeyword::CantBeBlockedBy1);
	return true;
}

//____________________________________________________________________________
//
CRecklessLackeyCard::CRecklessLackeyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reckless Lackey"), CardType::Creature, CREATURE_TYPE2(Goblin, Pirate), nID,
		RED_MANA_TEXT, Power(1), Life(2))
{
	// First strike, haste
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// {2}{R}, Sacrifice this creature: Draw a card and create a Treasure token.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") RED_MANA_TEXT));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Draw a card and create a Treasure token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRecklessLackeyCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CRecklessLackeyCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CResilientRoadrunnerCard::CResilientRoadrunnerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Resilient Roadrunner"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_CanBlockFilter(_T("a creature with haste"), _T("creatures with haste"),
		new CreatureKeywordComparer(CreatureKeyword::Haste, false))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Protection from Coyotes
	// Not implemented: the engine has no protection from a creature type (as the Vampires of Crimson Vow).

	// {3}: This creature can't be blocked this turn except by creatures with haste.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
	cpAbility->SetAbilityText(_T("Can't be blocked this turn except by creatures with haste. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CResilientRoadrunnerCard::BeforeEvasion));
	AddAbility(cpAbility.GetPointer());
}

bool CResilientRoadrunnerCard::BeforeEvasion(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE, &m_CanBlockFilter);
	return true;
}

//____________________________________________________________________________
//
CRodeoPyromancersCard::CRodeoPyromancersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rodeo Pyromancers"), CardType::Creature, CREATURE_TYPE2(Human, Mercenary), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(4))
{
	// Whenever you cast your first spell each turn, add {R}{R}. (as AddSecondSpellTrigger, with the first spell)
	AddSecondSpellTrigger(this, &CRodeoPyromancersCard::SetFirstSpellContext, &CRodeoPyromancersCard::BeforeMana);
}

bool CRodeoPyromancersCard::SetFirstSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 1;
}

bool CRodeoPyromancersCard::BeforeMana(CAbilityAction* pAction)
{
	CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT RED_MANA_TEXT));
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CScalestormSummonerCard::CScalestormSummonerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scalestorm Summoner"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(3))
{
	// Whenever this creature attacks, create a 3/1 red Dinosaur creature token if you control a creature with power 4 or greater.
	AddSelfAttackTrigger(this, &CScalestormSummonerCard::BeforeDinosaur);
}

bool CScalestormSummonerCard::BeforeDinosaur(CAbilityAction* pAction)
{
	if (ControlsPowerFourCreature(pAction->GetController()))
		CreateTokens(GetGame(), pAction->GetController(), DINOSAUR_C_TOKEN_NAME, DINOSAUR_C_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CSlickshotShowOffCard::CSlickshotShowOffCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Slickshot Show-Off"), CardType::Creature, CREATURE_TYPE2(Bird, Wizard), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(2))
	, m_Plot(this)
{
	// Flying, haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever you cast a noncreature spell, this creature gets +2/+0 until end of turn.
	AddNoncreatureCastTrigger(this, &CSlickshotShowOffCard::BeforePump);

	// Plot {1}{R}
	m_Plot.AddPlot(_T("1") RED_MANA_TEXT);
}

bool CSlickshotShowOffCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
//
CStingerbackTerrorCard::CStingerbackTerrorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Stingerback Terror"), CardType::Creature, CREATURE_TYPE2(Scorpion, Dragon), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(7), Life(7))
	, m_Plot(this)
{
	// Flying, trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// This creature gets -1/-1 for each card in your hand. (as Grim Strider in Amonkhet)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
			ZoneId::Hand,
			new TrueCardComparer));
	cpAbility->SetPowerMultiplier(Power(-1));
	cpAbility->SetToughnessMultiplier(Life(-1));
	AddAbility(cpAbility.GetPointer());

	// Plot {2}{R}
	m_Plot.AddPlot(_T("2") RED_MANA_TEXT);
}

//____________________________________________________________________________
//
#define ZOMBIE_ROGUE_A_TOKEN_NAME		_T("Zombie Rogue (A)")
#define ZOMBIE_ROGUE_A_TOKEN_ID			55310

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

//____________________________________________________________________________
//
CAmbushGigapedeCard::CAmbushGigapedeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ambush Gigapede"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, target creature an opponent controls gets -2/-2 until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CAmbushGigapedeCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CAmbushGigapedeCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -2, -2);
	return false;
}

//____________________________________________________________________________
//
CBlacksnagBuzzardCard::CBlacksnagBuzzardCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Blacksnag Buzzard"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_Plot(this)
	, m_nDiedTurn(-1)
	, m_cpListener(VAR_NAME(m_cpListener), CardMovementEventSource::Listener::EventCallback(this, &CBlacksnagBuzzardCard::OnZoneChanged))
{
	// Flying
	// This creature enters with a +1/+1 counter on it if a creature died this turn. (the deaths are noted in any zone, as Drag the
	// Canal in MKM; the counter by a listener of its movements, as Golgari Raiders)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBlacksnagBuzzardCard::SetDiesContext));
	AddAbility(cpAbility.GetPointer());

	GetMovedEventSource()->AddListener(m_cpListener.GetPointer());

	// Plot {1}{B}
	m_Plot.AddPlot(_T("1") BLACK_MANA_TEXT);
}

bool CBlacksnagBuzzardCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDiedTurn = GetGame()->GetGameTurnNumber();
	return false;
}

void CBlacksnagBuzzardCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone || pFromZone->GetZoneId() == ZoneId::Battlefield ||
		pToZone->GetZoneId() != ZoneId::Battlefield)
		return;
	if (m_nDiedTurn == GetGame()->GetGameTurnNumber())
		AddPlusCounter(this, 1);
}

//____________________________________________________________________________
//
CBloodHustlerCard::CBloodHustlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blood Hustler"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1))
	, m_nCrimeTurn(-1)
{
	// Whenever you commit a crime, put a +1/+1 counter on this creature. This ability triggers only once each turn.
	OtjAddCrimeTrigger(this, &CBloodHustlerCard::BeforeCounter);

	// {3}{B}: Target opponent loses 1 life and you gain 1 life.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3") BLACK_MANA_TEXT, new FalseCardComparer, TRUE));
	cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Target opponent loses 1 life and you gain 1 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodHustlerCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CBloodHustlerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn))
		AddPlusCounter(this, 1);
	return true;
}

bool CBloodHustlerCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		LoseLife(this, pOpponent, 1);
	GainLife(this, pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CBoneyardDesecratorCard::CBoneyardDesecratorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Boneyard Desecrator"), CardType::Creature, CREATURE_TYPE2(Zombie, Mercenary), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(4))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
	, m_pLastSacrificed(NULL)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// {1}{B}, Sacrifice another creature: Put a +1/+1 counter on this creature. If an outlaw was sacrificed this way, create a
	// Treasure token. (the sacrificed creature: the last creature its controller sacrificed, noted without triggering)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
	cpAbility->SetAbilityText(_T("+1/+1 counter (and a Treasure if an outlaw was sacrificed). Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBoneyardDesecratorCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpTrigger(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpTrigger->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpTrigger->GetTrigger().SetFromControllerOnly(TRUE);
	cpTrigger->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpTrigger->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBoneyardDesecratorCard::SetSacrificeContext));
	AddAbility(cpTrigger.GetPointer());
}

bool CBoneyardDesecratorCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType == MoveType::Sacrifice && pCard != this)
		m_pLastSacrificed = pCard;
	return false;
}

bool CBoneyardDesecratorCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	if (m_pLastSacrificed && OutlawComparer()(m_pLastSacrificed))
		CreateTreasure(GetGame(), pAction->GetController(), 1);
	m_pLastSacrificed = NULL;
	return true;
}

//____________________________________________________________________________
//
CCausticBroncoCard::CCausticBroncoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Caustic Bronco"), CardType::Creature, CREATURE_TYPE3(Snake, Horse, Mount), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_Saddle(this)
{
	// Whenever this creature attacks, reveal the top card of your library and put it into your hand. You lose life equal to that
	// card's mana value if this creature isn't saddled. Otherwise, each opponent loses that much life.
	AddSelfAttackTrigger(this, &CCausticBroncoCard::BeforeReveal);

	// Saddle 3
	m_Saddle.AddSaddleAbility(3);
}

bool CCausticBroncoCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
	int nValue = (int)pCard->GetConvertedManaCost();
	CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);

	if (m_Saddle.IsSaddled())
		EachOpponentLosesLife(this, pController, nValue);
	else
		LoseLife(this, pController, nValue);
	return true;
}

//____________________________________________________________________________
//
CDesperateBloodseekerCard::CDesperateBloodseekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Desperate Bloodseeker"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature enters, target player mills two cards.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CDesperateBloodseekerCard::BeforeMill, false, Characteristic::Neutral);
	SetPlayerTarget(pTargeting, FALSE);
}

bool CDesperateBloodseekerCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 2);
	return false;
}

//____________________________________________________________________________
//
CForsakenMinerCard::CForsakenMinerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Forsaken Miner"), CardType::Creature, CREATURE_TYPE2(Skeleton, Rogue), nID,
		BLACK_MANA_TEXT, Power(2), Life(2))
{
	// This creature can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// Whenever you commit a crime, you may pay {B}. If you do, return this card from your graveyard to the battlefield. (as
	// OtjAddCrimeTrigger, in the graveyard; the payment as Lingering Phantom in DOM)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(CRIME_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(BLACK_MANA_TEXT);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CForsakenMinerCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CForsakenMinerCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CGisatheHellraiserCard::CGisatheHellraiserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gisa, the Hellraiser"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
	, m_Ward(this)
	, m_nCrimeTurn(-1)
{
	// Ward - {2}, Pay 2 life.
	m_Ward.SetManaCost(_T("2"));
	m_Ward.SetLifeCost(2);

	// Skeletons and Zombies you control get +1/+1 and have menace.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new CreatureTypeComparer(CREATURE_TYPE2(Skeleton, Zombie), false),
			Power(+1), Life(+1), CreatureKeyword::CantBeBlockedBy1));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());

	// Whenever you commit a crime, create two tapped 2/2 blue and black Zombie Rogue creature tokens. This ability triggers only
	// once each turn.
	OtjAddCrimeTrigger(this, &CGisatheHellraiserCard::BeforeZombies);
}

bool CGisatheHellraiserCard::BeforeZombies(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn))
		OtjCreateTappedTokens(GetGame(), pAction->GetController(), ZOMBIE_ROGUE_A_TOKEN_NAME, ZOMBIE_ROGUE_A_TOKEN_ID, 2);
	return true;
}

//____________________________________________________________________________
//
CHollowMarauderCard::CHollowMarauderCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Hollow Marauder"), CardType::Creature, CREATURE_TYPE2(Specter, Rogue), nID,
		_T("6") BLACK_MANA_TEXT, Power(4), Life(2))
{
	// This spell costs {1} less to cast for each creature card in your graveyard. (as the affinity of Angelic Observer in SNC)
	AddCountReductionSpells(this, m_Reductions, 6, BLACK_MANA_TEXT, 1, &OtjCountYourGraveyardCreatures);

	// Flying

	// When this creature enters, any number of target opponents each discard a card. For each of those opponents who didn't
	// discard a card with mana value 4 or greater, draw a card. (one target opponent)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CHollowMarauderCard::BeforeDiscard, false, Characteristic::Negative);
	SetPlayerTarget(pTargeting, TRUE);
}

bool CHollowMarauderCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	// The discarded card is the new card on top of the graveyard
	CZone* pGraveyard = pOpponent->GetZoneById(ZoneId::Graveyard);
	int nBefore = pGraveyard->GetSize();
	DiscardCards(GetGame(), pOpponent, 1);

	BOOL bBig = FALSE;
	if (pGraveyard->GetSize() > nBefore)
		bBig = (int)pGraveyard->GetAt(pGraveyard->GetSize() - 1)->GetConvertedManaCost() >= 4;
	if (!bBig)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CNezumiLinkbreakerCard::CNezumiLinkbreakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nezumi Linkbreaker"), CardType::Creature, CREATURE_TYPE2(Rat, Warlock), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature dies, create a 1/1 red Mercenary creature token with "{T}: Target creature you control gets +1/+0 until
	// end of turn. Activate only as a sorcery."
	AddDiesTrigger(this, &CNezumiLinkbreakerCard::BeforeMercenary);
}

bool CNezumiLinkbreakerCard::BeforeMercenary(CAbilityAction* pAction)
{
	OtjCreateMercenaries(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
COverzealousMuscleCard::COverzealousMuscleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Overzealous Muscle"), CardType::Creature, CREATURE_TYPE2(Ogre, Mercenary), nID,
		_T("4") BLACK_MANA_TEXT, Power(5), Life(4))
{
	// Whenever you commit a crime during your turn, this creature gains indestructible until end of turn. (your turn: checked as
	// it resolves)
	OtjAddCrimeTrigger(this, &COverzealousMuscleCard::BeforeIndestructible);
}

bool COverzealousMuscleCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && GetGame()->GetActivePlayer() == pAction->GetController())
		GetCardKeyword()->AddIndestructible(TRUE);
	return true;
}

//____________________________________________________________________________
//
CRattlebackApothecaryCard::CRattlebackApothecaryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rattleback Apothecary"), CardType::Creature, CREATURE_TYPE2(Gorgon, Warlock), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRattlebackApothecaryCard::OnSelected))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever you commit a crime, target creature you control gains your choice of menace or lifelink until end of turn.
	CTargeting* pTargeting = OtjAddCrimeTargetTrigger(this, &CRattlebackApothecaryCard::BeforeChoose, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CRattlebackApothecaryCard::BeforeChoose(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText.Format(_T("%s gains menace until end of turn"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("%s gains lifelink until end of turn"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pCard);
	return false;
}

void CRattlebackApothecaryCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 0)
			PumpCreature(pCard, 0, 0, CreatureKeyword::CantBeBlockedBy1);
		else
			GainCardKeyword(pCard, CardKeyword::Lifelink);
	}
}

//____________________________________________________________________________
//
CRavenofFellOmensCard::CRavenofFellOmensCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Raven of Fell Omens"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(2))
	, m_nCrimeTurn(-1)
{
	// Flying
	// Whenever you commit a crime, each opponent loses 1 life and you gain 1 life. This ability triggers only once each turn.
	OtjAddCrimeTrigger(this, &CRavenofFellOmensCard::BeforeDrain);
}

bool CRavenofFellOmensCard::BeforeDrain(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn))
		DrainOpponentsAndGain(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRictusRobberCard::CRictusRobberCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rictus Robber"), CardType::Creature, CREATURE_TYPE2(Zombie, Rogue), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(3))
	, m_Plot(this)
	, m_nDiedTurn(-1)
{
	// (the creatures that die this turn are noted in any zone, without triggering, as Drag the Canal in MKM)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRictusRobberCard::SetDiesContext));
	AddAbility(cpAbility.GetPointer());

	// When this creature enters, if a creature died this turn, create a 2/2 blue and black Zombie Rogue creature token.
	AddEnterIfTrigger(this, &CRictusRobberCard::SetEnterContext, &CRictusRobberCard::BeforeZombie);

	// Plot {2}{B}
	m_Plot.AddPlot(_T("2") BLACK_MANA_TEXT);
}

bool CRictusRobberCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDiedTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CRictusRobberCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return m_nDiedTurn == GetGame()->GetGameTurnNumber();
}

bool CRictusRobberCard::BeforeZombie(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ZOMBIE_ROGUE_A_TOKEN_NAME, ZOMBIE_ROGUE_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CRooftopAssassinCard::CRooftopAssassinCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Rooftop Assassin"), CardType::Creature, CREATURE_TYPE2(Vampire, Assassin), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Flying, lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature enters, destroy target creature an opponent controls that was dealt damage this turn. (as Jarl of the
	// Forsaken in KHM)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRooftopAssassinCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new DamagedThisTurnComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CRooftopAssassinCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CServantoftheStingerCard::CServantoftheStingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Servant of the Stinger"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(3))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever this creature deals combat damage to a player, if you've committed a crime this turn, you may sacrifice this creature.
	// If you do, search your library for a card, put it into your hand, then shuffle. (as AddCombatDamagePlayerTrigger, optional;
	// the crime checked as it resolves)
	counted_ptr<AfrCombatDamageAbility> cpAbility(::CreateObject<AfrCombatDamageAbility>(this));
	cpAbility->SetOptionalType(AfrCombatDamageAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CServantoftheStingerCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CServantoftheStingerCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (!CCrimeSupport::HasCommittedCrimeThisTurn(pController) || GetZoneId() != ZoneId::Battlefield)
		return true;

	SacrificeSelf(this, pController);
	if (GetZoneId() != ZoneId::Battlefield)
		SearchToHand(GetGame(), pController, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CTreasureDredgerCard::CTreasureDredgerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Treasure Dredger"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// {1}, {T}, Pay 1 life: Create a Treasure token.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->AddTapCost();
	cpAbility->AddPayLifeDeltaCost(Life(-1));
	cpAbility->SetAbilityText(_T("Create a Treasure token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTreasureDredgerCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());
}

bool CTreasureDredgerCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CUnscrupulousContractorCard::CUnscrupulousContractorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unscrupulous Contractor"), CardType::Creature, CREATURE_TYPE2(Human, Assassin), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_Plot(this)
{
	// When this creature enters, you may sacrifice a creature. When you do, target player draws two cards and loses 2 life.
	// (one optional trigger: the player is chosen first and the creature is sacrificed as it resolves)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CUnscrupulousContractorCard::BeforeSacrifice, true, Characteristic::Positive);
	SetPlayerTarget(pTargeting, FALSE);

	// Plot {2}{B}
	m_Plot.AddPlot(_T("2") BLACK_MANA_TEXT);
}

bool CUnscrupulousContractorCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pFilter = CCardFilter::GetFilter(_T("creatures"));
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = pFilter->CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return false;
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, pFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (pFilter->CountIncluded(pBattlefield->GetCardContainer()) >= nBefore)
		return false;

	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
	{
		DrawCards(GetGame(), pPlayer, 2);
		LoseLife(this, pPlayer, 2);
	}
	return false;
}

//____________________________________________________________________________
//
CVadmirNewBloodCard::CVadmirNewBloodCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vadmir, New Blood"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_nCrimeTurn(-1)
{
	// Whenever you commit a crime, put a +1/+1 counter on Vadmir. This ability triggers only once each turn.
	OtjAddCrimeTrigger(this, &CVadmirNewBloodCard::BeforeCounter);

	// As long as Vadmir has four or more +1/+1 counters on it, it has menace and lifelink. (as Voice of the Blessed in VOW)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 4)),
				Power(+0), Life(+0), CreatureKeyword::CantBeBlockedBy1));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 4)),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CVadmirNewBloodCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn))
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CVaultPlundererCard::CVaultPlundererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vault Plunderer"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// When this creature enters, target player draws a card and loses 1 life.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CVaultPlundererCard::BeforeDraw, false, Characteristic::Positive);
	SetPlayerTarget(pTargeting, FALSE);
}

bool CVaultPlundererCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
	{
		DrawCards(GetGame(), pPlayer, 1);
		LoseLife(this, pPlayer, 1);
	}
	return false;
}

//____________________________________________________________________________
//
CCanyonCrabCard::CCanyonCrabCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Canyon Crab"), CardType::Creature, CREATURE_TYPE(Crab), nID,
		_T("1") BLUE_MANA_TEXT, Power(0), Life(5))
{
	// {1}{U}: This creature gets +2/-2 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("+2/-2 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCanyonCrabCard::BeforePump));
	AddAbility(cpAbility.GetPointer());

	// At the beginning of your end step, if you haven't cast a spell from your hand this turn, draw a card, then discard a card.
	// Partial: any spell cast this turn counts (as Inventive Wingsmith).
	AddStepTrigger(this, NodeId::EndStep, false, &CCanyonCrabCard::SetEndStepContext, &CCanyonCrabCard::BeforeLoot);
}

bool CCanyonCrabCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, -2);
	return true;
}

bool CCanyonCrabCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->GetTurnCastedSpellCount() == 0;
}

bool CCanyonCrabCard::BeforeLoot(CAbilityAction* pAction)
{
	MkmLoot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDaringThunderThiefCard::CDaringThunderThiefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Daring Thunder-Thief"), CardType::Creature, CREATURE_TYPE2(Turtle, Rogue), nID,
		_T("3") BLUE_MANA_TEXT, Power(4), Life(4))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// This creature enters tapped.
	SetIntoPlayTapped();
}

//____________________________________________________________________________
//
CDeepmuckDesperadoCard::CDeepmuckDesperadoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Deepmuck Desperado"), CardType::Creature, CREATURE_TYPE2(Homarid, Mercenary), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(4))
	, m_nCrimeTurn(-1)
{
	// Whenever you commit a crime, each opponent mills three cards. This ability triggers only once each turn.
	OtjAddCrimeTrigger(this, &CDeepmuckDesperadoCard::BeforeMill);
}

bool CDeepmuckDesperadoCard::BeforeMill(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || !OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn))
		return true;
	std::vector<CPlayer*> opponents;
	GetOpponents(GetGame(), pAction->GetController(), opponents);
	for (size_t i = 0; i < opponents.size(); ++i)
		Mill(opponents[i], 3);
	return true;
}

//____________________________________________________________________________
//
CDjinnofFoolsFallCard::CDjinnofFoolsFallCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Djinn of Fool's Fall"), CardType::Creature, CREATURE_TYPE(Djinn), nID,
		_T("4") BLUE_MANA_TEXT, Power(4), Life(3))
	, m_Plot(this)
{
	// Flying
	// Plot {3}{U}
	m_Plot.AddPlot(_T("3") BLUE_MANA_TEXT);
}

//____________________________________________________________________________
//
CDuelistoftheMindCard::CDuelistoftheMindCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Duelist of the Mind"), CardType::Creature, CREATURE_TYPE2(Human, Advisor), nID,
		_T("1") BLUE_MANA_TEXT, Power(0), Life(3))
	, m_nCrimeTurn(-1)
	, m_cpListener(VAR_NAME(m_cpListener), CardMovementEventSource::Listener::EventCallback(this, &CDuelistoftheMindCard::OnZoneChanged))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Duelist of the Mind's power is equal to the number of cards you've drawn this turn. (+1/+0 until end of turn for each card:
	// the cards already drawn as it enters, by a listener of its movements; then each draw, without triggering)
	GetMovedEventSource()->AddListener(m_cpListener.GetPointer());
	AddDrawContextTrigger(this, &CDuelistoftheMindCard::SetDrawContext, &CDuelistoftheMindCard::BeforeNothing);

	// Whenever you commit a crime, you may draw a card. If you do, discard a card. This ability triggers only once each turn.
	OtjAddCrimeTrigger(this, &CDuelistoftheMindCard::BeforeLoot, true);
}

void CDuelistoftheMindCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone || pFromZone->GetZoneId() == ZoneId::Battlefield ||
		pToZone->GetZoneId() != ZoneId::Battlefield || !GetController())
		return;
	int nDrawn = GetController()->GetCardsDrawnThisTurn().GetSize();
	if (nDrawn > 0)
		PumpCreature(this, nDrawn, 0);
}

bool CDuelistoftheMindCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(const_cast<CDuelistoftheMindCard*>(this), 1, 0);
	return false;
}

bool CDuelistoftheMindCard::BeforeNothing(CAbilityAction* pAction)
{
	return true;
}

bool CDuelistoftheMindCard::BeforeLoot(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn))
		MkmLoot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGeralftheFleshwrightCard::CGeralftheFleshwrightCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Geralf, the Fleshwright"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
	, m_nZombieTurn(-1)
{
	// Whenever you cast a spell during your turn other than your first spell that turn, create a 2/2 blue and black Zombie Rogue
	// creature token.
	AddSecondSpellTrigger(this, &CGeralftheFleshwrightCard::SetSpellContext, &CGeralftheFleshwrightCard::BeforeZombieToken);

	// Whenever a Zombie you control enters, put a +1/+1 counter on it for each other Zombie that entered the battlefield under your
	// control this turn. (the Zombies are noted in any zone; it triggers only on the battlefield)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Zombie), false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGeralftheFleshwrightCard::SetZombieContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGeralftheFleshwrightCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CGeralftheFleshwrightCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetGame()->GetActivePlayer() == GetController() && GetController()->GetTurnCastedSpellCount() >= 2;
}

bool CGeralftheFleshwrightCard::BeforeZombieToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ZOMBIE_ROGUE_A_TOKEN_NAME, ZOMBIE_ROGUE_A_TOKEN_ID, 1);
	return true;
}

bool CGeralftheFleshwrightCard::SetZombieContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nZombieTurn != nTurn)
	{
		m_nZombieTurn = nTurn;
		m_Zombies.clear();
	}
	if (!pCard || !pCard->GetCardType().IsCreature())
		return false;
	int nOthers = (int)m_Zombies.size();
	m_Zombies.push_back(pCard);

	if (GetZoneId() != ZoneId::Battlefield || nOthers == 0)
		return false;
	triggerContext.nValue1 = (int)pCard;
	triggerContext.nValue2 = nOthers;
	return true;
}

bool CGeralftheFleshwrightCard::BeforeCounters(CAbilityAction* pAction)
{
	CTriggeredAbility<>::TriggeredActionType* pTriggeredAction = dynamic_cast<CTriggeredAbility<>::TriggeredActionType*>(pAction);
	if (!pTriggeredAction)
		return true;
	CCard* pZombie = reinterpret_cast<CCard*>(pTriggeredAction->GetTriggerContext().nValue1);
	int nCounters = (int)pTriggeredAction->GetTriggerContext().nValue2;
	if (pZombie && pZombie->GetZoneId() == ZoneId::Battlefield && nCounters > 0)
		AddPlusCounter(pZombie, nCounters);
	return true;
}

//____________________________________________________________________________
//
CGeyserDrakeCard::CGeyserDrakeCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Geyser Drake"), CardType::Creature, CREATURE_TYPE(Drake), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Flying
	// During turns other than yours, spells you cast cost {1} less to cast. (as Naiad of Hidden Coves in THB)
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this, new NotActivePlayerComparer, _T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CHarrierStrixCard::CHarrierStrixCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Harrier Strix"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
{
	// Flying
	// When this creature enters, tap target permanent.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CHarrierStrixCard::BeforeTap, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);

	// {2}{U}: Draw a card, then discard a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Draw a card, then discard a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHarrierStrixCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CHarrierStrixCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && !pCard->GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

bool CHarrierStrixCard::BeforeLoot(CAbilityAction* pAction)
{
	MkmLoot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLoanSharkCard::CLoanSharkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Loan Shark"), CardType::Creature, CREATURE_TYPE2(Shark, Rogue), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(4))
	, m_Plot(this)
{
	// When this creature enters, if you've cast two or more spells this turn, draw a card.
	AddEnterIfTrigger(this, &CLoanSharkCard::SetEnterContext, &CLoanSharkCard::BeforeDraw);

	// Plot {3}{U}
	m_Plot.AddPlot(_T("3") BLUE_MANA_TEXT);
}

bool CLoanSharkCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetController()->GetTurnCastedSpellCount() >= 2;
}

bool CLoanSharkCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMaraudingSphinxCard::CMaraudingSphinxCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Marauding Sphinx"), CardType::Creature, CREATURE_TYPE2(Sphinx, Rogue), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(5))
	, m_Ward(this)
	, m_nCrimeTurn(-1)
{
	// Flying, vigilance, ward {2}
	GetCreatureKeyword()->AddVigilance(FALSE);
	m_Ward.SetManaCost(_T("2"));

	// Whenever you commit a crime, surveil 2. This ability triggers only once each turn.
	OtjAddCrimeTrigger(this, &CMaraudingSphinxCard::BeforeSurveil);
}

bool CMaraudingSphinxCard::BeforeSurveil(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn))
		CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CNimbleBrigandCard::CNimbleBrigandCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nimble Brigand"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// This creature can't be blocked if you've committed a crime this turn.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new OtjCrimeThisTurnComparer),
			Power(+0), Life(+0), CreatureKeyword::Unblockable));
	AddAbility(cpAbility.GetPointer());

	// Whenever this creature deals combat damage to a player, draw a card.
	AddCombatDamagePlayerTrigger(this, &CNimbleBrigandCard::BeforeDraw);
}

bool CNimbleBrigandCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
COutlawStitcherCard::COutlawStitcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Outlaw Stitcher"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("3") BLUE_MANA_TEXT, Power(1), Life(4))
	, m_Plot(this)
{
	// When this creature enters, create a 2/2 blue and black Zombie Rogue creature token, then put two +1/+1 counters on that
	// token for each spell you've cast this turn other than the first.
	AddEnterTrigger(this, &COutlawStitcherCard::BeforeZombie);

	// Plot {4}{U}
	m_Plot.AddPlot(_T("4") BLUE_MANA_TEXT);
}

bool COutlawStitcherCard::BeforeZombie(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nOthers = pController->GetTurnCastedSpellCount() - 1;
	CreateTokensWithCounters(this, pController, ZOMBIE_ROGUE_A_TOKEN_NAME, ZOMBIE_ROGUE_A_TOKEN_ID, 1, nOthers > 0 ? 2 * nOthers : 0);
	return true;
}

//____________________________________________________________________________
//
CPeerlessRopemasterCard::CPeerlessRopemasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Peerless Ropemaster"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("4") BLUE_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, return up to one target tapped creature to its owner's hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CPeerlessRopemasterCard::BeforeBounce, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new TappedComparer);
	pTargeting->SetSubjectCount(0, 1);
}

bool CPeerlessRopemasterCard::BeforeBounce(CAbilityAction* pAction)
{
	BounceCreature(pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CRazzleDazzlerCard::CRazzleDazzlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Razzle-Dazzler"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(2))
{
	// Whenever you cast your second spell each turn, put a +1/+1 counter on this creature. It can't be blocked this turn.
	AddSecondSpellTrigger(this, &CRazzleDazzlerCard::SetSecondSpellContext, &CRazzleDazzlerCard::BeforeCounter);
}

bool CRazzleDazzlerCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CRazzleDazzlerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	AddPlusCounter(this, 1);
	GetCreatureKeyword()->AddUnblockable(TRUE);
	return true;
}

//____________________________________________________________________________
//
CShackleSlingerCard::CShackleSlingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shackle Slinger"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// Whenever you cast your second spell each turn, choose target creature an opponent controls. If it's tapped, put a stun counter
	// on it. Otherwise, tap it. (as AddSecondSpellTrigger, with a target)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CShackleSlingerCard::SetSecondSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShackleSlingerCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CShackleSlingerCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CShackleSlingerCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (pCard->GetOrientation()->IsTapped())
		CCardCounterModifier(STUN_COUNTER, 1).ApplyTo(pCard);
	else
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSlickshotVaultBusterCard::CSlickshotVaultBusterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Slickshot Vault-Buster"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// This creature gets +2/+0 as long as you've committed a crime this turn.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new OtjCrimeThisTurnComparer),
			Power(+2), Life(+0)));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CSpringSplasherCard::CSpringSplasherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spring Splasher"), CardType::Creature, CREATURE_TYPE2(Frog, Beast), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Whenever this creature attacks, target creature defending player controls gets -3/-0 until end of turn. (a creature an
	// opponent controls)
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CSpringSplasherCard::BeforeShrink, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CSpringSplasherCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -3, 0);
	return false;
}

//____________________________________________________________________________
//
CStoicSphinxCard::CStoicSphinxCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Stoic Sphinx"), CardType::Creature, CREATURE_TYPE(Sphinx), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(3))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Flying
	// This creature has hexproof as long as you haven't cast a spell this turn. (as the indestructible of Voice of the Blessed)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new OtjNoSpellCastThisTurnComparer),
			Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
#define VAMPIRE_ROGUE_A_TOKEN_NAME		_T("Vampire Rogue (A)")
#define VAMPIRE_ROGUE_A_TOKEN_ID		55311
#define BEAU_TOKEN_NAME					_T("Beau")
#define BEAU_TOKEN_ID					55312
#define ANGEL_K_TOKEN_NAME				_T("Angel (K)")
#define ANGEL_K_TOKEN_ID				55070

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

//____________________________________________________________________________
//
CAkultheUnrepentantCard::CAkultheUnrepentantCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Akul the Unrepentant"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Scorpion, Dragon, Rogue), nID,
		BLACK_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT, Power(5), Life(5))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Flying, trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Sacrifice three other creatures: You may put a creature card from your hand onto the battlefield. Activate only as a sorcery
	// and only once each turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddSacrificeCardCost(3, &m_OtherCreatureFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetMaxTurnUsageCount(1);
	cpAbility->SetAbilityText(_T("Put a creature card from your hand onto the battlefield. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAkultheUnrepentantCard::BeforePut));
	AddAbility(cpAbility.GetPointer());
}

bool CAkultheUnrepentantCard::BeforePut(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("creatures")),
		ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CAnnieFlashtheVeteranCard::CAnnieFlashtheVeteranCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Annie Flash, the Veteran"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Rogue), nID,
		_T("3") RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(5))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When Annie Flash enters, if you cast it, return target permanent card with mana value 3 or less from your graveyard to the
	// battlefield tapped.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CAnnieFlashtheVeteranCard::SetCastContext,
		&CAnnieFlashtheVeteranCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(new CardTypeComparer(CardType::_Permanent, false),
		new ConvertedManaCostComparer<std::less_equal<int>>(3)));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();

	// Whenever Annie Flash becomes tapped, exile the top two cards of your library. You may play those cards this turn.
	// Not implemented: cards can't be played from exile.
}

bool CAnnieFlashtheVeteranCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CAnnieFlashtheVeteranCard::BeforeReturn(CAbilityAction* pAction)
{
	LciReturnFromGraveyard(pAction->GetAssociatedCard(), pAction->GetController(), TRUE);
	return false;
}

//____________________________________________________________________________
//
CBaronBertramGraywaterCard::CBaronBertramGraywaterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Baron Bertram Graywater"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Noble), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(4))
	, m_nTokenTurn(-1)
	, m_SacrificeFilter(_T("another creature or artifact"), _T("other creatures or artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Whenever one or more tokens you control enter, create a 1/1 black Vampire Rogue creature token with lifelink. This ability
	// triggers only once each turn.
	OtjAddTokenEntersTrigger(this, &CBaronBertramGraywaterCard::BeforeVampire);

	// {1}{B}, Sacrifice another creature or artifact: Draw a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("Draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBaronBertramGraywaterCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CBaronBertramGraywaterCard::BeforeVampire(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && OtjFirstTimeThisTurn(GetGame(), m_nTokenTurn))
		CreateTokens(GetGame(), pAction->GetController(), VAMPIRE_ROGUE_A_TOKEN_NAME, VAMPIRE_ROGUE_A_TOKEN_ID, 1);
	return true;
}

bool CBaronBertramGraywaterCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBonnyPallClearcutterCard::CBonnyPallClearcutterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bonny Pall, Clearcutter"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Giant, Scout), nID,
		_T("3") GREEN_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBonnyPallClearcutterCard::OnSelected))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When Bonny Pall enters, create Beau, a legendary blue Ox creature token with "Beau's power and toughness are each equal to
	// the number of lands you control."
	AddEnterTrigger(this, &CBonnyPallClearcutterCard::BeforeBeau);

	// Whenever you attack, draw a card, then you may put a land card from your hand or graveyard onto the battlefield. (at the end
	// of the attacker declaration, as Harbin in BRO)
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CBonnyPallClearcutterCard::SetAttackContext,
		&CBonnyPallClearcutterCard::BeforeDraw);
}

bool CBonnyPallClearcutterCard::BeforeBeau(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), BEAU_TOKEN_NAME, BEAU_TOKEN_ID, 1);
	return true;
}

bool CBonnyPallClearcutterCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return MkmAttackedWithAtLeast(const_cast<CBonnyPallClearcutterCard*>(this), 1);
}

bool CBonnyPallClearcutterCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);

	std::vector<SelectionEntry> entries;
	ZoneId zones[] = { ZoneId::Hand, ZoneId::Graveyard };
	for (int z = 0; z < 2; ++z)
	{
		CZone* pZone = pController->GetZoneById(zones[z]);
		for (int i = 0; i < pZone->GetSize(); ++i)
		{
			CCard* pCard = pZone->GetAt(i);
			if (!pCard->GetCardType().IsLand())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Put %s onto the battlefield (from your %s)"), (LPCTSTR)pCard->GetCardName(TRUE),
				z == 0 ? _T("hand") : _T("graveyard"));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CBonnyPallClearcutterCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		ZoneId fromZone = pCard->GetZoneId();
		if (fromZone == ZoneId::Hand || fromZone == ZoneId::Graveyard)
			CMoveCardModifier(fromZone, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CBruseTarlRovingRancherCard::CBruseTarlRovingRancherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bruse Tarl, Roving Rancher"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(3))
{
	// Oxen you control have double strike.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new CreatureTypeComparer(CREATURE_TYPE(Ox), false),
			Power(+0), Life(+0), CreatureKeyword::DoubleStrike));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());

	// Whenever Bruse Tarl enters or attacks, exile the top card of your library. If it's a land card, create a 2/2 white Ox creature
	// token. Otherwise, you may cast it until the end of your next turn.
	// Partial: cards can't be played from exile, so a nonland card stays on top of the library.
	AddEnterTrigger(this, &CBruseTarlRovingRancherCard::BeforeExile);
	AddSelfAttackTrigger(this, &CBruseTarlRovingRancherCard::BeforeExile);
}

bool CBruseTarlRovingRancherCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if (!pCard->GetCardType().IsLand())
		return true;
	CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	CreateTokens(GetGame(), pController, OX_B_TOKEN_NAME, OX_B_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CCactusfolkSureshotCard::CCactusfolkSureshotCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cactusfolk Sureshot"), CardType::Creature, CREATURE_TYPE2(Plant, Mercenary), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
	, m_Ward(this)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// At the beginning of combat on your turn, other creatures you control with power 4 or greater gain trample and haste until end
	// of turn.
	AddStepTrigger<CCactusfolkSureshotCard>(this, NodeId::BeginningOfCombatStep, false, NULL, &CCactusfolkSureshotCard::BeforePump);
}

bool CCactusfolkSureshotCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature != this && GET_INTEGER(pCreature->GetPower()) >= 4)
			PumpCreature(pCreature, 0, 0, CreatureKeyword::Trample | CreatureKeyword::Haste);
	}
	return true;
}

//____________________________________________________________________________
//
CCongregationGryffCard::CCongregationGryffCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Congregation Gryff"), CardType::Creature, CREATURE_TYPE2(Hippogriff, Mount), nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(1), Life(4))
	, m_Saddle(this)
{
	// Flying, lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Whenever this creature attacks while saddled, it gets +X/+X until end of turn, where X is the number of Mounts you control.
	OtjAddSaddledAttackTrigger(this, &CCongregationGryffCard::SetSaddledContext, &CCongregationGryffCard::BeforePump);

	// Saddle 3
	m_Saddle.AddSaddleAbility(3);
}

bool CCongregationGryffCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CCongregationGryffCard::BeforePump(CAbilityAction* pAction)
{
	int nX = OtjCountPermanents(pAction->GetController(), CreatureTypeComparer(CREATURE_TYPE(Mount), false));
	if (nX > 0 && GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, nX, nX);
	return true;
}

//____________________________________________________________________________
//
CDocAurlockGrizzledGeniusCard::CDocAurlockGrizzledGeniusCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Doc Aurlock, Grizzled Genius"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Bear, Druid), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Spells you cast from your graveyard or from exile cost {2} less to cast.
	// Not implemented: the engine has no cost reduction by the zone the spell is cast from.

	// Plotting cards from your hand costs {2} less. (CPlotSupport looks for Doc Aurlock by name)
}

//____________________________________________________________________________
//
CHonestRutsteinCard::CHonestRutsteinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Honest Rutstein"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(2))
{
	// When Honest Rutstein enters, return target creature card from your graveyard to your hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CHonestRutsteinCard::BeforeReturn, false, Characteristic::Positive);
	SetGraveyardCreatureTarget(pTargeting);

	// Creature spells you cast cost {1} less to cast. (as Naiad of Hidden Coves in THB)
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this, new CardTypeComparer(CardType::Creature, false), _T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CHonestRutsteinCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CJemLightfooteSkyExplorerCard::CJemLightfooteSkyExplorerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Jem Lightfoote, Sky Explorer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Scout), nID,
		_T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// At the beginning of your end step, if you haven't cast a spell from your hand this turn, draw a card.
	// Partial: any spell cast this turn counts (as Inventive Wingsmith).
	AddStepTrigger(this, NodeId::EndStep, false, &CJemLightfooteSkyExplorerCard::SetEndStepContext,
		&CJemLightfooteSkyExplorerCard::BeforeDraw);
}

bool CJemLightfooteSkyExplorerCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->GetTurnCastedSpellCount() == 0;
}

bool CJemLightfooteSkyExplorerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CJolenePlunderingPugilistCard::CJolenePlunderingPugilistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jolene, Plundering Pugilist"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Mercenary), nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(2))
	, m_TreasureFilter(_T("a Treasure"), _T("Treasures"), new CardTypeComparer(CardType::Treasure, false))
{
	// Whenever you attack with one or more creatures with power 4 or greater, create a Treasure token. (at the end of the attacker
	// declaration, as Harbin in BRO)
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CJolenePlunderingPugilistCard::SetAttackContext,
		&CJolenePlunderingPugilistCard::BeforeTreasure);

	// {1}{R}, Sacrifice a Treasure: Jolene deals 1 damage to any target.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") RED_MANA_TEXT, NewAnyTargetComparer(), TRUE));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_TreasureFilter);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("1 damage to any target. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJolenePlunderingPugilistCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CJolenePlunderingPugilistCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (GetGame()->GetActivePlayer() != GetController())
		return false;
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	for (int i = 0; i < attackers.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(attackers.GetAt(i));
		if (pCreature && GET_INTEGER(pCreature->GetPower()) >= 4)
			return true;
	}
	return false;
}

bool CJolenePlunderingPugilistCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CJolenePlunderingPugilistCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CKambalProfiteeringMayorCard::CKambalProfiteeringMayorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kambal, Profiteering Mayor"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Advisor), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(4))
{
	// Whenever one or more tokens your opponents control enter, for each of them, create a tapped token that's a copy of it. This
	// ability triggers only once each turn.
	// Not implemented: the engine can't create a token that's a copy of another token.

	// Whenever one or more tokens you control enter, each opponent loses 1 life and you gain 1 life.
	// Partial: it triggers for each token.
	OtjAddTokenEntersTrigger(this, &CKambalProfiteeringMayorCard::BeforeDrain);
}

bool CKambalProfiteeringMayorCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponentsAndGain(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKraumViolentCacophonyCard::CKraumViolentCacophonyCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Kraum, Violent Cacophony"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Zombie, Horror), nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(3))
{
	// Flying
	// Whenever you cast your second spell each turn, put a +1/+1 counter on Kraum and draw a card.
	AddSecondSpellTrigger(this, &CKraumViolentCacophonyCard::SetSecondSpellContext, &CKraumViolentCacophonyCard::BeforeDraw);
}

bool CKraumViolentCacophonyCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CKraumViolentCacophonyCard::BeforeDraw(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLazavFamiliarStrangerCard::CLazavFamiliarStrangerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lazav, Familiar Stranger"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Shapeshifter), nID,
		_T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(4))
	, m_nCrimeTurn(-1)
{
	// Whenever you commit a crime, put a +1/+1 counter on Lazav. Then you may exile a card from a graveyard. If a creature card was
	// exiled this way, you may have Lazav become a copy of that card until end of turn. This ability triggers only once each turn.
	// Partial: only the counter (the engine can't make a permanent become a copy of a card until end of turn).
	OtjAddCrimeTrigger(this, &CLazavFamiliarStrangerCard::BeforeCounter);
}

bool CLazavFamiliarStrangerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && OtjFirstTimeThisTurn(GetGame(), m_nCrimeTurn))
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CMalcolmtheEyesCard::CMalcolmtheEyesCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Malcolm, the Eyes"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Siren, Pirate), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
{
	// Flying, haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever you cast your second spell each turn, investigate.
	AddSecondSpellTrigger(this, &CMalcolmtheEyesCard::SetSecondSpellContext, &CMalcolmtheEyesCard::BeforeInvestigate);
}

bool CMalcolmtheEyesCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CMalcolmtheEyesCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMarchesaDealerofDeathCard::CMarchesaDealerofDeathCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Marchesa, Dealer of Death"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Rogue), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT, Power(3), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMarchesaDealerofDeathCard::OnSelected))
{
	// Whenever you commit a crime, you may pay {1}. If you do, look at the top two cards of your library. Put one of them into your
	// hand and the other into your graveyard. (as OtjAddCrimeTrigger; the payment as Lingering Phantom in DOM)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(CRIME_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMarchesaDealerofDeathCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool CMarchesaDealerofDeathCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	int nCount = pLibrary->GetSize() < 2 ? pLibrary->GetSize() : 2;
	if (nCount == 0)
		return true;

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < nCount; ++i)
	{
		CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1 - i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CMarchesaDealerofDeathCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Library)
			continue;
		if (it->bSelected)
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		else
			CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CMiriamHerdWhispererCard::CMiriamHerdWhispererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Miriam, Herd Whisperer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Druid), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(2))
{
	// During your turn, Mounts and Vehicles you control have hexproof.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Mount), false), new VehicleComparer),
				new OtjControllersTurnComparer),
			Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
	AddAbility(cpAbility.GetPointer());

	// Whenever a Mount or Vehicle you control attacks, put a +1/+1 counter on it. (the attacking creature is kept by the context)
	counted_ptr<WoeAttackAbility> cpTrigger(::CreateObject<WoeAttackAbility>(this));
	cpTrigger->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpTrigger->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpTrigger->SetContextFunction(WoeAttackAbility::ContextFunction(this, &CMiriamHerdWhispererCard::SetAttackContext));
	cpTrigger->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMiriamHerdWhispererCard::BeforeCounter));
	AddAbility(cpTrigger.GetPointer());
}

bool CMiriamHerdWhispererCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	if (!pCreature || !(CreatureTypeComparer(CREATURE_TYPE(Mount), false)(pCreature) || VehicleComparer()(pCreature)))
		return false;
	triggerContext.nValue1 = (int)pCreature;
	return true;
}

bool CMiriamHerdWhispererCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCreature = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCreature, 1);
	return true;
}

//____________________________________________________________________________
//
CRakdostheMuscleCard::CRakdostheMuscleCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Rakdos, the Muscle"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Demon, Mercenary), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT, Power(6), Life(5))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Flying, trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever you sacrifice another creature, exile cards equal to its mana value from the top of target player's library. Until
	// your next end step, you may play those cards, and mana of any type can be spent to cast those spells.
	// Not implemented: cards can't be played from exile.

	// Sacrifice another creature: Rakdos gains indestructible until end of turn. Tap it. Activate only once each turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
	cpAbility->SetMaxTurnUsageCount(1);
	cpAbility->SetAbilityText(_T("Indestructible until end of turn; tap it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRakdostheMuscleCard::BeforeIndestructible));
	AddAbility(cpAbility.GetPointer());
}

bool CRakdostheMuscleCard::BeforeIndestructible(CAbilityAction* pAction)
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
CRuthlessLawbringerCard::CRuthlessLawbringerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ruthless Lawbringer"), CardType::Creature, CREATURE_TYPE2(Vampire, Assassin), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(2))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// When this creature enters, you may sacrifice another creature. When you do, destroy target nonland permanent. (one optional
	// trigger: the permanent is chosen first and the creature is sacrificed as it resolves, as Unscrupulous Contractor)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRuthlessLawbringerCard::BeforeSacrifice, true, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
}

bool CRuthlessLawbringerCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = m_OtherCreatureFilter.CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return false;
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_OtherCreatureFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (m_OtherCreatureFilter.CountIncluded(pBattlefield->GetCardContainer()) >= nBefore)
		return false;

	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pController);
	return false;
}

//____________________________________________________________________________
//
CSatorutheInfiltratorCard::CSatorutheInfiltratorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Satoru, the Infiltrator"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Human, Ninja, Rogue), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever Satoru and/or one or more other nontoken creatures you control enter, if none of them were cast or no mana was spent
	// to cast them, draw a card.
	// Partial: it triggers for each creature that wasn't cast (a plotted creature, cast without mana, doesn't count).
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new NegateCardComparer(new CardTypeComparer(CardType::Token, false)));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSatorutheInfiltratorCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSatorutheInfiltratorCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CSatorutheInfiltratorCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType != MoveType::Cast;
}

bool CSatorutheInfiltratorCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSelvalaEagerTrailblazerCard::CSelvalaEagerTrailblazerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Selvala, Eager Trailblazer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elf, Scout), nID,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(5))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever you cast a creature spell, create a 1/1 red Mercenary creature token with "{T}: Target creature you control gets
	// +1/+0 until end of turn. Activate only as a sorcery."
	OtjAddCreatureCastTrigger(this, &CSelvalaEagerTrailblazerCard::BeforeMercenary);

	// {T}: Choose a color. Add one mana of that color for each different power among creatures you control.
	// Not implemented: the engine has no mana ability with a variable amount.
}

bool CSelvalaEagerTrailblazerCard::BeforeMercenary(CAbilityAction* pAction)
{
	OtjCreateMercenaries(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSeraphicSteedCard::CSeraphicSteedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Seraphic Steed"), CardType::Creature, CREATURE_TYPE2(Unicorn, Mount), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Saddle(this)
{
	// First strike, lifelink
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// Whenever this creature attacks while saddled, create a 3/3 white Angel creature token with flying.
	OtjAddSaddledAttackTrigger(this, &CSeraphicSteedCard::SetSaddledContext, &CSeraphicSteedCard::BeforeAngel);

	// Saddle 4
	m_Saddle.AddSaddleAbility(4);
}

bool CSeraphicSteedCard::SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return m_Saddle.IsSaddled() != FALSE;
}

bool CSeraphicSteedCard::BeforeAngel(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ANGEL_K_TOKEN_NAME, ANGEL_K_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CTheGitrogRavenousRideCard::CTheGitrogRavenousRideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("The Gitrog, Ravenous Ride"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Frog, Horror, Mount), nID,
		_T("3") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(5))
	, m_Saddle(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTheGitrogRavenousRideCard::OnSelected))
{
	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever The Gitrog deals combat damage to a player, you may sacrifice a creature that saddled it this turn. If you do, draw
	// X cards, then put up to X land cards from your hand onto the battlefield tapped, where X is the sacrificed creature's power.
	// (as AddCombatDamagePlayerTrigger, optional)
	counted_ptr<AfrCombatDamageAbility> cpAbility(::CreateObject<AfrCombatDamageAbility>(this));
	cpAbility->SetOptionalType(AfrCombatDamageAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheGitrogRavenousRideCard::BeforeSacrifice));
	AddAbility(cpAbility.GetPointer());

	// Saddle 1
	m_Saddle.AddSaddleAbility(1);
}

bool CTheGitrogRavenousRideCard::BeforeSacrifice(CAbilityAction* pAction)
{
	std::vector<CCard*> saddlers;
	m_Saddle.GetSaddlers(saddlers);
	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < saddlers.size(); ++i)
	{
		if (saddlers[i]->GetZoneId() != ZoneId::Battlefield || saddlers[i]->GetController() != pAction->GetController())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)saddlers[i];
		entry.cpAssociatedCard = saddlers[i];
		entry.strText.Format(_T("Sacrifice %s"), (LPCTSTR)saddlers[i]->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pAction->GetController());
	return true;
}

void CTheGitrogRavenousRideCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>((CCard*)it->dwContext);
		if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
			continue;
		int nX = GET_INTEGER(pCreature->GetPower());
		SacrificeSelf(pCreature, pSelectionPlayer);
		if (pCreature->GetZoneId() == ZoneId::Battlefield || nX <= 0)
			continue;

		DrawCards(GetGame(), pSelectionPlayer, nX);

		// The lands put onto the battlefield are tapped afterwards
		std::vector<CCard*> lands;
		CZone* pHand = pSelectionPlayer->GetZoneById(ZoneId::Hand);
		for (int i = 0; i < pHand->GetSize(); ++i)
			if (pHand->GetAt(i)->GetCardType().IsLand())
				lands.push_back(pHand->GetAt(i));
		ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Hand, 0, nX, CCardFilter::GetFilter(_T("lands")),
			ZoneId::Battlefield, MoveType::Others);
		for (size_t i = 0; i < lands.size(); ++i)
			if (lands[i]->GetZoneId() == ZoneId::Battlefield && !lands[i]->GetOrientation()->IsTapped())
				CCardOrientationModifier(TRUE).ApplyTo(lands[i]);
	}
}

//____________________________________________________________________________
//
CVialSmasherGleefulGrenadierCard::CVialSmasherGleefulGrenadierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vial Smasher, Gleeful Grenadier"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Goblin, Mercenary), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, Power(3), Life(2))
{
	// Whenever another outlaw you control enters, Vial Smasher deals 1 damage to target opponent.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new OutlawComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVialSmasherGleefulGrenadierCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVialSmasherGleefulGrenadierCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CVialSmasherGleefulGrenadierCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard != this;
}

bool CVialSmasherGleefulGrenadierCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CWrangleroftheDamnedCard::CWrangleroftheDamnedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wrangler of the Damned"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(1), Life(4))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// At the beginning of your end step, if you haven't cast a spell from your hand this turn, create a 2/2 white Spirit creature
	// token with flying.
	// Partial: any spell cast this turn counts (as Inventive Wingsmith).
	AddStepTrigger(this, NodeId::EndStep, false, &CWrangleroftheDamnedCard::SetEndStepContext, &CWrangleroftheDamnedCard::BeforeSpirit);
}

bool CWrangleroftheDamnedCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->GetTurnCastedSpellCount() == 0;
}

bool CWrangleroftheDamnedCard::BeforeSpirit(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_Z_TOKEN_NAME, SPIRIT_Z_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CWylieDukeAtiinHeroCard::CWylieDukeAtiinHeroCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wylie Duke, Atiin Hero"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Ranger), nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever Wylie Duke becomes tapped, you gain 1 life and draw a card. (as Attentive Sunscribe in LCI)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
						   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWylieDukeAtiinHeroCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CWylieDukeAtiinHeroCard::BeforeDraw(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
COasisGardenerCard::COasisGardenerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Oasis Gardener"), CardType::_ArtifactCreature, CREATURE_TYPE(Scarecrow), nID,
		_T("3"), Power(2), Life(2))
{
	// When this creature enters, you gain 2 life.
	AddEnterTrigger(this, &COasisGardenerCard::BeforeLife);

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);
}

bool COasisGardenerCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CRedrockSentinelCard::CRedrockSentinelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Redrock Sentinel"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("3"), Power(2), Life(4))
	, m_LandFilter(_T("a land"), _T("lands"), new CardTypeComparer(CardType::_Land, false))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// {2}, {T}, Sacrifice a land: Draw a card and create a Treasure token.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_LandFilter);
	cpAbility->SetAbilityText(_T("Draw a card and create a Treasure token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRedrockSentinelCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CRedrockSentinelCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSilverDeputyCard::CSilverDeputyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Silver Deputy"), CardType::_ArtifactCreature, CREATURE_TYPE(Mercenary), nID,
		_T("2"), Power(1), Life(2))
	, m_BasicOrDesertFilter(_T("a basic land card or a Desert card"), _T("basic land cards or Desert cards"),
		OtjNewBasicOrDesertComparer())
{
	// When this creature enters, you may search your library for a basic land card or a Desert card, reveal it, then shuffle and put
	// it on top.
	AddEnterTrigger(this, &CSilverDeputyCard::BeforeSearch, true);

	// {T}: Target creature you control gets +1/+0 until end of turn. Activate only as a sorcery. (as the Mercenary token)
	counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
			_T(""),
			Power(+1), Life(+0),
			CreatureKeyword::Null, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	AddAbility(cpAbility.GetPointer());
}

bool CSilverDeputyCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToTop(GetGame(), pAction->GetController(), &m_BasicOrDesertFilter);
	return true;
}

//____________________________________________________________________________
//
CSterlingHoundCard::CSterlingHoundCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sterling Hound"), CardType::_ArtifactCreature, CREATURE_TYPE(Dog), nID,
		_T("3"), Power(3), Life(2))
{
	// When this creature enters, surveil 2.
	AddEnterTrigger(this, &CSterlingHoundCard::BeforeSurveil);
}

bool CSterlingHoundCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTombTrawlerCard::CTombTrawlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tomb Trawler"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("2"), Power(0), Life(4))
{
	// {2}: Put target card from your graveyard on the bottom of your library.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new TrueCardComparer, FALSE));
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityText(_T("Put target card from your graveyard on the bottom of your library. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTombTrawlerCard::BeforeBottom));
	AddAbility(cpAbility.GetPointer());
}

bool CTombTrawlerCard::BeforeBottom(CAbilityAction* pAction)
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
