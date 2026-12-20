#include "stdafx.h"
#include "CardDuskmourn.h"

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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CAbandonedCampgroundCard);
		DEFINE_CARD(CBleedingWoodsCard);
		DEFINE_CARD(CEtchedCornfieldCard);
		DEFINE_CARD(CLakesideShackCard);
		DEFINE_CARD(CMurkySewerCard);
		DEFINE_CARD(CNeglectedManorCard);
		DEFINE_CARD(CPeculiarLighthouseCard);
		DEFINE_CARD(CRaucousCarnivalCard);
		DEFINE_CARD(CRazortrapGorgeCard);
		DEFINE_CARD(CStrangledCemeteryCard);
		DEFINE_CARD(CBlazemireVergeCard);
		DEFINE_CARD(CFloodfarmVergeCard);
		DEFINE_CARD(CGloomlakeVergeCard);
		DEFINE_CARD(CHushwoodVergeCard);
		DEFINE_CARD(CThornspireVergeCard);
		DEFINE_CARD(CValgavothsLairCard);
		DEFINE_CARD(CKaitoBaneofNightmaresCard);
		DEFINE_CARD(CBottomlessPoolLockerRoomCard);
		DEFINE_CARD(CCentralElevatorPromisingStairsCard);
		DEFINE_CARD(CDefiledCryptCadaverLabCard);
		DEFINE_CARD(CDerelictAtticWidowsWalkCard);
		DEFINE_CARD(CDollmakersShopPorcelainGalleryCard);
		DEFINE_CARD(CFuneralRoomAwakeningHallCard);
		DEFINE_CARD(CGlassworksShatteredYardCard);
		DEFINE_CARD(CGrandEntrywayElegantRotundaCard);
		DEFINE_CARD(CGreenhouseRicketyGazeboCard);
		DEFINE_CARD(CMeatLockerDrownedDinerCard);
		DEFINE_CARD(CMolderingGymWeightRoomCard);
		DEFINE_CARD(CPaintersStudioDefacedGalleryCard);
		DEFINE_CARD(CRestrictedOfficeLectureHallCard);
		DEFINE_CARD(CRoaringFurnaceSteamingSaunaCard);
		DEFINE_CARD(CSmokyLoungeMistySalonCard);
		DEFINE_CARD(CSurgicalSuiteHospitalRoomCard);
		DEFINE_CARD(CTicketBoothTunnelofHateCard);
		DEFINE_CARD(CUnderwaterTunnelSlimyAquariumCard);
		DEFINE_CARD(CUnholyAnnexRitualChamberCard);
		DEFINE_CARD(CWalkInClosetForgottenCellarCard);
		DEFINE_CARD(CBaseballBatCard);
		DEFINE_CARD(CBearTrapCard);
		DEFINE_CARD(CConductiveMacheteCard);
		DEFINE_CARD(CCursedWindbreakerCard);
		DEFINE_CARD(CDissectionToolsCard);
		DEFINE_CARD(CFoundFootageCard);
		DEFINE_CARD(CGhostVacuumCard);
		DEFINE_CARD(CGlimmerlightCard);
		DEFINE_CARD(CHauntedScreenCard);
		DEFINE_CARD(CKeystotheHouseCard);
		DEFINE_CARD(CKillersMaskCard);
		DEFINE_CARD(CSawCard);
		DEFINE_CARD(CCrackedSkullCard);
		DEFINE_CARD(CDisturbingMirthCard);
		DEFINE_CARD(CFranticStrengthCard);
		DEFINE_CARD(CGrowingDreadCard);
		DEFINE_CARD(CNowheretoRunCard);
		DEFINE_CARD(CShardmagesRescueCard);
		DEFINE_CARD(CShelteredbyGhostsCard);
		DEFINE_CARD(CSporogenicInfectionCard);
		DEFINE_CARD(CStayHiddenStaySilentCard);
		DEFINE_CARD(CTheRollercrusherRideCard);
		DEFINE_CARD(CTheTaleofTamiyoCard);
		DEFINE_CARD(CThreatsAroundEveryCornerCard);
		DEFINE_CARD(CTrappedintheScreenCard);
		DEFINE_CARD(CBeastieBeatdownCard);
		DEFINE_CARD(CCatharticPartingCard);
		DEFINE_CARD(CComeBackWrongCard);
		DEFINE_CARD(CCommunewithEvilCard);
		DEFINE_CARD(CCoordinatedClobberingCard);
		DEFINE_CARD(CDemonicCounselCard);
		DEFINE_CARD(CEmergefromtheCocoonCard);
		DEFINE_CARD(CEntertheEnigmaCard);
		DEFINE_CARD(CExorciseCard);
		DEFINE_CARD(CFinalVengeanceCard);
		DEFINE_CARD(CGrabthePrizeCard);
		DEFINE_CARD(CLetsPlayaGameCard);
		DEFINE_CARD(CManifestDreadCard);
		DEFINE_CARD(CMidnightMayhemCard);
		DEFINE_CARD(CMonstrousEmergenceCard);
		DEFINE_CARD(CRiteoftheMothCard);
		DEFINE_CARD(CSayItsNameCard);
		DEFINE_CARD(CSplitUpCard);
		DEFINE_CARD(CUndertheSkinCard);
		DEFINE_CARD(CUnnervingGraspCard);
		DEFINE_CARD(CValgavothsOnslaughtCard);
		DEFINE_CARD(CVengefulPossessionCard);
		DEFINE_CARD(CWaltzofRageCard);
		DEFINE_CARD(CBetrayersBargainCard);
		DEFINE_CARD(CBreakDowntheDoorCard);
		DEFINE_CARD(CDontMakeaSoundCard);
		DEFINE_CARD(CDragtotheRootsCard);
		DEFINE_CARD(CGetOutCard);
		DEFINE_CARD(CGiveIntoViolenceCard);
		DEFINE_CARD(CGlimmerburstCard);
		DEFINE_CARD(CHorridVigorCard);
		DEFINE_CARD(CImpossibleInfernoCard);
		DEFINE_CARD(CJumpScareCard);
		DEFINE_CARD(CLiveorDieCard);
		DEFINE_CARD(CPeerPasttheVeilCard);
		DEFINE_CARD(CSeizedfromSlumberCard);
		DEFINE_CARD(CTurnInsideOutCard);
		DEFINE_CARD(CTwistRealityCard);
		DEFINE_CARD(CUntimelyMalfunctionCard);
		DEFINE_CARD(CUnwantedRemakeCard);
		DEFINE_CARD(CVanishfromSightCard);
		DEFINE_CARD(CViolentUrgeCard);
		DEFINE_CARD(CWintersInterventionCard);
		DEFINE_CARD(CWitheringTormentCard);
		DEFINE_CARD(CHedgeShredderCard);
		DEFINE_CARD(CUnidentifiedHovershipCard);
		DEFINE_CARD(CAcrobaticCheerleaderCard);
		DEFINE_CARD(CCultHealerCard);
		DEFINE_CARD(CEnduringInnocenceCard);
		DEFINE_CARD(CFearofAbductionCard);
		DEFINE_CARD(CFearofImmobilityCard);
		DEFINE_CARD(CFearofSurveillanceCard);
		DEFINE_CARD(CFriendlyGhostCard);
		DEFINE_CARD(CGhostlyDancersCard);
		DEFINE_CARD(CGlimmerSeekerCard);
		DEFINE_CARD(CHardenedEscortCard);
		DEFINE_CARD(CLionheartGlimmerCard);
		DEFINE_CARD(CLivingPhoneCard);
		DEFINE_CARD(COptimisticScavengerCard);
		DEFINE_CARD(COrphansoftheWheatCard);
		DEFINE_CARD(COverlordoftheMistmoorsCard);
		DEFINE_CARD(CPatchedPlaythingCard);
		DEFINE_CARD(CPossessedGoatCard);
		DEFINE_CARD(CReluctantRoleModelCard);
		DEFINE_CARD(CSavioroftheSmallCard);
		DEFINE_CARD(CShepherdingSpiritsCard);
		DEFINE_CARD(CSplitskinDollCard);
		DEFINE_CARD(CTheWanderingRescuerCard);
		DEFINE_CARD(CTobyBeastieBefrienderCard);
		DEFINE_CARD(CUnsettlingTwinsCard);
		DEFINE_CARD(CVeteranSurvivorCard);
		DEFINE_CARD(CAltanaktheThriceCalledCard);
		DEFINE_CARD(CAnthropedeCard);
		DEFINE_CARD(CBalustradeWurmCard);
		DEFINE_CARD(CBashfulBeastieCard);
		DEFINE_CARD(CCautiousSurvivorCard);
		DEFINE_CARD(CCryptidInspectorCard);
		DEFINE_CARD(CDefiantSurvivorCard);
		DEFINE_CARD(CEnduringVitalityCard);
		DEFINE_CARD(CFearofExposureCard);
		DEFINE_CARD(CFleshBurrowerCard);
		DEFINE_CARD(CGraspingLongneckCard);
		DEFINE_CARD(CHauntwoodsShriekerCard);
		DEFINE_CARD(CHouseCartographerCard);
		DEFINE_CARD(CInsidiousFungusCard);
		DEFINE_CARD(CKonaRescueBeastieCard);
		DEFINE_CARD(COmnivorousFlytrapCard);
		DEFINE_CARD(COvergrownZealotCard);
		DEFINE_CARD(COverlordoftheHauntwoodsCard);
		DEFINE_CARD(CPatchworkBeastieCard);
		DEFINE_CARD(CRootwiseSurvivorCard);
		DEFINE_CARD(CSlaveringBranchsnapperCard);
		DEFINE_CARD(CSpineseekerCentipedeCard);
		DEFINE_CARD(CTwitchingDollCard);
		DEFINE_CARD(CTyvarthePummelerCard);
		DEFINE_CARD(CWaryWatchdogCard);
		DEFINE_CARD(CWickerfolkThresherCard);
		DEFINE_CARD(CBedheadBeastieCard);
		DEFINE_CARD(CBoilerbilgesRipperCard);
		DEFINE_CARD(CClockworkPercussionistCard);
		DEFINE_CARD(CDiversionSpecialistCard);
		DEFINE_CARD(CEnduringCourageCard);
		DEFINE_CARD(CFearofBeingHuntedCard);
		DEFINE_CARD(CFearofBurningAliveCard);
		DEFINE_CARD(CFearofMissingOutCard);
		DEFINE_CARD(CHandThatFeedsCard);
		DEFINE_CARD(CInfernalPhantomCard);
		DEFINE_CARD(CIrreverentGremlinCard);
		DEFINE_CARD(CMostValuableSlayerCard);
		DEFINE_CARD(CNorinSwiftSurvivalistCard);
		DEFINE_CARD(COverlordoftheBoilerbilgesCard);
		DEFINE_CARD(CPiggyBankCard);
		DEFINE_CARD(CRaggedPlaymateCard);
		DEFINE_CARD(CRampagingSoulragerCard);
		DEFINE_CARD(CRazorkinHordecallerCard);
		DEFINE_CARD(CRazorkinNeedleheadCard);
		DEFINE_CARD(CRipchainRazorkinCard);
		DEFINE_CARD(CScreamingNemesisCard);
		DEFINE_CARD(CViciousClownCard);
		DEFINE_CARD(CAppendageAmalgamCard);
		DEFINE_CARD(CBalemurkLeechCard);
		DEFINE_CARD(CCacklingSlasherCard);
		DEFINE_CARD(CCynicalLonerCard);
		DEFINE_CARD(CDashingBloodsuckerCard);
		DEFINE_CARD(CDoomsdayExcruciatorCard);
		DEFINE_CARD(CEnduringTenacityCard);
		DEFINE_CARD(CFanaticoftheHarrowingCard);
		DEFINE_CARD(CFearofLostTeethCard);
		DEFINE_CARD(CFearoftheDarkCard);
		DEFINE_CARD(CInnocuousRatCard);
		DEFINE_CARD(CMiasmaDemonCard);
		DEFINE_CARD(COsseousSticktwisterCard);
		DEFINE_CARD(COverlordoftheBalemurkCard);
		DEFINE_CARD(CPopularEgotistCard);
		DEFINE_CARD(CResurrectedCultistCard);
		DEFINE_CARD(CSpectralSnatcherCard);
		DEFINE_CARD(CUnstoppableSlasherCard);
		DEFINE_CARD(CValgavothsFaithfulCard);
		DEFINE_CARD(CValgavothTerrorEaterCard);
		DEFINE_CARD(CVileMutilatorCard);
		DEFINE_CARD(CAbhorrentOculusCard);
		DEFINE_CARD(CClammyProwlerCard);
		DEFINE_CARD(CCreepingPeeperCard);
		DEFINE_CARD(CDaggermawMegalodonCard);
		DEFINE_CARD(CEnduringCuriosityCard);
		DEFINE_CARD(CEntityTrackerCard);
		DEFINE_CARD(CErraticApparitionCard);
		DEFINE_CARD(CFearofFailedTestsCard);
		DEFINE_CARD(CFearofFallingCard);
		DEFINE_CARD(CFearofImpostorsCard);
		DEFINE_CARD(CFearofIsolationCard);
		DEFINE_CARD(CFloodpitsDrownerCard);
		DEFINE_CARD(CGhostlyKeybearerCard);
		DEFINE_CARD(COverlordoftheFloodpitsCard);
		DEFINE_CARD(CParanormalAnalystCard);
		DEFINE_CARD(CPiranhaFlyCard);
		DEFINE_CARD(CScrabblingSkullcrabCard);
		DEFINE_CARD(CSilentHallcreeperCard);
		DEFINE_CARD(CStalkedResearcherCard);
		DEFINE_CARD(CTunnelSurveyorCard);
		DEFINE_CARD(CUnwillingVesselCard);
		DEFINE_CARD(CArabellaAbandonedDollCard);
		DEFINE_CARD(CBroodspinnerCard);
		DEFINE_CARD(CFearofInfinityCard);
		DEFINE_CARD(CGremlinTamerCard);
		DEFINE_CARD(CInquisitiveGlimmerCard);
		DEFINE_CARD(CIntrudingSoulragerCard);
		DEFINE_CARD(CMarinaVendrellCard);
		DEFINE_CARD(CNashiSearcherintheDarkCard);
		DEFINE_CARD(CNikoLightofHopeCard);
		DEFINE_CARD(CObliviousBookwormCard);
		DEFINE_CARD(CRipSpawnHunterCard);
		DEFINE_CARD(CSawbladeSkinripperCard);
		DEFINE_CARD(CShrewdStorytellerCard);
		DEFINE_CARD(CShroudstomperCard);
		DEFINE_CARD(CSkullsnapNuisanceCard);
		DEFINE_CARD(CTheSwarmweaverCard);
		DEFINE_CARD(CUndeadSprinterCard);
		DEFINE_CARD(CVictorValgavothsSeneschalCard);
		DEFINE_CARD(CWildfireWickerfolkCard);
		DEFINE_CARD(CWinterMisanthropicGuideCard);
		DEFINE_CARD(CZimoneAllQuestioningCard);
		DEFINE_CARD(CAttackintheBoxCard);
		DEFINE_CARD(CFriendlyTeddyCard);
		DEFINE_CARD(CMalevolentChandelierCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Lands of Duskmourn: House of Horror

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

//____________________________________________________________________________
//
CAbandonedCampgroundCard::CAbandonedCampgroundCard(CGame* pGame, UINT nID)
	: CDskLifeLandBase(pGame, _T("Abandoned Campground"), nID, WHITE_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CBleedingWoodsCard::CBleedingWoodsCard(CGame* pGame, UINT nID)
	: CDskLifeLandBase(pGame, _T("Bleeding Woods"), nID, RED_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CEtchedCornfieldCard::CEtchedCornfieldCard(CGame* pGame, UINT nID)
	: CDskLifeLandBase(pGame, _T("Etched Cornfield"), nID, GREEN_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CLakesideShackCard::CLakesideShackCard(CGame* pGame, UINT nID)
	: CDskLifeLandBase(pGame, _T("Lakeside Shack"), nID, GREEN_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CMurkySewerCard::CMurkySewerCard(CGame* pGame, UINT nID)
	: CDskLifeLandBase(pGame, _T("Murky Sewer"), nID, BLUE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CNeglectedManorCard::CNeglectedManorCard(CGame* pGame, UINT nID)
	: CDskLifeLandBase(pGame, _T("Neglected Manor"), nID, WHITE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CPeculiarLighthouseCard::CPeculiarLighthouseCard(CGame* pGame, UINT nID)
	: CDskLifeLandBase(pGame, _T("Peculiar Lighthouse"), nID, BLUE_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CRaucousCarnivalCard::CRaucousCarnivalCard(CGame* pGame, UINT nID)
	: CDskLifeLandBase(pGame, _T("Raucous Carnival"), nID, RED_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CRazortrapGorgeCard::CRazortrapGorgeCard(CGame* pGame, UINT nID)
	: CDskLifeLandBase(pGame, _T("Razortrap Gorge"), nID, BLACK_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CStrangledCemeteryCard::CStrangledCemeteryCard(CGame* pGame, UINT nID)
	: CDskLifeLandBase(pGame, _T("Strangled Cemetery"), nID, BLACK_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CBlazemireVergeCard::CBlazemireVergeCard(CGame* pGame, UINT nID)
	: CDskVergeBase(pGame, _T("Blazemire Verge"), nID, BLACK_MANA_TEXT, RED_MANA_TEXT, _T("Swamps"), _T("Mountains"))
{
}

//____________________________________________________________________________
//
CFloodfarmVergeCard::CFloodfarmVergeCard(CGame* pGame, UINT nID)
	: CDskVergeBase(pGame, _T("Floodfarm Verge"), nID, WHITE_MANA_TEXT, BLUE_MANA_TEXT, _T("Plains"), _T("Islands"))
{
}

//____________________________________________________________________________
//
CGloomlakeVergeCard::CGloomlakeVergeCard(CGame* pGame, UINT nID)
	: CDskVergeBase(pGame, _T("Gloomlake Verge"), nID, BLUE_MANA_TEXT, BLACK_MANA_TEXT, _T("Islands"), _T("Swamps"))
{
}

//____________________________________________________________________________
//
CHushwoodVergeCard::CHushwoodVergeCard(CGame* pGame, UINT nID)
	: CDskVergeBase(pGame, _T("Hushwood Verge"), nID, GREEN_MANA_TEXT, WHITE_MANA_TEXT, _T("Forests"), _T("Plains"))
{
}

//____________________________________________________________________________
//
CThornspireVergeCard::CThornspireVergeCard(CGame* pGame, UINT nID)
	: CDskVergeBase(pGame, _T("Thornspire Verge"), nID, RED_MANA_TEXT, GREEN_MANA_TEXT, _T("Mountains"), _T("Forests"))
{
}

//____________________________________________________________________________
//
CValgavothsLairCard::CValgavothsLairCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Valgavoth's Lair"), nID, CardType::NonbasicLand | CardType::GlobalEnchantment)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CValgavothsLairCard::OnSelected))
	, m_nColor(-1)
{
	// Hexproof
	GetCardKeyword()->AddHexproof(FALSE);

	// This land enters tapped. As it enters, choose a color. (as Uncharted Haven: the color is chosen by a trigger as it enters)
	SetIntoPlayTapped();
	AddEnterTrigger(this, &CValgavothsLairCard::BeforeChoose);

	// {T}: Add one mana of the chosen color.
	LPCTSTR manas[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	BOOL (CValgavothsLairCard::*conditions[])(BOOL) = { &CValgavothsLairCard::IsWhite, &CValgavothsLairCard::IsBlue,
		&CValgavothsLairCard::IsBlack, &CValgavothsLairCard::IsRed, &CValgavothsLairCard::IsGreen };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, manas[i]));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), conditions[i]);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CValgavothsLairCard::BeforeChoose(CAbilityAction* pAction)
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

void CValgavothsLairCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_nColor = (int)it->dwContext;
}

//____________________________________________________________________________
//
// Planeswalkers of Duskmourn: House of Horror

#define ANIMATED_KAITO_BANE_OF_NIGHTMARES_NAME		_T("Animated Kaito, Bane of Nightmares")
#define ANIMATED_KAITO_BANE_OF_NIGHTMARES_ID		64243
#define KAITO_BANE_OF_NIGHTMARES_EMBLEM_NAME		_T("Kaito, Bane of Nightmares Emblem")
#define KAITO_BANE_OF_NIGHTMARES_EMBLEM_ID			61195

CKaitoBaneofNightmaresCard::CKaitoBaneofNightmaresCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Kaito, Bane of Nightmares"), nID,
		_T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT, PlaneswalkerType::Kaito, 4)
{
	// Ninjutsu {1}{U}{B}: not implemented (the engine's ninjutsu puts only creature cards onto the battlefield attacking)

	// During your turn, as long as Kaito has one or more loyalty counters on him, he's a 3/4 Ninja creature and has hexproof.
	// (as Gideon Blackblade: an IsAlsoA creature from the beginning of your upkeep, or when he enters during your turn, until
	// end of turn; damage dealt to him removes loyalty counters, CCard::OnISAADamageDealt)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKaitoBaneofNightmaresCard::SetUpkeepContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKaitoBaneofNightmaresCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// +1: You get an emblem with "Ninjas you control get +1/+1."
	AddEmblemLoyaltyAbility(this, +1, KAITO_BANE_OF_NIGHTMARES_EMBLEM_NAME, KAITO_BANE_OF_NIGHTMARES_EMBLEM_ID,
		_T("+1: You get an emblem with \"Ninjas you control get +1/+1.\" Activates"));

	// 0: Surveil 2. Then draw a card for each opponent who lost life this turn.
	AddLoyaltyAbility(this, 0, _T("0: Surveil 2. Then draw a card for each opponent who lost life this turn."),
		&CKaitoBaneofNightmaresCard::BeforeSurveil);

	// -2: Tap target creature. Put two stun counters on it.
	AddTargetLoyaltyAbility(this, -2, new AnyCreatureComparer, FALSE, Characteristic::Negative,
		&CKaitoBaneofNightmaresCard::BeforeStun);
}

void CKaitoBaneofNightmaresCard::Animate() const
{
	CKaitoBaneofNightmaresCard* pThis = const_cast<CKaitoBaneofNightmaresCard*>(this);
	if (GetZoneId() != ZoneId::Battlefield || pThis->GetIsAlsoA())
		return;

	CPlayer* pController = GetController();
	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(ANIMATED_KAITO_BANE_OF_NIGHTMARES_NAME,
		ANIMATED_KAITO_BANE_OF_NIGHTMARES_ID, pController);
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(pThis);
	pRemove.ApplyTo(pThis);

	// Hexproof (Kaito himself, until end of turn)
	pThis->GetCardKeyword()->AddHexproof(TRUE);
}

bool CKaitoBaneofNightmaresCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	Animate();
	return false;
}

bool CKaitoBaneofNightmaresCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetGame()->GetActivePlayer() == GetController())
		Animate();
	return false;
}

bool CKaitoBaneofNightmaresCard::BeforeSurveil(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pController);

	// Then draw a card for each opponent who lost life this turn. (as Neheb, the Eternal)
	int nOpponents = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pController && (int)pPlayer->GetLifeLossTakenThisTurn() != 0)
			++nOpponents;
	}
	if (nOpponents > 0)
		DrawCards(GetGame(), pController, nOpponents);
	return true;
}

bool CKaitoBaneofNightmaresCard::BeforeStun(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	if (cards.GetSize() == 0)
		return false;

	// Tap target creature. Put two stun counters on it. (as Dominaria United)
	CCard* pCard = cards.GetAt(0);
	if (!pCard->GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	CCardCounterModifier(STUN_COUNTER, +2).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Duskmourn: House of Horror (DSK): Rooms and manifest dread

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

//____________________________________________________________________________
//
CBottomlessPoolLockerRoomCard::CBottomlessPoolLockerRoomCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Bottomless Pool // Locker Room"), nID,
		_T("Bottomless Pool"), BLUE_MANA_TEXT, _T("Locker Room"), _T("4") BLUE_MANA_TEXT)
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
{
	// When you unlock this door, return up to one target creature to its owner's hand.
	CTargeting* pTargeting = AddUnlockTargetTrigger(0, CAbility::ResolutionStartedCallback(this, &CBottomlessPoolLockerRoomCard::BeforeBounce),
		Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);

	// Whenever one or more creatures you control deal combat damage to a player, draw a card. (the creatures that deal damage
	// together trigger it once)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBottomlessPoolLockerRoomCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBottomlessPoolLockerRoomCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CBottomlessPoolLockerRoomCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

bool CBottomlessPoolLockerRoomCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	if (!IsUnlocked(1) || !pFromCard || pFromCard->GetController() != GetController() || pToPlayer == GetController())
		return false;
	return IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode);
}

bool CBottomlessPoolLockerRoomCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCentralElevatorPromisingStairsCard::CCentralElevatorPromisingStairsCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Central Elevator // Promising Stairs"), nID,
		_T("Central Elevator"), _T("3") BLUE_MANA_TEXT, _T("Promising Stairs"), _T("2") BLUE_MANA_TEXT)
	, m_RoomFilter(_T("a Room card with a new name"), _T("Room cards with a new name"), new DskNewRoomNameComparer(this))
{
	// When you unlock this door, search your library for a Room card that doesn't have the same name as a Room you control,
	// reveal it, put it into your hand, then shuffle.
	AddUnlockTrigger(0, CAbility::ResolutionStartedCallback(this, &CCentralElevatorPromisingStairsCard::BeforeSearch));

	// At the beginning of your upkeep, surveil 1.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CCentralElevatorPromisingStairsCard::SetStairsContext,
		&CCentralElevatorPromisingStairsCard::BeforeSurveil);

	// You win the game if there are eight or more different names among unlocked doors of Rooms you control. (checked at the
	// beginning of your upkeep, as Revel in Riches)
	counted_ptr<WinAbility> cpAbility(::CreateObject<WinAbility>(this, NodeId::UpkeepStep));
	cpAbility->SetOptionalType(WinAbility::OptionalType::Required);
	cpAbility->SetTriggerToPlayerOption(TriggerToPlayerOption::TriggerToOpponents);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(WinAbility::ContextFunction(this, &CCentralElevatorPromisingStairsCard::SetWinContext));
	cpAbility->SetBeforeResolveSelectionCallback(WinAbility::BeforeResolveSelectionCallback(this, &CCentralElevatorPromisingStairsCard::BeforeWin));
	AddAbility(cpAbility.GetPointer());
}

bool CCentralElevatorPromisingStairsCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_RoomFilter);
	return true;
}

bool CCentralElevatorPromisingStairsCard::SetStairsContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsUnlocked(1) == TRUE;
}

bool CCentralElevatorPromisingStairsCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

BOOL CCentralElevatorPromisingStairsCard::HasEightDoorNames() const
{
	return IsUnlocked(1) && GetController() && DskCountDoorNames(GetController()) >= 8;
}

bool CCentralElevatorPromisingStairsCard::SetWinContext(CTriggeredLoseGameAbility::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return HasEightDoorNames() == TRUE;
}

bool CCentralElevatorPromisingStairsCard::BeforeWin(WinAbility::TriggeredActionType* pAction)
{
	return HasEightDoorNames() == TRUE;
}

//____________________________________________________________________________
//
CDefiledCryptCadaverLabCard::CDefiledCryptCadaverLabCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Defiled Crypt // Cadaver Lab"), nID,
		_T("Defiled Crypt"), _T("3") BLACK_MANA_TEXT, _T("Cadaver Lab"), BLACK_MANA_TEXT)
	, m_nHorrorTurn(-1)
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
{
	// Whenever one or more cards leave your graveyard, create a 2/2 black Horror enchantment creature token. This ability
	// triggers only once each turn. (as Thran Vigil)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDefiledCryptCadaverLabCard::SetLeaveContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDefiledCryptCadaverLabCard::BeforeHorror));
		AddAbility(cpAbility.GetPointer());
	}

	// When you unlock this door, return target creature card from your graveyard to your hand.
	CTargeting* pTargeting = AddUnlockTargetTrigger(1, CAbility::ResolutionStartedCallback(this, &CDefiledCryptCadaverLabCard::BeforeReturn),
		Characteristic::Positive);
	SetGraveyardCreatureTarget(pTargeting);
}

bool CDefiledCryptCadaverLabCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!IsUnlocked(0) || m_nHorrorTurn == GetGame()->GetGameTurnNumber())
		return false;
	if (!IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode))
		return false;
	m_nHorrorTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CDefiledCryptCadaverLabCard::BeforeHorror(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_HORROR_D_TOKEN_NAME, DSK_HORROR_D_TOKEN_ID, 1);
	return true;
}

bool CDefiledCryptCadaverLabCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CDerelictAtticWidowsWalkCard::CDerelictAtticWidowsWalkCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Derelict Attic // Widow's Walk"), nID,
		_T("Derelict Attic"), _T("2") BLACK_MANA_TEXT, _T("Widow's Walk"), _T("3") BLACK_MANA_TEXT)
{
	// When you unlock this door, you draw two cards and you lose 2 life.
	AddUnlockTrigger(0, CAbility::ResolutionStartedCallback(this, &CDerelictAtticWidowsWalkCard::BeforeDraw));

	// Whenever a creature you control attacks alone, it gets +1/+0 and gains deathtouch until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingAloneEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDerelictAtticWidowsWalkCard::SetAloneContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDerelictAtticWidowsWalkCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CDerelictAtticWidowsWalkCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	LoseLife(this, pAction->GetController(), 2);
	return true;
}

bool CDerelictAtticWidowsWalkCard::SetAloneContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	if (!IsUnlocked(1) || !pCreature)
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CDerelictAtticWidowsWalkCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCreature = (CCard*)GetTriggerValue1(pAction);
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(pCreature, +1, +0);
		GainCardKeyword(pCreature, CardKeyword::Deathtouch);
	}
	return true;
}

//____________________________________________________________________________
//
CDollmakersShopPorcelainGalleryCard::CDollmakersShopPorcelainGalleryCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Dollmaker's Shop // Porcelain Gallery"), nID,
		_T("Dollmaker's Shop"), _T("1") WHITE_MANA_TEXT, _T("Porcelain Gallery"), _T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT)
{
	// Whenever one or more non-Toy creatures you control attack a player, create a 1/1 white Toy artifact creature token.
	// (at the end of the attacker declaration)
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CDollmakersShopPorcelainGalleryCard::SetAttackContext,
		&CDollmakersShopPorcelainGalleryCard::BeforeToy);

	// Creatures you control have base power and toughness each equal to the number of creatures you control. (not
	// implemented)
}

bool CDollmakersShopPorcelainGalleryCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (!IsUnlocked(0) || !GetController())
		return false;
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	for (int i = 0; i < attackers.GetSize(); ++i)
		if (!CreatureTypeComparer(CREATURE_TYPE(Toy), false)(attackers.GetAt(i)))
			return true;
	return false;
}

bool CDollmakersShopPorcelainGalleryCard::BeforeToy(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_TOY_A_TOKEN_NAME, DSK_TOY_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CFuneralRoomAwakeningHallCard::CFuneralRoomAwakeningHallCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Funeral Room // Awakening Hall"), nID,
		_T("Funeral Room"), _T("2") BLACK_MANA_TEXT, _T("Awakening Hall"), _T("6") BLACK_MANA_TEXT BLACK_MANA_TEXT)
{
	// Whenever a creature you control dies, each opponent loses 1 life and you gain 1 life.
	AddAnotherCreatureDiesTrigger(this, &CFuneralRoomAwakeningHallCard::SetDiesContext, &CFuneralRoomAwakeningHallCard::BeforeDrain);

	// When you unlock this door, return all creature cards from your graveyard to the battlefield.
	AddUnlockTrigger(1, CAbility::ResolutionStartedCallback(this, &CFuneralRoomAwakeningHallCard::BeforeReturnAll));
}

bool CFuneralRoomAwakeningHallCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return IsUnlocked(0) == TRUE;
}

bool CFuneralRoomAwakeningHallCard::BeforeDrain(CAbilityAction* pAction)
{
	WoeEachOpponentLosesLife(this, pAction->GetController(), 1);
	GainLife(this, pAction->GetController(), 1);
	return true;
}

bool CFuneralRoomAwakeningHallCard::BeforeReturnAll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer creatures;
	const CCountedCardContainer& graveyard = pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer();
	for (int i = 0; i < graveyard.GetSize(); ++i)
		if (graveyard.GetAt(i)->GetCardType().IsCreature())
			creatures.AddCard(graveyard.GetAt(i), CardPlacement::Top);
	for (int i = 0; i < creatures.GetSize(); ++i)
		LciReturnFromGraveyard(creatures.GetAt(i), pController, FALSE);
	return true;
}

//____________________________________________________________________________
//
CGlassworksShatteredYardCard::CGlassworksShatteredYardCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Glassworks // Shattered Yard"), nID,
		_T("Glassworks"), _T("2") RED_MANA_TEXT, _T("Shattered Yard"), _T("4") RED_MANA_TEXT)
{
	// When you unlock this door, this Room deals 4 damage to target creature an opponent controls.
	CTargeting* pTargeting = AddUnlockTargetTrigger(0, CAbility::ResolutionStartedCallback(this, &CGlassworksShatteredYardCard::BeforeDamage),
		Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// At the beginning of your end step, this Room deals 1 damage to each opponent.
	AddStepTrigger(this, NodeId::EndStep, false, &CGlassworksShatteredYardCard::SetEndStepContext,
		&CGlassworksShatteredYardCard::BeforePing);
}

bool CGlassworksShatteredYardCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pCard, 4);
	return false;
}

bool CGlassworksShatteredYardCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsUnlocked(1) == TRUE;
}

bool CGlassworksShatteredYardCard::BeforePing(CAbilityAction* pAction)
{
	std::vector<CPlayer*> opponents;
	DskGetOpponents(GetGame(), pAction->GetController(), opponents);
	for (size_t i = 0; i < opponents.size(); ++i)
		DealDamageToPlayer(this, opponents[i], 1);
	return true;
}

//____________________________________________________________________________
//
CGrandEntrywayElegantRotundaCard::CGrandEntrywayElegantRotundaCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Grand Entryway // Elegant Rotunda"), nID,
		_T("Grand Entryway"), _T("1") WHITE_MANA_TEXT, _T("Elegant Rotunda"), _T("2") WHITE_MANA_TEXT)
{
	// When you unlock this door, create a 1/1 white Glimmer enchantment creature token.
	AddUnlockTrigger(0, CAbility::ResolutionStartedCallback(this, &CGrandEntrywayElegantRotundaCard::BeforeGlimmer));

	// When you unlock this door, put a +1/+1 counter on each of up to two target creatures.
	CTargeting* pTargeting = AddUnlockTargetTrigger(1, CAbility::ResolutionStartedCallback(this, &CGrandEntrywayElegantRotundaCard::BeforeCounters),
		Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetSubjectCount(0, 2);
}

bool CGrandEntrywayElegantRotundaCard::BeforeGlimmer(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_GLIMMER_A_TOKEN_NAME, DSK_GLIMMER_A_TOKEN_ID, 1);
	return true;
}

bool CGrandEntrywayElegantRotundaCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	if (cards.GetSize() == 0 && pAction->GetAssociatedCard())
		cards.AddCard(pAction->GetAssociatedCard(), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(cards.GetAt(i), 1);
	return false;
}

//____________________________________________________________________________
//
CGreenhouseRicketyGazeboCard::CGreenhouseRicketyGazeboCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Greenhouse // Rickety Gazebo"), nID,
		_T("Greenhouse"), _T("2") GREEN_MANA_TEXT, _T("Rickety Gazebo"), _T("3") GREEN_MANA_TEXT)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGreenhouseRicketyGazeboCard::OnReturnSelected))
{
	// Lands you control have "{T}: Add one mana of any color." (not implemented: the engine can't grant mana abilities)

	// When you unlock this door, mill four cards, then return up to two permanent cards from among them to your hand.
	AddUnlockTrigger(1, CAbility::ResolutionStartedCallback(this, &CGreenhouseRicketyGazeboCard::BeforeMill));
}

bool CGreenhouseRicketyGazeboCard::BeforeMill(CAbilityAction* pAction)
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
		if (pCard->GetZoneId() != ZoneId::Graveyard || !pCard->GetCardType().IsPermanent())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s to your hand"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, entries.size() < 2 ? (int)entries.size() : 2, this, pController);
	return true;
}

void CGreenhouseRicketyGazeboCard::OnReturnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CMeatLockerDrownedDinerCard::CMeatLockerDrownedDinerCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Meat Locker // Drowned Diner"), nID,
		_T("Meat Locker"), _T("2") BLUE_MANA_TEXT, _T("Drowned Diner"), _T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT)
{
	// When you unlock this door, tap up to one target creature and put two stun counters on it.
	CTargeting* pTargeting = AddUnlockTargetTrigger(0, CAbility::ResolutionStartedCallback(this, &CMeatLockerDrownedDinerCard::BeforeStun),
		Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);

	// When you unlock this door, draw three cards, then discard a card.
	AddUnlockTrigger(1, CAbility::ResolutionStartedCallback(this, &CMeatLockerDrownedDinerCard::BeforeDraw));
}

bool CMeatLockerDrownedDinerCard::BeforeStun(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
		CCardCounterModifier(STUN_COUNTER, +2).ApplyTo(pCard);
	}
	return false;
}

bool CMeatLockerDrownedDinerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	MkmLoot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMolderingGymWeightRoomCard::CMolderingGymWeightRoomCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Moldering Gym // Weight Room"), nID,
		_T("Moldering Gym"), _T("2") GREEN_MANA_TEXT, _T("Weight Room"), _T("5") GREEN_MANA_TEXT)
	, m_Dread(this)
{
	// When you unlock this door, search your library for a basic land card, put it onto the battlefield tapped, then shuffle.
	AddUnlockTrigger(0, CAbility::ResolutionStartedCallback(this, &CMolderingGymWeightRoomCard::BeforeLand));

	// When you unlock this door, manifest dread, then put three +1/+1 counters on that creature.
	AddUnlockTrigger(1, CAbility::ResolutionStartedCallback(this, &CMolderingGymWeightRoomCard::BeforeManifest));
}

bool CMolderingGymWeightRoomCard::BeforeLand(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

bool CMolderingGymWeightRoomCard::BeforeManifest(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CPaintersStudioDefacedGalleryCard::CPaintersStudioDefacedGalleryCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Painter's Studio // Defaced Gallery"), nID,
		_T("Painter's Studio"), _T("2") RED_MANA_TEXT, _T("Defaced Gallery"), _T("1") RED_MANA_TEXT)
{
	// When you unlock this door, exile the top two cards of your library. You may play them until the end of your next turn.
	// (not implemented: cards can't be played from exile)

	// Whenever you attack, attacking creatures you control get +1/+0 until end of turn.
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CPaintersStudioDefacedGalleryCard::SetAttackContext,
		&CPaintersStudioDefacedGalleryCard::BeforePump);
}

bool CPaintersStudioDefacedGalleryCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsUnlocked(1) && GetController() && BlbIsAttacking(GetController());
}

bool CPaintersStudioDefacedGalleryCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer attackers;
	GetYourAttackers(pAction->GetController(), attackers);
	for (int i = 0; i < attackers.GetSize(); ++i)
		PumpCreature(attackers.GetAt(i), +1, +0);
	return true;
}

//____________________________________________________________________________
//
CRestrictedOfficeLectureHallCard::CRestrictedOfficeLectureHallCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Restricted Office // Lecture Hall"), nID,
		_T("Restricted Office"), _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, _T("Lecture Hall"), _T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT)
{
	// When you unlock this door, destroy all creatures with power 3 or greater.
	AddUnlockTrigger(0, CAbility::ResolutionStartedCallback(this, &CRestrictedOfficeLectureHallCard::BeforeDestroy));

	// Other permanents you control have hexproof. (only the creatures)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new AnyCreatureComparer, Power(+0), Life(+0)));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
	AddDoorStatic(1, cpAbility.GetPointer());
}

bool CRestrictedOfficeLectureHallCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	CreaturePowerComparer<std::greater_equal<int>> powerComparer(3);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		const CCountedCardContainer& battlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
		{
			CCard* pCard = battlefield.GetAt(i);
			if (pCard->GetCardType().IsCreature() && powerComparer(pCard))
				creatures.AddCard(pCard, CardPlacement::Top);
		}
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
		DestroyPermanent(creatures.GetAt(i), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRoaringFurnaceSteamingSaunaCard::CRoaringFurnaceSteamingSaunaCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Roaring Furnace // Steaming Sauna"), nID,
		_T("Roaring Furnace"), _T("1") RED_MANA_TEXT, _T("Steaming Sauna"), _T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT)
{
	// When you unlock this door, this Room deals damage equal to the number of cards in your hand to target creature an
	// opponent controls.
	CTargeting* pTargeting = AddUnlockTargetTrigger(0, CAbility::ResolutionStartedCallback(this, &CRoaringFurnaceSteamingSaunaCard::BeforeDamage),
		Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// You have no maximum hand size.
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::NoMaximumHandSize));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
		AddDoorStatic(1, cpAbility.GetPointer());
	}

	// At the beginning of your end step, draw a card.
	AddStepTrigger(this, NodeId::EndStep, false, &CRoaringFurnaceSteamingSaunaCard::SetEndStepContext,
		&CRoaringFurnaceSteamingSaunaCard::BeforeDraw);
}

bool CRoaringFurnaceSteamingSaunaCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nDamage = pAction->GetController()->GetZoneById(ZoneId::Hand)->GetSize();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nDamage > 0)
		DealDamageToCreature(this, pCard, nDamage);
	return false;
}

bool CRoaringFurnaceSteamingSaunaCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsUnlocked(1) == TRUE;
}

bool CRoaringFurnaceSteamingSaunaCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSmokyLoungeMistySalonCard::CSmokyLoungeMistySalonCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Smoky Lounge // Misty Salon"), nID,
		_T("Smoky Lounge"), _T("2") RED_MANA_TEXT, _T("Misty Salon"), _T("3") BLUE_MANA_TEXT)
{
	// At the beginning of your first main phase, add {R}{R}. Spend this mana only to cast Room spells and unlock doors. (not
	// implemented: mana with spending restrictions)

	// When you unlock this door, create an X/X blue Spirit creature token with flying, where X is the number of unlocked doors
	// among Rooms you control.
	AddUnlockTrigger(1, CAbility::ResolutionStartedCallback(this, &CSmokyLoungeMistySalonCard::BeforeSpirit));
}

bool CSmokyLoungeMistySalonCard::BeforeSpirit(CAbilityAction* pAction)
{
	CreateTokensWithCounters(this, pAction->GetController(), DSK_SPIRIT_AN_TOKEN_NAME, DSK_SPIRIT_AN_TOKEN_ID, 1,
		DskCountUnlockedDoors(pAction->GetController()));
	return true;
}

//____________________________________________________________________________
//
CSurgicalSuiteHospitalRoomCard::CSurgicalSuiteHospitalRoomCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Surgical Suite // Hospital Room"), nID,
		_T("Surgical Suite"), _T("1") WHITE_MANA_TEXT, _T("Hospital Room"), _T("3") WHITE_MANA_TEXT)
{
	// When you unlock this door, return target creature card with mana value 3 or less from your graveyard to the battlefield.
	{
		CTargeting* pTargeting = AddUnlockTargetTrigger(0, CAbility::ResolutionStartedCallback(this, &CSurgicalSuiteHospitalRoomCard::BeforeReturn),
			Characteristic::Positive);
		SetGraveyardCreatureTarget(pTargeting);
		pTargeting->GetSubjectCardFilter().AddComparer(new BlbManaValueAtMostComparer(3));
	}

	// Whenever you attack, put a +1/+1 counter on target attacking creature.
	{
		CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CSurgicalSuiteHospitalRoomCard::SetAttackContext,
			&CSurgicalSuiteHospitalRoomCard::BeforeCounter, Characteristic::Positive);
		pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	}
}

bool CSurgicalSuiteHospitalRoomCard::BeforeReturn(CAbilityAction* pAction)
{
	LciReturnFromGraveyard(pAction->GetAssociatedCard(), pAction->GetController(), FALSE);
	return false;
}

bool CSurgicalSuiteHospitalRoomCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsUnlocked(1) && GetController() && BlbIsAttacking(GetController());
}

bool CSurgicalSuiteHospitalRoomCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CTicketBoothTunnelofHateCard::CTicketBoothTunnelofHateCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Ticket Booth // Tunnel of Hate"), nID,
		_T("Ticket Booth"), _T("2") RED_MANA_TEXT, _T("Tunnel of Hate"), _T("4") RED_MANA_TEXT RED_MANA_TEXT)
	, m_Dread(this)
{
	// When you unlock this door, manifest dread.
	AddUnlockTrigger(0, CAbility::ResolutionStartedCallback(this, &CTicketBoothTunnelofHateCard::BeforeManifest));

	// Whenever you attack, target attacking creature gains double strike until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CTicketBoothTunnelofHateCard::SetAttackContext,
		&CTicketBoothTunnelofHateCard::BeforeDoubleStrike, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
}

bool CTicketBoothTunnelofHateCard::BeforeManifest(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

bool CTicketBoothTunnelofHateCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsUnlocked(1) && GetController() && BlbIsAttacking(GetController());
}

bool CTicketBoothTunnelofHateCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, +0, +0, CreatureKeyword::DoubleStrike);
	return false;
}

//____________________________________________________________________________
//
CUnderwaterTunnelSlimyAquariumCard::CUnderwaterTunnelSlimyAquariumCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Underwater Tunnel // Slimy Aquarium"), nID,
		_T("Underwater Tunnel"), BLUE_MANA_TEXT, _T("Slimy Aquarium"), _T("3") BLUE_MANA_TEXT)
	, m_Dread(this)
{
	// When you unlock this door, surveil 2.
	AddUnlockTrigger(0, CAbility::ResolutionStartedCallback(this, &CUnderwaterTunnelSlimyAquariumCard::BeforeSurveil));

	// When you unlock this door, manifest dread, then put a +1/+1 counter on that creature.
	AddUnlockTrigger(1, CAbility::ResolutionStartedCallback(this, &CUnderwaterTunnelSlimyAquariumCard::BeforeManifest));
}

bool CUnderwaterTunnelSlimyAquariumCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CUnderwaterTunnelSlimyAquariumCard::BeforeManifest(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CUnholyAnnexRitualChamberCard::CUnholyAnnexRitualChamberCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Unholy Annex // Ritual Chamber"), nID,
		_T("Unholy Annex"), _T("2") BLACK_MANA_TEXT, _T("Ritual Chamber"), _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT)
{
	// At the beginning of your end step, draw a card. If you control a Demon, each opponent loses 2 life and you gain 2 life.
	// Otherwise, you lose 2 life.
	AddStepTrigger(this, NodeId::EndStep, false, &CUnholyAnnexRitualChamberCard::SetEndStepContext,
		&CUnholyAnnexRitualChamberCard::BeforeDraw);

	// When you unlock this door, create a 6/6 black Demon creature token with flying.
	AddUnlockTrigger(1, CAbility::ResolutionStartedCallback(this, &CUnholyAnnexRitualChamberCard::BeforeDemon));
}

bool CUnholyAnnexRitualChamberCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsUnlocked(0) == TRUE;
}

bool CUnholyAnnexRitualChamberCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	if (CountType(pController, CREATURE_TYPE(Demon)) > 0)
	{
		WoeEachOpponentLosesLife(this, pController, 2);
		GainLife(this, pController, 2);
	}
	else
		LoseLife(this, pController, 2);
	return true;
}

bool CUnholyAnnexRitualChamberCard::BeforeDemon(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_DEMON_G_TOKEN_NAME, DSK_DEMON_G_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CWalkInClosetForgottenCellarCard::CWalkInClosetForgottenCellarCard(CGame* pGame, UINT nID)
	: CDskRoomBase(pGame, _T("Walk-In Closet // Forgotten Cellar"), nID,
		_T("Walk-In Closet"), _T("2") GREEN_MANA_TEXT, _T("Forgotten Cellar"), _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT)
{
	// You may play lands from your graveyard. (as Crucible of Worlds)
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this,
			PlayerEffectType::PlayCardsFromGraveyard,
			(int)CCardFilter::GetFilter(_T("lands"))));
	cpAbility->SetAffectControllerOnly();
	AddAbility(cpAbility.GetPointer());
	AddDoorStatic(0, cpAbility.GetPointer());

	// When you unlock this door, you may cast spells from your graveyard this turn, and if a card would be put into your
	// graveyard from anywhere this turn, exile it instead. (not implemented)
}

//____________________________________________________________________________
//
CBaseballBatCard::CBaseballBatCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Baseball Bat"), CardType::Null, nID, GREEN_MANA_TEXT WHITE_MANA_TEXT)
{
	// When this Equipment enters, attach it to target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBaseballBatCard::BeforeAttach, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Equipped creature gets +1/+1. Equip {3}
	AddSimpleEquip(this, _T("3"), 1, 1, CreatureKeyword::Null);

	// Whenever equipped creature attacks, tap up to one target creature. (the trigger is the Equipment's)
	counted_ptr<WoeAttackTargetAbility> cpAbility(::CreateObject<WoeAttackTargetAbility>(this));
	cpAbility->SetOptionalType(WoeAttackTargetAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(WoeAttackTargetAbility::ContextFunction(this, &CBaseballBatCard::SetEquippedAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBaseballBatCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CBaseballBatCard::BeforeAttach(CAbilityAction* pAction)
{
	AttachEquipment(this, pAction->GetAssociatedCard());
	return false;
}

bool CBaseballBatCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CBearTrapCard::CBearTrapCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bear Trap"), CardType::Artifact, nID, _T("1"), AbilityType::Artifact)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// {3}, {T}, Sacrifice this artifact: It deals 3 damage to target creature.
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

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
CConductiveMacheteCard::CConductiveMacheteCard(CGame* pGame, UINT nID)
	: CDskDreadEquipmentBase(pGame, _T("Conductive Machete"), nID, _T("4"))
{
	// Equipped creature gets +2/+1. Equip {4}
	AddSimpleEquip(this, _T("4"), 2, 1, CreatureKeyword::Null);
}

//____________________________________________________________________________
//
CCursedWindbreakerCard::CCursedWindbreakerCard(CGame* pGame, UINT nID)
	: CDskDreadEquipmentBase(pGame, _T("Cursed Windbreaker"), nID, _T("2") BLUE_MANA_TEXT)
{
	// Equipped creature has flying. Equip {3}
	AddSimpleEquip(this, _T("3"), 0, 0, CreatureKeyword::Flying);
}

//____________________________________________________________________________
//
CDissectionToolsCard::CDissectionToolsCard(CGame* pGame, UINT nID)
	: CDskDreadEquipmentBase(pGame, _T("Dissection Tools"), nID, _T("5"))
	, m_CreatureFilter(_T("a creature"), _T("creatures"), new AnyCreatureComparer)
{
	// Equipped creature gets +2/+2 and has deathtouch and lifelink. Equip-Sacrifice a creature.
	CEquipAbility* pEquip = AddSimpleEquip(this, _T("0"), 2, 2, CreatureKeyword::Null);
	pEquip->GetCost().AddSacrificeCardCost(1, &m_CreatureFilter);
	AddEquipCardKeyword(pEquip, CardKeyword::Deathtouch);
	AddEquipCardKeyword(pEquip, CardKeyword::Lifelink);
}

//____________________________________________________________________________
//
CFoundFootageCard::CFoundFootageCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Found Footage"), CardType::Artifact | CardType::Clue, nID, _T("1"), AbilityType::Artifact)
{
	// You may look at face-down creatures your opponents control any time. (not implemented)

	// {2}, Sacrifice this artifact: Surveil 2, then draw a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFoundFootageCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CFoundFootageCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGhostVacuumCard::CGhostVacuumCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ghost Vacuum"), CardType::Artifact, nID, _T("1"), AbilityType::Artifact)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGhostVacuumCard::OnExileSelected))
{
	// {T}: Exile target card from a graveyard. (the card is chosen as the ability resolves, as Cemetery Prowler)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGhostVacuumCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// {6}, {T}, Sacrifice this artifact: Put each creature card exiled with this artifact onto the battlefield under your
	// control with a flying counter on it. Each of them is a 1/1 Spirit in addition to its other types. Activate only as a
	// sorcery. (they are 1/1 creatures with flying, without the Spirit type)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("6")));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		SetSorcerySpeed(cpAbility.GetPointer());
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGhostVacuumCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGhostVacuumCard::BeforeExile(CAbilityAction* pAction)
{
	AddGraveyardExileRequest(GetGame(), m_Selection, this, pAction->GetController());
	return true;
}

void CGhostVacuumCard::OnExileSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			m_Exiled.AddCard(pCard, CardPlacement::Top);
	}
}

bool CGhostVacuumCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int i = 0; i < m_Exiled.GetSize(); ++i)
	{
		CCard* pCard = m_Exiled.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Exile || !pCard->GetCardType().IsCreature())
			continue;
		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Battlefield)
		{
			SetBasePowerToughness(pCard, 1, 1, FALSE);
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
			if (pCreature)
				pCreature->GetCreatureKeyword()->AddFlying(FALSE);
		}
	}
	m_Exiled.RemoveAll();
	return true;
}

//____________________________________________________________________________
//
CGlimmerlightCard::CGlimmerlightCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Glimmerlight"), CardType::Null, nID, _T("2"))
{
	// When this Equipment enters, create a 1/1 white Glimmer enchantment creature token.
	AddEnterTrigger(this, &CGlimmerlightCard::BeforeGlimmer);

	// Equipped creature gets +1/+1. Equip {1}
	AddSimpleEquip(this, _T("1"), 1, 1, CreatureKeyword::Null);
}

bool CGlimmerlightCard::BeforeGlimmer(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_GLIMMER_A_TOKEN_NAME, DSK_GLIMMER_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CHauntedScreenCard::CHauntedScreenCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Haunted Screen"), CardType::Artifact, nID, _T("3"), AbilityType::Artifact)
{
	// {T}: Add {W} or {B}.
	LPCTSTR freeMana[2] = { WHITE_MANA_TEXT, BLACK_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, freeMana[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}

	// {T}, Pay 1 life: Add {G}, {U}, or {R}. (as Mana Confluence)
	LPCTSTR painMana[3] = { GREEN_MANA_TEXT, BLUE_MANA_TEXT, RED_MANA_TEXT };
	for (int i = 0; i < 3; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, painMana[i]));
		cpAbility->AddTapCost();
		cpAbility->AddPayLifeDeltaCost(Life(-1));
		AddAbility(cpAbility.GetPointer());
	}

	// {7}: Put seven +1/+1 counters on this artifact. It becomes a 0/0 Spirit creature in addition to its other types.
	// Activate only once. (permanently, with an IsAlsoA token as Karn, the Great Creator)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("7")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHauntedScreenCard::BeforeAnimate));
	AddPlayableIf(this, cpAbility.GetPointer(), &CHauntedScreenCard::CanAnimate);
	AddAbility(cpAbility.GetPointer());
}

BOOL CHauntedScreenCard::CanAnimate(BOOL bIncludeTricks)
{
	return GetIsAlsoA() == NULL;
}

bool CHauntedScreenCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || GetIsAlsoA())
		return true;

	CCardIsAlsoAModifier(DSK_HAUNTED_SCREEN_TOKEN_NAME, DSK_HAUNTED_SCREEN_TOKEN_ID, pAction->GetController()).ApplyTo(this);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetIsAlsoA());
	if (pCreature)
		AddPlusCounter(pCreature, 7);
	return true;
}

