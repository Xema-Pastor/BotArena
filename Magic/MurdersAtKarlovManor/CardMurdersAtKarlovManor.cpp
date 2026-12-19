#include "stdafx.h"
#include "CardMurdersAtKarlovManor.h"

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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CCommercialDistrictCard);
		DEFINE_CARD(CElegantParlorCard);
		DEFINE_CARD(CHedgeMazeCard);
		DEFINE_CARD(CLushPorticoCard);
		DEFINE_CARD(CMeticulousArchiveCard);
		DEFINE_CARD(CRaucousTheaterCard);
		DEFINE_CARD(CShadowyBackstreetCard);
		DEFINE_CARD(CThunderingFallsCard);
		DEFINE_CARD(CUndercitySewersCard);
		DEFINE_CARD(CUndergroundMortuaryCard);
		DEFINE_CARD(CEscapeTunnelCard);
		DEFINE_CARD(CPublicThoroughfareCard);
		DEFINE_CARD(CSceneoftheCrimeCard);
		DEFINE_CARD(CKayaSpiritsJusticeCard);
		DEFINE_CARD(CAirtightAlibiCard);
		DEFINE_CARD(CAKillerAmongUsCard);
		DEFINE_CARD(CBloodSpatterAnalysisCard);
		DEFINE_CARD(CBuriedintheGardenCard);
		DEFINE_CARD(CCaseoftheCrimsonPulseCard);
		DEFINE_CARD(CCaseoftheFilchedFalconCard);
		DEFINE_CARD(CCaseoftheGatewayExpressCard);
		DEFINE_CARD(CCaseoftheGorgonsKissCard);
		DEFINE_CARD(CCaseoftheLockedHothouseCard);
		DEFINE_CARD(CCaseofthePilferedProofCard);
		DEFINE_CARD(CCaseoftheRansackedLabCard);
		DEFINE_CARD(CCaseoftheShatteredPactCard);
		DEFINE_CARD(CCaseoftheStashedSkeletonCard);
		DEFINE_CARD(CCaseoftheTrampledGardenCard);
		DEFINE_CARD(CCaseoftheUneatenFeastCard);
		DEFINE_CARD(CChalkOutlineCard);
		DEFINE_CARD(CConnectingtheDotsCard);
		DEFINE_CARD(CConvenientTargetCard);
		DEFINE_CARD(CCuriousInquiryCard);
		DEFINE_CARD(CDramaticAccusationCard);
		DEFINE_CARD(CDueDiligenceCard);
		DEFINE_CARD(CFaeFlightCard);
		DEFINE_CARD(CIllicitMasqueradeCard);
		DEFINE_CARD(CInsidiousRootsCard);
		DEFINE_CARD(CLeylineoftheGuildpactCard);
		DEFINE_CARD(CLostintheMazeCard);
		DEFINE_CARD(CMakeshiftBindingCard);
		DEFINE_CARD(CProftsEideticMemoryCard);
		DEFINE_CARD(CSoulEnervationCard);
		DEFINE_CARD(CUndergrowthReconCard);
		DEFINE_CARD(CWarleadersCallCard);
		DEFINE_CARD(CCandlestickCard);
		DEFINE_CARD(CCryptexCard);
		DEFINE_CARD(CCrypticCoatCard);
		DEFINE_CARD(CDetectivesSatchelCard);
		DEFINE_CARD(CKnifeCard);
		DEFINE_CARD(CKrovodHaunchCard);
		DEFINE_CARD(CLeadPipeCard);
		DEFINE_CARD(CMagnifyingGlassCard);
		DEFINE_CARD(CPolygraphOrbCard);
		DEFINE_CARD(CRopeCard);
		DEFINE_CARD(CThinkingCapCard);
		DEFINE_CARD(CWrenchCard);
		DEFINE_CARD(CAnalyzethePollenCard);
		DEFINE_CARD(CAnzragsRampageCard);
		DEFINE_CARD(CAudiencewithTrostaniCard);
		DEFINE_CARD(CBiteDownonCrimeCard);
		DEFINE_CARD(CBreakOutCard);
		DEFINE_CARD(CCallaSurpriseWitnessCard);
		DEFINE_CARD(CCeaseDesistCard);
		DEFINE_CARD(CCerebralConfiscationCard);
		DEFINE_CARD(CDeadlyComplicationCard);
		DEFINE_CARD(CDeadlyCoverUpCard);
		DEFINE_CARD(CDoppelgangCard);
		DEFINE_CARD(CExtractaConfessionCard);
		DEFINE_CARD(CFlotsamJetsamCard);
		DEFINE_CARD(CFussBotherCard);
		DEFINE_CARD(CHardHittingQuestionCard);
		DEFINE_CARD(CHideinPlainSightCard);
		DEFINE_CARD(CHustleBustleCard);
		DEFINE_CARD(CIllTimedExplosionCard);
		DEFINE_CARD(CMacabreReconstructionCard);
		DEFINE_CARD(CNoWitnessesCard);
		DEFINE_CARD(CPickYourPoisonCard);
		DEFINE_CARD(CPushPullCard);
		DEFINE_CARD(CSlimeAgainstHumanityCard);
		DEFINE_CARD(CSoulSearchCard);
		DEFINE_CARD(CSuspiciousDetonationCard);
		DEFINE_CARD(CTheyWentThisWayCard);
		DEFINE_CARD(CTorchtheWitnessCard);
		DEFINE_CARD(CWorldsoulsRageCard);
		DEFINE_CARD(CArchdruidsCharmCard);
		DEFINE_CARD(CAuspiciousArrivalCard);
		DEFINE_CARD(CBehindtheMaskCard);
		DEFINE_CARD(CCaughtRedHandedCard);
		DEFINE_CARD(CDeduceCard);
		DEFINE_CARD(CDemandAnswersCard);
		DEFINE_CARD(CDragtheCanalCard);
		DEFINE_CARD(CEliminatetheImpossibleCard);
		DEFINE_CARD(CExposetheCulpritCard);
		DEFINE_CARD(CFanaticalStrengthCard);
		DEFINE_CARD(CFeloniousRageCard);
		DEFINE_CARD(CGalvanizeCard);
		DEFINE_CARD(CGetaLegUpCard);
		DEFINE_CARD(CIntrudeontheMindCard);
		DEFINE_CARD(CItDoesntAddUpCard);
		DEFINE_CARD(CLongGoodbyeCard);
		DEFINE_CARD(CMakeYourMoveCard);
		DEFINE_CARD(CNoMoreLiesCard);
		DEFINE_CARD(CNotonMyWatchCard);
		DEFINE_CARD(COfficiousInterrogationCard);
		DEFINE_CARD(COntheJobCard);
		DEFINE_CARD(COutColdCard);
		DEFINE_CARD(CPresumedDeadCard);
		DEFINE_CARD(CReasonableDoubtCard);
		DEFINE_CARD(CSlicefromtheShadowsCard);
		DEFINE_CARD(CSuddenSetbackCard);
		DEFINE_CARD(CTheChaseIsOnCard);
		DEFINE_CARD(CToxinAnalysisCard);
		DEFINE_CARD(CTreacherousGreedCard);
		DEFINE_CARD(CUnauthorizedExitCard);
		DEFINE_CARD(CKyloxsVoltstriderCard);
		DEFINE_CARD(CAbsolvingLammasuCard);
		DEFINE_CARD(CAureliasVindicatorCard);
		DEFINE_CARD(CCaseFileAuditorCard);
		DEFINE_CARD(CDefenestratedPhantomCard);
		DEFINE_CARD(CEssenceofAntiquityCard);
		DEFINE_CARD(CForumFamiliarCard);
		DEFINE_CARD(CGriffnautTrackerCard);
		DEFINE_CARD(CHaazdaVigilanteCard);
		DEFINE_CARD(CInsideSourceCard);
		DEFINE_CARD(CKarlovWatchdogCard);
		DEFINE_CARD(CMarketwatchPhantomCard);
		DEFINE_CARD(CMuseumNightwatchCard);
		DEFINE_CARD(CNeighborhoodGuardianCard);
		DEFINE_CARD(CNoviceInspectorCard);
		DEFINE_CARD(CPerimeterEnforcerCard);
		DEFINE_CARD(CSanctuaryWallCard);
		DEFINE_CARD(CSeasonedConsultantCard);
		DEFINE_CARD(CUnyieldingGatekeeperCard);
		DEFINE_CARD(CWojekInvestigatorCard);
		DEFINE_CARD(CAftermathAnalystCard);
		DEFINE_CARD(CAxebaneFeroxCard);
		DEFINE_CARD(CGlintWeaverCard);
		DEFINE_CARD(CGreenbeltRadicalCard);
		DEFINE_CARD(CLoxodonEavesdropperCard);
		DEFINE_CARD(CNervousGardenerCard);
		DEFINE_CARD(CPompousGadaboutCard);
		DEFINE_CARD(CRubblebeltMaverickCard);
		DEFINE_CARD(CSampleCollectorCard);
		DEFINE_CARD(CSharpEyedRookieCard);
		DEFINE_CARD(CTopiaryPantherCard);
		DEFINE_CARD(CTunnelTipsterCard);
		DEFINE_CARD(CVengefulCreeperCard);
		DEFINE_CARD(CVituGhaziInspectorCard);
		DEFINE_CARD(CBolracClanBasherCard);
		DEFINE_CARD(CCorneredCrookCard);
		DEFINE_CARD(CCrimeNovelistCard);
		DEFINE_CARD(CFranticScapegoatCard);
		DEFINE_CARD(CFugitiveCodebreakerCard);
		DEFINE_CARD(CGearbaneOrangutanCard);
		DEFINE_CARD(CHarriedDronesmithCard);
		DEFINE_CARD(CIncineratoroftheGuiltyCard);
		DEFINE_CARD(CInnocentBystanderCard);
		DEFINE_CARD(CKrenkoBaronofTinStreetCard);
		DEFINE_CARD(CKrenkosBuzzcrusherCard);
		DEFINE_CARD(CLamplightPhoenixCard);
		DEFINE_CARD(COffenderatLargeCard);
		DEFINE_CARD(CPersonofInterestCard);
		DEFINE_CARD(CPyrotechnicPerformerCard);
		DEFINE_CARD(CRecklessDetectiveCard);
		DEFINE_CARD(CRedHerringCard);
		DEFINE_CARD(CRubblebeltBraggartCard);
		DEFINE_CARD(CVengefulTrackerCard);
		DEFINE_CARD(CAgencyCoronerCard);
		DEFINE_CARD(CAlleyAssailantCard);
		DEFINE_CARD(CBarbedServitorCard);
		DEFINE_CARD(CBasilicaStalkerCard);
		DEFINE_CARD(CClandestineMeddlerCard);
		DEFINE_CARD(CFesterleechCard);
		DEFINE_CARD(CHomicideInvestigatorCard);
		DEFINE_CARD(CHuntedBonebruteCard);
		DEFINE_CARD(CLeeringOnlookerCard);
		DEFINE_CARD(CMassacreGirlKnownKillerCard);
		DEFINE_CARD(CNightdrinkerMoroiiCard);
		DEFINE_CARD(CPersuasiveInterrogatorsCard);
		DEFINE_CARD(CRepeatOffenderCard);
		DEFINE_CARD(CRotFarmMortipedeCard);
		DEFINE_CARD(CSlimyDualleechCard);
		DEFINE_CARD(CSnarlingGorehoundCard);
		DEFINE_CARD(CUndercityEliminatorCard);
		DEFINE_CARD(CUnscrupulousAgentCard);
		DEFINE_CARD(CVeinRipperCard);
		DEFINE_CARD(CAgencyOutfitterCard);
		DEFINE_CARD(CBenthicCriminologistsCard);
		DEFINE_CARD(CBubbleSmugglerCard);
		DEFINE_CARD(CColdCaseCrackerCard);
		DEFINE_CARD(CCrimestopperSpriteCard);
		DEFINE_CARD(CExitSpecialistCard);
		DEFINE_CARD(CForensicGadgeteerCard);
		DEFINE_CARD(CForensicResearcherCard);
		DEFINE_CARD(CFurtiveCourierCard);
		DEFINE_CARD(CHotshotInvestigatorsCard);
		DEFINE_CARD(CJadedAnalystCard);
		DEFINE_CARD(CLivingConundrumCard);
		DEFINE_CARD(CMistwaySpyCard);
		DEFINE_CARD(CProjektorInspectorCard);
		DEFINE_CARD(CSteamcoreScholarCard);
		DEFINE_CARD(CSurveillanceMonitorCard);
		DEFINE_CARD(CAgrusKosSpiritofJusticeCard);
		DEFINE_CARD(CAlquistProftMasterSleuthCard);
		DEFINE_CARD(CAureliatheLawAboveCard);
		DEFINE_CARD(CCrowdControlWardenCard);
		DEFINE_CARD(CCuriousCadaverCard);
		DEFINE_CARD(CDogWalkerCard);
		DEFINE_CARD(CEvidenceExaminerCard);
		DEFINE_CARD(CEzrimAgencyChiefCard);
		DEFINE_CARD(CFaerieSnoopCard);
		DEFINE_CARD(CGadgetTechnicianCard);
		DEFINE_CARD(CGleamingGeardrakeCard);
		DEFINE_CARD(CGraniteWitnessCard);
		DEFINE_CARD(CIzoniCenteroftheWebCard);
		DEFINE_CARD(CKellanInquisitiveProdigyCard);
		DEFINE_CARD(CKraulWhipcrackerCard);
		DEFINE_CARD(CMeddlingYouthsCard);
		DEFINE_CARD(CMelekReforgedResearcherCard);
		DEFINE_CARD(CNivMizzetGuildpactCard);
		DEFINE_CARD(CPrivateEyeCard);
		DEFINE_CARD(CRakdosPatronofChaosCard);
		DEFINE_CARD(CRakishScoundrelCard);
		DEFINE_CARD(CRiftburstHellionCard);
		DEFINE_CARD(CRuneBrandJugglerCard);
		DEFINE_CARD(CSanguineSaviorCard);
		DEFINE_CARD(CShadyInformantCard);
		DEFINE_CARD(CSumalaSentryCard);
		DEFINE_CARD(CTeysaOpulentOligarchCard);
		DEFINE_CARD(CTinStreetGossipCard);
		DEFINE_CARD(CTolsimirMidnightsLightCard);
		DEFINE_CARD(CTomikWielderofLawCard);
		DEFINE_CARD(CTrostaniThreeWhispersCard);
		DEFINE_CARD(CUndercoverCrocodelfCard);
		DEFINE_CARD(CVannifarEvolvedEnigmaCard);
		DEFINE_CARD(CVojaJawsoftheConclaveCard);
		DEFINE_CARD(CWispdrinkerVampireCard);
		DEFINE_CARD(CYarusRoaroftheOldGodsCard);
		DEFINE_CARD(CGravestoneStriderCard);
		DEFINE_CARD(CLumberingLaundryCard);
		DEFINE_CARD(CMagneticSnufflerCard);
		DEFINE_CARD(CSanitationAutomatonCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
CMkmSurveilLandBase::CMkmSurveilLandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes,
	LPCTSTR strMana1, LPCTSTR strMana2)
	: CDmuDualBase(pGame, strCardName, nID, landTypes, strMana1, strMana2)
{
	// When this land enters, surveil 1.
	AddEnterTrigger(this, &CMkmSurveilLandBase::BeforeSurveil);
}

bool CMkmSurveilLandBase::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCommercialDistrictCard::CCommercialDistrictCard(CGame* pGame, UINT nID)
	: CMkmSurveilLandBase(pGame, _T("Commercial District"), nID, CardType::Mountain | CardType::Forest,
		RED_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CElegantParlorCard::CElegantParlorCard(CGame* pGame, UINT nID)
	: CMkmSurveilLandBase(pGame, _T("Elegant Parlor"), nID, CardType::Mountain | CardType::Plains,
		RED_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CHedgeMazeCard::CHedgeMazeCard(CGame* pGame, UINT nID)
	: CMkmSurveilLandBase(pGame, _T("Hedge Maze"), nID, CardType::Forest | CardType::Island,
		GREEN_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CLushPorticoCard::CLushPorticoCard(CGame* pGame, UINT nID)
	: CMkmSurveilLandBase(pGame, _T("Lush Portico"), nID, CardType::Forest | CardType::Plains,
		GREEN_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CMeticulousArchiveCard::CMeticulousArchiveCard(CGame* pGame, UINT nID)
	: CMkmSurveilLandBase(pGame, _T("Meticulous Archive"), nID, CardType::Plains | CardType::Island,
		WHITE_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CRaucousTheaterCard::CRaucousTheaterCard(CGame* pGame, UINT nID)
	: CMkmSurveilLandBase(pGame, _T("Raucous Theater"), nID, CardType::Swamp | CardType::Mountain,
		BLACK_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CShadowyBackstreetCard::CShadowyBackstreetCard(CGame* pGame, UINT nID)
	: CMkmSurveilLandBase(pGame, _T("Shadowy Backstreet"), nID, CardType::Plains | CardType::Swamp,
		WHITE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CThunderingFallsCard::CThunderingFallsCard(CGame* pGame, UINT nID)
	: CMkmSurveilLandBase(pGame, _T("Thundering Falls"), nID, CardType::Island | CardType::Mountain,
		BLUE_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CUndercitySewersCard::CUndercitySewersCard(CGame* pGame, UINT nID)
	: CMkmSurveilLandBase(pGame, _T("Undercity Sewers"), nID, CardType::Island | CardType::Swamp,
		BLUE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CUndergroundMortuaryCard::CUndergroundMortuaryCard(CGame* pGame, UINT nID)
	: CMkmSurveilLandBase(pGame, _T("Underground Mortuary"), nID, CardType::Swamp | CardType::Forest,
		BLACK_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CEscapeTunnelCard::CEscapeTunnelCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Escape Tunnel"), nID)
{
	// {T}, Sacrifice this land: Search your library for a basic land card, put it onto the battlefield tapped, then shuffle.
	// (as Evolving Wilds)
	{
		counted_ptr<CActivatedAbility<CSearchLibrarySpell>> cpAbility(
			::CreateObject<CActivatedAbility<CSearchLibrarySpell>>(this,
				_T(""),
				CCardFilter::GetFilter(_T("basic lands")),
				ZoneId::Battlefield, FALSE, TRUE, TRUE));

		cpAbility->SetSearchCount(MinimumValue(0), MaximumValue(1));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();

		AddAbility(cpAbility.GetPointer());
	}

	// {T}, Sacrifice this land: Target creature with power 2 or less can't be blocked this turn.
	{
		counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
				_T(""),
				Power(+0), Life(+0),
				CreatureKeyword::Unblockable, CreatureKeyword::Null,
				TRUE, PreventableType::NotPreventable));

		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new CreaturePowerComparer<std::less_equal<int>>(2));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CPublicThoroughfareCard::CPublicThoroughfareCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Public Thoroughfare"), nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CPublicThoroughfareCard::OnSelected))
{
	// This land enters tapped.
	SetIntoPlayTapped();

	// When this land enters, sacrifice it unless you tap an untapped artifact or land you control.
	AddEnterTrigger(this, &CPublicThoroughfareCard::BeforeTapOrSacrifice);

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);
}

bool CPublicThoroughfareCard::BeforeTapOrSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	std::vector<SelectionEntry> entries;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard == this || pCard->GetOrientation()->IsTapped())
			continue;
		if (!pCard->GetCardType().IsArtifact() && !pCard->GetCardType().IsLand())
			continue;

		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Tap %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText.Format(_T("Sacrifice %s"), GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CPublicThoroughfareCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && !pCard->GetOrientation()->IsTapped())
				CCardOrientationModifier(TRUE).ApplyTo(pCard);
			else
				SacrificeSelf(this, pSelectionPlayer);
			return;
		}
}

//____________________________________________________________________________
//
CSceneoftheCrimeCard::CSceneoftheCrimeCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Scene of the Crime"), nID, CardType::NonbasicLand | CardType::Artifact | CardType::Clue)
{
	// This land enters tapped.
	SetIntoPlayTapped();

	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {T}, Tap an untapped creature you control: Add one mana of any color. (as Springleaf Drum)
	m_CreatureFilter.AddComparer(new AnyCreatureComparer);

	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddTapCardCost(1, &m_CreatureFilter);
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, Sacrifice this land: Draw a card.
	{
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("2"), 1));
		cpAbility->AddSacrificeCost();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CKayaSpiritsJusticeCard::CKayaSpiritsJusticeCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Kaya, Spirits' Justice"), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, PlaneswalkerType::Kaya, 3)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKayaSpiritsJusticeCard::OnExileSelected))
{
	// Not implemented: Whenever one or more creatures you control and/or creature cards in your graveyard are put into
	// exile, you may choose a creature card from among them. Until end of turn, target token you control becomes a copy of
	// it, except it has flying.

	// +2: Surveil 2, then exile a card from a graveyard.
	AddLoyaltyAbility(this, +2, _T("Surveil 2, then exile a card from a graveyard Activates"), &CKayaSpiritsJusticeCard::BeforeSurveil);

	// +1: Create a 1/1 white and black Spirit creature token with flying.
	AddLoyaltyAbility(this, +1, _T("Create a Spirit Activates"), &CKayaSpiritsJusticeCard::BeforeSpirit);

	// -2: Exile target creature you control. For each other player, exile up to one target creature that player controls.
	{
		counted_ptr<CActivatedAbility<CDoubleTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDoubleTargetSpell>>(this,
				_T(""),
				new AnyCreatureComparer, false,
				new AnyCreatureComparer, false, _T(""), TRUE));

		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -2);
		cpAbility->GetTargeting1()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->GetTargeting2()->SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting2()->SetSubjectCount(0, 1);
		cpAbility->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKayaSpiritsJusticeCard::BeforeExile));

		AddAbility(cpAbility.GetPointer());
	}
}

bool CKayaSpiritsJusticeCard::BeforeSurveil(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pController);

	// Then exile a card from a graveyard (chosen after surveilling).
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
			entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CKayaSpiritsJusticeCard::OnExileSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		}
}

bool CKayaSpiritsJusticeCard::BeforeSpirit(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), SPIRIT_C_TOKEN_NAME, SPIRIT_C_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CKayaSpiritsJusticeCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pOwn = NULL;
	CCard* pOther = NULL;
	GetDoubleTargets(pAction, pOwn, pOther);

	if (pOwn)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pOwn);
	if (pOther)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pOther);
	return false;
}

//____________________________________________________________________________
//
CMkmCaseBase::CMkmCaseBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost)
	: CInPlaySpellCard(pGame, strCardName, CardType::GlobalEnchantment | CardType::Case, nID,
		strCost, AbilityType::Enchantment)
{
	// When the Case enters (unsolved), its "Solved" static abilities end (without the stack, as the Classes)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMkmCaseBase::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// (If unsolved, solve at the beginning of your end step.)
	AddStepTrigger(this, NodeId::EndStep, false, &CMkmCaseBase::SetSolveContext, &CMkmCaseBase::BeforeSolve);
}

BOOL CMkmCaseBase::IsSolved() const
{
	const Counter* pCounter = GetCounterContainer()->GetCounter(MKM_SOLVED_COUNTER);
	return (pCounter && pCounter->GetCount() > 0) ? TRUE : FALSE;
}

void CMkmCaseBase::AddSolvedStatic(CEnchantment* pEnchantment)
{
	m_SolvedStatics.push_back(pEnchantment);
}

void CMkmCaseBase::AddSolvedAbility(CAbility* pAbility)
{
	counted_ptr<CPlayableIfTrait> cpTrait(::CreateObject<CPlayableIfTrait>(pAbility,
		CPlayableIfTrait::PlayableCallback(this, &CMkmCaseBase::CanActivateSolved)));
	pAbility->Add(cpTrait.GetPointer());
}

BOOL CMkmCaseBase::CanActivateSolved(BOOL bIncludeTricks)
{
	return IsSolved();
}

bool CMkmCaseBase::SetSolveContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !IsSolved() && CanSolve();
}

bool CMkmCaseBase::BeforeSolve(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || IsSolved() || !CanSolve())
		return true;

	CCardCounterModifier(MKM_SOLVED_COUNTER, +1).ApplyTo(this);
	UpdateStatics();
	OnSolved();
	return true;
}

bool CMkmCaseBase::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	UpdateStatics();
	return false;
}

void CMkmCaseBase::UpdateStatics() const
{
	if (GetZoneId() != ZoneId::Battlefield)
		return;

	BOOL bSolved = IsSolved();
	for (size_t i = 0; i < m_SolvedStatics.size(); ++i)
	{
		if (bSolved)
			m_SolvedStatics[i]->StartEnchantment();
		else
			m_SolvedStatics[i]->EndEnchantment();
	}
}

//____________________________________________________________________________
//
CAirtightAlibiCard::CAirtightAlibiCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Airtight Alibi"), nID,
		_T("2") GREEN_MANA_TEXT,
		Power(+2), Life(+2), CreatureKeyword::Null)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// When this Aura enters, untap enchanted creature. It gains hexproof until end of turn. If it's suspected, it's no
	// longer suspected.
	AddEnterTrigger(this, &CAirtightAlibiCard::BeforeUntap);

	// Enchanted creature gets +2/+2 and can't become suspected.
	// Partial: it can still become suspected.
}

bool CAirtightAlibiCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return true;

	CCardOrientationModifier(FALSE).ApplyTo(pCreature);
	GainCardKeyword(pCreature, CardKeyword::Hexproof);
	if (CSuspectSupport::IsSuspected(pCreature))
		CSuspectSupport::Unsuspect(pCreature);
	return true;
}

//____________________________________________________________________________
//
CAKillerAmongUsCard::CAKillerAmongUsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("A Killer Among Us"), CardType::GlobalEnchantment, nID,
		_T("4") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAKillerAmongUsCard::OnTypeSelected))
	, m_nChosen(0)
{
	// When this enchantment enters, create a 1/1 white Human creature token, a 1/1 blue Merfolk creature token, and a 1/1
	// red Goblin creature token. Then secretly choose Human, Merfolk, or Goblin.
	AddEnterTrigger(this, &CAKillerAmongUsCard::BeforeTokens);

	// Sacrifice this enchantment, Reveal the creature type you chose: If target attacking creature token is the chosen
	// type, put three +1/+1 counters on it and it gains deathtouch until end of turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			new AndCardComparer(new AttackingCreatureComparer, new CardTypeComparer(CardType::Token, false)), FALSE));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAKillerAmongUsCard::BeforeReveal));
	AddAbility(cpAbility.GetPointer());
}

bool CAKillerAmongUsCard::BeforeTokens(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CTokenCreationModifier(GetGame(), HUMAN_A_TOKEN_NAME, HUMAN_A_TOKEN_ID, 1).ApplyTo(pController);
	CTokenCreationModifier(GetGame(), _T("Merfolk (B)"), 55299, 1).ApplyTo(pController);
	CTokenCreationModifier(GetGame(), GOBLIN_C_TOKEN_NAME, GOBLIN_C_TOKEN_ID, 1).ApplyTo(pController);

	// Secretly choose Human, Merfolk, or Goblin. (the choice isn't shown to the opponent)
	std::vector<SelectionEntry> entries;
	LPCTSTR types[] = { _T("Human"), _T("Merfolk"), _T("Goblin") };
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i + 1;
		entry.strText.Format(_T("Secretly choose %s"), types[i]);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CAKillerAmongUsCard::OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_nChosen = (int)it->dwContext;
}

bool CAKillerAmongUsCard::BeforeReveal(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	BOOL bMatch = FALSE;
	if (m_nChosen == 1)
		bMatch = CreatureTypeComparer(CREATURE_TYPE(Human), false)(pCard);
	else if (m_nChosen == 2)
		bMatch = CreatureTypeComparer(CREATURE_TYPE(Merfolk), false)(pCard);
	else if (m_nChosen == 3)
		bMatch = CreatureTypeComparer(CREATURE_TYPE(Goblin), false)(pCard);

	if (bMatch)
	{
		CCardCounterModifier(_T("+1/+1"), +3).ApplyTo(pCard);
		GainCardKeyword(pCard, CardKeyword::Deathtouch);
	}
	return false;
}

//____________________________________________________________________________
//
CBloodSpatterAnalysisCard::CBloodSpatterAnalysisCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Blood Spatter Analysis"), CardType::GlobalEnchantment, nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_CreatureCardFilter(_T("creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
{
	// When this enchantment enters, it deals 3 damage to target creature an opponent controls.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBloodSpatterAnalysisCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Whenever one or more creatures die, mill a card and put a bloodstain counter on this enchantment. Then sacrifice it
	// if it has five or more bloodstain counters on it. When you do, return target creature card from your graveyard to
	// your hand.
	// Partial: the creature card is chosen on resolution (it isn't a target).
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBloodSpatterAnalysisCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodSpatterAnalysisCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());
}

bool CBloodSpatterAnalysisCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pCard, 3);
	return false;
}

bool CBloodSpatterAnalysisCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	// The creatures that die together trigger it once (as "one or more cards leave your graveyard")
	return IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode);
}

bool CBloodSpatterAnalysisCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 1);

	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CCardCounterModifier(_T("bloodstain counter"), +1).ApplyTo(this);
	if (CountCounters(this, _T("bloodstain counter")) >= 5)
	{
		SacrificeSelf(this, pController);
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &m_CreatureCardFilter, ZoneId::Hand, MoveType::Others);
	}
	return true;
}

//____________________________________________________________________________
//
CBuriedintheGardenCard::CBuriedintheGardenCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Buried in the Garden"), CardType::EnchantLand, nID)
{
	// Enchant land. Whenever enchanted land is tapped for mana, its controller adds an additional one mana of any color.
	// (as Fertile Ground in Eighth Edition and Gift of Paradise in M19)
	counted_ptr<CAbilityEnchant> cpSpell(
		::CreateObject<CAbilityEnchant>(this,
			_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT,
			new CardTypeComparer(CardType::_Land, false),
			CAbilityEnchant::CreateAbilityCallback(this, &CBuriedintheGardenCard::CreateEnchantAbility),
			CAbilityEnchant::AdditionType::ToEnchantCard));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddSpell(cpSpell.GetPointer());

	// When this Aura enters, exile target nonland permanent you don't control until this Aura leaves the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBuriedintheGardenCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();

	AddLeaveTrigger(this, &CBuriedintheGardenCard::BeforeReturn);
}

counted_ptr<CAbility> CBuriedintheGardenCard::CreateEnchantAbility(CCard* pEnchantedCard, CCard* pEnchantCard, ContextValue_& contextValue)
{
	typedef
		TTriggeredAbility< CTriggeredProdManaAbility, CWhenSelfTappedForMana > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pEnchantCard, pEnchantedCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetTriggerToPlayerOption(TriggerToPlayerOption::TriggerToParameter1);
	cpAbility->SetSkipStack(TRUE);

	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CBuriedintheGardenCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pCard, pAction->GetController());
	return false;
}

bool CBuriedintheGardenCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCaseoftheCrimsonPulseCard::CCaseoftheCrimsonPulseCard(CGame* pGame, UINT nID)
	: CMkmCaseBase(pGame, _T("Case of the Crimson Pulse"), nID, _T("2") RED_MANA_TEXT)
{
	// When this Case enters, discard a card, then draw two cards.
	AddEnterTrigger(this, &CCaseoftheCrimsonPulseCard::BeforeLoot);

	// To solve - You have no cards in hand.

	// Solved - At the beginning of your upkeep, discard your hand, then draw two cards.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CCaseoftheCrimsonPulseCard::SetUpkeepContext, &CCaseoftheCrimsonPulseCard::BeforeWheel);
}

BOOL CCaseoftheCrimsonPulseCard::CanSolve() const
{
	return GetController()->GetZoneById(ZoneId::Hand)->GetSize() == 0;
}

bool CCaseoftheCrimsonPulseCard::BeforeLoot(CAbilityAction* pAction)
{
	DiscardCards(GetGame(), pAction->GetController(), 1);
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

bool CCaseoftheCrimsonPulseCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsSolved() == TRUE;
}