//____________________________________________________________________________
//
CKeystotheHouseCard::CKeystotheHouseCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Keys to the House"), CardType::Artifact, nID, _T("1"), AbilityType::Artifact)
{
	// {1}, {T}, Sacrifice this artifact: Search your library for a basic land card, reveal it, put it into your hand, then
	// shuffle.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKeystotheHouseCard::BeforeSearch));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}, {T}, Sacrifice this artifact: Lock or unlock a door of target Room you control. Activate only as a sorcery. (it
	// unlocks a locked door of a Room you control, chosen as it resolves)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		SetSorcerySpeed(cpAbility.GetPointer());
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKeystotheHouseCard::BeforeUnlock));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKeystotheHouseCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

bool CKeystotheHouseCard::BeforeUnlock(CAbilityAction* pAction)
{
	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CDskRoomBase* pRoom = dynamic_cast<CDskRoomBase*>(battlefield.GetAt(i));
		if (!pRoom)
			continue;
		for (int nDoor = 0; nDoor < 2; ++nDoor)
			if (!pRoom->IsUnlocked(nDoor))
			{
				pRoom->Unlock(nDoor, TRUE);
				return true;
			}
	}
	return true;
}

//____________________________________________________________________________
//
CKillersMaskCard::CKillersMaskCard(CGame* pGame, UINT nID)
	: CDskDreadEquipmentBase(pGame, _T("Killer's Mask"), nID, _T("2") BLACK_MANA_TEXT)
{
	// Equipped creature has menace. Equip {2}
	AddSimpleEquip(this, _T("2"), 0, 0, CreatureKeyword::CantBeBlockedBy1);
}

//____________________________________________________________________________
//
CSawCard::CSawCard(CGame* pGame, UINT nID)
	: CLciEquipmentBase(pGame, _T("Saw"), CardType::Null, nID, _T("2"))
{
	// Equipped creature gets +2/+0. Equip {2}
	AddSimpleEquip(this, _T("2"), 2, 0, CreatureKeyword::Null);

	// Whenever equipped creature attacks, you may sacrifice a permanent other than that creature or this Equipment. If you do,
	// draw a card. (the trigger is the Equipment's)
	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Optional);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &CSawCard::SetEquippedAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSawCard::BeforeSacrifice));
	AddAbility(cpAbility.GetPointer());
}

bool CSawCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pEquipped = (CCard*)GetTriggerValue1(pAction);
	CCardFilter filter(_T("another permanent"), _T("other permanents"), new NegateCardComparer(new SpecificCardComparer(this)));
	if (pEquipped)
		filter.AddComparer(new NegateCardComparer(new SpecificCardComparer(pEquipped)));

	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = pBattlefield->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &filter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (pBattlefield->GetSize() < nBefore)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CCrackedSkullCard::CCrackedSkullCard(CGame* pGame, UINT nID)
	: CDskDamageDestroyAuraBase(pGame, _T("Cracked Skull"), nID, _T("2") BLACK_MANA_TEXT)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CCrackedSkullCard::OnDiscardSelected))
{
	// When this Aura enters, look at target player's hand. You may choose a nonland card from it. That player discards that
	// card.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCrackedSkullCard::BeforeLook, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
}

bool CCrackedSkullCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;

	std::vector<SelectionEntry> entries;
	const CCountedCardContainer& hand = pPlayer->GetZoneById(ZoneId::Hand)->GetCardContainer();
	for (int i = 0; i < hand.GetSize(); ++i)
	{
		CCard* pCard = hand.GetAt(i);
		if (pCard->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pAction->GetController());
	return false;
}

void CCrackedSkullCard::OnDiscardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CDisturbingMirthCard::CDisturbingMirthCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Disturbing Mirth"), CardType::GlobalEnchantment, nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_SacrificeFilter(_T("another enchantment or creature"), _T("other enchantments or creatures"),
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false))
	, m_Dread(this)
{
	m_SacrificeFilter.AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));

	// When this enchantment enters, you may sacrifice another enchantment or creature. If you do, draw two cards.
	AddEnterTrigger(this, &CDisturbingMirthCard::BeforeSacrifice, true);

	// When you sacrifice this enchantment, manifest dread.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDisturbingMirthCard::SetSacrificedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDisturbingMirthCard::BeforeManifest));
	AddAbility(cpAbility.GetPointer());
}

bool CDisturbingMirthCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = pBattlefield->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (pBattlefield->GetSize() < nBefore)
		DrawCards(GetGame(), pController, 2);
	return true;
}

bool CDisturbingMirthCard::SetSacrificedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Sacrifice;
}

bool CDisturbingMirthCard::BeforeManifest(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFranticStrengthCard::CFranticStrengthCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Frantic Strength"), nID,
		_T("2") GREEN_MANA_TEXT, Power(+2), Life(+2), CreatureKeyword::Trample)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);
}

//____________________________________________________________________________
//
CGrowingDreadCard::CGrowingDreadCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Growing Dread"), CardType::GlobalEnchantment, nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Dread(this)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this enchantment enters, manifest dread.
	AddEnterTrigger(this, &CGrowingDreadCard::BeforeManifest);

	// Whenever you turn a permanent face up, put a +1/+1 counter on it. (as Trail of Mystery)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(UNMORPH_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGrowingDreadCard::SetFaceUpContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrowingDreadCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CGrowingDreadCard::BeforeManifest(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

bool CGrowingDreadCard::SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	if (!pCard)
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CGrowingDreadCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return true;
}

//____________________________________________________________________________
//
CNowheretoRunCard::CNowheretoRunCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Nowhere to Run"), CardType::GlobalEnchantment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this enchantment enters, target creature an opponent controls gets -3/-3 until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CNowheretoRunCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Creatures your opponents control can be the targets of spells and abilities as though they didn't have hexproof. Ward
	// abilities of those creatures don't trigger. (not implemented)
}

bool CNowheretoRunCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -3, -3);
	return false;
}

//____________________________________________________________________________
//
CShardmagesRescueCard::CShardmagesRescueCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Shardmage's Rescue"), nID,
		WHITE_MANA_TEXT, Power(+1), Life(+1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Enchant creature you control
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetIncludeControllerCardsOnly();
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// As long as this Aura entered this turn, enchanted creature has hexproof. (hexproof until end of turn when it enters)
	AddEnterTrigger(this, &CShardmagesRescueCard::BeforeHexproof);
}

bool CShardmagesRescueCard::BeforeHexproof(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		GainCardKeyword(pCreature, CardKeyword::Hexproof);
	return true;
}

//____________________________________________________________________________
//
CShelteredbyGhostsCard::CShelteredbyGhostsCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Sheltered by Ghosts"), nID,
		_T("1") WHITE_MANA_TEXT, Power(+1), Life(+0))
	, m_Ward(this)
{
	// Enchant creature you control
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetIncludeControllerCardsOnly();
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// Enchanted creature gets +1/+0 and has lifelink and ward {2}.
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
	m_Ward.SetEnchantedCreature(TRUE);
	m_Ward.SetManaCost(_T("2"));

	// When this Aura enters, exile target nonland permanent an opponent controls until this Aura leaves the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CShelteredbyGhostsCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CShelteredbyGhostsCard::BeforeReturn);
}

bool CShelteredbyGhostsCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CShelteredbyGhostsCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSporogenicInfectionCard::CSporogenicInfectionCard(CGame* pGame, UINT nID)
	: CDskDamageDestroyAuraBase(pGame, _T("Sporogenic Infection"), nID, _T("1") BLACK_MANA_TEXT)
	, m_SacrificeFilter(_T("a creature other than the enchanted one"), _T("creatures other than the enchanted one"),
		new AnyCreatureComparer)
{
	m_SacrificeFilter.AddComparer(new NegateCardComparer(new EnchantedByComparer(this)));

	// When this Aura enters, target player sacrifices a creature of their choice other than enchanted creature.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSporogenicInfectionCard::BeforeSacrifice, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
}

bool CSporogenicInfectionCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	return false;
}

//____________________________________________________________________________
//
CStayHiddenStaySilentCard::CStayHiddenStaySilentCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Stay Hidden, Stay Silent"), nID,
		_T("1") BLUE_MANA_TEXT, Power(+0), Life(+0))
	, m_Dread(this)
{
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// Enchanted creature doesn't untap during its controller's untap step.
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);

	// When this Aura enters, tap enchanted creature.
	AddEnterTrigger(this, &CStayHiddenStaySilentCard::BeforeTap);

	// {4}{U}{U}: Shuffle enchanted creature into its owner's library, then manifest dread. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT));
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStayHiddenStaySilentCard::BeforeShuffle));
	AddAbility(cpAbility.GetPointer());
}

bool CStayHiddenStaySilentCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCreature);
	return true;
}

bool CStayHiddenStaySilentCard::BeforeShuffle(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others);
		pModifier.SetShuffle(TRUE);
		pModifier.ApplyTo(pCreature);
	}
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTheRollercrusherRideCard::CTheRollercrusherRideCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Rollercrusher Ride"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_nX(0)
{
	// {X}
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	GetSpells().GetAt(0)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheRollercrusherRideCard::OnCast));

	// Delirium - If a source you control would deal noncombat damage to a permanent or player while there are four or more card
	// types among cards in your graveyard, it deals double that damage instead. (not implemented)

	// When The Rollercrusher Ride enters, it deals X damage to each of up to X target creatures. (up to ten targets are chosen;
	// only the first X are dealt damage)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CTheRollercrusherRideCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->SetSubjectCount(0, 10);
}

bool CTheRollercrusherRideCard::OnCast(CAbilityAction* pAction)
{
	m_nX = pAction->GetCostConfigEntry().GetExtraValue();
	return true;
}

bool CTheRollercrusherRideCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	if (cards.GetSize() == 0 && pAction->GetAssociatedCard())
		cards.AddCard(pAction->GetAssociatedCard(), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize() && i < m_nX; ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreature(this, cards.GetAt(i), m_nX);
	return false;
}

//____________________________________________________________________________
//
CTheTaleofTamiyoCard::CTheTaleofTamiyoCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Tale of Tamiyo"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		_T("2") BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 4)
{
	// I, II, III - Mill two cards. If two cards that share a card type were milled this way, draw a card and repeat this
	// process.
	for (int nChapter = 1; nChapter <= 3; ++nChapter)
		m_Saga.AddChapter(nChapter, CAbility::ResolutionStartedCallback(this, &CTheTaleofTamiyoCard::BeforeMill));

	// IV - Exile any number of target instant, sorcery, and/or Tamiyo planeswalker cards from your graveyard. Copy them. You may
	// cast any number of the copies. (not implemented: copies can't be cast)
	m_Saga.AddChapter(4, CAbility::ResolutionStartedCallback(this, &CTheTaleofTamiyoCard::BeforeChapterFour));
}

bool CTheTaleofTamiyoCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	for (int nGuard = 0; nGuard < 100; ++nGuard)
	{
		if (pLibrary->GetSize() < 2)
		{
			Mill(pController, 2);
			break;
		}
		CCard* pCard1 = pLibrary->GetAt(pLibrary->GetSize() - 1);
		CCard* pCard2 = pLibrary->GetAt(pLibrary->GetSize() - 2);
		Mill(pController, 2);
		if (!DskShareCardType(pCard1, pCard2))
			break;
		DrawCards(GetGame(), pController, 1);
	}
	return true;
}

bool CTheTaleofTamiyoCard::BeforeChapterFour(CAbilityAction* pAction)
{
	return true;
}

//____________________________________________________________________________
//
CThreatsAroundEveryCornerCard::CThreatsAroundEveryCornerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Threats Around Every Corner"), CardType::GlobalEnchantment, nID,
		_T("3") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Dread(this)
{
	// When this enchantment enters, manifest dread.
	AddEnterTrigger(this, &CThreatsAroundEveryCornerCard::BeforeManifest);

	// Whenever a face-down permanent you control enters, search your library for a basic land card, put it onto the battlefield
	// tapped, then shuffle.
	WoeAddYourCardEntersTrigger(this, new DskFaceDownComparer, &CThreatsAroundEveryCornerCard::BeforeLand);
}

bool CThreatsAroundEveryCornerCard::BeforeManifest(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

bool CThreatsAroundEveryCornerCard::BeforeLand(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

//____________________________________________________________________________
//
CTrappedintheScreenCard::CTrappedintheScreenCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Trapped in the Screen"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// When this enchantment enters, exile target artifact, creature, or enchantment an opponent controls until this enchantment
	// leaves the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CTrappedintheScreenCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature | CardType::_Enchantment, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CTrappedintheScreenCard::BeforeReturn);
}

bool CTrappedintheScreenCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CTrappedintheScreenCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Duskmourn: House of Horror (DSK): sorceries and instants

#define DSK_GREMLIN_A_TOKEN_NAME	_T("Gremlin (A)")
#define DSK_GREMLIN_A_TOKEN_ID		55326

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

//____________________________________________________________________________
//
CBeastieBeatdownCard::CBeastieBeatdownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Beastie Beatdown"), CardType::Sorcery, nID)
{
	// Choose target creature you control and target creature an opponent controls. Delirium - If there are four or more card
	// types among cards in your graveyard, put two +1/+1 counters on the creature you control. The creature you control deals
	// damage equal to its power to the creature an opponent controls.
	CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Sorcery, RED_MANA_TEXT GREEN_MANA_TEXT,
		new AnyCreatureComparer, new AnyCreatureComparer, _T("Your creature deals damage to a creature an opponent controls"),
		&CBeastieBeatdownCard::BeforeResolution);
	pSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	pSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
}

bool CBeastieBeatdownCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pYours;
	CCard* pTheirs;
	GetDoubleTargets(pAction, pYours, pTheirs);
	if (!pYours)
		return false;
	if (HasDelirium(pAction->GetController()))
		AddPlusCounter(pYours, 2);
	if (pTheirs)
		DealDamageToCreature(pYours, pTheirs, DskGetPower(pYours));
	return false;
}

//____________________________________________________________________________
//
CCatharticPartingCard::CCatharticPartingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cathartic Parting"), CardType::Sorcery, nID)
{
	// The owner of target artifact or enchantment an opponent controls shuffles it into their library. (the cards of your
	// graveyard aren't shuffled)
	CTargetSpell* pSpell = AddOneTargetSpell(this, AbilityType::Sorcery, _T("1") GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), FALSE, Characteristic::Negative,
		&CCatharticPartingCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
}

bool CCatharticPartingCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others);
		pModifier.SetShuffle(TRUE);
		pModifier.ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CComeBackWrongCard::CComeBackWrongCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Come Back Wrong"), CardType::Sorcery, nID)
{
	// Destroy target creature. If a creature card is put into a graveyard this way, return it to the battlefield under your
	// control. Sacrifice it at the beginning of your next end step.
	AddOneTargetSpell(this, AbilityType::Sorcery, _T("2") BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Negative, &CComeBackWrongCard::BeforeResolution);
}

bool CComeBackWrongCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	CPlayer* pController = pAction->GetController();
	DestroyPermanent(pCard, pController);
	if (pCard->GetZoneId() != ZoneId::Graveyard || !pCard->GetCardType().IsCreature())
		return false;

	LciReturnFromGraveyard(pCard, pController, FALSE);
	if (pCard->GetZoneId() == ZoneId::Battlefield)
	{
		// (as Blitz)
		CCountedCardContainer subjects;
		subjects.AddCard(pCard, CardPlacement::Top);
		CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &subjects).ApplyTo(pController);
	}
	return false;
}

//____________________________________________________________________________
//
CCommunewithEvilCard::CCommunewithEvilCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Commune with Evil"), CardType::Sorcery, nID)
{
	// Look at the top four cards of your library. Put one of them into your hand and the rest into your graveyard. You gain 3
	// life.
	DskAddGenericSpell(this, AbilityType::Sorcery, _T("2") BLACK_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CCommunewithEvilCard::BeforeResolution));
}

bool CCommunewithEvilCard::BeforeResolution(CAbilityAction* pAction)
{
	BlbLookTopToHandRestGraveyard(GetGame(), pAction->GetController(), 4, 1);
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CCoordinatedClobberingCard::CCoordinatedClobberingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Coordinated Clobbering"), CardType::Sorcery, nID)
{
	// Tap one or two target untapped creatures you control. They each deal damage equal to their power to target creature an
	// opponent controls.
	CDoubleTargetSpell* pSpell = AddTwoTargetsSpell(this, AbilityType::Sorcery, GREEN_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new UntappedComparer), new AnyCreatureComparer,
		_T("Your creatures deal damage to a creature an opponent controls"), &CCoordinatedClobberingCard::BeforeResolution);
	pSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting1()->SetSubjectCount(1, 2);
	pSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	pSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	pSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
}

bool CCoordinatedClobberingCard::BeforeResolution(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CCountedCardContainer yours, theirs;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(yours);
	pDoubleAction->GetTargetGroup2().GetCardSubjects(theirs);
	CCard* pTarget = (theirs.GetSize() > 0 && theirs.GetAt(0)->GetZoneId() == ZoneId::Battlefield) ? theirs.GetAt(0) : NULL;
	for (int i = 0; i < yours.GetSize(); ++i)
	{
		CCard* pCreature = yours.GetAt(i);
		if (pCreature->GetZoneId() != ZoneId::Battlefield)
			continue;
		CCardOrientationModifier(TRUE).ApplyTo(pCreature);
		if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreature(pCreature, pTarget, DskGetPower(pCreature));
	}
	return false;
}

//____________________________________________________________________________
//
CDemonicCounselCard::CDemonicCounselCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Demonic Counsel"), CardType::Sorcery, nID)
	, m_DemonFilter(_T("a Demon card"), _T("Demon cards"), new CreatureTypeComparer(CREATURE_TYPE(Demon), false))
{
	// Search your library for a Demon card, reveal it, put it into your hand, then shuffle. Delirium - If there are four or
	// more card types among cards in your graveyard, instead search your library for any card, put it into your hand, then
	// shuffle.
	DskAddGenericSpell(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CDemonicCounselCard::BeforeResolution));
}

bool CDemonicCounselCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (HasDelirium(pController))
		SearchToHand(GetGame(), pController, 1, CCardFilter::GetFilter(_T("cards")));
	else
		SearchToHand(GetGame(), pController, 1, &m_DemonFilter);
	return true;
}

//____________________________________________________________________________
//
CEmergefromtheCocoonCard::CEmergefromtheCocoonCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Emerge from the Cocoon"), CardType::Sorcery, nID)
{
	// Return target creature card from your graveyard to the battlefield. You gain 3 life.
	AddGraveyardSorcery(this, _T("4") WHITE_MANA_TEXT, new CardTypeComparer(CardType::Creature, false),
		&CEmergefromtheCocoonCard::BeforeResolution);
}

bool CEmergefromtheCocoonCard::BeforeResolution(CAbilityAction* pAction)
{
	LciReturnFromGraveyard(pAction->GetAssociatedCard(), pAction->GetController(), FALSE);
	GainLife(this, pAction->GetController(), 3);
	return false;
}

//____________________________________________________________________________
//
CEntertheEnigmaCard::CEntertheEnigmaCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Enter the Enigma"), CardType::Sorcery, nID)
{
	// Target creature can't be blocked this turn. Draw a card.
	AddOneTargetSpell(this, AbilityType::Sorcery, BLUE_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Positive, &CEntertheEnigmaCard::BeforeResolution);
}

bool CEntertheEnigmaCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		PumpCreature(pCard, +0, +0, CreatureKeyword::Unblockable);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CExorciseCard::CExorciseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Exorcise"), CardType::Sorcery, nID)
{
	// Exile target artifact, enchantment, or creature with power 4 or greater.
	AddMoveSorcery(this, _T("1") WHITE_MANA_TEXT,
		new OrCardComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false),
			new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::greater_equal<int>>(4))),
		ZoneId::Exile, MoveType::Others);
}

//____________________________________________________________________________
//
CFinalVengeanceCard::CFinalVengeanceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Final Vengeance"), CardType::Sorcery, nID)
	, m_SacrificeFilter(_T("a creature or enchantment"), _T("creatures or enchantments"),
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false))
{
	// As an additional cost to cast this spell, sacrifice a creature or enchantment. Exile target creature.
	CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, BLACK_MANA_TEXT, new AnyCreatureComparer, ZoneId::Exile, MoveType::Others);
	pSpell->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
}

//____________________________________________________________________________
//
CGrabthePrizeCard::CGrabthePrizeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Grab the Prize"), CardType::Sorcery, nID)
	, m_NonlandFilter(_T("a nonland card"), _T("nonland cards"), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
	, m_LandFilter(_T("a land card"), _T("land cards"), new CardTypeComparer(CardType::_Land, false))
{
	// As an additional cost to cast this spell, discard a card. Draw two cards. If the discarded card wasn't a land card, Grab
	// the Prize deals 2 damage to each opponent. (one spell for each kind of discarded card)
	{
		CGenericSpell* pSpell = DskAddGenericSpell(this, AbilityType::Sorcery, _T("1") RED_MANA_TEXT,
			CAbility::ResolutionStartedCallback(this, &CGrabthePrizeCard::BeforeNonland),
			_T("Discard a nonland card: draw two cards and 2 damage to each opponent. Casts"));
		pSpell->GetCost().AddDiscardCardCost(1, &m_NonlandFilter);
	}
	{
		CGenericSpell* pSpell = DskAddGenericSpell(this, AbilityType::Sorcery, _T("1") RED_MANA_TEXT,
			CAbility::ResolutionStartedCallback(this, &CGrabthePrizeCard::BeforeLand),
			_T("Discard a land card: draw two cards. Casts"));
		pSpell->GetCost().AddDiscardCardCost(1, &m_LandFilter);
	}
}

bool CGrabthePrizeCard::BeforeNonland(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	DamageEachOpponent(this, pAction->GetController(), 2);
	return true;
}

bool CGrabthePrizeCard::BeforeLand(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CLetsPlayaGameCard::CLetsPlayaGameCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Let's Play a Game"), CardType::Sorcery, nID)
{
	// Delirium - Choose one. If there are four or more card types among cards in your graveyard, choose one or more instead.
	// (one spell for each mode, and one more with the three modes for delirium)

	// - Creatures your opponents control get -1/-1 until end of turn.
	DskAddGenericSpell(this, AbilityType::Sorcery, _T("3") BLACK_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CLetsPlayaGameCard::BeforeShrink),
		_T("Creatures your opponents control get -1/-1 until end of turn. Casts"));

	// - Each opponent discards two cards.
	DskAddGenericSpell(this, AbilityType::Sorcery, _T("3") BLACK_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CLetsPlayaGameCard::BeforeDiscard),
		_T("Each opponent discards two cards. Casts"));

	// - Each opponent loses 3 life and you gain 3 life.
	DskAddGenericSpell(this, AbilityType::Sorcery, _T("3") BLACK_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CLetsPlayaGameCard::BeforeDrain),
		_T("Each opponent loses 3 life and you gain 3 life. Casts"));

	// Delirium: the three modes
	CGenericSpell* pSpell = DskAddGenericSpell(this, AbilityType::Sorcery, _T("3") BLACK_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CLetsPlayaGameCard::BeforeAll),
		_T("Delirium - All three modes. Casts"));
	AddPlayableIf(this, pSpell, &CLetsPlayaGameCard::HasDeliriumNow);
}

BOOL CLetsPlayaGameCard::HasDeliriumNow(BOOL bIncludeTricks)
{
	return GetController() && HasDelirium(GetController());
}

bool CLetsPlayaGameCard::BeforeShrink(CAbilityAction* pAction)
{
	PumpOpponentsCreatures(GetGame(), pAction->GetController(), -1, -1);
	return true;
}

bool CLetsPlayaGameCard::BeforeDiscard(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 2);
	return true;
}

bool CLetsPlayaGameCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponentsAndGain(this, pAction->GetController(), 3);
	return true;
}

bool CLetsPlayaGameCard::BeforeAll(CAbilityAction* pAction)
{
	BeforeShrink(pAction);
	BeforeDiscard(pAction);
	BeforeDrain(pAction);
	return true;
}

//____________________________________________________________________________
//
CManifestDreadCard::CManifestDreadCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Manifest Dread"), CardType::Sorcery, nID)
	, m_Dread(this)
{
	// Manifest dread.
	DskAddGenericSpell(this, AbilityType::Sorcery, _T("1") GREEN_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CManifestDreadCard::BeforeResolution));
}

bool CManifestDreadCard::BeforeResolution(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMidnightMayhemCard::CMidnightMayhemCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Midnight Mayhem"), CardType::Sorcery, nID)
{
	// Create three 1/1 red Gremlin creature tokens. Gremlins you control gain menace, lifelink, and haste until end of turn.
	DskAddGenericSpell(this, AbilityType::Sorcery, _T("2") RED_MANA_TEXT WHITE_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CMidnightMayhemCard::BeforeResolution));
}

bool CMidnightMayhemCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreateTokens(GetGame(), pController, DSK_GREMLIN_A_TOKEN_NAME, DSK_GREMLIN_A_TOKEN_ID, 3);

	CCountedCardContainer gremlins;
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature() && CreatureTypeComparer(CREATURE_TYPE(Gremlin), false)(battlefield.GetAt(i)))
			gremlins.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	for (int i = 0; i < gremlins.GetSize(); ++i)
	{
		PumpCreature(gremlins.GetAt(i), +0, +0, CreatureKeyword::CantBeBlockedBy1);
		PumpCreature(gremlins.GetAt(i), +0, +0, CreatureKeyword::Haste);
		GainCardKeyword(gremlins.GetAt(i), CardKeyword::Lifelink);
	}
	return true;
}

//____________________________________________________________________________
//
CMonstrousEmergenceCard::CMonstrousEmergenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Monstrous Emergence"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMonstrousEmergenceCard::OnCreatureSelected))
{
	// As an additional cost to cast this spell, choose a creature you control or reveal a creature card from your hand.
	// Monstrous Emergence deals damage equal to the power of the creature you chose or the card you revealed to target
	// creature. (the creature or card is chosen as the spell resolves)
	AddOneTargetSpell(this, AbilityType::Sorcery, _T("1") GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Negative, &CMonstrousEmergenceCard::BeforeResolution);
}

bool CMonstrousEmergenceCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;

	CPlayer* pController = pAction->GetController();
	std::vector<SelectionEntry> entries;
	ZoneId zones[2] = { ZoneId::Battlefield, ZoneId::Hand };
	for (int z = 0; z < 2; ++z)
	{
		const CCountedCardContainer& cards = pController->GetZoneById(zones[z])->GetCardContainer();
		for (int i = 0; i < cards.GetSize(); ++i)
		{
			CCard* pCard = cards.GetAt(i);
			if (!pCard->GetCardType().IsCreature())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(z == 0 ? _T("Choose %s (power %d)") : _T("Reveal %s (power %d)"),
				(LPCTSTR)pCard->GetCardName(TRUE), DskGetPower(pCard));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)pTarget);
	return false;
}

void CMonstrousEmergenceCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTarget = (CCard*)dwContext1;
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			DealDamageToCreature(this, pTarget, DskGetPower((CCard*)it->dwContext));
}

//____________________________________________________________________________
//
CRiteoftheMothCard::CRiteoftheMothCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rite of the Moth"), CardType::Sorcery, nID)
{
	// Return target creature card from your graveyard to the battlefield with a finality counter on it.
	AddGraveyardSorcery(this, _T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, new CardTypeComparer(CardType::Creature, false),
		&CRiteoftheMothCard::BeforeResolution);

	// Flashback {3}{W}{W}{B}
	SetFlashback(AddGraveyardSorcery(this, _T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT,
		new CardTypeComparer(CardType::Creature, false), &CRiteoftheMothCard::BeforeResolution));
}

bool CRiteoftheMothCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	LciReturnFromGraveyard(pCard, pAction->GetController(), FALSE);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		LciAddFinality(pCard);
	return false;
}

//____________________________________________________________________________
//
CSayItsNameCard::CSayItsNameCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Say Its Name"), CardType::Sorcery, nID)
	, m_ReturnFilter(_T("a creature or land card"), _T("creature or land cards"),
		new CardTypeComparer(CardType::Creature | CardType::_Land, false))
{
	// Mill three cards. Then you may return a creature or land card from your graveyard to your hand.
	DskAddGenericSpell(this, AbilityType::Sorcery, _T("1") GREEN_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CSayItsNameCard::BeforeResolution));

	// Exile this card and two other cards named Say Its Name from your graveyard: Search your graveyard, hand, and/or library
	// for a card named Altanak, the Thrice-Called and put it onto the battlefield. (not implemented)
}

bool CSayItsNameCard::BeforeResolution(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Graveyard, 0, 1, &m_ReturnFilter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CSplitUpCard::CSplitUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Split Up"), CardType::Sorcery, nID)
{
	// Choose one - Destroy all tapped creatures. / Destroy all untapped creatures.
	DskAddGenericSpell(this, AbilityType::Sorcery, _T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CSplitUpCard::BeforeTapped), _T("Destroy all tapped creatures. Casts"));
	DskAddGenericSpell(this, AbilityType::Sorcery, _T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CSplitUpCard::BeforeUntapped), _T("Destroy all untapped creatures. Casts"));
}

bool CSplitUpCard::BeforeTapped(CAbilityAction* pAction)
{
	AndCardComparer comparer(new AnyCreatureComparer, new TappedComparer);
	DestroyAll(GetGame(), comparer);
	return true;
}

bool CSplitUpCard::BeforeUntapped(CAbilityAction* pAction)
{
	AndCardComparer comparer(new AnyCreatureComparer, new UntappedComparer);
	DestroyAll(GetGame(), comparer);
	return true;
}

//____________________________________________________________________________
//
CUndertheSkinCard::CUndertheSkinCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Under the Skin"), CardType::Sorcery, nID)
	, m_Dread(this)
	, m_PermanentFilter(_T("a permanent card"), _T("permanent cards"),
		new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)))
{
	// Manifest dread. You may return a permanent card from your graveyard to your hand.
	DskAddGenericSpell(this, AbilityType::Sorcery, _T("2") GREEN_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CUndertheSkinCard::BeforeResolution));
}

bool CUndertheSkinCard::BeforeResolution(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Graveyard, 0, 1, &m_PermanentFilter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CUnnervingGraspCard::CUnnervingGraspCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unnerving Grasp"), CardType::Sorcery, nID)
	, m_Dread(this)
{
	// Return up to one target nonland permanent to its owner's hand. Manifest dread.
	AddOneTargetSpell(this, AbilityType::Sorcery, _T("2") BLUE_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE, Characteristic::Negative,
		&CUnnervingGraspCard::BeforeResolution);
}

bool CUnnervingGraspCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	m_Dread.ManifestDread(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CValgavothsOnslaughtCard::CValgavothsOnslaughtCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Valgavoth's Onslaught"), CardType::Sorcery, nID)
	, m_Dread(this)
{
	// Manifest dread X times, then put X +1/+1 counters on each of those creatures. ({X}{X}: the extra mana paid is 2X)
	CGenericSpell* pSpell = DskAddGenericSpell(this, AbilityType::Sorcery, GREEN_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CValgavothsOnslaughtCard::BeforeResolution));
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, TRUE);
}

bool CValgavothsOnslaughtCard::BeforeResolution(CAbilityAction* pAction)
{
	int nX = pAction->GetCostConfigEntry().GetExtraValue() / 2;
	if (nX > 0)
		m_Dread.ManifestDread(pAction->GetController(), nX, FALSE, nX);
	return true;
}

//____________________________________________________________________________
//
CVengefulPossessionCard::CVengefulPossessionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Vengeful Possession"), CardType::Sorcery, nID)
{
	// Gain control of target creature until end of turn. Untap it. It gains haste until end of turn. You may discard a card. If
	// you do, draw a card.
	AddOneTargetSpell(this, AbilityType::Sorcery, _T("2") RED_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Negative, &CVengefulPossessionCard::BeforeResolution);
}

bool CVengefulPossessionCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		GainControlUntilEndOfTurn(this, pCard);

	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() < nBefore)
		DrawCards(GetGame(), pController, 1);
	return false;
}

//____________________________________________________________________________
//
CWaltzofRageCard::CWaltzofRageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Waltz of Rage"), CardType::Sorcery, nID)
{
	// Target creature you control deals damage equal to its power to each other creature.
	CTargetSpell* pSpell = AddOneTargetSpell(this, AbilityType::Sorcery, _T("3") RED_MANA_TEXT RED_MANA_TEXT,
		new AnyCreatureComparer, FALSE, Characteristic::Positive, &CWaltzofRageCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();

	// Until end of turn, whenever a creature you control dies, exile the top card of your library. You may play it until the end
	// of your next turn. (not implemented: cards can't be played from exile)
}

bool CWaltzofRageCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pSource = GetFirstCardTarget(pAction);
	if (!pSource)
		return false;

	int nPower = DskGetPower(pSource);
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		const CCountedCardContainer& battlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i) != pSource && battlefield.GetAt(i)->GetCardType().IsCreature())
				creatures.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreature(pSource, creatures.GetAt(i), nPower);
	return false;
}

//____________________________________________________________________________
//
CBetrayersBargainCard::CBetrayersBargainCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Betrayer's Bargain"), CardType::Instant, nID)
	, m_SacrificeFilter(_T("a creature or enchantment"), _T("creatures or enchantments"),
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false))
{
	// As an additional cost to cast this spell, sacrifice a creature or enchantment or pay {2}. Betrayer's Bargain deals 5
	// damage to target creature. If that creature would die this turn, exile it instead. (as Scorching Dragonfire; one spell
	// for each additional cost)
	CTargetSpell* pSpell = AddOneTargetSpell(this, AbilityType::Instant, _T("1") RED_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Negative, &CBetrayersBargainCard::BeforeResolution);
	pSpell->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	pSpell->SetAbilityText(_T("Sacrifice a creature or enchantment. Casts"));

	pSpell = AddOneTargetSpell(this, AbilityType::Instant, _T("3") RED_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Negative, &CBetrayersBargainCard::BeforeResolution);
	pSpell->SetAbilityText(_T("Pay {2}. Casts"));
}

bool CBetrayersBargainCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;

	CReplacementKeywordModifier pModifier;
	pModifier.GetModifier().SetOneTurnOnly(TRUE);
	pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	pModifier.ApplyTo(pTarget);

	DealDamageToCreature(this, pTarget, 5);
	return false;
}

//____________________________________________________________________________
//
CBreakDowntheDoorCard::CBreakDowntheDoorCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Break Down the Door"), CardType::Instant, nID)
	, m_Dread(this)
{
	// Choose one - Exile target artifact. / Exile target enchantment. / Manifest dread.
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("2") GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact, false), ZoneId::Exile, MoveType::Others);
	pSpell->SetAbilityText(_T("Exile target artifact. Casts"));
	pSpell = AddMoveInstant(this, _T("2") GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::_Enchantment, false), ZoneId::Exile, MoveType::Others);
	pSpell->SetAbilityText(_T("Exile target enchantment. Casts"));
	DskAddGenericSpell(this, AbilityType::Instant, _T("2") GREEN_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CBreakDowntheDoorCard::BeforeManifest), _T("Manifest dread. Casts"));
}

bool CBreakDowntheDoorCard::BeforeManifest(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDontMakeaSoundCard::CDontMakeaSoundCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Don't Make a Sound"), CardType::Instant, nID)
{
	// Counter target spell unless its controller pays {2}. (as Mana Leak; if they pay, there's no surveil)
	CCounterSpell* pSpell = AddCounterInstant(this, _T("1") BLUE_MANA_TEXT);
	pSpell->SetCanBeDenied();
	pSpell->GetDenialCost().SetManaCost(_T("2"));
}

//____________________________________________________________________________
//
CDragtotheRootsCard::CDragtotheRootsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Drag to the Roots"), CardType::Instant, nID)
{
	// Destroy target nonland permanent.
	AddMoveInstant(this, _T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), ZoneId::Graveyard, MoveType::Destroy);

	// Delirium - This spell costs {2} less to cast as long as there are four or more card types among cards in your graveyard.
	// (a second spell, as Hour of Revelation)
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, BLACK_MANA_TEXT GREEN_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), ZoneId::Graveyard, MoveType::Destroy);
	pSpell->SetAbilityText(_T("Delirium. Casts"));
	AddPlayableIf(this, pSpell, &CDragtotheRootsCard::HasDeliriumNow);
}

BOOL CDragtotheRootsCard::HasDeliriumNow(BOOL bIncludeTricks)
{
	return GetController() && HasDelirium(GetController());
}

//____________________________________________________________________________
//
CGetOutCard::CGetOutCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Get Out"), CardType::Instant, nID)
{
	// Choose one - Counter target creature or enchantment spell.
	{
		counted_ptr<CCounterSpell> cpSpell(::CreateObject<CCounterSpell>(this, AbilityType::Instant,
			BLUE_MANA_TEXT BLUE_MANA_TEXT, new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false)));
		cpSpell->SetAbilityText(_T("Counter target creature or enchantment spell. Casts"));
		AddSpell(cpSpell.GetPointer());
	}

	// - Return one or two target creatures and/or enchantments you own to your hand. (that you control)
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, BLUE_MANA_TEXT BLUE_MANA_TEXT,
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false), ZoneId::Hand, MoveType::Others);
	pSpell->SetAbilityText(_T("Return one or two creatures and/or enchantments you own to your hand. Casts"));
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting()->SetSubjectCount(1, 2);
	pSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
}

//____________________________________________________________________________
//
CGiveIntoViolenceCard::CGiveIntoViolenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Give In to Violence"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 and gains lifelink until end of turn.
	AddOneTargetSpell(this, AbilityType::Instant, _T("1") BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Positive, &CGiveIntoViolenceCard::BeforeResolution);
}

bool CGiveIntoViolenceCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		PumpCreature(pCard, +2, +2);
		GainCardKeyword(pCard, CardKeyword::Lifelink);
	}
	return false;
}

//____________________________________________________________________________
//
CGlimmerburstCard::CGlimmerburstCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Glimmerburst"), CardType::Instant, nID)
{
	// Draw two cards. Create a 1/1 white Glimmer enchantment creature token.
	DskAddGenericSpell(this, AbilityType::Instant, _T("3") BLUE_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CGlimmerburstCard::BeforeResolution));
}

bool CGlimmerburstCard::BeforeResolution(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	CreateTokens(GetGame(), pAction->GetController(), DSK_GLIMMER_A_TOKEN_NAME, DSK_GLIMMER_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CHorridVigorCard::CHorridVigorCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Horrid Vigor"), CardType::Instant, nID)
{
	// Target creature gains deathtouch and indestructible until end of turn.
	AddOneTargetSpell(this, AbilityType::Instant, _T("1") GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Positive, &CHorridVigorCard::BeforeResolution);
}

bool CHorridVigorCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		GainCardKeyword(pCard, CardKeyword::Deathtouch);
		GainCardKeyword(pCard, CardKeyword::Indestructible);
	}
	return false;
}

//____________________________________________________________________________
//
CImpossibleInfernoCard::CImpossibleInfernoCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Impossible Inferno"), CardType::Instant, nID)
{
	// Impossible Inferno deals 6 damage to target creature.
	AddDamageInstant(this, _T("4") RED_MANA_TEXT, 6, new AnyCreatureComparer, FALSE);

	// Delirium - If there are four or more card types among cards in your graveyard, exile the top card of your library. You may
	// play it until the end of your next turn. (not implemented: cards can't be played from exile)
}

//____________________________________________________________________________
//
CJumpScareCard::CJumpScareCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Jump Scare"), CardType::Instant, nID)
{
	// Until end of turn, target creature gets +2/+2, gains flying, and becomes a Horror enchantment creature in addition to its
	// other types. (it doesn't become a Horror enchantment)
	AddPumpInstant(this, WHITE_MANA_TEXT, 2, 2, CreatureKeyword::Flying);
}

//____________________________________________________________________________
//
CLiveorDieCard::CLiveorDieCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Live or Die"), CardType::Instant, nID)
{
	// Choose one - Return target creature card from your graveyard to the battlefield.
	CTargetSpell* pSpell = AddOneTargetSpell(this, AbilityType::Instant, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT,
		new CardTypeComparer(CardType::Creature, false), FALSE, Characteristic::Positive, &CLiveorDieCard::BeforeReturn);
	pSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	pSpell->SetAbilityText(_T("Return target creature card from your graveyard to the battlefield. Casts"));

	// - Destroy target creature.
	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, new AnyCreatureComparer,
		ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target creature. Casts"));
}

bool CLiveorDieCard::BeforeReturn(CAbilityAction* pAction)
{
	LciReturnFromGraveyard(pAction->GetAssociatedCard(), pAction->GetController(), FALSE);
	return false;
}

//____________________________________________________________________________
//
CPeerPasttheVeilCard::CPeerPasttheVeilCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Peer Past the Veil"), CardType::Instant, nID)
{
	// Discard your hand. Then draw X cards, where X is the number of card types among cards in your graveyard.
	DskAddGenericSpell(this, AbilityType::Instant, _T("2") RED_MANA_TEXT GREEN_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CPeerPasttheVeilCard::BeforeResolution));
}

bool CPeerPasttheVeilCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCountedCardContainer hand;
	for (int i = 0; i < pHand->GetSize(); ++i)
		hand.AddCard(pHand->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < hand.GetSize(); ++i)
		if (hand.GetAt(i)->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard).ApplyTo(hand.GetAt(i));

	int nX = DskCountGraveyardCardTypes(pController);
	if (nX > 0)
		DrawCards(GetGame(), pController, nX);
	return true;
}

//____________________________________________________________________________
//
CSeizedfromSlumberCard::CSeizedfromSlumberCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Seized from Slumber"), CardType::Instant, nID)
{
	// Destroy target creature.
	AddMoveInstant(this, _T("4") WHITE_MANA_TEXT, new AnyCreatureComparer, ZoneId::Graveyard, MoveType::Destroy);

	// This spell costs {3} less to cast if it targets a tapped creature. (a second spell that only targets tapped creatures)
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("1") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new TappedComparer), ZoneId::Graveyard, MoveType::Destroy);
	pSpell->SetAbilityText(_T("Target a tapped creature. Casts"));
}

//____________________________________________________________________________
//
CTurnInsideOutCard::CTurnInsideOutCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Turn Inside Out"), CardType::Instant, nID)
{
	// Target creature gets +3/+0 until end of turn. When it dies this turn, manifest dread. (the manifest dread is not
	// implemented)
	AddPumpInstant(this, RED_MANA_TEXT, 3, 0);
}

//____________________________________________________________________________
//
CTwistRealityCard::CTwistRealityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Twist Reality"), CardType::Instant, nID)
	, m_Dread(this)
{
	// Choose one - Counter target spell. / Manifest dread.
	CCounterSpell* pSpell = AddCounterInstant(this, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT);
	pSpell->SetAbilityText(_T("Counter target spell. Casts"));
	DskAddGenericSpell(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT,
		CAbility::ResolutionStartedCallback(this, &CTwistRealityCard::BeforeManifest), _T("Manifest dread. Casts"));
}

bool CTwistRealityCard::BeforeManifest(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CUntimelyMalfunctionCard::CUntimelyMalfunctionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Untimely Malfunction"), CardType::Instant, nID)
{
	// Choose one - Destroy target artifact.
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("1") RED_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false),
		ZoneId::Graveyard, MoveType::Destroy);
	pSpell->SetAbilityText(_T("Destroy target artifact. Casts"));

	// - Change the target of target spell or ability with a single target. (not implemented)

	// - One or two target creatures can't block this turn.
	CTargetSpell* pCantBlock = AddOneTargetSpell(this, AbilityType::Instant, _T("1") RED_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Negative, &CUntimelyMalfunctionCard::BeforeCantBlock);
	pCantBlock->GetTargeting()->SetSubjectCount(1, 2);
	pCantBlock->SetAbilityText(_T("One or two target creatures can't block this turn. Casts"));
}

bool CUntimelyMalfunctionCard::BeforeCantBlock(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(cards.GetAt(i), +0, +0, CreatureKeyword::CantBlock);
	return false;
}

//____________________________________________________________________________
//
CUnwantedRemakeCard::CUnwantedRemakeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unwanted Remake"), CardType::Instant, nID)
	, m_Dread(this)
{
	// Destroy target creature. Its controller manifests dread.
	AddOneTargetSpell(this, AbilityType::Instant, WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Negative, &CUnwantedRemakeCard::BeforeResolution);
}

bool CUnwantedRemakeCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;
	CPlayer* pController = pCard->GetController();
	DestroyPermanent(pCard, pAction->GetController());
	m_Dread.ManifestDread(pController);
	return false;
}

//____________________________________________________________________________
//
CVanishfromSightCard::CVanishfromSightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Vanish from Sight"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CVanishfromSightCard::OnPlaceSelected))
{
	// Target nonland permanent's owner puts it on their choice of the top or bottom of their library. Surveil 1.
	AddOneTargetSpell(this, AbilityType::Instant, _T("3") BLUE_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE, Characteristic::Negative,
		&CVanishfromSightCard::BeforeResolution);
}

bool CVanishfromSightCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		std::vector<SelectionEntry> entries;
		LPCTSTR texts[2] = { _T("Put %s on the top of your library"), _T("Put %s on the bottom of your library") };
		for (int i = 0; i < 2; ++i)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)i;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(texts[i], (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pCard->GetOwner(), (DWORD)pCard);
	}
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

void CVanishfromSightCard::OnPlaceSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	BOOL bTop = TRUE;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			bTop = ((int)it->dwContext == 0);
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others);
	pModifier.SetToTop(bTop);
	pModifier.ApplyTo(pCard);
}

//____________________________________________________________________________
//
CViolentUrgeCard::CViolentUrgeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Violent Urge"), CardType::Instant, nID)
{
	// Target creature gets +1/+0 and gains first strike until end of turn. Delirium - If there are four or more card types
	// among cards in your graveyard, that creature gains double strike until end of turn.
	AddOneTargetSpell(this, AbilityType::Instant, RED_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Positive, &CViolentUrgeCard::BeforeResolution);
}

bool CViolentUrgeCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;
	PumpCreature(pCard, +1, +0, CreatureKeyword::FirstStrike);
	if (HasDelirium(pAction->GetController()))
		PumpCreature(pCard, +0, +0, CreatureKeyword::DoubleStrike);
	return false;
}

//____________________________________________________________________________
//
CWintersInterventionCard::CWintersInterventionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Winter's Intervention"), CardType::Instant, nID)
{
	// Winter's Intervention deals 2 damage to target creature. You gain 2 life.
	AddOneTargetSpell(this, AbilityType::Instant, _T("1") BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Negative, &CWintersInterventionCard::BeforeResolution);
}

bool CWintersInterventionCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		DealDamageToCreature(this, pCard, 2);
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CWitheringTormentCard::CWitheringTormentCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Withering Torment"), CardType::Instant, nID)
{
	// Destroy target creature or enchantment. You lose 2 life.
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("2") BLACK_MANA_TEXT,
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false), ZoneId::Graveyard, MoveType::Destroy);
	pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWitheringTormentCard::BeforeResolution));
}

bool CWitheringTormentCard::BeforeResolution(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Duskmourn: House of Horror (DSK): Vehicles

#define DSK_HEDGE_SHREDDER_VEHICLE_NAME				_T("Hedge Shredder (Vehicle)")
#define DSK_HEDGE_SHREDDER_VEHICLE_ID				64245
#define DSK_UNIDENTIFIED_HOVERSHIP_VEHICLE_NAME		_T("Unidentified Hovership (Vehicle)")
#define DSK_UNIDENTIFIED_HOVERSHIP_VEHICLE_ID		64246

//____________________________________________________________________________
//
CHedgeShredderCard::CHedgeShredderCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Hedge Shredder"), CardType::Artifact, nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// Whenever this Vehicle attacks, you may mill two cards. (as Mobile Homestead in Outlaws of Thunder Junction)
	{
		counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
		cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Optional);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &CHedgeShredderCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHedgeShredderCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever one or more land cards are put into your graveyard from your library, put them onto the battlefield tapped.
	// (one trigger for each land card, as Undead Alchemist in Innistrad)
	{
		typedef
			TTriggeredAbility< CTriggeredMoveCardAbility, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(
			::CreateObject<TriggeredAbility>(this, ZoneId::Library, ZoneId::Graveyard));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);

		cpAbility->GetMoveCardModifier().SetMoveType(MoveType::Others);
		cpAbility->GetMoveCardModifier().SetFromZone(ZoneId::Graveyard);
		cpAbility->GetMoveCardModifier().SetToZone(ZoneId::Battlefield);
		cpAbility->GetMoveCardModifier().SetToOwnersZone(TRUE);
		cpAbility->GetMoveCardModifier().SetTapped(TRUE);
		cpAbility->AddAbilityTag(AbilityTag(ZoneId::Graveyard, ZoneId::Battlefield));

		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHedgeShredderCard::SetLandContext));
		AddAbility(cpAbility.GetPointer());
	}

	// Crew 1
	m_Crew.AddCrewAbility(1, DSK_HEDGE_SHREDDER_VEHICLE_NAME, DSK_HEDGE_SHREDDER_VEHICLE_ID);
}

bool CHedgeShredderCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return LciIsVehicleAttacking(this, pCreature);
}

bool CHedgeShredderCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return true;
}

bool CHedgeShredderCard::SetLandContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	// Only while this Vehicle is on the battlefield
	if (GetZoneId() != ZoneId::Battlefield)
		return false;
	triggerContext.m_pCard = pCard;
	return true;
}

//____________________________________________________________________________
//
CUnidentifiedHovershipCard::CUnidentifiedHovershipCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Unidentified Hovership"), CardType::Artifact, nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
	, m_Dread(this)
	, m_pExiledOwner(NULL)
{
	// Flying (the creature token of the Vehicle)

	// When this Vehicle enters, exile up to one target creature with toughness 5 or less.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CUnidentifiedHovershipCard::BeforeExile, true, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new CreatureToughnessComparer<std::less_equal<int>>(5));

	// When this Vehicle leaves the battlefield, the exiled card's owner manifests dread.
	AddLeaveTrigger(this, &CUnidentifiedHovershipCard::BeforeLeave);

	// Crew 1
	m_Crew.AddCrewAbility(1, DSK_UNIDENTIFIED_HOVERSHIP_VEHICLE_NAME, DSK_UNIDENTIFIED_HOVERSHIP_VEHICLE_ID);
}

bool CUnidentifiedHovershipCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CPlayer* pOwner = pCard->GetOwner();
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			m_pExiledOwner = pOwner;
	}
	return false;
}

bool CUnidentifiedHovershipCard::BeforeLeave(CAbilityAction* pAction)
{
	CPlayer* pOwner = m_pExiledOwner;
	m_pExiledOwner = NULL;
	if (pOwner)
		m_Dread.ManifestDread(pOwner);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Duskmourn: House of Horror (DSK): white creatures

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

//____________________________________________________________________________
//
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
CAcrobaticCheerleaderCard::CAcrobaticCheerleaderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Acrobatic Cheerleader"), CardType::Creature, CREATURE_TYPE2(Human, Survivor), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_bTriggered(FALSE)
{
	// Survival - At the beginning of your second main phase, if this creature is tapped, put a flying counter on it. This
	// ability triggers only once.
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CAcrobaticCheerleaderCard::SetSurvivalContext,
		&CAcrobaticCheerleaderCard::BeforeSurvival);
}

bool CAcrobaticCheerleaderCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !m_bTriggered && DskIsSurvival(this);
}

bool CAcrobaticCheerleaderCard::BeforeSurvival(CAbilityAction* pAction)
{
	m_bTriggered = TRUE;
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(FLYING_COUNTER, +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CCultHealerCard::CCultHealerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cult Healer"), CardType::Creature, CREATURE_TYPE2(Human, Doctor), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, this creature gains lifelink
	// until end of turn.
	DskAddEerieTrigger(this, &CCultHealerCard::BeforeEerie);
}

bool CCultHealerCard::BeforeEerie(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GainCardKeyword(this, CardKeyword::Lifelink);
	return true;
}

//____________________________________________________________________________
//
CEnduringInnocenceCard::CEnduringInnocenceCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Enduring Innocence"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Creature(this, DSK_ENDURING_INNOCENCE_TOKEN_NAME, DSK_ENDURING_INNOCENCE_TOKEN_ID)
	, m_nLastTurn(-1)
{
	// Enchantment Creature - Sheep Glimmer 2/1 with lifelink (the IsAlsoA token, CDskEnchantmentCreatureSupport)

	// Whenever one or more other creatures you control with power 2 or less enter, draw a card. This ability triggers only once
	// each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEnduringInnocenceCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEnduringInnocenceCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());

	// When Enduring Innocence dies, if it was a creature, return it to the battlefield under its owner's control. It's an
	// enchantment. (It's not a creature.)
	m_Creature.AddEnduring();
}

bool CEnduringInnocenceCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetZoneId() != ZoneId::Battlefield || pCard == GetIsAlsoA() || !MkmIsAnotherSmallCreature(this, pCard))
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nLastTurn == nTurn)
		return false;
	m_nLastTurn = nTurn;
	return true;
}

bool CEnduringInnocenceCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFearofAbductionCard::CFearofAbductionCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Fear of Abduction"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(5), Life(5))
{
	// As an additional cost to cast this spell, exile a creature you control.
	GetSpells().GetAt(0)->GetCost().AddExileCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	GetSpells().GetAt(0)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFearofAbductionCard::OnCast));

	// When this creature enters, exile target creature an opponent controls.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CFearofAbductionCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// When this creature leaves the battlefield, put each card exiled with it into its owner's hand.
	AddLeaveTrigger(this, &CFearofAbductionCard::BeforeReturn);
}

bool CFearofAbductionCard::OnCast(CAbilityAction* pAction)
{
	// The creature exiled to cast it is also exiled with it
	const CCountedCardContainer* pCards = pAction->GetCostConfigEntry().GetExileCards();
	if (pCards)
		for (int i = 0; i < pCards->GetSize(); ++i)
			if (!pCards->GetAt(i)->GetCardType().IsToken())
				m_Exiled.AddCard(pCards->GetAt(i), CardPlacement::Top);
	return true;
}

bool CFearofAbductionCard::BeforeExile(CAbilityAction* pAction)
{
	ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CFearofAbductionCard::BeforeReturn(CAbilityAction* pAction)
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
CFearofImmobilityCard::CFearofImmobilityCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fear of Immobility"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, tap up to one target creature. If an opponent controls that creature, put a stun counter on it.
	AddEnterTargetTrigger(this, &CFearofImmobilityCard::BeforeTap, true, Characteristic::Negative);
}

bool CFearofImmobilityCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCardOrientationModifier(TRUE).ApplyTo(pCard);
	if (pCard->GetController() != pAction->GetController())
		CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CFearofSurveillanceCard::CFearofSurveillanceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fear of Surveillance"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature attacks, surveil 1.
	AddSelfAttackTrigger(this, &CFearofSurveillanceCard::BeforeSurveil);
}

bool CFearofSurveillanceCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFriendlyGhostCard::CFriendlyGhostCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Friendly Ghost"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(4))
{
	// When this creature enters, target creature gets +2/+4 until end of turn.
	AddEnterTargetTrigger(this, &CFriendlyGhostCard::BeforePump, false, Characteristic::Positive);
}

bool CFriendlyGhostCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, +2, +4);
	return false;
}