bool CCaseoftheCrimsonPulseCard::BeforeWheel(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DiscardCards(GetGame(), pController, pController->GetZoneById(ZoneId::Hand)->GetSize());
	DrawCards(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CCaseoftheFilchedFalconCard::CCaseoftheFilchedFalconCard(CGame* pGame, UINT nID)
	: CMkmCaseBase(pGame, _T("Case of the Filched Falcon"), nID, BLUE_MANA_TEXT)
{
	// When this Case enters, investigate.
	AddEnterTrigger(this, &CCaseoftheFilchedFalconCard::BeforeInvestigate);

	// To solve - You control three or more artifacts.

	// Solved - {2}{U}, Sacrifice this Case: Put four +1/+1 counters on target noncreature artifact. It becomes a 0/0 Bird
	// creature with flying in addition to its other types.
	// Partial: it doesn't become a Bird.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") BLUE_MANA_TEXT,
			NewNoncreatureArtifactComparer(), FALSE));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCaseoftheFilchedFalconCard::BeforeAnimate));
	AddSolvedAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

BOOL CCaseoftheFilchedFalconCard::CanSolve() const
{
	return CCardFilter::GetFilter(_T("artifacts"))->CountIncluded(
		GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) >= 3;
}

bool CCaseoftheFilchedFalconCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

bool CCaseoftheFilchedFalconCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	AnimateArtifactWithCounters(pCard, pAction->GetController(), 4);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard->GetIsAlsoA());
	if (pCreature)
		pCreature->GetCreatureKeyword()->AddFlying(FALSE);
	return false;
}

//____________________________________________________________________________
//
CCaseoftheGatewayExpressCard::CCaseoftheGatewayExpressCard(CGame* pGame, UINT nID)
	: CMkmCaseBase(pGame, _T("Case of the Gateway Express"), nID, _T("1") WHITE_MANA_TEXT)
{
	// When this Case enters, choose target creature you don't control. Each creature you control deals 1 damage to that
	// creature.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCaseoftheGatewayExpressCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// To solve - Three or more creatures attacked this turn.
	// (the creatures you control that attacked this turn and are still on the battlefield)

	// Solved - Creatures you control get +1/+0.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AnyCreatureComparer,
			Power(+1), Life(+0), CreatureKeyword::Null));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
	AddSolvedStatic(cpAbility.GetPointer());
}

BOOL CCaseoftheGatewayExpressCard::CanSolve() const
{
	return CountAttackedThisTurn(const_cast<CCaseoftheGatewayExpressCard*>(this)) >= 3;
}

bool CCaseoftheGatewayExpressCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (pTarget->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreature(creatures.GetAt(i), pTarget, 1);
	return false;
}

//____________________________________________________________________________
//
CCaseoftheGorgonsKissCard::CCaseoftheGorgonsKissCard(CGame* pGame, UINT nID)
	: CMkmCaseBase(pGame, _T("Case of the Gorgon's Kiss"), nID, BLACK_MANA_TEXT)
	, m_nTurn(-1)
	, m_nCount(0)
{
	// When this Case enters, destroy up to one target creature that was dealt damage this turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCaseoftheGorgonsKissCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new DamagedThisTurnComparer);
	pTargeting->SetSubjectCount(0, 1);

	// To solve - Three or more creature cards were put into graveyards from anywhere this turn.
	// (counted in any zone, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::_AllZones, ZoneId::Graveyard, FALSE, TRUE, FALSE));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCaseoftheGorgonsKissCard::SetGraveyardContext));
		AddAbility(cpAbility.GetPointer());
	}

	// Solved - This Case is a 4/4 Gorgon creature with deathtouch and lifelink in addition to its other types.
	// (an IsAlsoA animation from ATokens, applied when it becomes solved)
}

BOOL CCaseoftheGorgonsKissCard::CanSolve() const
{
	return (m_nTurn == GetGame()->GetGameTurnNumber() && m_nCount >= 3) ? TRUE : FALSE;
}

void CCaseoftheGorgonsKissCard::OnSolved()
{
	if (GetZoneId() == ZoneId::Battlefield && !GetIsAlsoA())
		CCardIsAlsoAModifier(_T("Gorgon (Case)"), 64237, GetController()).ApplyTo(this);
}

bool CCaseoftheGorgonsKissCard::SetGraveyardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (m_nTurn != GetGame()->GetGameTurnNumber())
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nCount = 0;
	}
	++m_nCount;
	return false;
}

bool CCaseoftheGorgonsKissCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CCaseoftheLockedHothouseCard::CCaseoftheLockedHothouseCard(CGame* pGame, UINT nID)
	: CMkmCaseBase(pGame, _T("Case of the Locked Hothouse"), nID, _T("3") GREEN_MANA_TEXT)
{
	// You may play an additional land on each of your turns.
	counted_ptr<CPlayExtraLandEnchantment> cpAbility(
		::CreateObject<CPlayExtraLandEnchantment>(this, +1));
	cpAbility->SetAffectControllerOnly();
	AddAbility(cpAbility.GetPointer());

	// To solve - You control seven or more lands.

	// Not implemented: Solved - You may look at the top card of your library any time, and you may play lands and cast
	// creature and enchantment spells from the top of your library.
}

BOOL CCaseoftheLockedHothouseCard::CanSolve() const
{
	return CCardFilter::GetFilter(_T("lands"))->CountIncluded(
		GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) >= 7;
}

//____________________________________________________________________________
//
CCaseofthePilferedProofCard::CCaseofthePilferedProofCard(CGame* pGame, UINT nID)
	: CMkmCaseBase(pGame, _T("Case of the Pilfered Proof"), nID, _T("1") WHITE_MANA_TEXT)
{
	// Whenever a Detective you control enters or is turned face up, put a +1/+1 counter on it.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Detective), false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCaseofthePilferedProofCard::SetEntersContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCaseofthePilferedProofCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetTriggerIndex(UNMORPH_TRIGGER_ID);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
		cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCaseofthePilferedProofCard::SetFaceUpContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCaseofthePilferedProofCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// To solve - You control three or more Detectives.

	// Not implemented: Solved - If one or more tokens would be created under your control, those tokens plus a Clue token
	// are created instead.
}

BOOL CCaseofthePilferedProofCard::CanSolve() const
{
	return CountType(GetController(), CREATURE_TYPE(Detective)) >= 3;
}

bool CCaseofthePilferedProofCard::SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CCaseofthePilferedProofCard::SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	if (!pCard || !CreatureTypeComparer(CREATURE_TYPE(Detective), false)(pCard))
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CCaseofthePilferedProofCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CCaseoftheRansackedLabCard::CCaseoftheRansackedLabCard(CGame* pGame, UINT nID)
	: CMkmCaseBase(pGame, _T("Case of the Ransacked Lab"), nID, _T("2") BLUE_MANA_TEXT)
{
	// Instant and sorcery spells you cast cost {1} less to cast.
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new CardTypeComparer(CardType::Instant | CardType::Sorcery, false), _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// To solve - You've cast four or more instant and sorcery spells this turn.

	// Solved - Whenever you cast an instant or sorcery spell, draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCaseoftheRansackedLabCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCaseoftheRansackedLabCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CCaseoftheRansackedLabCard::CanSolve() const
{
	return GetController()->GetCertainTypeCastedCount(CardType::Instant | CardType::Sorcery) >= 4;
}

bool CCaseoftheRansackedLabCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return IsSolved() == TRUE;
}

bool CCaseoftheRansackedLabCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCaseoftheShatteredPactCard::CCaseoftheShatteredPactCard(CGame* pGame, UINT nID)
	: CMkmCaseBase(pGame, _T("Case of the Shattered Pact"), nID, _T("2"))
{
	// When this Case enters, search your library for a basic land card, reveal it, put it into your hand, then shuffle.
	AddEnterTrigger(this, &CCaseoftheShatteredPactCard::BeforeSearch);

	// To solve - There are five colors among permanents you control.

	// Solved - At the beginning of combat on your turn, target creature you control gains flying, double strike, and
	// vigilance until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep,
		&CCaseoftheShatteredPactCard::SetCombatContext, &CCaseoftheShatteredPactCard::BeforePump, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

BOOL CCaseoftheShatteredPactCard::CanSolve() const
{
	return CountColorBits(GetColorsAmongPermanents(GetController())) >= 5;
}

bool CCaseoftheShatteredPactCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

bool CCaseoftheShatteredPactCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsSolved() == TRUE;
}

bool CCaseoftheShatteredPactCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(pCard, 0, 0, CreatureKeyword::Flying);
		PumpCreature(pCard, 0, 0, CreatureKeyword::DoubleStrike);
		PumpCreature(pCard, 0, 0, CreatureKeyword::Vigilance);
	}
	return false;
}

//____________________________________________________________________________
//
CCaseoftheStashedSkeletonCard::CCaseoftheStashedSkeletonCard(CGame* pGame, UINT nID)
	: CMkmCaseBase(pGame, _T("Case of the Stashed Skeleton"), nID, _T("1") BLACK_MANA_TEXT)
{
	// When this Case enters, create a 2/1 black Skeleton creature token and suspect it.
	AddEnterTrigger(this, &CCaseoftheStashedSkeletonCard::BeforeToken);

	// To solve - You control no suspected Skeletons.

	// Solved - {1}{B}, Sacrifice this Case: Search your library for a card, put it into your hand, then shuffle. Activate
	// only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Search your library for a card. Activates"));
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCaseoftheStashedSkeletonCard::BeforeSearch));
	AddSolvedAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

BOOL CCaseoftheStashedSkeletonCard::CanSolve() const
{
	const CCountedCardContainer& battlefield = GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCard* pCard = battlefield.GetAt(i);
		if (CSuspectSupport::IsSuspected(pCard) && CreatureTypeComparer(CREATURE_TYPE(Skeleton), false)(pCard))
			return FALSE;
	}
	return TRUE;
}

bool CCaseoftheStashedSkeletonCard::BeforeToken(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Skeleton (D)"), 55300, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CSuspectSupport::Suspect(tokens.GetAt(i));
	return true;
}

bool CCaseoftheStashedSkeletonCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CCaseoftheTrampledGardenCard::CCaseoftheTrampledGardenCard(CGame* pGame, UINT nID)
	: CMkmCaseBase(pGame, _T("Case of the Trampled Garden"), nID, _T("2") GREEN_MANA_TEXT)
{
	// When this Case enters, distribute two +1/+1 counters among one or two target creatures you control.
	{
		CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCaseoftheTrampledGardenCard::BeforeCounters, false, Characteristic::Positive);
		pTargeting->SetIncludeControllerCardsOnly();
		pTargeting->SetSubjectCount(1, 2);
	}

	// To solve - Creatures you control have total power 8 or greater.

	// Solved - Whenever you attack, put a +1/+1 counter on target attacking creature. It gains trample until end of turn.
	{
		CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2,
			&CCaseoftheTrampledGardenCard::SetAttackContext, &CCaseoftheTrampledGardenCard::BeforeTrample, Characteristic::Positive);
		pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	}
}

BOOL CCaseoftheTrampledGardenCard::CanSolve() const
{
	return CountTotalPower(const_cast<CCaseoftheTrampledGardenCard*>(this)) >= 8;
}

bool CCaseoftheTrampledGardenCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);

	CCountedCardContainer creatures;
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			creatures.AddCard(targets.GetAt(i), CardPlacement::Top);

	if (creatures.GetSize() == 1)
		CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(creatures.GetAt(0));
	else
		for (int i = 0; i < creatures.GetSize(); ++i)
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures.GetAt(i));
	return false;
}

bool CCaseoftheTrampledGardenCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (!IsSolved() || GetGame()->GetActivePlayer() != GetController())
		return false;

	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	return attackers.GetSize() > 0;
}

bool CCaseoftheTrampledGardenCard::BeforeTrample(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
		PumpCreature(pCard, 0, 0, CreatureKeyword::Trample);
	}
	return false;
}

//____________________________________________________________________________
//
CCaseoftheUneatenFeastCard::CCaseoftheUneatenFeastCard(CGame* pGame, UINT nID)
	: CMkmCaseBase(pGame, _T("Case of the Uneaten Feast"), nID, WHITE_MANA_TEXT)
{
	// Whenever a creature you control enters, you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCaseoftheUneatenFeastCard::BeforeGainLife));
	AddAbility(cpAbility.GetPointer());

	// To solve - You've gained 5 or more life this turn.

	// Not implemented: Solved - Sacrifice this Case: Creature cards in your graveyard gain "You may cast this card from your
	// graveyard" until end of turn.
}

BOOL CCaseoftheUneatenFeastCard::CanSolve() const
{
	return GetController()->GetLifeGainThisTurn() >= Life(5);
}

bool CCaseoftheUneatenFeastCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CChalkOutlineCard::CChalkOutlineCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Chalk Outline"), CardType::GlobalEnchantment, nID,
		_T("3") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
{
	// Whenever one or more creature cards leave your graveyard, create a 2/2 white and blue Detective creature token, then
	// investigate.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CChalkOutlineCard::SetLeaveContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChalkOutlineCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CChalkOutlineCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode);
}

bool CChalkOutlineCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Detective (A)"), 55301, 1).ApplyTo(pAction->GetController());
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CConnectingtheDotsCard::CConnectingtheDotsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Connecting the Dots"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Enchantment)
{
	// Whenever a creature you control attacks, exile the top card of your library face down.
	// Partial: the card is exiled face up.
	{
		counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
		cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CConnectingtheDotsCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{R}, Discard your hand, Sacrifice this enchantment: Put all cards exiled with this enchantment into their owners'
	// hands. (the hand is discarded on resolution)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") RED_MANA_TEXT));
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("Discard your hand: put the exiled cards into their owners' hands. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CConnectingtheDotsCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CConnectingtheDotsCard::BeforeExile(CAbilityAction* pAction)
{
	CZone* pLibrary = pAction->GetController()->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
	CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Exile)
		m_Exiled.AddCard(pCard, CardPlacement::Top);
	return true;
}

bool CConnectingtheDotsCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DiscardCards(GetGame(), pController, pController->GetZoneById(ZoneId::Hand)->GetSize());

	for (int i = 0; i < m_Exiled.GetSize(); ++i)
	{
		CCard* pCard = m_Exiled.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Exile)
			CMoveCardModifier(ZoneId::Exile, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	}
	while (m_Exiled.GetSize() > 0)
		m_Exiled.RemoveCard(m_Exiled.GetAt(0));
	return true;
}

//____________________________________________________________________________
//
CConvenientTargetCard::CConvenientTargetCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Convenient Target"), nID,
		RED_MANA_TEXT,
		Power(+1), Life(+1), CreatureKeyword::Null)
{
	// Enchant creature. Enchanted creature gets +1/+1.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// When this Aura enters, suspect enchanted creature.
	AddEnterTrigger(this, &CConvenientTargetCard::BeforeSuspect);

	// {2}{R}: Return this card from your graveyard to your hand.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") RED_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CConvenientTargetCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CConvenientTargetCard::BeforeSuspect(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CSuspectSupport::Suspect(pCreature);
	return true;
}

bool CConvenientTargetCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CCuriousInquiryCard::CCuriousInquiryCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Curious Inquiry"), nID,
		BLUE_MANA_TEXT,
		Power(+1), Life(+1), CreatureKeyword::Null)
{
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// Enchanted creature has "Whenever this creature deals combat damage to a player, investigate."
	// (the trigger belongs to this Aura, as Curious Obsession)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EnchantedByComparer(this));
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCuriousInquiryCard::BeforeInvestigate));
	AddAbility(cpAbility.GetPointer());
}

bool CCuriousInquiryCard::BeforeInvestigate(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	Investigate(GetGame(), pCreature ? pCreature->GetController() : pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDramaticAccusationCard::CDramaticAccusationCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Dramatic Accusation"), nID,
		_T("2") BLUE_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::Null)
{
	// Enchant creature. Enchanted creature doesn't untap during its controller's untap step. (as Claustrophobia in M14)
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);

	// When this Aura enters, tap enchanted creature.
	AddEnterTrigger(this, &CDramaticAccusationCard::BeforeTap);

	// {U}{U}: Shuffle enchanted creature into its owner's library.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLUE_MANA_TEXT BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Shuffle enchanted creature into its owner's library. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDramaticAccusationCard::BeforeShuffle));
	AddAbility(cpAbility.GetPointer());
}

bool CDramaticAccusationCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCreature);
	return true;
}

bool CDramaticAccusationCard::BeforeShuffle(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return true;

	CPlayer* pOwner = pCreature->GetOwner();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCreature);
	pOwner->GetZoneById(ZoneId::Library)->Shuffle();
	return true;
}

//____________________________________________________________________________
//
CDueDiligenceCard::CDueDiligenceCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Due Diligence"), nID,
		_T("2") WHITE_MANA_TEXT,
		Power(+2), Life(+2), CreatureKeyword::Vigilance)
{
	// Enchant creature. Enchanted creature gets +2/+2 and has vigilance.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// When this Aura enters, target creature you control other than enchanted creature gets +2/+2 and gains vigilance until
	// end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CDueDiligenceCard::BeforePump, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new EnchantedByComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CDueDiligenceCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 2, 2, CreatureKeyword::Vigilance);
	return false;
}

//____________________________________________________________________________
//
CFaeFlightCard::CFaeFlightCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Fae Flight"), nID,
		_T("1") BLUE_MANA_TEXT,
		Power(+1), Life(+0), CreatureKeyword::Flying)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Enchant creature. Enchanted creature gets +1/+0 and has flying.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// When this Aura enters, enchanted creature gains hexproof until end of turn.
	AddEnterTrigger(this, &CFaeFlightCard::BeforeHexproof);
}

bool CFaeFlightCard::BeforeHexproof(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		GainCardKeyword(pCreature, CardKeyword::Hexproof);
	return true;
}

//____________________________________________________________________________
//
CIllicitMasqueradeCard::CIllicitMasqueradeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Illicit Masquerade"), CardType::GlobalEnchantment, nID,
		_T("3") BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this enchantment enters, put an impostor counter on each creature you control.
	AddEnterTrigger(this, &CIllicitMasqueradeCard::BeforeCounters);

	// Whenever a creature you control with an impostor counter on it dies, exile it. Return up to one other target creature
	// card from your graveyard to the battlefield.
	// Partial: only the creatures that got their impostor counter from this enchantment are remembered (the engine removes
	// the counters before the creature dies).
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	SetGraveyardCreatureTarget(&cpAbility->GetTargeting());
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new MkmNotInContainerComparer(&m_Impostors));
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CIllicitMasqueradeCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIllicitMasqueradeCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CIllicitMasqueradeCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCardCounterModifier(_T("impostor counter"), +1).ApplyTo(creatures.GetAt(i));
		if (MkmNotInContainerComparer(&m_Impostors)(creatures.GetAt(i)))
			m_Impostors.AddCard(creatures.GetAt(i), CardPlacement::Top);
	}
	return true;
}

bool CIllicitMasqueradeCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (MkmNotInContainerComparer(&m_Impostors)(pCard))
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CIllicitMasqueradeCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();

	// Exile it.
	CCard* pDied = (CCard*)GetTriggerValue1(pAction);
	if (pDied && pDied->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pDied);

	// Return up to one other target creature card from your graveyard to the battlefield.
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard != pDied)
		LciReturnFromGraveyard(pCard, pController, FALSE);
	return false;
}

//____________________________________________________________________________
//
CInsidiousRootsCard::CInsidiousRootsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Insidious Roots"), CardType::GlobalEnchantment, nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
{
	// Creature tokens you control have "{T}: Add one mana of any color." (as Dryad of the Ilysian Grove)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Token, false)),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CInsidiousRootsCard::CreateAbility1)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CInsidiousRootsCard::CreateAbility2)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CInsidiousRootsCard::CreateAbility3)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CInsidiousRootsCard::CreateAbility4)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CInsidiousRootsCard::CreateAbility5)));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever one or more creature cards leave your graveyard, create a 0/1 green Plant creature token, then put a +1/+1
	// counter on each Plant you control.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CInsidiousRootsCard::SetLeaveContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInsidiousRootsCard::BeforePlant));
		AddAbility(cpAbility.GetPointer());
	}
}

counted_ptr<CAbility> CInsidiousRootsCard::CreateAbility1(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, WHITE_MANA_TEXT);
}

counted_ptr<CAbility> CInsidiousRootsCard::CreateAbility2(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLUE_MANA_TEXT);
}

counted_ptr<CAbility> CInsidiousRootsCard::CreateAbility3(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLACK_MANA_TEXT);
}

counted_ptr<CAbility> CInsidiousRootsCard::CreateAbility4(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, RED_MANA_TEXT);
}

counted_ptr<CAbility> CInsidiousRootsCard::CreateAbility5(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, GREEN_MANA_TEXT);
}

bool CInsidiousRootsCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode);
}

bool CInsidiousRootsCard::BeforePlant(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CTokenCreationModifier(GetGame(), _T("Plant (A)"), 2831, 1).ApplyTo(pController);

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE(Plant), false)(creatures.GetAt(i)))
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CLeylineoftheGuildpactCard::CLeylineoftheGuildpactCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Leyline of the Guildpact"), CardType::GlobalEnchantment, nID,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// {G/W}{G/U}{B/G}{R/G}: one spell for each combination (as Alara Reborn); the main one is {G}{G}{G}{G}
	{
		LPCTSTR symbols[4][2] = {
			{ GREEN_MANA_TEXT, WHITE_MANA_TEXT },
			{ GREEN_MANA_TEXT, BLUE_MANA_TEXT },
			{ GREEN_MANA_TEXT, BLACK_MANA_TEXT },
			{ GREEN_MANA_TEXT, RED_MANA_TEXT } };
		for (int nMask = 1; nMask < 16; ++nMask)
		{
			CString strCost;
			for (int i = 0; i < 4; ++i)
				strCost += symbols[i][(nMask >> i) & 1];
			counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), strCost, TRUE));
			cpSpell->SetMainSpell(FALSE);
			AddSpell(cpSpell.GetPointer());
		}
	}

	// If this card is in your opening hand, you may begin the game with it on the battlefield.
	// (in the core: LeylineCardNameComparer)

	// Each nonland permanent you control is all colors.
	{
		counted_ptr<CCardTypeEnchantment> cpAbility(
			::CreateObject<CCardTypeEnchantment>(this,
				new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
				CardType::White | CardType::Blue | CardType::Black | CardType::Red | CardType::Green, CardType::Null));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Lands you control are every basic land type in addition to their other types. (as Prismatic Omen)
	{
		counted_ptr<CCardTypeEnchantment> cpAbility(
			::CreateObject<CCardTypeEnchantment>(this,
				new CardTypeComparer(CardType::_Land, false),
				CardType::Plains | CardType::Island | CardType::Swamp | CardType::Mountain | CardType::Forest, CardType::Null));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CardTypeComparer(CardType::_Land, false),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CLeylineoftheGuildpactCard::CreateAbility1)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CLeylineoftheGuildpactCard::CreateAbility2)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CLeylineoftheGuildpactCard::CreateAbility3)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CLeylineoftheGuildpactCard::CreateAbility4)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CLeylineoftheGuildpactCard::CreateAbility5)));
		AddAbility(cpAbility.GetPointer());
	}
}

counted_ptr<CAbility> CLeylineoftheGuildpactCard::CreateAbility1(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, WHITE_MANA_TEXT);
}

counted_ptr<CAbility> CLeylineoftheGuildpactCard::CreateAbility2(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLUE_MANA_TEXT);
}

counted_ptr<CAbility> CLeylineoftheGuildpactCard::CreateAbility3(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLACK_MANA_TEXT);
}

counted_ptr<CAbility> CLeylineoftheGuildpactCard::CreateAbility4(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, RED_MANA_TEXT);
}

counted_ptr<CAbility> CLeylineoftheGuildpactCard::CreateAbility5(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, GREEN_MANA_TEXT);
}

//____________________________________________________________________________
//
CLostintheMazeCard::CLostintheMazeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Lost in the Maze"), CardType::GlobalEnchantment, nID,
		BLUE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CLostintheMazeCard::OnSelected))
{
	// {X}{U}{U} (as Briber's Purse)
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this enchantment enters, tap X target creatures. Put a stun counter on each of those creatures you don't
	// control.
	// Partial: the X creatures are chosen on resolution (they aren't targets).
	AddEnterIfTrigger(this, &CLostintheMazeCard::SetCastContext, &CLostintheMazeCard::BeforeTap);

	// Tapped creatures you control have hexproof.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new AnyCreatureComparer, new TappedComparer),
			Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
	AddAbility(cpAbility.GetPointer());
}

bool CLostintheMazeCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	int nX = GetLastCastingCostConfigEntry().GetExtraValue();
	if (nX < 0)
		nX = -nX;
	triggerContext.nValue1 = (DWORD)nX;
	return nX > 0;
}

bool CLostintheMazeCard::BeforeTap(CAbilityAction* pAction)
{
	int nX = (int)GetTriggerValue1(pAction);

	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			CCard* pCard = creatures.GetAt(i);
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Tap %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (nX > (int)entries.size())
		nX = (int)entries.size();
	if (nX > 0)
		m_Selection.AddSelectionRequest(entries, nX, nX, NULL, pAction->GetController());
	return true;
}

void CLostintheMazeCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
				continue;
			CCardOrientationModifier(TRUE).ApplyTo(pCard);
			if (pCard->GetController() != pSelectionPlayer)
				CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pCard);
		}
}

//____________________________________________________________________________
//
CMakeshiftBindingCard::CMakeshiftBindingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Makeshift Binding"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, exile target creature an opponent controls until this enchantment leaves the
	// battlefield. You gain 2 life.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMakeshiftBindingCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	AddLeaveTrigger(this, &CMakeshiftBindingCard::BeforeReturn);
}

bool CMakeshiftBindingCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pCard, pAction->GetController());
	GainLife(this, pAction->GetController(), 2);
	return false;
}

bool CMakeshiftBindingCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CProftsEideticMemoryCard::CProftsEideticMemoryCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Proft's Eidetic Memory"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// When Proft's Eidetic Memory enters, draw a card.
	AddEnterTrigger(this, &CProftsEideticMemoryCard::BeforeDraw);

	// You have no maximum hand size.
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::NoMaximumHandSize));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of combat on your turn, if you've drawn more than one card this turn, put X +1/+1 counters on target
	// creature you control, where X is the number of cards you've drawn this turn minus one.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep,
		&CProftsEideticMemoryCard::SetCombatContext, &CProftsEideticMemoryCard::BeforeCounters, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CProftsEideticMemoryCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CProftsEideticMemoryCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->GetCardsDrawnThisTurn().GetSize() > 1;
}

bool CProftsEideticMemoryCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nX = pAction->GetController()->GetCardsDrawnThisTurn().GetSize() - 1;
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		CCardCounterModifier(_T("+1/+1"), nX).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSoulEnervationCard::CSoulEnervationCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Soul Enervation"), CardType::GlobalEnchantment, nID,
		_T("3") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this enchantment enters, target creature gets -4/-4 until end of turn.
	AddEnterTargetTrigger(this, &CSoulEnervationCard::BeforeShrink, false, Characteristic::Negative);

	// Whenever one or more creature cards leave your graveyard, each opponent loses 1 life and you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSoulEnervationCard::SetLeaveContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSoulEnervationCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CSoulEnervationCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -4, -4);
	return false;
}

bool CSoulEnervationCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode);
}

bool CSoulEnervationCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

//____________________________________________________________________________
//
CUndergrowthReconCard::CUndergrowthReconCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Undergrowth Recon"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of your upkeep, return target land card from your graveyard to the battlefield tapped.
	CTargeting* pTargeting = AddStepTargetTrigger<CUndergrowthReconCard>(this, NodeId::UpkeepStep, NULL,
		&CUndergrowthReconCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CUndergrowthReconCard::BeforeReturn(CAbilityAction* pAction)
{
	LciReturnFromGraveyard(pAction->GetAssociatedCard(), pAction->GetController(), TRUE);
	return false;
}

//____________________________________________________________________________
//
CWarleadersCallCard::CWarleadersCallCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Warleader's Call"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// Creatures you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+1), Life(+1), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a creature you control enters, this enchantment deals 1 damage to each opponent.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWarleadersCallCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CWarleadersCallCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMkmClueEquipmentBase::CMkmClueEquipmentBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCostText)
	: CLciEquipmentBase(pGame, strCardName, CardType::Clue, nID, strCostText)
{
	// {2}, Sacrifice this Equipment: Draw a card. (as the Clue token)
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("2"), 1));
	cpAbility->AddSacrificeCost();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CCandlestickCard::CCandlestickCard(CGame* pGame, UINT nID)
	: CMkmClueEquipmentBase(pGame, _T("Candlestick"), nID, BLUE_MANA_TEXT)
{
	// Equipped creature gets +1/+1. Equip {2}
	AddSimpleEquip(this, _T("2"), 1, 1, CreatureKeyword::Null);

	// Equipped creature has "Whenever this creature attacks, surveil 2." (the trigger is the Equipment's)
	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &CCandlestickCard::SetEquippedAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCandlestickCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CCandlestickCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCryptexCard::CCryptexCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Cryptex"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// {T}, Collect evidence 3: Add one mana of any color. Put an unlock counter on this artifact.
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddCollectEvidence(cpAbility.GetPointer(), 3);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCryptexCard::BeforeUnlock));
		AddAbility(cpAbility.GetPointer());
	}

	// Sacrifice this artifact: Surveil 3, then draw three cards. Activate only if this artifact has five or more unlock
	// counters on it.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Surveil 3, then draw three cards. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCryptexCard::BeforeDraw));
	AddPlayableIf(this, cpAbility.GetPointer(), &CCryptexCard::CanSacrifice);
	AddAbility(cpAbility.GetPointer());
}

bool CCryptexCard::BeforeUnlock(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("unlock counter"), +1).ApplyTo(this);
	return true;
}

BOOL CCryptexCard::CanSacrifice(BOOL bIncludeTricks)
{
	return CountCounters(this, _T("unlock counter")) >= 5;
}

bool CCryptexCard::BeforeDraw(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 3, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CCrypticCoatCard::CCrypticCoatCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Cryptic Coat"), CardType::Null, nID, _T("2") BLUE_MANA_TEXT)
{
	// Equipped creature gets +1/+0 and can't be blocked.
	// (an equip ability that can't be activated: the card has no equip ability, it's attached when it enters)
	CEquipAbility* pEquip = AddSimpleEquip(this, _T(""), 1, 0, CreatureKeyword::Unblockable);
	AddPlayableIf(this, pEquip, &CCrypticCoatCard::CanEquip);

	// When this Equipment enters, cloak the top card of your library, then attach this Equipment to it.
	AddEnterTrigger(this, &CCrypticCoatCard::BeforeCloak);

	// {1}{U}: Return this Equipment to its owner's hand.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Return this Equipment to its owner's hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCrypticCoatCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CCrypticCoatCard::BeforeCloak(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pCloaked = CCloakSupport::Cloak(pLibrary->GetAt(pLibrary->GetSize() - 1), pController);
	if (pCloaked && pCloaked->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		AttachEquipment(this, pCloaked);
	return true;
}

bool CCrypticCoatCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CDetectivesSatchelCard::CDetectivesSatchelCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Detective's Satchel"), CardType::Artifact, nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT, AbilityType::Artifact)
	, m_nSacrificeTurn(-1)
{
	// When this artifact enters, investigate twice.
	AddEnterTrigger(this, &CDetectivesSatchelCard::BeforeInvestigate);

	// (the artifacts you sacrifice this turn are noted in any zone, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDetectivesSatchelCard::SetSacrificeContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Create a 1/1 colorless Thopter artifact creature token with flying. Activate only if you've sacrificed an
	// artifact this turn.
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T(""),
			_T("Thopter (D)"), 55053, 1));
	cpAbility->AddTapCost();
	AddPlayableIf(this, cpAbility.GetPointer(), &CDetectivesSatchelCard::CanCreate);
	AddAbility(cpAbility.GetPointer());
}

bool CDetectivesSatchelCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController(), 2);
	return true;
}

bool CDetectivesSatchelCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType == MoveType::Sacrifice && GetController() && pByPlayer == GetController())
		m_nSacrificeTurn = GetGame()->GetGameTurnNumber();
	return false;
}