//____________________________________________________________________________
//
CGhostlyDancersCard::CGhostlyDancersCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Ghostly Dancers"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGhostlyDancersCard::OnChosen))
{
	// When this creature enters, return an enchantment card from your graveyard to your hand or unlock a locked door of a Room
	// you control.
	AddEnterTrigger(this, &CGhostlyDancersCard::BeforeChoose);

	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, create a 3/1 white Spirit
	// creature token with flying.
	DskAddEerieTrigger(this, &CGhostlyDancersCard::BeforeEerie);
}

bool CGhostlyDancersCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	m_Choices.clear();
	std::vector<SelectionEntry> entries;

	CardTypeComparer enchantments(CardType::_Enchantment, false);
	const CCountedCardContainer& graveyard = pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer();
	for (int i = 0; i < graveyard.GetSize(); ++i)
	{
		CCard* pCard = graveyard.GetAt(i);
		if (!enchantments(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)m_Choices.size();
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s to your hand"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
		m_Choices.push_back(std::make_pair(pCard, -1));
	}

	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CDskRoomBase* pRoom = dynamic_cast<CDskRoomBase*>(battlefield.GetAt(i));
		if (!pRoom)
			continue;
		for (int nDoor = 0; nDoor < 2; ++nDoor)
			if (!pRoom->IsUnlocked(nDoor))
			{
				SelectionEntry entry;
				entry.dwContext = (DWORD)m_Choices.size();
				entry.cpAssociatedCard = pRoom;
				entry.strText.Format(nDoor == 0 ? _T("Unlock the left door of %s") : _T("Unlock the right door of %s"),
					(LPCTSTR)pRoom->GetCardName(TRUE));
				entries.push_back(entry);
				m_Choices.push_back(std::make_pair((CCard*)pRoom, nDoor));
			}
	}

	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CGhostlyDancersCard::OnChosen(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || (size_t)it->dwContext >= m_Choices.size())
			continue;
		CCard* pCard = m_Choices[it->dwContext].first;
		int nDoor = m_Choices[it->dwContext].second;
		if (nDoor < 0)
		{
			if (pCard->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		}
		else
		{
			CDskRoomBase* pRoom = dynamic_cast<CDskRoomBase*>(pCard);
			if (pRoom && pRoom->GetZoneId() == ZoneId::Battlefield && !pRoom->IsUnlocked(nDoor))
				pRoom->Unlock(nDoor, TRUE);
		}
	}
	m_Choices.clear();
}

bool CGhostlyDancersCard::BeforeEerie(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_SPIRIT_AO_TOKEN_NAME, DSK_SPIRIT_AO_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CGlimmerSeekerCard::CGlimmerSeekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Glimmer Seeker"), CardType::Creature, CREATURE_TYPE2(Human, Survivor), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Survival - At the beginning of your second main phase, if this creature is tapped, draw a card if you control a Glimmer
	// creature. If you don't control a Glimmer creature, create a 1/1 white Glimmer enchantment creature token.
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CGlimmerSeekerCard::SetSurvivalContext,
		&CGlimmerSeekerCard::BeforeSurvival);
}

bool CGlimmerSeekerCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return DskIsSurvival(this);
}

bool CGlimmerSeekerCard::BeforeSurvival(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (DskControlsGlimmer(pController))
		DrawCards(GetGame(), pController, 1);
	else
		CreateTokens(GetGame(), pController, DSK_GLIMMER_A_TOKEN_NAME, DSK_GLIMMER_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CHardenedEscortCard::CHardenedEscortCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hardened Escort"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(4))
{
	// Whenever this creature attacks, another target creature you control gets +1/+0 and gains indestructible until end of turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CHardenedEscortCard::BeforePump, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
}

bool CHardenedEscortCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(pCard, +1, +0);
		GainCardKeyword(pCard, CardKeyword::Indestructible);
	}
	return false;
}

//____________________________________________________________________________
//
CLionheartGlimmerCard::CLionheartGlimmerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lionheart Glimmer"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Cat, Glimmer), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(5))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// Whenever you attack, creatures you control get +1/+1 until end of turn.
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CLionheartGlimmerCard::SetAttackContext,
		&CLionheartGlimmerCard::BeforePump);
}

bool CLionheartGlimmerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController() && BlbIsAttacking(GetController());
}

bool CLionheartGlimmerCard::BeforePump(CAbilityAction* pAction)
{
	PumpYourCreatures(pAction->GetController(), +1, +1);
	return true;
}

//____________________________________________________________________________
//
CLivingPhoneCard::CLivingPhoneCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Living Phone"), CardType::_ArtifactCreature, CREATURE_TYPE(Toy), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(1))
	, m_SmallFilter(_T("a creature card with power 2 or less"), _T("creature cards with power 2 or less"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new CreaturePowerComparer<std::less_equal<int>>(2)))
{
	// When this creature dies, look at the top five cards of your library. You may reveal a creature card with power 2 or less
	// from among them and put it into your hand. Put the rest on the bottom of your library in a random order. (in any order)
	AddDiesTrigger(this, &CLivingPhoneCard::BeforeLook);
}

bool CLivingPhoneCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 5, 0, 1, &m_SmallFilter);
	return true;
}

//____________________________________________________________________________
//
COptimisticScavengerCard::COptimisticScavengerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Optimistic Scavenger"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, put a +1/+1 counter on target
	// creature.
	DskAddEerieTargetTrigger(this, &COptimisticScavengerCard::BeforeCounter, Characteristic::Positive);
}

bool COptimisticScavengerCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
COrphansoftheWheatCard::COrphansoftheWheatCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Orphans of the Wheat"), CardType::Creature, CREATURE_TYPE(Human), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &COrphansoftheWheatCard::OnSelected))
{
	// Whenever this creature attacks, tap any number of untapped creatures you control. This creature gets +1/+1 until end of
	// turn for each creature tapped this way.
	AddSelfAttackTrigger(this, &COrphansoftheWheatCard::BeforeTap);
}

bool COrphansoftheWheatCard::BeforeTap(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<SelectionEntry> entries;
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCard* pCard = battlefield.GetAt(i);
		if (!pCard->GetCardType().IsCreature() || pCard->GetOrientation()->IsTapped())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Tap %s"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pController);
	return true;
}

void COrphansoftheWheatCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nTapped = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Battlefield || pCard->GetOrientation()->IsTapped())
			continue;
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
		++nTapped;
	}
	if (nTapped > 0 && GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, nTapped, nTapped);
}

//____________________________________________________________________________
//
COverlordoftheMistmoorsCard::COverlordoftheMistmoorsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Overlord of the Mistmoors"), CardType::GlobalEnchantment, nID,
		_T("5") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Creature(this, DSK_OVERLORD_MISTMOORS_TOKEN_NAME, DSK_OVERLORD_MISTMOORS_TOKEN_ID)
{
	// Enchantment Creature - Avatar Horror 6/6 (the IsAlsoA token, CDskEnchantmentCreatureSupport)

	// Impending 4-{2}{W}{W}
	m_Creature.AddImpending(4, _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT);

	// Whenever this permanent enters or attacks, create two 2/1 white Insect creature tokens with flying.
	AddEnterTrigger(this, &COverlordoftheMistmoorsCard::BeforeInsects);

	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &COverlordoftheMistmoorsCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COverlordoftheMistmoorsCard::BeforeInsects));
	AddAbility(cpAbility.GetPointer());
}

bool COverlordoftheMistmoorsCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	// (the attacking creature is its IsAlsoA token, as a crewed Vehicle)
	return LciIsVehicleAttacking(this, pCreature);
}

bool COverlordoftheMistmoorsCard::BeforeInsects(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_INSECT_AB_TOKEN_NAME, DSK_INSECT_AB_TOKEN_ID, 2);
	return true;
}

//____________________________________________________________________________
//
CPatchedPlaythingCard::CPatchedPlaythingCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Patched Plaything"), CardType::_ArtifactCreature, CREATURE_TYPE(Toy), nID,
		_T("2") WHITE_MANA_TEXT, Power(4), Life(3))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CPatchedPlaythingCard::OnZoneChanged))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// This creature enters with two -1/-1 counters on it if you cast it from your hand. (as the kicker counters of Dominaria:
	// cast, from the stack)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

void CPatchedPlaythingCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Stack && pToZone->GetZoneId() == ZoneId::Battlefield && moveType == MoveType::Cast)
		CCardCounterModifier(_T("-1/-1"), 2).ApplyTo(this);
}

//____________________________________________________________________________
//
CPossessedGoatCard::CPossessedGoatCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Possessed Goat"), CardType::Creature, CREATURE_TYPE(Goat), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
	, m_bActivated(FALSE)
{
	// {3}, Discard a card: Put three +1/+1 counters on this creature and it becomes a black Demon in addition to its other colors
	// and types. Activate only once. (it doesn't become a black Demon)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPossessedGoatCard::BeforeCounters));
	AddPlayableIf(this, cpAbility.GetPointer(), &CPossessedGoatCard::CanActivate);
	AddAbility(cpAbility.GetPointer());
}

BOOL CPossessedGoatCard::CanActivate(BOOL bIncludeTricks)
{
	return !m_bActivated;
}

bool CPossessedGoatCard::BeforeCounters(CAbilityAction* pAction)
{
	m_bActivated = TRUE;
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 3);
	return true;
}

//____________________________________________________________________________
//
CReluctantRoleModelCard::CReluctantRoleModelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reluctant Role Model"), CardType::Creature, CREATURE_TYPE2(Human, Survivor), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CReluctantRoleModelCard::OnCounterSelected))
{
	// Survival - At the beginning of your second main phase, if this creature is tapped, put a flying, lifelink, or +1/+1
	// counter on it.
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CReluctantRoleModelCard::SetSurvivalContext,
		&CReluctantRoleModelCard::BeforeSurvival);

	// Whenever this creature or another creature you control dies, if it had counters on it, put those counters on up to one
	// target creature. (not implemented: the counters are gone when the creature dies)
}

bool CReluctantRoleModelCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return DskIsSurvival(this);
}

bool CReluctantRoleModelCard::BeforeSurvival(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	LPCTSTR texts[3] = { _T("Put a flying counter on it"), _T("Put a lifelink counter on it"), _T("Put a +1/+1 counter on it") };
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CReluctantRoleModelCard::OnCounterSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	LPCTSTR counters[3] = { FLYING_COUNTER, LIFELINK_COUNTER, _T("+1/+1") };
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext < 3 && GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(counters[it->dwContext], +1).ApplyTo(this);
}

//____________________________________________________________________________
//
CSavioroftheSmallCard::CSavioroftheSmallCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Savior of the Small"), CardType::Creature, CREATURE_TYPE2(Kor, Survivor), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// Survival - At the beginning of your second main phase, if this creature is tapped, return target creature card with mana
	// value 3 or less from your graveyard to your hand.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::MainPhaseStep, &CSavioroftheSmallCard::SetSurvivalContext,
		&CSavioroftheSmallCard::BeforeReturn, Characteristic::Positive);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(3));
}

bool CSavioroftheSmallCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return DskIsSurvival(this);
}

bool CSavioroftheSmallCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CShepherdingSpiritsCard::CShepherdingSpiritsCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Shepherding Spirits"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(5))
{
	// Plainscycling {2}
	AddTypeCycling(this, _T("2"), _T("Plains"));
}

//____________________________________________________________________________
//
CSplitskinDollCard::CSplitskinDollCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Splitskin Doll"), CardType::_ArtifactCreature, CREATURE_TYPE(Toy), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, draw a card. Then discard a card unless you control another creature with power 2 or less.
	AddEnterTrigger(this, &CSplitskinDollCard::BeforeDraw);
}

bool CSplitskinDollCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);

	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (MkmIsAnotherSmallCreature(this, battlefield.GetAt(i)))
			return true;
	DiscardCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CTheWanderingRescuerCard::CTheWanderingRescuerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("The Wandering Rescuer"), CardType::_LegendaryCreature, CREATURE_TYPE3(Human, Samurai, Noble), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(4))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Convoke
	AddPermanentConvoke(this, 3, WHITE_MANA_TEXT WHITE_MANA_TEXT);

	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Other tapped creatures you control have hexproof. (as Drogskol Captain in Dark Ascension)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new NegateCardComparer(new SpecificCardComparer(this)),
			Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->GetEnchantmentCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetEnchantmentCardFilter().AddComparer(new TappedComparer);
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CTobyBeastieBefrienderCard::CTobyBeastieBefrienderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Toby, Beastie Befriender"), CardType::_LegendaryCreature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// When Toby enters, create a 4/4 white Beast creature token with "This token can't attack or block alone." (the token
	// can attack and block alone)
	AddEnterTrigger(this, &CTobyBeastieBefrienderCard::BeforeBeast);

	// As long as you control four or more creature tokens, creature tokens you control have flying. (as AddDinosaurKeyword)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Token, false)),
			Power(+0), Life(+0), CreatureKeyword::Flying));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::Token, false));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(4);
	AddAbility(cpAbility.GetPointer());
}

bool CTobyBeastieBefrienderCard::BeforeBeast(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_BEAST_AD_TOKEN_NAME, DSK_BEAST_AD_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CUnsettlingTwinsCard::CUnsettlingTwinsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unsettling Twins"), CardType::Creature, CREATURE_TYPE(Human), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Dread(this)
{
	// When this creature enters, manifest dread.
	AddEnterTrigger(this, &CUnsettlingTwinsCard::BeforeManifest);
}

bool CUnsettlingTwinsCard::BeforeManifest(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CVeteranSurvivorCard::CVeteranSurvivorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Veteran Survivor"), CardType::Creature, CREATURE_TYPE2(Human, Survivor), nID,
		WHITE_MANA_TEXT, Power(2), Life(1))
	, m_nExiled(0)
{
	// Survival - At the beginning of your second main phase, if this creature is tapped, exile up to one target card from a
	// graveyard.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::MainPhaseStep));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTargeting().SetIncludePlayers(FALSE);
		cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new TrueCardComparer);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVeteranSurvivorCard::SetSurvivalContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVeteranSurvivorCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// As long as there are three or more cards exiled with this creature, it gets +3/+3 and has hexproof.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new DskMinCountComparer(&m_nExiled, 3)),
				Power(+3), Life(+3), CreatureKeyword::Null));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CVeteranSurvivorCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return DskIsSurvival(this);
}

bool CVeteranSurvivorCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	// (counted before the move, so that the bonus is checked again when the card moves)
	++m_nExiled;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Exile)
		--m_nExiled;
	return false;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Duskmourn: House of Horror (DSK): green creatures

#define DSK_SPIDER_H_TOKEN_NAME		_T("Spider (H)")
#define DSK_SPIDER_H_TOKEN_ID		55330
#define DSK_EVERYWHERE_TOKEN_NAME	_T("Everywhere")
#define DSK_EVERYWHERE_TOKEN_ID		55331

#define DSK_OVERLORD_HAUNTWOODS_TOKEN_NAME	_T("Overlord of the Hauntwoods (Overlord)")
#define DSK_OVERLORD_HAUNTWOODS_TOKEN_ID	64249
#define DSK_ENDURING_VITALITY_TOKEN_NAME	_T("Enduring Vitality (Enduring)")
#define DSK_ENDURING_VITALITY_TOKEN_ID		64250

#define DSK_NEST_COUNTER	_T("nest counter")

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

//____________________________________________________________________________
//
CAltanaktheThriceCalledCard::CAltanaktheThriceCalledCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Altanak, the Thrice-Called"), CardType::_LegendaryCreature, CREATURE_TYPE2(Insect, Beast), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(9), Life(9))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever Altanak becomes the target of a spell or ability an opponent controls, draw a card. (as Pawpatch Recruit in
	// Bloomburrow)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
							   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, FALSE));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAltanaktheThriceCalledCard::SetTargetedContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAltanaktheThriceCalledCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{G}, Discard this card: Return target land card from your graveyard to the battlefield tapped. (as the Channel
	// abilities of Kamigawa)
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetChannelAbility(this, _T("1") GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::_Land, false), Characteristic::Positive,
		_T("Return target land card from your graveyard to the battlefield tapped"), &CAltanaktheThriceCalledCard::BeforeReturnLand);
	pAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	pAbility->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CAltanaktheThriceCalledCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard,
	CPlayer* pByPlayer) const
{
	return pCard == this && GetZoneId() == ZoneId::Battlefield && pByPlayer && pByPlayer != GetController();
}

bool CAltanaktheThriceCalledCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CAltanaktheThriceCalledCard::BeforeReturnLand(CAbilityAction* pAction)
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
CAnthropedeCard::CAnthropedeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Anthropede"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(4))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, you may discard a card or pay {2}. When you do, destroy target Room. (an optional trigger with
	// the target Room: discard a card to destroy it; there's no option to pay {2})
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CAnthropedeCard::BeforeDiscard, true, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new DskRoomComparer);
}

bool CAnthropedeCard::BeforeDiscard(CAbilityAction* pAction)
{
	CCard* pRoom = pAction->GetAssociatedCard();
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	if (nBefore == 0)
		return false;
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() < nBefore && pRoom && pRoom->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pRoom, pController);
	return false;
}

//____________________________________________________________________________
//
CBalustradeWurmCard::CBalustradeWurmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Balustrade Wurm"), CardType::Creature, CREATURE_TYPE(Wurm), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(5))
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Delirium - {2}{G}{G}: Return this card from your graveyard to the battlefield with a finality counter on it. Activate only
	// if there are four or more card types among cards in your graveyard and only as a sorcery. (as Unearth)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->SetGraveyardOnly();
	cpAbility->SetAbilityText(_T("Delirium - Return this card to the battlefield with a finality counter"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBalustradeWurmCard::BeforeReturn));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	AddPlayableIf(this, cpAbility.GetPointer(), &CBalustradeWurmCard::HasDeliriumNow);
	AddAbility(cpAbility.GetPointer());
}

BOOL CBalustradeWurmCard::HasDeliriumNow(BOOL bIncludeTricks)
{
	return GetController() && HasDelirium(GetController());
}

bool CBalustradeWurmCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return true;
	LciReturnFromGraveyard(this, pAction->GetController(), FALSE);
	if (GetZoneId() == ZoneId::Battlefield)
		LciAddFinality(this);
	return true;
}

//____________________________________________________________________________
//
CBashfulBeastieCard::CBashfulBeastieCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bashful Beastie"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("4") GREEN_MANA_TEXT, Power(5), Life(4))
	, m_Dread(this)
{
	// When this creature dies, manifest dread.
	AddDiesTrigger(this, &CBashfulBeastieCard::BeforeManifest);
}

bool CBashfulBeastieCard::BeforeManifest(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCautiousSurvivorCard::CCautiousSurvivorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cautious Survivor"), CardType::Creature, CREATURE_TYPE2(Elf, Survivor), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Survival - At the beginning of your second main phase, if this creature is tapped, you gain 2 life.
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CCautiousSurvivorCard::SetSurvivalContext,
		&CCautiousSurvivorCard::BeforeSurvival);
}

bool CCautiousSurvivorCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return DskIsSurvival(this);
}

bool CCautiousSurvivorCard::BeforeSurvival(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CCryptidInspectorCard::CCryptidInspectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cryptid Inspector"), CardType::Creature, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever a face-down permanent you control enters ...
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new DskFaceDownComparer);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCryptidInspectorCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// ... and whenever this creature or another permanent you control is turned face up, put a +1/+1 counter on this creature.
	// (as Growing Dread)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetTriggerIndex(UNMORPH_TRIGGER_ID);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
		cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCryptidInspectorCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCryptidInspectorCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CDefiantSurvivorCard::CDefiantSurvivorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Defiant Survivor"), CardType::Creature, CREATURE_TYPE2(Human, Survivor), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
	, m_Dread(this)
{
	// Survival - At the beginning of your second main phase, if this creature is tapped, manifest dread.
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CDefiantSurvivorCard::SetSurvivalContext,
		&CDefiantSurvivorCard::BeforeSurvival);
}

bool CDefiantSurvivorCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return DskIsSurvival(this);
}

bool CDefiantSurvivorCard::BeforeSurvival(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CEnduringVitalityCard::CEnduringVitalityCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Enduring Vitality"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Creature(this, DSK_ENDURING_VITALITY_TOKEN_NAME, DSK_ENDURING_VITALITY_TOKEN_ID)
{
	// Enchantment Creature - Elk Glimmer 3/3 with vigilance (the IsAlsoA token, CDskEnchantmentCreatureSupport)

	// Creatures you control have "{T}: Add one mana of any color." (not implemented: mana abilities can't be granted)

	// When Enduring Vitality dies, if it was a creature, return it to the battlefield under its owner's control. It's an
	// enchantment. (It's not a creature.)
	m_Creature.AddEnduring();
}

//____________________________________________________________________________
//
CFearofExposureCard::CFearofExposureCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fear of Exposure"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("2") GREEN_MANA_TEXT, Power(5), Life(4))
	, m_TapFilter(_T("an untapped creature or land you control"), _T("untapped creatures and/or lands you control"),
		new CardTypeComparer(CardType::Creature | CardType::_Land, false))
{
	// As an additional cost to cast this spell, tap two untapped creatures and/or lands you control.
	GetSpells().GetAt(0)->GetCost().AddTapCardCost(2, &m_TapFilter);

	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CFleshBurrowerCard::CFleshBurrowerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Flesh Burrower"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever this creature attacks, another target creature you control gains deathtouch until end of turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CFleshBurrowerCard::BeforeDeathtouch, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
}

bool CFleshBurrowerCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		GainCardKeyword(pCard, CardKeyword::Deathtouch);
	return false;
}

//____________________________________________________________________________
//
CGraspingLongneckCard::CGraspingLongneckCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grasping Longneck"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Horror), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(2))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature dies, you gain 2 life.
	AddDiesTrigger(this, &CGraspingLongneckCard::BeforeGain);
}

bool CGraspingLongneckCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CHauntwoodsShriekerCard::CHauntwoodsShriekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hauntwoods Shrieker"), CardType::Creature, CREATURE_TYPE2(Beast, Mutant), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Dread(this)
{
	// Whenever this creature attacks, manifest dread.
	AddSelfAttackTrigger(this, &CHauntwoodsShriekerCard::BeforeManifest);

	// {1}{G}: Reveal target face-down permanent. If it's a creature card, you may turn it face up. (it's turned face up)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") GREEN_MANA_TEXT, new DskFaceDownComparer, FALSE));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHauntwoodsShriekerCard::BeforeReveal));
	AddAbility(cpAbility.GetPointer());
}

bool CHauntwoodsShriekerCard::BeforeManifest(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

bool CHauntwoodsShriekerCard::BeforeReveal(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard && CCloakSupport::IsFaceDown(pCard) && CCloakSupport::CanTurnFaceUp(pCard))
		CCloakSupport::TurnFaceUp(pCard);
	return false;
}

//____________________________________________________________________________
//
CHouseCartographerCard::CHouseCartographerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("House Cartographer"), CardType::Creature, CREATURE_TYPE3(Human, Scout, Survivor), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Survival - At the beginning of your second main phase, if this creature is tapped, reveal cards from the top of your
	// library until you reveal a land card. Put that card into your hand and the rest on the bottom of your library in a random
	// order.
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CHouseCartographerCard::SetSurvivalContext,
		&CHouseCartographerCard::BeforeSurvival);
}

bool CHouseCartographerCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return DskIsSurvival(this);
}

bool CHouseCartographerCard::BeforeSurvival(CAbilityAction* pAction)
{
	RevealUntilToHand(pAction->GetController(), CardTypeComparer(CardType::_Land, false));
	return true;
}

//____________________________________________________________________________
//
CInsidiousFungusCard::CInsidiousFungusCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Insidious Fungus"), CardType::Creature, CREATURE_TYPE(Fungus), nID,
		GREEN_MANA_TEXT, Power(1), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInsidiousFungusCard::OnLandSelected))
{
	// {2}, Sacrifice this creature: Choose one -
	// - Destroy target artifact.
	// - Destroy target enchantment.
	CardType types[2] = { CardType::Artifact, CardType::_Enchantment };
	LPCTSTR texts[2] = { _T("Destroy target artifact"), _T("Destroy target enchantment") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this, _T("2"),
				new CardTypeComparer(types[i], false),
				ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));
		cpAbility->AddSacrificeCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(texts[i]);
		AddAbility(cpAbility.GetPointer());
	}

	// - Draw a card. Then you may put a land card from your hand onto the battlefield tapped.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Draw a card, then you may put a land card from your hand onto the battlefield tapped"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInsidiousFungusCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CInsidiousFungusCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);

	std::vector<SelectionEntry> entries;
	const CCountedCardContainer& hand = pController->GetZoneById(ZoneId::Hand)->GetCardContainer();
	for (int i = 0; i < hand.GetSize(); ++i)
	{
		CCard* pCard = hand.GetAt(i);
		if (!pCard->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s onto the battlefield tapped"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CInsidiousFungusCard::OnLandSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Hand)
			continue;
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Hand, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer);
		pModifier.SetTapped(TRUE);
		pModifier.ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CKonaRescueBeastieCard::CKonaRescueBeastieCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kona, Rescue Beastie"), CardType::_LegendaryCreature, CREATURE_TYPE2(Beast, Survivor), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(3))
	, m_PermanentFilter(_T("a permanent card"), _T("permanent cards"),
		new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)))
{
	// Survival - At the beginning of your second main phase, if Kona is tapped, you may put a permanent card from your hand onto
	// the battlefield.
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CKonaRescueBeastieCard::SetSurvivalContext,
		&CKonaRescueBeastieCard::BeforeSurvival);
}

bool CKonaRescueBeastieCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return DskIsSurvival(this);
}

bool CKonaRescueBeastieCard::BeforeSurvival(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Hand, 0, 1, &m_PermanentFilter, ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
COmnivorousFlytrapCard::COmnivorousFlytrapCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Omnivorous Flytrap"), CardType::Creature, CREATURE_TYPE(Plant), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(4))
{
	// Delirium - Whenever this creature enters or attacks, if there are four or more card types among cards in your graveyard,
	// distribute two +1/+1 counters among one or two target creatures. Then if there are six or more card types among cards in
	// your graveyard, double the number of +1/+1 counters on those creatures. (both counters on one target creature; delirium
	// is checked as it resolves)
	AddEnterTargetTrigger(this, &COmnivorousFlytrapCard::BeforeCounters, false, Characteristic::Positive);
	AddSelfAttackTargetTrigger(this, &COmnivorousFlytrapCard::BeforeCounters, Characteristic::Positive);
}

bool COmnivorousFlytrapCard::BeforeCounters(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (!HasDelirium(pController))
		return false;
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	AddPlusCounter(pCard, 2);
	if (DskCountGraveyardCardTypes(pController) >= 6)
		DoublePlusCounters(pCard);
	return false;
}

//____________________________________________________________________________
//
COvergrownZealotCard::COvergrownZealotCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Overgrown Zealot"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(0), Life(4))
{
	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// {T}: Add two mana of any one color. Spend this mana only to turn permanents face up. (not implemented: the mana can't be
	// restricted)
}

//____________________________________________________________________________
//
COverlordoftheHauntwoodsCard::COverlordoftheHauntwoodsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Overlord of the Hauntwoods"), CardType::GlobalEnchantment, nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Creature(this, DSK_OVERLORD_HAUNTWOODS_TOKEN_NAME, DSK_OVERLORD_HAUNTWOODS_TOKEN_ID)
{
	// Enchantment Creature - Avatar Horror 6/5 (the IsAlsoA token, CDskEnchantmentCreatureSupport)

	// Impending 4-{1}{G}{G}
	m_Creature.AddImpending(4, _T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT);

	// Whenever this permanent enters or attacks, create a tapped colorless land token named Everywhere that is every basic land
	// type.
	AddEnterTrigger(this, &COverlordoftheHauntwoodsCard::BeforeEverywhere);

	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &COverlordoftheHauntwoodsCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COverlordoftheHauntwoodsCard::BeforeEverywhere));
	AddAbility(cpAbility.GetPointer());
}

bool COverlordoftheHauntwoodsCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return LciIsVehicleAttacking(this, pCreature);
}

bool COverlordoftheHauntwoodsCard::BeforeEverywhere(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), DSK_EVERYWHERE_TOKEN_NAME, DSK_EVERYWHERE_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens)
		.ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CPatchworkBeastieCard::CPatchworkBeastieCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Patchwork Beastie"), CardType::_ArtifactCreature, CREATURE_TYPE(Beast), nID,
		GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Delirium - This creature can't attack or block unless there are four or more card types among cards in your graveyard.
	CreatureKeyword keywords[2] = { CreatureKeyword::CantAttack, CreatureKeyword::CantBlock };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new DskDeliriumComparer(FALSE)),
				Power(+0), Life(+0), keywords[i]));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your upkeep, you may mill a card.
	AddStepTrigger<CPatchworkBeastieCard>(this, NodeId::UpkeepStep, true, NULL, &CPatchworkBeastieCard::BeforeMill);
}

bool CPatchworkBeastieCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRootwiseSurvivorCard::CRootwiseSurvivorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rootwise Survivor"), CardType::Creature, CREATURE_TYPE2(Human, Survivor), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(4))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Survival - At the beginning of your second main phase, if this creature is tapped, put three +1/+1 counters on up to one
	// target land you control. That land becomes a 0/0 Elemental creature in addition to its other types. It gains haste until
	// your next turn. (as Awaken in Battle for Zendikar: the haste is permanent)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::MainPhaseStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTargeting().SetIncludePlayers(FALSE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRootwiseSurvivorCard::SetSurvivalContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRootwiseSurvivorCard::BeforeAwaken));
	AddAbility(cpAbility.GetPointer());
}

bool CRootwiseSurvivorCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return DskIsSurvival(this);
}

bool CRootwiseSurvivorCard::BeforeAwaken(CAbilityAction* pAction)
{
	CCard* pLand = pAction->GetAssociatedCard();
	if (pLand && pLand->GetZoneId() == ZoneId::Battlefield && pLand->GetCardType().IsLand())
	{
		if (pLand->GetIsAlsoA())
			AddPlusCounter(pLand, 3);
		else
			CAwakenLandModifier(3).ApplyTo(pLand);
	}
	return false;
}

//____________________________________________________________________________
//
CSlaveringBranchsnapperCard::CSlaveringBranchsnapperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Slavering Branchsnapper"), CardType::Creature, CREATURE_TYPE(Lizard), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(6))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Forestcycling {2}
	AddTypeCycling(this, _T("2"), _T("Forests"));
}

//____________________________________________________________________________
//
CSpineseekerCentipedeCard::CSpineseekerCentipedeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spineseeker Centipede"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, search your library for a basic land card, reveal it, put it into your hand, then shuffle.
	AddEnterTrigger(this, &CSpineseekerCentipedeCard::BeforeSearch);

	// Delirium - This creature gets +1/+2 and has vigilance as long as there are four or more card types among cards in your
	// graveyard.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new DskDeliriumComparer(TRUE)),
			Power(+1), Life(+2), CreatureKeyword::Vigilance));
	AddAbility(cpAbility.GetPointer());
}

bool CSpineseekerCentipedeCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

//____________________________________________________________________________
//
CTwitchingDollCard::CTwitchingDollCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Twitching Doll"), CardType::_ArtifactCreature, CREATURE_TYPE2(Spider, Toy), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_nCounters(0)
{
	// {T}: Add one mana of any color. Put a nest counter on this creature. (the counter in the resolution of the mana ability,
	// as Nyx Lotus)
	LPCTSTR mana[5] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTwitchingDollCard::BeforeNest));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}, Sacrifice this creature: Create a 2/2 green Spider creature token with reach for each counter on this creature.
	// Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Create a 2/2 Spider for each counter on this creature"));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTwitchingDollCard::BeforeSpiders));
	AddAbility(cpAbility.GetPointer());
}

bool CTwitchingDollCard::BeforeNest(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier(DSK_NEST_COUNTER, +1).ApplyTo(this);
		m_nCounters = CountCounters(this, DSK_NEST_COUNTER) + CountCounters(this, _T("+1/+1"));
	}
	return true;
}

bool CTwitchingDollCard::BeforeSpiders(CAbilityAction* pAction)
{
	int nCount = m_nCounters;
	m_nCounters = 0;
	CreateTokens(GetGame(), pAction->GetController(), DSK_SPIDER_H_TOKEN_NAME, DSK_SPIDER_H_TOKEN_ID, nCount);
	return true;
}

//____________________________________________________________________________
//
CTyvarthePummelerCard::CTyvarthePummelerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tyvar, the Pummeler"), CardType::_LegendaryCreature, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
	, m_TapFilter(_T("another untapped creature you control"), _T("other untapped creatures you control"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Tap another untapped creature you control: Tyvar gains indestructible until end of turn. Tap it.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddTapCardCost(1, &m_TapFilter);
		cpAbility->SetAbilityText(_T("Tyvar gains indestructible until end of turn. Tap it"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTyvarthePummelerCard::BeforeIndestructible));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{G}{G}: Creatures you control get +X/+X until end of turn, where X is the greatest power among creatures you control.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTyvarthePummelerCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTyvarthePummelerCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	GainCardKeyword(this, CardKeyword::Indestructible);
	CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

bool CTyvarthePummelerCard::BeforePump(CAbilityAction* pAction)
{
	int nX = LciGreatestPower(this);
	if (nX > 0)
		PumpYourCreatures(pAction->GetController(), nX, nX);
	return true;
}

//____________________________________________________________________________
//
CWaryWatchdogCard::CWaryWatchdogCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wary Watchdog"), CardType::Creature, CREATURE_TYPE(Dog), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(1))
{
	// When this creature enters or dies, surveil 1.
	AddEnterTrigger(this, &CWaryWatchdogCard::BeforeSurveil);
	AddDiesTrigger(this, &CWaryWatchdogCard::BeforeSurveil);
}

bool CWaryWatchdogCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CWickerfolkThresherCard::CWickerfolkThresherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wickerfolk Thresher"), CardType::_ArtifactCreature, CREATURE_TYPE(Scarecrow), nID,
		_T("3") GREEN_MANA_TEXT, Power(5), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CWickerfolkThresherCard::OnPlaceSelected))
{
	// Delirium - Whenever this creature attacks, if there are four or more card types among cards in your graveyard, look at the
	// top card of your library. If it's a land card, you may put it onto the battlefield. If you don't put the card onto the
	// battlefield, put it into your hand. (delirium is checked as it resolves)
	AddSelfAttackTrigger(this, &CWickerfolkThresherCard::BeforeLook);
}

bool CWickerfolkThresherCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (!HasDelirium(pController))
		return true;

	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);

	if (!pTop->GetCardType().IsLand())
	{
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pTop);
		return true;
	}

	std::vector<SelectionEntry> entries;
	LPCTSTR texts[2] = { _T("Put %s onto the battlefield"), _T("Put %s into your hand") };
	for (int i = 0; i < 2; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.cpAssociatedCard = pTop;
		entry.strText.Format(texts[i], (LPCTSTR)pTop->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)pTop);
	return true;
}

void CWickerfolkThresherCard::OnPlaceSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTop = (CCard*)dwContext1;
	if (!pTop || pTop->GetZoneId() != ZoneId::Library)
		return;
	BOOL bBattlefield = FALSE;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			bBattlefield = (it->dwContext == 0);
	CMoveCardModifier(ZoneId::Library, bBattlefield ? ZoneId::Battlefield : ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer)
		.ApplyTo(pTop);
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Duskmourn: House of Horror (DSK): red creatures

#define DSK_OVERLORD_BOILERBILGES_TOKEN_NAME	_T("Overlord of the Boilerbilges (Overlord)")
#define DSK_OVERLORD_BOILERBILGES_TOKEN_ID		64251
#define DSK_ENDURING_COURAGE_TOKEN_NAME			_T("Enduring Courage (Enduring)")
#define DSK_ENDURING_COURAGE_TOKEN_ID			64252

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

//____________________________________________________________________________
//
CBedheadBeastieCard::CBedheadBeastieCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bedhead Beastie"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(5), Life(6))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Mountaincycling {2}
	AddTypeCycling(this, _T("2"), _T("Mountains"));
}

//____________________________________________________________________________
//
CBoilerbilgesRipperCard::CBoilerbilgesRipperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Boilerbilges Ripper"), CardType::Creature, CREATURE_TYPE2(Human, Assassin), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(4))
	, m_SacrificeFilter(_T("another creature or enchantment"), _T("other creatures or enchantments"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// When this creature enters, you may sacrifice another creature or enchantment. When you do, this creature deals 2 damage to
	// any target. (an optional trigger with the target: the sacrifice is made as it resolves)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBoilerbilgesRipperCard::BeforeSacrifice, true, Characteristic::Negative);
	SetAnyTarget(pTargeting);
}

bool CBoilerbilgesRipperCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	if (m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer()) == 0)
		return false;
	int nBefore = pBattlefield->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (pBattlefield->GetSize() < nBefore)
		DealDamageToAnyTarget(this, pAction, 2);
	return false;
}

//____________________________________________________________________________
//
CClockworkPercussionistCard::CClockworkPercussionistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Clockwork Percussionist"), CardType::_ArtifactCreature, CREATURE_TYPE2(Monkey, Toy), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature dies, exile the top card of your library. You may play it until the end of your next turn. (not
	// implemented: cards can't be played from exile)
}

//____________________________________________________________________________
//
CDiversionSpecialistCard::CDiversionSpecialistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Diversion Specialist"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// {1}, Sacrifice another creature or enchantment: Exile the top card of your library. You may play it this turn. (not
	// implemented: cards can't be played from exile)
}

//____________________________________________________________________________
//
CEnduringCourageCard::CEnduringCourageCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Enduring Courage"), CardType::GlobalEnchantment, nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Creature(this, DSK_ENDURING_COURAGE_TOKEN_NAME, DSK_ENDURING_COURAGE_TOKEN_ID)
{
	// Enchantment Creature - Dog Glimmer 3/3 (the IsAlsoA token, CDskEnchantmentCreatureSupport)

	// Whenever another creature you control enters, it gets +2/+0 and gains haste until end of turn.
	DskAddAnotherCreatureEntersTrigger(this, &CEnduringCourageCard::SetEnterContext, &CEnduringCourageCard::BeforePump, false);

	// When Enduring Courage dies, if it was a creature, return it to the battlefield under its owner's control. It's an
	// enchantment. (It's not a creature.)
	m_Creature.AddEnduring();
}

bool CEnduringCourageCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetZoneId() != ZoneId::Battlefield || !pCard || pCard == this || pCard == GetIsAlsoA())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CEnduringCourageCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, +2, +0, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CFearofBeingHuntedCard::CFearofBeingHuntedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fear of Being Hunted"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// This creature must be blocked if able. (not implemented: there's no "must be blocked")
}

//____________________________________________________________________________
//
CFearofBurningAliveCard::CFearofBurningAliveCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fear of Burning Alive"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, it deals 4 damage to each opponent.
	AddEnterTrigger(this, &CFearofBurningAliveCard::BeforeDamage);

	// Delirium - Whenever a source you control deals noncombat damage to an opponent, if there are four or more card types among
	// cards in your graveyard, this creature deals that amount of damage to target creature that player controls. (not
	// implemented)
}

bool CFearofBurningAliveCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 4);
	return true;
}

//____________________________________________________________________________
//
CFearofMissingOutCard::CFearofMissingOutCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fear of Missing Out"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(3))
	, m_nLastTurn(-1)
{
	// When this creature enters, discard a card, then draw a card.
	AddEnterTrigger(this, &CFearofMissingOutCard::BeforeRummage);

	// Delirium - Whenever this creature attacks for the first time each turn, if there are four or more card types among cards
	// in your graveyard, untap target creature. After this phase, there is an additional combat phase. (no additional combat
	// phase; delirium is checked as it resolves)
	AddSelfAttackTargetTrigger(this, &CFearofMissingOutCard::BeforeUntap, Characteristic::Positive);
}

bool CFearofMissingOutCard::BeforeRummage(CAbilityAction* pAction)
{
	DiscardCards(GetGame(), pAction->GetController(), 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CFearofMissingOutCard::BeforeUntap(CAbilityAction* pAction)
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nLastTurn == nTurn || !HasDelirium(pAction->GetController()))
		return false;
	m_nLastTurn = nTurn;
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CHandThatFeedsCard::CHandThatFeedsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hand That Feeds"), CardType::Creature, CREATURE_TYPE(Mutant), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Delirium - Whenever this creature attacks while there are four or more card types among cards in your graveyard, it gets
	// +2/+0 and gains menace until end of turn. (delirium is checked as it resolves)
	AddSelfAttackTrigger(this, &CHandThatFeedsCard::BeforePump);
}

bool CHandThatFeedsCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && HasDelirium(pAction->GetController()))
		PumpCreature(this, +2, +0, CreatureKeyword::CantBeBlockedBy1);
	return true;
}

//____________________________________________________________________________
//
CInfernalPhantomCard::CInfernalPhantomCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Infernal Phantom"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(3))
{
	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, this creature gets +2/+0 until end
	// of turn.
	DskAddEerieTrigger(this, &CInfernalPhantomCard::BeforeEerie);

	// When this creature dies, it deals damage equal to its power to any target. (its power as it dies, in the trigger context)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	SetAnyTarget(&cpAbility->GetTargeting());
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CInfernalPhantomCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInfernalPhantomCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CInfernalPhantomCard::BeforeEerie(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +2, +0);
	return true;
}

bool CInfernalPhantomCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	triggerContext.nValue1 = (DWORD)DskGetPower(const_cast<CInfernalPhantomCard*>(this));
	return true;
}

bool CInfernalPhantomCard::BeforeDamage(CAbilityAction* pAction)
{
	int nDamage = GetTriggerValue1(pAction);
	if (nDamage > 0)
		DealDamageToAnyTarget(this, pAction, nDamage);
	return false;
}

//____________________________________________________________________________
//
CIrreverentGremlinCard::CIrreverentGremlinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Irreverent Gremlin"), CardType::Creature, CREATURE_TYPE(Gremlin), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_nLastTurn(-1)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever another creature you control with power 2 or less enters, you may discard a card. If you do, draw a card. Do this
	// only once each turn.
	DskAddAnotherCreatureEntersTrigger(this, &CIrreverentGremlinCard::SetEnterContext, &CIrreverentGremlinCard::BeforeRummage, true);
}

bool CIrreverentGremlinCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetZoneId() == ZoneId::Battlefield && m_nLastTurn != GetGame()->GetGameTurnNumber() &&
		MkmIsAnotherSmallCreature(this, pCard);
}

bool CIrreverentGremlinCard::BeforeRummage(CAbilityAction* pAction)
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nLastTurn == nTurn)
		return true;

	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	if (nBefore == 0)
		return true;
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() < nBefore)
	{
		m_nLastTurn = nTurn;
		DrawCards(GetGame(), pController, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CMostValuableSlayerCard::CMostValuableSlayerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Most Valuable Slayer"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(4))
{
	// Whenever you attack, target attacking creature gets +1/+0 and gains first strike until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CMostValuableSlayerCard::SetAttackContext,
		&CMostValuableSlayerCard::BeforePump, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
}

bool CMostValuableSlayerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController() && BlbIsAttacking(GetController());
}

bool CMostValuableSlayerCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, +1, +0, CreatureKeyword::FirstStrike);
	return false;
}

//____________________________________________________________________________
//
CNorinSwiftSurvivalistCard::CNorinSwiftSurvivalistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Norin, Swift Survivalist"), CardType::_LegendaryCreature, CREATURE_TYPE2(Human, Coward), nID,
		RED_MANA_TEXT, Power(2), Life(1))
{
	// Norin can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// Whenever a creature you control becomes blocked, you may exile it. You may play that card from exile this turn. (not
	// implemented: cards can't be played from exile)
}

//____________________________________________________________________________
//
COverlordoftheBoilerbilgesCard::COverlordoftheBoilerbilgesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Overlord of the Boilerbilges"), CardType::GlobalEnchantment, nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Creature(this, DSK_OVERLORD_BOILERBILGES_TOKEN_NAME, DSK_OVERLORD_BOILERBILGES_TOKEN_ID)
{
	// Enchantment Creature - Avatar Horror 5/5 (the IsAlsoA token, CDskEnchantmentCreatureSupport)

	// Impending 4-{2}{R}{R}
	m_Creature.AddImpending(4, _T("2") RED_MANA_TEXT RED_MANA_TEXT);

	// Whenever this permanent enters or attacks, it deals 4 damage to any target.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &COverlordoftheBoilerbilgesCard::BeforeDamage, false, Characteristic::Negative);
	SetAnyTarget(pTargeting);

	counted_ptr<WoeAttackTargetAbility> cpAbility(::CreateObject<WoeAttackTargetAbility>(this));
	cpAbility->SetOptionalType(WoeAttackTargetAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	SetAnyTarget(&cpAbility->GetTargeting());
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(WoeAttackTargetAbility::ContextFunction(this, &COverlordoftheBoilerbilgesCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COverlordoftheBoilerbilgesCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool COverlordoftheBoilerbilgesCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return LciIsVehicleAttacking(this, pCreature);
}

bool COverlordoftheBoilerbilgesCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 4);
	return false;
}

//____________________________________________________________________________
//
CPiggyBankCard::CPiggyBankCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Piggy Bank"), CardType::_ArtifactCreature, CREATURE_TYPE2(Boar, Toy), nID,
		_T("1") RED_MANA_TEXT, Power(3), Life(2))
{
	// When this creature dies, create a Treasure token.
	AddDiesTrigger(this, &CPiggyBankCard::BeforeTreasure);
}

bool CPiggyBankCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRaggedPlaymateCard::CRaggedPlaymateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ragged Playmate"), CardType::_ArtifactCreature, CREATURE_TYPE(Toy), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// {1}, {T}: Target creature with power 2 or less can't be blocked this turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"),
			new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::less_equal<int>>(2)), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRaggedPlaymateCard::BeforeUnblockable));
	AddAbility(cpAbility.GetPointer());
}

bool CRaggedPlaymateCard::BeforeUnblockable(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		PumpCreature(pCard, +0, +0, CreatureKeyword::Unblockable);
	return false;
}

//____________________________________________________________________________
//
CRampagingSoulragerCard::CRampagingSoulragerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rampaging Soulrager"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") RED_MANA_TEXT, Power(1), Life(4))
{
	// This creature gets +3/+0 as long as there are two or more unlocked doors among Rooms you control.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new DskUnlockedDoorsComparer(2)),
			Power(+3), Life(+0), CreatureKeyword::Null));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CRazorkinHordecallerCard::CRazorkinHordecallerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Razorkin Hordecaller"), CardType::Creature, CREATURE_TYPE3(Human, Clown, Berserker), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(4))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever you attack, create a 1/1 red Gremlin creature token.
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CRazorkinHordecallerCard::SetAttackContext,
		&CRazorkinHordecallerCard::BeforeGremlin);
}

bool CRazorkinHordecallerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController() && BlbIsAttacking(GetController());
}

bool CRazorkinHordecallerCard::BeforeGremlin(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_GREMLIN_A_TOKEN_NAME, DSK_GREMLIN_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CRazorkinNeedleheadCard::CRazorkinNeedleheadCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Razorkin Needlehead"), CardType::Creature, CREATURE_TYPE2(Human, Assassin), nID,
		RED_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
{
	// This creature has first strike during your turn.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new DskYourTurnComparer),
				Power(+0), Life(+0), CreatureKeyword::FirstStrike));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever an opponent draws a card, this creature deals 1 damage to them.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRazorkinNeedleheadCard::SetDrawContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRazorkinNeedleheadCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRazorkinNeedleheadCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	if (!pPlayer || pPlayer == GetController())
		return false;
	triggerContext.nValue1 = (DWORD)pPlayer;
	return true;
}

bool CRazorkinNeedleheadCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (pPlayer)
		DealDamageToPlayer(this, pPlayer, 1);
	return true;
}

//____________________________________________________________________________
//
CRipchainRazorkinCard::CRipchainRazorkinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ripchain Razorkin"), CardType::Creature, CREATURE_TYPE2(Human, Berserker), nID,
		_T("3") RED_MANA_TEXT, Power(5), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {2}{R}, Sacrifice a land: Draw a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") RED_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("lands")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRipchainRazorkinCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CRipchainRazorkinCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CScreamingNemesisCard::CScreamingNemesisCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Screaming Nemesis"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(3))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature is dealt damage, it deals that much damage to any other target. If a player is dealt damage this
	// way, they can't gain life for the rest of the game. (the player can still gain life)
	CTargeting* pTargeting = AddEnrageTargetTrigger(this, &CScreamingNemesisCard::SetDamagedContext,
		&CScreamingNemesisCard::BeforeDamage, Characteristic::Negative);
	SetAnyTarget(pTargeting);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
}

bool CScreamingNemesisCard::SetDamagedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CCreatureCard* pToCreature, Damage damage) const
{
	int nDamage = -(int)damage.m_nLifeDelta;
	if (pToCreature != this || nDamage <= 0)
		return false;
	triggerContext.nValue1 = (DWORD)nDamage;
	return true;
}

bool CScreamingNemesisCard::BeforeDamage(CAbilityAction* pAction)
{
	int nDamage = GetTriggerValue1(pAction);
	if (nDamage > 0)
		DealDamageToAnyTarget(this, pAction, nDamage);
	return false;
}

//____________________________________________________________________________
//
CViciousClownCard::CViciousClownCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vicious Clown"), CardType::Creature, CREATURE_TYPE2(Human, Clown), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
{
	// Whenever another creature you control with power 2 or less enters, this creature gets +2/+0 until end of turn.
	DskAddAnotherCreatureEntersTrigger(this, &CViciousClownCard::SetEnterContext, &CViciousClownCard::BeforePump, false);
}

bool CViciousClownCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetZoneId() == ZoneId::Battlefield && MkmIsAnotherSmallCreature(this, pCard);
}

bool CViciousClownCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +2, +0);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Duskmourn: House of Horror (DSK): black creatures

#define DSK_OVERLORD_BALEMURK_TOKEN_NAME	_T("Overlord of the Balemurk (Overlord)")
#define DSK_OVERLORD_BALEMURK_TOKEN_ID		64253
#define DSK_ENDURING_TENACITY_TOKEN_NAME	_T("Enduring Tenacity (Enduring)")
#define DSK_ENDURING_TENACITY_TOKEN_ID		64254

//____________________________________________________________________________
//
CAppendageAmalgamCard::CAppendageAmalgamCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Appendage Amalgam"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Horror), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Whenever this creature attacks, surveil 1.
	AddSelfAttackTrigger(this, &CAppendageAmalgamCard::BeforeSurveil);
}

bool CAppendageAmalgamCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBalemurkLeechCard::CBalemurkLeechCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Balemurk Leech"), CardType::Creature, CREATURE_TYPE(Leech), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, each opponent loses 1 life.
	DskAddEerieTrigger(this, &CBalemurkLeechCard::BeforeDrain);
}

bool CBalemurkLeechCard::BeforeDrain(CAbilityAction* pAction)
{
	EachOpponentLosesLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCacklingSlasherCard::CCacklingSlasherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cackling Slasher"), CardType::Creature, CREATURE_TYPE2(Human, Assassin), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_nDiedTurn(-1)
	, m_cpListener(VAR_NAME(m_cpListener), CardMovementEventSource::Listener::EventCallback(this, &CCacklingSlasherCard::OnZoneChanged))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// This creature enters with a +1/+1 counter on it if a creature died this turn. (as Blacksnag Buzzard in OTJ: the deaths
	// are noted in any zone; the counter by a listener of its movements)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCacklingSlasherCard::SetDiesContext));
	AddAbility(cpAbility.GetPointer());

	GetMovedEventSource()->AddListener(m_cpListener.GetPointer());
}

bool CCacklingSlasherCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDiedTurn = GetGame()->GetGameTurnNumber();
	return false;
}

void CCacklingSlasherCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone || pFromZone->GetZoneId() == ZoneId::Battlefield ||
		pToZone->GetZoneId() != ZoneId::Battlefield)
		return;
	if (m_nDiedTurn == GetGame()->GetGameTurnNumber())
		AddPlusCounter(this, 1);
}

//____________________________________________________________________________
//
CCynicalLonerCard::CCynicalLonerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cynical Loner"), CardType::Creature, CREATURE_TYPE2(Human, Survivor), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(1))
	, m_CanBlockFilter(_T("a non-Glimmer creature"), _T("non-Glimmer creatures"),
		new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Glimmer), false)))
{
	// This creature can't be blocked by Glimmers. (as Audacious Infiltrator in Aether Revolt)
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_CanBlockFilter);

	// Survival - At the beginning of your second main phase, if this creature is tapped, you may search your library for a
	// card, put it into your graveyard, then shuffle.
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CCynicalLonerCard::SetSurvivalContext,
		&CCynicalLonerCard::BeforeSurvival);
}

bool CCynicalLonerCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return DskIsSurvival(this);
}

bool CCynicalLonerCard::BeforeSurvival(CAbilityAction* pAction)
{
	// "you may": up to one card
	SearchToGraveyard(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CDashingBloodsuckerCard::CDashingBloodsuckerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dashing Bloodsucker"), CardType::Creature, CREATURE_TYPE2(Vampire, Warrior), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(5))
{
	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, this creature gets +2/+0 and gains
	// lifelink until end of turn.
	DskAddEerieTrigger(this, &CDashingBloodsuckerCard::BeforePump);
}

bool CDashingBloodsuckerCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(this, +2, +0);
		GainCardKeyword(this, CardKeyword::Lifelink);
	}
	return true;
}

//____________________________________________________________________________
//
CDoomsdayExcruciatorCard::CDoomsdayExcruciatorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Doomsday Excruciator"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(6))
{
	// Flying
	// When this creature enters, if it was cast, each player exiles all but the bottom six cards of their library face down.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDoomsdayExcruciatorCard::SetEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDoomsdayExcruciatorCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your upkeep, draw a card.
	AddStepTrigger<CDoomsdayExcruciatorCard>(this, NodeId::UpkeepStep, false, NULL, &CDoomsdayExcruciatorCard::BeforeDraw);
}

bool CDoomsdayExcruciatorCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CDoomsdayExcruciatorCard::BeforeExile(CAbilityAction* pAction)
{
	// The bottom of the library is the card at index 0: the cards above the sixth are exiled, from the top
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
		for (int nGuard = 0; nGuard < 1000 && pLibrary->GetSize() > 6; ++nGuard)
		{
			CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
			CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pPlayer).ApplyTo(pCard);
			if (pCard->GetZoneId() == ZoneId::Library)
				break;
		}
	}
	return true;
}

bool CDoomsdayExcruciatorCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CEnduringTenacityCard::CEnduringTenacityCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Enduring Tenacity"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Creature(this, DSK_ENDURING_TENACITY_TOKEN_NAME, DSK_ENDURING_TENACITY_TOKEN_ID)
{
	// Enchantment Creature - Snake Glimmer 4/3 (the IsAlsoA token, CDskEnchantmentCreatureSupport)

	// Whenever you gain life, target opponent loses that much life. (as Vito, Thorn of the Dusk Rose in M21: the life gained in
	// nValue1)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEnduringTenacityCard::SetLifeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEnduringTenacityCard::BeforeLoseLife));
		AddAbility(cpAbility.GetPointer());
	}

	// When Enduring Tenacity dies, if it was a creature, return it to the battlefield under its owner's control. It's an
	// enchantment. (It's not a creature.)
	m_Creature.AddEnduring();
}