BOOL CDetectivesSatchelCard::CanCreate(BOOL bIncludeTricks)
{
	return m_nSacrificeTurn == GetGame()->GetGameTurnNumber();
}

//____________________________________________________________________________
//
CKnifeCard::CKnifeCard(CGame* pGame, UINT nID)
	: CMkmClueEquipmentBase(pGame, _T("Knife"), nID, RED_MANA_TEXT)
{
	// Equip {2}
	AddSimpleEquip(this, _T("2"), 0, 0, CreatureKeyword::Null);

	// During your turn, equipped creature gets +1/+0 and has first strike.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new EquippedByComparer(this), new MkmEquipmentYourTurnComparer(this)),
			Power(+1), Life(+0), CreatureKeyword::FirstStrike));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CKrovodHaunchCard::CKrovodHaunchCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Krovod Haunch"), CardType::Food, nID, WHITE_MANA_TEXT)
{
	// Equipped creature gets +2/+0. Equip {2}
	AddSimpleEquip(this, _T("2"), 2, 0, CreatureKeyword::Null);

	// {2}, {T}, Sacrifice this Equipment: You gain 3 life.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("You gain 3 life. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKrovodHaunchCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}

	// When this Equipment is put into a graveyard from the battlefield, you may pay {1}{W}. If you do, create two 1/1 white
	// Dog creature tokens.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
		cpAbility->SetResolutionCost(_T("1") WHITE_MANA_TEXT);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKrovodHaunchCard::BeforeDogs));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKrovodHaunchCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

bool CKrovodHaunchCard::BeforeDogs(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Dog (A)"), 55176, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLeadPipeCard::CLeadPipeCard(CGame* pGame, UINT nID)
	: CMkmClueEquipmentBase(pGame, _T("Lead Pipe"), nID, BLACK_MANA_TEXT)
{
	// Equipped creature gets +2/+0. Equip {2}
	CEquipAbility* pEquip = AddSimpleEquip(this, _T("2"), 2, 0, CreatureKeyword::Null);

	// Whenever equipped creature dies, each opponent loses 1 life. (granted to the creature, as Skullclamp)
	pEquip->AddCardModifier(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CLeadPipeCard::CreateDiesAbility)));
}

counted_ptr<CAbility> CLeadPipeCard::CreateDiesAbility(CCard* pCard)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLeadPipeCard::BeforeLoseLife));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CLeadPipeCard::BeforeLoseLife(CAbilityAction* pAction)
{
	EachOpponentLosesLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMagnifyingGlassCard::CMagnifyingGlassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Magnifying Glass"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {4}, {T}: Investigate.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Investigate. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMagnifyingGlassCard::BeforeInvestigate));
	AddAbility(cpAbility.GetPointer());
}

bool CMagnifyingGlassCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPolygraphOrbCard::CPolygraphOrbCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Polygraph Orb"), CardType::Artifact, nID,
		_T("4") BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CPolygraphOrbCard::OnSelected))
	, m_CreatureFilter(_T("creature"), _T("creatures"), new AnyCreatureComparer)
{
	// When this artifact enters, look at the top four cards of your library. Put two of them into your hand and the rest
	// into your graveyard. You lose 2 life.
	AddEnterTrigger(this, &CPolygraphOrbCard::BeforeLook);

	// {2}, {T}, Collect evidence 3: Each opponent loses 3 life unless they discard a card or sacrifice a creature.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddTapCost();
	AddCollectEvidence(cpAbility.GetPointer(), 3);
	cpAbility->SetAbilityText(_T("Each opponent loses 3 life unless they discard a card or sacrifice a creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPolygraphOrbCard::BeforeInterrogate));
	AddAbility(cpAbility.GetPointer());
}

bool CPolygraphOrbCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nLibrary = pController->GetZoneById(ZoneId::Library)->GetSize();
	int nCount = nLibrary < 4 ? nLibrary : 4;
	if (nCount > 0)
	{
		int nHand = nCount < 2 ? nCount : 2;
		CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nCount, CZoneModifier::RoleType::PrimaryPlayer);
		pModifier.AddSelection(MinimumValue(nHand), MaximumValue(nHand),
			CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("cards")),
			ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
			CZoneModifier::RoleType::PrimaryPlayer);
		pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
		pModifier.ApplyTo(pController);
	}
	LoseLife(this, pController, 2);
	return true;
}

bool CPolygraphOrbCard::BeforeInterrogate(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;

		std::vector<SelectionEntry> entries;
		{
			SelectionEntry entry;
			entry.dwContext = 1;
			entry.strText = _T("Lose 3 life");
			entries.push_back(entry);
		}
		if (pOpponent->GetZoneById(ZoneId::Hand)->GetSize() > 0)
		{
			SelectionEntry entry;
			entry.dwContext = 2;
			entry.strText = _T("Discard a card");
			entries.push_back(entry);
		}
		if (m_CreatureFilter.CountIncluded(pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
		{
			SelectionEntry entry;
			entry.dwContext = 3;
			entry.strText = _T("Sacrifice a creature");
			entries.push_back(entry);
		}
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pOpponent);
	}
	return true;
}

void CPolygraphOrbCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if ((int)it->dwContext == 1)
				LoseLife(this, pSelectionPlayer, 3);
			else if ((int)it->dwContext == 2)
				DiscardCards(GetGame(), pSelectionPlayer, 1);
			else
				ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Battlefield, 1, 1, &m_CreatureFilter, ZoneId::Graveyard,
					MoveType::Sacrifice);
		}
}

//____________________________________________________________________________
//
CRopeCard::CRopeCard(CGame* pGame, UINT nID)
	: CMkmClueEquipmentBase(pGame, _T("Rope"), nID, GREEN_MANA_TEXT)
{
	// Equipped creature gets +1/+2, has reach, and can't be blocked by more than one creature. Equip {3}
	AddSimpleEquip(this, _T("3"), 1, 2, CreatureKeyword::Reach | CreatureKeyword::CantBeBlockedByMultiple);
}

//____________________________________________________________________________
//
CThinkingCapCard::CThinkingCapCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Thinking Cap"), CardType::Null, nID, _T("1"))
{
	// Equipped creature gets +1/+2. Equip Detective {1}
	{
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("1"),
			new CreatureTypeComparer(CREATURE_TYPE(Detective), false)));
		AddEquipBonus(cpAbility.GetPointer(), this, 1, 2, CreatureKeyword::Null);
		AddAbility(cpAbility.GetPointer());
	}

	// Equip {3}
	AddSimpleEquip(this, _T("3"), 1, 2, CreatureKeyword::Null);
}

//____________________________________________________________________________
//
CWrenchCard::CWrenchCard(CGame* pGame, UINT nID)
	: CMkmClueEquipmentBase(pGame, _T("Wrench"), nID, WHITE_MANA_TEXT)
{
	// Equipped creature gets +1/+1 and has vigilance and "{3}, {T}: Tap target creature." Equip {2}
	// (the activated ability is granted to the creature, as Skullclamp)
	CEquipAbility* pEquip = AddSimpleEquip(this, _T("2"), 1, 1, CreatureKeyword::Vigilance);
	pEquip->AddCardModifier(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CWrenchCard::CreateTapAbility)));
}

counted_ptr<CAbility> CWrenchCard::CreateTapAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(pCard, _T("3"), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(TRUE));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CAnalyzethePollenCard::CAnalyzethePollenCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Analyze the Pollen"), CardType::Sorcery, nID)
	, m_CreatureOrLandFilter(_T("creature or land card"), _T("creature or land cards"),
		new OrCardComparer(new CardTypeComparer(CardType::Creature, false), new CardTypeComparer(CardType::_Land, false)))
{
	// Search your library for a basic land card. Reveal that card, put it into your hand, then shuffle.
	AddSorcery(this, GREEN_MANA_TEXT, &CAnalyzethePollenCard::BeforeSearch);

	// As an additional cost to cast this spell, you may collect evidence 8. If evidence was collected, instead search your
	// library for a creature or land card.
	CGenericSpell* pSpell = AddSorcery(this, GREEN_MANA_TEXT, &CAnalyzethePollenCard::BeforeSearch);
	AddCollectEvidence(pSpell, 8);
	pSpell->SetAbilityText(_T("Collect evidence 8. Casts"));
	pSpell->SetMainSpell(FALSE);
}

bool CAnalyzethePollenCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1,
		HasCollectedEvidence(pAction) ? &m_CreatureOrLandFilter : CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

//____________________________________________________________________________
//
CAnzragsRampageCard::CAnzragsRampageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Anzrag's Rampage"), CardType::Sorcery, nID)
	, m_nTurn(-1)
	, m_nArtifacts(0)
	, m_CreatureFilter(_T("creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// Destroy all artifacts you don't control, then exile the top X cards of your library, where X is the number of artifacts
	// that were put into graveyards from the battlefield this turn. You may put a creature card exiled this way onto the
	// battlefield. It gains haste. Return it to your hand at the beginning of the next end step.
	// (the creature card goes directly from the library to the battlefield, and the rest of the cards to exile)
	AddSorcery(this, _T("3") RED_MANA_TEXT RED_MANA_TEXT, &CAnzragsRampageCard::BeforeResolution);

	// (the artifacts put into graveyards from the battlefield this turn are counted in any zone, without triggering)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAnzragsRampageCard::SetArtifactContext));
	AddAbility(cpAbility.GetPointer());
}

bool CAnzragsRampageCard::SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (m_nTurn != GetGame()->GetGameTurnNumber())
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nArtifacts = 0;
	}
	++m_nArtifacts;
	return false;
}

bool CAnzragsRampageCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DestroyAll(GetGame(), AndCardComparer(new CardTypeComparer(CardType::Artifact, false),
		new NegateCardComparer(new CardControllerComparer(pController))));

	int nX = (m_nTurn == GetGame()->GetGameTurnNumber()) ? m_nArtifacts : 0;
	int nLibrary = pController->GetZoneById(ZoneId::Library)->GetSize();
	if (nX > nLibrary)
		nX = nLibrary;
	if (nX <= 0)
		return true;

	CCountedCardContainer cards;
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nX,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer, &cards);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::AllPlayers,
		&m_CreatureFilter,
		ZoneId::Battlefield,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Exile, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pController);

	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		if (CCreatureCard* pKeywordCreature = dynamic_cast<CCreatureCard*>(pCard)) pKeywordCreature->GetCreatureKeyword()->AddHaste(TRUE);

		CScheduledCardModifier pReturn = CScheduledCardModifier(GetGame(),
			new CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pController),
			TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
		pReturn.ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CAudiencewithTrostaniCard::CAudiencewithTrostaniCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Audience with Trostani"), CardType::Sorcery, nID)
{
	// Create a 0/1 green Plant creature token, then draw cards equal to the number of differently named creature tokens you
	// control.
	AddSorcery(this, _T("2") GREEN_MANA_TEXT, &CAudiencewithTrostaniCard::BeforeResolution);
}

bool CAudiencewithTrostaniCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CTokenCreationModifier(GetGame(), _T("Plant (A)"), 2831, 1).ApplyTo(pController);

	std::vector<CString> names;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature() || !pCard->GetCardType().IsToken())
			continue;
		CString strName = pCard->GetCardName(FALSE);
		if (std::find(names.begin(), names.end(), strName) == names.end())
			names.push_back(strName);
	}
	if (!names.empty())
		DrawCards(GetGame(), pController, (int)names.size());
	return true;
}

//____________________________________________________________________________
//
CBiteDownonCrimeCard::CBiteDownonCrimeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bite Down on Crime"), CardType::Sorcery, nID)
{
	// Target creature you control gets +2/+0 until end of turn. It deals damage equal to its power to target creature you
	// don't control.
	// As an additional cost to cast this spell, you may collect evidence 6. This spell costs {2} less to cast if evidence was
	// collected.
	for (int i = 0; i < 2; ++i)
	{
		CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Sorcery,
			i == 0 ? _T("3") GREEN_MANA_TEXT : _T("1") GREEN_MANA_TEXT,
			new AnyCreatureComparer, new AnyCreatureComparer,
			i == 0 ? _T("") : _T("Collect evidence 6. Casts"), &CBiteDownonCrimeCard::BeforeBite);
		pSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
		pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		pSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
		pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		if (i > 0)
		{
			AddCollectEvidence(pSpell, 6);
			pSpell->SetMainSpell(FALSE);
		}
	}
}

bool CBiteDownonCrimeCard::BeforeBite(CAbilityAction* pAction)
{
	CCard* pMine = NULL;
	CCard* pTheirs = NULL;
	GetDoubleTargets(pAction, pMine, pTheirs);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pMine);
	if (!pCreature)
		return true;

	PumpCreature(pCreature, 2, 0);
	if (pTheirs)
		DealDamageToCreature(pCreature, pTheirs, GET_INTEGER(pCreature->GetPower()));
	return true;
}

//____________________________________________________________________________
//
CBreakOutCard::CBreakOutCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Break Out"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBreakOutCard::OnSelected))
	, m_CreatureFilter(_T("creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// Look at the top six cards of your library. You may reveal a creature card from among them. If that card has mana value 2
	// or less, you may put it onto the battlefield and it gains haste until end of turn. If you didn't put the revealed card
	// onto the battlefield this way, put it into your hand. Put the rest on the bottom of your library in a random order.
	AddSorcery(this, RED_MANA_TEXT GREEN_MANA_TEXT, &CBreakOutCard::BeforeResolution);
}

bool CBreakOutCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nLibrary = pController->GetZoneById(ZoneId::Library)->GetSize();
	int nCount = nLibrary < 6 ? nLibrary : 6;
	if (nCount <= 0)
		return true;

	CCountedCardContainer cards;
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nCount,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer, &cards);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::AllPlayers,
		&m_CreatureFilter,
		ZoneId::Hand,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);

	// (the revealed card is put into the hand first; if its mana value is 2 or less, the player may put it onto the battlefield)
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Hand || pCard->GetConvertedManaCost() > 2)
			continue;

		std::vector<SelectionEntry> entries;
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		{
			SelectionEntry entry;
			entry.dwContext = 0;
			entry.strText.Format(_T("Keep %s in your hand"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	}
	return true;
}

void CBreakOutCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() != ZoneId::Hand)
				continue;
			CMoveCardModifier(ZoneId::Hand, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
			if (pCard->GetZoneId() == ZoneId::Battlefield)
				if (CCreatureCard* pKeywordCreature = dynamic_cast<CCreatureCard*>(pCard)) pKeywordCreature->GetCreatureKeyword()->AddHaste(TRUE);
		}
}

//____________________________________________________________________________
//
CCallaSurpriseWitnessCard::CCallaSurpriseWitnessCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Call a Surprise Witness"), CardType::Sorcery, nID)
{
	// Return target creature card with mana value 3 or less from your graveyard to the battlefield. Put a flying counter on
	// it. It's a Spirit in addition to its other types.
	AddGraveyardSorcery(this, _T("1") WHITE_MANA_TEXT,
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false),
			new ConvertedManaCostComparer<std::less_equal<int>>(3)),
		&CCallaSurpriseWitnessCard::BeforeResolution);
}

bool CCallaSurpriseWitnessCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCardCounterModifier(FLYING_COUNTER, +1).ApplyTo(pCard);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (pCreature)
		CCreatureTypeModifier(SingleCreatureType::Spirit, TRUE).ApplyTo(pCreature);
	return false;
}

//____________________________________________________________________________
//
CCeaseDesistCard::CCeaseDesistCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cease // Desist"), CardType::Instant | CardType::Sorcery, nID)
{
	// Cease {1}{B/G}, Instant: Exile up to two target cards from a single graveyard. Target player gains 2 life and draws a
	// card.
	{
		std::vector<CString> costs;
		GetHybridCosts(_T("1"), 1, BLACK_MANA_TEXT, GREEN_MANA_TEXT, costs);
		for (size_t i = 0; i < costs.size(); ++i)
		{
			counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, costs[i],
				new TrueCardComparer, FALSE, FALSE_CARD_COMPARER, TRUE, _T("")));
			cpSpell->GetTargeting1()->SetSubjectZoneId(ZoneId::Graveyard);
			cpSpell->GetTargeting1()->SetSubjectCount(0, 2);
			cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
			cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
			cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCeaseDesistCard::BeforeCease));
			SetSplitHalf(cpSpell.GetPointer(), _T("Cease"));
			if (i > 0)
				cpSpell->SetMainSpell(FALSE);
			AddSpell(cpSpell.GetPointer());
		}
	}

	// Desist {4}{G/W}{G/W}, Sorcery: Destroy all artifacts and enchantments.
	{
		std::vector<CString> costs;
		GetHybridCosts(_T("4"), 2, GREEN_MANA_TEXT, WHITE_MANA_TEXT, costs);
		for (size_t i = 0; i < costs.size(); ++i)
		{
			CGenericSpell* pSpell = AddSorcery(this, costs[i], &CCeaseDesistCard::BeforeDesist);
			SetSplitHalf(pSpell, _T("Desist"));
			pSpell->SetMainSpell(FALSE);
		}
	}
}

bool CCeaseDesistCard::BeforeCease(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	// (from a single graveyard: only the cards with the same owner as the first one)
	CCountedCardContainer cards;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(cards);
	CPlayer* pOwner = NULL;
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		if (!pOwner)
			pOwner = pCard->GetOwner();
		if (pCard->GetOwner() == pOwner)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	}

	CPlayer* pPlayer = (CPlayer*)pDoubleAction->GetTargetGroup2().GetFirstPlayerSubject();
	if (pPlayer)
	{
		GainLife(this, pPlayer, 2);
		DrawCards(GetGame(), pPlayer, 1);
	}
	return false;
}

bool CCeaseDesistCard::BeforeDesist(CAbilityAction* pAction)
{
	DestroyAll(GetGame(), CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false));
	return true;
}

//____________________________________________________________________________
//
CCerebralConfiscationCard::CCerebralConfiscationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cerebral Confiscation"), CardType::Sorcery, nID)
	, m_NonlandFilter(_T("nonland card"), _T("nonland cards"),
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
{
	// Choose one - Target opponent discards two cards.
	{
		counted_ptr<CTargetPlayerDiscardCardSpell> cpSpell(::CreateObject<CTargetPlayerDiscardCardSpell>(this,
			AbilityType::Sorcery, _T("2") BLACK_MANA_TEXT, 2, MoveType::Discard, ZoneId::Graveyard, TRUE, TRUE,
			CCardFilter::GetFilter(_T("cards"))));
		cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
		cpSpell->SetAbilityText(_T("Target opponent discards two cards. Casts"));
		AddSpell(cpSpell.GetPointer());
	}

	// Target opponent reveals their hand. You choose a nonland card from it. That player discards that card.
	{
		counted_ptr<CTargetPlayerDiscardCardSpell> cpSpell(::CreateObject<CTargetPlayerDiscardCardSpell>(this,
			AbilityType::Sorcery, _T("2") BLACK_MANA_TEXT, 1, MoveType::Discard, ZoneId::Graveyard, TRUE, FALSE,
			&m_NonlandFilter));
		cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
		cpSpell->SetAbilityText(_T("You choose a nonland card from target opponent's hand. Casts"));
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CDeadlyComplicationCard::CDeadlyComplicationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deadly Complication"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDeadlyComplicationCard::OnSelected))
{
	// Choose one or both - Destroy target creature.
	{
		CTargetSpell* pSpell = AddOneTargetSpell(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT RED_MANA_TEXT,
			new AnyCreatureComparer, FALSE, Characteristic::Negative, &CDeadlyComplicationCard::BeforeDestroy);
		pSpell->SetAbilityText(_T("Destroy target creature. Casts"));
	}

	// Put a +1/+1 counter on target suspected creature you control. You may have it become no longer suspected.
	{
		CTargetSpell* pSpell = AddOneTargetSpell(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT RED_MANA_TEXT,
			new AndCardComparer(new AnyCreatureComparer, new CardFlagComparer(CardFlag::Suspected, false)), FALSE,
			Characteristic::Positive, &CDeadlyComplicationCard::BeforeCounter);
		pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		pSpell->SetAbilityText(_T("Put a +1/+1 counter on target suspected creature you control. Casts"));
	}

	// Both modes
	{
		CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT RED_MANA_TEXT,
			new AnyCreatureComparer,
			new AndCardComparer(new AnyCreatureComparer, new CardFlagComparer(CardFlag::Suspected, false)),
			_T("Both modes. Casts"), &CDeadlyComplicationCard::BeforeBoth);
		pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
		pSpell->GetTargeting2()->SetIncludeControllerCardsOnly();
		pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	}
}

bool CDeadlyComplicationCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy, pAction->GetController()).ApplyTo(pCard);
	return false;
}

bool CDeadlyComplicationCard::BeforeCounter(CAbilityAction* pAction)
{
	PutCounter(pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CDeadlyComplicationCard::BeforeBoth(CAbilityAction* pAction)
{
	CCard* pDestroy = NULL;
	CCard* pCounter = NULL;
	GetDoubleTargets(pAction, pDestroy, pCounter);
	if (pDestroy)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy, pAction->GetController()).ApplyTo(pDestroy);
	PutCounter(pCounter, pAction->GetController());
	return false;
}

void CDeadlyComplicationCard::PutCounter(CCard* pCreature, CPlayer* pController)
{
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return;

	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCreature);
	if (!CSuspectSupport::IsSuspected(pCreature))
		return;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCreature;
		entry.cpAssociatedCard = pCreature;
		entry.strText.Format(_T("%s becomes no longer suspected"), pCreature->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText.Format(_T("%s stays suspected"), pCreature->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
}

void CDeadlyComplicationCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext)
		{
			CCard* pCreature = (CCard*)it->dwContext;
			if (pCreature->GetZoneId() == ZoneId::Battlefield)
				CSuspectSupport::Unsuspect(pCreature);
		}
}

//____________________________________________________________________________
//
CDeadlyCoverUpCard::CDeadlyCoverUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deadly Cover-Up"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDeadlyCoverUpCard::OnSelected))
{
	// Destroy all creatures.
	AddSorcery(this, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CDeadlyCoverUpCard::BeforeResolution);

	// As an additional cost to cast this spell, you may collect evidence 6. If evidence was collected, exile a card from an
	// opponent's graveyard. Then search its owner's graveyard, hand, and library for any number of cards with that name and
	// exile them. That player shuffles, then draws a card for each card exiled from their hand this way.
	CGenericSpell* pSpell = AddSorcery(this, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CDeadlyCoverUpCard::BeforeResolution);
	AddCollectEvidence(pSpell, 6);
	pSpell->SetAbilityText(_T("Collect evidence 6. Casts"));
	pSpell->SetMainSpell(FALSE);
}

bool CDeadlyCoverUpCard::BeforeResolution(CAbilityAction* pAction)
{
	DestroyAll(GetGame(), AnyCreatureComparer());
	if (!HasCollectedEvidence(pAction))
		return true;

	CPlayer* pController = pAction->GetController();
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;
		CZone* pGraveyard = pOpponent->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)pGraveyard->GetAt(i);
			entry.cpAssociatedCard = pGraveyard->GetAt(i);
			entry.strText.Format(_T("Exile %s"), pGraveyard->GetAt(i)->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CDeadlyCoverUpCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() != ZoneId::Graveyard)
				continue;
			CPlayer* pOwner = pCard->GetOwner();
			CString strName = pCard->GetCardName(FALSE);
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);

			ExileNamedCards(pOwner, ZoneId::Graveyard, strName, pSelectionPlayer);
			int nHand = pOwner->GetZoneById(ZoneId::Hand)->GetSize();
			ExileNamedCards(pOwner, ZoneId::Hand, strName, pSelectionPlayer);
			int nExiledFromHand = nHand - pOwner->GetZoneById(ZoneId::Hand)->GetSize();
			ExileNamedCards(pOwner, ZoneId::Library, strName, pSelectionPlayer);
			pOwner->GetZoneById(ZoneId::Library)->Shuffle();
			if (nExiledFromHand > 0)
				DrawCards(GetGame(), pOwner, nExiledFromHand);
		}
}

//____________________________________________________________________________
//
CDoppelgangCard::CDoppelgangCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Doppelgang"), CardType::Sorcery, nID)
{
	// For each of X target permanents, create X tokens that are copies of that permanent.
	// (one spell for each X from 1 to 3; X is the number of targets)
	LPCTSTR costs[] = { _T("3") GREEN_MANA_TEXT BLUE_MANA_TEXT, _T("6") GREEN_MANA_TEXT BLUE_MANA_TEXT,
		_T("9") GREEN_MANA_TEXT BLUE_MANA_TEXT };
	for (int nX = 1; nX <= 3; ++nX)
	{
		CTargetSpell* pSpell = AddOneTargetSpell(this, AbilityType::Sorcery, costs[nX - 1],
			new CardTypeComparer(CardType::_Permanent, false), FALSE, Characteristic::Positive, &CDoppelgangCard::BeforeResolution);
		pSpell->GetTargeting()->SetSubjectCount(nX, nX);
		CString strText;
		strText.Format(_T("X = %d. Casts"), nX);
		pSpell->SetAbilityText(strText);
		if (nX > 1)
			pSpell->SetMainSpell(FALSE);
	}
}

bool CDoppelgangCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	int nX = cards.GetSize();
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		for (int n = 0; n < nX; ++n)
			CCardCopyModifier(GetGame(), this).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CExtractaConfessionCard::CExtractaConfessionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Extract a Confession"), CardType::Sorcery, nID)
{
	// Each opponent sacrifices a creature of their choice.
	AddSorcery(this, _T("1") BLACK_MANA_TEXT, &CExtractaConfessionCard::BeforeResolution);

	// As an additional cost to cast this spell, you may collect evidence 6. If evidence was collected, instead each opponent
	// sacrifices a creature with the greatest power among creatures they control.
	CGenericSpell* pSpell = AddSorcery(this, _T("1") BLACK_MANA_TEXT, &CExtractaConfessionCard::BeforeResolution);
	AddCollectEvidence(pSpell, 6);
	pSpell->SetAbilityText(_T("Collect evidence 6. Casts"));
	pSpell->SetMainSpell(FALSE);
}

bool CExtractaConfessionCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (!HasCollectedEvidence(pAction))
	{
		EachPlayerSacrificesCreature(GetGame(), pController, TRUE);
		return true;
	}

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;

		int nGreatest = INT_MIN;
		BOOL bAny = FALSE;
		CZone* pBattlefield = pOpponent->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
			if (pCreature && pCreature->GetCardType().IsCreature())
			{
				int nPower = GET_INTEGER(pCreature->GetPower());
				if (!bAny || nPower > nGreatest)
					nGreatest = nPower;
				bAny = TRUE;
			}
		}
		if (!bAny)
			continue;

		CCardFilter filter(_T("creature with the greatest power"), _T("creatures with the greatest power"),
			new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::greater_equal<int>>(nGreatest)));
		ChooseAndMove(GetGame(), pOpponent, ZoneId::Battlefield, 1, 1, &filter, ZoneId::Graveyard, MoveType::Sacrifice);
	}
	return true;
}

//____________________________________________________________________________
//
CFlotsamJetsamCard::CFlotsamJetsamCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Flotsam // Jetsam"), CardType::Instant | CardType::Sorcery, nID)
{
	// Flotsam {1}{G/U}, Instant: Mill three cards. Investigate.
	{
		std::vector<CString> costs;
		GetHybridCosts(_T("1"), 1, GREEN_MANA_TEXT, BLUE_MANA_TEXT, costs);
		for (size_t i = 0; i < costs.size(); ++i)
		{
			counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Instant, costs[i]));
			cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFlotsamJetsamCard::BeforeFlotsam));
			SetSplitHalf(cpSpell.GetPointer(), _T("Flotsam"));
			if (i > 0)
				cpSpell->SetMainSpell(FALSE);
			AddSpell(cpSpell.GetPointer());
		}
	}

	// Jetsam {4}{U/B}{U/B}, Sorcery: Each opponent mills three cards, then you may cast a spell from each opponent's graveyard
	// without paying its mana cost. If a spell cast this way would be put into a graveyard, exile it instead.
	// Partial: the engine can't cast spells without paying their cost during a resolution (only the mill).
	{
		std::vector<CString> costs;
		GetHybridCosts(_T("4"), 2, BLUE_MANA_TEXT, BLACK_MANA_TEXT, costs);
		for (size_t i = 0; i < costs.size(); ++i)
		{
			CGenericSpell* pSpell = AddSorcery(this, costs[i], &CFlotsamJetsamCard::BeforeJetsam);
			SetSplitHalf(pSpell, _T("Jetsam"));
			pSpell->SetMainSpell(FALSE);
		}
	}
}

bool CFlotsamJetsamCard::BeforeFlotsam(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	Investigate(GetGame(), pAction->GetController());
	return true;
}

bool CFlotsamJetsamCard::BeforeJetsam(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			Mill(GetGame()->GetPlayer(ip), 3);
	return true;
}

//____________________________________________________________________________
//
CFussBotherCard::CFussBotherCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fuss // Bother"), CardType::Instant | CardType::Sorcery, nID)
{
	// Fuss {2}{R/W}, Instant: Put a +1/+1 counter on each attacking creature you control.
	{
		std::vector<CString> costs;
		GetHybridCosts(_T("2"), 1, RED_MANA_TEXT, WHITE_MANA_TEXT, costs);
		for (size_t i = 0; i < costs.size(); ++i)
		{
			counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Instant, costs[i]));
			cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFussBotherCard::BeforeFuss));
			SetSplitHalf(cpSpell.GetPointer(), _T("Fuss"));
			if (i > 0)
				cpSpell->SetMainSpell(FALSE);
			AddSpell(cpSpell.GetPointer());
		}
	}

	// Bother {4}{W/U}{W/U}, Sorcery: Create three 1/1 colorless Thopter artifact creature tokens with flying. Surveil 2.
	{
		std::vector<CString> costs;
		GetHybridCosts(_T("4"), 2, WHITE_MANA_TEXT, BLUE_MANA_TEXT, costs);
		for (size_t i = 0; i < costs.size(); ++i)
		{
			CGenericSpell* pSpell = AddSorcery(this, costs[i], &CFussBotherCard::BeforeBother);
			SetSplitHalf(pSpell, _T("Bother"));
			pSpell->SetMainSpell(FALSE);
		}
	}
}

bool CFussBotherCard::BeforeFuss(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->IsAttacking())
			creatures.AddCard(pCreature, CardPlacement::Top);
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures.GetAt(i));
	return true;
}

bool CFussBotherCard::BeforeBother(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Thopter (D)"), 55053, 3).ApplyTo(pAction->GetController());
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHardHittingQuestionCard::CHardHittingQuestionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hard-Hitting Question"), CardType::Sorcery, nID)
{
	// Target creature you control deals damage equal to its power to target creature or planeswalker you don't control.
	CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Sorcery, GREEN_MANA_TEXT,
		new AnyCreatureComparer, NewCreatureOrPlaneswalkerComparer(), _T(""), &CHardHittingQuestionCard::BeforeResolution);
	pSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	pSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
}

bool CHardHittingQuestionCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pMine = NULL;
	CCard* pTheirs = NULL;
	GetDoubleTargets(pAction, pMine, pTheirs);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pMine);
	if (pCreature && pTheirs)
		DealDamageToCreatureOrPlaneswalker(pCreature, pTheirs, GET_INTEGER(pCreature->GetPower()));
	return true;
}

//____________________________________________________________________________
//
CHideinPlainSightCard::CHideinPlainSightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hide in Plain Sight"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CHideinPlainSightCard::OnSelected))
{
	// Look at the top five cards of your library, cloak two of them, and put the rest on the bottom of your library in a random
	// order.
	AddSorcery(this, _T("3") GREEN_MANA_TEXT, &CHideinPlainSightCard::BeforeResolution);
}

bool CHideinPlainSightCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	int nCount = pLibrary->GetSize() < 5 ? pLibrary->GetSize() : 5;
	if (nCount <= 0)
		return true;

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < nCount; ++i)
	{
		CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1 - i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Cloak %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	int nCloak = nCount < 2 ? nCount : 2;
	m_Selection.AddSelectionRequest(entries, nCloak, nCloak, NULL, pController);
	return true;
}

void CHideinPlainSightCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCountedCardContainer rest;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Library)
			continue;
		if (it->bSelected)
			CCloakSupport::Cloak(pCard, pSelectionPlayer);
		else
			rest.AddCard(pCard, CardPlacement::Top);
	}

	CCountedCardContainer remaining;
	for (int i = 0; i < rest.GetSize(); ++i)
		if (rest.GetAt(i)->GetZoneId() == ZoneId::Library)
			remaining.AddCard(rest.GetAt(i), CardPlacement::Top);
	if (remaining.GetSize() > 0)
		pSelectionPlayer->GetZoneById(ZoneId::Library)->ReorderCards(remaining, CardPlacement::Bottom);
}

//____________________________________________________________________________
//
CHustleBustleCard::CHustleBustleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hustle // Bustle"), CardType::Instant | CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CHustleBustleCard::OnSelected))
{
	// Hustle {U/R}, Instant: Target creature attacks or blocks this turn if able.
	// Partial: the engine has no "must block"; the creature only attacks this turn if able.
	{
		std::vector<CString> costs;
		GetHybridCosts(_T(""), 1, BLUE_MANA_TEXT, RED_MANA_TEXT, costs);
		for (size_t i = 0; i < costs.size(); ++i)
		{
			CTargetSpell* pSpell = AddOneTargetSpell(this, AbilityType::Instant, costs[i], new AnyCreatureComparer, FALSE,
				Characteristic::Negative, &CHustleBustleCard::BeforeHustle);
			SetSplitHalf(pSpell, _T("Hustle"));
			if (i > 0)
				pSpell->SetMainSpell(FALSE);
		}
	}

	// Bustle {4}{R/G}{R/G}, Sorcery: Creatures you control get +2/+2 and gain trample until end of turn. You may turn a
	// creature you control face up.
	{
		std::vector<CString> costs;
		GetHybridCosts(_T("4"), 2, RED_MANA_TEXT, GREEN_MANA_TEXT, costs);
		for (size_t i = 0; i < costs.size(); ++i)
		{
			CGenericSpell* pSpell = AddSorcery(this, costs[i], &CHustleBustleCard::BeforeBustle);
			SetSplitHalf(pSpell, _T("Bustle"));
			pSpell->SetMainSpell(FALSE);
		}
	}
}

bool CHustleBustleCard::BeforeHustle(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		if (CCreatureCard* pKeywordCreature = dynamic_cast<CCreatureCard*>(pCard)) pKeywordCreature->GetCreatureKeyword()->AddMustAttack(TRUE);
	return false;
}

bool CHustleBustleCard::BeforeBustle(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	PumpYourCreatures(pController, 2, 2, CreatureKeyword::Trample);

	std::vector<SelectionEntry> entries;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!CCloakSupport::IsFaceDown(pCard))
			continue;
		if (pCard->GetCardType().IsToken() && !CCloakSupport::CanTurnFaceUp(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Turn %s face up"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, NULL, pController);
	return true;
}

void CHustleBustleCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() == ZoneId::Battlefield && CCloakSupport::IsFaceDown(pCard))
				CCloakSupport::TurnFaceUp(pCard);
		}
}

//____________________________________________________________________________
//
CIllTimedExplosionCard::CIllTimedExplosionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ill-Timed Explosion"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CIllTimedExplosionCard::OnSelected))
{
	// Draw two cards. Then you may discard two cards. When you do, Ill-Timed Explosion deals X damage to each creature, where X
	// is the greatest mana value among cards discarded this way.
	AddSorcery(this, _T("2") BLUE_MANA_TEXT RED_MANA_TEXT, &CIllTimedExplosionCard::BeforeResolution);
}

bool CIllTimedExplosionCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	if (pController->GetZoneById(ZoneId::Hand)->GetSize() < 2)
		return true;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Discard two cards");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't discard");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CIllTimedExplosionCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext == 1)
		{
			CCountedCardContainer cards;
			CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Hand, SpecialNumber::All,
				CZoneModifier::RoleType::PrimaryPlayer,
				CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer, &cards);
			pModifier.AddSelection(MinimumValue(2), MaximumValue(2),
				CZoneModifier::RoleType::PrimaryPlayer,
				CZoneModifier::RoleType::AllPlayers,
				CCardFilter::GetFilter(_T("cards")),
				ZoneId::Graveyard,
				CZoneModifier::RoleType::PrimaryPlayer,
				CardPlacement::Top,
				MoveType::Discard,
				CZoneModifier::RoleType::PrimaryPlayer);
			pModifier.ApplyTo(pSelectionPlayer);

			int nX = 0;
			for (int i = 0; i < cards.GetSize(); ++i)
				if (cards.GetAt(i)->GetConvertedManaCost() > nX)
					nX = cards.GetAt(i)->GetConvertedManaCost();
			if (cards.GetSize() == 2 && nX > 0)
				DamageEachCreature(this, nX, FALSE);
		}
}

//____________________________________________________________________________
//
CMacabreReconstructionCard::CMacabreReconstructionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Macabre Reconstruction"), CardType::Sorcery, nID)
	, m_nCreatureTurn(-1)
{
	// Return up to two target creature cards from your graveyard to your hand.
	// This spell costs {2} less to cast if a creature card was put into your graveyard from anywhere this turn.
	for (int i = 0; i < 2; ++i)
	{
		CTargetSpell* pSpell = AddGraveyardSorcery(this,
			i == 0 ? _T("3") BLACK_MANA_TEXT : _T("1") BLACK_MANA_TEXT,
			new CardTypeComparer(CardType::Creature, false), &CMacabreReconstructionCard::BeforeResolution);
		pSpell->GetTargeting()->SetSubjectCount(0, 2);
		if (i == 0)
			AddPlayableIf(this, pSpell, &CMacabreReconstructionCard::CantReduce);
		else
		{
			AddPlayableIf(this, pSpell, &CMacabreReconstructionCard::CanReduce);
			pSpell->SetMainSpell(FALSE);
		}
	}

	// (the creature cards put into your graveyard this turn are noted in any zone, without triggering)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::_AllZones, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMacabreReconstructionCard::SetCreatureContext));
	AddAbility(cpAbility.GetPointer());
}

bool CMacabreReconstructionCard::SetCreatureContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard->GetCardType().IsToken() && pCard->GetOwner() == GetOwner())
		m_nCreatureTurn = GetGame()->GetGameTurnNumber();
	return false;
}

BOOL CMacabreReconstructionCard::CanReduce(BOOL bIncludeTricks)
{
	return m_nCreatureTurn == GetGame()->GetGameTurnNumber();
}

BOOL CMacabreReconstructionCard::CantReduce(BOOL bIncludeTricks)
{
	return !CanReduce(bIncludeTricks);
}

bool CMacabreReconstructionCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CNoWitnessesCard::CNoWitnessesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("No Witnesses"), CardType::Sorcery, nID)
{
	// Each player who controls the most creatures investigates. Then destroy all creatures.
	AddSorcery(this, _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CNoWitnessesCard::BeforeResolution);
}

bool CNoWitnessesCard::BeforeResolution(CAbilityAction* pAction)
{
	AnyCreatureComparer creatures;
	int nMost = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		int n = CCardFilter(new AnyCreatureComparer).CountIncluded(
			GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
		if (n > nMost)
			nMost = n;
	}
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		int n = CCardFilter(new AnyCreatureComparer).CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
		if (n == nMost)
			Investigate(GetGame(), pPlayer);
	}
	DestroyAll(GetGame(), creatures);
	return true;
}

//____________________________________________________________________________
//
CPickYourPoisonCard::CPickYourPoisonCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pick Your Poison"), CardType::Sorcery, nID)
	, m_ArtifactFilter(_T("artifact"), _T("artifacts"), new CardTypeComparer(CardType::Artifact, false))
	, m_EnchantmentFilter(_T("enchantment"), _T("enchantments"), new CardTypeComparer(CardType::_Enchantment, false))
	, m_FlyingFilter(_T("creature with flying"), _T("creatures with flying"),
		new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false)))
{
	// Choose one - Each opponent sacrifices an artifact of their choice.
	AddSorcery(this, GREEN_MANA_TEXT, &CPickYourPoisonCard::BeforeArtifact)->SetAbilityText(
		_T("Each opponent sacrifices an artifact. Casts"));

	// Each opponent sacrifices an enchantment of their choice.
	CGenericSpell* pSpell = AddSorcery(this, GREEN_MANA_TEXT, &CPickYourPoisonCard::BeforeEnchantment);
	pSpell->SetAbilityText(_T("Each opponent sacrifices an enchantment. Casts"));

	// Each opponent sacrifices a creature with flying of their choice.
	pSpell = AddSorcery(this, GREEN_MANA_TEXT, &CPickYourPoisonCard::BeforeFlying);
	pSpell->SetAbilityText(_T("Each opponent sacrifices a creature with flying. Casts"));
}

bool CPickYourPoisonCard::BeforeArtifact(CAbilityAction* pAction)
{
	EachOpponentSacrifices(GetGame(), pAction->GetController(), &m_ArtifactFilter);
	return true;
}

bool CPickYourPoisonCard::BeforeEnchantment(CAbilityAction* pAction)
{
	EachOpponentSacrifices(GetGame(), pAction->GetController(), &m_EnchantmentFilter);
	return true;
}

bool CPickYourPoisonCard::BeforeFlying(CAbilityAction* pAction)
{
	EachOpponentSacrifices(GetGame(), pAction->GetController(), &m_FlyingFilter);
	return true;
}

//____________________________________________________________________________
//
CPushPullCard::CPushPullCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Push // Pull"), CardType::Sorcery, nID)
{
	// Push {1}{W/B}, Sorcery: Destroy target tapped creature.
	{
		std::vector<CString> costs;
		GetHybridCosts(_T("1"), 1, WHITE_MANA_TEXT, BLACK_MANA_TEXT, costs);
		for (size_t i = 0; i < costs.size(); ++i)
		{
			CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, costs[i],
				new AndCardComparer(new AnyCreatureComparer, new TappedComparer), ZoneId::Graveyard, MoveType::Destroy);
			SetSplitHalf(pSpell, _T("Push"));
			if (i > 0)
				pSpell->SetMainSpell(FALSE);
		}
	}

	// Pull {4}{B/R}{B/R}, Sorcery: Put up to two target creature cards from a single graveyard onto the battlefield under your
	// control. They gain haste until end of turn. Sacrifice them at the beginning of the next end step.
	{
		std::vector<CString> costs;
		GetHybridCosts(_T("4"), 2, BLACK_MANA_TEXT, RED_MANA_TEXT, costs);
		for (size_t i = 0; i < costs.size(); ++i)
		{
			CTargetSpell* pSpell = AddOneTargetSpell(this, AbilityType::Sorcery, costs[i],
				new CardTypeComparer(CardType::Creature, false), FALSE, Characteristic::Positive, &CPushPullCard::BeforePull);
			pSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
			pSpell->GetTargeting()->SetSubjectCount(0, 2);
			SetSplitHalf(pSpell, _T("Pull"));
			pSpell->SetMainSpell(FALSE);
		}
	}
}

bool CPushPullCard::BeforePull(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);

	// (from a single graveyard: only the cards with the same owner as the first one)
	CPlayer* pOwner = NULL;
	CCountedCardContainer returned;
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		if (!pOwner)
			pOwner = pCard->GetOwner();
		if (pCard->GetOwner() != pOwner)
			continue;

		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController);
		pModifier.SetToPlayer(pController);
		pModifier.ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Battlefield)
		{
			if (CCreatureCard* pKeywordCreature = dynamic_cast<CCreatureCard*>(pCard)) pKeywordCreature->GetCreatureKeyword()->AddHaste(TRUE);
			returned.AddCard(pCard, CardPlacement::Top);
		}
	}
	if (returned.GetSize() > 0)
		CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &returned).ApplyTo(pController);
	return false;
}

//____________________________________________________________________________
//
CSlimeAgainstHumanityCard::CSlimeAgainstHumanityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Slime Against Humanity"), CardType::Sorcery, nID)
{
	// Create a 0/0 green Ooze creature token with trample. Put X +1/+1 counters on it, where X is two plus the total number of
	// cards you own in exile and in your graveyard that are Oozes or are named Slime Against Humanity.
	// A deck can have any number of cards named Slime Against Humanity. (not implemented: deck building)
	AddSorcery(this, _T("2") GREEN_MANA_TEXT, &CSlimeAgainstHumanityCard::BeforeResolution);
}

bool CSlimeAgainstHumanityCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	OrCardComparer comparer(new CreatureTypeComparer(CREATURE_TYPE(Ooze), false),
		new CardNameComparer(_T("Slime Against Humanity")));

	int nX = 2;
	ZoneId zones[] = { ZoneId::Exile, ZoneId::Graveyard };
	for (int z = 0; z < 2; ++z)
	{
		CZone* pZone = pController->GetZoneById(zones[z]);
		for (int i = 0; i < pZone->GetSize(); ++i)
			if (pZone->GetAt(i)->GetOwner() == pController && comparer(pZone->GetAt(i)))
				++nX;
	}

	// (the 0/0 green Ooze token of Ooze Garden, with trample)
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Ooze (A)"), 2772, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	for (int i = 0; i < tokens.GetSize(); ++i)
	{
		if (CCreatureCard* pKeywordCreature = dynamic_cast<CCreatureCard*>(tokens.GetAt(i))) pKeywordCreature->GetCreatureKeyword()->AddTrample(FALSE);
		CCardCounterModifier(_T("+1/+1"), nX).ApplyTo(tokens.GetAt(i));
	}
	return true;
}

//____________________________________________________________________________
//
CSoulSearchCard::CSoulSearchCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Soul Search"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSoulSearchCard::OnSelected))
{
	// Target opponent reveals their hand. You choose a nonland card from it. Exile that card. If the card's mana value is 1 or
	// less, create a 1/1 white and black Spirit creature token with flying.
	CTargetSpell* pSpell = AddPlayerSorcery(this, WHITE_MANA_TEXT BLACK_MANA_TEXT, &CSoulSearchCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CSoulSearchCard::BeforeResolution(CAbilityAction* pAction)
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
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return false;
}

void CSoulSearchCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() != ZoneId::Hand)
				continue;
			int nManaValue = pCard->GetConvertedManaCost();
			CMoveCardModifier(ZoneId::Hand, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
			if (nManaValue <= 1)
				CTokenCreationModifier(GetGame(), SPIRIT_C_TOKEN_NAME, SPIRIT_C_TOKEN_ID, 1).ApplyTo(pSelectionPlayer);
		}
}

//____________________________________________________________________________
//
CSuspiciousDetonationCard::CSuspiciousDetonationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Suspicious Detonation"), CardType::Sorcery, nID)
	, m_nSacrificeTurn(-1)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Suspicious Detonation deals 4 damage to target creature.
	// This spell costs {3} less to cast if you've sacrificed an artifact this turn.
	for (int i = 0; i < 2; ++i)
	{
		CTargetChgLifeSpell* pSpell = AddDamageSorcery(this, i == 0 ? _T("4") RED_MANA_TEXT : _T("1") RED_MANA_TEXT,
			4, new AnyCreatureComparer, FALSE);
		if (i == 0)
			AddPlayableIf(this, pSpell, &CSuspiciousDetonationCard::CantReduce);
		else
		{
			AddPlayableIf(this, pSpell, &CSuspiciousDetonationCard::CanReduce);
			pSpell->SetMainSpell(FALSE);
		}
	}

	// (the artifacts you sacrifice this turn are noted in any zone, without triggering)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSuspiciousDetonationCard::SetSacrificeContext));
	AddAbility(cpAbility.GetPointer());
}

bool CSuspiciousDetonationCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType == MoveType::Sacrifice && GetController() && pByPlayer == GetController())
		m_nSacrificeTurn = GetGame()->GetGameTurnNumber();
	return false;
}

BOOL CSuspiciousDetonationCard::CanReduce(BOOL bIncludeTricks)
{
	return m_nSacrificeTurn == GetGame()->GetGameTurnNumber();
}

BOOL CSuspiciousDetonationCard::CantReduce(BOOL bIncludeTricks)
{
	return !CanReduce(bIncludeTricks);
}

//____________________________________________________________________________
//
CTheyWentThisWayCard::CTheyWentThisWayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("They Went This Way"), CardType::Sorcery, nID)
{
	// Search your library for a basic land card, put it onto the battlefield tapped, then shuffle. Investigate.
	AddSorcery(this, _T("2") GREEN_MANA_TEXT, &CTheyWentThisWayCard::BeforeResolution);
}

bool CTheyWentThisWayCard::BeforeResolution(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTorchtheWitnessCard::CTorchtheWitnessCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Torch the Witness"), CardType::Sorcery, nID)
{
	// Torch the Witness deals twice X damage to target creature. If excess damage was dealt to that creature this way,
	// investigate.
	// (excess damage: more damage than the creature's toughness minus the damage already marked, before the damage)
	CTargetSpell* pSpell = AddCreatureSorcery(this, RED_MANA_TEXT, Characteristic::Negative,
		&CTorchtheWitnessCard::BeforeResolution);
	SetX(pSpell);
}

bool CTorchtheWitnessCard::BeforeResolution(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;

	int nDamage = 2 * GetX(pAction);
	if (nDamage <= 0)
		return false;
	int nLethal = GET_INTEGER(pCreature->GetLife());
	DealSpellDamage(this, pCreature, NULL, nDamage);
	if (nDamage > nLethal)
		Investigate(GetGame(), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CWorldsoulsRageCard::CWorldsoulsRageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Worldsoul's Rage"), CardType::Sorcery, nID)
{
	// Worldsoul's Rage deals X damage to any target. Put up to X land cards from your hand and/or graveyard onto the battlefield
	// tapped.
	CTargetSpell* pSpell = AddOneTargetSpell(this, AbilityType::Sorcery, RED_MANA_TEXT GREEN_MANA_TEXT,
		NewAnyTargetComparer(), TRUE, Characteristic::Negative, &CWorldsoulsRageCard::BeforeResolution);
	SetX(pSpell);
}

bool CWorldsoulsRageCard::BeforeResolution(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX <= 0)
		return false;

	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		DealSpellDamage(this, NULL, pPlayer, nX);
	else
	{
		CCard* pCard = pAction->GetAssociatedCard();
		if (pCard && pCard->GetCardType().IsCreature())
			DealSpellDamage(this, pCard, NULL, nX);
		else
			DealDamageToCreatureOrPlaneswalker(this, pCard, nX);
	}

	// (first from the hand, then from the graveyard)
	CPlayer* pController = pAction->GetController();
	ZoneId zones[] = { ZoneId::Hand, ZoneId::Graveyard };
	for (int z = 0; z < 2 && nX > 0; ++z)
	{
		int nAvailable = CCardFilter::GetFilter(_T("lands"))->CountIncluded(pController->GetZoneById(zones[z])->GetCardContainer());
		if (nAvailable <= 0)
			continue;

		CCountedCardContainer cards;
		CZoneModifier pModifier = CZoneModifier(GetGame(), zones[z], SpecialNumber::All,
			CZoneModifier::RoleType::PrimaryPlayer,
			CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer, &cards);
		pModifier.AddSelection(MinimumValue(0), MaximumValue(nX < nAvailable ? nX : nAvailable),
			CZoneModifier::RoleType::PrimaryPlayer,
			CZoneModifier::RoleType::AllPlayers,
			CCardFilter::GetFilter(_T("lands")),
			ZoneId::Battlefield,
			CZoneModifier::RoleType::PrimaryPlayer,
			CardPlacement::Top,
			MoveType::Others,
			CZoneModifier::RoleType::PrimaryPlayer);
		pModifier.ApplyTo(pController);

		for (int i = 0; i < cards.GetSize(); ++i)
			if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			{
				CCardOrientationModifier(TRUE).ApplyTo(cards.GetAt(i));
				--nX;
			}
	}
	return false;
}

//____________________________________________________________________________
//
CArchdruidsCharmCard::CArchdruidsCharmCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Archdruid's Charm"), CardType::Instant, nID)
	, m_CreatureOrLandFilter(_T("creature or land card"), _T("creature or land cards"),
		new OrCardComparer(new CardTypeComparer(CardType::Creature, false), new CardTypeComparer(CardType::_Land, false)))
{
	// Choose one - Search your library for a creature or land card and reveal it. Put it onto the battlefield tapped if it's a
	// land card. Otherwise, put it into your hand. Then shuffle.
	AddInstant(this, GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, &CArchdruidsCharmCard::BeforeSearch)->SetAbilityText(
		_T("Search your library for a creature or land card. Casts"));

	// Put a +1/+1 counter on target creature you control. It deals damage equal to its power to target creature you don't
	// control.
	{
		CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Instant,
			GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, new AnyCreatureComparer, new AnyCreatureComparer,
			_T("Put a +1/+1 counter on target creature you control. It deals damage to target creature. Casts"),
			&CArchdruidsCharmCard::BeforeBite);
		pSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
		pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		pSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
		pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	}

	// Exile target artifact or enchantment.
	AddMoveInstant(this, GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), ZoneId::Exile, MoveType::Others)->SetAbilityText(
		_T("Exile target artifact or enchantment. Casts"));
}

bool CArchdruidsCharmCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer cards;
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer, &cards);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::AllPlayers,
		&m_CreatureOrLandFilter,
		ZoneId::Hand,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);

	// (a land card goes from the hand onto the battlefield tapped)
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Hand && pCard->GetCardType().IsLand())
		{
			CMoveCardModifier pMove = CMoveCardModifier(ZoneId::Hand, ZoneId::Battlefield, TRUE, MoveType::Others, pController);
			pMove.SetTapped(TRUE);
			pMove.ApplyTo(pCard);
		}
	}
	pController->GetZoneById(ZoneId::Library)->Shuffle();
	return true;
}

bool CArchdruidsCharmCard::BeforeBite(CAbilityAction* pAction)
{
	CCard* pMine = NULL;
	CCard* pTheirs = NULL;
	GetDoubleTargets(pAction, pMine, pTheirs);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pMine);
	if (!pCreature)
		return true;

	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCreature);
	if (pTheirs)
		DealDamageToCreature(pCreature, pTheirs, GET_INTEGER(pCreature->GetPower()));
	return true;
}

//____________________________________________________________________________
//
CAuspiciousArrivalCard::CAuspiciousArrivalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Auspicious Arrival"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 until end of turn. Investigate.
	AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CAuspiciousArrivalCard::BeforeResolution);
}

bool CAuspiciousArrivalCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 2, 2);
	Investigate(GetGame(), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CBehindtheMaskCard::CBehindtheMaskCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Behind the Mask"), CardType::Instant, nID)
{
	// Until end of turn, target artifact or creature becomes an artifact creature with base power and toughness 4/3.
	// As an additional cost to cast this spell, you may collect evidence 6. If evidence was collected, it has base power and
	// toughness 1/1 until end of turn instead.
	for (int i = 0; i < 2; ++i)
	{
		CTargetSpell* pSpell = AddTargetInstant(this, BLUE_MANA_TEXT,
			new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)),
			Characteristic::Negative, &CBehindtheMaskCard::BeforeResolution);
		if (i > 0)
		{
			AddCollectEvidence(pSpell, 6);
			pSpell->SetAbilityText(_T("Collect evidence 6. Casts"));
			pSpell->SetMainSpell(FALSE);
		}
	}
}

bool CBehindtheMaskCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	int nPower = HasCollectedEvidence(pAction) ? 1 : 4;
	int nToughness = HasCollectedEvidence(pAction) ? 1 : 3;

	if (pCard->GetCardType().IsCreature())
	{
		// (a creature that isn't an artifact becomes one until end of turn)
		if (!pCard->GetCardType().IsArtifact())
		{
			CScheduledCardModifier pType = CScheduledCardModifier(GetGame(), new CCardTypeModifier(CardType::Artifact),
				TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::ApplyToNowRemoveLater);
			pType.ApplyTo(pCard);
		}
		SetBasePowerToughness(pCard, nPower, nToughness, TRUE);
	}
	else
	{
		// (a noncreature artifact: animated until end of turn, as Karn, the Great Creator)
		LciAnimateUntilEndOfTurn(pCard, ANIMATED_ARTIFACT_B_TOKEN_NAME, ANIMATED_ARTIFACT_B_TOKEN_ID, pAction->GetController());
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard->GetIsAlsoA());
		if (pCreature)
		{
			pCreature->SetPrintedPower(Power(nPower));
			pCreature->SetPrintedToughness(Life(nToughness));
		}
	}
	return false;
}

//____________________________________________________________________________
//
CCaughtRedHandedCard::CCaughtRedHandedCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Caught Red-Handed"), CardType::Instant, nID)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Gain control of target creature until end of turn. Untap that creature. It gains haste until end of turn. Suspect it.
	// (as Threaten)
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Instant,
			_T("4") RED_MANA_TEXT,
			new AnyCreatureComparer,
			ZoneId::Battlefield, ZoneId::Battlefield, FALSE, MoveType::Others));

	cpSpell->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(FALSE));

	CCreatureKeywordModifier* pModifier = new CCreatureKeywordModifier;
	pModifier->GetModifier().SetToAdd(CreatureKeyword::Haste);
	pModifier->GetModifier().SetOneTurnOnly(TRUE);
	cpSpell->GetTargetModifier().CCreatureModifiers::push_back(pModifier);

	cpSpell->SetReturnToPreviousControllerAtNext(NodeId::CleanupStep1);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCaughtRedHandedCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CCaughtRedHandedCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CSuspectSupport::Suspect(pCard);
	return true;
}

//____________________________________________________________________________
//
CDeduceCard::CDeduceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deduce"), CardType::Instant, nID)
{
	// Draw a card. Investigate.
	AddInstant(this, _T("1") BLUE_MANA_TEXT, &CDeduceCard::BeforeResolution);
}

bool CDeduceCard::BeforeResolution(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDemandAnswersCard::CDemandAnswersCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Demand Answers"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, sacrifice an artifact or discard a card. Draw two cards.
	{
		counted_ptr<CDrawCardSpell> cpSpell(::CreateObject<CDrawCardSpell>(this, AbilityType::Instant, _T("1") RED_MANA_TEXT, 2));
		cpSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("artifacts")));
		cpSpell->SetAbilityText(_T("Sacrifice an artifact. Casts"));
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CDrawCardSpell> cpSpell(::CreateObject<CDrawCardSpell>(this, AbilityType::Instant, _T("1") RED_MANA_TEXT, 2));
		cpSpell->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
		cpSpell->SetAbilityText(_T("Discard a card. Casts"));
		cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CDragtheCanalCard::CDragtheCanalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Drag the Canal"), CardType::Instant, nID)
	, m_nDiedTurn(-1)
{
	// Create a 2/2 white and blue Detective creature token. If a creature died this turn, you gain 2 life, surveil 2, then
	// investigate.
	AddInstant(this, BLUE_MANA_TEXT BLACK_MANA_TEXT, &CDragtheCanalCard::BeforeResolution);

	// (the creatures that die this turn are noted in any zone, without triggering)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDragtheCanalCard::SetDiesContext));
	AddAbility(cpAbility.GetPointer());
}

bool CDragtheCanalCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDiedTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CDragtheCanalCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CTokenCreationModifier(GetGame(), _T("Detective (A)"), 55301, 1).ApplyTo(pController);
	if (m_nDiedTurn == GetGame()->GetGameTurnNumber())
	{
		GainLife(this, pController, 2);
		CSurveilModifier(GetGame(), 2, this).ApplyTo(pController);
		Investigate(GetGame(), pController);
	}
	return true;
}

//____________________________________________________________________________
//
CEliminatetheImpossibleCard::CEliminatetheImpossibleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Eliminate the Impossible"), CardType::Instant, nID)
{
	// Investigate. Creatures your opponents control get -2/-0 until end of turn. If any of them are suspected, they're no
	// longer suspected.
	AddInstant(this, _T("1") BLUE_MANA_TEXT, &CEliminatetheImpossibleCard::BeforeResolution);
}

bool CEliminatetheImpossibleCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Investigate(GetGame(), pController);
	PumpOpponentsCreatures(GetGame(), pController, -2, 0);

	CCountedCardContainer suspected;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;
		CZone* pBattlefield = pOpponent->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (CSuspectSupport::IsSuspected(pBattlefield->GetAt(i)))
				suspected.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < suspected.GetSize(); ++i)
		CSuspectSupport::Unsuspect(suspected.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CExposetheCulpritCard::CExposetheCulpritCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Expose the Culprit"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CExposetheCulpritCard::OnSelected))
{
	// Choose one or both - Turn target face-down creature face up.
	AddTargetInstant(this, _T("1") RED_MANA_TEXT, new AndCardComparer(new AnyCreatureComparer, new MkmFaceDownComparer),
		Characteristic::Negative, &CExposetheCulpritCard::BeforeTurnFaceUp)->SetAbilityText(
		_T("Turn target face-down creature face up. Casts"));

	// Exile any number of face-up creatures you control with disguise in a face-down pile, shuffle that pile, then cloak them.
	AddInstant(this, _T("1") RED_MANA_TEXT, &CExposetheCulpritCard::BeforeCloak)->SetAbilityText(
		_T("Exile and cloak face-up creatures you control with disguise. Casts"));

	// Both modes
	AddTargetInstant(this, _T("1") RED_MANA_TEXT, new AndCardComparer(new AnyCreatureComparer, new MkmFaceDownComparer),
		Characteristic::Negative, &CExposetheCulpritCard::BeforeBoth)->SetAbilityText(_T("Both modes. Casts"));
}

bool CExposetheCulpritCard::BeforeTurnFaceUp(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && CCloakSupport::IsFaceDown(pCard))
	{
		// (a Cloaked token whose card isn't a creature card can't be turned face up)
		if (!pCard->GetCardType().IsToken() || CCloakSupport::CanTurnFaceUp(pCard))
			CCloakSupport::TurnFaceUp(pCard);
	}
	return false;
}

bool CExposetheCulpritCard::BeforeCloak(CAbilityAction* pAction)
{
	RequestCloak(pAction->GetController());
	return true;
}

bool CExposetheCulpritCard::BeforeBoth(CAbilityAction* pAction)
{
	BeforeTurnFaceUp(pAction);
	RequestCloak(pAction->GetController());
	return false;
}

void CExposetheCulpritCard::RequestCloak(CPlayer* pController)
{
	std::vector<SelectionEntry> entries;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature() || CCloakSupport::IsFaceDown(pCard) || !dynamic_cast<CDisguiseCreatureCard*>(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile and cloak %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), NULL, pController);
}

void CExposetheCulpritCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCountedCardContainer exiled;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() != ZoneId::Battlefield)
				continue;
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
			if (pCard->GetZoneId() == ZoneId::Exile)
				exiled.AddCard(pCard, CardPlacement::Top);
		}
	for (int i = 0; i < exiled.GetSize(); ++i)
		if (exiled.GetAt(i)->GetZoneId() == ZoneId::Exile)
			CCloakSupport::Cloak(exiled.GetAt(i), pSelectionPlayer);
}

//____________________________________________________________________________
//
CFanaticalStrengthCard::CFanaticalStrengthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fanatical Strength"), CardType::Instant, nID)
{
	// Target creature gets +3/+3 and gains trample until end of turn.
	AddPumpInstant(this, _T("1") GREEN_MANA_TEXT, 3, 3, CreatureKeyword::Trample);
}

//____________________________________________________________________________
//
CFeloniousRageCard::CFeloniousRageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Felonious Rage"), CardType::Instant, nID)
	, m_pTarget(NULL)
	, m_nTurn(-1)
	, m_pController(NULL)
{
	// Target creature you control gets +2/+0 and gains haste until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, RED_MANA_TEXT, Characteristic::Positive, &CFeloniousRageCard::BeforePump);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();

	// When that creature dies this turn, create a 2/2 white and blue Detective creature token.
	// (a trigger of this card in the graveyard that remembers the creature until end of turn, as Abnormal Endurance)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFeloniousRageCard::SetTriggerContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFeloniousRageCard::BeforeDetective));
	AddAbility(cpAbility.GetPointer());
}

bool CFeloniousRageCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	PumpCreature(pCard, +2, +0, CreatureKeyword::Haste);
	m_pTarget = pCard;
	m_nTurn = GetGame()->GetGameTurnNumber();
	m_pController = pAction->GetController();
	return false;
}

bool CFeloniousRageCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pTarget && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CFeloniousRageCard::BeforeDetective(CAbilityAction* pAction)
{
	m_pTarget = NULL;
	CPlayer* pController = m_pController ? m_pController : pAction->GetController();
	CTokenCreationModifier(GetGame(), _T("Detective (A)"), 55301, 1).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CGalvanizeCard::CGalvanizeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Galvanize"), CardType::Instant, nID)
{
	// Galvanize deals 3 damage to target creature. If you've drawn two or more cards this turn, Galvanize deals 5 damage to
	// that creature instead.
	AddCreatureInstant(this, _T("1") RED_MANA_TEXT, Characteristic::Negative, &CGalvanizeCard::BeforeResolution);
}

bool CGalvanizeCard::BeforeResolution(CAbilityAction* pAction)
{
	int nDamage = pAction->GetController()->GetCardsDrawnThisTurn().GetSize() >= 2 ? 5 : 3;
	DealSpellDamage(this, pAction->GetAssociatedCard(), NULL, nDamage);
	return false;
}

//____________________________________________________________________________
//
CGetaLegUpCard::CGetaLegUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Get a Leg Up"), CardType::Instant, nID)
{
	// Until end of turn, target creature gets +1/+1 for each creature you control and gains reach.
	AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CGetaLegUpCard::BeforeResolution);
}

bool CGetaLegUpCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	int n = CCardFilter::GetFilter(_T("creatures"))->CountIncluded(
		pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	PumpCreature(pCard, n, n, CreatureKeyword::Reach);
	return false;
}

//____________________________________________________________________________
//
CIntrudeontheMindCard::CIntrudeontheMindCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Intrude on the Mind"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CIntrudeontheMindCard::OnSelected))
{
	// Reveal the top five cards of your library and separate them into two piles. An opponent chooses one of those piles. Put
	// that pile into your hand and the other into your graveyard. Create a 0/0 colorless Thopter artifact creature token with
	// flying, then put a +1/+1 counter on it for each card put into your graveyard this way.
	// (the token is a 1/1 Thopter with one +1/+1 counter fewer; none if no card was put into the graveyard)
	AddInstant(this, _T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CIntrudeontheMindCard::BeforeResolution);
}

bool CIntrudeontheMindCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	int nCount = pLibrary->GetSize() < 5 ? pLibrary->GetSize() : 5;
	if (nCount <= 0)
		return true;

	// The controller chooses the cards of the first pile
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < nCount; ++i)
	{
		CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1 - i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into the first pile"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 0, nCount, NULL, pController, 1);
	return true;
}

void CIntrudeontheMindCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	if (dwContext1 == 1)
	{
		while (m_Pile1.GetSize() > 0)
			m_Pile1.RemoveCard(m_Pile1.GetAt(0));
		while (m_Pile2.GetSize() > 0)
			m_Pile2.RemoveCard(m_Pile2.GetAt(0));

		CString strPile1, strPile2;
		for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		{
			CCard* pCard = (CCard*)it->dwContext;
			CString& strPile = it->bSelected ? strPile1 : strPile2;
			(it->bSelected ? m_Pile1 : m_Pile2).AddCard(pCard, CardPlacement::Top);
			if (!strPile.IsEmpty())
				strPile += _T(", ");
			strPile += pCard->GetCardName(TRUE);
		}

		// An opponent chooses one of the piles
		std::vector<SelectionEntry> entries;
		{
			SelectionEntry entry;
			entry.dwContext = 1;
			entry.strText.Format(_T("First pile: %s"), strPile1.IsEmpty() ? _T("(empty)") : (LPCTSTR)strPile1);
			entries.push_back(entry);
		}
		{
			SelectionEntry entry;
			entry.dwContext = 2;
			entry.strText.Format(_T("Second pile: %s"), strPile2.IsEmpty() ? _T("(empty)") : (LPCTSTR)strPile2);
			entries.push_back(entry);
		}
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, GetGame()->GetNextPlayer(pSelectionPlayer), 2, (DWORD)pSelectionPlayer);
		return;
	}

	CPlayer* pController = (CPlayer*)dwContext2;
	BOOL bFirst = TRUE;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			bFirst = (it->dwContext == 1);

	CCountedCardContainer_& hand = bFirst ? m_Pile1 : m_Pile2;
	CCountedCardContainer_& graveyard = bFirst ? m_Pile2 : m_Pile1;
	for (int i = 0; i < hand.GetSize(); ++i)
		if (hand.GetAt(i)->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(hand.GetAt(i));
	int nGraveyard = 0;
	for (int i = 0; i < graveyard.GetSize(); ++i)
		if (graveyard.GetAt(i)->GetZoneId() == ZoneId::Library)
		{
			CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others, pController).ApplyTo(graveyard.GetAt(i));
			if (graveyard.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
				++nGraveyard;
		}

	if (nGraveyard > 0)
		CreateTokensWithCounters(this, pController, _T("Thopter (D)"), 55053, 1, nGraveyard - 1);
}

//____________________________________________________________________________
//
CItDoesntAddUpCard::CItDoesntAddUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("It Doesn't Add Up"), CardType::Instant, nID)
{
	// Return target creature card from your graveyard to the battlefield. Suspect it.
	AddGraveyardInstant(this, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, new CardTypeComparer(CardType::Creature, false),
		&CItDoesntAddUpCard::BeforeResolution);
}

bool CItDoesntAddUpCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Battlefield)
		CSuspectSupport::Suspect(pCard);
	return false;
}

//____________________________________________________________________________
//
CLongGoodbyeCard::CLongGoodbyeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Long Goodbye"), CardType::Instant, nID)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Destroy target creature or planeswalker with mana value 3 or less.
	AddMoveInstant(this, _T("1") BLACK_MANA_TEXT,
		new AndCardComparer(NewCreatureOrPlaneswalkerComparer(), new ConvertedManaCostComparer<std::less_equal<int>>(3)),
		ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CMakeYourMoveCard::CMakeYourMoveCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Make Your Move"), CardType::Instant, nID)
{
	// Destroy target artifact, enchantment, or creature with power 4 or greater.
	AddMoveInstant(this, _T("2") WHITE_MANA_TEXT,
		new OrCardComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false),
			new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::greater_equal<int>>(4))),
		ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CNoMoreLiesCard::CNoMoreLiesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("No More Lies"), CardType::Instant, nID)
{
	// Counter target spell unless its controller pays {3}. If that spell is countered this way, exile it instead of putting it
	// into its owner's graveyard. (as Mana Leak and Dissipate)
	CCounterSpell* pSpell = AddCounterInstant(this, WHITE_MANA_TEXT BLUE_MANA_TEXT);
	pSpell->SetCanBeDenied();
	pSpell->GetDenialCost().SetManaCost(_T("3"));
	pSpell->SetToZone(ZoneId::Exile, TRUE);
}

//____________________________________________________________________________
//
CNotonMyWatchCard::CNotonMyWatchCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Not on My Watch"), CardType::Instant, nID)
{
	// Exile target attacking creature.
	AddMoveInstant(this, _T("1") WHITE_MANA_TEXT, new AttackingCreatureComparer, ZoneId::Exile, MoveType::Others);
}

//____________________________________________________________________________
//
COfficiousInterrogationCard::COfficiousInterrogationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Officious Interrogation"), CardType::Instant, nID)
{
	// Choose any number of target players. Investigate X times, where X is the total number of creatures those players control.
	// This spell costs {W}{U} more to cast for each target beyond the first.
	// (one target player, or both players of a two-player game for {W}{U}{W}{U})
	CTargetSpell* pSpell = AddPlayerInstant(this, WHITE_MANA_TEXT BLUE_MANA_TEXT, &COfficiousInterrogationCard::BeforeOne);
	pSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	AddInstant(this, WHITE_MANA_TEXT BLUE_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT, &COfficiousInterrogationCard::BeforeAll)
		->SetAbilityText(_T("Target each player. Casts"));
}

bool COfficiousInterrogationCard::BeforeOne(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	int nX = CCardFilter::GetFilter(_T("creatures"))->CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	for (int i = 0; i < nX; ++i)
		Investigate(GetGame(), pAction->GetController());
	return false;
}

bool COfficiousInterrogationCard::BeforeAll(CAbilityAction* pAction)
{
	int nX = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		nX += CCardFilter::GetFilter(_T("creatures"))->CountIncluded(
			GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	for (int i = 0; i < nX; ++i)
		Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
COntheJobCard::COntheJobCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("On the Job"), CardType::Instant, nID)
{
	// Creatures you control get +2/+1 until end of turn. Investigate.
	AddInstant(this, _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, &COntheJobCard::BeforeResolution);
}

bool COntheJobCard::BeforeResolution(CAbilityAction* pAction)
{
	PumpYourCreatures(pAction->GetController(), 2, 1);
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
COutColdCard::COutColdCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Out Cold"), CardType::Instant, nID)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Tap up to two target creatures and put a stun counter on each of them. Investigate.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("3") BLUE_MANA_TEXT, Characteristic::Negative, &COutColdCard::BeforeResolution);
	pSpell->GetTargeting()->SetSubjectCount(0, 2);
}

bool COutColdCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
		CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pCard);
	}
	Investigate(GetGame(), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CPresumedDeadCard::CPresumedDeadCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Presumed Dead"), CardType::Instant, nID)
	, m_pTarget(NULL)
	, m_nTurn(-1)
{
	// Until end of turn, target creature gets +2/+0 and gains "When this creature dies, return it to the battlefield under its
	// owner's control and suspect it."
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Positive, &CPresumedDeadCard::BeforePump);

	// The granted ability: a trigger of this card in the graveyard that remembers the creature until end of turn (as Abnormal
	// Endurance)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPresumedDeadCard::SetTriggerContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPresumedDeadCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CPresumedDeadCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	PumpCreature(pCard, +2, +0);
	m_pTarget = pCard;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CPresumedDeadCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pTarget && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CPresumedDeadCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = m_pTarget;
	m_pTarget = NULL;
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			CSuspectSupport::Suspect(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CReasonableDoubtCard::CReasonableDoubtCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Reasonable Doubt"), CardType::Instant, nID)
{
	// Counter target spell unless its controller pays {2}.
	// Suspect up to one target creature. (Partial: not implemented, the counterspell has only one target)
	CCounterSpell* pSpell = AddCounterInstant(this, _T("1") BLUE_MANA_TEXT);
	pSpell->SetCanBeDenied();
	pSpell->GetDenialCost().SetManaCost(_T("2"));
}

//____________________________________________________________________________
//
CSlicefromtheShadowsCard::CSlicefromtheShadowsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Slice from the Shadows"), CardType::Instant, nID)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Target creature gets -X/-X until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Negative,
		&CSlicefromtheShadowsCard::BeforeResolution);
	SetX(pSpell);
}

bool CSlicefromtheShadowsCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nX = GetX(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		PumpCreature(pCard, -nX, -nX);
	return false;
}

//____________________________________________________________________________
//
CSuddenSetbackCard::CSuddenSetbackCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sudden Setback"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSuddenSetbackCard::OnSelected))
{
	// The owner of target spell or nonland permanent puts it on their choice of the top or bottom of their library.
	// Target spell: put on top of its owner's library (as Memory Lapse; partial: the owner doesn't choose the bottom)
	{
		CCounterSpell* pSpell = AddCounterInstant(this, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT);
		pSpell->SetToZone(ZoneId::Library, TRUE);
		pSpell->SetAbilityText(_T("Target spell. Casts"));
	}

	// Target nonland permanent
	AddTargetInstant(this, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), Characteristic::Negative,
		&CSuddenSetbackCard::BeforePermanent)->SetAbilityText(_T("Target nonland permanent. Casts"));
}

bool CSuddenSetbackCard::BeforePermanent(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s on top of your library"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s on the bottom of your library"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pCard->GetOwner(), (DWORD)pCard);
	return false;
}

void CSuddenSetbackCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others);
			pModifier.SetToTop(it->dwContext == 1);
			pModifier.ApplyTo(pCard);
		}
}

//____________________________________________________________________________
//
CTheChaseIsOnCard::CTheChaseIsOnCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("The Chase Is On"), CardType::Instant, nID)
{
	// Target creature gets +3/+0 and gains first strike until end of turn. Investigate.
	AddCreatureInstant(this, _T("2") RED_MANA_TEXT, Characteristic::Positive, &CTheChaseIsOnCard::BeforeResolution);
}

bool CTheChaseIsOnCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 3, 0, CreatureKeyword::FirstStrike);
	Investigate(GetGame(), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CToxinAnalysisCard::CToxinAnalysisCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Toxin Analysis"), CardType::Instant, nID)
{
	// Target creature gains deathtouch and lifelink until end of turn. Investigate.
	AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Positive, &CToxinAnalysisCard::BeforeResolution);
}

bool CToxinAnalysisCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		GainCardKeyword(pCard, CardKeyword::Deathtouch);
		GainCardKeyword(pCard, CardKeyword::Lifelink);
	}
	Investigate(GetGame(), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CTreacherousGreedCard::CTreacherousGreedCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Treacherous Greed"), CardType::Instant, nID)
	, m_nTurn(-1)
	, m_SacrificeFilter(_T("creature that dealt damage this turn"), _T("creatures that dealt damage this turn"),
		new AndCardComparer(new AnyCreatureComparer, new MkmInContainerThisTurnComparer(&m_Damagers, &m_nTurn)))
{
	// As an additional cost to cast this spell, sacrifice a creature that dealt damage this turn.
	// Draw three cards. Each opponent loses 3 life and you gain 3 life.
	CGenericSpell* pSpell = AddInstant(this, _T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, &CTreacherousGreedCard::BeforeResolution);
	pSpell->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);

	// (the creatures that deal damage this turn are noted in any zone, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealtAny,
				CWhenDamageDealtAny::CreatureEventCallback, &CWhenDamageDealtAny::SetCreatureEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTreacherousGreedCard::SetCreatureDamageContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealtAny,
				CWhenDamageDealtAny::PlayerEventCallback, &CWhenDamageDealtAny::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTreacherousGreedCard::SetPlayerDamageContext));
		AddAbility(cpAbility.GetPointer());
	}
}

void CTreacherousGreedCard::NoteDamage(CCard* pFromCard) const
{
	if (!pFromCard || !pFromCard->GetCardType().IsCreature())
		return;
	if (m_nTurn != GetGame()->GetGameTurnNumber())
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		while (m_Damagers.GetSize() > 0)
			m_Damagers.RemoveCard(m_Damagers.GetAt(0));
	}
	for (int i = 0; i < m_Damagers.GetSize(); ++i)
		if (m_Damagers.GetAt(i) == pFromCard)
			return;
	m_Damagers.AddCard(pFromCard, CardPlacement::Top);
}

bool CTreacherousGreedCard::SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	NoteDamage(pFromCard);
	return false;
}

bool CTreacherousGreedCard::SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	NoteDamage(pFromCard);
	return false;
}

bool CTreacherousGreedCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 3);
	EachOpponentLosesLife(this, pController, 3);
	GainLife(this, pController, 3);
	return true;
}

//____________________________________________________________________________
//
CUnauthorizedExitCard::CUnauthorizedExitCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unauthorized Exit"), CardType::Instant, nID)
{
	// Return target nonland permanent to its owner's hand. Surveil 1.
	AddTargetInstant(this, _T("1") BLUE_MANA_TEXT, new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
		Characteristic::Negative, &CUnauthorizedExitCard::BeforeResolution);
}

bool CUnauthorizedExitCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CKyloxsVoltstriderCard::CKyloxsVoltstriderCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Kylox's Voltstrider"), CardType::Artifact, nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// Collect evidence 6: This Vehicle becomes an artifact creature until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	AddCollectEvidence(cpAbility.GetPointer(), 6);
	cpAbility->SetAbilityText(_T("This Vehicle becomes an artifact creature until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKyloxsVoltstriderCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());

	// Whenever this Vehicle attacks, you may cast an instant or sorcery spell from among cards exiled with it. If that spell
	// would be put into a graveyard, put it on the bottom of its owner's library instead.
	// Not implemented: the engine can't cast spells from exile during a resolution.

	// Crew 2
	m_Crew.AddCrewAbility(2, _T("Kylox's Voltstrider (Vehicle)"), 64238);
}

bool CKyloxsVoltstriderCard::BeforeAnimate(CAbilityAction* pAction)
{
	m_Crew.Animate(pAction->GetController());
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAbsolvingLammasuCard::CAbsolvingLammasuCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Absolving Lammasu"), CardType::Creature, CREATURE_TYPE(Lammasu), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(3))
{
	// When this creature enters, all suspected creatures are no longer suspected.
	AddEnterTrigger(this, &CAbsolvingLammasuCard::BeforeUnsuspect);

	// When this creature dies, you gain 3 life and suspect up to one target creature an opponent controls.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CAbsolvingLammasuCard::BeforeSuspect, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetIncludePlayers(FALSE);
	pTargeting->SetSubjectCount(0, 1);
}

bool CAbsolvingLammasuCard::BeforeUnsuspect(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			if (CSuspectSupport::IsSuspected(creatures.GetAt(i)))
				CSuspectSupport::Unsuspect(creatures.GetAt(i));
	}
	return true;
}

bool CAbsolvingLammasuCard::BeforeSuspect(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard && pCard->GetCardType().IsCreature())
		CSuspectSupport::Suspect(pCard);
	return false;
}

//____________________________________________________________________________
//
CAureliasVindicatorCard::CAureliasVindicatorCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Aurelia's Vindicator"), CardType::Creature, CREATURE_TYPE(Angel), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(2), _T("3") WHITE_MANA_TEXT)
{
	// Flying, lifelink, ward {2}
	AddCreatureType(SingleCreatureType::Angel);
	AddCreatureKeyword(CreatureKeyword::Flying);
	AddCardKeyword(CardKeyword::Lifelink);
	// (the ward {2} of the face-down permanent also works face up)
	m_FaceDownWard.SetFaceDownOnly(FALSE);

	// Disguise {X}{3}{W}
	// Partial: the disguise cost is {3}{W} (X is always 0).

	// When this creature is turned face up, exile up to X other target creatures from the battlefield and/or creature cards
	// from graveyards. When this creature leaves the battlefield, return the exiled cards to their owners' hands.
	// Not implemented: with X = 0 the ability doesn't do anything.
}

//____________________________________________________________________________
//
CCaseFileAuditorCard::CCaseFileAuditorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Case File Auditor"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(4))
{
	// When this creature enters and whenever you solve a Case, look at the top six cards of your library. You may reveal an
	// enchantment card from among them and put it into your hand. Put the rest on the bottom of your library in a random
	// order.
	AddEnterTrigger(this, &CCaseFileAuditorCard::BeforeLook);
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCaseFileAuditorCard::SetSolveContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCaseFileAuditorCard::BeforeLook));
		AddAbility(cpAbility.GetPointer());
	}

	// You may spend mana as though it were mana of any color to cast Case spells.
	// Not implemented: the engine can't spend mana as though it were mana of any color.
}

bool CCaseFileAuditorCard::SetSolveContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	// (a Case is solved when it gets its "solved" counter)
	return pFromCard && pFromCard->GetController() == GetController() && (CString)name == MKM_SOLVED_COUNTER && n_value > old;
}

bool CCaseFileAuditorCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 6, 0, 1, CCardFilter::GetFilter(_T("enchantments")));
	return true;
}

//____________________________________________________________________________
//
CDefenestratedPhantomCard::CDefenestratedPhantomCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Defenestrated Phantom"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(3), _T("4") WHITE_MANA_TEXT)
{
	// Flying
	AddCreatureType(SingleCreatureType::Spirit);
	AddCreatureKeyword(CreatureKeyword::Flying);

	// Disguise {4}{W}
}

//____________________________________________________________________________
//
CEssenceofAntiquityCard::CEssenceofAntiquityCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Essence of Antiquity"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(1), Life(10), _T("2") WHITE_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Golem);

	// Disguise {2}{W}

	// When this creature is turned face up, creatures you control gain hexproof until end of turn. Untap them.
	MkmAddFaceUpTrigger(this, &CEssenceofAntiquityCard::BeforeHexproof);
}

bool CEssenceofAntiquityCard::BeforeHexproof(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		GainCardKeyword(pCard, CardKeyword::Hexproof);
		if (pCard->GetOrientation()->IsTapped())
			CCardOrientationModifier(FALSE).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CForumFamiliarCard::CForumFamiliarCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Forum Familiar"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		WHITE_MANA_TEXT, Power(1), Life(1), _T("1") WHITE_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Cat);

	// Disguise {1}{W}

	// When this creature is turned face up, return another target permanent you control to its owner's hand and put a +1/+1
	// counter on this creature.
	CTargeting* pTargeting = MkmAddFaceUpTargetTrigger(this, &CForumFamiliarCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CForumFamiliarCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	AddPlusCounter(this, 1);
	return false;
}

//____________________________________________________________________________
//
CGriffnautTrackerCard::CGriffnautTrackerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Griffnaut Tracker"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, exile up to two target cards from a single graveyard. (as Cease: the single graveyard is
	// checked on resolution)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGriffnautTrackerCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetSubjectCount(0, 2);
	pTargeting->SetIncludePlayers(FALSE);
}

bool CGriffnautTrackerCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	CPlayer* pOwner = NULL;
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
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
CHaazdaVigilanteCard::CHaazdaVigilanteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Haazda Vigilante"), CardType::Creature, CREATURE_TYPE2(Giant, Soldier), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Whenever this creature enters or attacks, put a +1/+1 counter on target creature you control with power 2 or less.
	CTargeting* pTargetings[2];
	pTargetings[0] = AddEnterTargetTrigger(this, &CHaazdaVigilanteCard::BeforeCounter, false, Characteristic::Positive);
	pTargetings[1] = AddSelfAttackTargetTrigger(this, &CHaazdaVigilanteCard::BeforeCounter, Characteristic::Positive);
	for (int i = 0; i < 2; ++i)
	{
		pTargetings[i]->GetSubjectCardFilter().AddComparer(new CreaturePowerComparer<std::less_equal<int>>(2));
		pTargetings[i]->SetIncludeControllerCardsOnly();
	}
}

bool CHaazdaVigilanteCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CInsideSourceCard::CInsideSourceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Inside Source"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, create a 2/2 white and blue Detective creature token.
	AddEnterTrigger(this, &CInsideSourceCard::BeforeToken);

	// {3}, {T}: Target Detective you control gets +2/+0 and gains vigilance until end of turn. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
			_T("3"),
			Power(+2), Life(+0),
			CreatureKeyword::Vigilance, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable));

	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Detective), false));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	AddAbility(cpAbility.GetPointer());
}

bool CInsideSourceCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Detective (A)"), 55301, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CKarlovWatchdogCard::CKarlovWatchdogCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Karlov Watchdog"), CardType::Creature, CREATURE_TYPE(Dog), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Permanents your opponents control can't be turned face up during your turn.
	// Not implemented: the engine can't stop a permanent from being turned face up.

	// Whenever you attack with three or more creatures, creatures you control get +1/+1 until end of turn.
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CKarlovWatchdogCard::SetAttackContext,
		&CKarlovWatchdogCard::BeforePump);
}

bool CKarlovWatchdogCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return MkmAttackedWithAtLeast(const_cast<CKarlovWatchdogCard*>(this), 3);
}

bool CKarlovWatchdogCard::BeforePump(CAbilityAction* pAction)
{
	PumpYourCreatures(pAction->GetController(), 1, 1);
	return true;
}

//____________________________________________________________________________
//
CMarketwatchPhantomCard::CMarketwatchPhantomCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Marketwatch Phantom"), CardType::Creature, CREATURE_TYPE2(Spirit, Detective), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever another creature you control with power 2 or less enters, this creature gains flying until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMarketwatchPhantomCard::SetEntersContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMarketwatchPhantomCard::BeforeFlying));
	AddAbility(cpAbility.GetPointer());
}

bool CMarketwatchPhantomCard::SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return MkmIsAnotherSmallCreature(this, pCard);
}

bool CMarketwatchPhantomCard::BeforeFlying(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 0, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CMuseumNightwatchCard::CMuseumNightwatchCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Museum Nightwatch"), CardType::Creature, CREATURE_TYPE2(Centaur, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(2), _T("1") WHITE_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Centaur);
	AddCreatureType(SingleCreatureType::Soldier);

	// When this creature dies, create a 2/2 white and blue Detective creature token.
	AddDiesTrigger(this, &CMuseumNightwatchCard::BeforeToken);

	// Disguise {1}{W}
}

bool CMuseumNightwatchCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Detective (A)"), 55301, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CNeighborhoodGuardianCard::CNeighborhoodGuardianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Neighborhood Guardian"), CardType::Creature, CREATURE_TYPE(Unicorn), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever another creature you control with power 2 or less enters, target creature you control gets +1/+1 until end of
	// turn.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNeighborhoodGuardianCard::SetEntersContext));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetIncludePlayers(FALSE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNeighborhoodGuardianCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CNeighborhoodGuardianCard::SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return MkmIsAnotherSmallCreature(this, pCard);
}

bool CNeighborhoodGuardianCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		PumpCreature(pCard, 1, 1);
	return false;
}

//____________________________________________________________________________
//
CNoviceInspectorCard::CNoviceInspectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Novice Inspector"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		WHITE_MANA_TEXT, Power(1), Life(2))
{
	// When this creature enters, investigate.
	AddEnterTrigger(this, &CNoviceInspectorCard::BeforeInvestigate);
}

bool CNoviceInspectorCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPerimeterEnforcerCard::CPerimeterEnforcerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Perimeter Enforcer"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Whenever another Detective you control enters and whenever a Detective you control is turned face up, this creature
	// gets +1/+1 until end of turn. (as Case of the Pilfered Proof)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Detective), false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPerimeterEnforcerCard::SetEntersContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPerimeterEnforcerCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetTriggerIndex(UNMORPH_TRIGGER_ID);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
		cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPerimeterEnforcerCard::SetFaceUpContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPerimeterEnforcerCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CPerimeterEnforcerCard::SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard != this;
}

bool CPerimeterEnforcerCard::SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	return pCard && CreatureTypeComparer(CREATURE_TYPE(Detective), false)(pCard);
}

bool CPerimeterEnforcerCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 1);
	return true;
}

//____________________________________________________________________________
//
CSanctuaryWallCard::CSanctuaryWallCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sanctuary Wall"), CardType::_ArtifactCreature, CREATURE_TYPE(Wall), nID,
		_T("1") WHITE_MANA_TEXT, Power(0), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSanctuaryWallCard::OnSelected))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// {2}{W}, {T}: Tap target creature. You may put a stun counter on it. If you do, put a stun counter on this creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") WHITE_MANA_TEXT,
			new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSanctuaryWallCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CSanctuaryWallCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (!pCard)
		return false;

	CCardOrientationModifier(TRUE).ApplyTo(pCard);

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Put a stun counter on it and on Sanctuary Wall");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't put stun counters");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), (DWORD)pCard);
	return false;
}

void CSanctuaryWallCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext == 1)
		{
			CCard* pCard = (CCard*)dwContext1;
			if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
			{
				CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pCard);
				if (GetZoneId() == ZoneId::Battlefield)
					CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(this);
			}
		}
}

//____________________________________________________________________________
//
CSeasonedConsultantCard::CSeasonedConsultantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Seasoned Consultant"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(3))
{
	// Whenever you attack with three or more creatures, this creature gets +2/+0 until end of turn.
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CSeasonedConsultantCard::SetAttackContext,
		&CSeasonedConsultantCard::BeforePump);
}

bool CSeasonedConsultantCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return MkmAttackedWithAtLeast(const_cast<CSeasonedConsultantCard*>(this), 3);
}

bool CSeasonedConsultantCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
//
CUnyieldingGatekeeperCard::CUnyieldingGatekeeperCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Unyielding Gatekeeper"), CardType::Creature, CREATURE_TYPE2(Elephant, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(2), _T("1") WHITE_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Elephant);
	AddCreatureType(SingleCreatureType::Cleric);

	// Disguise {1}{W}

	// When this creature is turned face up, exile another target nonland permanent. If you controlled it, return it to the
	// battlefield tapped. Otherwise, its controller creates a 2/2 white and blue Detective creature token.
	CTargeting* pTargeting = MkmAddFaceUpTargetTrigger(this, &CUnyieldingGatekeeperCard::BeforeExile, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
}

bool CUnyieldingGatekeeperCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pController = pCard->GetController();
	BOOL bYours = (pController == pAction->GetController());
	BOOL bToken = pCard->GetCardType().IsToken();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Exile && !bToken)
		return false;

	if (bYours)
	{
		if (!bToken)
		{
			CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
			if (pCard->GetZoneId() == ZoneId::Battlefield)
				CCardOrientationModifier(TRUE).ApplyTo(pCard);
		}
	}
	else
		CTokenCreationModifier(GetGame(), _T("Detective (A)"), 55301, 1).ApplyTo(pController);
	return false;
}

//____________________________________________________________________________
//
CWojekInvestigatorCard::CWojekInvestigatorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Wojek Investigator"), CardType::Creature, CREATURE_TYPE2(Angel, Detective), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// At the beginning of your upkeep, investigate once for each opponent who has more cards in hand than you.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CWojekInvestigatorCard::SetUpkeepContext,
		&CWojekInvestigatorCard::BeforeInvestigate);
}

int CWojekInvestigatorCard::CountOpponentsWithMoreCards() const
{
	CPlayer* pController = GetController();
	int nMine = pController->GetZoneById(ZoneId::Hand)->GetSize();
	int nCount = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pController && pPlayer->GetZoneById(ZoneId::Hand)->GetSize() > nMine)
			++nCount;
	}
	return nCount;
}

bool CWojekInvestigatorCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return CountOpponentsWithMoreCards() > 0;
}

bool CWojekInvestigatorCard::BeforeInvestigate(CAbilityAction* pAction)
{
	int nCount = CountOpponentsWithMoreCards();
	if (nCount > 0)
		Investigate(GetGame(), pAction->GetController(), nCount);
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAftermathAnalystCard::CAftermathAnalystCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Aftermath Analyst"), CardType::Creature, CREATURE_TYPE2(Elf, Detective), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
{
	// When this creature enters, mill three cards.
	AddEnterTrigger(this, &CAftermathAnalystCard::BeforeMill);

	// {3}{G}, Sacrifice this creature: Return all land cards from your graveyard to the battlefield tapped.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") GREEN_MANA_TEXT));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Return all land cards from your graveyard to the battlefield tapped. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAftermathAnalystCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CAftermathAnalystCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	return true;
}

bool CAftermathAnalystCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	CCountedCardContainer lands;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (pGraveyard->GetAt(i)->GetCardType().IsLand())
			lands.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);

	for (int i = 0; i < lands.GetSize(); ++i)
	{
		CCard* pLand = lands.GetAt(i);
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pLand);
		if (pLand->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(pLand);
	}
	return true;
}

//____________________________________________________________________________
//
CAxebaneFeroxCard::CAxebaneFeroxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Axebane Ferox"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
	, m_Ward(this)
{
	// Deathtouch, haste
	GetCardKeyword()->AddDeathtouch(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Ward-Collect evidence 4. (the cost of the ward, as Burly Breaker in Innistrad: Midnight Hunt)
	m_Ward.SetCostCallback(CWardSupport::CostCallback(this, &CAxebaneFeroxCard::AddWardCost));
}

void CAxebaneFeroxCard::AddWardCost(CCost& cost, CCard* pWardCard, CPlayer* pPayer)
{
	cost.AddCollectEvidenceCost(4, CCardFilter::GetFilter(_T("cards")));
}

//____________________________________________________________________________
//
CGlintWeaverCard::CGlintWeaverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Glint Weaver"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGlintWeaverCard::OnSelected))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, distribute three +1/+1 counters among one, two, or three target creatures, then you gain life
	// equal to the greatest toughness among creatures you control. (the counters are distributed when it resolves, one at a
	// time, as Grove's Bounty in Wilds of Eldraine; each target gets at least one)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGlintWeaverCard::BeforeCounters, false, Characteristic::Positive);
	pTargeting->SetSubjectCount(1, 3);
	pTargeting->SetIncludePlayers(FALSE);
}