bool CEnduringTenacityCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer,
	Life nFromLife, Life nToLife) const
{
	if (nToLife <= nFromLife)
		return false;
	triggerContext.nValue1 = (DWORD)GET_INTEGER(nToLife - nFromLife);
	return true;
}

bool CEnduringTenacityCard::BeforeLoseLife(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	int nLife = GetTriggerValue1(pAction);
	if (pPlayer && nLife > 0)
		LoseLife(this, pPlayer, nLife);
	return false;
}

//____________________________________________________________________________
//
CFanaticoftheHarrowingCard::CFanaticoftheHarrowingCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fanatic of the Harrowing"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, each player discards a card. If you discarded a card this way, draw a card.
	AddEnterTrigger(this, &CFanaticoftheHarrowingCard::BeforeDiscard);
}

bool CFanaticoftheHarrowingCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	BOOL bDiscarded = FALSE;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		CZone* pHand = pPlayer->GetZoneById(ZoneId::Hand);
		int nBefore = pHand->GetSize();
		if (nBefore == 0)
			continue;
		DiscardCards(GetGame(), pPlayer, 1);
		if (pPlayer == pController && pHand->GetSize() < nBefore)
			bDiscarded = TRUE;
	}
	if (bDiscarded)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CFearofLostTeethCard::CFearofLostTeethCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fear of Lost Teeth"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature dies, it deals 1 damage to any target and you gain 1 life.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CFearofLostTeethCard::BeforeDamage, Characteristic::Negative);
	SetAnyTarget(pTargeting);
}

bool CFearofLostTeethCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	GainLife(this, pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CFearoftheDarkCard::CFearoftheDarkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fear of the Dark"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("4") BLACK_MANA_TEXT, Power(5), Life(5))
{
	// Whenever this creature attacks, if defending player controls no Glimmer creatures, it gains menace and deathtouch until end
	// of turn. (the defending player is the opponent)
	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &CFearoftheDarkCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFearoftheDarkCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CFearoftheDarkCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	if (pCreature != this)
		return false;
	std::vector<CPlayer*> opponents;
	DskGetOpponents(GetGame(), GetController(), opponents);
	for (size_t i = 0; i < opponents.size(); ++i)
		if (DskControlsGlimmer(opponents[i]))
			return false;
	return true;
}

bool CFearoftheDarkCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
	{
		GetCreatureKeyword()->AddCantBeBlockedByOne(TRUE);
		GetCardKeyword()->AddDeathtouch(TRUE);
	}
	return true;
}

//____________________________________________________________________________
//
CInnocuousRatCard::CInnocuousRatCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Innocuous Rat"), CardType::Creature, CREATURE_TYPE(Rat), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1))
	, m_Dread(this)
{
	// When this creature dies, manifest dread.
	AddDiesTrigger(this, &CInnocuousRatCard::BeforeDread);
}

bool CInnocuousRatCard::BeforeDread(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMiasmaDemonCard::CMiasmaDemonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Miasma Demon"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(4))
{
	// Flying
	// When this creature enters, you may discard any number of cards. When you do, up to that many target creatures each get
	// -2/-2 until end of turn. (the targets, up to ten, are chosen as it triggers; the discard is chosen on resolution and only
	// the first N targets get -2/-2)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMiasmaDemonCard::BeforeDiscard, false, Characteristic::Negative);
	pTargeting->SetSubjectCount(0, 10);
}

bool CMiasmaDemonCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	if (nBefore > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, nBefore, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard,
			MoveType::Discard);
	int nDiscarded = nBefore - pHand->GetSize();

	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	if (cards.GetSize() == 0 && pAction->GetAssociatedCard())
		cards.AddCard(pAction->GetAssociatedCard(), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize() && i < nDiscarded; ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(cards.GetAt(i), -2, -2);
	return false;
}

//____________________________________________________________________________
//
COsseousSticktwisterCard::COsseousSticktwisterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Osseous Sticktwister"), CardType::_ArtifactCreature, CREATURE_TYPE(Scarecrow), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_NonlandFilter(_T("a nonland permanent"), _T("nonland permanents"),
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &COsseousSticktwisterCard::OnPunishSelected))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Delirium - At the beginning of your end step, if there are four or more card types among cards in your graveyard, each
	// opponent may sacrifice a nonland permanent of their choice or discard a card. Then this creature deals damage equal to its
	// power to each opponent who didn't sacrifice a permanent or discard a card this way.
	AddStepTrigger(this, NodeId::EndStep, false, &COsseousSticktwisterCard::SetDeliriumContext,
		&COsseousSticktwisterCard::BeforePunish);
}

bool COsseousSticktwisterCard::SetDeliriumContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController() && HasDelirium(GetController());
}

bool COsseousSticktwisterCard::BeforePunish(CAbilityAction* pAction)
{
	std::vector<CPlayer*> opponents;
	DskGetOpponents(GetGame(), pAction->GetController(), opponents);
	for (size_t i = 0; i < opponents.size(); ++i)
	{
		CPlayer* pOpponent = opponents[i];
		std::vector<SelectionEntry> entries;
		if (m_NonlandFilter.CountIncluded(pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
		{
			SelectionEntry entry;
			entry.dwContext = 0;
			entry.strText = _T("Sacrifice a nonland permanent");
			entries.push_back(entry);
		}
		if (pOpponent->GetZoneById(ZoneId::Hand)->GetSize() > 0)
		{
			SelectionEntry entry;
			entry.dwContext = 1;
			entry.strText = _T("Discard a card");
			entries.push_back(entry);
		}
		{
			SelectionEntry entry;
			entry.dwContext = 2;
			entry.strText.Format(_T("Be dealt %d damage"), DskGetPower(this));
			entries.push_back(entry);
		}
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pOpponent);
	}
	return true;
}

void COsseousSticktwisterCard::OnPunishSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 0)
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Battlefield, 1, 1, &m_NonlandFilter, ZoneId::Graveyard,
				MoveType::Sacrifice);
		else if (it->dwContext == 1)
			DiscardCards(GetGame(), pSelectionPlayer, 1);
		else
		{
			int nPower = DskGetPower(this);
			if (nPower > 0)
				DealDamageToPlayer(this, pSelectionPlayer, nPower);
		}
	}
}

//____________________________________________________________________________
//
COverlordoftheBalemurkCard::COverlordoftheBalemurkCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Overlord of the Balemurk"), CardType::GlobalEnchantment, nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Creature(this, DSK_OVERLORD_BALEMURK_TOKEN_NAME, DSK_OVERLORD_BALEMURK_TOKEN_ID)
	, m_ReturnFilter(_T("a non-Avatar creature card or a planeswalker card"), _T("non-Avatar creature cards or planeswalker cards"),
		new OrCardComparer(
			new AndCardComparer(new CardTypeComparer(CardType::Creature, false),
				new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Avatar), false))),
			new CardTypeComparer(CardType::Planeswalker, false)))
{
	// Enchantment Creature - Avatar Horror 5/5 (the IsAlsoA token, CDskEnchantmentCreatureSupport)

	// Impending 5-{1}{B}
	m_Creature.AddImpending(5, _T("1") BLACK_MANA_TEXT);

	// Whenever this permanent enters or attacks, mill four cards, then you may return a non-Avatar creature card or a planeswalker
	// card from your graveyard to your hand.
	AddEnterTrigger(this, &COverlordoftheBalemurkCard::BeforeMill);

	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &COverlordoftheBalemurkCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COverlordoftheBalemurkCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());
}

bool COverlordoftheBalemurkCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return LciIsVehicleAttacking(this, pCreature);
}

bool COverlordoftheBalemurkCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 4);
	if (m_ReturnFilter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_ReturnFilter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CPopularEgotistCard::CPopularEgotistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Popular Egotist"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_SacrificeFilter(_T("another creature or enchantment"), _T("other creatures or enchantments"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {1}{B}, Sacrifice another creature or enchantment: This creature gains indestructible until end of turn. Tap it.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->SetAbilityText(_T("This creature gains indestructible until end of turn. Tap it. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPopularEgotistCard::BeforeIndestructible));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you sacrifice a permanent, target opponent loses 1 life and you gain 1 life. (as Scavenger's Talent in BLB)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPopularEgotistCard::SetSacrificeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPopularEgotistCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CPopularEgotistCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
	{
		GainCardKeyword(this, CardKeyword::Indestructible);
		CCardOrientationModifier(TRUE).ApplyTo(this);
	}
	return true;
}

bool CPopularEgotistCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Sacrifice;
}

bool CPopularEgotistCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		LoseLife(this, pPlayer, 1);
	GainLife(this, pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CResurrectedCultistCard::CResurrectedCultistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Resurrected Cultist"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(4), Life(1))
{
	// Delirium - {2}{B}{B}: Return this card from your graveyard to the battlefield with a finality counter on it. Activate only
	// if there are four or more card types among cards in your graveyard and only as a sorcery. (as Balustrade Wurm)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT));
	cpAbility->SetGraveyardOnly();
	cpAbility->SetAbilityText(_T("Delirium - Return this card to the battlefield with a finality counter"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CResurrectedCultistCard::BeforeReturn));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	AddPlayableIf(this, cpAbility.GetPointer(), &CResurrectedCultistCard::HasDeliriumNow);
	AddAbility(cpAbility.GetPointer());
}

BOOL CResurrectedCultistCard::HasDeliriumNow(BOOL bIncludeTricks)
{
	return GetController() && HasDelirium(GetController());
}

bool CResurrectedCultistCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return true;
	LciReturnFromGraveyard(this, pAction->GetController(), FALSE);
	if (GetZoneId() == ZoneId::Battlefield)
		LciAddFinality(this);
	return true;
}

//____________________________________________________________________________
//
CSpectralSnatcherCard::CSpectralSnatcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spectral Snatcher"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(5))
	, m_Ward(this)
{
	// Ward-Discard a card.
	m_Ward.SetDiscardCost(1, CCardFilter::GetFilter(_T("cards")));

	// Swampcycling {2}
	AddTypeCycling(this, _T("2"), _T("Swamps"));
}

//____________________________________________________________________________
//
CUnstoppableSlasherCard::CUnstoppableSlasherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unstoppable Slasher"), CardType::Creature, CREATURE_TYPE2(Zombie, Assassin), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_bHadCounters(FALSE)
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever this creature deals combat damage to a player, they lose half their life, rounded up. (the player is the opponent)
	AddCombatDamagePlayerTrigger(this, &CUnstoppableSlasherCard::BeforeHalfLife);

	// When this creature dies, if it had no counters on it, return it to the battlefield tapped under its owner's control with
	// two stun counters on it. (its counters are noted as it leaves the battlefield, in Move)
	AddDiesTrigger(this, &CUnstoppableSlasherCard::BeforeReturn);
}

void CUnstoppableSlasherCard::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType,
	CardPlacement cardPlacement, BOOL can_dredge)
{
	if (GetZoneId() == ZoneId::Battlefield)
	{
		int nCounters = 0;
		GetCounterContainer()->ForEachCounter([&nCounters](Counter* pCounter)
		{
			if (pCounter->GetCount() > 0)
				nCounters += pCounter->GetCount();
		});
		m_bHadCounters = (nCounters > 0);
	}

	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);
}

bool CUnstoppableSlasherCard::BeforeHalfLife(CAbilityAction* pAction)
{
	std::vector<CPlayer*> opponents;
	DskGetOpponents(GetGame(), pAction->GetController(), opponents);
	for (size_t i = 0; i < opponents.size(); ++i)
	{
		int nLife = GET_INTEGER(opponents[i]->GetLife());
		if (nLife > 0)
			LoseLife(this, opponents[i], (nLife + 1) / 2);
	}
	return true;
}

bool CUnstoppableSlasherCard::BeforeReturn(CAbilityAction* pAction)
{
	if (m_bHadCounters || GetZoneId() != ZoneId::Graveyard)
		return true;
	LciReturnFromGraveyard(this, GetOwner(), TRUE);
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(STUN_COUNTER, +2).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CValgavothsFaithfulCard::CValgavothsFaithfulCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Valgavoth's Faithful"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// {3}{B}, Sacrifice this creature: Return target creature card from your graveyard to the battlefield. Activate only as a
	// sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3") BLACK_MANA_TEXT,
			new CardTypeComparer(CardType::Creature, false), FALSE));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CValgavothsFaithfulCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CValgavothsFaithfulCard::BeforeReturn(CAbilityAction* pAction)
{
	LciReturnFromGraveyard(pAction->GetAssociatedCard(), pAction->GetController(), FALSE);
	return false;
}

//____________________________________________________________________________
//
CValgavothTerrorEaterCard::CValgavothTerrorEaterCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Valgavoth, Terror Eater"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Elder, Demon), nID,
		_T("6") BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(9), Life(9))
	, m_WardFilter(_T("a nonland permanent"), _T("nonland permanents"),
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
	, m_Ward(this)
{
	// Flying, lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Ward-Sacrifice three nonland permanents.
	m_Ward.SetSacrificeCost(3, &m_WardFilter);

	// If a card you didn't control would be put into an opponent's graveyard from anywhere, exile it instead. (as Leyline of the
	// Void: the cards of the opponents)
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::ExileInsteadGraveyard));
	cpAbility->SetAffectOpponentsOnly();
	AddAbility(cpAbility.GetPointer());

	// During your turn, you may play cards exiled with Valgavoth. If you cast a spell this way, pay life equal to its mana value
	// rather than pay its mana cost. (not implemented: cards can't be played from exile)
}

//____________________________________________________________________________
//
CVileMutilatorCard::CVileMutilatorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Vile Mutilator"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(5))
	, m_SacrificeFilter(_T("a creature or enchantment"), _T("creatures or enchantments"),
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false))
	, m_EnchantmentFilter(_T("a nontoken enchantment"), _T("nontoken enchantments"),
		new AndCardComparer(new CardTypeComparer(CardType::_Enchantment, false),
			new NegateCardComparer(new CardTypeComparer(CardType::Token, false))))
	, m_CreatureFilter(_T("a nontoken creature"), _T("nontoken creatures"),
		new AndCardComparer(new AnyCreatureComparer,
			new NegateCardComparer(new CardTypeComparer(CardType::Token, false))))
{
	// As an additional cost to cast this spell, sacrifice a creature or enchantment.
	GetSpells().GetAt(0)->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);

	// Flying, trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, each opponent sacrifices a nontoken enchantment of their choice, then sacrifices a nontoken
	// creature of their choice.
	AddEnterTrigger(this, &CVileMutilatorCard::BeforeSacrifice);
}

bool CVileMutilatorCard::BeforeSacrifice(CAbilityAction* pAction)
{
	EachOpponentSacrifices(GetGame(), pAction->GetController(), &m_EnchantmentFilter);
	EachOpponentSacrifices(GetGame(), pAction->GetController(), &m_CreatureFilter);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Duskmourn: House of Horror (DSK): blue creatures

#define DSK_OVERLORD_FLOODPITS_TOKEN_NAME	_T("Overlord of the Floodpits (Overlord)")
#define DSK_OVERLORD_FLOODPITS_TOKEN_ID		64255
#define DSK_ENDURING_CURIOSITY_TOKEN_NAME	_T("Enduring Curiosity (Enduring)")
#define DSK_ENDURING_CURIOSITY_TOKEN_ID		64256

#define DSK_POSSESSION_COUNTER	_T("Possession")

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

//____________________________________________________________________________
//
CAbhorrentOculusCard::CAbhorrentOculusCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Abhorrent Oculus"), CardType::Creature, CREATURE_TYPE(Eye), nID,
		_T("2") BLUE_MANA_TEXT, Power(5), Life(5))
	, m_Dread(this)
{
	// As an additional cost to cast this spell, exile six cards from your graveyard.
	GetSpells().GetAt(0)->GetCost().AddExileGraveyardCardCost(6, CCardFilter::GetFilter(_T("cards")));

	// Flying
	// At the beginning of each opponent's upkeep, manifest dread. (AddStepTrigger without SetMonitorControllerOnly)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAbhorrentOculusCard::SetUpkeepContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAbhorrentOculusCard::BeforeDread));
	AddAbility(cpAbility.GetPointer());
}

bool CAbhorrentOculusCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController() && GetGame()->GetActivePlayer() != GetController();
}

bool CAbhorrentOculusCard::BeforeDread(CAbilityAction* pAction)
{
	m_Dread.ManifestDread(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CClammyProwlerCard::CClammyProwlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Clammy Prowler"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Horror), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(5))
{
	// Whenever this creature attacks, another target attacking creature can't be blocked this turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CClammyProwlerCard::BeforeUnblockable, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	pTargeting->SetExcludeOwnerCard();
}

bool CClammyProwlerCard::BeforeUnblockable(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddUnblockable(TRUE);
	return false;
}

//____________________________________________________________________________
//
CCreepingPeeperCard::CCreepingPeeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Creeping Peeper"), CardType::Creature, CREATURE_TYPE(Eye), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// {T}: Add {U}. Spend this mana only to cast an enchantment spell, unlock a door, or turn a permanent face up.
	// (not implemented: the mana can't be restricted)
}

//____________________________________________________________________________
//
CDaggermawMegalodonCard::CDaggermawMegalodonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Daggermaw Megalodon"), CardType::Creature, CREATURE_TYPE(Shark), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(7))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Islandcycling {2}
	AddTypeCycling(this, _T("2"), _T("Islands"));
}

//____________________________________________________________________________
//
CEnduringCuriosityCard::CEnduringCuriosityCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Enduring Curiosity"), CardType::GlobalEnchantment, nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Creature(this, DSK_ENDURING_CURIOSITY_TOKEN_NAME, DSK_ENDURING_CURIOSITY_TOKEN_ID)
{
	// Enchantment Creature - Cat Glimmer 4/3 (the IsAlsoA token, CDskEnchantmentCreatureSupport)

	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Whenever a creature you control deals combat damage to a player, draw a card. (one trigger for each creature, as
	// Bottomless Pool // Locker Room)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEnduringCuriosityCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEnduringCuriosityCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());

	// When Enduring Curiosity dies, if it was a creature, return it to the battlefield under its owner's control. It's an
	// enchantment. (It's not a creature.)
	m_Creature.AddEnduring();
}

bool CEnduringCuriosityCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	return GetZoneId() == ZoneId::Battlefield && pFromCard && pFromCard->GetController() == GetController() &&
		pToPlayer && pToPlayer != GetController();
}

bool CEnduringCuriosityCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CEntityTrackerCard::CEntityTrackerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Entity Tracker"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, draw a card.
	DskAddEerieTrigger(this, &CEntityTrackerCard::BeforeDraw);
}

bool CEntityTrackerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CErraticApparitionCard::CErraticApparitionCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Erratic Apparition"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, this creature gets +1/+1 until end
	// of turn.
	DskAddEerieTrigger(this, &CErraticApparitionCard::BeforePump);
}

bool CErraticApparitionCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +1, +1);
	return true;
}

//____________________________________________________________________________
//
CFearofFailedTestsCard::CFearofFailedTestsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fear of Failed Tests"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("4") BLUE_MANA_TEXT, Power(2), Life(7))
{
	// Whenever this creature deals combat damage to a player, draw that many cards. (the damage in nValue1)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFearofFailedTestsCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFearofFailedTestsCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CFearofFailedTestsCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	if (pFromCard != this || !pToPlayer || pToPlayer == GetController() || damage.m_nLifeDelta >= Life(0))
		return false;
	triggerContext.nValue1 = (DWORD)GET_INTEGER(-damage.m_nLifeDelta);
	return true;
}

bool CFearofFailedTestsCard::BeforeDraw(CAbilityAction* pAction)
{
	int nCount = GetTriggerValue1(pAction);
	if (nCount > 0)
		DrawCards(GetGame(), pAction->GetController(), nCount);
	return true;
}

//____________________________________________________________________________
//
CFearofFallingCard::CFearofFallingCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Fear of Falling"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
{
	// Flying
	// Whenever this creature attacks, target creature defending player controls gets -2/-0 and loses flying until your next turn.
	// (the defending player is the opponent)
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CFearofFallingCard::BeforeShrink, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CFearofFallingCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	ApplyCreatureUntilYourNextTurn(pCard, new CPowerModifier(Power(-2), FALSE), pAction->GetController());

	CCreatureKeywordModifier* pModifier = new CCreatureKeywordModifier();
	pModifier->GetModifier().SetOneTurnOnly(FALSE);
	pModifier->GetModifier().SetToRemove(CreatureKeyword::Flying);
	ApplyCreatureUntilYourNextTurn(pCard, pModifier, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CFearofImpostorsCard::CFearofImpostorsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fear of Impostors"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(2))
	, m_Dread(this)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, counter target spell. Its controller manifests dread.
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionCost(_T(""));
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Stack);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardKeywordComparer(CardKeyword::CantBeCountered, false)));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CFearofIsolationCard::CFearofIsolationCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Fear of Isolation"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// As an additional cost to cast this spell, return a permanent you control to its owner's hand. (as Kaladesh)
	GetSpells().GetAt(0)->GetCost().AddReturnFromPlayCardCost(1, CCardFilter::GetFilter(_T("permanents")));

	// Flying
}

//____________________________________________________________________________
//
CFloodpitsDrownerCard::CFloodpitsDrownerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Floodpits Drowner"), CardType::Creature, CREATURE_TYPE(Merfolk), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, tap target creature an opponent controls and put a stun counter on it.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CFloodpitsDrownerCard::BeforeStun, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// {1}{U}, {T}: Shuffle this creature and target creature with a stun counter on it into their owners' libraries.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") BLUE_MANA_TEXT,
			new AndCardComparer(new AnyCreatureComparer, new CardCounterComparer<std::greater_equal<int>>(STUN_COUNTER, 1)), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Shuffle this creature and target creature with a stun counter on it into their owners' libraries. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFloodpitsDrownerCard::BeforeShuffle));
	AddAbility(cpAbility.GetPointer());
}

bool CFloodpitsDrownerCard::BeforeStun(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
		CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pCard);
	}
	return false;
}

bool CFloodpitsDrownerCard::BeforeShuffle(CAbilityAction* pAction)
{
	CCard* pCards[2] = { this, pAction->GetAssociatedCard() };
	for (int i = 0; i < 2; ++i)
	{
		CCard* pCard = pCards[i];
		if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others).ApplyTo(pCard);
		pCard->GetOwner()->GetZoneById(ZoneId::Library)->Shuffle();
	}
	return false;
}

//____________________________________________________________________________
//
CGhostlyKeybearerCard::CGhostlyKeybearerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Ghostly Keybearer"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGhostlyKeybearerCard::OnDoorSelected))
{
	// Flying
	// Whenever this creature deals combat damage to a player, unlock a locked door of up to one target Room you control. ("up
	// to one": the trigger is optional)
	CTargeting* pTargeting = AddCombatDamagePlayerTargetTrigger(this, &CGhostlyKeybearerCard::BeforeUnlock, Characteristic::Positive,
		true);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new DskRoomComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CGhostlyKeybearerCard::BeforeUnlock(CAbilityAction* pAction)
{
	CDskRoomBase* pRoom = dynamic_cast<CDskRoomBase*>(pAction->GetAssociatedCard());
	if (!pRoom || pRoom->GetZoneId() != ZoneId::Battlefield)
		return false;

	std::vector<SelectionEntry> entries;
	for (int nDoor = 0; nDoor < 2; ++nDoor)
		if (!pRoom->IsUnlocked(nDoor))
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)nDoor;
			entry.cpAssociatedCard = pRoom;
			entry.strText.Format(nDoor == 0 ? _T("Unlock the left door of %s") : _T("Unlock the right door of %s"),
				(LPCTSTR)pRoom->GetCardName(TRUE));
			entries.push_back(entry);
		}

	if (entries.size() == 1)
		pRoom->Unlock((int)entries[0].dwContext, TRUE);
	else if (entries.size() > 1)
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pRoom);
	return false;
}

void CGhostlyKeybearerCard::OnDoorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CDskRoomBase* pRoom = (CDskRoomBase*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && pRoom && pRoom->GetZoneId() == ZoneId::Battlefield && !pRoom->IsUnlocked((int)it->dwContext))
			pRoom->Unlock((int)it->dwContext, TRUE);
}

//____________________________________________________________________________
//
COverlordoftheFloodpitsCard::COverlordoftheFloodpitsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Overlord of the Floodpits"), CardType::GlobalEnchantment, nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Creature(this, DSK_OVERLORD_FLOODPITS_TOKEN_NAME, DSK_OVERLORD_FLOODPITS_TOKEN_ID)
{
	// Enchantment Creature - Avatar Horror 5/3 with flying (the IsAlsoA token, CDskEnchantmentCreatureSupport)

	// Impending 4-{1}{U}{U}
	m_Creature.AddImpending(4, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT);

	// Whenever this permanent enters or attacks, draw two cards, then discard a card.
	AddEnterTrigger(this, &COverlordoftheFloodpitsCard::BeforeLoot);

	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &COverlordoftheFloodpitsCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COverlordoftheFloodpitsCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool COverlordoftheFloodpitsCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return LciIsVehicleAttacking(this, pCreature);
}

bool COverlordoftheFloodpitsCard::BeforeLoot(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	DiscardCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CParanormalAnalystCard::CParanormalAnalystCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Paranormal Analyst"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// Whenever you manifest dread, put a card you put into your graveyard this way into your hand. (CDskManifestDreadSupport
	// fires DSK_MANIFEST_DREAD_TRIGGER_ID on the card put into the graveyard)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetTriggerIndex(DSK_MANIFEST_DREAD_TRIGGER_ID);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CParanormalAnalystCard::SetDreadContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CParanormalAnalystCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CParanormalAnalystCard::SetDreadContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	if (!pCard || pCard->GetOwner() != GetController())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CParanormalAnalystCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CPiranhaFlyCard::CPiranhaFlyCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Piranha Fly"), CardType::Creature, CREATURE_TYPE2(Fish, Insect), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Flying
	// This creature enters tapped.
	SetIntoPlayTapped();
}

//____________________________________________________________________________
//
CScrabblingSkullcrabCard::CScrabblingSkullcrabCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scrabbling Skullcrab"), CardType::Creature, CREATURE_TYPE2(Crab, Skeleton), nID,
		BLUE_MANA_TEXT, Power(0), Life(3))
{
	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, target player mills two cards.
	DskAddEeriePlayerTargetTrigger(this, &CScrabblingSkullcrabCard::BeforeMill, Characteristic::Negative);
}

bool CScrabblingSkullcrabCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 2);
	return false;
}

//____________________________________________________________________________
//
CSilentHallcreeperCard::CSilentHallcreeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Silent Hallcreeper"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Horror), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(1))
	, m_nChosen(0)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSilentHallcreeperCard::OnModeSelected))
{
	// This creature can't be blocked.
	GetCreatureKeyword()->AddUnblockable(FALSE);

	// Whenever this creature deals combat damage to a player, choose one that hasn't been chosen -
	// * Put two +1/+1 counters on this creature.
	// * Draw a card.
	// * This creature becomes a copy of another target creature you control. (not implemented: it can't become a copy)
	AddCombatDamagePlayerTrigger(this, &CSilentHallcreeperCard::BeforeChoose);
}

bool CSilentHallcreeperCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	LPCTSTR texts[2] = { _T("Put two +1/+1 counters on this creature"), _T("Draw a card") };
	for (int i = 0; i < 2; ++i)
		if (!(m_nChosen & (1 << i)))
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)i;
			entry.strText = texts[i];
			entries.push_back(entry);
		}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CSilentHallcreeperCard::OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext > 1)
			continue;
		m_nChosen |= (1 << it->dwContext);
		if (it->dwContext == 0)
		{
			if (GetZoneId() == ZoneId::Battlefield)
				AddPlusCounter(this, 2);
		}
		else
			DrawCards(GetGame(), pSelectionPlayer, 1);
	}
}