bool CGlintWeaverCard::BeforeCounters(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);

	while (m_Targets.GetSize() > 0)
		m_Targets.RemoveCard(m_Targets.GetAt(0));
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
		{
			m_Targets.AddCard(targets.GetAt(i), CardPlacement::Top);
			AddPlusCounter(targets.GetAt(i), 1);
		}

	int nRemaining = 3 - targets.GetSize();
	if (m_Targets.GetSize() == 1 && nRemaining > 0)
		AddPlusCounter(m_Targets.GetAt(0), nRemaining);
	else if (m_Targets.GetSize() > 1 && nRemaining > 0)
	{
		RequestCounter(pController, nRemaining);
		return false;
	}

	GainGreatestToughness(pController);
	return false;
}

void CGlintWeaverCard::RequestCounter(CPlayer* pController, int nRemaining)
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
	else
		GainGreatestToughness(pController);
}

void CGlintWeaverCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			AddPlusCounter((CCard*)it->dwContext, 1);

	int nRemaining = (int)dwContext1 - 1;
	if (nRemaining > 0)
		RequestCounter(pSelectionPlayer, nRemaining);
	else
		GainGreatestToughness(pSelectionPlayer);
}

void CGlintWeaverCard::GainGreatestToughness(CPlayer* pController)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	int nMax = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && GET_INTEGER(pCreature->GetToughness()) > nMax)
			nMax = GET_INTEGER(pCreature->GetToughness());
	}
	if (nMax > 0)
		GainLife(this, pController, nMax);
}

//____________________________________________________________________________
//
CGreenbeltRadicalCard::CGreenbeltRadicalCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Greenbelt Radical"), CardType::Creature, CREATURE_TYPE2(Centaur, Citizen), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(4), _T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Centaur);
	AddCreatureType(SingleCreatureType::Citizen);

	// Disguise {5}{G}{G}

	// When this creature is turned face up, put a +1/+1 counter on each creature you control. Creatures you control gain
	// trample until end of turn.
	MkmAddFaceUpTrigger(this, &CGreenbeltRadicalCard::BeforeCounters);
}

bool CGreenbeltRadicalCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		AddPlusCounter(creatures.GetAt(i), 1);
	PumpYourCreatures(pAction->GetController(), 0, 0, CreatureKeyword::Trample);
	return true;
}

//____________________________________________________________________________
//
CLoxodonEavesdropperCard::CLoxodonEavesdropperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Loxodon Eavesdropper"), CardType::Creature, CREATURE_TYPE2(Elephant, Detective), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(3))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// When this creature enters, investigate.
	AddEnterTrigger(this, &CLoxodonEavesdropperCard::BeforeInvestigate);

	// Whenever you draw your second card each turn, this creature gets +1/+1 and gains vigilance until end of turn.
	AddDrawContextTrigger(this, &CLoxodonEavesdropperCard::SetDrawContext, &CLoxodonEavesdropperCard::BeforePump);
}

bool CLoxodonEavesdropperCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

bool CLoxodonEavesdropperCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CLoxodonEavesdropperCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 1, CreatureKeyword::Vigilance);
	return true;
}

//____________________________________________________________________________
//
CNervousGardenerCard::CNervousGardenerCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Nervous Gardener"), CardType::Creature, CREATURE_TYPE(Dryad), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2), GREEN_MANA_TEXT)
	, m_LandFilter(_T("a land card with a basic land type"), _T("land cards with a basic land type"),
		new CardTypeComparer(CardType::Plains | CardType::Island | CardType::Swamp | CardType::Mountain | CardType::Forest, false))
{
	AddCreatureType(SingleCreatureType::Dryad);

	// Disguise {G}

	// When this creature is turned face up, search your library for a land card with a basic land type, reveal it, put it
	// into your hand, then shuffle.
	MkmAddFaceUpTrigger(this, &CNervousGardenerCard::BeforeSearch);
}

bool CNervousGardenerCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_LandFilter);
	return true;
}

//____________________________________________________________________________
//
CPompousGadaboutCard::CPompousGadaboutCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pompous Gadabout"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(2))
{
	// During your turn, this creature has hexproof.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new MkmEquipmentYourTurnComparer(this)),
			Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
	AddAbility(cpAbility.GetPointer());

	// This creature can't be blocked by creatures that don't have a name. (only the creatures that aren't face down can block
	// it, as Elusive Otter in Wilds of Eldraine)
	m_BlockerFilter.AddComparer(new MkmHasNameComparer);
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);
}

//____________________________________________________________________________
//
CRubblebeltMaverickCard::CRubblebeltMaverickCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rubblebelt Maverick"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
	, m_ThisCardFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	// When this creature enters, surveil 2.
	AddEnterTrigger(this, &CRubblebeltMaverickCard::BeforeSurveil);

	// {G}, Exile this card from your graveyard: Put a +1/+1 counter on target creature. Activate only as a sorcery. (as
	// Scavenge and CEmbalmSupport)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->SetGraveyardOnly();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_ThisCardFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRubblebeltMaverickCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CRubblebeltMaverickCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CRubblebeltMaverickCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CSampleCollectorCard::CSampleCollectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sample Collector"), CardType::Creature, CREATURE_TYPE2(Troll, Detective), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Whenever this creature attacks, you may collect evidence 3. When you do, put a +1/+1 counter on target creature you
	// control. (an optional attack trigger with the target; the evidence is collected on resolution, MkmCollectEvidenceAuto)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetIncludePlayers(FALSE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSampleCollectorCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CSampleCollectorCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard && MkmCollectEvidenceAuto(pAction->GetController(), 3))
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CSharpEyedRookieCard::CSharpEyedRookieCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sharp-Eyed Rookie"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever a creature you control enters, if its power is greater than this creature's power or its toughness is greater
	// than this creature's toughness, put a +1/+1 counter on this creature and investigate.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSharpEyedRookieCard::SetEntersContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSharpEyedRookieCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CSharpEyedRookieCard::SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || pCard == this || !pCard->GetCardType().IsCreature())
		return false;
	return GET_INTEGER(pCreature->GetPower()) > GET_INTEGER(GetPower()) ||
		GET_INTEGER(pCreature->GetToughness()) > GET_INTEGER(GetToughness());
}

bool CSharpEyedRookieCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTopiaryPantherCard::CTopiaryPantherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Topiary Panther"), CardType::Creature, CREATURE_TYPE2(Plant, Cat), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(5))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Basic landcycling {1}{G}
	AddTypeCycling(this, _T("1") GREEN_MANA_TEXT, _T("basic lands"));
}

//____________________________________________________________________________
//
CTunnelTipsterCard::CTunnelTipsterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tunnel Tipster"), CardType::Creature, CREATURE_TYPE2(Mole, Scout), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
	, m_nTurn(-1)
{
	// At the beginning of your end step, if a face-down creature entered the battlefield under your control this turn, put a
	// +1/+1 counter on this creature. (the entering is noted by a trigger that never triggers, as Fraying Sanity)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTunnelTipsterCard::SetEntersContext));
		AddAbility(cpAbility.GetPointer());
	}
	AddStepTrigger(this, NodeId::EndStep, false, &CTunnelTipsterCard::SetEndStepContext, &CTunnelTipsterCard::BeforeCounter);

	// {T}: Add {G}.
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());
}

bool CTunnelTipsterCard::SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard && pCard->GetCardType().IsCreature() && CCloakSupport::IsFaceDown(pCard))
		m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CTunnelTipsterCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nTurn == GetGame()->GetGameTurnNumber();
}

bool CTunnelTipsterCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CVengefulCreeperCard::CVengefulCreeperCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Vengeful Creeper"), CardType::Creature, CREATURE_TYPE2(Plant, Elemental), nID,
		_T("4") GREEN_MANA_TEXT, Power(5), Life(5), _T("5") GREEN_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Plant);
	AddCreatureType(SingleCreatureType::Elemental);

	// Disguise {5}{G}

	// When this creature is turned face up, destroy target artifact or enchantment an opponent controls.
	CTargeting* pTargeting = MkmAddFaceUpTargetTrigger(this, &CVengefulCreeperCard::BeforeDestroy, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CVengefulCreeperCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CVituGhaziInspectorCard::CVituGhaziInspectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vitu-Ghazi Inspector"), CardType::Creature, CREATURE_TYPE2(Elf, Detective), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
	, m_bEvidence(FALSE)
{
	// As an additional cost to cast this spell, you may collect evidence 6. (a second spell with the cost, as the bargain
	// permanents of Wilds of Eldraine; each spell notes whether evidence was collected)
	CSpell* pMain = GetSpells().GetAt(0);
	pMain->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVituGhaziInspectorCard::BeforeMainResolution));

	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, pMain->GetAbilityType(), pMain->GetCost().GetManaCost().ToString(), TRUE));
	AddCollectEvidence(cpSpell.GetPointer(), 6);
	cpSpell->SetAbilityText(_T("Casts with collect evidence 6"));
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVituGhaziInspectorCard::BeforeEvidenceResolution));
	AddSpell(cpSpell.GetPointer());

	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, if evidence was collected, put a +1/+1 counter on target creature and you gain 2 life.
	AddEnterIfTargetTrigger(this, &CVituGhaziInspectorCard::SetEvidenceContext, &CVituGhaziInspectorCard::BeforeCounter,
		Characteristic::Positive);
}

bool CVituGhaziInspectorCard::BeforeMainResolution(CAbilityAction* pAction)
{
	m_bEvidence = FALSE;
	return true;
}

bool CVituGhaziInspectorCard::BeforeEvidenceResolution(CAbilityAction* pAction)
{
	m_bEvidence = TRUE;
	return true;
}

bool CVituGhaziInspectorCard::SetEvidenceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && m_bEvidence;
}

bool CVituGhaziInspectorCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		AddPlusCounter(pCard, 1);
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBolracClanBasherCard::CBolracClanBasherCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Bolrac-Clan Basher"), CardType::Creature, CREATURE_TYPE2(Cyclops, Warrior), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(2), _T("3") RED_MANA_TEXT RED_MANA_TEXT)
{
	// Double strike, trample
	AddCreatureType(SingleCreatureType::Cyclops);
	AddCreatureType(SingleCreatureType::Warrior);
	AddCreatureKeyword(CreatureKeyword::DoubleStrike);
	AddCreatureKeyword(CreatureKeyword::Trample);

	// Disguise {3}{R}{R}
}

//____________________________________________________________________________
//
CCorneredCrookCard::CCorneredCrookCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cornered Crook"), CardType::Creature, CREATURE_TYPE2(Lizard, Warrior), nID,
		_T("4") RED_MANA_TEXT, Power(5), Life(4))
{
	// When this creature enters, you may sacrifice an artifact. When you do, this creature deals 3 damage to any target. (an
	// optional trigger with the target; the artifact is sacrificed on resolution)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCorneredCrookCard::BeforeDamage, true, Characteristic::Negative);
	SetAnyTarget(pTargeting);
}

bool CCorneredCrookCard::BeforeDamage(CAbilityAction* pAction)
{
	if (MkmSacrificeArtifact(GetGame(), pAction->GetController()))
		DealDamageToAnyTarget(this, pAction, 3);
	return false;
}

//____________________________________________________________________________
//
CCrimeNovelistCard::CCrimeNovelistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Crime Novelist"), CardType::Creature, CREATURE_TYPE2(Goblin, Bard), nID,
		_T("2") RED_MANA_TEXT, Power(1), Life(3))
{
	// Whenever you sacrifice an artifact, put a +1/+1 counter on this creature and add {R}. (as Detective's Satchel)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCrimeNovelistCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCrimeNovelistCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CCrimeNovelistCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Sacrifice && GetController() && pByPlayer == GetController();
}

bool CCrimeNovelistCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT));
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFranticScapegoatCard::CFranticScapegoatCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frantic Scapegoat"), CardType::Creature, CREATURE_TYPE(Goat), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature enters, suspect it.
	AddEnterTrigger(this, &CFranticScapegoatCard::BeforeSuspectSelf);

	// Whenever one or more other creatures you control enter, if this creature is suspected, you may suspect one of the other
	// creatures. If you do, this creature is no longer suspected. (one trigger for each creature that enters)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFranticScapegoatCard::SetEntersContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFranticScapegoatCard::BeforeSuspectOther));
	AddAbility(cpAbility.GetPointer());
}

bool CFranticScapegoatCard::BeforeSuspectSelf(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CSuspectSupport::Suspect(this);
	return true;
}

bool CFranticScapegoatCard::SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this || !pCard->GetCardType().IsCreature() || !CSuspectSupport::IsSuspected(this))
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CFranticScapegoatCard::BeforeSuspectOther(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || !CSuspectSupport::IsSuspected(this))
		return true;
	CSuspectSupport::Suspect(pCard);
	CSuspectSupport::Unsuspect(this);
	return true;
}

//____________________________________________________________________________
//
CFugitiveCodebreakerCard::CFugitiveCodebreakerCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Fugitive Codebreaker"), CardType::Creature, CREATURE_TYPE2(Goblin, Rogue), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1), _T("5") RED_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Goblin);
	AddCreatureType(SingleCreatureType::Rogue);

	// Prowess, haste
	AddProwess(this);
	AddCreatureKeyword(CreatureKeyword::Haste);

	// Disguise {5}{R}. This cost is reduced by {1} for each instant and sorcery card in your graveyard.
	// Partial: the disguise cost isn't reduced.

	// When this creature is turned face up, discard your hand, then draw three cards.
	MkmAddFaceUpTrigger(this, &CFugitiveCodebreakerCard::BeforeDiscard);
}

bool CFugitiveCodebreakerCard::BeforeDiscard(CAbilityAction* pAction)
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
CGearbaneOrangutanCard::CGearbaneOrangutanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gearbane Orangutan"), CardType::Creature, CREATURE_TYPE(Ape), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGearbaneOrangutanCard::OnSelected))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, choose one -
	// * Destroy up to one target artifact.
	// * Sacrifice an artifact. If you do, put two +1/+1 counters on this creature.
	// (the target, if any, is chosen when it triggers; the mode, on resolution)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGearbaneOrangutanCard::BeforeChoose, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	pTargeting->SetSubjectCount(0, 1);
	pTargeting->SetIncludePlayers(FALSE);
}

bool CGearbaneOrangutanCard::BeforeChoose(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = pTarget ? _T("Destroy the target artifact") : _T("Destroy up to one target artifact (no target)");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Sacrifice an artifact and put two +1/+1 counters on Gearbane Orangutan");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), (DWORD)pTarget);
	return false;
}

void CGearbaneOrangutanCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
		{
			CCard* pTarget = (CCard*)dwContext1;
			if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
				DestroyPermanent(pTarget, pSelectionPlayer);
		}
		else if (it->dwContext == 2)
		{
			if (MkmSacrificeArtifact(GetGame(), pSelectionPlayer))
				AddPlusCounter(this, 2);
		}
	}
}

//____________________________________________________________________________
//
CHarriedDronesmithCard::CHarriedDronesmithCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Harried Dronesmith"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(3))
{
	// At the beginning of combat on your turn, create a 1/1 colorless Thopter artifact creature token with flying. It gains
	// haste until end of turn. Sacrifice it at the beginning of your next end step.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CHarriedDronesmithCard::SetCombatContext,
		&CHarriedDronesmithCard::BeforeThopter);
}

bool CHarriedDronesmithCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController();
}

bool CHarriedDronesmithCard::BeforeThopter(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Thopter (D)"), 55053, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	if (tokens.GetSize() == 0)
		return true;
	PumpCreature(tokens.GetAt(0), 0, 0, CreatureKeyword::Haste);
	// (as Blitz: the End Step Sacrifice Effect sacrifices it at the beginning of the next end step)
	CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &tokens).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CIncineratoroftheGuiltyCard::CIncineratoroftheGuiltyCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Incinerator of the Guilty"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(6), Life(6))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CIncineratoroftheGuiltyCard::OnSelected))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this creature deals combat damage to a player, you may collect evidence X. When you do, this creature deals X
	// damage to each creature and planeswalker that player controls. (X is chosen on resolution; the cards are chosen
	// automatically, MkmCollectEvidenceAuto)
	counted_ptr<AfrCombatDamageAbility> cpAbility(::CreateObject<AfrCombatDamageAbility>(this));
	cpAbility->SetOptionalType(AfrCombatDamageAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetContextFunction(AfrCombatDamageAbility::ContextFunction(this, &CIncineratoroftheGuiltyCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIncineratoroftheGuiltyCard::BeforeEvidence));
	AddAbility(cpAbility.GetPointer());
}

bool CIncineratoroftheGuiltyCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)pPlayer;
	return pPlayer != NULL;
}

bool CIncineratoroftheGuiltyCard::BeforeEvidence(CAbilityAction* pAction)
{
	CPlayer* pDamaged = (CPlayer*)GetTriggerValue1(pAction);
	CPlayer* pController = pAction->GetController();
	if (!pDamaged)
		return true;

	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nTotal = 0;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		nTotal += (int)pGraveyard->GetAt(i)->GetConvertedManaCost();
	if (nTotal <= 0)
		return true;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't collect evidence");
		entries.push_back(entry);
	}
	int nMax = nTotal < 20 ? nTotal : 20;
	for (int n = 1; n <= nMax; ++n)
	{
		SelectionEntry entry;
		entry.dwContext = n;
		entry.strText.Format(_T("Collect evidence %d: %d damage to each creature and planeswalker"), n, n);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController, (DWORD)pDamaged);
	return true;
}

void CIncineratoroftheGuiltyCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		int nX = (int)it->dwContext;
		if (!it->bSelected || nX <= 0)
			continue;
		if (!MkmCollectEvidenceAuto(pSelectionPlayer, nX))
			continue;

		CPlayer* pDamaged = (CPlayer*)dwContext1;
		CZone* pBattlefield = pDamaged->GetZoneById(ZoneId::Battlefield);
		CCountedCardContainer cards;
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsCreature() || pCard->GetCardType().IsPlaneswalker())
				cards.AddCard(pCard, CardPlacement::Top);
		}
		for (int i = 0; i < cards.GetSize(); ++i)
			if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
				DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(i), nX);
	}
}

//____________________________________________________________________________
//
CInnocentBystanderCard::CInnocentBystanderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Innocent Bystander"), CardType::Creature, CREATURE_TYPE2(Goblin, Citizen), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
{
	// Whenever this creature is dealt 3 or more damage, investigate.
	AddEnrageTrigger(this, &CInnocentBystanderCard::SetDamageContext, &CInnocentBystanderCard::BeforeInvestigate);
}

bool CInnocentBystanderCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	return pToCreature == this && -(int)damage.m_nLifeDelta >= 3;
}

bool CInnocentBystanderCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CKrenkoBaronofTinStreetCard::CKrenkoBaronofTinStreetCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Krenko, Baron of Tin Street"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Goblin), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(3))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// {T}, Sacrifice an artifact: Put a +1/+1 counter on each Goblin you control.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("artifacts")));
		cpAbility->SetAbilityText(_T("Put a +1/+1 counter on each Goblin you control. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKrenkoBaronofTinStreetCard::BeforeCounters));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever an artifact is put into a graveyard from the battlefield, you may pay {R}. If you do, create a 1/1 red Goblin
	// creature token. It gains haste until end of turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->SetResolutionCost(RED_MANA_TEXT);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKrenkoBaronofTinStreetCard::BeforeGoblin));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKrenkoBaronofTinStreetCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer goblins;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Goblin), goblins);
	for (int i = 0; i < goblins.GetSize(); ++i)
		AddPlusCounter(goblins.GetAt(i), 1);
	return true;
}

bool CKrenkoBaronofTinStreetCard::BeforeGoblin(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), GOBLIN_C_TOKEN_NAME, GOBLIN_C_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	if (tokens.GetSize() > 0)
		PumpCreature(tokens.GetAt(0), 0, 0, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CKrenkosBuzzcrusherCard::CKrenkosBuzzcrusherCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Krenko's Buzzcrusher"), CardType::_ArtifactCreature, CREATURE_TYPE2(Insect, Thopter), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKrenkosBuzzcrusherCard::OnSelected))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, for each player, destroy up to one nonbasic land that player controls. For each land destroyed
	// this way, its controller may search their library for a basic land card, put it onto the battlefield tapped, then
	// shuffle. (one choice for each player, in turn)
	AddEnterTrigger(this, &CKrenkosBuzzcrusherCard::BeforeDestroy);
}

bool CKrenkosBuzzcrusherCard::BeforeDestroy(CAbilityAction* pAction)
{
	RequestLand(pAction->GetController(), 0);
	return true;
}

void CKrenkosBuzzcrusherCard::RequestLand(CPlayer* pController, int nPlayer)
{
	for (; nPlayer < GetGame()->GetPlayerCount(); ++nPlayer)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(nPlayer);
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		std::vector<SelectionEntry> entries;
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (!CardTypeComparer(CardType::NonbasicLand, false)(pCard))
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Destroy %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		if (entries.empty())
			continue;

		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't destroy a land of this player");
		entries.push_back(entry);
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController, (DWORD)nPlayer);
		return;
	}
}

void CKrenkosBuzzcrusherCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pLand = (CCard*)it->dwContext;
		if (!it->bSelected || !pLand || pLand->GetZoneId() != ZoneId::Battlefield)
			continue;
		CPlayer* pLandController = pLand->GetController();
		DestroyPermanent(pLand, pSelectionPlayer);
		if (pLand->GetZoneId() != ZoneId::Battlefield)
			SearchToBattlefield(GetGame(), pLandController, 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	}
	RequestLand(pSelectionPlayer, (int)dwContext1 + 1);
}

//____________________________________________________________________________
//
CLamplightPhoenixCard::CLamplightPhoenixCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Lamplight Phoenix"), CardType::Creature, CREATURE_TYPE(Phoenix), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
{
	// When this creature dies, you may exile it and collect evidence 4. If you do, return this card to the battlefield tapped.
	// (the cards are chosen automatically, MkmCollectEvidenceAuto)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLamplightPhoenixCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CLamplightPhoenixCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return true;

	// (the evidence can't include this card: it's exiled first)
	CPlayer* pOwner = GetOwner();
	CZone* pGraveyard = pOwner->GetZoneById(ZoneId::Graveyard);
	int nTotal = 0;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (pGraveyard->GetAt(i) != this)
			nTotal += (int)pGraveyard->GetAt(i)->GetConvertedManaCost();
	if (nTotal < 4)
		return true;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pOwner).ApplyTo(this);
	if (GetZoneId() != ZoneId::Exile || !MkmCollectEvidenceAuto(pOwner, 4))
		return true;

	CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pOwner).ApplyTo(this);
	if (GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
COffenderatLargeCard::COffenderatLargeCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Offender at Large"), CardType::Creature, CREATURE_TYPE2(Giant, Rogue), nID,
		_T("4") RED_MANA_TEXT, Power(5), Life(4), _T("4") RED_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Giant);
	AddCreatureType(SingleCreatureType::Rogue);

	// Disguise {4}{R}

	// When this creature enters or is turned face up, up to one target creature gets +2/+0 until end of turn. (entering face
	// down doesn't trigger it, as the Morph creatures of Khans of Tarkir)
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &COffenderatLargeCard::SetFaceUpEnterContext,
		&COffenderatLargeCard::BeforePump, Characteristic::Positive);
	pTargeting->SetSubjectCount(0, 1);
	pTargeting->SetIncludePlayers(FALSE);

	pTargeting = MkmAddFaceUpTargetTrigger(this, &COffenderatLargeCard::BeforePump, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetSubjectCount(0, 1);
}

bool COffenderatLargeCard::SetFaceUpEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !CCloakSupport::IsFaceDown(this);
}

bool COffenderatLargeCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		PumpCreature(pCard, 2, 0);
	return false;
}

//____________________________________________________________________________
//
CPersonofInterestCard::CPersonofInterestCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Person of Interest"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, suspect it. Create a 2/2 white and blue Detective creature token.
	AddEnterTrigger(this, &CPersonofInterestCard::BeforeSuspect);
}

bool CPersonofInterestCard::BeforeSuspect(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CSuspectSupport::Suspect(this);
	CTokenCreationModifier(GetGame(), _T("Detective (A)"), 55301, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPyrotechnicPerformerCard::CPyrotechnicPerformerCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Pyrotechnic Performer"), CardType::Creature, CREATURE_TYPE2(Lizard, Assassin), nID,
		_T("1") RED_MANA_TEXT, Power(3), Life(2), RED_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Lizard);
	AddCreatureType(SingleCreatureType::Assassin);

	// Disguise {R}

	// Whenever this creature or another creature you control is turned face up, that creature deals damage equal to its power
	// to each opponent. (as Case of the Pilfered Proof)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(UNMORPH_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPyrotechnicPerformerCard::SetFaceUpContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPyrotechnicPerformerCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CPyrotechnicPerformerCard::SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	if (!pCard || !pCard->GetCardType().IsCreature())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CPyrotechnicPerformerCard::BeforeDamage(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>((CCard*)GetTriggerValue1(pAction));
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return true;
	int nPower = GET_INTEGER(pCreature->GetPower());
	if (nPower > 0)
		DamageEachOpponent(pCreature, pAction->GetController(), nPower);
	return true;
}

//____________________________________________________________________________
//
CRecklessDetectiveCard::CRecklessDetectiveCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reckless Detective"), CardType::Creature, CREATURE_TYPE2(Devil, Detective), nID,
		_T("1") RED_MANA_TEXT, Power(0), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRecklessDetectiveCard::OnSelected))
{
	// Whenever this creature attacks, you may sacrifice an artifact or discard a card. If you do, draw a card and this creature
	// gets +2/+0 until end of turn.
	AddSelfAttackTrigger(this, &CRecklessDetectiveCard::BeforeChoose);
}

bool CRecklessDetectiveCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	BOOL bArtifact = CCardFilter::GetFilter(_T("artifacts"))->CountIncluded(
		pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0;
	BOOL bCard = pController->GetZoneById(ZoneId::Hand)->GetSize() > 0;
	if (!bArtifact && !bCard)
		return true;

	std::vector<SelectionEntry> entries;
	if (bArtifact)
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Sacrifice an artifact: draw a card and get +2/+0");
		entries.push_back(entry);
	}
	if (bCard)
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Discard a card: draw a card and get +2/+0");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't sacrifice or discard");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CRecklessDetectiveCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext == 0)
			continue;
		BOOL bDone = FALSE;
		if (it->dwContext == 1)
			bDone = MkmSacrificeArtifact(GetGame(), pSelectionPlayer);
		else
		{
			CZone* pHand = pSelectionPlayer->GetZoneById(ZoneId::Hand);
			int nBefore = pHand->GetSize();
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
			bDone = pHand->GetSize() < nBefore;
		}
		if (bDone)
		{
			DrawCards(GetGame(), pSelectionPlayer, 1);
			PumpCreature(this, 2, 0);
		}
	}
}

//____________________________________________________________________________
//
CRedHerringCard::CRedHerringCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Red Herring"), CardType::_ArtifactCreature | CardType::Clue, CREATURE_TYPE(Fish), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// This creature attacks each combat if able.
	GetCreatureKeyword()->AddMustAttackEachCombat(FALSE);

	// {2}, Sacrifice this creature: Draw a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRedHerringCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CRedHerringCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRubblebeltBraggartCard::CRubblebeltBraggartCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rubblebelt Braggart"), CardType::Creature, CREATURE_TYPE2(Lizard, Warrior), nID,
		_T("4") RED_MANA_TEXT, Power(5), Life(5))
{
	// Whenever this creature attacks, if it's not suspected, you may suspect it.
	AddSelfAttackTrigger(this, &CRubblebeltBraggartCard::BeforeSuspect, true);
}

bool CRubblebeltBraggartCard::BeforeSuspect(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !CSuspectSupport::IsSuspected(this))
		CSuspectSupport::Suspect(this);
	return true;
}

//____________________________________________________________________________
//
CVengefulTrackerCard::CVengefulTrackerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vengeful Tracker"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Whenever an opponent sacrifices an artifact, this creature deals 2 damage to them.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVengefulTrackerCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVengefulTrackerCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CVengefulTrackerCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Sacrifice || !pByPlayer || !GetController() || pByPlayer == GetController())
		return false;
	triggerContext.nValue1 = (DWORD)pByPlayer;
	return true;
}

bool CVengefulTrackerCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (pPlayer)
		DealDamageToPlayer(this, pPlayer, 2);
	return true;
}

//____________________________________________________________________________
//
// "Target opponent" for a targeting created with a creature comparer (players only)
static void MkmSetTargetOpponent(CTargeting* pTargeting)
{
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludeOpponentPlayersOnly();
}

//____________________________________________________________________________
//
CAgencyCoronerCard::CAgencyCoronerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Agency Coroner"), CardType::Creature, CREATURE_TYPE2(Ogre, Cleric), nID,
		_T("4") BLACK_MANA_TEXT, Power(3), Life(6))
	, m_SacrificeFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {2}{B}, Sacrifice another creature: Draw a card. If the sacrificed creature was suspected, draw two cards instead.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("Draw a card (two if the sacrificed creature was suspected). Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAgencyCoronerCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());

	// (the suspected creatures are noted as they're sacrificed, by a trigger that never triggers, as Fraying Sanity)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpNote(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpNote->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpNote->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAgencyCoronerCard::SetSacrificeContext));
	AddAbility(cpNote.GetPointer());
}

bool CAgencyCoronerCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType == MoveType::Sacrifice && pCard && CSuspectSupport::IsSuspected(pCard))
		m_Suspected.AddCard(pCard, CardPlacement::Top);
	return false;
}

bool CAgencyCoronerCard::BeforeDraw(CAbilityAction* pAction)
{
	int nCount = 1;
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	for (int i = 0; pSacrificed && i < pSacrificed->GetSize(); ++i)
		for (int j = 0; j < m_Suspected.GetSize(); ++j)
			if (m_Suspected.GetAt(j) == pSacrificed->GetAt(i))
				nCount = 2;
	while (m_Suspected.GetSize() > 0)
		m_Suspected.RemoveCard(m_Suspected.GetAt(0));
	DrawCards(GetGame(), pAction->GetController(), nCount);
	return true;
}

//____________________________________________________________________________
//
CAlleyAssailantCard::CAlleyAssailantCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Alley Assailant"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(3), _T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Vampire);
	AddCreatureType(SingleCreatureType::Rogue);

	// This creature enters tapped.
	SetIntoPlayTapped();

	// Disguise {4}{B}{B}

	// When this creature is turned face up, target opponent loses 3 life and you gain 3 life.
	CTargeting* pTargeting = MkmAddFaceUpTargetTrigger(this, &CAlleyAssailantCard::BeforeDrain, Characteristic::Negative);
	MkmSetTargetOpponent(pTargeting);
}

bool CAlleyAssailantCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		LoseLife(this, pPlayer, 3);
	GainLife(this, pAction->GetController(), 3);
	return false;
}

//____________________________________________________________________________
//
CBarbedServitorCard::CBarbedServitorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Barbed Servitor"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("3") BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Indestructible
	GetCardKeyword()->AddIndestructible(FALSE);

	// When this creature enters, suspect it.
	AddEnterTrigger(this, &CBarbedServitorCard::BeforeSuspect);

	// Whenever this creature deals combat damage to a player, you draw a card and you lose 1 life.
	AddCombatDamagePlayerTrigger(this, &CBarbedServitorCard::BeforeDraw);

	// Whenever this creature is dealt damage, target opponent loses that much life.
	CTargeting* pTargeting = AddEnrageTargetTrigger(this, &CBarbedServitorCard::SetDamageContext,
		&CBarbedServitorCard::BeforeLoseLife, Characteristic::Negative);
	MkmSetTargetOpponent(pTargeting);
}

bool CBarbedServitorCard::BeforeSuspect(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CSuspectSupport::Suspect(this);
	return true;
}

bool CBarbedServitorCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

bool CBarbedServitorCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	int nDamage = -(int)damage.m_nLifeDelta;
	if (pToCreature != this || nDamage <= 0)
		return false;
	triggerContext.nValue1 = (DWORD)nDamage;
	return true;
}

bool CBarbedServitorCard::BeforeLoseLife(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		LoseLife(this, pPlayer, GetTriggerValue1(pAction));
	return false;
}

//____________________________________________________________________________
//
CBasilicaStalkerCard::CBasilicaStalkerCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Basilica Stalker"), CardType::Creature, CREATURE_TYPE2(Vampire, Detective), nID,
		_T("5") BLACK_MANA_TEXT, Power(3), Life(4), _T("4") BLACK_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Vampire);
	AddCreatureType(SingleCreatureType::Detective);

	// Flying
	AddCreatureKeyword(CreatureKeyword::Flying);

	// Whenever this creature deals combat damage to a player, you gain 1 life and surveil 1.
	AddCombatDamagePlayerTrigger(this, &CBasilicaStalkerCard::BeforeSurveil);

	// Disguise {4}{B}
}

bool CBasilicaStalkerCard::BeforeSurveil(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CClandestineMeddlerCard::CClandestineMeddlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Clandestine Meddler"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, suspect up to one other target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CClandestineMeddlerCard::BeforeSuspect, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetIncludePlayers(FALSE);
	pTargeting->SetSubjectCount(0, 1);

	// Whenever one or more suspected creatures you control attack, surveil 1. (a trigger at the end of the attacker declaration,
	// as Harbin, Vanguard Aviator)
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CClandestineMeddlerCard::SetAttackContext,
		&CClandestineMeddlerCard::BeforeSurveil);
}

bool CClandestineMeddlerCard::BeforeSuspect(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard && pCard->GetCardType().IsCreature())
		CSuspectSupport::Suspect(pCard);
	return false;
}

bool CClandestineMeddlerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (GetGame()->GetActivePlayer() != GetController())
		return false;
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	for (int i = 0; i < attackers.GetSize(); ++i)
		if (CSuspectSupport::IsSuspected(attackers.GetAt(i)))
			return true;
	return false;
}

bool CClandestineMeddlerCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFesterleechCard::CFesterleechCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Festerleech"), CardType::Creature, CREATURE_TYPE2(Zombie, Leech), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Whenever this creature deals combat damage to a player, you mill two cards.
	AddCombatDamagePlayerTrigger(this, &CFesterleechCard::BeforeMill);

	// {1}{B}: This creature gets +2/+2 until end of turn. Activate only once each turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
	cpAbility->SetAbilityText(_T("This creature gets +2/+2 until end of turn. Activates"));
	cpAbility->SetMaxTurnUsageCount(1);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFesterleechCard::BeforePump));
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());
}

bool CFesterleechCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return true;
}

bool CFesterleechCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CHomicideInvestigatorCard::CHomicideInvestigatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Homicide Investigator"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_nTurn(-1)
{
	// Whenever one or more nontoken creatures you control die, investigate. This ability triggers only once each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHomicideInvestigatorCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHomicideInvestigatorCard::BeforeInvestigate));
	AddAbility(cpAbility.GetPointer());
}

bool CHomicideInvestigatorCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard->GetCardType().IsToken() || !GetController() || pCard->GetOwner() != GetController())
		return false;
	if (m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CHomicideInvestigatorCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHuntedBonebruteCard::CHuntedBonebruteCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Hunted Bonebrute"), CardType::Creature, CREATURE_TYPE2(Skeleton, Beast), nID,
		_T("2") BLACK_MANA_TEXT, Power(6), Life(2), _T("1") BLACK_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Skeleton);
	AddCreatureType(SingleCreatureType::Beast);

	// Menace
	AddCreatureKeyword(CreatureKeyword::CantBeBlockedBy1);

	// When this creature enters, target opponent creates two 1/1 white Dog creature tokens. (entering face down doesn't
	// trigger it)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
									 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHuntedBonebruteCard::SetFaceUpEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHuntedBonebruteCard::BeforeDogs));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, each opponent loses 3 life.
	AddDiesTrigger(this, &CHuntedBonebruteCard::BeforeLoseLife);

	// Disguise {1}{B}
}

bool CHuntedBonebruteCard::SetFaceUpEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !CCloakSupport::IsFaceDown(this);
}

bool CHuntedBonebruteCard::BeforeDogs(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		CTokenCreationModifier(GetGame(), _T("Dog (A)"), 55176, 2).ApplyTo(pPlayer);
	return false;
}

bool CHuntedBonebruteCard::BeforeLoseLife(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 3, FALSE);
	return true;
}

//____________________________________________________________________________
//
CLeeringOnlookerCard::CLeeringOnlookerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Leering Onlooker"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(3))
	, m_ThisCardFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	// {2}{B}{B}, Exile this card from your graveyard: Create two tapped 1/1 black Bat creature tokens with flying. (as Scavenge)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT));
	cpAbility->SetGraveyardOnly();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_ThisCardFilter);
	cpAbility->SetAbilityText(_T("Create two tapped 1/1 black Bat creature tokens with flying. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLeeringOnlookerCard::BeforeBats));
	AddAbility(cpAbility.GetPointer());
}

bool CLeeringOnlookerCard::BeforeBats(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), BAT_A_TOKEN_NAME, BAT_A_TOKEN_ID, 2, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CMassacreGirlKnownKillerCard::CMassacreGirlKnownKillerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Massacre Girl, Known Killer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Assassin), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Creatures you control have wither. (as Eventide)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new AnyCreatureComparer, Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Wither);
	AddAbility(cpAbility.GetPointer());

	// Whenever a creature an opponent controls dies, if its toughness was less than 1, draw a card.
	// Not implemented: the toughness of the creature just before it died isn't known when it's in the graveyard.
}

//____________________________________________________________________________
//
CNightdrinkerMoroiiCard::CNightdrinkerMoroiiCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Nightdrinker Moroii"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(2), BLACK_MANA_TEXT BLACK_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Vampire);

	// Flying
	AddCreatureKeyword(CreatureKeyword::Flying);

	// When this creature enters, you lose 3 life. (entering face down doesn't trigger it)
	AddEnterIfTrigger(this, &CNightdrinkerMoroiiCard::SetFaceUpEnterContext, &CNightdrinkerMoroiiCard::BeforeLoseLife);

	// Disguise {B}{B}
}

bool CNightdrinkerMoroiiCard::SetFaceUpEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !CCloakSupport::IsFaceDown(this);
}

bool CNightdrinkerMoroiiCard::BeforeLoseLife(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CPersuasiveInterrogatorsCard::CPersuasiveInterrogatorsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Persuasive Interrogators"), CardType::Creature, CREATURE_TYPE2(Gorgon, Detective), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(6))
{
	// When this creature enters, investigate.
	AddEnterTrigger(this, &CPersuasiveInterrogatorsCard::BeforeInvestigate);

	// Whenever you sacrifice a Clue, target opponent gets two poison counters. (as Crime Novelist)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Clue, false));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPersuasiveInterrogatorsCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPersuasiveInterrogatorsCard::BeforePoison));
	AddAbility(cpAbility.GetPointer());
}

bool CPersuasiveInterrogatorsCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

bool CPersuasiveInterrogatorsCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Sacrifice && GetController() && pByPlayer == GetController();
}

bool CPersuasiveInterrogatorsCard::BeforePoison(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		CPoisonModifier(GetGame(), 2).ApplyTo(pPlayer);
	return false;
}

//____________________________________________________________________________
//
CRepeatOffenderCard::CRepeatOffenderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Repeat Offender"), CardType::Creature, CREATURE_TYPE2(Human, Assassin), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// {2}{B}: If this creature is suspected, put a +1/+1 counter on it. Otherwise, suspect it.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
	cpAbility->SetAbilityText(_T("If this creature is suspected, put a +1/+1 counter on it. Otherwise, suspect it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRepeatOffenderCard::BeforeSuspect));
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());
}

bool CRepeatOffenderCard::BeforeSuspect(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	if (CSuspectSupport::IsSuspected(this))
		AddPlusCounter(this, 1);
	else
		CSuspectSupport::Suspect(this);
	return true;
}

//____________________________________________________________________________
//
CRotFarmMortipedeCard::CRotFarmMortipedeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rot Farm Mortipede"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(4))
{
	// Whenever one or more creature cards leave your graveyard, this creature gets +1/+0 and gains menace and lifelink until end
	// of turn. (one trigger for each card)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRotFarmMortipedeCard::SetLeaveContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRotFarmMortipedeCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CRotFarmMortipedeCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && GetController() && pCard->GetOwner() == GetController() && pToZone && pToZone->GetZoneId() != ZoneId::Graveyard;
}

bool CRotFarmMortipedeCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 0, CreatureKeyword::CantBeBlockedBy1);
	GainCardKeyword(this, CardKeyword::Lifelink);
	return true;
}

//____________________________________________________________________________
//
CSlimyDualleechCard::CSlimyDualleechCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Slimy Dualleech"), CardType::Creature, CREATURE_TYPE(Leech), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(4))
{
	// At the beginning of combat on your turn, target creature you control with power 2 or less gets +1/+0 and gains deathtouch
	// until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CSlimyDualleechCard::SetCombatContext,
		&CSlimyDualleechCard::BeforePump, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new CreaturePowerComparer<std::less_equal<int>>(2));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetIncludePlayers(FALSE);
}

bool CSlimyDualleechCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController();
}

bool CSlimyDualleechCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
	{
		PumpCreature(pCard, 1, 0);
		GainCardKeyword(pCard, CardKeyword::Deathtouch);
	}
	return false;
}

//____________________________________________________________________________
//
CSnarlingGorehoundCard::CSnarlingGorehoundCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Snarling Gorehound"), CardType::Creature, CREATURE_TYPE(Dog), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever another creature you control with power 2 or less enters, surveil 1. (as Marketwatch Phantom)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSnarlingGorehoundCard::SetEntersContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSnarlingGorehoundCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CSnarlingGorehoundCard::SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return MkmIsAnotherSmallCreature(this, pCard);
}

bool CSnarlingGorehoundCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CUndercityEliminatorCard::CUndercityEliminatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Undercity Eliminator"), CardType::Creature, CREATURE_TYPE2(Gorgon, Assassin), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, you may sacrifice an artifact or creature. When you do, exile target creature an opponent
	// controls. (an optional trigger with the target; the permanent is sacrificed on resolution)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CUndercityEliminatorCard::BeforeExile, true, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetIncludePlayers(FALSE);
}

bool CUndercityEliminatorCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pFilter = CCardFilter::GetFilter(_T("artifacts or creatures"));
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = pFilter->CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return false;
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, pFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (pFilter->CountIncluded(pBattlefield->GetCardContainer()) >= nBefore)
		return false;

	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CUnscrupulousAgentCard::CUnscrupulousAgentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unscrupulous Agent"), CardType::Creature, CREATURE_TYPE2(Elf, Detective), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, target opponent exiles a card from their hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CUnscrupulousAgentCard::BeforeExile, false, Characteristic::Negative);
	MkmSetTargetOpponent(pTargeting);
}

bool CUnscrupulousAgentCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer && pPlayer->GetZoneById(ZoneId::Hand)->GetSize() > 0)
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Exile, MoveType::Others);
	return false;
}

//____________________________________________________________________________
//
CVeinRipperCard::CVeinRipperCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Vein Ripper"), CardType::Creature, CREATURE_TYPE2(Vampire, Assassin), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(5))
	, m_Ward(this)
{
	// Ward-Sacrifice a creature.
	m_Ward.SetSacrificeCost(1, CCardFilter::GetFilter(_T("creatures")));

	// Whenever a creature dies, target opponent loses 2 life and you gain 2 life.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVeinRipperCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CVeinRipperCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		LoseLife(this, pPlayer, 2);
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAgencyOutfitterCard::CAgencyOutfitterCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Agency Outfitter"), CardType::Creature, CREATURE_TYPE2(Sphinx, Detective), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(3))
{
	// When this creature enters, you may search your graveyard, hand and/or library for a card named Magnifying Glass and/or a
	// card named Thinking Cap and put them onto the battlefield. If you search your library this way, shuffle. (each one is
	// looked for in the graveyard, then the hand, then the library)
	AddEnterTrigger(this, &CAgencyOutfitterCard::BeforeSearch, true);
}

bool CAgencyOutfitterCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	LPCTSTR names[] = { _T("Magnifying Glass"), _T("Thinking Cap") };
	BOOL bLibrary = FALSE;
	for (int i = 0; i < 2; ++i)
	{
		if (MkmPutNamedOntoBattlefield(pController, ZoneId::Graveyard, names[i]))
			continue;
		if (MkmPutNamedOntoBattlefield(pController, ZoneId::Hand, names[i]))
			continue;
		bLibrary = TRUE;
		MkmPutNamedOntoBattlefield(pController, ZoneId::Library, names[i]);
	}
	if (bLibrary)
		pController->GetZoneById(ZoneId::Library)->Shuffle();
	return true;
}

//____________________________________________________________________________
//
CBenthicCriminologistsCard::CBenthicCriminologistsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Benthic Criminologists"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("4") BLUE_MANA_TEXT, Power(4), Life(5))
{
	// Whenever this creature enters or attacks, you may sacrifice an artifact. If you do, draw a card.
	AddEnterTrigger(this, &CBenthicCriminologistsCard::BeforeDraw, true);
	AddSelfAttackTrigger(this, &CBenthicCriminologistsCard::BeforeDraw, true);
}

bool CBenthicCriminologistsCard::BeforeDraw(CAbilityAction* pAction)
{
	if (MkmSacrificeArtifact(GetGame(), pAction->GetController()))
		DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBubbleSmugglerCard::CBubbleSmugglerCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Bubble Smuggler"), CardType::Creature, CREATURE_TYPE2(Octopus, Fish), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1), _T("5") BLUE_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Octopus);
	AddCreatureType(SingleCreatureType::Fish);

	// Disguise {5}{U}

	// As this creature is turned face up, put four +1/+1 counters on it. (a trigger when it's turned face up)
	MkmAddFaceUpTrigger(this, &CBubbleSmugglerCard::BeforeCounters);
}

bool CBubbleSmugglerCard::BeforeCounters(CAbilityAction* pAction)
{
	AddPlusCounter(this, 4);
	return true;
}

//____________________________________________________________________________
//
CColdCaseCrackerCard::CColdCaseCrackerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Cold Case Cracker"), CardType::Creature, CREATURE_TYPE2(Spirit, Detective), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature dies, investigate.
	AddDiesTrigger(this, &CColdCaseCrackerCard::BeforeInvestigate);
}

bool CColdCaseCrackerCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCrimestopperSpriteCard::CCrimestopperSpriteCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Crimestopper Sprite"), CardType::Creature, CREATURE_TYPE2(Faerie, Detective), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
	, m_bEvidence(FALSE)
	, m_bEnteredWithEvidence(FALSE)
{
	// As an additional cost to cast this spell, you may collect evidence 6. (as Vitu-Ghazi Inspector)
	CSpell* pMain = GetSpells().GetAt(0);
	pMain->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCrimestopperSpriteCard::BeforeMainResolution));

	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, pMain->GetAbilityType(), pMain->GetCost().GetManaCost().ToString(), TRUE));
	AddCollectEvidence(cpSpell.GetPointer(), 6);
	cpSpell->SetAbilityText(_T("Casts with collect evidence 6"));
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCrimestopperSpriteCard::BeforeEvidenceResolution));
	AddSpell(cpSpell.GetPointer());

	// When this creature enters, tap target creature. If evidence was collected, put a stun counter on it.
	AddEnterIfTargetTrigger(this, &CCrimestopperSpriteCard::SetEnterContext, &CCrimestopperSpriteCard::BeforeTap,
		Characteristic::Negative);
}

bool CCrimestopperSpriteCard::BeforeMainResolution(CAbilityAction* pAction)
{
	m_bEvidence = FALSE;
	return true;
}

bool CCrimestopperSpriteCard::BeforeEvidenceResolution(CAbilityAction* pAction)
{
	m_bEvidence = TRUE;
	return true;
}

bool CCrimestopperSpriteCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_bEnteredWithEvidence = (moveType == MoveType::Cast && m_bEvidence);
	return true;
}

bool CCrimestopperSpriteCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (!pCard)
		return false;
	CCardOrientationModifier(TRUE).ApplyTo(pCard);
	if (m_bEnteredWithEvidence)
		CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CExitSpecialistCard::CExitSpecialistCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Exit Specialist"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1), _T("1") BLUE_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Human);
	AddCreatureType(SingleCreatureType::Detective);

	// This creature can't be blocked by creatures with power 3 or greater. (only the creatures with power 2 or less can block
	// it, as Elusive Otter)
	m_BlockerFilter.AddComparer(new CreaturePowerComparer<std::less_equal<int>>(2));
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);

	// Disguise {1}{U}

	// When this creature is turned face up, return another target creature to its owner's hand.
	CTargeting* pTargeting = MkmAddFaceUpTargetTrigger(this, &CExitSpecialistCard::BeforeReturn, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
}

bool CExitSpecialistCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CForensicGadgeteerCard::CForensicGadgeteerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Forensic Gadgeteer"), CardType::Creature, CREATURE_TYPE3(Vedalken, Artificer, Detective), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Whenever you cast an artifact spell, investigate.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("artifact cards")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CForensicGadgeteerCard::BeforeInvestigate));
	AddAbility(cpAbility.GetPointer());

	// Activated abilities of artifacts you control cost {1} less to activate. This effect can't reduce the mana in that cost to
	// less than one mana.
	// Not implemented: the engine can't reduce the costs of activated abilities.
}

bool CForensicGadgeteerCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CForensicResearcherCard::CForensicResearcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Forensic Researcher"), CardType::Creature, CREATURE_TYPE2(Merfolk, Detective), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// {T}: Untap another target permanent you control.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
				new NegateCardComparer(new SpecificCardComparer(this)), FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CForensicResearcherCard::BeforeUntap));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}, Collect evidence 3: Tap target creature you don't control.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));
		cpAbility->AddTapCost();
		AddCollectEvidence(cpAbility.GetPointer(), 3);
		cpAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CForensicResearcherCard::BeforeTap));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CForensicResearcherCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetOrientation()->IsTapped())
		CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

bool CForensicResearcherCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CFurtiveCourierCard::CFurtiveCourierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Furtive Courier"), CardType::Creature, CREATURE_TYPE2(Merfolk, Advisor), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
	, m_nSacrificeTurn(-1)
{
	// This creature can't be blocked as long as you've sacrificed an artifact this turn. (the sacrifices are noted as Detective's
	// Satchel)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFurtiveCourierCard::SetSacrificeContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new MkmSacrificedThisTurnComparer(this, &m_nSacrificeTurn),
				Power(+0), Life(+0), CreatureKeyword::Unblockable));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever this creature attacks, draw a card, then discard a card.
	AddSelfAttackTrigger(this, &CFurtiveCourierCard::BeforeLoot);
}

bool CFurtiveCourierCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType == MoveType::Sacrifice && GetController() && pByPlayer == GetController())
		m_nSacrificeTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CFurtiveCourierCard::BeforeLoot(CAbilityAction* pAction)
{
	MkmLoot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHotshotInvestigatorsCard::CHotshotInvestigatorsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hotshot Investigators"), CardType::Creature, CREATURE_TYPE2(Vedalken, Detective), nID,
		_T("5") BLUE_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, return up to one other target creature to its owner's hand. If you controlled it, investigate.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CHotshotInvestigatorsCard::BeforeReturn, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetSubjectCount(0, 1);
	pTargeting->SetIncludePlayers(FALSE);
}

bool CHotshotInvestigatorsCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (!pCard)
		return false;
	BOOL bYours = (pCard->GetController() == pAction->GetController());
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (bYours)
		Investigate(GetGame(), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CJadedAnalystCard::CJadedAnalystCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jaded Analyst"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("1") BLUE_MANA_TEXT, Power(3), Life(2))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// Whenever you draw your second card each turn, this creature loses defender and gains vigilance until end of turn.
	AddDrawContextTrigger(this, &CJadedAnalystCard::SetDrawContext, &CJadedAnalystCard::BeforeVigilance);
}

bool CJadedAnalystCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CJadedAnalystCard::BeforeVigilance(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CCreatureKeywordModifier pModifier;
	pModifier.GetModifier().SetToRemove(CreatureKeyword::Defender);
	pModifier.GetModifier().SetOneTurnOnly(TRUE);
	pModifier.ApplyTo(this);
	PumpCreature(this, 0, 0, CreatureKeyword::Vigilance);
	return true;
}

//____________________________________________________________________________
//
CLivingConundrumCard::CLivingConundrumCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Living Conundrum"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("4") BLUE_MANA_TEXT, Power(2), Life(5))
{
	// Hexproof
	GetCardKeyword()->AddHexproof(FALSE);

	// If you would draw a card while your library has no cards in it, skip that draw instead.
	// Not implemented: the engine has no replacement effects on draws.

	// As long as there are no cards in your library, this creature has base power and toughness 10/10 and has flying and
	// vigilance. (+8/+5 over the printed 2/5)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new MkmEmptyLibraryComparer(this),
				Power(+8), Life(+5), CreatureKeyword::Flying));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new MkmEmptyLibraryComparer(this),
				Power(+0), Life(+0), CreatureKeyword::Vigilance));
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CMistwaySpyCard::CMistwaySpyCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Mistway Spy"), CardType::Creature, CREATURE_TYPE2(Merfolk, Detective), nID,
		BLUE_MANA_TEXT, Power(1), Life(1), _T("1") BLUE_MANA_TEXT)
	, m_nTurn(-1)
{
	AddCreatureType(SingleCreatureType::Merfolk);
	AddCreatureType(SingleCreatureType::Detective);

	// Flying
	AddCreatureKeyword(CreatureKeyword::Flying);

	// Disguise {1}{U}

	// When this creature is turned face up, until end of turn, whenever a creature you control deals combat damage to a
	// player, investigate. (the turn is noted; the damage trigger only works that turn)
	MkmAddFaceUpTrigger(this, &CMistwaySpyCard::BeforeFaceUp);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealtAny,
			CWhenDamageDealtAny::PlayerEventCallback, &CWhenDamageDealtAny::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMistwaySpyCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMistwaySpyCard::BeforeInvestigate));
	AddAbility(cpAbility.GetPointer());
}

bool CMistwaySpyCard::BeforeFaceUp(CAbilityAction* pAction)
{
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CMistwaySpyCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	return m_nTurn == GetGame()->GetGameTurnNumber() && pFromCard && pFromCard->GetCardType().IsCreature() &&
		GetController() && pFromCard->GetController() == GetController() && pToPlayer &&
		(damage.m_DamageType & DamageType::CombatDamage).Any() && damage.m_nLifeDelta < Life(0);
}

bool CMistwaySpyCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CProjektorInspectorCard::CProjektorInspectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Projektor Inspector"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// Whenever this creature or another Detective you control enters and whenever a Detective you control is turned face up,
	// you may draw a card. If you do, discard a card. (as Perimeter Enforcer)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Detective), false));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CProjektorInspectorCard::BeforeLoot));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetTriggerIndex(UNMORPH_TRIGGER_ID);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
		cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CProjektorInspectorCard::SetFaceUpContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CProjektorInspectorCard::BeforeLoot));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CProjektorInspectorCard::SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	return pCard && CreatureTypeComparer(CREATURE_TYPE(Detective), false)(pCard);
}

bool CProjektorInspectorCard::BeforeLoot(CAbilityAction* pAction)
{
	MkmLoot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSteamcoreScholarCard::CSteamcoreScholarCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Steamcore Scholar"), CardType::Creature, CREATURE_TYPE2(Weird, Detective), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSteamcoreScholarCard::OnSelected))
	, m_DiscardFilter(_T("an instant or sorcery card or a creature card with flying"),
		_T("instant and sorcery cards and creature cards with flying"),
		new OrCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false),
			new AndCardComparer(new CardTypeComparer(CardType::Creature, false),
				new CreatureKeywordComparer(CreatureKeyword::Flying, false))))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, draw two cards. Then discard two cards unless you discard an instant or sorcery card or a
	// creature card with flying.
	AddEnterTrigger(this, &CSteamcoreScholarCard::BeforeDraw);
}

bool CSteamcoreScholarCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	if (pHand->GetSize() == 0)
		return true;
	if (m_DiscardFilter.CountIncluded(pHand->GetCardContainer()) == 0)
	{
		ChooseAndMove(GetGame(), pController, ZoneId::Hand, 2, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
		return true;
	}

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Discard an instant or sorcery card or a creature card with flying");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Discard two cards");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CSteamcoreScholarCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Hand, 1, 1, &m_DiscardFilter, ZoneId::Graveyard, MoveType::Discard);
		else
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Hand, 2, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	}
}

//____________________________________________________________________________
//
CSurveillanceMonitorCard::CSurveillanceMonitorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Surveillance Monitor"), CardType::Creature, CREATURE_TYPE2(Vedalken, Detective), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, you may collect evidence 4. (the cards are chosen automatically, MkmCollectEvidenceAuto)
	AddEnterTrigger(this, &CSurveillanceMonitorCard::BeforeEvidence, true);

	// Whenever you collect evidence, create a 1/1 colorless Thopter artifact creature token with flying.
	// Partial: only the evidence collected by its enter trigger creates the token (the engine has no "collect evidence" event).
}

bool CSurveillanceMonitorCard::BeforeEvidence(CAbilityAction* pAction)
{
	if (MkmCollectEvidenceAuto(pAction->GetController(), 4))
		CTokenCreationModifier(GetGame(), _T("Thopter (D)"), 55053, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAgrusKosSpiritofJusticeCard::CAgrusKosSpiritofJusticeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Agrus Kos, Spirit of Justice"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Spirit, Detective), nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(4))
{
	// Double strike, vigilance
	GetCreatureKeyword()->AddDoubleStrike(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever Agrus Kos enters or attacks, choose up to one target creature. If it's suspected, exile it. Otherwise, suspect it.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CAgrusKosSpiritofJusticeCard::BeforeJustice, false, Characteristic::Negative);
	pTargeting->SetSubjectCount(0, 1);
	pTargeting->SetIncludePlayers(FALSE);

	pTargeting = AddSelfAttackTargetTrigger(this, &CAgrusKosSpiritofJusticeCard::BeforeJustice, Characteristic::Negative);
	pTargeting->SetSubjectCount(0, 1);
	pTargeting->SetIncludePlayers(FALSE);
}

bool CAgrusKosSpiritofJusticeCard::BeforeJustice(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (!pCard)
		return false;
	if (CSuspectSupport::IsSuspected(pCard))
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	else
		CSuspectSupport::Suspect(pCard);
	return false;
}

//____________________________________________________________________________
//
CAlquistProftMasterSleuthCard::CAlquistProftMasterSleuthCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Alquist Proft, Master Sleuth"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Detective), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
	, m_ClueFilter(_T("a Clue"), _T("Clues"), new CardTypeComparer(CardType::Clue, false))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When Alquist Proft enters, investigate.
	AddEnterTrigger(this, &CAlquistProftMasterSleuthCard::BeforeInvestigate);

	// {X}{W}{U}{U}, {T}, Sacrifice a Clue: You draw X cards and gain X life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, WHITE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT));
	cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_ClueFilter);
	cpAbility->SetAbilityText(_T("You draw X cards and gain X life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAlquistProftMasterSleuthCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CAlquistProftMasterSleuthCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

bool CAlquistProftMasterSleuthCard::BeforeDraw(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
	{
		DrawCards(GetGame(), pAction->GetController(), nX);
		GainLife(this, pAction->GetController(), nX);
	}
	return true;
}

//____________________________________________________________________________
//
CAureliatheLawAboveCard::CAureliatheLawAboveCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Aurelia, the Law Above"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Angel), nID,
		_T("3") RED_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Flying, vigilance, haste
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever a player attacks with three or more creatures, you draw a card. (any player: at the end of the attacker
	// declaration of every turn)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::DeclareAttackersStep2));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAureliatheLawAboveCard::SetThreeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAureliatheLawAboveCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a player attacks with five or more creatures, Aurelia deals 3 damage to each of your opponents and you gain 3 life.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::DeclareAttackersStep2));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAureliatheLawAboveCard::SetFiveContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAureliatheLawAboveCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAureliatheLawAboveCard::SetThreeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CGame* pGame = GetGame();
	return CountAttackingCreatures(pGame, pGame->GetActivePlayer()) >= 3;
}

bool CAureliatheLawAboveCard::SetFiveContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CGame* pGame = GetGame();
	return CountAttackingCreatures(pGame, pGame->GetActivePlayer()) >= 5;
}

bool CAureliatheLawAboveCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CAureliatheLawAboveCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 3);
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CCrowdControlWardenCard::CCrowdControlWardenCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Crowd-Control Warden"), CardType::Creature, CREATURE_TYPE2(Centaur, Soldier), nID,
		_T("3") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4), _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Centaur);
	AddCreatureType(SingleCreatureType::Soldier);

	// Disguise {3}{G/W}{G/W}
	MkmAddHybridDisguiseCosts(this, _T("3"), 2, GREEN_MANA_TEXT, WHITE_MANA_TEXT);

	// As this creature enters or is turned face up, put X +1/+1 counters on it, where X is the number of other creatures you
	// control. (as triggers; entering face down doesn't put them)
	AddEnterIfTrigger(this, &CCrowdControlWardenCard::SetFaceUpEnterContext, &CCrowdControlWardenCard::BeforeCounters);
	MkmAddFaceUpTrigger(this, &CCrowdControlWardenCard::BeforeCounters);
}

bool CCrowdControlWardenCard::SetFaceUpEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !CCloakSupport::IsFaceDown(this);
}

bool CCrowdControlWardenCard::BeforeCounters(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	int nCount = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i) != this)
			++nCount;
	if (nCount > 0)
		AddPlusCounter(this, nCount);
	return true;
}

//____________________________________________________________________________
//
CCuriousCadaverCard::CCuriousCadaverCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Curious Cadaver"), CardType::Creature, CREATURE_TYPE2(Zombie, Detective), nID,
		_T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(1))
{
	// When you sacrifice a Clue, return this card from your graveyard to your hand. (a trigger of the card in the graveyard)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Clue, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCuriousCadaverCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCuriousCadaverCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CCuriousCadaverCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetZoneId() == ZoneId::Graveyard && moveType == MoveType::Sacrifice && pByPlayer && pByPlayer == GetOwner();
}

bool CCuriousCadaverCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, GetOwner()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CDogWalkerCard::CDogWalkerCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Dog Walker"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(1), RED_MANA_TEXT RED_MANA_TEXT)
{
	// Vigilance
	AddCreatureType(SingleCreatureType::Human);
	AddCreatureType(SingleCreatureType::Citizen);
	AddCreatureKeyword(CreatureKeyword::Vigilance);

	// Disguise {R/W}{R/W}
	MkmAddHybridDisguiseCosts(this, _T(""), 2, RED_MANA_TEXT, WHITE_MANA_TEXT);

	// When this creature is turned face up, create two tapped 1/1 white Dog creature tokens.
	MkmAddFaceUpTrigger(this, &CDogWalkerCard::BeforeDogs);
}

bool CDogWalkerCard::BeforeDogs(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Dog (A)"), 55176, 2, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield && !tokens.GetAt(i)->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CEvidenceExaminerCard::CEvidenceExaminerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Evidence Examiner"), CardType::Creature, CREATURE_TYPE2(Merfolk, Detective), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
{
	// At the beginning of combat on your turn, you may collect evidence 4.
	// Whenever you collect evidence, investigate.
	// Partial: the engine has no "collect evidence" event; only the evidence collected by this trigger investigates (the cards
	// are chosen automatically).
	AddStepTrigger<CEvidenceExaminerCard>(this, NodeId::BeginningOfCombatStep, true, NULL, &CEvidenceExaminerCard::BeforeEvidence);
}