//____________________________________________________________________________
//
CStalkedResearcherCard::CStalkedResearcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stalked Researcher"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, this creature can attack this turn
	// as though it didn't have defender. (as Steelclad Spirit in Crimson Vow)
	DskAddEerieTrigger(this, &CStalkedResearcherCard::BeforeAttack);
}

bool CStalkedResearcherCard::BeforeAttack(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddDefenderMayAttack(TRUE);
	return true;
}

//____________________________________________________________________________
//
CTunnelSurveyorCard::CTunnelSurveyorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tunnel Surveyor"), CardType::Creature, CREATURE_TYPE2(Human, Detective), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, create a 1/1 white Glimmer enchantment creature token.
	AddEnterTrigger(this, &CTunnelSurveyorCard::BeforeGlimmer);
}

bool CTunnelSurveyorCard::BeforeGlimmer(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_GLIMMER_A_TOKEN_NAME, DSK_GLIMMER_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CUnwillingVesselCard::CUnwillingVesselCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unwilling Vessel"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
	, m_nLastCounters(0)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, put a possession counter on this
	// creature.
	DskAddEerieTrigger(this, &CUnwillingVesselCard::BeforeCounter);

	// When this creature dies, create an X/X blue Spirit creature token with flying, where X is the number of counters on this
	// creature. (the counters are noted as it leaves the battlefield, in Move)
	AddDiesTrigger(this, &CUnwillingVesselCard::BeforeSpirit);
}

void CUnwillingVesselCard::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType,
	CardPlacement cardPlacement, BOOL can_dredge)
{
	if (GetZoneId() == ZoneId::Battlefield)
	{
		int nCounters = 0;
		GetCounterContainer()->ForEachCounter([&nCounters](Counter* pCounter)
		{
			if (pCounter->GetCount() > 0)
				nCounters += pCounter->GetCount();
		});
		m_nLastCounters = nCounters;
	}

	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);
}

bool CUnwillingVesselCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(DSK_POSSESSION_COUNTER, +1).ApplyTo(this);
	return true;
}

bool CUnwillingVesselCard::BeforeSpirit(CAbilityAction* pAction)
{
	CreateTokensWithCounters(this, pAction->GetController(), DSK_SPIRIT_AN_TOKEN_NAME, DSK_SPIRIT_AN_TOKEN_ID, 1, m_nLastCounters);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Duskmourn: House of Horror (DSK): multicolored and colorless creatures

#define DSK_INSECT_AC_TOKEN_NAME	_T("Insect (AC)")
#define DSK_INSECT_AC_TOKEN_ID		55332
#define DSK_PRIMO_TOKEN_NAME		_T("Primo, the Indivisible")
#define DSK_PRIMO_TOKEN_ID			55333
#define DSK_SHARD_TOKEN_NAME		_T("Shard")
#define DSK_SHARD_TOKEN_ID			55146

//____________________________________________________________________________
//
CArabellaAbandonedDollCard::CArabellaAbandonedDollCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Arabella, Abandoned Doll"), CardType::_ArtifactCreature | CardType::Legendary, CREATURE_TYPE(Toy), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, Power(1), Life(3))
{
	// Whenever Arabella attacks, it deals X damage to each opponent and you gain X life, where X is the number of creatures you
	// control with power 2 or less.
	AddSelfAttackTrigger(this, &CArabellaAbandonedDollCard::BeforeDrain);
}

bool CArabellaAbandonedDollCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = 0;
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature() && DskGetPower(battlefield.GetAt(i)) <= 2)
			++nX;
	if (nX > 0)
	{
		DamageEachOpponent(this, pController, nX);
		GainLife(this, pController, nX);
	}
	return true;
}

//____________________________________________________________________________
//
CBroodspinnerCard::CBroodspinnerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Broodspinner"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, surveil 2.
	AddEnterTrigger(this, &CBroodspinnerCard::BeforeSurveil);

	// {4}{B}{G}, {T}, Sacrifice this creature: Create a number of 1/1 black and green Insect creature tokens with flying equal to
	// the number of card types among cards in your graveyard. (counted on resolution, with this creature already there)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") BLACK_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Create 1/1 Insects with flying (one for each card type in your graveyard). Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBroodspinnerCard::BeforeInsects));
	AddAbility(cpAbility.GetPointer());
}

bool CBroodspinnerCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CBroodspinnerCard::BeforeInsects(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = DskCountGraveyardCardTypes(pController);
	if (nCount > 0)
		CreateTokens(GetGame(), pController, DSK_INSECT_AC_TOKEN_NAME, DSK_INSECT_AC_TOKEN_ID, nCount);
	return true;
}

//____________________________________________________________________________
//
CFearofInfinityCard::CFearofInfinityCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Fear of Infinity"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nightmare), nID,
		_T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Flying, lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// This creature can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, you may return this card from your
	// graveyard to your hand. (the two triggers of DskAddEerieTrigger, working from the graveyard)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFearofInfinityCard::SetEnchantmentContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFearofInfinityCard::BeforeReturn));
		cpAbility->AddAbilityTag(AbilityTag(ZoneId::Graveyard, ZoneId::Hand));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetTriggerIndex(DSK_ROOM_UNLOCKED_TRIGGER_ID);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
		cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Graveyard);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFearofInfinityCard::SetRoomContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFearofInfinityCard::BeforeReturn));
		cpAbility->AddAbilityTag(AbilityTag(ZoneId::Graveyard, ZoneId::Hand));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CFearofInfinityCard::SetEnchantmentContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetZoneId() == ZoneId::Graveyard && pCard && pCard != this && pCard->GetController() == GetOwner();
}

bool CFearofInfinityCard::SetRoomContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	return GetZoneId() == ZoneId::Graveyard && pCard && pCard->GetController() == GetOwner();
}

bool CFearofInfinityCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, GetOwner()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CGremlinTamerCard::CGremlinTamerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gremlin Tamer"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, create a 1/1 red Gremlin creature
	// token.
	DskAddEerieTrigger(this, &CGremlinTamerCard::BeforeGremlin);
}

bool CGremlinTamerCard::BeforeGremlin(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_GREMLIN_A_TOKEN_NAME, DSK_GREMLIN_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CInquisitiveGlimmerCard::CInquisitiveGlimmerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Inquisitive Glimmer"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Fox, Glimmer), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Enchantment spells you cast cost {1} less to cast. (as Artist's Talent in BLB)
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this,
			new CardTypeComparer(CardType::_Enchantment, false), _T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());

	// Unlock costs you pay cost {1} less. (not implemented: the unlock abilities have fixed costs)
}

//____________________________________________________________________________
//
CIntrudingSoulragerCard::CIntrudingSoulragerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Intruding Soulrager"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
	, m_RoomFilter(_T("a Room"), _T("Rooms"), new DskRoomComparer)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {T}, Sacrifice a Room: This creature deals 2 damage to each opponent. Draw a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_RoomFilter);
	cpAbility->SetAbilityText(_T("This creature deals 2 damage to each opponent. Draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIntrudingSoulragerCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CIntrudingSoulragerCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 2);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMarinaVendrellCard::CMarinaVendrellCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Marina Vendrell"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMarinaVendrellCard::OnDoorSelected))
{
	// When Marina Vendrell enters, reveal the top seven cards of your library. Put all enchantment cards from among them into your
	// hand and the rest on the bottom of your library in a random order.
	AddEnterTrigger(this, &CMarinaVendrellCard::BeforeReveal);

	// {T}: Lock or unlock a door of target Room you control. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new DskRoomComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Lock or unlock a door of target Room you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMarinaVendrellCard::BeforeDoor));
	AddAbility(cpAbility.GetPointer());
}

bool CMarinaVendrellCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);

	CCountedCardContainer top;
	for (int i = pLibrary->GetSize() - 1; i >= 0 && top.GetSize() < 7; --i)
		top.AddCard(pLibrary->GetAt(i), CardPlacement::Bottom);

	CardTypeComparer enchantments(CardType::_Enchantment, false);
	CCountedCardContainer rest;
	for (int i = 0; i < top.GetSize(); ++i)
	{
		CCard* pCard = top.GetAt(i);
		if (enchantments(pCard))
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
		else
			rest.AddCard(pCard, CardPlacement::Top);
	}
	PutOnBottomRandomly(pController, rest);
	return true;
}

bool CMarinaVendrellCard::BeforeDoor(CAbilityAction* pAction)
{
	CDskRoomBase* pRoom = dynamic_cast<CDskRoomBase*>(pAction->GetAssociatedCard());
	if (!pRoom || pRoom->GetZoneId() != ZoneId::Battlefield)
		return false;

	std::vector<SelectionEntry> entries;
	for (int nDoor = 0; nDoor < 2; ++nDoor)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)nDoor;
		entry.cpAssociatedCard = pRoom;
		if (pRoom->IsUnlocked(nDoor))
			entry.strText.Format(nDoor == 0 ? _T("Lock the left door of %s") : _T("Lock the right door of %s"),
				(LPCTSTR)pRoom->GetCardName(TRUE));
		else
			entry.strText.Format(nDoor == 0 ? _T("Unlock the left door of %s") : _T("Unlock the right door of %s"),
				(LPCTSTR)pRoom->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pRoom);
	return false;
}

void CMarinaVendrellCard::OnDoorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CDskRoomBase* pRoom = (CDskRoomBase*)dwContext1;
	if (!pRoom || pRoom->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext > 1)
			continue;
		int nDoor = (int)it->dwContext;
		if (pRoom->IsUnlocked(nDoor))
			pRoom->Lock(nDoor);
		else
			pRoom->Unlock(nDoor, TRUE);
	}
}

//____________________________________________________________________________
//
CNashiSearcherintheDarkCard::CNashiSearcherintheDarkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nashi, Searcher in the Dark"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Rat, Ninja, Wizard), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CNashiSearcherintheDarkCard::OnCardsSelected))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever Nashi deals combat damage to a player, you mill that many cards. You may put any number of legendary and/or
	// enchantment cards from among them into your hand. If you put no cards into your hand this way, put a +1/+1 counter on
	// Nashi. (the damage in nValue1, as Fear of Failed Tests)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNashiSearcherintheDarkCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNashiSearcherintheDarkCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());
}

bool CNashiSearcherintheDarkCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	if (pFromCard != this || !pToPlayer || pToPlayer == GetController() || damage.m_nLifeDelta >= Life(0))
		return false;
	triggerContext.nValue1 = (DWORD)GET_INTEGER(-damage.m_nLifeDelta);
	return true;
}

bool CNashiSearcherintheDarkCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = GetTriggerValue1(pAction);
	if (nCount <= 0)
		return true;

	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCountedCardContainer milled;
	for (int i = pLibrary->GetSize() - 1; i >= 0 && milled.GetSize() < nCount; --i)
		milled.AddCard(pLibrary->GetAt(i), CardPlacement::Bottom);
	Mill(pController, nCount);

	CardTypeComparer eligible(CardType::Legendary | CardType::_Enchantment, false);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < milled.GetSize(); ++i)
	{
		CCard* pCard = milled.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard || !eligible(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	if (entries.empty())
	{
		if (GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 1);
	}
	else
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pController);
	return true;
}

void CNashiSearcherintheDarkCard::OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nPut = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || !pCard || pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Hand)
			++nPut;
	}
	if (nPut == 0 && GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
}

//____________________________________________________________________________
//
CNikoLightofHopeCard::CNikoLightofHopeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Niko, Light of Hope"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(4))
{
	// When Niko enters, create two Shard tokens.
	AddEnterTrigger(this, &CNikoLightofHopeCard::BeforeShards);

	// {2}, {T}: Exile target nonlegendary creature you control. Shards you control become copies of it until the next end step.
	// Return it to the battlefield under its owner's control at the beginning of the next end step. (not implemented: permanents
	// can't become copies)
}

bool CNikoLightofHopeCard::BeforeShards(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_SHARD_TOKEN_NAME, DSK_SHARD_TOKEN_ID, 2);
	return true;
}

//____________________________________________________________________________
//
CObliviousBookwormCard::CObliviousBookwormCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Oblivious Bookworm"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3))
	, m_nFaceTurn(-1)
{
	// The permanents that enter face down under your control and the ones turned face up are noted (as Cryptid Inspector; the
	// triggers don't resolve)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new DskFaceDownComparer);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CObliviousBookwormCard::SetFaceDownContext));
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
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CObliviousBookwormCard::SetFaceUpContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, you may draw a card. If you do, discard a card unless a permanent entered the battlefield
	// face down under your control this turn or you turned a permanent face up this turn.
	AddStepTrigger<CObliviousBookwormCard>(this, NodeId::EndStep, true, NULL, &CObliviousBookwormCard::BeforeDraw);
}

bool CObliviousBookwormCard::SetFaceDownContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nFaceTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CObliviousBookwormCard::SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	m_nFaceTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CObliviousBookwormCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	if (m_nFaceTurn != GetGame()->GetGameTurnNumber())
		DiscardCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CRipSpawnHunterCard::CRipSpawnHunterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rip, Spawn Hunter"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Survivor), nID,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRipSpawnHunterCard::OnCardsSelected))
{
	// Survival - At the beginning of your second main phase, if Rip is tapped, reveal the top X cards of your library, where X is
	// its power. Put any number of creature and/or Vehicle cards with different powers from among them into your hand. Put the
	// rest on the bottom of your library in a random order. (only creature cards; if two chosen cards have the same power, only
	// the first one is put into the hand)
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CRipSpawnHunterCard::SetSurvivalContext, &CRipSpawnHunterCard::BeforeReveal);
}

bool CRipSpawnHunterCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return DskIsSurvival(this);
}

bool CRipSpawnHunterCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	int nX = DskGetPower(this);

	m_Revealed.RemoveAll();
	for (int i = pLibrary->GetSize() - 1; i >= 0 && m_Revealed.GetSize() < nX; --i)
		m_Revealed.AddCard(pLibrary->GetAt(i), CardPlacement::Bottom);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < m_Revealed.GetSize(); ++i)
	{
		CCard* pCard = m_Revealed.GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s (power %d) into your hand"), (LPCTSTR)pCard->GetCardName(TRUE), DskGetPower(pCard));
		entries.push_back(entry);
	}

	if (entries.empty())
	{
		CCountedCardContainer rest;
		for (int i = 0; i < m_Revealed.GetSize(); ++i)
			rest.AddCard(m_Revealed.GetAt(i), CardPlacement::Top);
		m_Revealed.RemoveAll();
		PutOnBottomRandomly(pController, rest);
	}
	else
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pController);
	return true;
}

void CRipSpawnHunterCard::OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	std::set<int> powers;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || !pCard || pCard->GetZoneId() != ZoneId::Library)
			continue;
		int nPower = DskGetPower(pCard);
		if (powers.find(nPower) != powers.end())
			continue;
		powers.insert(nPower);
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}

	CCountedCardContainer rest;
	for (int i = 0; i < m_Revealed.GetSize(); ++i)
		if (m_Revealed.GetAt(i)->GetZoneId() == ZoneId::Library)
			rest.AddCard(m_Revealed.GetAt(i), CardPlacement::Top);
	m_Revealed.RemoveAll();
	PutOnBottomRandomly(pSelectionPlayer, rest);
}

//____________________________________________________________________________
//
CSawbladeSkinripperCard::CSawbladeSkinripperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sawblade Skinripper"), CardType::Creature, CREATURE_TYPE2(Human, Assassin), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT, Power(3), Life(2))
	, m_SacrificeFilter(_T("another creature or enchantment"), _T("other creatures or enchantments"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
	, m_nSacrificeTurn(-1)
	, m_nSacrificeCount(0)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// {2}, Sacrifice another creature or enchantment: Put a +1/+1 counter on this creature.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->SetAbilityText(_T("Put a +1/+1 counter on this creature. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSawbladeSkinripperCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// The permanents you sacrifice are counted each turn (as Popular Egotist; the trigger doesn't resolve)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSawbladeSkinripperCard::SetSacrificeContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, if you sacrificed one or more permanents this turn, this creature deals that much damage
	// to any target.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::EndStep, &CSawbladeSkinripperCard::SetEndContext,
		&CSawbladeSkinripperCard::BeforeDamage, Characteristic::Negative);
	SetAnyTarget(pTargeting);
}

bool CSawbladeSkinripperCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

bool CSawbladeSkinripperCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Sacrifice)
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nSacrificeTurn != nTurn)
	{
		m_nSacrificeTurn = nTurn;
		m_nSacrificeCount = 0;
	}
	++m_nSacrificeCount;
	return false;
}

bool CSawbladeSkinripperCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nSacrificeTurn == GetGame()->GetGameTurnNumber() && m_nSacrificeCount > 0;
}

bool CSawbladeSkinripperCard::BeforeDamage(CAbilityAction* pAction)
{
	int nDamage = (m_nSacrificeTurn == GetGame()->GetGameTurnNumber()) ? m_nSacrificeCount : 0;
	if (nDamage > 0)
		DealDamageToAnyTarget(this, pAction, nDamage);
	return false;
}

//____________________________________________________________________________
//
CShrewdStorytellerCard::CShrewdStorytellerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shrewd Storyteller"), CardType::Creature, CREATURE_TYPE2(Human, Survivor), nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Survival - At the beginning of your second main phase, if this creature is tapped, put a +1/+1 counter on target creature.
	AddStepTargetTrigger(this, NodeId::MainPhaseStep, &CShrewdStorytellerCard::SetSurvivalContext,
		&CShrewdStorytellerCard::BeforeCounter, Characteristic::Positive);
}

bool CShrewdStorytellerCard::SetSurvivalContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return DskIsSurvival(this);
}

bool CShrewdStorytellerCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CShroudstomperCard::CShroudstomperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shroudstomper"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(5))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever this creature enters or attacks, each opponent loses 2 life. You gain 2 life and draw a card.
	AddEnterTrigger(this, &CShroudstomperCard::BeforeDrain);
	AddSelfAttackTrigger(this, &CShroudstomperCard::BeforeDrain);
}

bool CShroudstomperCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	EachOpponentLosesLife(this, pController, 2);
	GainLife(this, pController, 2);
	DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CSkullsnapNuisanceCard::CSkullsnapNuisanceCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Skullsnap Nuisance"), CardType::Creature, CREATURE_TYPE2(Insect, Skeleton), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(4))
{
	// Flying
	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, surveil 1.
	DskAddEerieTrigger(this, &CSkullsnapNuisanceCard::BeforeSurveil);
}

bool CSkullsnapNuisanceCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTheSwarmweaverCard::CTheSwarmweaverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("The Swarmweaver"), CardType::_ArtifactCreature | CardType::Legendary, CREATURE_TYPE(Scarecrow), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(3))
{
	// When The Swarmweaver enters, create two 1/1 black and green Insect creature tokens with flying.
	AddEnterTrigger(this, &CTheSwarmweaverCard::BeforeInsects);

	// Delirium - As long as there are four or more card types among cards in your graveyard, Insects and Spiders you control get
	// +1/+1 and have deathtouch.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(
				new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Insect), false),
					new CreatureTypeComparer(CREATURE_TYPE(Spider), false)),
				new DskDeliriumComparer(TRUE)),
			Power(+1), Life(+1)));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Deathtouch);
	AddAbility(cpAbility.GetPointer());
}

bool CTheSwarmweaverCard::BeforeInsects(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DSK_INSECT_AC_TOKEN_NAME, DSK_INSECT_AC_TOKEN_ID, 2);
	return true;
}

//____________________________________________________________________________
//
CUndeadSprinterCard::CUndeadSprinterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Undead Sprinter"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
	, m_nDiedTurn(-1)
	, m_bFromGraveyard(FALSE)
	, m_cpListener(VAR_NAME(m_cpListener), CardMovementEventSource::Listener::EventCallback(this, &CUndeadSprinterCard::OnZoneChanged))
{
	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// You may cast this card from your graveyard if a non-Zombie creature died this turn. If you do, this creature enters with a
	// +1/+1 counter on it. (as Gravecrawler in Dark Ascension; the deaths are noted in any zone, as Cackling Slasher)
	{
		counted_ptr<CGenericSpell> cpSpell(
			::CreateObject<CGenericSpell>(this, AbilityType::Creature, BLACK_MANA_TEXT RED_MANA_TEXT));
		cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
		cpSpell->SetGraveyardOnly();
		cpSpell->SetAbilityText(_T("Casts from your graveyard"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUndeadSprinterCard::OnGraveyardCast));
		AddPlayableIf(this, cpSpell.GetPointer(), &CUndeadSprinterCard::CanCastFromGraveyard);
		AddSpell(cpSpell.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CUndeadSprinterCard::SetDiesContext));
		AddAbility(cpAbility.GetPointer());
	}

	GetMovedEventSource()->AddListener(m_cpListener.GetPointer());
}

BOOL CUndeadSprinterCard::CanCastFromGraveyard(BOOL bIncludeTricks)
{
	return m_nDiedTurn == GetGame()->GetGameTurnNumber();
}

bool CUndeadSprinterCard::OnGraveyardCast(CAbilityAction* pAction)
{
	m_bFromGraveyard = TRUE;
	return true;
}

bool CUndeadSprinterCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard && !CreatureTypeComparer(CREATURE_TYPE(Zombie), false)(pCard))
		m_nDiedTurn = GetGame()->GetGameTurnNumber();
	return false;
}

void CUndeadSprinterCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone || pToZone->GetZoneId() == ZoneId::Stack)
		return;
	if (pToZone->GetZoneId() == ZoneId::Battlefield && pFromZone->GetZoneId() != ZoneId::Battlefield && m_bFromGraveyard)
		AddPlusCounter(this, 1);
	m_bFromGraveyard = FALSE;
}

//____________________________________________________________________________
//
CVictorValgavothsSeneschalCard::CVictorValgavothsSeneschalCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Victor, Valgavoth's Seneschal"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Warlock), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
	, m_nTurn(-1)
	, m_nCount(0)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CVictorValgavothsSeneschalCard::OnCreatureSelected))
{
	// Eerie - Whenever an enchantment you control enters and whenever you fully unlock a Room, surveil 2 if this is the first time
	// this ability has resolved this turn. If it's the second time, each opponent discards a card. If it's the third time, put a
	// creature card from a graveyard onto the battlefield under your control.
	DskAddEerieTrigger(this, &CVictorValgavothsSeneschalCard::BeforeEerie);
}

bool CVictorValgavothsSeneschalCard::BeforeEerie(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nTurn != nTurn)
	{
		m_nTurn = nTurn;
		m_nCount = 0;
	}
	++m_nCount;

	if (m_nCount == 1)
		CSurveilModifier(GetGame(), 2, this).ApplyTo(pController);
	else if (m_nCount == 2)
	{
		std::vector<CPlayer*> opponents;
		DskGetOpponents(GetGame(), pController, opponents);
		for (size_t i = 0; i < opponents.size(); ++i)
			DiscardCards(GetGame(), opponents[i], 1);
	}
	else if (m_nCount == 3)
	{
		std::vector<SelectionEntry> entries;
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		{
			const CCountedCardContainer& graveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard)->GetCardContainer();
			for (int i = 0; i < graveyard.GetSize(); ++i)
			{
				CCard* pCard = graveyard.GetAt(i);
				if (!pCard->GetCardType().IsCreature())
					continue;
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(_T("Put %s onto the battlefield"), (LPCTSTR)pCard->GetCardName(TRUE));
				entries.push_back(entry);
			}
		}
		if (!entries.empty())
			m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	}
	return true;
}

void CVictorValgavothsSeneschalCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, FALSE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CWildfireWickerfolkCard::CWildfireWickerfolkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wildfire Wickerfolk"), CardType::_ArtifactCreature, CREATURE_TYPE(Scarecrow), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Delirium - This creature gets +1/+1 and has trample as long as there are four or more card types among cards in your
	// graveyard.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new DskDeliriumComparer(TRUE)),
			Power(+1), Life(+1), CreatureKeyword::Trample));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CWinterMisanthropicGuideCard::CWinterMisanthropicGuideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Winter, Misanthropic Guide"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(4))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// At the beginning of your upkeep, each player draws two cards.
	AddStepTrigger<CWinterMisanthropicGuideCard>(this, NodeId::UpkeepStep, false, NULL, &CWinterMisanthropicGuideCard::BeforeDraw);

	// Delirium - As long as there are four or more card types among cards in your graveyard, each opponent's maximum hand size is
	// equal to seven minus the number of those card types. (not implemented: the maximum hand size can't be changed)
}

bool CWinterMisanthropicGuideCard::BeforeDraw(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		DrawCards(GetGame(), GetGame()->GetPlayer(ip), 2);
	return true;
}

//____________________________________________________________________________
//
CZimoneAllQuestioningCard::CZimoneAllQuestioningCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zimone, All-Questioning"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(1), Life(1))
	, m_nLandTurn(-1)
{
	// The lands that enter under your control are noted (the trigger doesn't resolve)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CZimoneAllQuestioningCard::SetLandContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, if a land entered the battlefield under your control this turn and you control a prime
	// number of lands, create Primo, the Indivisible, a legendary 0/0 green and blue Fractal creature token, then put that many
	// +1/+1 counters on it.
	AddStepTrigger(this, NodeId::EndStep, false, &CZimoneAllQuestioningCard::SetEndContext, &CZimoneAllQuestioningCard::BeforePrimo);
}

bool CZimoneAllQuestioningCard::SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nLandTurn = GetGame()->GetGameTurnNumber();
	return false;
}

int CZimoneAllQuestioningCard::CountYourLands() const
{
	CPlayer* pController = GetController();
	if (!pController)
		return 0;
	CardTypeComparer lands(CardType::_Land, false);
	int nCount = 0;
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (lands(battlefield.GetAt(i)))
			++nCount;
	return nCount;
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

bool CZimoneAllQuestioningCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nLandTurn == GetGame()->GetGameTurnNumber() && DskIsPrime(CountYourLands());
}

bool CZimoneAllQuestioningCard::BeforePrimo(CAbilityAction* pAction)
{
	int nLands = CountYourLands();
	if (DskIsPrime(nLands))
		CreateTokensWithCounters(this, pAction->GetController(), DSK_PRIMO_TOKEN_NAME, DSK_PRIMO_TOKEN_ID, 1, nLands);
	return true;
}

//____________________________________________________________________________
//
CAttackintheBoxCard::CAttackintheBoxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Attack-in-the-Box"), CardType::_ArtifactCreature, CREATURE_TYPE(Toy), nID,
		_T("3"), Power(2), Life(4))
{
	// Whenever this creature attacks, you may have it get +4/+0 until end of turn. If you do, sacrifice it at the beginning of the
	// next end step. (the sacrifice as Blitz)
	AddSelfAttackTrigger(this, &CAttackintheBoxCard::BeforePump, true);
}

bool CAttackintheBoxCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	PumpCreature(this, +4, +0);
	CCountedCardContainer subjects;
	subjects.AddCard(this, CardPlacement::Top);
	CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &subjects).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFriendlyTeddyCard::CFriendlyTeddyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Friendly Teddy"), CardType::_ArtifactCreature, CREATURE_TYPE2(Bear, Toy), nID,
		_T("2"), Power(2), Life(2))
{
	// When this creature dies, each player draws a card.
	AddDiesTrigger(this, &CFriendlyTeddyCard::BeforeDraw);
}

bool CFriendlyTeddyCard::BeforeDraw(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		DrawCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	return true;
}

//____________________________________________________________________________
//
CMalevolentChandelierCard::CMalevolentChandelierCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Malevolent Chandelier"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("6"), Power(4), Life(4))
{
	// Flying
	// {2}: Put target card from a graveyard on the bottom of its owner's library. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new TrueCardComparer, FALSE));
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Put target card from a graveyard on the bottom of its owner's library. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMalevolentChandelierCard::BeforeBottom));
	AddAbility(cpAbility.GetPointer());
}

bool CMalevolentChandelierCard::BeforeBottom(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others);
		pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