bool CEvidenceExaminerCard::BeforeEvidence(CAbilityAction* pAction)
{
	if (MkmCollectEvidenceAuto(pAction->GetController(), 4))
		Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CEzrimAgencyChiefCard::CEzrimAgencyChiefCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Ezrim, Agency Chief"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Archon, Detective), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(5))
{
	// When Ezrim enters, investigate twice.
	AddEnterTrigger(this, &CEzrimAgencyChiefCard::BeforeInvestigate);

	// {1}, Sacrifice an artifact: Ezrim gains your choice of vigilance, lifelink, or hexproof until end of turn. (one ability
	// for each choice)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("artifacts")));
		cpAbility->SetAbilityText(_T("Ezrim gains vigilance until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEzrimAgencyChiefCard::BeforeVigilance));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("artifacts")));
		cpAbility->SetAbilityText(_T("Ezrim gains lifelink until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEzrimAgencyChiefCard::BeforeLifelink));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("artifacts")));
		cpAbility->SetAbilityText(_T("Ezrim gains hexproof until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEzrimAgencyChiefCard::BeforeHexproof));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CEzrimAgencyChiefCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController(), 2);
	return true;
}

bool CEzrimAgencyChiefCard::BeforeVigilance(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::Vigilance);
	return true;
}

bool CEzrimAgencyChiefCard::BeforeLifelink(CAbilityAction* pAction)
{
	GainCardKeyword(this, CardKeyword::Lifelink);
	return true;
}

bool CEzrimAgencyChiefCard::BeforeHexproof(CAbilityAction* pAction)
{
	GainCardKeyword(this, CardKeyword::Hexproof);
	return true;
}

//____________________________________________________________________________
//
CFaerieSnoopCard::CFaerieSnoopCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Faerie Snoop"), CardType::Creature, CREATURE_TYPE2(Faerie, Detective), nID,
		_T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(4), _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT)
{
	// Flying
	AddCreatureType(SingleCreatureType::Faerie);
	AddCreatureType(SingleCreatureType::Detective);
	AddCreatureKeyword(CreatureKeyword::Flying);

	// Disguise {1}{U/B}{U/B}
	MkmAddHybridDisguiseCosts(this, _T("1"), 2, BLUE_MANA_TEXT, BLACK_MANA_TEXT);

	// When this creature is turned face up, look at the top two cards of your library. Put one into your hand and the other
	// into your graveyard.
	MkmAddFaceUpTrigger(this, &CFaerieSnoopCard::BeforeLook);
}

bool CFaerieSnoopCard::BeforeLook(CAbilityAction* pAction)
{
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 2,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(1), MaximumValue(1), // one card
		CZoneModifier::RoleType::PrimaryPlayer, // select by
		CZoneModifier::RoleType::PrimaryPlayer, // reveal to
		CCardFilter::GetFilter(_T("cards")), // what cards
		ZoneId::Hand, // if selected, move cards to
		CZoneModifier::RoleType::PrimaryPlayer, // to this player's hand
		CardPlacement::Top, // placement
		MoveType::Others, // move type
		CZoneModifier::RoleType::PrimaryPlayer); // order selected cards by this player

	// Put the other into your graveyard
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGadgetTechnicianCard::CGadgetTechnicianCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Gadget Technician"), CardType::Creature, CREATURE_TYPE2(Goblin, Artificer), nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT, Power(3), Life(2), BLUE_MANA_TEXT BLUE_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Goblin);
	AddCreatureType(SingleCreatureType::Artificer);

	// When this creature enters or is turned face up, create a 1/1 colorless Thopter artifact creature token with flying.
	AddEnterIfTrigger(this, &CGadgetTechnicianCard::SetFaceUpEnterContext, &CGadgetTechnicianCard::BeforeThopter);
	MkmAddFaceUpTrigger(this, &CGadgetTechnicianCard::BeforeThopter);

	// Disguise {U/R}{U/R}
	MkmAddHybridDisguiseCosts(this, _T(""), 2, BLUE_MANA_TEXT, RED_MANA_TEXT);
}

bool CGadgetTechnicianCard::SetFaceUpEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !CCloakSupport::IsFaceDown(this);
}

bool CGadgetTechnicianCard::BeforeThopter(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), THOPTER_D_TOKEN_NAME, THOPTER_D_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGleamingGeardrakeCard::CGleamingGeardrakeCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Gleaming Geardrake"), CardType::_ArtifactCreature, CREATURE_TYPE(Drake), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, investigate.
	AddEnterTrigger(this, &CGleamingGeardrakeCard::BeforeInvestigate);

	// Whenever you sacrifice an artifact, put a +1/+1 counter on this creature. (as Crime Novelist)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGleamingGeardrakeCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGleamingGeardrakeCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CGleamingGeardrakeCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

bool CGleamingGeardrakeCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Sacrifice && GetController() && pByPlayer == GetController();
}

bool CGleamingGeardrakeCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CGraniteWitnessCard::CGraniteWitnessCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Granite Witness"), CardType::_ArtifactCreature, CREATURE_TYPE2(Gargoyle, Detective), nID,
		_T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(2), WHITE_MANA_TEXT WHITE_MANA_TEXT)
{
	// Flying, vigilance
	AddCreatureType(SingleCreatureType::Gargoyle);
	AddCreatureType(SingleCreatureType::Detective);
	AddCreatureKeyword(CreatureKeyword::Flying);
	AddCreatureKeyword(CreatureKeyword::Vigilance);

	// Disguise {W/U}{W/U}
	MkmAddHybridDisguiseCosts(this, _T(""), 2, WHITE_MANA_TEXT, BLUE_MANA_TEXT);

	// When this creature is turned face up, you may tap or untap target creature. (it taps an untapped creature and untaps a
	// tapped one)
	CTargeting* pTargeting = MkmAddFaceUpTargetTrigger(this, &CGraniteWitnessCard::BeforeTap, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetSubjectCount(0, 1);
}

bool CGraniteWitnessCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CCardOrientationModifier(pCard->GetOrientation()->IsTapped() ? FALSE : TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CIzoniCenteroftheWebCard::CIzoniCenteroftheWebCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Izoni, Center of the Web"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Elf, Detective), nID,
		_T("4") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(4))
	, m_TokenFilter(_T("a token"), _T("tokens"), new CardTypeComparer(CardType::Token, false))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever Izoni enters or attacks, you may collect evidence 4. If you do, create two 2/1 black and green Spider creature
	// tokens with reach and menace. (the evidence is chosen automatically)
	AddEnterTrigger(this, &CIzoniCenteroftheWebCard::BeforeSpiders, true);
	AddSelfAttackTrigger(this, &CIzoniCenteroftheWebCard::BeforeSpiders, true);

	// Sacrifice four tokens: Surveil 2, then draw two cards. You gain 2 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddSacrificeCardCost(4, &m_TokenFilter);
	cpAbility->SetAbilityText(_T("Surveil 2, then draw two cards. You gain 2 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIzoniCenteroftheWebCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CIzoniCenteroftheWebCard::BeforeSpiders(CAbilityAction* pAction)
{
	if (MkmCollectEvidenceAuto(pAction->GetController(), 4))
		CTokenCreationModifier(GetGame(), _T("Spider (G)"), 55302, 2).ApplyTo(pAction->GetController());
	return true;
}

bool CIzoniCenteroftheWebCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 2);
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CKellanInquisitiveProdigyCard::CKellanInquisitiveProdigyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kellan, Inquisitive Prodigy"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Human, Faerie, Detective), nID,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(4))
	, m_Adventure(this)
{
	// Flying, vigilance
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever Kellan attacks, destroy up to one target artifact. If you controlled that permanent, draw a card.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CKellanInquisitiveProdigyCard::BeforeDestroy, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	pTargeting->SetSubjectCount(0, 1);
	pTargeting->SetIncludePlayers(FALSE);

	// Tail the Suspect {G}{U}, Sorcery - Adventure: Investigate. You may play an additional land this turn.
	counted_ptr<CGenericSpell> cpTail(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, GREEN_MANA_TEXT BLUE_MANA_TEXT));
	cpTail->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKellanInquisitiveProdigyCard::BeforeTail));
	m_Adventure.SetAdventureSpell(cpTail.GetPointer(), _T("Tail the Suspect"));
	AddSpell(cpTail.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT);
}

bool CKellanInquisitiveProdigyCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	BOOL bYours = (pCard->GetController() == pAction->GetController());
	DestroyPermanent(pCard, pAction->GetController());
	if (bYours)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

bool CKellanInquisitiveProdigyCard::BeforeTail(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	PlayExtraLandsThisTurn(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKraulWhipcrackerCard::CKraulWhipcrackerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kraul Whipcracker"), CardType::Creature, CREATURE_TYPE2(Insect, Assassin), nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(2))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, destroy target token an opponent controls.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CKraulWhipcrackerCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Token, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetIncludePlayers(FALSE);
}

bool CKraulWhipcrackerCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CMeddlingYouthsCard::CMeddlingYouthsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Meddling Youths"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("3") RED_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(5))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever you attack with three or more creatures, investigate.
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CMeddlingYouthsCard::SetAttackContext,
		&CMeddlingYouthsCard::BeforeInvestigate);
}

bool CMeddlingYouthsCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return MkmAttackedWithAtLeast(const_cast<CMeddlingYouthsCard*>(this), 3);
}

bool CMeddlingYouthsCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMelekReforgedResearcherCard::CMelekReforgedResearcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Melek, Reforged Researcher"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Weird, Detective), nID,
		_T("3") BLUE_MANA_TEXT RED_MANA_TEXT, Power(0), Life(0))
{
	// Melek's power and toughness are each equal to twice the number of instant and sorcery cards in your graveyard.
	// (as Grim Strider)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
			ZoneId::Graveyard,
			new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)));

	cpAbility->SetPowerMultiplier(Power(2));
	cpAbility->SetToughnessMultiplier(Life(2));
	AddAbility(cpAbility.GetPointer());

	// The first instant or sorcery spell you cast each turn costs {3} less to cast.
	// Not implemented: the engine can't reduce the cost of only the first spell of a turn.
}

//____________________________________________________________________________
//
CNivMizzetGuildpactCard::CNivMizzetGuildpactCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Niv-Mizzet, Guildpact"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Dragon, Avatar), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
	, m_HexproofFrom(this, new CardMulticoloredComparer)
{
	// Hexproof from multicolored (m_HexproofFrom)

	// Whenever Niv-Mizzet deals combat damage to a player, it deals X damage to any target, target player draws X cards, and you
	// gain X life, where X is the number of different color pairs among permanents you control that are exactly two colors.
	// Partial: you draw the X cards (there is no second target).
	CTargeting* pTargeting = AddCombatDamagePlayerTargetTrigger(this, &CNivMizzetGuildpactCard::BeforeGuildpact, Characteristic::Negative);
	SetAnyTarget(pTargeting);
}

bool CNivMizzetGuildpactCard::BeforeGuildpact(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = MkmCountColorPairs(pController);
	if (nX <= 0)
		return false;
	DealDamageToAnyTarget(this, pAction, nX);
	DrawCards(GetGame(), pController, nX);
	GainLife(this, pController, nX);
	return false;
}

//____________________________________________________________________________
//
CPrivateEyeCard::CPrivateEyeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Private Eye"), CardType::Creature, CREATURE_TYPE2(Homunculus, Detective), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// Other Detectives you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Detective), false),
					new NegateCardComparer(new SpecificCardComparer(this))),
				Power(+1), Life(+1), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you draw your second card each turn, target Detective can't be blocked this turn.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Detective), false));
		cpAbility->GetTargeting().SetIncludePlayers(FALSE);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPrivateEyeCard::SetDrawContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPrivateEyeCard::BeforeUnblockable));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CPrivateEyeCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CPrivateEyeCard::BeforeUnblockable(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Unblockable);
	return false;
}

//____________________________________________________________________________
//
CRakdosPatronofChaosCard::CRakdosPatronofChaosCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Rakdos, Patron of Chaos"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Demon), nID,
		_T("4") BLACK_MANA_TEXT RED_MANA_TEXT, Power(6), Life(6))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRakdosPatronofChaosCard::OnSelected))
	, m_SacrificeFilter(_T("a nonland, nontoken permanent"), _T("nonland, nontoken permanents"),
		new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
			new NegateCardComparer(new CardTypeComparer(CardType::Token, false))))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// At the beginning of your end step, target opponent may sacrifice two nonland, nontoken permanents of their choice. If they
	// don't, you draw two cards.
	CTargeting* pTargeting = AddStepTargetTrigger<CRakdosPatronofChaosCard>(this, NodeId::EndStep, NULL, &CRakdosPatronofChaosCard::BeforeChaos,
		Characteristic::Negative);
	MkmSetTargetOpponent(pTargeting);
}

bool CRakdosPatronofChaosCard::BeforeChaos(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	// (an opponent with fewer than two such permanents can't sacrifice them)
	if (m_SacrificeFilter.CountIncluded(pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) < 2)
	{
		DrawCards(GetGame(), pController, 2);
		return false;
	}

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("Sacrifice two nonland, nontoken permanents"));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText.Format(_T("Don't sacrifice them: %s draws two cards"), (LPCTSTR)pController->GetPlayerName());
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pOpponent, (DWORD)pController);
	return false;
}

void CRakdosPatronofChaosCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pController = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if ((int)it->dwContext == 1)
				ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Battlefield, 2, 2, &m_SacrificeFilter, ZoneId::Graveyard,
					MoveType::Sacrifice);
			else if (pController)
				DrawCards(GetGame(), pController, 2);
		}
}

//____________________________________________________________________________
//
CRakishScoundrelCard::CRakishScoundrelCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Rakish Scoundrel"), CardType::Creature, CREATURE_TYPE2(Elf, Rogue), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3), _T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT)
{
	// Deathtouch
	AddCreatureType(SingleCreatureType::Elf);
	AddCreatureType(SingleCreatureType::Rogue);
	AddCardKeyword(CardKeyword::Deathtouch);

	// When this creature enters or is turned face up, target creature gains indestructible until end of turn.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CRakishScoundrelCard::SetFaceUpEnterContext,
		&CRakishScoundrelCard::BeforeIndestructible, Characteristic::Positive);
	pTargeting->SetIncludePlayers(FALSE);

	pTargeting = MkmAddFaceUpTargetTrigger(this, &CRakishScoundrelCard::BeforeIndestructible, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);

	// Disguise {4}{B/G}{B/G}
	MkmAddHybridDisguiseCosts(this, _T("4"), 2, BLACK_MANA_TEXT, GREEN_MANA_TEXT);
}

bool CRakishScoundrelCard::SetFaceUpEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !CCloakSupport::IsFaceDown(this);
}

bool CRakishScoundrelCard::BeforeIndestructible(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		GainCardKeyword(pCard, CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CRiftburstHellionCard::CRiftburstHellionCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Riftburst Hellion"), CardType::Creature, CREATURE_TYPE(Hellion), nID,
		_T("5") RED_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(7), _T("4") RED_MANA_TEXT RED_MANA_TEXT)
{
	// Reach
	AddCreatureType(SingleCreatureType::Hellion);
	AddCreatureKeyword(CreatureKeyword::Reach);

	// Disguise {4}{R/G}{R/G}
	MkmAddHybridDisguiseCosts(this, _T("4"), 2, RED_MANA_TEXT, GREEN_MANA_TEXT);
}

//____________________________________________________________________________
//
CRuneBrandJugglerCard::CRuneBrandJugglerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rune-Brand Juggler"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
	, m_SuspectedFilter(_T("a suspected creature"), _T("suspected creatures"),
		new AndCardComparer(new AnyCreatureComparer, new MkmSuspectedComparer))
{
	// When this creature enters, suspect up to one target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRuneBrandJugglerCard::BeforeSuspect, false, Characteristic::Positive);
	pTargeting->SetSubjectCount(0, 1);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetIncludePlayers(FALSE);

	// {3}{B}{R}, Sacrifice a suspected creature: Target creature gets -5/-5 until end of turn.
	counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
			_T("3") BLACK_MANA_TEXT RED_MANA_TEXT,
			Power(-5), Life(-5),
			CreatureKeyword::Null, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SuspectedFilter);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddAbility(cpAbility.GetPointer());
}

bool CRuneBrandJugglerCard::BeforeSuspect(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CSuspectSupport::Suspect(pCard);
	return false;
}

//____________________________________________________________________________
//
CSanguineSaviorCard::CSanguineSaviorCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Sanguine Savior"), CardType::Creature, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(1), WHITE_MANA_TEXT WHITE_MANA_TEXT)
{
	// Flying, lifelink
	AddCreatureType(SingleCreatureType::Vampire);
	AddCreatureType(SingleCreatureType::Cleric);
	AddCreatureKeyword(CreatureKeyword::Flying);
	AddCardKeyword(CardKeyword::Lifelink);

	// Disguise {W/B}{W/B}
	MkmAddHybridDisguiseCosts(this, _T(""), 2, WHITE_MANA_TEXT, BLACK_MANA_TEXT);

	// When this creature is turned face up, another target creature you control gains lifelink until end of turn.
	CTargeting* pTargeting = MkmAddFaceUpTargetTrigger(this, &CSanguineSaviorCard::BeforeLifelink, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CSanguineSaviorCard::BeforeLifelink(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		GainCardKeyword(pCard, CardKeyword::Lifelink);
	return false;
}

//____________________________________________________________________________
//
CShadyInformantCard::CShadyInformantCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Shady Informant"), CardType::Creature, CREATURE_TYPE2(Ogre, Rogue), nID,
		_T("3") BLACK_MANA_TEXT RED_MANA_TEXT, Power(4), Life(2), _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Ogre);
	AddCreatureType(SingleCreatureType::Rogue);

	// When this creature dies, it deals 2 damage to any target.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CShadyInformantCard::BeforeDamage, Characteristic::Negative);
	SetAnyTarget(pTargeting);

	// Disguise {2}{B/R}{B/R}
	MkmAddHybridDisguiseCosts(this, _T("2"), 2, BLACK_MANA_TEXT, RED_MANA_TEXT);
}

bool CShadyInformantCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	return false;
}

//____________________________________________________________________________
//
CSumalaSentryCard::CSumalaSentryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sumala Sentry"), CardType::Creature, CREATURE_TYPE2(Elf, Archer), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(1), Life(3))
	, m_pFaceUp(NULL)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever a face-down permanent you control is turned face up, put a +1/+1 counter on it and a +1/+1 counter on this
	// creature. (as Perimeter Enforcer; the permanent is remembered by the context)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(UNMORPH_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSumalaSentryCard::SetFaceUpContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSumalaSentryCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CSumalaSentryCard::SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	if (!pCard)
		return false;
	m_pFaceUp = pCard;
	return true;
}

bool CSumalaSentryCard::BeforeCounters(CAbilityAction* pAction)
{
	if (m_pFaceUp && m_pFaceUp->GetZoneId() == ZoneId::Battlefield && m_pFaceUp->GetCardType().IsCreature())
		AddPlusCounter(m_pFaceUp, 1);
	m_pFaceUp = NULL;
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CTeysaOpulentOligarchCard::CTeysaOpulentOligarchCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Teysa, Opulent Oligarch"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Advisor), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(3))
	, m_nLastTurn(-1)
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// At the beginning of your end step, investigate for each opponent who lost life this turn.
	AddStepTrigger<CTeysaOpulentOligarchCard>(this, NodeId::EndStep, false, NULL, &CTeysaOpulentOligarchCard::BeforeInvestigate);

	// Whenever a Clue you control is put into a graveyard from the battlefield, create a 1/1 white and black Spirit creature
	// token with flying. This ability triggers only once each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Clue, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTeysaOpulentOligarchCard::SetClueContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTeysaOpulentOligarchCard::BeforeSpirit));
	AddAbility(cpAbility.GetPointer());
}

bool CTeysaOpulentOligarchCard::BeforeInvestigate(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pController && pPlayer->GetLifeLossTakenThisTurn() > Life(0))
			++nCount;
	}
	if (nCount > 0)
		Investigate(GetGame(), pController, nCount);
	return true;
}

bool CTeysaOpulentOligarchCard::SetClueContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nLastTurn == nTurn)
		return false;
	m_nLastTurn = nTurn;
	return true;
}

bool CTeysaOpulentOligarchCard::BeforeSpirit(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), SPIRIT_C_TOKEN_NAME, SPIRIT_C_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTinStreetGossipCard::CTinStreetGossipCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tin Street Gossip"), CardType::Creature, CREATURE_TYPE2(Lizard, Advisor), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {T}: Add {R}{G}. Spend this mana only to cast face-down spells or to turn creatures face up.
	// Partial: the mana has no restriction (the engine can't restrict how mana is spent).
	AddTapManaAbility(this, RED_MANA_TEXT GREEN_MANA_TEXT);
}

//____________________________________________________________________________
//
CTolsimirMidnightsLightCard::CTolsimirMidnightsLightCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tolsimir, Midnight's Light"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Elf, Scout), nID,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(2))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When Tolsimir enters, create Voja Fenstalker, a legendary 5/5 green and white Wolf creature token with trample.
	AddEnterTrigger(this, &CTolsimirMidnightsLightCard::BeforeVoja);

	// Whenever a Wolf you control attacks, if Tolsimir attacked this combat, target creature an opponent controls blocks that
	// Wolf this combat if able.
	// Not implemented: the engine has no "must block".
}

bool CTolsimirMidnightsLightCard::BeforeVoja(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Voja Fenstalker"), 55303, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTomikWielderofLawCard::CTomikWielderofLawCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Tomik, Wielder of Law"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Advisor), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(4))
{
	// Affinity for planeswalkers (the cost has only {1} generic: a second spell for {W}{B}, castable with a planeswalker)
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(),
			WHITE_MANA_TEXT BLACK_MANA_TEXT, TRUE));
		cpSpell->SetMainSpell(FALSE);
		AddPlayableIf(this, cpSpell.GetPointer(), &CTomikWielderofLawCard::ControlsPlaneswalkerForAffinity);
		AddSpell(cpSpell.GetPointer());
	}

	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever an opponent attacks with creatures, if two or more of those creatures are attacking you and/or planeswalkers you
	// control, that opponent loses 3 life and you draw a card. (two players: every attacker attacks you or your planeswalkers)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::DeclareAttackersStep2));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTomikWielderofLawCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTomikWielderofLawCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

BOOL CTomikWielderofLawCard::ControlsPlaneswalkerForAffinity(BOOL bIncludeTricks)
{
	CCardFilter filter(_T("a planeswalker"), _T("planeswalkers"), new CardTypeComparer(CardType::Planeswalker, false));
	return filter.CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0;
}

bool CTomikWielderofLawCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CGame* pGame = GetGame();
	CPlayer* pActive = pGame->GetActivePlayer();
	return GetController() && pActive != GetController() && CountAttackingCreatures(pGame, pActive) >= 2;
}

bool CTomikWielderofLawCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pActive = GetGame()->GetActivePlayer();
	if (pActive != pAction->GetController())
		LoseLife(this, pActive, 3);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTrostaniThreeWhispersCard::CTrostaniThreeWhispersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Trostani, Three Whispers"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Dryad), nID,
		GREEN_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
{
	// ({G}{G/W}{W}: the other combination of the hybrid symbol)
	AddHybridPermanentSpells(this, GREEN_MANA_TEXT WHITE_MANA_TEXT, 1, GREEN_MANA_TEXT, WHITE_MANA_TEXT);

	// {1}{G}: Target creature gains deathtouch until end of turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTrostaniThreeWhispersCard::BeforeDeathtouch));
		AddAbility(cpAbility.GetPointer());
	}

	// {G/W}: Target creature gains vigilance until end of turn. (one ability for each color)
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
				i == 0 ? GREEN_MANA_TEXT : WHITE_MANA_TEXT,
				Power(+0), Life(+0),
				CreatureKeyword::Vigilance, CreatureKeyword::Null,
				TRUE, PreventableType::NotPreventable));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{W}: Target creature gains double strike until end of turn.
	{
		counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
				_T("2") WHITE_MANA_TEXT,
				Power(+0), Life(+0),
				CreatureKeyword::DoubleStrike, CreatureKeyword::Null,
				TRUE, PreventableType::NotPreventable));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTrostaniThreeWhispersCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		GainCardKeyword(pCard, CardKeyword::Deathtouch);
	return false;
}

//____________________________________________________________________________
//
CUndercoverCrocodelfCard::CUndercoverCrocodelfCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Undercover Crocodelf"), CardType::Creature, CREATURE_TYPE3(Elf, Crocodile, Detective), nID,
		_T("4") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(5), _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT)
{
	AddCreatureType(SingleCreatureType::Elf);
	AddCreatureType(SingleCreatureType::Crocodile);
	AddCreatureType(SingleCreatureType::Detective);

	// Whenever this creature deals combat damage to a player, investigate.
	AddCombatDamagePlayerTrigger(this, &CUndercoverCrocodelfCard::BeforeInvestigate);

	// Disguise {3}{G/U}{G/U}
	MkmAddHybridDisguiseCosts(this, _T("3"), 2, GREEN_MANA_TEXT, BLUE_MANA_TEXT);
}

bool CUndercoverCrocodelfCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CVannifarEvolvedEnigmaCard::CVannifarEvolvedEnigmaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vannifar, Evolved Enigma"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Elf, Ooze, Wizard), nID,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CVannifarEvolvedEnigmaCard::OnSelected))
{
	// At the beginning of combat on your turn, choose one -
	// * Cloak a card from your hand.
	// * Put a +1/+1 counter on each colorless creature you control.
	AddStepTrigger<CVannifarEvolvedEnigmaCard>(this, NodeId::BeginningOfCombatStep, false, NULL, &CVannifarEvolvedEnigmaCard::BeforeChoose);
}

bool CVannifarEvolvedEnigmaCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<SelectionEntry> entries;
	if (pController->GetZoneById(ZoneId::Hand)->GetSize() > 0)
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("Cloak a card from your hand"));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText.Format(_T("Put a +1/+1 counter on each colorless creature you control"));
		entries.push_back(entry);
	}
	// (dwContext1 = 0: the choice of the mode)
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController, 0);
	return true;
}

void CVannifarEvolvedEnigmaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext1 == 1)
		{
			// (the card of the hand to cloak)
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Hand)
				CCloakSupport::Cloak(pCard, pSelectionPlayer);
			return;
		}

		if ((int)it->dwContext == 1)
		{
			CZone* pHand = pSelectionPlayer->GetZoneById(ZoneId::Hand);
			std::vector<SelectionEntry> entries;
			for (int i = 0; i < pHand->GetSize(); ++i)
			{
				CCard* pCard = pHand->GetAt(i);
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(_T("Cloak %s"), pCard->GetCardName(TRUE));
				entries.push_back(entry);
			}
			if (!entries.empty())
				m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pSelectionPlayer, 1);
		}
		else
		{
			CCountedCardContainer creatures;
			GetCreatures(GetGame(), pSelectionPlayer, TRUE, creatures);
			for (int i = 0; i < creatures.GetSize(); ++i)
				if (MkmColorMask(creatures.GetAt(i)) == 0)
					AddPlusCounter(creatures.GetAt(i), 1);
		}
		return;
	}
}

//____________________________________________________________________________
//
CVojaJawsoftheConclaveCard::CVojaJawsoftheConclaveCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voja, Jaws of the Conclave"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Wolf), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(5), Life(5))
	, m_Ward(this)
{
	// Vigilance, trample, ward {3}
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
	m_Ward.SetManaCost(_T("3"));

	// Whenever Voja attacks, put X +1/+1 counters on each creature you control, where X is the number of Elves you control.
	// Draw a card for each Wolf you control.
	AddSelfAttackTrigger(this, &CVojaJawsoftheConclaveCard::BeforeAttack);
}

bool CVojaJawsoftheConclaveCard::BeforeAttack(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nElves = CountType(pController, CREATURE_TYPE(Elf));
	if (nElves > 0)
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pController, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			AddPlusCounter(creatures.GetAt(i), nElves);
	}
	int nWolves = CountType(pController, CREATURE_TYPE(Wolf));
	if (nWolves > 0)
		DrawCards(GetGame(), pController, nWolves);
	return true;
}

//____________________________________________________________________________
//
CWispdrinkerVampireCard::CWispdrinkerVampireCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Wispdrinker Vampire"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(4))
{
	// Whenever another creature you control with power 2 or less enters, each opponent loses 1 life and you gain 1 life. (as
	// Marketwatch Phantom)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWispdrinkerVampireCard::SetEntersContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWispdrinkerVampireCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());

	// {5}{W}{B}: Creatures you control with power 2 or less gain deathtouch and lifelink until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpKeywords(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5") WHITE_MANA_TEXT BLACK_MANA_TEXT));
	cpKeywords->SetAbilityText(_T("Creatures you control with power 2 or less gain deathtouch and lifelink until end of turn. Activates"));
	cpKeywords->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWispdrinkerVampireCard::BeforeKeywords));
	AddAbility(cpKeywords.GetPointer());
}

bool CWispdrinkerVampireCard::SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return MkmIsAnotherSmallCreature(this, pCard);
}

bool CWispdrinkerVampireCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

bool CWispdrinkerVampireCard::BeforeKeywords(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		if (CreaturePowerComparer<std::less_equal<int>>(2)(pCard))
		{
			GainCardKeyword(pCard, CardKeyword::Deathtouch);
			GainCardKeyword(pCard, CardKeyword::Lifelink);
		}
	}
	return true;
}

//____________________________________________________________________________
//
CYarusRoaroftheOldGodsCard::CYarusRoaroftheOldGodsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yarus, Roar of the Old Gods"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Centaur, Druid), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
	, m_nLastTurn(-1)
{
	// Other creatures you control have haste.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))),
				Power(+0), Life(+0), CreatureKeyword::Haste));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever one or more face-down creatures you control deal combat damage to a player, draw a card. (once each turn)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealtAny,
				CWhenDamageDealtAny::PlayerEventCallback, &CWhenDamageDealtAny::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CYarusRoaroftheOldGodsCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CYarusRoaroftheOldGodsCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a face-down creature you control dies, return it to the battlefield face down under its owner's control if it's a
	// permanent card, then turn it face up.
	// Not implemented: the engine can't return a card to the battlefield face down.
}

bool CYarusRoaroftheOldGodsCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (!pFromCard || !GetController() || pFromCard->GetController() != GetController() || !CCloakSupport::IsFaceDown(pFromCard))
		return false;
	if (!(damage.m_DamageType & DamageType::CombatDamage).Any())
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nLastTurn == nTurn)
		return false;
	m_nLastTurn = nTurn;
	return true;
}

bool CYarusRoaroftheOldGodsCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGravestoneStriderCard::CGravestoneStriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gravestone Strider"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("2"), Power(1), Life(3))
	, m_ThisCardFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	// {1}: Add one mana of any color. Activate only once each turn.
	// Partial: one mana ability for each color, each of them once each turn.
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < _countof(colors); ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T("1"), AbilityType::Activated, colors[i]));
		cpAbility->SetMaxTurnUsageCount(1);
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, Exile this card from your graveyard: Exile target card from a graveyard. (as Honored Heirloom and Scavenge)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new TrueCardComparer, FALSE));
	cpAbility->SetGraveyardOnly();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_ThisCardFilter);
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGravestoneStriderCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CGravestoneStriderCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CLumberingLaundryCard::CLumberingLaundryCard(CGame* pGame, UINT nID)
	: CDisguiseCreatureCard(pGame, _T("Lumbering Laundry"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("5"), Power(4), Life(5), _T("5"))
{
	AddCreatureType(SingleCreatureType::Golem);

	// {2}: Until end of turn, you may look at face-down creatures you don't control any time.
	// Not implemented: the engine can't show the face-down creatures of another player.

	// Disguise {5}
}

//____________________________________________________________________________
//
CMagneticSnufflerCard::CMagneticSnufflerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Magnetic Snuffler"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("5"), Power(4), Life(4))
{
	// When this creature enters, return target Equipment card from your graveyard to the battlefield attached to this creature.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMagneticSnufflerCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Equipment, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetIncludePlayers(FALSE);

	// Whenever you sacrifice an artifact, put a +1/+1 counter on this creature. (as Crime Novelist)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMagneticSnufflerCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMagneticSnufflerCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CMagneticSnufflerCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		AttachEquipment(pCard, this);
	return false;
}

bool CMagneticSnufflerCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Sacrifice && GetController() && pByPlayer == GetController();
}

bool CMagneticSnufflerCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CSanitationAutomatonCard::CSanitationAutomatonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sanitation Automaton"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("2"), Power(2), Life(1))
{
	// When this creature enters, surveil 1.
	AddEnterTrigger(this, &CSanitationAutomatonCard::BeforeSurveil);
}

bool CSanitationAutomatonCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
