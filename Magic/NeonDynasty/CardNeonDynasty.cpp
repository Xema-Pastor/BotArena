#include "stdafx.h"
#include "CardNeonDynasty.h"

#define new DEBUG_NEW

#define DEFINE_CARD(C)	\
	if (!_tcslen(strCardName))	\
	{ cardClassNames.push_back(_T(#C)); }	\
	else	\
	if (!_tcsicmp(strCardName, _T(#C))) { cpCard = counted_ptr<CCard>(new C(pGame, uID)); break; }

//____________________________________________________________________________
//
// Helpers (from Ixalan, see no_vale/PATRONES_MOTOR.md)

// Classes of Adventures in the Forgotten Realms and the combat damage trigger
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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CBoseijuWhoEnduresCard);
		DEFINE_CARD(CEiganjoSeatoftheEmpireCard);
		DEFINE_CARD(CMechHangarCard);
		DEFINE_CARD(COtawaraSoaringCityCard);
		DEFINE_CARD(CRoadsideReliquaryCard);
		DEFINE_CARD(CSecludedCourtyardCard);
		DEFINE_CARD(CSokenzanCrucibleofDefianceCard);
		DEFINE_CARD(CTakenumaAbandonedMireCard);
		DEFINE_CARD(CUnchartedHavenCard);
		DEFINE_CARD(CKaitoShizukiCard);
		DEFINE_CARD(CTamiyoCompleatedSageCard);
		DEFINE_CARD(CTezzeretBetrayerofFleshCard);
		DEFINE_CARD(CTheWanderingEmperorCard);
		DEFINE_CARD(CAkkiWarPaintCard);
		DEFINE_CARD(CAwakenedAwarenessCard);
		DEFINE_CARD(CAzusasManyJourneysCard);
		DEFINE_CARD(CLikenessoftheSeekerCard);
		DEFINE_CARD(CBefriendingtheMothsCard);
		DEFINE_CARD(CImperialMothCard);
		DEFINE_CARD(CBeholdtheUnspeakableCard);
		DEFINE_CARD(CVisionoftheUnspeakableCard);
		DEFINE_CARD(CBorntoDriveCard);
		DEFINE_CARD(CBoseijuReachesSkywardCard);
		DEFINE_CARD(CBranchofBoseijuCard);
		DEFINE_CARD(CCarefulCultivationCard);
		DEFINE_CARD(CClawingTormentCard);
		DEFINE_CARD(CCracklingEmergenceCard);
		DEFINE_CARD(CEraofEnlightenmentCard);
		DEFINE_CARD(CHandofEnlightenmentCard);
		DEFINE_CARD(CFableoftheMirrorBreakerCard);
		DEFINE_CARD(CReflectionofKikiJikiCard);
		DEFINE_CARD(CFavorofJukaiCard);
		DEFINE_CARD(CGiftofWrathCard);
		DEFINE_CARD(CGraftedGrowthCard);
		DEFINE_CARD(CHarmoniousEmergenceCard);
		DEFINE_CARD(CHidetsuguConsumesAllCard);
		DEFINE_CARD(CVesseloftheAllConsumingCard);
		DEFINE_CARD(CHistoriansWisdomCard);
		DEFINE_CARD(CIntercessorsArrestCard);
		DEFINE_CARD(CInventiveIterationCard);
		DEFINE_CARD(CLivingBreakthroughCard);
		DEFINE_CARD(CInvigoratingHotSpringCard);
		DEFINE_CARD(CJuganDefendstheTempleCard);
		DEFINE_CARD(CRemnantoftheRisingStarCard);
		DEFINE_CARD(CKumanoFacesKakkazanCard);
		DEFINE_CARD(CEtchingofKumanoCard);
		DEFINE_CARD(CLifeofToshiroUmezawaCard);
		DEFINE_CARD(CMemoryofToshiroCard);
		DEFINE_CARD(CMichikosReignofTruthCard);
		DEFINE_CARD(CPortraitofMichikoCard);
		DEFINE_CARD(COkibaReckonerRaidCard);
		DEFINE_CARD(CNezumiRoadCaptainCard);
		DEFINE_CARD(CRoaringEarthCard);
		DEFINE_CARD(CShortCircuitCard);
		DEFINE_CARD(CTalesofMasterSeshiroCard);
		DEFINE_CARD(CSeshirosLivingLegacyCard);
		DEFINE_CARD(CTamiyosCompleationCard);
		DEFINE_CARD(CTeachingsoftheKirinCard);
		DEFINE_CARD(CKirinTouchedOrochiCard);
		DEFINE_CARD(CTheFallofLordKondaCard);
		DEFINE_CARD(CFragmentofKondaCard);
		DEFINE_CARD(CTheKamiWarCard);
		DEFINE_CARD(COKagachiMadeManifestCard);
		DEFINE_CARD(CTheLongReachofNightCard);
		DEFINE_CARD(CAnimusofNightsReachCard);
		DEFINE_CARD(CTheModernAgeCard);
		DEFINE_CARD(CVectorGliderCard);
		DEFINE_CARD(CTheRestorationofEiganjoCard);
		DEFINE_CARD(CArchitectofRestorationCard);
		DEFINE_CARD(CTheShatteredStatesEraCard);
		DEFINE_CARD(CNamelessConquerorCard);
		DEFINE_CARD(CTouchtheSpiritRealmCard);
		DEFINE_CARD(CTributetoHorobiCard);
		DEFINE_CARD(CEchoofDeathsWailCard);
		DEFINE_CARD(CTwistedEmbraceCard);
		DEFINE_CARD(CAncestralKatanaCard);
		DEFINE_CARD(CBronzeCudgelsCard);
		DEFINE_CARD(CDragonsparkReactorCard);
		DEFINE_CARD(CEaterofVirtueCard);
		DEFINE_CARD(CEcologistsTerrariumCard);
		DEFINE_CARD(CEnormousEnergyBladeCard);
		DEFINE_CARD(CMirrorBoxCard);
		DEFINE_CARD(CMnemonicSphereCard);
		DEFINE_CARD(CMoonsnarePrototypeCard);
		DEFINE_CARD(CNetworkTerminalCard);
		DEFINE_CARD(CNinjasKunaiCard);
		DEFINE_CARD(COniCultAnvilCard);
		DEFINE_CARD(CAnchortoRealityCard);
		DEFINE_CARD(CBanishingSlashCard);
		DEFINE_CARD(CBrilliantRestorationCard);
		DEFINE_CARD(CCommunewithSpiritsCard);
		DEFINE_CARD(CEiganjoUprisingCard);
		DEFINE_CARD(CExplosiveEntryCard);
		DEFINE_CARD(CExplosiveSingularityCard);
		DEFINE_CARD(CFarewellCard);
		DEFINE_CARD(CImperialOathCard);
		DEFINE_CARD(CInvokeDespairCard);
		DEFINE_CARD(CInvokeJusticeCard);
		DEFINE_CARD(CInvoketheAncientsCard);
		DEFINE_CARD(CInvoketheWindsCard);
		DEFINE_CARD(CKaitosPursuitCard);
		DEFINE_CARD(CLuckyOfferingCard);
		DEFINE_CARD(CMaliciousMalfunctionCard);
		DEFINE_CARD(COkibaSalvageCard);
		DEFINE_CARD(CReckonerShakedownCard);
		DEFINE_CARD(CSoulTransferCard);
		DEFINE_CARD(CSpinningWheelKickCard);
		DEFINE_CARD(CAmbitiousAssaultCard);
		DEFINE_CARD(CAssassinsInkCard);
		DEFINE_CARD(CBoonofBoseijuCard);
		DEFINE_CARD(CDebttotheKamiCard);
		DEFINE_CARD(CDiscovertheImpossibleCard);
		DEFINE_CARD(CDisruptionProtocolCard);
		DEFINE_CARD(CFlameDischargeCard);
		DEFINE_CARD(CKamisFlareCard);
		DEFINE_CARD(CLethalExploitCard);
		DEFINE_CARD(CLighttheWayCard);
		DEFINE_CARD(CMarchofBurgeoningLifeCard);
		DEFINE_CARD(CMarchofOtherworldlyLightCard);
		DEFINE_CARD(CMarchofSwirlingMistCard);
		DEFINE_CARD(CMarchofWretchedSorrowCard);
		DEFINE_CARD(CMastersRebukeCard);
		DEFINE_CARD(CPlanarIncisionCard);
		DEFINE_CARD(CRealityHeistCard);
		DEFINE_CARD(CReckonersBargainCard);
		DEFINE_CARD(CRegentsAuthorityCard);
		DEFINE_CARD(CRepeltheVileCard);
		DEFINE_CARD(CReturntoActionCard);
		DEFINE_CARD(CSeasonofRenewalCard);
		DEFINE_CARD(CSeismicWaveCard);
		DEFINE_CARD(CStoryweaveCard);
		DEFINE_CARD(CSuitUpCard);
		DEFINE_CARD(CTamiyosSafekeepingCard);
		DEFINE_CARD(CVoltageSurgeCard);
		DEFINE_CARD(CWanderersInterventionCard);
		DEFINE_CARD(CWhenWeWereYoungCard);
		DEFINE_CARD(CYouAreAlreadyDeadCard);
		DEFINE_CARD(CAotheDawnSkyCard);
		DEFINE_CARD(CBladeBlizzardKitsuneCard);
		DEFINE_CARD(CCloudsteelKirinCard);
		DEFINE_CARD(CEiganjoExemplarCard);
		DEFINE_CARD(CGoldenTailDiscipleCard);
		DEFINE_CARD(CGoShintaiofSharedPurposeCard);
		DEFINE_CARD(CHotshotMechanicCard);
		DEFINE_CARD(CImperialSubduerCard);
		DEFINE_CARD(CKitsuneAceCard);
		DEFINE_CARD(CKyodaiSoulofKamigawaCard);
		DEFINE_CARD(CLionSashCard);
		DEFINE_CARD(CMothriderPatrolCard);
		DEFINE_CARD(CNorikaYamazakithePoetCard);
		DEFINE_CARD(CSelflessSamuraiCard);
		DEFINE_CARD(CSevenTailMentorCard);
		DEFINE_CARD(CSkyBlessedSamuraiCard);
		DEFINE_CARD(CSpiritedCompanionCard);
		DEFINE_CARD(CSunbladeSamuraiCard);
		DEFINE_CARD(CBambooGroveArcherCard);
		DEFINE_CARD(CBearerofMemoryCard);
		DEFINE_CARD(CBlossomPrancerCard);
		DEFINE_CARD(CCoilingStalkerCard);
		DEFINE_CARD(CFangofShigekiCard);
		DEFINE_CARD(CGenerousVisitorCard);
		DEFINE_CARD(CGeothermalKamiCard);
		DEFINE_CARD(CGoShintaiofBoundlessVigorCard);
		DEFINE_CARD(CGreaterTanukiCard);
		DEFINE_CARD(CHeiroftheAncientFangCard);
		DEFINE_CARD(CJukaiPreserverCard);
		DEFINE_CARD(CJukaiTraineeCard);
		DEFINE_CARD(CKamiofTransienceCard);
		DEFINE_CARD(CKappaTechWreckerCard);
		DEFINE_CARD(CKodamaoftheWestTreeCard);
		DEFINE_CARD(CKuratheBoundlessSkyCard);
		DEFINE_CARD(COrochiMergeKeeperCard);
		DEFINE_CARD(CShigekiJukaiVisionaryCard);
		DEFINE_CARD(CSpringLeafAvengerCard);
		DEFINE_CARD(CWeaverofHarmonyCard);
		DEFINE_CARD(CWebspinnerCuffCard);
		DEFINE_CARD(CAkkiEmberKeeperCard);
		DEFINE_CARD(CAkkiRoninCard);
		DEFINE_CARD(CAtsushitheBlazingSkyCard);
		DEFINE_CARD(CBronzeplateBoarCard);
		DEFINE_CARD(CGoroGoroDiscipleofRyuseiCard);
		DEFINE_CARD(CGoShintaiofAncientWarsCard);
		DEFINE_CARD(CHeikoYamazakitheGeneralCard);
		DEFINE_CARD(CIronhoofBoarCard);
		DEFINE_CARD(CKamiofIndustryCard);
		DEFINE_CARD(CLizardBladesCard);
		DEFINE_CARD(COgreHeadHelmCard);
		DEFINE_CARD(CPeerlessSamuraiCard);
		DEFINE_CARD(CRabbitBatteryCard);
		DEFINE_CARD(CReinforcedRoninCard);
		DEFINE_CARD(CScrapWelderCard);
		DEFINE_CARD(CScrapyardSteelbreakerCard);
		DEFINE_CARD(CSimianSlingCard);
		DEFINE_CARD(CSokenzanSmelterCard);
		DEFINE_CARD(CThunderingRaijuCard);
		DEFINE_CARD(CTowashiSongshaperCard);
		DEFINE_CARD(CTwinshotSniperCard);
		DEFINE_CARD(CUnstoppableOgreCard);
		DEFINE_CARD(CUpriserRenegadeCard);
		DEFINE_CARD(CBitingPalmNinjaCard);
		DEFINE_CARD(CBladeoftheOniCard);
		DEFINE_CARD(CChainflailCentipedeCard);
		DEFINE_CARD(CDocksideChefCard);
		DEFINE_CARD(CDokuchiShadowWalkerCard);
		DEFINE_CARD(CDokuchiSilencerCard);
		DEFINE_CARD(CGoShintaiofHiddenCrueltyCard);
		DEFINE_CARD(CGravelighterCard);
		DEFINE_CARD(CHidetsuguDevouringChaosCard);
		DEFINE_CARD(CInkriseInfiltratorCard);
		DEFINE_CARD(CJunjitheMidnightSkyCard);
		DEFINE_CARD(CKamiofRestlessShadowsCard);
		DEFINE_CARD(CKamiofTerribleSecretsCard);
		DEFINE_CARD(CLeechGauntletCard);
		DEFINE_CARD(CMukotaiAmbusherCard);
		DEFINE_CARD(CNashiMoonSagesScionCard);
		DEFINE_CARD(CNezumiBladeblesserCard);
		DEFINE_CARD(CNezumiProwlerCard);
		DEFINE_CARD(CTatsunariToadRiderCard);
		DEFINE_CARD(CUndercityScroungerCard);
		DEFINE_CARD(CUnforgivingOneCard);
		DEFINE_CARD(CVirusBeetleCard);
		DEFINE_CARD(CAcquisitionOctopusCard);
		DEFINE_CARD(CArmguardFamiliarCard);
		DEFINE_CARD(CCovertTechnicianCard);
		DEFINE_CARD(CFuturistOperativeCard);
		DEFINE_CARD(CGoShintaiofLostWisdomCard);
		DEFINE_CARD(CGuardiansofOboroCard);
		DEFINE_CARD(CJinGitaxiasProgressTyrantCard);
		DEFINE_CARD(CKairitheSwirlingSkyCard);
		DEFINE_CARD(CMirrorshellCrabCard);
		DEFINE_CARD(CMoonCircuitHackerCard);
		DEFINE_CARD(CMoonfolkPuzzlemakerCard);
		DEFINE_CARD(CMoonsnareSpecialistCard);
		DEFINE_CARD(CNetworkDisruptorCard);
		DEFINE_CARD(CProsperousThiefCard);
		DEFINE_CARD(CReplicationSpecialistCard);
		DEFINE_CARD(CSaibaTrespassersCard);
		DEFINE_CARD(CSkyswimmerKoiCard);
		DEFINE_CARD(CTameshiRealityArchitectCard);
		DEFINE_CARD(CThousandFacedShadowCard);
		DEFINE_CARD(CAsariCaptainCard);
		DEFINE_CARD(CAutomatedArtificerCard);
		DEFINE_CARD(CCircuitMenderCard);
		DEFINE_CARD(CColossalSkyturtleCard);
		DEFINE_CARD(CDramatistsPuppetCard);
		DEFINE_CARD(CEnthusiasticMechanautCard);
		DEFINE_CARD(CGloomshriekerCard);
		DEFINE_CARD(CGreasefangOkibaBossCard);
		DEFINE_CARD(CIronApprenticeCard);
		DEFINE_CARD(CJukaiNaturalistCard);
		DEFINE_CARD(CNaomiPillarofOrderCard);
		DEFINE_CARD(CPapercraftDecoyCard);
		DEFINE_CARD(CPatchworkAutomatonCard);
		DEFINE_CARD(CRaiyuuStormsEdgeCard);
		DEFINE_CARD(CReitoSentinelCard);
		DEFINE_CARD(CRisonaAsariCommanderCard);
		DEFINE_CARD(CRunawayTrashBotCard);
		DEFINE_CARD(CSatsukitheLivingLoreCard);
		DEFINE_CARD(CSearchlightCompanionCard);
		DEFINE_CARD(CShrineStewardCard);
		DEFINE_CARD(CSilverFurMasterCard);
		DEFINE_CARD(CTowashiGuideBotCard);
		DEFINE_CARD(CWalkingSkyscraperCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
#define SPIRIT_V_TOKEN_NAME		_T("Spirit (V)")
#define SPIRIT_V_TOKEN_ID		55228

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

//____________________________________________________________________________
//
CBoseijuWhoEnduresCard::CBoseijuWhoEnduresCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Boseiju, Who Endures"), nID, CardType::Legendary)
	, m_BasicTypeLandFilter(_T("a land card with a basic land type"), _T("land cards with a basic land type"),
		new CardTypeComparer(CardType::Plains | CardType::Island | CardType::Swamp | CardType::Mountain | CardType::Forest, false))
{
	// {T}: Add {G}.
	AddTapManaAbility(this, GREEN_MANA_TEXT);

	// Channel - {1}{G}, Discard this card: Destroy target artifact, enchantment, or nonbasic land an opponent controls. That player may
	// search their library for a land card with a basic land type, put it onto the battlefield, then shuffle. This ability costs {1}
	// less to activate for each legendary creature you control.
	AddLegendaryChannel(this, m_Reductions, 1, GREEN_MANA_TEXT,
		_T("Channel - Destroy target artifact, enchantment, or nonbasic land an opponent controls. Activates"),
		new OrCardComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false),
			new AndCardComparer(new CardTypeComparer(CardType::_Land, false), new NegateCardComparer(new CardTypeComparer(CardType::BasicLand, false)))),
		Characteristic::Negative, TRUE, &CBoseijuWhoEnduresCard::BeforeDestroy);
}

bool CBoseijuWhoEnduresCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CPlayer* pPlayer = pCard->GetController();
	DestroyPermanent(pCard, pAction->GetController());
	SearchToBattlefield(GetGame(), pPlayer, 1, &m_BasicTypeLandFilter, FALSE);
	return false;
}

//____________________________________________________________________________
//
CEiganjoSeatoftheEmpireCard::CEiganjoSeatoftheEmpireCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Eiganjo, Seat of the Empire"), nID, CardType::Legendary)
{
	// {T}: Add {W}.
	AddTapManaAbility(this, WHITE_MANA_TEXT);

	// Channel - {2}{W}, Discard this card: It deals 4 damage to target attacking or blocking creature. This ability costs {1} less to
	// activate for each legendary creature you control.
	AddLegendaryChannel(this, m_Reductions, 2, WHITE_MANA_TEXT,
		_T("Channel - It deals 4 damage to target attacking or blocking creature. Activates"),
		new AttackingBlockingCreatureComparer, Characteristic::Negative, FALSE, &CEiganjoSeatoftheEmpireCard::BeforeDamage);
}

bool CEiganjoSeatoftheEmpireCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pCard, 4);
	return false;
}

//____________________________________________________________________________
//
CMechHangarCard::CMechHangarCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Mech Hangar"), nID)
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {T}: Add one mana of any color. Spend this mana only to cast a Pilot or Vehicle spell.
	// Partial: the mana can be spent on anything (there is no restricted mana).
	AddAnyColorManaAbility(this);

	// {3}, {T}: Target Vehicle becomes an artifact creature until end of turn. (as crewing it, CCrewSupport::Animate)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3"), new VehicleComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMechHangarCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());
}

bool CMechHangarCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	CCrewSupport* pCrew = pCard ? CCrewSupport::Find(pCard) : NULL;
	if (pCrew && pCard->GetZoneId() == ZoneId::Battlefield)
		pCrew->Animate(pCard->GetController());
	return false;
}

//____________________________________________________________________________
//
COtawaraSoaringCityCard::COtawaraSoaringCityCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Otawara, Soaring City"), nID, CardType::Legendary)
{
	// {T}: Add {U}.
	AddTapManaAbility(this, BLUE_MANA_TEXT);

	// Channel - {3}{U}, Discard this card: Return target artifact, creature, enchantment, or planeswalker to its owner's hand. This
	// ability costs {1} less to activate for each legendary creature you control.
	AddLegendaryChannel(this, m_Reductions, 3, BLUE_MANA_TEXT,
		_T("Channel - Return target artifact, creature, enchantment, or planeswalker to its owner's hand. Activates"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature | CardType::_Enchantment | CardType::Planeswalker, false),
		Characteristic::Negative, FALSE, &COtawaraSoaringCityCard::BeforeReturn);
}

bool COtawaraSoaringCityCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CRoadsideReliquaryCard::CRoadsideReliquaryCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Roadside Reliquary"), nID)
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {2}, {T}, Sacrifice this land: Draw a card if you control an artifact. Draw a card if you control an enchantment.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Draw a card if you control an artifact. Draw a card if you control an enchantment. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRoadsideReliquaryCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CRoadsideReliquaryCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	BOOL bArtifact = FALSE, bEnchantment = FALSE;
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		if (battlefield.GetAt(i)->GetCardType().IsArtifact())
			bArtifact = TRUE;
		if (battlefield.GetAt(i)->GetCardType().IsEnchantment())
			bEnchantment = TRUE;
	}
	int n = (bArtifact ? 1 : 0) + (bEnchantment ? 1 : 0);
	if (n > 0)
		DrawCards(GetGame(), pController, n);
	return true;
}

//____________________________________________________________________________
//
CSecludedCourtyardCard::CSecludedCourtyardCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Secluded Courtyard"), nID)
{
	// As this land enters, choose a creature type. {T}: Add {C}. {T}: Add one mana of any color. Spend this mana only to cast a
	// creature spell of the chosen type or activate an ability of a creature source of the chosen type.
	// Partial: no creature type is chosen, and the mana of any color can be spent on anything (there is no restricted mana).
	AddColorlessManaAbility(this);
	AddAnyColorManaAbility(this);
}

//____________________________________________________________________________
//
CSokenzanCrucibleofDefianceCard::CSokenzanCrucibleofDefianceCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Sokenzan, Crucible of Defiance"), nID, CardType::Legendary)
{
	// {T}: Add {R}.
	AddTapManaAbility(this, RED_MANA_TEXT);

	// Channel - {3}{R}, Discard this card: Create two 1/1 colorless Spirit creature tokens. They gain haste until end of turn. This
	// ability costs {1} less to activate for each legendary creature you control.
	AddLegendaryChannel<CSokenzanCrucibleofDefianceCard>(this, m_Reductions, 3, RED_MANA_TEXT,
		_T("Channel - Create two 1/1 colorless Spirit creature tokens with haste. Activates"),
		NULL, Characteristic::Positive, FALSE, &CSokenzanCrucibleofDefianceCard::BeforeSpirits);
}

bool CSokenzanCrucibleofDefianceCard::BeforeSpirits(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), SPIRIT_V_TOKEN_NAME, SPIRIT_V_TOKEN_ID, 2, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		PumpCreature(tokens.GetAt(i), 0, 0, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CTakenumaAbandonedMireCard::CTakenumaAbandonedMireCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Takenuma, Abandoned Mire"), nID, CardType::Legendary)
	, m_CreaturePlaneswalkerFilter(_T("a creature or planeswalker card"), _T("creature or planeswalker cards"),
		new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false))
{
	// {T}: Add {B}.
	AddTapManaAbility(this, BLACK_MANA_TEXT);

	// Channel - {3}{B}, Discard this card: Mill three cards, then return a creature or planeswalker card from your graveyard to your
	// hand. This ability costs {1} less to activate for each legendary creature you control.
	AddLegendaryChannel<CTakenumaAbandonedMireCard>(this, m_Reductions, 3, BLACK_MANA_TEXT,
		_T("Channel - Mill three cards, then return a creature or planeswalker card from your graveyard to your hand. Activates"),
		NULL, Characteristic::Positive, FALSE, &CTakenumaAbandonedMireCard::BeforeMill);
}

bool CTakenumaAbandonedMireCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 3);
	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &m_CreaturePlaneswalkerFilter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CUnchartedHavenCard::CUnchartedHavenCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Uncharted Haven"), nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CUnchartedHavenCard::OnSelected))
	, m_nColor(-1)
{
	// This land enters tapped. As it enters, choose a color. (the color is chosen by a trigger as it enters)
	SetIntoPlayTapped();
	AddEnterTrigger(this, &CUnchartedHavenCard::BeforeChoose);

	// {T}: Add one mana of the chosen color.
	LPCTSTR manas[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	BOOL (CUnchartedHavenCard::*conditions[])(BOOL) = { &CUnchartedHavenCard::IsWhite, &CUnchartedHavenCard::IsBlue,
		&CUnchartedHavenCard::IsBlack, &CUnchartedHavenCard::IsRed, &CUnchartedHavenCard::IsGreen };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, manas[i]));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), conditions[i]);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CUnchartedHavenCard::BeforeChoose(CAbilityAction* pAction)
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

void CUnchartedHavenCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_nColor = (int)it->dwContext;
}

//____________________________________________________________________________
//
#define NINJA_A_TOKEN_NAME			_T("Ninja (A)")
#define NINJA_A_TOKEN_ID			55229
#define SAMURAI_A_TOKEN_NAME		_T("Samurai (A)")
#define SAMURAI_A_TOKEN_ID			55230
#define TAMIYOS_NOTEBOOK_TOKEN_NAME	_T("Tamiyo's Notebook")
#define TAMIYOS_NOTEBOOK_TOKEN_ID	55231

//____________________________________________________________________________
//
CKaitoShizukiCard::CKaitoShizukiCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Kaito Shizuki"), nID,
		_T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT,
		PlaneswalkerType::Kaito, 3)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CKaitoShizukiCard::OnZoneChanged))
	, m_nEnteredTurn(-1)
{
	// At the beginning of your end step, if Kaito entered this turn, he phases out. (as Teferi, Master of Time; Kaito Shizuki is in
	// PhasingCardNameComparer)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
	AddStepTrigger(this, NodeId::EndStep, false, &CKaitoShizukiCard::SetEndContext, &CKaitoShizukiCard::BeforePhaseOut);

	// +1: Draw a card. Then discard a card unless you attacked this turn.
	AddLoyaltyAbility(this, +1, _T("+1: Draw a card. Then discard a card unless you attacked this turn."), &CKaitoShizukiCard::BeforeDraw);

	// -2: Create a 1/1 blue Ninja creature token with "This token can't be blocked."
	AddLoyaltyAbility(this, -2, _T("-2: Create a 1/1 blue Ninja creature token with \"This token can't be blocked.\""),
		&CKaitoShizukiCard::BeforeNinja);

	// -7: You get an emblem with "Whenever a creature you control deals combat damage to a player, search your library for a blue or
	// black creature card, put it onto the battlefield, then shuffle."
	AddEmblemLoyaltyAbility(this, -7, _T("Kaito Shizuki Emblem"), 61186,
		_T("-7: You get an emblem with \"Whenever a creature you control deals combat damage to a player, search your library for a blue or black creature card, put it onto the battlefield, then shuffle.\""));
}

void CKaitoShizukiCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this && pFromZone && pToZone && pFromZone->GetZoneId() != ZoneId::Battlefield &&
		pToZone->GetZoneId() == ZoneId::Battlefield && moveType != MoveType::Phasing)
		m_nEnteredTurn = GetGame()->GetGameTurnNumber();
}

bool CKaitoShizukiCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nEnteredTurn == GetGame()->GetGameTurnNumber();
}

bool CKaitoShizukiCard::BeforePhaseOut(CAbilityAction* pAction)
{
	PhaseOut(this, TRUE);
	return true;
}

bool CKaitoShizukiCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	if (!HasRaid(pController))
		DiscardCards(GetGame(), pController, 1);
	return true;
}

bool CKaitoShizukiCard::BeforeNinja(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), NINJA_A_TOKEN_NAME, NINJA_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CTamiyoCompleatedSageCard::CTamiyoCompleatedSageCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Tamiyo, Compleated Sage"), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT,
		PlaneswalkerType::Tamiyo, 5)
	, m_bCompleated(FALSE)
{
	// {2}{G}{G/U/P}{U}. Compleated ({G/U/P} can be paid with {G}, {U}, or 2 life. If life was paid, this planeswalker enters with
	// two fewer loyalty counters.) (one spell for each payment, as the Phyrexian mana of New Phyrexia)
	{
		counted_ptr<CSpell> cpSpell(
			::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, TRUE));
		cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CSpell> cpSpell(
			::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT, TRUE));
		cpSpell->AddPayLifeDeltaCost(Life(-2));
		cpSpell->SetAbilityText(_T("Pay 2 life for {G/U/P} (two fewer loyalty counters). Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTamiyoCompleatedSageCard::BeforeCompleated));
		cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
	}
	{
		// The two fewer loyalty counters, as it enters (without the stack; the context function removes them and returns false)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTamiyoCompleatedSageCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// +1: Tap up to one target artifact or creature. It doesn't untap during its controller's next untap step.
	AddTargetLoyaltyAbility(this, +1, new CardTypeComparer(CardType::Artifact | CardType::Creature, false), FALSE,
		Characteristic::Negative, &CTamiyoCompleatedSageCard::BeforeTap)->GetTargeting()->SetSubjectCount(0, 1);

	// -X: Exile target nonland permanent card with mana value X from your graveyard. Create a token that's a copy of that card.
	// Partial: the mana value is checked as the ability resolves.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
				new AndCardComparer(new CardTypeComparer(CardType::_Permanent, false), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false))),
				FALSE));
		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), SpecialNumber::AnyNegative);
		cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetAbilityText(_T("-X: Exile target nonland permanent card with mana value X from your graveyard. Create a token that's a copy of that card."));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTamiyoCompleatedSageCard::BeforeCopy));
		AddAbility(cpAbility.GetPointer());
	}

	// -7: Create Tamiyo's Notebook, a legendary colorless Book artifact token with "Spells you cast cost {2} less to cast" and "{T}:
	// Draw a card."
	AddLoyaltyAbility(this, -7, _T("-7: Create Tamiyo's Notebook, a legendary colorless Book artifact token."),
		&CTamiyoCompleatedSageCard::BeforeNotebook);
}

bool CTamiyoCompleatedSageCard::BeforeCompleated(CAbilityAction* pAction)
{
	m_bCompleated = TRUE;
	return true;
}

bool CTamiyoCompleatedSageCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (m_bCompleated)
	{
		m_bCompleated = FALSE;
		if (moveType == MoveType::Cast)
			CCardCounterModifier(LOYALTY_COUNTER, -2).ApplyTo(const_cast<CTamiyoCompleatedSageCard*>(this));
	}
	return false;
}

bool CTamiyoCompleatedSageCard::BeforeTap(CAbilityAction* pAction)
{
	TapAndSkipUntap(pAction->GetAssociatedCard());
	return false;
}

bool CTamiyoCompleatedSageCard::BeforeCopy(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard || (int)pCard->GetConvertedManaCost() != nX)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Exile)
		CCardCopyModifier(GetGame(), this).ApplyTo(pCard);
	return false;
}

bool CTamiyoCompleatedSageCard::BeforeNotebook(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), TAMIYOS_NOTEBOOK_TOKEN_NAME, TAMIYOS_NOTEBOOK_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CTezzeretBetrayerofFleshCard::CTezzeretBetrayerofFleshCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Tezzeret, Betrayer of Flesh"), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT,
		PlaneswalkerType::Tezzeret, 4)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTezzeretBetrayerofFleshCard::OnSelected))
	, m_ArtifactCardFilter(_T("an artifact card"), _T("artifact cards"), new CardTypeComparer(CardType::Artifact, false))
{
	// The first activated ability of an artifact you activate each turn costs {2} less to activate.
	// Not implemented: there are no cost reductions for the abilities of other permanents.

	// +1: Draw two cards. Then discard two cards unless you discard an artifact card. (as Thirst for Discovery)
	AddLoyaltyAbility(this, +1, _T("+1: Draw two cards. Then discard two cards unless you discard an artifact card."),
		&CTezzeretBetrayerofFleshCard::BeforeDraw);

	// -2: Target artifact becomes an artifact creature. If it isn't a Vehicle, it has base power and toughness 4/4.
	// Partial: a Vehicle becomes a creature until end of turn (as if it were crewed).
	AddTargetLoyaltyAbility(this, -2, new CardTypeComparer(CardType::Artifact, false), FALSE, Characteristic::Positive,
		&CTezzeretBetrayerofFleshCard::BeforeAnimate);

	// -6: You get an emblem with "Whenever an artifact you control becomes tapped, draw a card."
	AddEmblemLoyaltyAbility(this, -6, _T("Tezzeret, Betrayer of Flesh Emblem"), 61187,
		_T("-6: You get an emblem with \"Whenever an artifact you control becomes tapped, draw a card.\""));
}

bool CTezzeretBetrayerofFleshCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);

	if (m_ArtifactCardFilter.CountIncluded(pController->GetZoneById(ZoneId::Hand)->GetCardContainer()) == 0)
	{
		ChooseAndMove(GetGame(), pController, ZoneId::Hand, 2, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
		return true;
	}

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("Discard an artifact card");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Discard two cards");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CTezzeretBetrayerofFleshCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Hand, 1, 1, &m_ArtifactCardFilter, ZoneId::Graveyard, MoveType::Discard);
		else
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Hand, 2, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	}
}

bool CTezzeretBetrayerofFleshCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || pCard->GetCardType().IsCreature())
		return false;

	CCrewSupport* pCrew = CCrewSupport::Find(pCard);
	if (pCrew)
	{
		pCrew->Animate(pCard->GetController());
		return false;
	}

	// A 4/4 artifact creature (the IsAlsoA of Karn, the Great Creator)
	if (pCard->GetIsAlsoA())
		return false;
	CCardIsAlsoAModifier(ANIMATED_ARTIFACT_B_TOKEN_NAME, ANIMATED_ARTIFACT_B_TOKEN_ID, pCard->GetController()).ApplyTo(pCard);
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
CTheWanderingEmperorCard::CTheWanderingEmperorCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("The Wandering Emperor"), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		PlaneswalkerType::Null, 3)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CTheWanderingEmperorCard::OnZoneChanged))
	, m_nEnteredTurn(-1)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// +1: Put a +1/+1 counter on up to one target creature. It gains first strike until end of turn.
	AddTargetLoyaltyAbility(this, +1, new AnyCreatureComparer, FALSE, Characteristic::Positive,
		&CTheWanderingEmperorCard::BeforeCounter)->GetTargeting()->SetSubjectCount(0, 1);

	// -1: Create a 2/2 white Samurai creature token with vigilance.
	AddLoyaltyAbility(this, -1, _T("-1: Create a 2/2 white Samurai creature token with vigilance."), &CTheWanderingEmperorCard::BeforeSamurai);

	// -2: Exile target tapped creature. You gain 2 life.
	AddTargetLoyaltyAbility(this, -2, new AndCardComparer(new AnyCreatureComparer, new TappedComparer), FALSE, Characteristic::Negative,
		&CTheWanderingEmperorCard::BeforeExile);

	// As long as The Wandering Emperor entered this turn, you may activate her loyalty abilities any time you could cast an instant.
	// (as Teferi, Master of Time: the loyalty abilities are made instant-speed again, and they're playable at sorcery speed or the turn
	// she entered)
	for (int i = 0; i < GetAbilityCount(); ++i)
	{
		CAbility* pAbility = GetAbility(i);
		if (!(pAbility->GetAbilityType() & AbilityType::AsSorcery).Any())
			continue;
		pAbility->SetAbilityType(AbilityType::Activated);
		AddPlayableIf(this, pAbility, &CTheWanderingEmperorCard::CanActivateNow);
	}
}

void CTheWanderingEmperorCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this && pFromZone && pToZone && pFromZone->GetZoneId() != ZoneId::Battlefield &&
		pToZone->GetZoneId() == ZoneId::Battlefield && moveType != MoveType::Phasing)
		m_nEnteredTurn = GetGame()->GetGameTurnNumber();
}

BOOL CTheWanderingEmperorCard::CanActivateNow(BOOL bIncludeTricks)
{
	if (m_nEnteredTurn == GetGame()->GetGameTurnNumber())
		return TRUE;
	// Otherwise only as a sorcery: your main phase with an empty stack
	CPlayer* pController = GetController();
	return pController && IsYourMainPhase(pController) && GetGame()->GetStack().GetStackSize() == 0;
}

bool CTheWanderingEmperorCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		AddPlusCounter(pCard);
		PumpCreature(pCard, 0, 0, CreatureKeyword::FirstStrike);
	}
	return false;
}

bool CTheWanderingEmperorCard::BeforeSamurai(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SAMURAI_A_TOKEN_NAME, SAMURAI_A_TOKEN_ID, 1);
	return true;
}

bool CTheWanderingEmperorCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
#ifndef SAGA_CHAPTER
#define SAGA_CHAPTER(n, C, f)	m_Saga.AddChapter(n, CAbility::ResolutionStartedCallback(this, &C::f))
#endif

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

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
CAkkiWarPaintCard::CAkkiWarPaintCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Akki War Paint"), nID, RED_MANA_TEXT, +2, +1, CreatureKeyword::Null, Characteristic::Positive)
{
}

//____________________________________________________________________________
//
CAwakenedAwarenessCard::CAwakenedAwarenessCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Awakened Awareness"), nID, BLUE_MANA_TEXT BLUE_MANA_TEXT, 0, 0, CreatureKeyword::Null, Characteristic::Positive)
{
	// {X}{U}{U}
	m_pEnchantSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// When this Aura enters, put X +1/+1 counters on enchanted permanent.
	AddEnterTrigger(this, &CAwakenedAwarenessCard::BeforeCounters);

	// As long as enchanted permanent is a creature, it has base power and toughness 1/1.
	// Not implemented: there is no static base power and toughness.
}

bool CAwakenedAwarenessCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = GetEnchantedOn();
	int nX = GetLastCastingCostConfigEntry().GetExtraValue();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		AddPlusCounter(pCard, nX);
	return true;
}

//____________________________________________________________________________
//
CAzusasManyJourneysCard::CAzusasManyJourneysCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Azusa's Many Journeys"), nID, _T("1") GREEN_MANA_TEXT, _T("Likeness of the Seeker"))
{
	// I - You may play an additional land this turn.
	SAGA_CHAPTER(1, CAzusasManyJourneysCard, BeforeChapter1);
	// II - You gain 3 life.
	SAGA_CHAPTER(2, CAzusasManyJourneysCard, BeforeChapter2);
}

bool CAzusasManyJourneysCard::BeforeChapter1(CAbilityAction* pAction)
{
	PlayExtraLandsThisTurn(pAction->GetController(), 1);
	return true;
}

bool CAzusasManyJourneysCard::BeforeChapter2(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

CLikenessoftheSeekerCard::CLikenessoftheSeekerCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Likeness of the Seeker"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Human, Monk), nID, Power(3), Life(3), CardType::Green)
{
	// Whenever this creature becomes blocked, untap up to three lands you control.
	// Partial: the first three tapped lands are untapped (without a choice).
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback,
						   &CWhenSelfAttackedBlocked::SetBlockedEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLikenessoftheSeekerCard::BeforeUntap));
	AddAbility(cpAbility.GetPointer());
}

bool CLikenessoftheSeekerCard::BeforeUntap(CAbilityAction* pAction)
{
	CCountedCardContainer lands;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize() && lands.GetSize() < 3; ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsLand() && pCard->GetOrientation()->IsTapped())
			lands.AddCard(pCard, CardPlacement::Top);
	}
	for (int i = 0; i < lands.GetSize(); ++i)
		CCardOrientationModifier(FALSE).ApplyTo(lands.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CBefriendingtheMothsCard::CBefriendingtheMothsCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Befriending the Moths"), nID, _T("3") WHITE_MANA_TEXT, _T("Imperial Moth"))
{
	// I, II - Target creature you control gets +1/+1 and gains flying until end of turn.
	for (int nChapter = 1; nChapter <= 2; ++nChapter)
		m_Saga.AddChapterTarget(nChapter, CAbility::ResolutionStartedCallback(this, &CBefriendingtheMothsCard::BeforePump),
			Characteristic::Positive)->SetIncludeControllerCardsOnly();
}

bool CBefriendingtheMothsCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, +1, +1, CreatureKeyword::Flying);
	return false;
}

CImperialMothCard::CImperialMothCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Imperial Moth"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE(Insect), nID, Power(2), Life(4), CardType::White)
{
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CBeholdtheUnspeakableCard::CBeholdtheUnspeakableCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Behold the Unspeakable"), nID, _T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, _T("Vision of the Unspeakable"))
{
	// I - Creatures you don't control get -2/-0 until your next turn.
	SAGA_CHAPTER(1, CBeholdtheUnspeakableCard, BeforeChapter1);
	// II - If you have one or fewer cards in hand, draw four cards. Otherwise, scry 2, then draw two cards.
	SAGA_CHAPTER(2, CBeholdtheUnspeakableCard, BeforeChapter2);
}

bool CBeholdtheUnspeakableCard::BeforeChapter1(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, FALSE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		ApplyCreatureUntilYourNextTurn(creatures.GetAt(i), new CPowerModifier(Power(-2), FALSE), pController);
	return true;
}

bool CBeholdtheUnspeakableCard::BeforeChapter2(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (pController->GetZoneById(ZoneId::Hand)->GetSize() <= 1)
		DrawCards(GetGame(), pController, 4);
	else
	{
		CScryModifier(GetGame(), 2, this).ApplyTo(pController);
		DrawCards(GetGame(), pController, 2);
	}
	return true;
}

CVisionoftheUnspeakableCard::CVisionoftheUnspeakableCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Vision of the Unspeakable"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE(Spirit), nID, Power(0), Life(0), CardType::Blue)
{
	// Flying, trample
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// This creature gets +1/+1 for each card in your hand. (as Maro)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Hand, new TrueCardComparer));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBorntoDriveCard::CBorntoDriveCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Born to Drive"), nID, _T("2") WHITE_MANA_TEXT, 0, 0, CreatureKeyword::Null, Characteristic::Positive)
{
	// As long as enchanted permanent is a creature, it gets +1/+1 for each creature and/or Vehicle you control. (one +1/+1 bonus
	// for each count from 1 to 20, as Toxrill)
	for (int n = 1; n <= 20; ++n)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new NeoAuraCountComparer(this, n, &CountCreaturesAndVehicles),
				Power(+1), Life(+1)));
		AddAbility(cpAbility.GetPointer());
	}

	// Channel - {2}{W}, Discard this card: Create two 1/1 colorless Pilot creature tokens with "This token crews Vehicles as though
	// its power were 2 greater."
	// Partial: the crew bonus of the tokens isn't implemented.
	AddChannelAbility(this, _T("2") WHITE_MANA_TEXT,
		_T("Channel - {2}{W}, Discard this card: Create two 1/1 colorless Pilot creature tokens. Activates"),
		&CBorntoDriveCard::BeforePilots);
}

bool CBorntoDriveCard::BeforePilots(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), PILOT_A_TOKEN_NAME, PILOT_A_TOKEN_ID, 2);
	return true;
}

//____________________________________________________________________________
//
CBoseijuReachesSkywardCard::CBoseijuReachesSkywardCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Boseiju Reaches Skyward"), nID, _T("3") GREEN_MANA_TEXT, _T("Branch of Boseiju"))
	, m_ForestFilter(_T("a basic Forest card"), _T("basic Forest cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Forest, false)))
{
	// I - Search your library for up to two basic Forest cards, reveal them, put them into your hand, then shuffle.
	SAGA_CHAPTER(1, CBoseijuReachesSkywardCard, BeforeChapter1);

	// II - Put up to one target land card from your graveyard on top of your library.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(2,
		CAbility::ResolutionStartedCallback(this, &CBoseijuReachesSkywardCard::BeforeChapter2), Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CBoseijuReachesSkywardCard::BeforeChapter1(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 2, &m_ForestFilter);
	return true;
}

bool CBoseijuReachesSkywardCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

CBranchofBoseijuCard::CBranchofBoseijuCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Branch of Boseiju"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE(Plant), nID, Power(0), Life(0), CardType::Green)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// This creature gets +1/+1 for each land you control.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield, new CardTypeComparer(CardType::_Land, false)));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CCarefulCultivationCard::CCarefulCultivationCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Careful Cultivation"), nID, _T("2") GREEN_MANA_TEXT, +1, +3, CreatureKeyword::Reach, Characteristic::Positive)
{
	// ... and has "{T}: Add {G}{G}." (a granted ability, as Frondland Felidar)
	m_pBonus->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CCarefulCultivationCard::CreateManaAbility)));

	// Channel - {1}{G}, Discard this card: Create a 1/1 green Human Monk creature token with "{T}: Add {G}."
	AddChannelAbility(this, _T("1") GREEN_MANA_TEXT,
		_T("Channel - {1}{G}, Discard this card: Create a 1/1 green Human Monk creature token with \"{T}: Add {G}.\" Activates"),
		&CCarefulCultivationCard::BeforeMonk);
}

counted_ptr<CAbility> CCarefulCultivationCard::CreateManaAbility(CCard* pCard)
{
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(pCard, _T(""), AbilityType::Activated, GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CCarefulCultivationCard::BeforeMonk(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), HUMAN_MONK_A_TOKEN_NAME, HUMAN_MONK_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CClawingTormentCard::CClawingTormentCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Clawing Torment"), nID, BLACK_MANA_TEXT, -1, -1, CreatureKeyword::CantBlock, Characteristic::Negative)
{
	// Enchanted permanent has "At the beginning of your upkeep, you lose 1 life." (the trigger is the Aura's, in the upkeep of
	// the controller of the enchanted permanent)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CClawingTormentCard::SetUpkeepContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CClawingTormentCard::BeforeLoseLife));
	AddAbility(cpAbility.GetPointer());
}

bool CClawingTormentCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCard* pCard = GetEnchantedOn();
	return pCard && pCard->GetController() == GetGame()->GetActivePlayer();
}

bool CClawingTormentCard::BeforeLoseLife(CAbilityAction* pAction)
{
	CCard* pCard = GetEnchantedOn();
	CPlayer* pPlayer = pCard ? pCard->GetController() : GetGame()->GetActivePlayer();
	CLifeModifier(Life(-1), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pPlayer);
	return true;
}

//____________________________________________________________________________
//
CCracklingEmergenceCard::CCracklingEmergenceCard(CGame* pGame, UINT nID)
	: CNeoEmergenceBase(pGame, _T("Crackling Emergence"), nID, _T("1") RED_MANA_TEXT, SPIRIT_AJ_TOKEN_NAME, SPIRIT_AJ_TOKEN_ID)
{
}

//____________________________________________________________________________
//
CEraofEnlightenmentCard::CEraofEnlightenmentCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Era of Enlightenment"), nID, _T("1") WHITE_MANA_TEXT, _T("Hand of Enlightenment"))
{
	// I - Scry 2.
	SAGA_CHAPTER(1, CEraofEnlightenmentCard, BeforeChapter1);
	// II - You gain 2 life.
	SAGA_CHAPTER(2, CEraofEnlightenmentCard, BeforeChapter2);
}

bool CEraofEnlightenmentCard::BeforeChapter1(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CEraofEnlightenmentCard::BeforeChapter2(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

CHandofEnlightenmentCard::CHandofEnlightenmentCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Hand of Enlightenment"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Human, Monk), nID, Power(2), Life(2), CardType::White)
{
	GetCreatureKeyword()->AddFirstStrike(FALSE);
}

//____________________________________________________________________________
//
CFableoftheMirrorBreakerCard::CFableoftheMirrorBreakerCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Fable of the Mirror-Breaker"), nID, _T("2") RED_MANA_TEXT, _T("Reflection of Kiki-Jiki"))
{
	// I - Create a 2/2 red Goblin Shaman creature token with "Whenever this token attacks, create a Treasure token."
	SAGA_CHAPTER(1, CFableoftheMirrorBreakerCard, BeforeChapter1);
	// II - You may discard up to two cards. If you do, draw that many cards.
	SAGA_CHAPTER(2, CFableoftheMirrorBreakerCard, BeforeChapter2);
}

bool CFableoftheMirrorBreakerCard::BeforeChapter1(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), GOBLIN_SHAMAN_A_TOKEN_NAME, GOBLIN_SHAMAN_A_TOKEN_ID, 1);
	return true;
}

bool CFableoftheMirrorBreakerCard::BeforeChapter2(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	int nDiscarded = nBefore - pHand->GetSize();
	if (nDiscarded > 0)
		DrawCards(GetGame(), pController, nDiscarded);
	return true;
}

CReflectionofKikiJikiCard::CReflectionofKikiJikiCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Reflection of Kiki-Jiki"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Goblin, Shaman), nID, Power(2), Life(2), CardType::Red)
{
	// {1}, {T}: Create a token that's a copy of another target nonlegendary creature you control, except it has haste. Sacrifice it
	// at the beginning of the next end step. (as Kiki-Jiki, Mirror Breaker)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"),
			new AndCardComparer(new AnyCreatureComparer,
				new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::Legendary, false)),
					new NegateCardComparer(new SpecificCardComparer(this)))),
			FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityText(_T("{1}, {T}: Create a token that's a copy of another target nonlegendary creature you control, except it has haste. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReflectionofKikiJikiCard::BeforeCopy));
	AddAbility(cpAbility.GetPointer());
}

bool CReflectionofKikiJikiCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCreature = pAction->GetAssociatedCard();
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCountedCardContainer tokens;
	CCreatureKeywordModifier* pHaste = new CCreatureKeywordModifier();
	pHaste->GetModifier().SetOneTurnOnly(FALSE);
	pHaste->GetModifier().SetToAdd(CreatureKeyword::Haste);
	CCardCopyModifier pCopy = CCardCopyModifier(GetGame(), pCreature, NULL, pHaste, &tokens);
	pCopy.ApplyTo(pCreature);

	CContainerEffectModifier pSacrifice = CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &tokens);
	pSacrifice.ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CFavorofJukaiCard::CFavorofJukaiCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Favor of Jukai"), nID, _T("3") GREEN_MANA_TEXT, +3, +3, CreatureKeyword::Reach, Characteristic::Positive)
{
	// Channel - {1}{G}, Discard this card: Target creature gets +3/+3 and gains reach until end of turn.
	AddTargetChannelAbility(this, _T("1") GREEN_MANA_TEXT, new AnyCreatureComparer, Characteristic::Positive,
		_T("Channel - {1}{G}, Discard this card: Target creature gets +3/+3 and gains reach until end of turn. Activates"),
		&CFavorofJukaiCard::BeforePump);
}

bool CFavorofJukaiCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, +3, +3, CreatureKeyword::Reach);
	return false;
}

//____________________________________________________________________________
//
CGiftofWrathCard::CGiftofWrathCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Gift of Wrath"), nID, _T("3") RED_MANA_TEXT, +2, +2, CreatureKeyword::CantBeBlockedBy1, Characteristic::Positive)
{
	// When this Aura leaves the battlefield, create a 2/2 red Spirit creature token with menace.
	AddLeaveTrigger(this, &CGiftofWrathCard::BeforeSpirit);
}

bool CGiftofWrathCard::BeforeSpirit(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_W_TOKEN_NAME, SPIRIT_W_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CGraftedGrowthCard::CGraftedGrowthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Grafted Growth"), CardType::EnchantLand, nID)
{
	// Enchant land. Enchanted land has "{T}: Add two mana of any one color."
	// Partial: as Gift of Paradise, whenever enchanted land is tapped for mana, its controller adds one additional mana of any
	// color (the engine can't grant mana abilities to lands)
	counted_ptr<CAbilityEnchant> cpSpell(
		::CreateObject<CAbilityEnchant>(this,
			_T("2") GREEN_MANA_TEXT,
			new CardTypeComparer(CardType::_Land, false),
			CAbilityEnchant::CreateAbilityCallback(this, &CGraftedGrowthCard::CreateEnchantAbility),
			CAbilityEnchant::AdditionType::ToEnchantCard));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddSpell(cpSpell.GetPointer());

	// When this Aura enters, put a +1/+1 counter on target creature or Vehicle you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGraftedGrowthCard::BeforeCounter, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new VehicleComparer));
	pTargeting->SetIncludeControllerCardsOnly();
}

counted_ptr<CAbility> CGraftedGrowthCard::CreateEnchantAbility(CCard* pEnchantedCard, CCard* pEnchantCard, ContextValue_& contextValue)
{
	typedef
		TTriggeredAbility< CTriggeredProdManaAbility, CWhenSelfTappedForMana > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pEnchantCard, pEnchantedCard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetTriggerToPlayerOption(TriggerToPlayerOption::TriggerToParameter1);
	cpAbility->SetSkipStack(TRUE);
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CGraftedGrowthCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard);
	return false;
}

//____________________________________________________________________________
//
CHarmoniousEmergenceCard::CHarmoniousEmergenceCard(CGame* pGame, UINT nID)
	: CNeoEmergenceBase(pGame, _T("Harmonious Emergence"), nID, _T("3") GREEN_MANA_TEXT, SPIRIT_AK_TOKEN_NAME, SPIRIT_AK_TOKEN_ID)
{
}

//____________________________________________________________________________
//
CHidetsuguConsumesAllCard::CHidetsuguConsumesAllCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Hidetsugu Consumes All"), nID, _T("1") BLACK_MANA_TEXT RED_MANA_TEXT, _T("Vessel of the All-Consuming"))
{
	// I - Destroy each nonland permanent with mana value 1 or less.
	SAGA_CHAPTER(1, CHidetsuguConsumesAllCard, BeforeChapter1);
	// II - Exile all graveyards.
	SAGA_CHAPTER(2, CHidetsuguConsumesAllCard, BeforeChapter2);
}

bool CHidetsuguConsumesAllCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (!pCard->GetCardType().IsLand() && (int)pCard->GetConvertedManaCost() <= 1)
				cards.AddCard(pCard, CardPlacement::Top);
		}
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		DestroyPermanent(cards.GetAt(i), pAction->GetController());
	return true;
}

bool CHidetsuguConsumesAllCard::BeforeChapter2(CAbilityAction* pAction)
{
	ExileAllGraveyards(GetGame(), pAction->GetController());
	return true;
}

CVesseloftheAllConsumingCard::CVesseloftheAllConsumingCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Vessel of the All-Consuming"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Ogre, Shaman), nID, Power(3), Life(3), CardType::Black | CardType::Red)
	, m_nTurn(-1)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this creature deals damage, put a +1/+1 counter on it. (to a creature; to a player, with the next ability)
	// Partial: the damage to planeswalkers doesn't count.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::CreatureEventCallback,
							   &CWhenSelfDamageDealt::SetCreatureEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVesseloftheAllConsumingCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever this creature deals damage to a player, if it has dealt 10 or more damage to that player this turn, they lose the
	// game. (the damage dealt to each player is counted in the context function)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback,
							   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVesseloftheAllConsumingCard::SetPlayerDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVesseloftheAllConsumingCard::BeforePlayerDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CVesseloftheAllConsumingCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this);
	return true;
}

bool CVesseloftheAllConsumingCard::SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CPlayer* pPlayer, Damage damage) const
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_DamageThisTurn.clear();
	}
	int nTotal = (m_DamageThisTurn[pPlayer] += -(int)damage.m_nLifeDelta);
	triggerContext.nValue1 = (DWORD)pPlayer;
	triggerContext.nValue2 = nTotal >= 10 ? 1 : 0;
	return true;
}

bool CVesseloftheAllConsumingCard::BeforePlayerDamage(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this);
	CPlayer* pPlayer = reinterpret_cast<CPlayer*>(GetTriggerValue1(pAction));
	if (pPlayer && GetTriggerValue2(pAction))
		pPlayer->SetLostByOtherReasons();
	return true;
}

//____________________________________________________________________________
//
CHistoriansWisdomCard::CHistoriansWisdomCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Historian's Wisdom"), nID, _T("2") GREEN_MANA_TEXT, +2, +1, CreatureKeyword::Null, Characteristic::Positive)
{
	// When this Aura enters, if enchanted permanent is a creature with the greatest power among creatures on the battlefield, draw
	// a card.
	AddEnterIfTrigger(this, &CHistoriansWisdomCard::SetEnterContext, &CHistoriansWisdomCard::BeforeDraw);
}

bool CHistoriansWisdomCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCreatureCard* pEnchanted = dynamic_cast<CCreatureCard*>(GetEnchantedOn());
	if (!pEnchanted || !pEnchanted->GetCardType().IsCreature())
		return false;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
			if (pCreature && pCreature != pEnchanted && pCreature->GetCardType().IsCreature() && pCreature->GetPower() > pEnchanted->GetPower())
				return false;
		}
	}
	return true;
}

bool CHistoriansWisdomCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CIntercessorsArrestCard::CIntercessorsArrestCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Intercessor's Arrest"), nID,
		_T("2") WHITE_MANA_TEXT,
		Power(+0), Life(+0),
		CreatureKeyword::CantAttack | CreatureKeyword::CantBlock)
	, m_CardFilter(_T("enchanted by this"), _T("enchanted by this"), new EnchantedByComparer(this))
{
	// Enchant permanent. Enchanted permanent can't attack, block, or crew Vehicles. Its activated abilities can't be activated
	// unless they're mana abilities. (as Arrest of Mercadian Masques)
	// Partial: it only enchants creatures, it can still crew Vehicles and its mana abilities can't be activated either.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	CCantActivateAbilitiesModifier* pModifier = new CCantActivateAbilitiesModifier(pGame, &m_CardFilter);
	m_pChgPwrTghAttrEnchant->GetCreatureKeywordMod().LinkCardModifier(pModifier);
}

//____________________________________________________________________________
//
CInventiveIterationCard::CInventiveIterationCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Inventive Iteration"), nID, _T("3") BLUE_MANA_TEXT, _T("Living Breakthrough"))
	, m_ArtifactCardFilter(_T("an artifact card"), _T("artifact cards"), new CardTypeComparer(CardType::Artifact, false))
{
	// I - Return up to one target creature or planeswalker to its owner's hand.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(1,
		CAbility::ResolutionStartedCallback(this, &CInventiveIterationCard::BeforeChapter1), Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)));
	pTargeting->SetSubjectCount(0, 1);

	// II - Return an artifact card from your graveyard to your hand. If you can't, draw a card.
	SAGA_CHAPTER(2, CInventiveIterationCard, BeforeChapter2);
}

bool CInventiveIterationCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

bool CInventiveIterationCard::BeforeChapter2(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (m_ArtifactCardFilter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &m_ArtifactCardFilter, ZoneId::Hand, MoveType::Others);
	else
		DrawCards(GetGame(), pController, 1);
	return true;
}

CLivingBreakthroughCard::CLivingBreakthroughCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Living Breakthrough"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE(Moonfolk), nID, Power(3), Life(3), CardType::Blue)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever you cast a spell, your opponents can't cast spells with the same mana value as that spell until your next turn.
	// Not implemented: the restriction would need a filter for each mana value.
}

//____________________________________________________________________________
//
CInvigoratingHotSpringCard::CInvigoratingHotSpringCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Invigorating Hot Spring"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// This enchantment enters with four +1/+1 counters on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 4, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Modified creatures you control have haste.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new ModifiedComparer),
				Power(+0), Life(+0), CreatureKeyword::Haste));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Remove a +1/+1 counter from this enchantment: Put a +1/+1 counter on target creature you control. Activate only as a sorcery
	// and only once each turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));
		cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(_T("+1/+1")), -1);
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetMaxTurnUsageCount(1);
		cpAbility->SetAbilityText(_T("Remove a +1/+1 counter from this enchantment: Put a +1/+1 counter on target creature you control. Activates"));
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CJuganDefendstheTempleCard::CJuganDefendstheTempleCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Jugan Defends the Temple"), nID, _T("2") GREEN_MANA_TEXT, _T("Remnant of the Rising Star"))
{
	// I - Create a 1/1 green Human Monk creature token with "{T}: Add {G}."
	SAGA_CHAPTER(1, CJuganDefendstheTempleCard, BeforeChapter1);

	// II - Put a +1/+1 counter on each of up to two target creatures.
	m_Saga.AddChapterTarget(2, CAbility::ResolutionStartedCallback(this, &CJuganDefendstheTempleCard::BeforeChapter2),
		Characteristic::Positive)->SetSubjectCount(0, 2);
}

bool CJuganDefendstheTempleCard::BeforeChapter1(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), HUMAN_MONK_A_TOKEN_NAME, HUMAN_MONK_A_TOKEN_ID, 1);
	return true;
}

bool CJuganDefendstheTempleCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(cards.GetAt(i));
	return false;
}

CRemnantoftheRisingStarCard::CRemnantoftheRisingStarCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Remnant of the Rising Star"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Dragon, Spirit), nID, Power(2), Life(2), CardType::Green)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever another creature you control enters, you may pay {X}. When you do, put X +1/+1 counters on that creature.
	// Not implemented: a variable payment in a trigger.

	// As long as you control five or more modified creatures, this creature gets +5/+5 and has trample.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new FiveModifiedCreaturesComparer(this),
			Power(+5), Life(+5), CreatureKeyword::Trample));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CKumanoFacesKakkazanCard::CKumanoFacesKakkazanCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Kumano Faces Kakkazan"), nID, RED_MANA_TEXT, _T("Etching of Kumano"))
	, m_nCounterTurn(-1)
{
	// I - This Saga deals 1 damage to each opponent and each planeswalker they control.
	SAGA_CHAPTER(1, CKumanoFacesKakkazanCard, BeforeChapter1);

	// II - When you next cast a creature spell this turn, that creature enters with an additional +1/+1 counter on it.
	// (the chapter remembers the turn; the next creature you cast that enters this turn gets the counter, without the stack)
	SAGA_CHAPTER(2, CKumanoFacesKakkazanCard, BeforeChapter2);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKumanoFacesKakkazanCard::SetCreatureContext));
	AddAbility(cpAbility.GetPointer());
}

bool CKumanoFacesKakkazanCard::BeforeChapter1(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CLifeModifier pDamage = CLifeModifier(Life(-1), this, PreventableType::Preventable,
		DamageType::AbilityDamage | DamageType::NonCombatDamage);
	CCountedCardContainer planeswalkers;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pController)
			continue;
		pDamage.ApplyTo(pPlayer);
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetCardType().IsPlaneswalker())
				planeswalkers.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < planeswalkers.GetSize(); ++i)
		CCardCounterModifier(LOYALTY_COUNTER, -1).ApplyTo(planeswalkers.GetAt(i));
	return true;
}

bool CKumanoFacesKakkazanCard::BeforeChapter2(CAbilityAction* pAction)
{
	m_nCounterTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CKumanoFacesKakkazanCard::SetCreatureContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType == MoveType::Cast && m_nCounterTurn == GetGame()->GetGameTurnNumber())
	{
		m_nCounterTurn = -1;
		AddPlusCounter(pCard);
	}
	return false;
}

CEtchingofKumanoCard::CEtchingofKumanoCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Etching of Kumano"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Human, Shaman), nID, Power(2), Life(2), CardType::Red)
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// If a creature dealt damage this turn by a source you controlled would die, exile it instead.
	// Not implemented: the replacement would need the sources of the damage.
}

//____________________________________________________________________________
//
CLifeofToshiroUmezawaCard::CLifeofToshiroUmezawaCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Life of Toshiro Umezawa"), nID, _T("1") BLACK_MANA_TEXT, _T("Memory of Toshiro"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CLifeofToshiroUmezawaCard::OnSelected))
{
	// I, II - Choose one - Target creature gets +2/+2 until end of turn; or target creature gets -1/-1 until end of turn; or you
	// gain 2 life.
	// Partial: the creature (up to one) is chosen as the chapter triggers and the mode as it resolves.
	for (int nChapter = 1; nChapter <= 2; ++nChapter)
		m_Saga.AddChapterTarget(nChapter, CAbility::ResolutionStartedCallback(this, &CLifeofToshiroUmezawaCard::BeforeChapter),
			Characteristic::Positive)->SetSubjectCount(0, 1);
}

bool CLifeofToshiroUmezawaCard::BeforeChapter(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() != ZoneId::Battlefield)
		pTarget = NULL;

	std::vector<SelectionEntry> entries;
	if (pTarget)
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.cpAssociatedCard = pTarget;
		entry.strText.Format(_T("%s gets +2/+2 until end of turn"), pTarget->GetCardName(TRUE));
		entries.push_back(entry);
		entry.dwContext = 2;
		entry.strText.Format(_T("%s gets -1/-1 until end of turn"), pTarget->GetCardName(TRUE));
		entries.push_back(entry);
	}
	SelectionEntry lifeEntry;
	lifeEntry.dwContext = 3;
	lifeEntry.strText = _T("You gain 2 life");
	entries.push_back(lifeEntry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pTarget);
	return false;
}

void CLifeofToshiroUmezawaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTarget = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 3)
			GainLife(this, pSelectionPlayer, 2);
		else if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		{
			if (it->dwContext == 1)
				PumpCreature(pTarget, +2, +2);
			else
				PumpCreature(pTarget, -1, -1);
		}
	}
}

CMemoryofToshiroCard::CMemoryofToshiroCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Memory of Toshiro"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Human, Samurai), nID, Power(2), Life(3), CardType::Black)
{
	// {T}, Pay 1 life: Add {B}. Spend this mana only to cast an instant or sorcery spell.
	// Partial: the mana has no restriction (the engine has no restricted mana).
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, BLACK_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->AddPayLifeDeltaCost(Life(-1));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CMichikosReignofTruthCard::CMichikosReignofTruthCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Michiko's Reign of Truth"), nID, _T("1") WHITE_MANA_TEXT, _T("Portrait of Michiko"))
{
	// I, II - Target creature gets +1/+1 until end of turn for each artifact and/or enchantment you control.
	for (int nChapter = 1; nChapter <= 2; ++nChapter)
		m_Saga.AddChapterTarget(nChapter, CAbility::ResolutionStartedCallback(this, &CMichikosReignofTruthCard::BeforePump),
			Characteristic::Positive);
}

bool CMichikosReignofTruthCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		int nCount = CountArtifactsAndEnchantments(pAction->GetController());
		if (nCount > 0)
			PumpCreature(pCard, nCount, nCount);
	}
	return false;
}

CPortraitofMichikoCard::CPortraitofMichikoCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Portrait of Michiko"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Human, Noble), nID, Power(0), Life(0), CardType::White)
{
	// This creature gets +1/+1 for each artifact and/or enchantment you control.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield,
			new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false)));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
COkibaReckonerRaidCard::COkibaReckonerRaidCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Okiba Reckoner Raid"), nID, BLACK_MANA_TEXT, _T("Nezumi Road Captain"))
{
	// I, II - Each opponent loses 1 life and you gain 1 life.
	SAGA_CHAPTER(1, COkibaReckonerRaidCard, BeforeDrain);
	SAGA_CHAPTER(2, COkibaReckonerRaidCard, BeforeDrain);
}

bool COkibaReckonerRaidCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

CNezumiRoadCaptainCard::CNezumiRoadCaptainCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Nezumi Road Captain"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Rat, Rogue), nID, Power(2), Life(2), CardType::Black)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Vehicles you control have menace.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new VehicleComparer,
			Power(+0), Life(+0), CreatureKeyword::CantBeBlockedBy1));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CRoaringEarthCard::CRoaringEarthCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Roaring Earth"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// Landfall - Whenever a land you control enters, put a +1/+1 counter on target creature or Vehicle you control.
	CTargeting* pTargeting = AddLandfallTargetTrigger(this, &CRoaringEarthCard::BeforeCounter, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new VehicleComparer));
	pTargeting->SetIncludeControllerCardsOnly();

	// Channel - {X}{G}{G}, Discard this card: Put X +1/+1 counters on target land you control. It becomes a 0/0 green Spirit
	// creature with haste. It's still a land. (an IsAlsoA token of ATokens, as Karn, the Great Creator)
	CActivatedAbility<CTargetSpell>* pChannel = AddTargetChannelAbility(this, GREEN_MANA_TEXT GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::_Land, false), Characteristic::Positive,
		_T("Channel - {X}{G}{G}, Discard this card: Put X +1/+1 counters on target land you control. It becomes a 0/0 green Spirit creature with haste. Activates"),
		&CRoaringEarthCard::BeforeAnimate);
	pChannel->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	pChannel->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CRoaringEarthCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard);
	return false;
}

bool CRoaringEarthCard::BeforeAnimate(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	CCard* pLand = pAction->GetAssociatedCard();
	if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (nX > 0)
		AddPlusCounter(pLand, nX);
	if (!pLand->GetCardType().IsCreature() && !pLand->GetIsAlsoA())
		CCardIsAlsoAModifier(SPIRIT_AL_TOKEN_NAME, SPIRIT_AL_TOKEN_ID, pAction->GetController()).ApplyTo(pLand);
	return false;
}

//____________________________________________________________________________
//
CShortCircuitCard::CShortCircuitCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Short Circuit"), nID, _T("1") BLUE_MANA_TEXT, -3, 0, CreatureKeyword::Null, Characteristic::Negative)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// ... and loses flying.
	m_pBonus->GetCreatureKeywordMod().GetModifier().SetToRemove(CreatureKeyword::Flying);
}

//____________________________________________________________________________
//
CTalesofMasterSeshiroCard::CTalesofMasterSeshiroCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Tales of Master Seshiro"), nID, _T("4") GREEN_MANA_TEXT, _T("Seshiro's Living Legacy"))
{
	// I, II - Put a +1/+1 counter on target creature or Vehicle you control. It gains vigilance until end of turn.
	for (int nChapter = 1; nChapter <= 2; ++nChapter)
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(nChapter,
			CAbility::ResolutionStartedCallback(this, &CTalesofMasterSeshiroCard::BeforeCounter), Characteristic::Positive);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new VehicleComparer));
		pTargeting->SetIncludeControllerCardsOnly();
	}
}

bool CTalesofMasterSeshiroCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		AddPlusCounter(pCard);
		if (pCard->GetCardType().IsCreature())
			PumpCreature(pCard, 0, 0, CreatureKeyword::Vigilance);
	}
	return false;
}

CSeshirosLivingLegacyCard::CSeshirosLivingLegacyCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Seshiro's Living Legacy"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Snake, Warrior), nID, Power(5), Life(5), CardType::Green)
{
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
}

//____________________________________________________________________________
//
CTamiyosCompleationCard::CTamiyosCompleationCard(CGame* pGame, UINT nID)
	: CEnchantCard(pGame, _T("Tamiyo's Compleation"), CardType::EnchantPermanent, nID, _T("3") BLUE_MANA_TEXT,
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact | CardType::Planeswalker, false)))
	, m_pFrozen(NULL)
{
	// Flash. Enchant artifact, creature, or planeswalker
	GetCardKeyword()->AddFlash(FALSE);
	m_pEnchantSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// When this Aura enters, tap enchanted permanent. If it's an Equipment, unattach it.
	// Enchanted permanent ... doesn't untap during its controller's untap step. (given as the Aura enters and removed as it leaves
	// the battlefield, as Time of Ice)
	// Partial: enchanted permanent doesn't lose its abilities.
	AddEnterTrigger(this, &CTamiyosCompleationCard::BeforeTap);
	AddLeaveTrigger(this, &CTamiyosCompleationCard::BeforeRemove);
}

bool CTamiyosCompleationCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = GetEnchantedOn();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return true;

	CCardOrientationModifier(TRUE).ApplyTo(pCard);
	if ((pCard->GetCardType() & CardType::Equipment).Any())
		UnequipAll(pCard);
	if (!m_pFrozen)
	{
		CCardKeywordModifier(CardKeyword::NoUntapInUntapPhase, TRUE, FALSE).ApplyTo(pCard);
		m_pFrozen = pCard;
	}
	return true;
}

bool CTamiyosCompleationCard::BeforeRemove(CAbilityAction* pAction)
{
	if (m_pFrozen && m_pFrozen->GetZoneId() == ZoneId::Battlefield)
		CCardKeywordModifier(CardKeyword::NoUntapInUntapPhase, TRUE, FALSE).RemoveFrom(m_pFrozen);
	m_pFrozen = NULL;
	return true;
}

//____________________________________________________________________________
//
CTeachingsoftheKirinCard::CTeachingsoftheKirinCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Teachings of the Kirin"), nID, _T("1") GREEN_MANA_TEXT, _T("Kirin-Touched Orochi"))
{
	// I - Mill three cards. Create a 1/1 colorless Spirit creature token.
	SAGA_CHAPTER(1, CTeachingsoftheKirinCard, BeforeChapter1);

	// II - Put a +1/+1 counter on target creature you control.
	m_Saga.AddChapterTarget(2, CAbility::ResolutionStartedCallback(this, &CTeachingsoftheKirinCard::BeforeChapter2),
		Characteristic::Positive)->SetIncludeControllerCardsOnly();
}

bool CTeachingsoftheKirinCard::BeforeChapter1(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_V_TOKEN_NAME, SPIRIT_V_TOKEN_ID, 1);
	return true;
}

bool CTeachingsoftheKirinCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard);
	return false;
}

CKirinTouchedOrochiCard::CKirinTouchedOrochiCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Kirin-Touched Orochi"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Snake, Monk), nID, Power(1), Life(1), CardType::Green)
{
	// Whenever this creature attacks, choose one - Exile target creature card from a graveyard. When you do, create a 1/1 colorless
	// Spirit creature token; or exile target noncreature card from a graveyard. When you do, put a +1/+1 counter on target
	// creature you control.
	// Partial: the mode is that of the card exiled (up to one card in a graveyard), and the +1/+1 counter goes on this creature.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CKirinTouchedOrochiCard::BeforeExile, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetSubjectCount(0, 1);
}

bool CKirinTouchedOrochiCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	BOOL bCreature = pCard->GetCardType().IsCreature();
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Exile)
		return false;

	if (bCreature)
		CreateTokens(GetGame(), pAction->GetController(), SPIRIT_V_TOKEN_NAME, SPIRIT_V_TOKEN_ID, 1);
	else if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this);
	return false;
}

//____________________________________________________________________________
//
CTheFallofLordKondaCard::CTheFallofLordKondaCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("The Fall of Lord Konda"), nID, _T("2") WHITE_MANA_TEXT, _T("Fragment of Konda"))
{
	// I - Exile target creature an opponent controls with mana value 4 or greater.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(1,
		CAbility::ResolutionStartedCallback(this, &CTheFallofLordKondaCard::BeforeChapter1), Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::greater_equal<int> >(4));
	pTargeting->SetIncludeNonControllerCardsOnly();

	// II - Each player gains control of all permanents they own.
	SAGA_CHAPTER(2, CTheFallofLordKondaCard, BeforeChapter2);
}

bool CTheFallofLordKondaCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

bool CTheFallofLordKondaCard::BeforeChapter2(CAbilityAction* pAction)
{
	// (as Switcheroo: the control of each permanent is transferred to its owner)
	CCountedCardContainer cards;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetOwner() != pCard->GetController())
				cards.AddCard(pCard, CardPlacement::Top);
		}
	}
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		CTransferControlModifier(GetGame(), pCard, pCard).ApplyTo(pCard->GetOwner());
	}
	return true;
}

CFragmentofKondaCard::CFragmentofKondaCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Fragment of Konda"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Human, Noble), nID, Power(1), Life(3), CardType::White)
	, m_nToZone(0)
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// When this creature dies, draw a card. (the back face goes to the _Tokens zone and the Saga card to the graveyard: the
	// destination is remembered in Move)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFragmentofKondaCard::SetLeaveContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFragmentofKondaCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

void CFragmentofKondaCard::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement, BOOL can_dredge)
{
	m_nToZone = (GetZoneId() == ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Graveyard) ? 1 : 0;
	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);
	m_nToZone = 0;
}

bool CFragmentofKondaCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return m_nToZone == 1 || (pToZone && pToZone->GetZoneId() == ZoneId::Graveyard);
}

bool CFragmentofKondaCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTheKamiWarCard::CTheKamiWarCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("The Kami War"), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, _T("O-Kagachi Made Manifest"))
{
	// I - Exile target nonland permanent an opponent controls.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(1,
			CAbility::ResolutionStartedCallback(this, &CTheKamiWarCard::BeforeChapter1), Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
		pTargeting->SetIncludeNonControllerCardsOnly();
	}

	// II - Return up to one other target nonland permanent to its owner's hand. Then each opponent discards a card.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(2,
			CAbility::ResolutionStartedCallback(this, &CTheKamiWarCard::BeforeChapter2), Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
			new NegateCardComparer(new SpecificCardComparer(this))));
		pTargeting->SetSubjectCount(0, 1);
	}
}

bool CTheKamiWarCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

bool CTheKamiWarCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);

	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	return false;
}

COKagachiMadeManifestCard::COKagachiMadeManifestCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("O-Kagachi Made Manifest"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Dragon, Spirit), nID, Power(6), Life(6),
		CardType::White | CardType::Blue | CardType::Black | CardType::Red | CardType::Green)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &COKagachiMadeManifestCard::OnSelected))
{
	// O-Kagachi Made Manifest is all colors. Flying, trample
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this creature attacks, defending player chooses a nonland card in your graveyard. Return that card to your hand.
	// This creature gets +X/+0 until end of turn, where X is the mana value of that card.
	AddSelfAttackTrigger(this, &COKagachiMadeManifestCard::BeforeReturn);
}

bool COKagachiMadeManifestCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer cards;
	GetZoneCards(pController, ZoneId::Graveyard, TRUE, cards);
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pController);
	if (cards.GetSize() == 0 || !pOpponent)
		return true;

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pOpponent, (DWORD)pController);
	return true;
}

void COKagachiMadeManifestCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		int nManaValue = (int)pCard->GetConvertedManaCost();
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
		if (GetZoneId() == ZoneId::Battlefield && nManaValue > 0)
			PumpCreature(this, nManaValue, 0);
	}
}

//____________________________________________________________________________
//
CTheLongReachofNightCard::CTheLongReachofNightCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("The Long Reach of Night"), nID, _T("3") BLACK_MANA_TEXT, _T("Animus of Night's Reach"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTheLongReachofNightCard::OnSelected))
{
	// I, II - Each opponent sacrifices a creature of their choice unless they discard a card.
	SAGA_CHAPTER(1, CTheLongReachofNightCard, BeforeChapter);
	SAGA_CHAPTER(2, CTheLongReachofNightCard, BeforeChapter);
}

bool CTheLongReachofNightCard::BeforeChapter(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;

		BOOL bCreature = CountCreatures(GetGame(), pOpponent) > 0;
		BOOL bHand = pOpponent->GetZoneById(ZoneId::Hand)->GetSize() > 0;
		if (!bCreature)
			continue;	// (no reason to discard)
		if (!bHand)
		{
			ChooseAndMove(GetGame(), pOpponent, ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")),
				ZoneId::Graveyard, MoveType::Sacrifice);
			continue;
		}

		std::vector<SelectionEntry> entries;
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Sacrifice a creature");
		entries.push_back(entry);
		entry.dwContext = 2;
		entry.strText = _T("Discard a card");
		entries.push_back(entry);
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pOpponent);
	}
	return true;
}

void CTheLongReachofNightCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")),
				ZoneId::Graveyard, MoveType::Sacrifice);
		else
			DiscardCards(GetGame(), pSelectionPlayer, 1);
	}
}

CAnimusofNightsReachCard::CAnimusofNightsReachCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Animus of Night's Reach"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE(Spirit), nID, Power(0), Life(4), CardType::Black)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever this creature attacks, it gets +X/+0 until end of turn, where X is the number of creature cards in defending
	// player's graveyard. (the defending player is the first opponent)
	AddSelfAttackTrigger(this, &CAnimusofNightsReachCard::BeforePump);
}

bool CAnimusofNightsReachCard::BeforePump(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pAction->GetController());
	if (!pOpponent || GetZoneId() != ZoneId::Battlefield)
		return true;
	int nCount = CCardFilter::GetFilter(_T("creatures"))->CountIncluded(pOpponent->GetZoneById(ZoneId::Graveyard)->GetCardContainer());
	if (nCount > 0)
		PumpCreature(this, nCount, 0);
	return true;
}

//____________________________________________________________________________
//
CTheModernAgeCard::CTheModernAgeCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("The Modern Age"), nID, _T("1") BLUE_MANA_TEXT, _T("Vector Glider"))
{
	// I, II - Draw a card, then discard a card.
	SAGA_CHAPTER(1, CTheModernAgeCard, BeforeLoot);
	SAGA_CHAPTER(2, CTheModernAgeCard, BeforeLoot);
}

bool CTheModernAgeCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

CVectorGliderCard::CVectorGliderCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Vector Glider"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE(Spirit), nID, Power(2), Life(3), CardType::Blue)
{
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CTheRestorationofEiganjoCard::CTheRestorationofEiganjoCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("The Restoration of Eiganjo"), nID, _T("2") WHITE_MANA_TEXT, _T("Architect of Restoration"))
	, m_PlainsFilter(_T("a basic Plains card"), _T("basic Plains cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Plains, false)))
{
	// I - Search your library for a basic Plains card, reveal it, put it into your hand, then shuffle.
	SAGA_CHAPTER(1, CTheRestorationofEiganjoCard, BeforeChapter1);

	// II - You may discard a card. When you do, return target permanent card with mana value 2 or less from your graveyard to the
	// battlefield tapped.
	// Partial: the card (up to one) is chosen as the chapter triggers, before the discard.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(2,
		CAbility::ResolutionStartedCallback(this, &CTheRestorationofEiganjoCard::BeforeChapter2), Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(
		new CardTypeComparer(CardType::_Permanent, false), new ConvertedManaCostComparer<std::less_equal<int> >(2)));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CTheRestorationofEiganjoCard::BeforeChapter1(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_PlainsFilter);
	return true;
}

bool CTheRestorationofEiganjoCard::BeforeChapter2(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = pAction->GetAssociatedCard();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() >= nBefore || !pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier pReturn = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController);
	pReturn.SetTapped(TRUE);
	pReturn.ApplyTo(pCard);
	return false;
}

CArchitectofRestorationCard::CArchitectofRestorationCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Architect of Restoration"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Fox, Monk), nID, Power(3), Life(4), CardType::White)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature attacks or blocks, create a 1/1 colorless Spirit creature token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::EventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingOrBlockingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArchitectofRestorationCard::BeforeSpirit));
	AddAbility(cpAbility.GetPointer());
}

bool CArchitectofRestorationCard::BeforeSpirit(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_V_TOKEN_NAME, SPIRIT_V_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CTheShatteredStatesEraCard::CTheShatteredStatesEraCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("The Shattered States Era"), nID, _T("4") RED_MANA_TEXT, _T("Nameless Conqueror"))
{
	// I - Gain control of target creature until end of turn. Untap it. It gains haste until end of turn.
	m_Saga.AddChapterTarget(1, CAbility::ResolutionStartedCallback(this, &CTheShatteredStatesEraCard::BeforeChapter1),
		Characteristic::Negative);
	// II - Creatures you control get +1/+0 until end of turn.
	SAGA_CHAPTER(2, CTheShatteredStatesEraCard, BeforeChapter2);
}

bool CTheShatteredStatesEraCard::BeforeChapter1(CAbilityAction* pAction)
{
	GainControlUntilEndOfTurn(this, pAction->GetAssociatedCard());
	return false;
}

bool CTheShatteredStatesEraCard::BeforeChapter2(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), +1, 0);
	return true;
}

CNamelessConquerorCard::CNamelessConquerorCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Nameless Conqueror"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Human, Samurai), nID, Power(3), Life(3), CardType::Red)
{
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
}

//____________________________________________________________________________
//
CTouchtheSpiritRealmCard::CTouchtheSpiritRealmCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Touch the Spirit Realm"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, exile up to one target artifact or creature until this enchantment leaves the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CTouchtheSpiritRealmCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)));
	pTargeting->SetSubjectCount(0, 1);
	AddLeaveTrigger(this, &CTouchtheSpiritRealmCard::BeforeReturn);

	// Channel - {1}{W}, Discard this card: Exile target artifact or creature. Return it to the battlefield under its owner's control
	// at the beginning of the next end step.
	AddTargetChannelAbility(this, _T("1") WHITE_MANA_TEXT,
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)), Characteristic::Negative,
		_T("Channel - {1}{W}, Discard this card: Exile target artifact or creature. Return it at the beginning of the next end step. Activates"),
		&CTouchtheSpiritRealmCard::BeforeChannel);
}

bool CTouchtheSpiritRealmCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pCard, pAction->GetController());
	return false;
}

bool CTouchtheSpiritRealmCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

bool CTouchtheSpiritRealmCard::BeforeChannel(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Exile)
		return false;

	CScheduledCardModifier pModifier = CScheduledCardModifier(GetGame(),
		new CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others),
		TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
	pModifier.ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CTributetoHorobiCard::CTributetoHorobiCard(CGame* pGame, UINT nID)
	: CNeoSagaBase(pGame, _T("Tribute to Horobi"), nID, _T("1") BLACK_MANA_TEXT, _T("Echo of Death's Wail"))
{
	// I, II - Each opponent creates a 1/1 black Rat Rogue creature token.
	SAGA_CHAPTER(1, CTributetoHorobiCard, BeforeRats);
	SAGA_CHAPTER(2, CTributetoHorobiCard, BeforeRats);
}

bool CTributetoHorobiCard::BeforeRats(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			CreateTokens(GetGame(), GetGame()->GetPlayer(ip), RAT_ROGUE_A_TOKEN_NAME, RAT_ROGUE_A_TOKEN_ID, 1);
	return true;
}

CEchoofDeathsWailCard::CEchoofDeathsWailCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Echo of Death's Wail"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE(Spirit), nID, Power(3), Life(3), CardType::Black)
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Flying, haste
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature enters, gain control of all Rat tokens.
	AddEnterTrigger(this, &CEchoofDeathsWailCard::BeforeGainControl);

	// Whenever this creature attacks, you may sacrifice another creature. If you do, draw a card.
	AddSelfAttackTrigger(this, &CEchoofDeathsWailCard::BeforeSacrifice, true);
}

bool CEchoofDeathsWailCard::BeforeGainControl(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer rats;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pController)
			continue;
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsToken() && CreatureTypeComparer(CREATURE_TYPE(Rat), false)(pCard))
				rats.AddCard(pCard, CardPlacement::Top);
		}
	}
	for (int i = 0; i < rats.GetSize(); ++i)
		CGainControlModifier(GetGame(), this).ApplyTo(rats.GetAt(i));
	return true;
}

bool CEchoofDeathsWailCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nBefore = m_OtherCreatureFilter.CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_OtherCreatureFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	int nAfter = m_OtherCreatureFilter.CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nAfter < nBefore)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CTwistedEmbraceCard::CTwistedEmbraceCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Twisted Embrace"), nID, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, +1, +1, CreatureKeyword::Null,
		Characteristic::Positive)
{
	// Enchant artifact or creature you control
	m_pEnchantSpell->GetTargeting()->SetIncludeControllerCardsOnly();

	// When this Aura enters, destroy target creature or planeswalker an opponent controls.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CTwistedEmbraceCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CTwistedEmbraceCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
#define CONSTRUCT_F_TOKEN_NAME		_T("Construct (F)")
#define CONSTRUCT_F_TOKEN_ID		55237

//____________________________________________________________________________
//
CAncestralKatanaCard::CAncestralKatanaCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ancestral Katana"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// Whenever a Samurai or Warrior you control attacks alone, you may pay {1}. When you do, attach this Equipment to it.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingAloneEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAncestralKatanaCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAncestralKatanaCard::BeforeAttach));
	AddAbility(cpAbility.GetPointer());

	// Equipped creature gets +2/+1. Equip {3}
	counted_ptr<CEquipAbility> cpEquip(::CreateObject<CEquipAbility>(this, _T("3")));
	AddEquipBonus(cpEquip.GetPointer(), this, +2, +1, CreatureKeyword::Null);
	AddAbility(cpEquip.GetPointer());
}

bool CAncestralKatanaCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	if (!pCreature || !CreatureTypeComparer(CREATURE_TYPE2(Samurai, Warrior), false)(pCreature))
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CAncestralKatanaCard::BeforeAttach(CAbilityAction* pAction)
{
	CCard* pCreature = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		AttachEquipment(this, pCreature);
	return true;
}

//____________________________________________________________________________
//
CBronzeCudgelsCard::CBronzeCudgelsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bronze Cudgels"), CardType::Artifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
	, m_nTurn(-1)
	, m_nCount(0)
{
	// {2}: Until end of turn, equipped creature gets +X/+0, where X is the number of times this ability has resolved this turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->SetAbilityText(_T("{2}: Until end of turn, equipped creature gets +X/+0, where X is the number of times this ability has resolved this turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBronzeCudgelsCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}

	// Equip {1}
	counted_ptr<CEquipAbility> cpEquip(::CreateObject<CEquipAbility>(this, _T("1")));
	AddAbility(cpEquip.GetPointer());
}

bool CBronzeCudgelsCard::BeforePump(CAbilityAction* pAction)
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nCount = 0;
	}
	++m_nCount;

	CCard* pCreature = GetEquippedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCreature, m_nCount, 0);
	return true;
}

//____________________________________________________________________________
//
CDragonsparkReactorCard::CDragonsparkReactorCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dragonspark Reactor"), CardType::Artifact, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Artifact)
	, m_nCharges(0)
{
	// Whenever this artifact or another artifact you control enters, put a charge counter on this artifact.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDragonsparkReactorCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// (keeps the number of charge counters, as they change: they're removed as it's sacrificed; as The Ozolith)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDragonsparkReactorCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {4}, Sacrifice this artifact: It deals damage equal to the number of charge counters on it to target player and that much
	// damage to up to one target creature.
	{
		counted_ptr<CActivatedAbility<CDoubleTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDoubleTargetSpell>>(this, _T("4"),
				new FalseCardComparer, TRUE,
				new AnyCreatureComparer, FALSE, _T("")));
		cpAbility->AddSacrificeCost();
		cpAbility->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->GetTargeting2()->SetSubjectCount(0, 1);
		cpAbility->SetAbilityText(_T("{4}, Sacrifice this artifact: It deals damage equal to the number of charge counters on it to target player and up to one target creature. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDragonsparkReactorCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDragonsparkReactorCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(CHARGE_COUNTER, +1).ApplyTo(this);
	return true;
}

bool CDragonsparkReactorCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	LPCTSTR name, int old, int n_value)
{
	if (pFromCard == this && GetZoneId() == ZoneId::Battlefield && CString(name) == CString(CHARGE_COUNTER))
		m_nCharges = n_value;
	return false;
}

bool CDragonsparkReactorCard::BeforeDamage(CAbilityAction* pAction)
{
	int nDamage = m_nCharges;
	m_nCharges = 0;
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction || nDamage <= 0)
		return false;

	CPlayer* pPlayer = (CPlayer*)pDoubleAction->GetTargetGroup1().GetFirstPlayerSubject();
	if (pPlayer)
		CLifeModifier(Life(-nDamage), this, PreventableType::Preventable,
			DamageType::AbilityDamage | DamageType::NonCombatDamage).ApplyTo(pPlayer);

	CCountedCardContainer creatures;
	pDoubleAction->GetTargetGroup2().GetCardSubjects(creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		DealDamageToCreature(this, creatures.GetAt(i), nDamage);
	return false;
}

//____________________________________________________________________________
//
CEaterofVirtueCard::CEaterofVirtueCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Eater of Virtue"), CardType::_LegendaryArtifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
	, m_pEquipped(NULL)
{
	// Whenever equipped creature dies, exile it.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEaterofVirtueCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEaterofVirtueCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// Equipped creature gets +2/+0. Equip {1}
	{
		counted_ptr<CEquipAbility> cpEquip(::CreateObject<CEquipAbility>(this, _T("1")));
		AddEquipBonus(cpEquip.GetPointer(), this, +2, 0, CreatureKeyword::Null);
		cpEquip->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEaterofVirtueCard::BeforeEquip));
		AddAbility(cpEquip.GetPointer());
	}

	// As long as a card exiled with Eater of Virtue has flying, equipped creature has flying. The same is true for first strike,
	// double strike, deathtouch, haste, hexproof, indestructible, lifelink, menace, protection, reach, trample, and vigilance.
	// Partial: protection isn't shared.
	AddKeywordAbility(CreatureKeyword::Flying, CardKeyword::Null);
	AddKeywordAbility(CreatureKeyword::FirstStrike, CardKeyword::Null);
	AddKeywordAbility(CreatureKeyword::DoubleStrike, CardKeyword::Null);
	AddKeywordAbility(CreatureKeyword::Haste, CardKeyword::Null);
	AddKeywordAbility(CreatureKeyword::CantBeBlockedBy1, CardKeyword::Null);
	AddKeywordAbility(CreatureKeyword::Reach, CardKeyword::Null);
	AddKeywordAbility(CreatureKeyword::Trample, CardKeyword::Null);
	AddKeywordAbility(CreatureKeyword::Vigilance, CardKeyword::Null);
	AddKeywordAbility(CreatureKeyword::Null, CardKeyword::Deathtouch);
	AddKeywordAbility(CreatureKeyword::Null, CardKeyword::Hexproof);
	AddKeywordAbility(CreatureKeyword::Null, CardKeyword::Indestructible);
	AddKeywordAbility(CreatureKeyword::Null, CardKeyword::Lifelink);
}

void CEaterofVirtueCard::AddKeywordAbility(CreatureKeyword creatureKeyword, CardKeyword cardKeyword)
{
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new EaterKeywordComparer(this, &m_Exiled, creatureKeyword, cardKeyword),
			Power(+0), Life(+0), creatureKeyword));
	if (cardKeyword != CardKeyword::Null)
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(cardKeyword);
	AddAbility(cpAbility.GetPointer());
}

bool CEaterofVirtueCard::BeforeEquip(CAbilityAction* pAction)
{
	m_pEquipped = pAction->GetAssociatedCard();
	return true;
}

bool CEaterofVirtueCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || (pCard != GetEquippedOn() && pCard != m_pEquipped))
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CEaterofVirtueCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return true;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Exile && !pCard->GetCardType().IsToken())
		m_Exiled.AddCard(pCard, CardPlacement::Top);
	if (m_pEquipped == pCard)
		m_pEquipped = NULL;
	return true;
}

//____________________________________________________________________________
//
CEcologistsTerrariumCard::CEcologistsTerrariumCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ecologist's Terrarium"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// When this artifact enters, you may search your library for a basic land card, reveal it, put it into your hand, then
	// shuffle.
	AddEnterTrigger(this, &CEcologistsTerrariumCard::BeforeSearch, true);

	// {2}, {T}, Sacrifice this artifact: Put a +1/+1 counter on target creature. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	AddAbility(cpAbility.GetPointer());
}

bool CEcologistsTerrariumCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

//____________________________________________________________________________
//
CEnormousEnergyBladeCard::CEnormousEnergyBladeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Enormous Energy Blade"), CardType::Artifact | CardType::Equipment, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +4/+0. Equip {2}
	// Whenever this Equipment becomes attached to a creature, tap that creature. (as the equip ability resolves)
	// Partial: only when it's attached with its equip ability.
	counted_ptr<CEquipAbility> cpEquip(::CreateObject<CEquipAbility>(this, _T("2")));
	AddEquipBonus(cpEquip.GetPointer(), this, +4, 0, CreatureKeyword::Null);
	cpEquip->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEnormousEnergyBladeCard::BeforeEquip));
	AddAbility(cpEquip.GetPointer());
}

bool CEnormousEnergyBladeCard::BeforeEquip(CAbilityAction* pAction)
{
	CCard* pCreature = pAction->GetAssociatedCard();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield && pCreature != GetEquippedOn())
		CCardOrientationModifier(TRUE).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CMirrorBoxCard::CMirrorBoxCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mirror Box"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// The "legend rule" doesn't apply to permanents you control. (as Mirror Gallery)
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::NoLegendRule));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Each legendary creature you control gets +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Legendary, false)),
				Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Each nontoken creature you control gets +1/+1 for each other creature you control with the same name as that creature.
	// (one +1/+1 bonus for each count from 1 to 10, as Toxrill)
	for (int n = 1; n <= 10; ++n)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new MirrorBoxNameComparer(this, n), Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CMnemonicSphereCard::CMnemonicSphereCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mnemonic Sphere"), CardType::Artifact, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Artifact)
{
	// {1}{U}, Sacrifice this artifact: Draw two cards.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("1") BLUE_MANA_TEXT, 2));
	cpAbility->AddSacrificeCost();
	AddAbility(cpAbility.GetPointer());

	// Channel - {U}, Discard this card: Draw a card.
	AddChannelAbility(this, BLUE_MANA_TEXT, _T("Channel - {U}, Discard this card: Draw a card. Activates"),
		&CMnemonicSphereCard::BeforeDraw);
}

bool CMnemonicSphereCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMoonsnarePrototypeCard::CMoonsnarePrototypeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Moonsnare Prototype"), CardType::Artifact, nID,
		BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_TapFilter(_T("another artifact or creature"), _T("other artifacts or creatures"),
		new AndCardComparer(
			new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)),
			new NegateCardComparer(new SpecificCardComparer(this))))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMoonsnarePrototypeCard::OnSelected))
{
	// {T}, Tap an untapped artifact or creature you control: Add {C}.
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("1")));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddTapCardCost(1, &m_TapFilter);
		AddAbility(cpAbility.GetPointer());
	}

	// Channel - {4}{U}, Discard this card: The owner of target nonland permanent puts it on their choice of the top or bottom of
	// their library.
	AddTargetChannelAbility(this, _T("4") BLUE_MANA_TEXT, new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
		Characteristic::Negative,
		_T("Channel - {4}{U}, Discard this card: The owner of target nonland permanent puts it on the top or bottom of their library. Activates"),
		&CMoonsnarePrototypeCard::BeforeChannel);
}

bool CMoonsnarePrototypeCard::BeforeChannel(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.cpAssociatedCard = pCard;
	entry.strText.Format(_T("Put %s on top of your library"), pCard->GetCardName(TRUE));
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText.Format(_T("Put %s on the bottom of your library"), pCard->GetCardName(TRUE));
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pCard->GetOwner(), (DWORD)pCard);
	return false;
}

void CMoonsnarePrototypeCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others);
		if (it->dwContext == 2)
			pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CNetworkTerminalCard::CNetworkTerminalCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Network Terminal"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_TapFilter(_T("another artifact"), _T("other artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact, false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// {1}, {T}, Tap another untapped artifact you control: Draw a card, then discard a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddTapCardCost(1, &m_TapFilter);
	cpAbility->SetAbilityText(_T("{1}, {T}, Tap another untapped artifact you control: Draw a card, then discard a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNetworkTerminalCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CNetworkTerminalCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CNinjasKunaiCard::CNinjasKunaiCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ninja's Kunai"), CardType::Artifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
	, m_KunaiFilter(_T("Ninja's Kunai"), _T("Ninja's Kunai"), new SpecificCardComparer(this))
{
	// Equipped creature has "{1}, {T}, Sacrifice Ninja's Kunai: Ninja's Kunai deals 3 damage to any target." Equip {1}
	// (as Sorcerer's Wand)
	// Partial: it can't target planeswalkers, and the source of the damage is the creature.
	counted_ptr<CEquipAbility> cpEquip(::CreateObject<CEquipAbility>(this, _T("1")));
	cpEquip->AddCardModifier(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CNinjasKunaiCard::CreateKunaiAbility)));
	cpEquip->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNinjasKunaiCard::BeforeEquip));
	AddAbility(cpEquip.GetPointer());
}

bool CNinjasKunaiCard::BeforeEquip(CAbilityAction* pAction)
{
	UnequipAll(this);
	return true;
}

counted_ptr<CAbility> CNinjasKunaiCard::CreateKunaiAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CTargetChgLifeSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgLifeSpell>>(pCard,
			_T("1"),
			new AnyCreatureComparer, TRUE,
			Life(-3), PreventableType::Preventable));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_KunaiFilter);
	cpAbility->SetDamageType(DamageType::AbilityDamage | DamageType::NonCombatDamage);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
COniCultAnvilCard::COniCultAnvilCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Oni-Cult Anvil"), CardType::Artifact, nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, AbilityType::Artifact)
	, m_nTurn(-1)
{
	// Whenever one or more artifacts you control leave the battlefield during your turn, create a 1/1 colorless Construct artifact
	// creature token. This ability triggers only once each turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::_AllZones));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COniCultAnvilCard::SetLeaveContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COniCultAnvilCard::BeforeConstruct));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}, Sacrifice an artifact: This artifact deals 1 damage to each opponent. You gain 1 life.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("artifacts")));
		cpAbility->SetAbilityText(_T("{T}, Sacrifice an artifact: This artifact deals 1 damage to each opponent. You gain 1 life. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COniCultAnvilCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}
}

bool COniCultAnvilCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetGame()->GetActivePlayer() != GetController() || m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool COniCultAnvilCard::BeforeConstruct(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), CONSTRUCT_F_TOKEN_NAME, CONSTRUCT_F_TOKEN_ID, 1);
	return true;
}

bool COniCultAnvilCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CLifeModifier pDamage = CLifeModifier(Life(-1), this, PreventableType::Preventable,
		DamageType::AbilityDamage | DamageType::NonCombatDamage);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			pDamage.ApplyTo(GetGame()->GetPlayer(ip));
	GainLife(this, pController, 1);
	return true;
}

//____________________________________________________________________________
//
#define SPIRIT_X_TOKEN_NAME			_T("Spirit (X)")
#define SPIRIT_X_TOKEN_ID			55238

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

//____________________________________________________________________________
//
CAnchortoRealityCard::CAnchortoRealityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Anchor to Reality"), CardType::Sorcery, nID)
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)))
	, m_SearchFilter(_T("an Equipment or Vehicle card"), _T("Equipment or Vehicle cards"),
		new OrCardComparer(new CardTypeComparer(CardType::Equipment, false), new VehicleComparer))
{
	// As an additional cost to cast this spell, sacrifice an artifact or creature.
	// Search your library for an Equipment or Vehicle card, put that card onto the battlefield, then shuffle. If it has mana value
	// less than the sacrificed permanent's mana value, scry 2.
	CGenericSpell* pSpell = AddSorcery(this, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CAnchortoRealityCard::BeforeSearch);
	pSpell->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
}

bool CAnchortoRealityCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();

	int nSacrificed = 0;
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	if (pSacrificed && pSacrificed->GetSize() > 0)
		nSacrificed = (int)pSacrificed->GetAt(0)->GetConvertedManaCost();

	// (the card put onto the battlefield is the one that wasn't there before the search)
	std::set<CCard*> before;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.insert(pBattlefield->GetAt(i));

	SearchToBattlefield(GetGame(), pController, 1, &m_SearchFilter, FALSE);

	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (before.find(pCard) == before.end() && m_SearchFilter.IsCardIncluded(pCard))
		{
			if ((int)pCard->GetConvertedManaCost() < nSacrificed)
				CScryModifier(GetGame(), 2, this).ApplyTo(pController);
			break;
		}
	}
	return true;
}

//____________________________________________________________________________
//
CBanishingSlashCard::CBanishingSlashCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Banishing Slash"), CardType::Sorcery, nID)
{
	// Destroy up to one target artifact, enchantment, or tapped creature. Then if you control an artifact and an enchantment,
	// create a 2/2 white Samurai creature token with vigilance.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, WHITE_MANA_TEXT WHITE_MANA_TEXT,
			new OrCardComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false),
				new AndCardComparer(new AnyCreatureComparer, new TappedComparer)),
			FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->GetTargeting()->SetSubjectCount(0, 1);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBanishingSlashCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CBanishingSlashCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	if (ControlsArtifactAndEnchantment(pAction->GetController()))
		CreateTokens(GetGame(), pAction->GetController(), SAMURAI_A_TOKEN_NAME, SAMURAI_A_TOKEN_ID, 1);
	return false;
}

//____________________________________________________________________________
//
CBrilliantRestorationCard::CBrilliantRestorationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Brilliant Restoration"), CardType::Sorcery, nID)
{
	// Return all artifact and enchantment cards from your graveyard to the battlefield.
	// Partial: the Aura cards stay in the graveyard (there's nothing to attach them to as they return).
	AddSorcery(this, _T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, &CBrilliantRestorationCard::BeforeReturn);
}

bool CBrilliantRestorationCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer cards;
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		CardType cardType = pCard->GetCardType();
		if ((cardType.IsArtifact() || cardType.IsEnchantment()) && !(cardType & CardType::_Aura).Any())
			cards.AddCard(pCard, CardPlacement::Top);
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(cards.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CCommunewithSpiritsCard::CCommunewithSpiritsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Commune with Spirits"), CardType::Sorcery, nID)
	, m_Filter(_T("an enchantment or land card"), _T("enchantment or land cards"),
		new CardTypeComparer(CardType::_Enchantment | CardType::_Land, false))
{
	// Look at the top four cards of your library. You may reveal an enchantment or land card from among them and put it into your
	// hand. Put the rest on the bottom of your library in a random order.
	// Partial: you choose the order of the rest.
	AddSorcery(this, GREEN_MANA_TEXT, &CCommunewithSpiritsCard::BeforeLook);
}

bool CCommunewithSpiritsCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 4, 0, 1, &m_Filter);
	return true;
}

//____________________________________________________________________________
//
CEiganjoUprisingCard::CEiganjoUprisingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Eiganjo Uprising"), CardType::Sorcery, nID)
{
	// {X}{R}{W}: Create X 2/2 white Samurai creature tokens with vigilance. They gain menace and haste until end of turn.
	// Each opponent creates X minus one 2/2 white Samurai creature tokens with vigilance.
	CGenericSpell* pSpell = AddSorcery(this, RED_MANA_TEXT WHITE_MANA_TEXT, &CEiganjoUprisingCard::BeforeTokens);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

bool CEiganjoUprisingCard::BeforeTokens(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = GetX(pAction);
	if (nX <= 0)
		return true;

	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), SAMURAI_A_TOKEN_NAME, SAMURAI_A_TOKEN_ID, nX, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(tokens.GetAt(i), 0, 0, CreatureKeyword::CantBeBlockedBy1 | CreatureKeyword::Haste);

	if (nX > 1)
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			if (GetGame()->GetPlayer(ip) != pController)
				CreateTokens(GetGame(), GetGame()->GetPlayer(ip), SAMURAI_A_TOKEN_NAME, SAMURAI_A_TOKEN_ID, nX - 1);
	return true;
}

//____________________________________________________________________________
//
CExplosiveEntryCard::CExplosiveEntryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Explosive Entry"), CardType::Sorcery, nID)
{
	// Destroy up to one target artifact. Put a +1/+1 counter on up to one target creature.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, _T("1") RED_MANA_TEXT,
			new CardTypeComparer(CardType::Artifact, false), FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->GetTargeting1()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CExplosiveEntryCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CExplosiveEntryCard::BeforeResolution(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CCountedCardContainer artifacts, creatures;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(artifacts);
	pDoubleAction->GetTargetGroup2().GetCardSubjects(creatures);
	for (int i = 0; i < artifacts.GetSize(); ++i)
		if (artifacts.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(artifacts.GetAt(i), pAction->GetController());
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(creatures.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CExplosiveSingularityCard::CExplosiveSingularityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Explosive Singularity"), CardType::Sorcery, nID)
{
	// As an additional cost to cast this spell, you may tap any number of untapped creatures you control. This spell costs {1}
	// less to cast for each creature tapped this way. (as Convoke of Guilds of Ravnica, on the generic mana only)
	// Explosive Singularity deals 10 damage to any target.
	AddConvokeSpells(this, 8, RED_MANA_TEXT RED_MANA_TEXT, &CExplosiveSingularityCard::AddSingularitySpell);
}

void CExplosiveSingularityCard::AddSingularitySpell(LPCTSTR strCost, int nTapped)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, strCost,
			new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CExplosiveSingularityCard::BeforeDamage));
	SetConvoke(cpSpell.GetPointer(), nTapped);
	AddSpell(cpSpell.GetPointer());
}

bool CExplosiveSingularityCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 10);
	return false;
}

//____________________________________________________________________________
//
CFarewellCard::CFarewellCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Farewell"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CFarewellCard::OnSelected))
{
	// Choose one or more - Exile all artifacts; exile all creatures; exile all enchantments; exile all graveyards.
	// Partial: the modes are chosen as the spell resolves.
	AddSorcery(this, _T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CFarewellCard::BeforeChoose);
}

bool CFarewellCard::BeforeChoose(CAbilityAction* pAction)
{
	LPCTSTR texts[] = { _T("Exile all artifacts"), _T("Exile all creatures"), _T("Exile all enchantments"), _T("Exile all graveyards") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < _countof(texts); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i + 1;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 4, this, pAction->GetController());
	return true;
}

void CFarewellCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CardType toExile = CardType::Null;
	BOOL bPermanents = FALSE, bGraveyards = FALSE;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 4)
		{
			bGraveyards = TRUE;
			continue;
		}
		bPermanents = TRUE;
		if (it->dwContext == 1)
			toExile = toExile | CardType::Artifact;
		else if (it->dwContext == 2)
			toExile = toExile | CardType::Creature;
		else
			toExile = toExile | CardType::_Enchantment;
	}

	if (bPermanents)
	{
		CCountedCardContainer cards;
		GetAllPermanents(GetGame(), CardTypeComparer(toExile, false), cards);
		for (int i = 0; i < cards.GetSize(); ++i)
			if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
				CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(cards.GetAt(i));
	}
	if (bGraveyards)
		ExileAllGraveyards(GetGame(), pSelectionPlayer);
}

//____________________________________________________________________________
//
CImperialOathCard::CImperialOathCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Imperial Oath"), CardType::Sorcery, nID)
{
	// Create three 2/2 white Samurai creature tokens with vigilance. Scry 3.
	AddSorcery(this, _T("5") WHITE_MANA_TEXT, &CImperialOathCard::BeforeTokens);
}

bool CImperialOathCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SAMURAI_A_TOKEN_NAME, SAMURAI_A_TOKEN_ID, 3);
	CScryModifier(GetGame(), 3, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CInvokeDespairCard::CInvokeDespairCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Invoke Despair"), CardType::Sorcery, nID)
	, m_EnchantmentFilter(_T("an enchantment"), _T("enchantments"), new CardTypeComparer(CardType::_Enchantment, false))
	, m_PlaneswalkerFilter(_T("a planeswalker"), _T("planeswalkers"), new CardTypeComparer(CardType::Planeswalker, false))
{
	// Target opponent sacrifices a creature of their choice. If they can't, they lose 2 life and you draw a card. Then repeat this
	// process for an enchantment and a planeswalker.
	AddPlayerSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT,
		&CInvokeDespairCard::BeforeSacrifice)->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CInvokeDespairCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	const CCardFilter* filters[] = { CCardFilter::GetFilter(_T("creatures")), &m_EnchantmentFilter, &m_PlaneswalkerFilter };
	for (int i = 0; i < _countof(filters); ++i)
	{
		if (filters[i]->CountIncluded(pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
			ChooseAndMove(GetGame(), pOpponent, ZoneId::Battlefield, 1, 1, filters[i], ZoneId::Graveyard, MoveType::Sacrifice);
		else
		{
			CLifeModifier(Life(-2), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pOpponent);
			DrawCards(GetGame(), pController, 1);
		}
	}
	return false;
}

//____________________________________________________________________________
//
CInvokeJusticeCard::CInvokeJusticeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Invoke Justice"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInvokeJusticeCard::OnSelected))
{
	// Return target permanent card from your graveyard to the battlefield, then distribute four +1/+1 counters among any number of
	// creatures and/or Vehicles target player controls.
	// Partial: the counters are distributed among your creatures and Vehicles, one by one as the spell resolves.
	AddGraveyardSorcery(this, _T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT,
		new CardTypeComparer(CardType::_Permanent, false), &CInvokeJusticeCard::BeforeReturn);
}

bool CInvokeJusticeCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	RequestCounter(pController, 4);
	return false;
}

void CInvokeJusticeCard::RequestCounter(CPlayer* pPlayer, int nRemaining)
{
	std::vector<SelectionEntry> entries;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature() && !VehicleComparer()(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put a +1/+1 counter on %s (%d left)"), pCard->GetCardName(TRUE), nRemaining);
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pPlayer, (DWORD)nRemaining);
}

void CInvokeJusticeCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(pCard);
	}
	int nRemaining = (int)dwContext1 - 1;
	if (nRemaining > 0)
		RequestCounter(pSelectionPlayer, nRemaining);
}

//____________________________________________________________________________
//
CInvoketheAncientsCard::CInvoketheAncientsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Invoke the Ancients"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInvoketheAncientsCard::OnSelected))
{
	// Create two 4/5 green Spirit creature tokens. For each of them, put your choice of a reach counter, a vigilance counter, or a
	// trample counter on it.
	AddSorcery(this, _T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, &CInvoketheAncientsCard::BeforeTokens);
}

bool CInvoketheAncientsCard::BeforeTokens(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), SPIRIT_X_TOKEN_NAME, SPIRIT_X_TOKEN_ID, 2, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);

	LPCTSTR texts[] = { _T("Put a reach counter on %s"), _T("Put a vigilance counter on %s"), _T("Put a trample counter on %s") };
	for (int t = 0; t < tokens.GetSize(); ++t)
	{
		CCard* pToken = tokens.GetAt(t);
		std::vector<SelectionEntry> entries;
		for (int i = 0; i < _countof(texts); ++i)
		{
			SelectionEntry entry;
			entry.dwContext = i;
			entry.cpAssociatedCard = pToken;
			entry.strText.Format(texts[i], pToken->GetCardName(TRUE));
			entries.push_back(entry);
		}
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)pToken);
	}
	return true;
}

void CInvoketheAncientsCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pToken = (CCard*)dwContext1;
	if (!pToken || pToken->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 0)
			CCardCounterModifier(REACH_COUNTER, +1).ApplyTo(pToken);
		else if (it->dwContext == 1)
			CCardCounterModifier(VIGILANCE_COUNTER, +1).ApplyTo(pToken);
		else
			CCardCounterModifier(TRAMPLE_COUNTER, +1).ApplyTo(pToken);
	}
}

//____________________________________________________________________________
//
CInvoketheWindsCard::CInvoketheWindsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Invoke the Winds"), CardType::Sorcery, nID)
{
	// Gain control of target artifact or creature. Untap it. (as Act of Treason, without returning it)
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT,
			new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)),
			ZoneId::Battlefield, ZoneId::Battlefield, FALSE, MoveType::Others));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(FALSE));
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CKaitosPursuitCard::CKaitosPursuitCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Kaito's Pursuit"), CardType::Sorcery, nID)
{
	// Target player discards two cards. Ninjas and Rogues you control gain menace until end of turn.
	AddPlayerSorcery(this, _T("2") BLACK_MANA_TEXT, &CKaitosPursuitCard::BeforeDiscard);
}

bool CKaitosPursuitCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		DiscardCards(GetGame(), pPlayer, 2);

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE2(Ninja, Rogue), false)(creatures.GetAt(i)))
			PumpCreature(creatures.GetAt(i), 0, 0, CreatureKeyword::CantBeBlockedBy1);
	return false;
}

//____________________________________________________________________________
//
CLuckyOfferingCard::CLuckyOfferingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lucky Offering"), CardType::Sorcery, nID)
{
	// Destroy target artifact with mana value 3 or less. You gain 3 life.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, WHITE_MANA_TEXT,
			new AndCardComparer(new CardTypeComparer(CardType::Artifact, false), new ConvertedManaCostComparer<std::less_equal<int> >(3)),
			FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLuckyOfferingCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CLuckyOfferingCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	GainLife(this, pAction->GetController(), 3);
	return false;
}

//____________________________________________________________________________
//
CMaliciousMalfunctionCard::CMaliciousMalfunctionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Malicious Malfunction"), CardType::Sorcery, nID)
{
	// All creatures get -2/-2 until end of turn. If a creature would die this turn, exile it instead. (as Lava Coil)
	// Partial: the replacement only applies to the creatures on the battlefield as it resolves.
	AddSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CMaliciousMalfunctionCard::BeforeResolution);
}

bool CMaliciousMalfunctionCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetAllPermanents(GetGame(), AnyCreatureComparer(), creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCreature = creatures.GetAt(i);
		CReplacementKeywordModifier pModifier;
		pModifier.GetModifier().SetOneTurnOnly(TRUE);
		pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
		pModifier.ApplyTo(pCreature);
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(creatures.GetAt(i), -2, -2);
	return true;
}

//____________________________________________________________________________
//
COkibaSalvageCard::COkibaSalvageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Okiba Salvage"), CardType::Sorcery, nID)
{
	// Return target creature or Vehicle card from your graveyard to the battlefield. Then put two +1/+1 counters on that permanent
	// if you control an artifact and an enchantment.
	AddGraveyardSorcery(this, _T("4") BLACK_MANA_TEXT, new OrCardComparer(new AnyCreatureComparer, new VehicleComparer),
		&COkibaSalvageCard::BeforeReturn);
}

bool COkibaSalvageCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Battlefield && ControlsArtifactAndEnchantment(pController))
		AddPlusCounter(pCard, 2);
	return false;
}

//____________________________________________________________________________
//
CReckonerShakedownCard::CReckonerShakedownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Reckoner Shakedown"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CReckonerShakedownCard::OnSelected))
{
	// Target opponent reveals their hand. You may choose a nonland card from it. If you do, that player discards that card. If you
	// don't, put two +1/+1 counters on a creature or Vehicle you control.
	AddPlayerSorcery(this, _T("2") BLACK_MANA_TEXT, &CReckonerShakedownCard::BeforeReveal)
		->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CReckonerShakedownCard::BeforeReveal(CAbilityAction* pAction)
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
		entry.strText.Format(_T("Discard %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't choose a card (put two +1/+1 counters on a creature or Vehicle you control)");
	entries.push_back(none);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pOpponent, 1);
	return false;
}

void CReckonerShakedownCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext2 == 2)
		{
			// The creature or Vehicle that gets the counters
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
				AddPlusCounter(pCard, 2);
			continue;
		}

		CCard* pCard = (CCard*)it->dwContext;
		if (pCard)
		{
			if (pCard->GetZoneId() == ZoneId::Hand)
				CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard).ApplyTo(pCard);
			continue;
		}

		std::vector<SelectionEntry> entries;
		CZone* pBattlefield = pSelectionPlayer->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pPermanent = pBattlefield->GetAt(i);
			if (!pPermanent->GetCardType().IsCreature() && !VehicleComparer()(pPermanent))
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pPermanent;
			entry.cpAssociatedCard = pPermanent;
			entry.strText.Format(_T("Put two +1/+1 counters on %s"), pPermanent->GetCardName(TRUE));
			entries.push_back(entry);
		}
		if (!entries.empty())
			m_Selection.AddSelectionRequest(entries, 1, 1, this, pSelectionPlayer, 0, 2);
	}
}

//____________________________________________________________________________
//
CSoulTransferCard::CSoulTransferCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Soul Transfer"), CardType::Sorcery, nID)
{
	// Choose one. If you control an artifact and an enchantment as you cast this spell, you may choose both instead.
	// - Exile target creature or planeswalker.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT,
				new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Exile target creature or planeswalker. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSoulTransferCard::BeforeExile));
		AddSpell(cpSpell.GetPointer());
	}

	// - Return target creature or planeswalker card from your graveyard to your hand.
	{
		CTargetSpell* pSpell = AddGraveyardSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT,
			new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)),
			&CSoulTransferCard::BeforeReturn);
		pSpell->SetAbilityText(_T("Return target creature or planeswalker card from your graveyard to your hand. Casts"));
		pSpell->SetMainSpell(FALSE);
	}

	// Both modes
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT,
				new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)), FALSE,
				new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)), FALSE,
				_T("")));
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->GetTargeting2()->SetSubjectZoneId(ZoneId::Graveyard);
		cpSpell->GetTargeting2()->SetIncludeControllerCardsOnly();
		cpSpell->SetAbilityText(_T("Both modes (you control an artifact and an enchantment). Casts"));
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSoulTransferCard::BeforeBoth));
		AddSpell(cpSpell.GetPointer());
		AddPlayableIf(this, cpSpell.GetPointer(), &CSoulTransferCard::CanChooseBoth);
	}
}

BOOL CSoulTransferCard::CanChooseBoth(BOOL bIncludeTricks)
{
	return GetController() && ControlsArtifactAndEnchantment(GetController());
}

bool CSoulTransferCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

bool CSoulTransferCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

bool CSoulTransferCard::BeforeBoth(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CCountedCardContainer exiled, returned;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(exiled);
	pDoubleAction->GetTargetGroup2().GetCardSubjects(returned);
	for (int i = 0; i < exiled.GetSize(); ++i)
		if (exiled.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(exiled.GetAt(i));
	for (int i = 0; i < returned.GetSize(); ++i)
		if (returned.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(returned.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CSpinningWheelKickCard::CSpinningWheelKickCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Spinning Wheel Kick"), CardType::Sorcery, nID)
{
	// {X}{X}{G}{G}: Target creature you control deals damage equal to its power to each of X target creatures and/or planeswalkers.
	// (one version of the spell for each X from 1 to 5)
	for (int nX = 1; nX <= 5; ++nX)
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, (LPCTSTR)MakeCost(2 * nX, GREEN_MANA_TEXT GREEN_MANA_TEXT),
				new AnyCreatureComparer, FALSE,
				new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)), FALSE,
				_T("")));
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->GetTargeting2()->SetSubjectCount(nX, nX);
		CString strText;
		strText.Format(_T("X = %d. Casts"), nX);
		cpSpell->SetAbilityText(strText);
		if (nX > 1)
			cpSpell->SetMainSpell(FALSE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpinningWheelKickCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CSpinningWheelKickCard::BeforeDamage(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CCountedCardContainer sources, targets;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(sources);
	pDoubleAction->GetTargetGroup2().GetCardSubjects(targets);
	if (sources.GetSize() == 0)
		return false;
	CCreatureCard* pSource = dynamic_cast<CCreatureCard*>(sources.GetAt(0));
	if (!pSource || pSource->GetZoneId() != ZoneId::Battlefield)
		return false;

	int nPower = GET_INTEGER(pSource->GetPower());
	if (nPower <= 0)
		return false;
	for (int i = 0; i < targets.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(pSource, targets.GetAt(i), nPower);
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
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
CAmbitiousAssaultCard::CAmbitiousAssaultCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ambitious Assault"), CardType::Instant, nID)
{
	// Creatures you control get +2/+0 until end of turn. If you control a modified creature, draw a card.
	AddInstant(this, _T("2") RED_MANA_TEXT, &CAmbitiousAssaultCard::BeforeResolution);
}

bool CAmbitiousAssaultCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	PumpCreatures(GetGame(), pController, +2, 0);
	if (CountModifiedCreatures(pController) > 0)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CAssassinsInkCard::CAssassinsInkCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Assassin's Ink"), CardType::Instant, nID)
{
	// This spell costs {1} less to cast if you control an artifact and {1} less to cast if you control an enchantment.
	// Destroy target creature or planeswalker. (one version of the spell for each reduction, as Ghalta)
	LPCTSTR costs[] = { _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, BLACK_MANA_TEXT BLACK_MANA_TEXT };
	for (int k = 0; k < 3; ++k)
	{
		CTargetSpell* pSpell = AddCreatureOrPlaneswalkerInstant(this, costs[k], &CAssassinsInkCard::BeforeDestroy);
		if (k > 0)
			pSpell->SetMainSpell(FALSE);
		m_Reductions.push_back(CCountReduction(this, &CountInkReduction, k, FALSE));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(pSpell, CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		pSpell->Add(cpTrait.GetPointer());
	}
}

bool CAssassinsInkCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CBoonofBoseijuCard::CBoonofBoseijuCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Boon of Boseiju"), CardType::Instant, nID)
{
	// Target creature gets +X/+X until end of turn, where X is the greatest mana value among permanents you control. Untap it.
	AddCreatureInstant(this, _T("1") GREEN_MANA_TEXT, Characteristic::Positive, &CBoonofBoseijuCard::BeforePump);
}

bool CBoonofBoseijuCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	int nX = 0;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if ((int)pBattlefield->GetAt(i)->GetConvertedManaCost() > nX)
			nX = (int)pBattlefield->GetAt(i)->GetConvertedManaCost();
	if (nX > 0)
		PumpCreature(pCard, nX, nX);
	CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CDebttotheKamiCard::CDebttotheKamiCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Debt to the Kami"), CardType::Instant, nID)
	, m_EnchantmentFilter(_T("an enchantment"), _T("enchantments"), new CardTypeComparer(CardType::_Enchantment, false))
{
	// Choose one - Target opponent exiles a creature they control; or target opponent exiles an enchantment they control.
	CTargetSpell* pSpell = AddPlayerInstant(this, _T("2") BLACK_MANA_TEXT, &CDebttotheKamiCard::BeforeCreature);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	pSpell->SetAbilityText(_T("Target opponent exiles a creature they control. Casts"));

	pSpell = AddPlayerInstant(this, _T("2") BLACK_MANA_TEXT, &CDebttotheKamiCard::BeforeEnchantment);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	pSpell->SetAbilityText(_T("Target opponent exiles an enchantment they control. Casts"));
}

bool CDebttotheKamiCard::BeforeCreature(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		ChooseAndMove(GetGame(), pOpponent, ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")), ZoneId::Exile, MoveType::Others);
	return false;
}

bool CDebttotheKamiCard::BeforeEnchantment(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		ChooseAndMove(GetGame(), pOpponent, ZoneId::Battlefield, 1, 1, &m_EnchantmentFilter, ZoneId::Exile, MoveType::Others);
	return false;
}

//____________________________________________________________________________
//
CDiscovertheImpossibleCard::CDiscovertheImpossibleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Discover the Impossible"), CardType::Instant, nID)
{
	// Look at the top five cards of your library. Exile one of them face down and put the rest on the bottom of your library in a
	// random order. You may cast the exiled card without paying its mana cost if it's an instant spell with mana value 2 or less.
	// If you don't, put that card into your hand.
	// Partial: the chosen card is put into your hand (it can't be cast without paying its mana cost).
	AddInstant(this, _T("2") BLUE_MANA_TEXT, &CDiscovertheImpossibleCard::BeforeLook);
}

bool CDiscovertheImpossibleCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 5, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CDisruptionProtocolCard::CDisruptionProtocolCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Disruption Protocol"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, tap an untapped artifact you control or pay {1}. Counter target spell.
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, BLUE_MANA_TEXT BLUE_MANA_TEXT, new TrueCardComparer));
		cpSpell->GetCost().AddTapCardCost(1, CCardFilter::GetFilter(_T("artifacts")));
		cpSpell->SetAbilityText(_T("Tap an untapped artifact you control. Casts"));
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, new TrueCardComparer));
		cpSpell->SetAbilityText(_T("Pay {1}. Casts"));
		cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CFlameDischargeCard::CFlameDischargeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Flame Discharge"), CardType::Instant, nID)
{
	// {X}{R}: Flame Discharge deals X damage to target creature or planeswalker. If you controlled a modified creature as you cast
	// this spell, it deals X plus 2 damage instead.
	// Partial: the modified creature is checked as the spell resolves.
	CTargetSpell* pSpell = AddCreatureOrPlaneswalkerInstant(this, RED_MANA_TEXT, &CFlameDischargeCard::BeforeDamage);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

bool CFlameDischargeCard::BeforeDamage(CAbilityAction* pAction)
{
	int nDamage = GetX(pAction);
	if (CountModifiedCreatures(pAction->GetController()) > 0)
		nDamage += 2;
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), nDamage);
	return false;
}

//____________________________________________________________________________
//
CKamisFlareCard::CKamisFlareCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Kami's Flare"), CardType::Instant, nID)
{
	// Kami's Flare deals 3 damage to target creature or planeswalker. Kami's Flare also deals 2 damage to that permanent's
	// controller if you control a modified creature.
	AddCreatureOrPlaneswalkerInstant(this, _T("1") RED_MANA_TEXT, &CKamisFlareCard::BeforeDamage);
}

bool CKamisFlareCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pPlayer = pCard->GetController();
	DealDamageToCreatureOrPlaneswalker(this, pCard, 3);
	if (pPlayer && CountModifiedCreatures(pAction->GetController()) > 0)
		CLifeModifier(Life(-2), this, PreventableType::Preventable,
			DamageType::SpellDamage | DamageType::NonCombatDamage).ApplyTo(pPlayer);
	return false;
}

//____________________________________________________________________________
//
CLethalExploitCard::CLethalExploitCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lethal Exploit"), CardType::Instant, nID)
{
	// Target creature gets -2/-2 until end of turn. It gets an additional -1/-1 until end of turn for each modified creature you
	// controlled as you cast this spell.
	// Partial: the modified creatures are counted as the spell resolves.
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &CLethalExploitCard::BeforeShrink);
}

bool CLethalExploitCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	int n = 2 + CountModifiedCreatures(pAction->GetController());
	PumpCreature(pCard, -n, -n);
	return false;
}

//____________________________________________________________________________
//
CLighttheWayCard::CLighttheWayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Light the Way"), CardType::Instant, nID)
{
	// Choose one - Put a +1/+1 counter on target creature or Vehicle. Untap it.
	CTargetSpell* pSpell = AddTargetInstant(this, WHITE_MANA_TEXT, new OrCardComparer(new AnyCreatureComparer, new VehicleComparer),
		Characteristic::Positive, &CLighttheWayCard::BeforeCounter);
	pSpell->SetAbilityText(_T("Put a +1/+1 counter on target creature or Vehicle. Untap it. Casts"));

	// - Return target permanent you control to its owner's hand.
	pSpell = AddTargetInstant(this, WHITE_MANA_TEXT, new TrueCardComparer, Characteristic::Positive, &CLighttheWayCard::BeforeReturn);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	pSpell->SetAbilityText(_T("Return target permanent you control to its owner's hand. Casts"));
}

bool CLighttheWayCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		AddPlusCounter(pCard);
		CCardOrientationModifier(FALSE).ApplyTo(pCard);
	}
	return false;
}

bool CLighttheWayCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CMarchofBurgeoningLifeCard::CMarchofBurgeoningLifeCard(CGame* pGame, UINT nID)
	: CNeoMarchBase(pGame, _T("March of Burgeoning Life"), nID, CardType::Green)
{
	// {X}{G}: Choose target creature with mana value less than X. Search your library for a creature card with the same name as
	// that creature, put it onto the battlefield tapped, then shuffle.
	// Partial: the mana value is checked as the spell resolves.
	for (int n = 0; n < 4; ++n)
		SetMarchSpell(AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CMarchofBurgeoningLifeCard::BeforeSearch), n);
}

bool CMarchofBurgeoningLifeCard::BeforeSearch(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || (int)pCard->GetConvertedManaCost() >= GetMarchX(pAction))
		return false;

	CCardFilter filter(_T("a creature card with that name"), _T("creature cards with that name"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new CardNameComparer(pCard->GetPrintedCardName())));
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &filter, TRUE);
	return false;
}

//____________________________________________________________________________
//
CMarchofOtherworldlyLightCard::CMarchofOtherworldlyLightCard(CGame* pGame, UINT nID)
	: CNeoMarchBase(pGame, _T("March of Otherworldly Light"), nID, CardType::White)
{
	// {X}{W}: Exile target artifact, creature, or enchantment with mana value X or less.
	// Partial: the mana value is checked as the spell resolves.
	for (int n = 0; n < 4; ++n)
		SetMarchSpell(AddTargetInstant(this, WHITE_MANA_TEXT,
			new CardTypeComparer(CardType::Artifact | CardType::Creature | CardType::_Enchantment, false),
			Characteristic::Negative, &CMarchofOtherworldlyLightCard::BeforeExile), n);
}

bool CMarchofOtherworldlyLightCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && (int)pCard->GetConvertedManaCost() <= GetMarchX(pAction))
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CMarchofSwirlingMistCard::CMarchofSwirlingMistCard(CGame* pGame, UINT nID)
	: CNeoMarchBase(pGame, _T("March of Swirling Mist"), nID, CardType::Blue)
{
	// {X}{U}: Up to X target creatures phase out. (in PhasingCardNameComparer)
	// Partial: up to six creatures are targeted and only the first X of them phase out.
	for (int n = 0; n < 4; ++n)
	{
		CTargetSpell* pSpell = AddCreatureInstant(this, BLUE_MANA_TEXT, Characteristic::Positive, &CMarchofSwirlingMistCard::BeforePhaseOut);
		pSpell->GetTargeting()->SetSubjectCount(0, 6);
		SetMarchSpell(pSpell, n);
	}
}

bool CMarchofSwirlingMistCard::BeforePhaseOut(CAbilityAction* pAction)
{
	int nX = GetMarchX(pAction);
	CCountedCardContainer creatures;
	GetCardTargets(pAction, creatures);
	for (int i = 0; i < creatures.GetSize() && i < nX; ++i)
		PhaseOut(creatures.GetAt(i), TRUE);
	return false;
}

//____________________________________________________________________________
//
CMarchofWretchedSorrowCard::CMarchofWretchedSorrowCard(CGame* pGame, UINT nID)
	: CNeoMarchBase(pGame, _T("March of Wretched Sorrow"), nID, CardType::Black)
{
	// {X}{B}: March of Wretched Sorrow deals X damage to target creature or planeswalker and you gain X life.
	for (int n = 0; n < 4; ++n)
		SetMarchSpell(AddCreatureOrPlaneswalkerInstant(this, BLACK_MANA_TEXT, &CMarchofWretchedSorrowCard::BeforeDamage), n);
}

bool CMarchofWretchedSorrowCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = GetMarchX(pAction);
	if (nX <= 0)
		return false;
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), nX);
	GainLife(this, pAction->GetController(), nX);
	return false;
}

//____________________________________________________________________________
//
CMastersRebukeCard::CMastersRebukeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Master's Rebuke"), CardType::Instant, nID)
{
	// Target creature you control deals damage equal to its power to target creature or planeswalker you don't control.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, _T("1") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)), FALSE,
			_T("")));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMastersRebukeCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CMastersRebukeCard::BeforeDamage(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CCountedCardContainer sources, targets;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(sources);
	pDoubleAction->GetTargetGroup2().GetCardSubjects(targets);
	if (sources.GetSize() == 0 || targets.GetSize() == 0)
		return false;
	CCreatureCard* pSource = dynamic_cast<CCreatureCard*>(sources.GetAt(0));
	if (!pSource || pSource->GetZoneId() != ZoneId::Battlefield)
		return false;
	int nPower = GET_INTEGER(pSource->GetPower());
	if (nPower > 0)
		DealDamageToCreatureOrPlaneswalker(pSource, targets.GetAt(0), nPower);
	return false;
}

//____________________________________________________________________________
//
CPlanarIncisionCard::CPlanarIncisionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Planar Incision"), CardType::Instant, nID)
{
	// Exile target artifact or creature, then return it to the battlefield under its owner's control with a +1/+1 counter on it.
	AddTargetInstant(this, _T("1") BLUE_MANA_TEXT,
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)),
		Characteristic::Positive, &CPlanarIncisionCard::BeforeFlicker);
}

bool CPlanarIncisionCard::BeforeFlicker(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Exile || pCard->GetCardType().IsToken())
		return false;
	CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard);
	return false;
}

//____________________________________________________________________________
//
CRealityHeistCard::CRealityHeistCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Reality Heist"), CardType::Instant, nID)
	, m_ArtifactCardFilter(_T("an artifact card"), _T("artifact cards"), new CardTypeComparer(CardType::Artifact, false))
{
	// Affinity for artifacts. Look at the top seven cards of your library. You may reveal up to two artifact cards from among them
	// and put them into your hand. Put the rest on the bottom of your library in a random order.
	// (one version of the spell for each reduction, as the affinity of Throne of Eldraine)
	// Partial: you choose the order of the rest.
	for (int k = 0; k <= 5; ++k)
	{
		CGenericSpell* pSpell = AddInstant(this, (LPCTSTR)MakeCost(5 - k, BLUE_MANA_TEXT BLUE_MANA_TEXT), &CRealityHeistCard::BeforeLook);
		if (k > 0)
			pSpell->SetMainSpell(FALSE);
		m_Reductions.push_back(CCountReduction(this, &CountYourArtifacts, k, k == 5));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(pSpell, CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		pSpell->Add(cpTrait.GetPointer());
	}
}

bool CRealityHeistCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 7, 0, 2, &m_ArtifactCardFilter);
	return true;
}

//____________________________________________________________________________
//
CReckonersBargainCard::CReckonersBargainCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Reckoner's Bargain"), CardType::Instant, nID)
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)))
{
	// As an additional cost to cast this spell, sacrifice an artifact or creature.
	// You gain life equal to the sacrificed permanent's mana value. Draw two cards.
	CGenericSpell* pSpell = AddInstant(this, _T("1") BLACK_MANA_TEXT, &CReckonersBargainCard::BeforeDraw);
	pSpell->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
}

bool CReckonersBargainCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	if (pSacrificed && pSacrificed->GetSize() > 0)
	{
		int nLife = (int)pSacrificed->GetAt(0)->GetConvertedManaCost();
		if (nLife > 0)
			GainLife(this, pController, nLife);
	}
	DrawCards(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CRegentsAuthorityCard::CRegentsAuthorityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Regent's Authority"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 until end of turn. If it's an enchantment creature or legendary creature, instead put a +1/+1
	// counter on it and it gets +1/+1 until end of turn.
	AddCreatureInstant(this, WHITE_MANA_TEXT, Characteristic::Positive, &CRegentsAuthorityCard::BeforePump);
}

bool CRegentsAuthorityCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	if (pCard->GetCardType().IsEnchantment() || pCard->GetCardType().IsLegendary())
	{
		AddPlusCounter(pCard);
		PumpCreature(pCard, +1, +1);
	}
	else
		PumpCreature(pCard, +2, +2);
	return false;
}

//____________________________________________________________________________
//
CRepeltheVileCard::CRepeltheVileCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Repel the Vile"), CardType::Instant, nID)
{
	// Choose one - Exile target creature with power 4 or greater; or exile target enchantment.
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("3") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::greater_equal<int> >(4)),
		ZoneId::Exile, MoveType::Others);
	pSpell->SetAbilityText(_T("Exile target creature with power 4 or greater. Casts"));

	pSpell = AddMoveInstant(this, _T("3") WHITE_MANA_TEXT, new CardTypeComparer(CardType::_Enchantment, false),
		ZoneId::Exile, MoveType::Others);
	pSpell->SetAbilityText(_T("Exile target enchantment. Casts"));
}

//____________________________________________________________________________
//
CReturntoActionCard::CReturntoActionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Return to Action"), CardType::Instant, nID)
	, m_pTarget(NULL)
	, m_nTurn(-1)
{
	// Until end of turn, target creature gets +1/+0 and gains lifelink and "When this creature dies, return it to the battlefield
	// tapped under its owner's control." (as Abnormal Endurance)
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Positive, &CReturntoActionCard::BeforePump);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CReturntoActionCard::SetTriggerContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReturntoActionCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CReturntoActionCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	PumpCreature(pCard, +1, +0);
	CCardKeywordModifier(CardKeyword::Lifelink, TRUE, TRUE).ApplyTo(pCard);
	m_pTarget = pCard;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CReturntoActionCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pTarget && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CReturntoActionCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = m_pTarget;
	m_pTarget = NULL;
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others);
		pModifier.SetTapped(TRUE);
		pModifier.ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CSeasonofRenewalCard::CSeasonofRenewalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Season of Renewal"), CardType::Instant, nID)
{
	// Choose one or both - Return target creature card from your graveyard to your hand; return target enchantment card from your
	// graveyard to your hand.
	CTargetSpell* pSpell = AddGraveyardInstant(this, _T("2") GREEN_MANA_TEXT, new CardTypeComparer(CardType::Creature, false),
		&CSeasonofRenewalCard::BeforeReturn);
	pSpell->SetAbilityText(_T("Return target creature card from your graveyard to your hand. Casts"));

	pSpell = AddGraveyardInstant(this, _T("2") GREEN_MANA_TEXT, new CardTypeComparer(CardType::_Enchantment, false),
		&CSeasonofRenewalCard::BeforeReturn);
	pSpell->SetAbilityText(_T("Return target enchantment card from your graveyard to your hand. Casts"));

	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, _T("2") GREEN_MANA_TEXT,
			new CardTypeComparer(CardType::Creature, false), FALSE,
			new CardTypeComparer(CardType::_Enchantment, false), FALSE,
			_T("")));
	cpSpell->GetTargeting1()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting2()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetAbilityText(_T("Both modes. Casts"));
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSeasonofRenewalCard::BeforeReturnBoth));
	AddSpell(cpSpell.GetPointer());
}

bool CSeasonofRenewalCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

bool CSeasonofRenewalCard::BeforeReturnBoth(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CCountedCardContainer cards;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(cards);
	pDoubleAction->GetTargetGroup2().GetCardSubjects(cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CSeismicWaveCard::CSeismicWaveCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Seismic Wave"), CardType::Instant, nID)
{
	// Seismic Wave deals 2 damage to any target and 1 damage to each nonartifact creature target opponent controls.
	// Partial: the opponent isn't targeted (it's the first opponent).
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") RED_MANA_TEXT,
			new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSeismicWaveCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CSeismicWaveCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);

	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pAction->GetController());
	if (!pOpponent)
		return false;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pOpponent, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (!creatures.GetAt(i)->GetCardType().IsArtifact() && creatures.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreature(this, creatures.GetAt(i), 1);
	return false;
}

//____________________________________________________________________________
//
CStoryweaveCard::CStoryweaveCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Storyweave"), CardType::Instant, nID)
	, m_nTurn(-1)
{
	// Choose one - Put two +1/+1 counters on target creature you control.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("2") GREEN_MANA_TEXT, Characteristic::Positive, &CStoryweaveCard::BeforeCounters);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	pSpell->SetAbilityText(_T("Put two +1/+1 counters on target creature you control. Casts"));

	// - Put two lore counters on target Saga you control. The next time one or more enchantment creatures you control enter this
	// turn, each enters with two additional +1/+1 counters on it.
	// Partial: the counters go on the first enchantment creature that enters this turn (put without the stack, by a trigger of
	// this card in the graveyard).
	pSpell = AddTargetInstant(this, _T("2") GREEN_MANA_TEXT, new SagaComparer, Characteristic::Positive, &CStoryweaveCard::BeforeLore);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	pSpell->SetAbilityText(_T("Put two lore counters on target Saga you control. Casts"));

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Enchantment, false)));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStoryweaveCard::SetEnterContext));
	AddAbility(cpAbility.GetPointer());
}

bool CStoryweaveCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 2);
	return false;
}

bool CStoryweaveCard::BeforeLore(CAbilityAction* pAction)
{
	m_nTurn = GetGame()->GetGameTurnNumber();
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && CSagaSupport::Find(pCard))
		CSagaSupport::Find(pCard)->AddLoreCounters(2);
	return false;
}

bool CStoryweaveCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (m_nTurn == GetGame()->GetGameTurnNumber() && pCard)
	{
		m_nTurn = -1;
		AddPlusCounter(pCard, 2);
	}
	return false;
}

//____________________________________________________________________________
//
CSuitUpCard::CSuitUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Suit Up"), CardType::Instant, nID)
{
	// Until end of turn, target creature or Vehicle becomes an artifact creature with base power and toughness 4/5. Draw a card.
	// Partial: a creature that isn't an artifact doesn't become one; a Vehicle becomes a creature as if it were crewed.
	AddTargetInstant(this, _T("2") BLUE_MANA_TEXT, new OrCardComparer(new AnyCreatureComparer, new VehicleComparer),
		Characteristic::Positive, &CSuitUpCard::BeforeAnimate);
}

bool CSuitUpCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		if (!pCard->GetCardType().IsCreature() && CCrewSupport::Find(pCard))
			CCrewSupport::Find(pCard)->Animate(pAction->GetController());
		SetBasePowerToughness(pCard->GetIsAlsoA() ? pCard->GetIsAlsoA() : pCard, 4, 5, TRUE);
	}
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CTamiyosSafekeepingCard::CTamiyosSafekeepingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tamiyo's Safekeeping"), CardType::Instant, nID)
{
	// Target permanent you control gains hexproof and indestructible until end of turn. You gain 2 life.
	AddTargetInstant(this, GREEN_MANA_TEXT, new TrueCardComparer, Characteristic::Positive, &CTamiyosSafekeepingCard::BeforeProtect)
		->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CTamiyosSafekeepingCard::BeforeProtect(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardKeywordModifier(CardKeyword::Hexproof, TRUE, TRUE).ApplyTo(pCard);
		CCardKeywordModifier(CardKeyword::Indestructible, TRUE, TRUE).ApplyTo(pCard);
	}
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CVoltageSurgeCard::CVoltageSurgeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Voltage Surge"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, you may sacrifice an artifact.
	// Voltage Surge deals 2 damage to target creature or planeswalker. If this spell's additional cost was paid, Voltage Surge
	// deals 4 damage instead.
	AddCreatureOrPlaneswalkerInstant(this, RED_MANA_TEXT, &CVoltageSurgeCard::BeforeDamage2);

	CTargetSpell* pSpell = AddCreatureOrPlaneswalkerInstant(this, RED_MANA_TEXT, &CVoltageSurgeCard::BeforeDamage4);
	pSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("artifacts")));
	pSpell->SetAbilityText(_T("Sacrifice an artifact (4 damage). Casts"));
	pSpell->SetMainSpell(FALSE);
}

bool CVoltageSurgeCard::BeforeDamage2(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 2);
	return false;
}

bool CVoltageSurgeCard::BeforeDamage4(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 4);
	return false;
}

//____________________________________________________________________________
//
CWanderersInterventionCard::CWanderersInterventionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wanderer's Intervention"), CardType::Instant, nID)
{
	// Wanderer's Intervention deals 4 damage to target attacking or blocking creature.
	AddDamageInstant(this, _T("1") WHITE_MANA_TEXT, 4, new AttackingBlockingCreatureComparer, FALSE);
}

//____________________________________________________________________________
//
CWhenWeWereYoungCard::CWhenWeWereYoungCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("When We Were Young"), CardType::Instant, nID)
{
	// Up to two target creatures each get +2/+2 until end of turn. If you control an artifact and an enchantment, those creatures
	// also gain lifelink until end of turn.
	AddCreatureInstant(this, _T("3") WHITE_MANA_TEXT, Characteristic::Positive, &CWhenWeWereYoungCard::BeforePump)
		->GetTargeting()->SetSubjectCount(0, 2);
}

bool CWhenWeWereYoungCard::BeforePump(CAbilityAction* pAction)
{
	BOOL bLifelink = CountInkReduction(this) == 2;
	CCountedCardContainer creatures;
	GetCardTargets(pAction, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		PumpCreature(pCard, +2, +2);
		if (bLifelink)
			CCardKeywordModifier(CardKeyword::Lifelink, TRUE, TRUE).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CYouAreAlreadyDeadCard::CYouAreAlreadyDeadCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("You Are Already Dead"), CardType::Instant, nID)
{
	// Destroy target creature that was dealt damage this turn. Draw a card.
	AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Negative, &CYouAreAlreadyDeadCard::BeforeDestroy)
		->GetTargeting()->GetSubjectCardFilter().AddComparer(new DamagedThisTurnComparer);
}

bool CYouAreAlreadyDeadCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
CAotheDawnSkyCard::CAotheDawnSkyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ao, the Dawn Sky"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dragon, Spirit), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(5), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAotheDawnSkyCard::OnSelected))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When Ao dies, choose one - Look at the top seven cards of your library. Put any number of nonland permanent cards with total
	// mana value 4 or less from among them onto the battlefield. Put the rest on the bottom of your library in a random order;
	// or put two +1/+1 counters on each permanent you control that's a creature or Vehicle.
	// Partial: the mode is chosen as the ability resolves, and you choose the order of the rest.
	AddDiesTrigger(this, &CAotheDawnSkyCard::BeforeDies);
}

bool CAotheDawnSkyCard::BeforeDies(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("Look at the top seven cards and put nonland permanent cards with total mana value 4 or less onto the battlefield");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Put two +1/+1 counters on each creature or Vehicle you control");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), 0, 1);
	return true;
}

void CAotheDawnSkyCard::RequestPick(CPlayer* pPlayer, int nBudget)
{
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < m_Looked.GetSize(); ++i)
	{
		CCard* pCard = m_Looked.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Library || pCard->GetCardType().IsLand() ||
			!(pCard->GetCardType() & CardType::_Permanent).Any() || (int)pCard->GetConvertedManaCost() > nBudget)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		FinishPick(pPlayer);
		return;
	}
	SelectionEntry done;
	done.dwContext = 0;
	done.strText = _T("Put no more cards onto the battlefield");
	entries.push_back(done);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pPlayer, (DWORD)nBudget, 2);
}

void CAotheDawnSkyCard::FinishPick(CPlayer* pPlayer)
{
	CCountedCardContainer rest;
	for (int i = 0; i < m_Looked.GetSize(); ++i)
		if (m_Looked.GetAt(i)->GetZoneId() == ZoneId::Library)
			rest.AddCard(m_Looked.GetAt(i), CardPlacement::Top);
	if (rest.GetSize() > 0)
		pPlayer->GetZoneById(ZoneId::Library)->ReorderCards(rest, CardPlacement::Bottom);
	while (m_Looked.GetSize() > 0)
		m_Looked.RemoveCard(m_Looked.GetAt(0));
}

void CAotheDawnSkyCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext2 == 1)
		{
			if (it->dwContext == 1)
			{
				// The top seven cards
				while (m_Looked.GetSize() > 0)
					m_Looked.RemoveCard(m_Looked.GetAt(0));
				CZone* pLibrary = pSelectionPlayer->GetZoneById(ZoneId::Library);
				for (int i = 0; i < 7 && i < pLibrary->GetSize(); ++i)
					m_Looked.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);
				RequestPick(pSelectionPlayer, 4);
			}
			else
			{
				CZone* pBattlefield = pSelectionPlayer->GetZoneById(ZoneId::Battlefield);
				CCountedCardContainer permanents;
				for (int i = 0; i < pBattlefield->GetSize(); ++i)
					if (pBattlefield->GetAt(i)->GetCardType().IsCreature() || VehicleComparer()(pBattlefield->GetAt(i)))
						permanents.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
				for (int i = 0; i < permanents.GetSize(); ++i)
					AddPlusCounter(permanents.GetAt(i), 2);
			}
			return;
		}

		// A card put onto the battlefield (or none: the rest go to the bottom)
		CCard* pCard = (CCard*)it->dwContext;
		if (!pCard)
		{
			FinishPick(pSelectionPlayer);
			return;
		}
		int nBudget = (int)dwContext1 - (int)pCard->GetConvertedManaCost();
		if (pCard->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		RequestPick(pSelectionPlayer, nBudget);
		return;
	}
}

//____________________________________________________________________________
//
CBladeBlizzardKitsuneCard::CBladeBlizzardKitsuneCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blade-Blizzard Kitsune"), CardType::Creature, CREATURE_TYPE2(Fox, Ninja), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Ninjutsu {3}{W} (as Betrayers of Kamigawa)
	counted_ptr<CNinjutsuSelfMoveCardAbility> cpAbility(
		::CreateObject<CNinjutsuSelfMoveCardAbility>(this, _T("3") WHITE_MANA_TEXT, ZoneId::Battlefield, TRUE, MoveType::Others));
	AddAbility(cpAbility.GetPointer());

	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);
}

//____________________________________________________________________________
//
CCloudsteelKirinCard::CCloudsteelKirinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cloudsteel Kirin"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE(Kirin), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
	, m_Reconfigure(this)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Equipped creature has flying and "You can't lose the game and your opponents can't win the game." Reconfigure {5}
	// Partial: the equipped creature only gets flying.
	CEquipAbility* pEquip = m_Reconfigure.AddReconfigureAbilities(_T("5"));
	AddEquipBonus(pEquip, this, 0, 0, CreatureKeyword::Flying);
}

//____________________________________________________________________________
//
CEiganjoExemplarCard::CEiganjoExemplarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Eiganjo Exemplar"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Human, Samurai), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
	, m_Alone(this)
{
	// Whenever a Samurai or Warrior you control attacks alone, it gets +1/+1 until end of turn.
	m_Alone.AddTrigger(CAbility::ResolutionStartedCallback(this, &CEiganjoExemplarCard::BeforePump), FALSE);
}

bool CEiganjoExemplarCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCreature = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCreature, +1, +1);
	return true;
}

//____________________________________________________________________________
//
CGoldenTailDiscipleCard::CGoldenTailDiscipleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Golden-Tail Disciple"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Fox, Monk), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CGoShintaiofSharedPurposeCard::CGoShintaiofSharedPurposeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Go-Shintai of Shared Purpose"),
		CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary | CardType::Shrine,
		CreatureType(SingleCreatureType::Null), nID,
		_T("3") WHITE_MANA_TEXT, Power(1), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// At the beginning of your end step, you may pay {1}. If you do, create a 1/1 colorless Spirit creature token for each Shrine
	// you control.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoShintaiofSharedPurposeCard::BeforeSpirits));
	AddAbility(cpAbility.GetPointer());
}

bool CGoShintaiofSharedPurposeCard::BeforeSpirits(CAbilityAction* pAction)
{
	int nCount = CountShrines(pAction->GetController());
	if (nCount > 0)
		CreateTokens(GetGame(), pAction->GetController(), SPIRIT_V_TOKEN_NAME, SPIRIT_V_TOKEN_ID, nCount);
	return true;
}

//____________________________________________________________________________
//
CHotshotMechanicCard::CHotshotMechanicCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hotshot Mechanic"), CardType::_ArtifactCreature, CREATURE_TYPE2(Fox, Pilot), nID,
		WHITE_MANA_TEXT, Power(2), Life(1))
{
	// This creature crews Vehicles as though its power were 2 greater.
	// Not implemented: the crew cost only counts the power.
}

//____________________________________________________________________________
//
CImperialSubduerCard::CImperialSubduerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Imperial Subduer"), CardType::Creature, CREATURE_TYPE2(Human, Samurai), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
	, m_Alone(this)
{
	// Whenever a Samurai or Warrior you control attacks alone, tap target creature you don't control.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
								 CWhenAttackedBlocked::PlayerEventCallback,
								 &CWhenAttackedBlocked::SetAttackingAloneEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(&m_Alone, &CSamuraiAloneSupport::SetAloneContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CImperialSubduerCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CImperialSubduerCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CKitsuneAceCard::CKitsuneAceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kitsune Ace"), CardType::Creature, CREATURE_TYPE2(Fox, Pilot), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKitsuneAceCard::OnSelected))
{
	// Whenever a Vehicle you control attacks, choose one - That Vehicle gains first strike until end of turn; or untap this
	// creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKitsuneAceCard::SetVehicleContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKitsuneAceCard::BeforeChoose));
	AddAbility(cpAbility.GetPointer());
}

bool CKitsuneAceCard::SetVehicleContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	if (!pCreature || !VehicleComparer()(pCreature))
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CKitsuneAceCard::BeforeChoose(CAbilityAction* pAction)
{
	CCard* pVehicle = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("That Vehicle gains first strike until end of turn");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Untap Kitsune Ace");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pVehicle);
	return true;
}

void CKitsuneAceCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pVehicle = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
		{
			if (pVehicle && pVehicle->GetZoneId() == ZoneId::Battlefield)
				PumpCreature(pVehicle, 0, 0, CreatureKeyword::FirstStrike);
		}
		else if (GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(FALSE).ApplyTo(this);
	}
}

//____________________________________________________________________________
//
CKyodaiSoulofKamigawaCard::CKyodaiSoulofKamigawaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kyodai, Soul of Kamigawa"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dragon, Spirit), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
	, m_pProtected(NULL)
{
	// Flash. Flying
	GetCardKeyword()->AddFlash(FALSE);
	GetCreatureKeyword()->AddFlying(FALSE);

	// When Kyodai enters, another target permanent gains indestructible for as long as you control Kyodai. (given as the trigger
	// resolves and removed as Kyodai leaves the battlefield, as Time of Ice)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CKyodaiSoulofKamigawaCard::BeforeProtect, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	AddLeaveTrigger(this, &CKyodaiSoulofKamigawaCard::BeforeRemove);

	// {W}{U}{B}{R}{G}: Kyodai gets +5/+5 until end of turn.
	AddPumpAbility(this, WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT,
		_T("{W}{U}{B}{R}{G}: Kyodai gets +5/+5 until end of turn. Activates"), &CKyodaiSoulofKamigawaCard::BeforePump);
}

bool CKyodaiSoulofKamigawaCard::BeforeProtect(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield || m_pProtected)
		return false;
	CCardKeywordModifier(CardKeyword::Indestructible, TRUE, FALSE).ApplyTo(pCard);
	m_pProtected = pCard;
	return false;
}

bool CKyodaiSoulofKamigawaCard::BeforeRemove(CAbilityAction* pAction)
{
	if (m_pProtected && m_pProtected->GetZoneId() == ZoneId::Battlefield)
		CCardKeywordModifier(CardKeyword::Indestructible, TRUE, FALSE).RemoveFrom(m_pProtected);
	m_pProtected = NULL;
	return true;
}

bool CKyodaiSoulofKamigawaCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +5, +5);
	return true;
}

//____________________________________________________________________________
//
CLionSashCard::CLionSashCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lion Sash"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE2(Cat, Samurai), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
	, m_Reconfigure(this)
{
	// {W}: Exile target card from a graveyard. If it was a permanent card, put a +1/+1 counter on this permanent.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, WHITE_MANA_TEXT, new TrueCardComparer, FALSE));
		cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(_T("{W}: Exile target card from a graveyard. If it was a permanent card, put a +1/+1 counter on this permanent. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLionSashCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// Equipped creature gets +1/+1 for each +1/+1 counter on this Equipment. (one +1/+1 bonus for each count from 1 to 20, as
	// Toxrill) Reconfigure {2}
	m_Reconfigure.AddReconfigureAbilities(_T("2"));
	for (int n = 1; n <= 20; ++n)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new LionSashBonusComparer(this, n), Power(+1), Life(+1)));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CLionSashCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	BOOL bPermanent = (pCard->GetCardType() & CardType::_Permanent).Any();
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	if (bPermanent && pCard->GetZoneId() == ZoneId::Exile && GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this);
	return false;
}

//____________________________________________________________________________
//
CMothriderPatrolCard::CMothriderPatrolCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mothrider Patrol"), CardType::Creature, CREATURE_TYPE2(Fox, Warrior), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// {3}{W}, {T}: Tap target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3") WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("{3}{W}, {T}: Tap target creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMothriderPatrolCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CMothriderPatrolCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CNorikaYamazakithePoetCard::CNorikaYamazakithePoetCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Norika Yamazaki, the Poet"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Samurai), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever a Samurai or Warrior you control attacks alone, you may cast target enchantment card from your graveyard this turn.
	// Not implemented: casting other cards from the graveyard.
}

//____________________________________________________________________________
//
CSelflessSamuraiCard::CSelflessSamuraiCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Selfless Samurai"), CardType::Creature, CREATURE_TYPE2(Fox, Samurai), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Alone(this)
{
	// Whenever a Samurai or Warrior you control attacks alone, it gains lifelink until end of turn.
	m_Alone.AddTrigger(CAbility::ResolutionStartedCallback(this, &CSelflessSamuraiCard::BeforeLifelink), FALSE);

	// Sacrifice this creature: Another target creature you control gains indestructible until end of turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))), FALSE));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityText(_T("Sacrifice this creature: Another target creature you control gains indestructible until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSelflessSamuraiCard::BeforeIndestructible));
	AddAbility(cpAbility.GetPointer());
}

bool CSelflessSamuraiCard::BeforeLifelink(CAbilityAction* pAction)
{
	CCard* pCreature = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CCardKeywordModifier(CardKeyword::Lifelink, TRUE, TRUE).ApplyTo(pCreature);
	return true;
}

bool CSelflessSamuraiCard::BeforeIndestructible(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardKeywordModifier(CardKeyword::Indestructible, TRUE, TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSevenTailMentorCard::CSevenTailMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Seven-Tail Mentor"), CardType::Creature, CREATURE_TYPE2(Fox, Samurai), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// When this creature enters or dies, put a +1/+1 counter on target creature or Vehicle you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSevenTailMentorCard::BeforeCounter, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new VehicleComparer));
	pTargeting->SetIncludeControllerCardsOnly();

	pTargeting = AddDiesTargetTrigger(this, &CSevenTailMentorCard::BeforeCounter, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new VehicleComparer));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CSevenTailMentorCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard);
	return false;
}

//____________________________________________________________________________
//
CSkyBlessedSamuraiCard::CSkyBlessedSamuraiCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sky-Blessed Samurai"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Human, Samurai), nID,
		_T("6") WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Affinity for enchantments (as the affinity of Throne of Eldraine)
	AddCountReductionSpells(this, m_Reductions, 6, WHITE_MANA_TEXT, 1, &CountYourEnchantments);

	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CSpiritedCompanionCard::CSpiritedCompanionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spirited Companion"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Dog), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, draw a card.
	AddEnterTrigger(this, &CSpiritedCompanionCard::BeforeDraw);
}

bool CSpiritedCompanionCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSunbladeSamuraiCard::CSunbladeSamuraiCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sunblade Samurai"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Human, Samurai), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(4))
	, m_PlainsFilter(_T("a basic Plains card"), _T("basic Plains cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Plains, false)))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Channel - {2}, Discard this card: Search your library for a basic Plains card, reveal it, put it into your hand, then shuffle.
	// You gain 2 life.
	AddChannelAbility(this, _T("2"),
		_T("Channel - {2}, Discard this card: Search your library for a basic Plains card, put it into your hand. You gain 2 life. Activates"),
		&CSunbladeSamuraiCard::BeforeSearch);
}

bool CSunbladeSamuraiCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_PlainsFilter);
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
#define SPIRIT_Y_TOKEN_NAME			_T("Spirit (Y)")
#define SPIRIT_Y_TOKEN_ID			55239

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

//____________________________________________________________________________
//
CBambooGroveArcherCard::CBambooGroveArcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bamboo Grove Archer"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Snake, Archer), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Defender, reach
	GetCreatureKeyword()->AddDefender(FALSE);
	GetCreatureKeyword()->AddReach(FALSE);

	// Channel - {4}{G}, Discard this card: Destroy target creature with flying.
	AddTargetChannelAbility(this, _T("4") GREEN_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false)), Characteristic::Negative,
		_T("Channel - {4}{G}, Discard this card: Destroy target creature with flying. Activates"), &CBambooGroveArcherCard::BeforeDestroy);
}

bool CBambooGroveArcherCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CBearerofMemoryCard::CBearerofMemoryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bearer of Memory"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Human, Monk), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
{
	// {5}{G}: Put a +1/+1 counter on target enchantment creature. It gains trample until end of turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("5") GREEN_MANA_TEXT,
			new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Enchantment, false)), FALSE));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityText(_T("{5}{G}: Put a +1/+1 counter on target enchantment creature. It gains trample until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBearerofMemoryCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CBearerofMemoryCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		AddPlusCounter(pCard);
		PumpCreature(pCard, 0, 0, CreatureKeyword::Trample);
	}
	return false;
}

//____________________________________________________________________________
//
CBlossomPrancerCard::CBlossomPrancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blossom Prancer"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
	, m_Filter(_T("a creature or enchantment card"), _T("creature or enchantment cards"),
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, look at the top five cards of your library. You may reveal a creature or enchantment card from
	// among them and put it into your hand. Put the rest on the bottom of your library in a random order. If you didn't put a
	// card into your hand this way, you gain 4 life.
	// Partial: you choose the order of the rest.
	AddEnterTrigger(this, &CBlossomPrancerCard::BeforeLook);
}

bool CBlossomPrancerCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nBefore = pController->GetZoneById(ZoneId::Hand)->GetSize();
	LookTopToHandRestBottom(GetGame(), pController, 5, 0, 1, &m_Filter);
	if (pController->GetZoneById(ZoneId::Hand)->GetSize() <= nBefore)
		GainLife(this, pController, 4);
	return true;
}

//____________________________________________________________________________
//
CCoilingStalkerCard::CCoilingStalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Coiling Stalker"), CardType::Creature, CREATURE_TYPE2(Snake, Ninja), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(1))
{
	// Ninjutsu {1}{G}
	AddNinjutsu(this, _T("1") GREEN_MANA_TEXT);

	// Whenever this creature deals combat damage to a player, put a +1/+1 counter on target creature you control that doesn't have
	// a +1/+1 counter on it.
	CTargeting* pTargeting = AddCombatDamagePlayerTargetTrigger(this, &CCoilingStalkerCard::BeforeCounter, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->GetSubjectCardFilter().AddComparer(
		new NegateCardComparer(new CardCounterComparer<std::greater_equal<int> >(_T("+1/+1"), 1)));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CCoilingStalkerCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard);
	return false;
}

//____________________________________________________________________________
//
CFangofShigekiCard::CFangofShigekiCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fang of Shigeki"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Snake, Ninja), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);
}

//____________________________________________________________________________
//
CGenerousVisitorCard::CGenerousVisitorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Generous Visitor"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Whenever you cast an enchantment spell, put a +1/+1 counter on target creature.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGenerousVisitorCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CGenerousVisitorCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard);
	return false;
}

//____________________________________________________________________________
//
CGeothermalKamiCard::CGeothermalKamiCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Geothermal Kami"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(3))
	, m_EnchantmentFilter(_T("an enchantment"), _T("enchantments"), new CardTypeComparer(CardType::_Enchantment, false))
{
	// When this creature enters, you may return an enchantment you control to its owner's hand. If you do, you gain 3 life.
	AddEnterTrigger(this, &CGeothermalKamiCard::BeforeReturn, true);
}

bool CGeothermalKamiCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = m_EnchantmentFilter.CountIncluded(pBattlefield->GetCardContainer());
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_EnchantmentFilter, ZoneId::Hand, MoveType::Others);
	if (m_EnchantmentFilter.CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
		GainLife(this, pController, 3);
	return true;
}

//____________________________________________________________________________
//
CGoShintaiofBoundlessVigorCard::CGoShintaiofBoundlessVigorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Go-Shintai of Boundless Vigor"),
		CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary | CardType::Shrine,
		CreatureType(SingleCreatureType::Null), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// At the beginning of your end step, you may pay {1}. When you do, put a +1/+1 counter on target Shrine for each Shrine you
	// control.
	// Partial: the Shrine is chosen as the ability triggers.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Shrine, false));
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoShintaiofBoundlessVigorCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CGoShintaiofBoundlessVigorCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nCount = CountShrines(pAction->GetController());
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nCount > 0)
		AddPlusCounter(pCard, nCount);
	return false;
}

//____________________________________________________________________________
//
CGreaterTanukiCard::CGreaterTanukiCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Greater Tanuki"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Dog), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(5))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Channel - {2}{G}, Discard this card: Search your library for a basic land card, put it onto the battlefield tapped, then
	// shuffle.
	AddChannelAbility(this, _T("2") GREEN_MANA_TEXT,
		_T("Channel - {2}{G}, Discard this card: Search your library for a basic land card, put it onto the battlefield tapped. Activates"),
		&CGreaterTanukiCard::BeforeSearch);
}

bool CGreaterTanukiCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

//____________________________________________________________________________
//
CHeiroftheAncientFangCard::CHeiroftheAncientFangCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Heir of the Ancient Fang"), CardType::Creature, CREATURE_TYPE2(Snake, Samurai), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// This creature enters with a +1/+1 counter on it if you control a modified creature. (the counter is put as it enters, without
	// the stack: the context function puts it and returns false)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHeiroftheAncientFangCard::SetEnterContext));
	AddAbility(cpAbility.GetPointer());
}

bool CHeiroftheAncientFangCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CPlayer* pController = GetController();
	if (pController && CountModifiedCreatures(pController) > 0)
		AddPlusCounter(const_cast<CHeiroftheAncientFangCard*>(this));
	return false;
}

//____________________________________________________________________________
//
CJukaiPreserverCard::CJukaiPreserverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jukai Preserver"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Human, Druid), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, put a +1/+1 counter on target creature you control.
	AddEnterTargetTrigger(this, &CJukaiPreserverCard::BeforeCounter, false, Characteristic::Positive)->SetIncludeControllerCardsOnly();

	// Channel - {2}{G}, Discard this card: Put a +1/+1 counter on each of up to two target creatures you control.
	CActivatedAbility<CTargetSpell>* pChannel = AddTargetChannelAbility(this, _T("2") GREEN_MANA_TEXT, new AnyCreatureComparer,
		Characteristic::Positive,
		_T("Channel - {2}{G}, Discard this card: Put a +1/+1 counter on each of up to two target creatures you control. Activates"),
		&CJukaiPreserverCard::BeforeCounters);
	pChannel->GetTargeting()->SetSubjectCount(0, 2);
	pChannel->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CJukaiPreserverCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard);
	return false;
}

bool CJukaiPreserverCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetActionCardTargets(pAction, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(creatures.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CJukaiTraineeCard::CJukaiTraineeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jukai Trainee"), CardType::Creature, CREATURE_TYPE2(Human, Samurai), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature blocks or becomes blocked, it gets +1/+1 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback2,
						   &CWhenSelfAttackedBlocked::SetBlockingOrBlockedEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJukaiTraineeCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CJukaiTraineeCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +1, +1);
	return true;
}

//____________________________________________________________________________
//
CKamiofTransienceCard::CKamiofTransienceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kami of Transience"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_nEnchantmentTurn(-1)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever you cast an enchantment spell, put a +1/+1 counter on this creature.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKamiofTransienceCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// (remembers the turn an enchantment you own was put into your graveyard from the battlefield, in any zone)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKamiofTransienceCard::SetEnchantmentContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of each end step, if an enchantment was put into your graveyard from the battlefield this turn, you may
	// return this card from your graveyard to your hand. (as Arclight Phoenix)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep, FALSE));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetPlayableFrom(ZoneId::Graveyard);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKamiofTransienceCard::SetEndContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKamiofTransienceCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKamiofTransienceCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this);
	return true;
}

bool CKamiofTransienceCard::SetEnchantmentContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard && pCard->GetOwner() == GetOwner())
		m_nEnchantmentTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CKamiofTransienceCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetZoneId() == ZoneId::Graveyard && m_nEnchantmentTurn == GetGame()->GetGameTurnNumber();
}

bool CKamiofTransienceCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CKappaTechWreckerCard::CKappaTechWreckerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kappa Tech-Wrecker"), CardType::Creature, CREATURE_TYPE2(Turtle, Ninja), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
{
	// Ninjutsu {1}{G}
	AddNinjutsu(this, _T("1") GREEN_MANA_TEXT);

	// This creature enters with a deathtouch counter on it.
	GetCounterContainer()->ScheduleCounter(DEATHTOUCH_COUNTER, 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Whenever this creature deals combat damage to a player, you may remove a deathtouch counter from it. When you do, exile target
	// artifact or enchantment that player controls.
	// Partial: the artifact or enchantment is chosen as the ability triggers (one an opponent controls).
	CTargeting* pTargeting = AddCombatDamagePlayerTargetTrigger(this, &CKappaTechWreckerCard::BeforeExile, Characteristic::Negative, true);
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CKappaTechWreckerCard::BeforeExile(CAbilityAction* pAction)
{
	const Counter* pCounter = GetCounterContainer()->GetCounter(DEATHTOUCH_COUNTER);
	if (GetZoneId() != ZoneId::Battlefield || !pCounter || pCounter->GetCount() <= 0)
		return false;

	CCardCounterModifier(DEATHTOUCH_COUNTER, -1).ApplyTo(this);
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CKodamaoftheWestTreeCard::CKodamaoftheWestTreeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kodama of the West Tree"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Spirit), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Modified creatures you control have trample.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new ModifiedComparer),
				Power(+0), Life(+0), CreatureKeyword::Trample));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a modified creature you control deals combat damage to a player, search your library for a basic land card, put it
	// onto the battlefield tapped, then shuffle.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback,
							   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKodamaoftheWestTreeCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKodamaoftheWestTreeCard::BeforeSearch));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKodamaoftheWestTreeCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	return pFromCard && pFromCard->GetCardType().IsCreature() && ModifiedComparer()(pFromCard);
}

bool CKodamaoftheWestTreeCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

//____________________________________________________________________________
//
CKuratheBoundlessSkyCard::CKuratheBoundlessSkyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kura, the Boundless Sky"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dragon, Spirit), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKuratheBoundlessSkyCard::OnSelected))
{
	// Flying, deathtouch
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When Kura dies, choose one - Search your library for up to three land cards, reveal them, put them into your hand, then
	// shuffle; or create an X/X green Spirit creature token, where X is the number of lands you control.
	// Partial: the mode is chosen as the ability resolves.
	AddDiesTrigger(this, &CKuratheBoundlessSkyCard::BeforeDies);
}

bool CKuratheBoundlessSkyCard::BeforeDies(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("Search your library for up to three land cards and put them into your hand");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Create an X/X green Spirit creature token, where X is the number of lands you control");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CKuratheBoundlessSkyCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			SearchToHand(GetGame(), pSelectionPlayer, 3, CCardFilter::GetFilter(_T("lands")));
		else
		{
			int nX = CCardFilter::GetFilter(_T("lands"))->CountIncluded(pSelectionPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
			CCountedCardContainer tokens;
			CTokenCreationModifier(GetGame(), SPIRIT_Y_TOKEN_NAME, SPIRIT_Y_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pSelectionPlayer);
			for (int i = 0; i < tokens.GetSize(); ++i)
				SetBasePowerToughness(tokens.GetAt(i), nX, nX, FALSE);
		}
	}
}

//____________________________________________________________________________
//
COrochiMergeKeeperCard::COrochiMergeKeeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Orochi Merge-Keeper"), CardType::Creature, CREATURE_TYPE2(Snake, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// {T}: Add {G}.
	AddTapManaAbility(this, GREEN_MANA_TEXT);

	// As long as this creature is modified, it has "{T}: Add {G}{G}."
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());
	AddPlayableIf(this, cpAbility.GetPointer(), &COrochiMergeKeeperCard::IsModified);
}

BOOL COrochiMergeKeeperCard::IsModified(BOOL bIncludeTricks)
{
	return ModifiedComparer()(this);
}

//____________________________________________________________________________
//
CShigekiJukaiVisionaryCard::CShigekiJukaiVisionaryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shigeki, Jukai Visionary"), CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary,
		CREATURE_TYPE2(Snake, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
{
	// {1}{G}, {T}, Return Shigeki to its owner's hand: Reveal the top four cards of your library. You may put a land card from among
	// them onto the battlefield tapped. Put the rest into your graveyard.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") GREEN_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddReturnThisCardCost(this);
		cpAbility->SetAbilityText(_T("{1}{G}, {T}, Return Shigeki to its owner's hand: Reveal the top four cards, put a land onto the battlefield tapped, the rest into your graveyard. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShigekiJukaiVisionaryCard::BeforeReveal));
		AddAbility(cpAbility.GetPointer());
	}

	// Channel - {X}{X}{G}{G}, Discard this card: Return X target nonlegendary cards from your graveyard to your hand. (one version
	// of the ability for each X from 1 to 4)
	for (int nX = 1; nX <= 4; ++nX)
	{
		CString strText;
		strText.Format(_T("Channel - X = %d: Return %d target nonlegendary cards from your graveyard to your hand. Activates"), nX, nX);
		CActivatedAbility<CTargetSpell>* pChannel = AddTargetChannelAbility(this, (LPCTSTR)MakeCost(2 * nX, GREEN_MANA_TEXT GREEN_MANA_TEXT),
			new NegateCardComparer(new CardTypeComparer(CardType::Legendary, false)), Characteristic::Positive,
			(LPCTSTR)strText, &CShigekiJukaiVisionaryCard::BeforeChannel);
		pChannel->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
		pChannel->GetTargeting()->SetIncludeControllerCardsOnly();
		pChannel->GetTargeting()->SetSubjectCount(nX, nX);
	}
}

bool CShigekiJukaiVisionaryCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer lands;
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 4,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, CZoneModifier::RoleType::AllPlayers, &lands);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, CCardFilter::GetFilter(_T("lands")),
		ZoneId::Battlefield, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pController);

	for (int i = 0; i < lands.GetSize(); ++i)
		if (lands.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(lands.GetAt(i));
	return true;
}

bool CShigekiJukaiVisionaryCard::BeforeChannel(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetActionCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CSpringLeafAvengerCard::CSpringLeafAvengerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spring-Leaf Avenger"), CardType::Creature, CREATURE_TYPE2(Insect, Ninja), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(5))
{
	// Ninjutsu {3}{G}
	AddNinjutsu(this, _T("3") GREEN_MANA_TEXT);

	// Whenever this creature deals combat damage to a player, return target permanent card from your graveyard to your hand.
	CTargeting* pTargeting = AddCombatDamagePlayerTargetTrigger(this, &CSpringLeafAvengerCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Permanent, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CSpringLeafAvengerCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CWeaverofHarmonyCard::CWeaverofHarmonyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Weaver of Harmony"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Snake, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Other enchantment creatures you control get +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(
				new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Enchantment, false)),
				new NegateCardComparer(new SpecificCardComparer(this))),
			Power(+1), Life(+1)));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());

	// {G}, {T}: Copy target activated or triggered ability you control from an enchantment source. You may choose new targets for
	// the copy.
	// Not implemented: abilities can't be copied.
}

//____________________________________________________________________________
//
CWebspinnerCuffCard::CWebspinnerCuffCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Webspinner Cuff"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE(Spider), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(4))
	, m_Reconfigure(this)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Equipped creature gets +1/+4 and has reach. Reconfigure {4}
	CEquipAbility* pEquip = m_Reconfigure.AddReconfigureAbilities(_T("4"));
	AddEquipBonus(pEquip, this, +1, +4, CreatureKeyword::Reach);
}

//____________________________________________________________________________
//
#define DRAGON_SPIRIT_A_TOKEN_NAME	_T("Dragon Spirit (A)")
#define DRAGON_SPIRIT_A_TOKEN_ID	55240
#define CONSTRUCT_G_TOKEN_NAME		_T("Construct (G)")
#define CONSTRUCT_G_TOKEN_ID		55241

//____________________________________________________________________________
//
CAkkiEmberKeeperCard::CAkkiEmberKeeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Akki Ember-Keeper"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Goblin, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
{
	// (keeps your creatures with counters, as they change: the counters are removed before the creature leaves; as The Ozolith)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAkkiEmberKeeperCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a nontoken modified creature you control dies, create a 1/1 colorless Spirit creature token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CardTypeComparer(CardType::Token, false))));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAkkiEmberKeeperCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAkkiEmberKeeperCard::BeforeSpirit));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAkkiEmberKeeperCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	LPCTSTR name, int old, int n_value)
{
	if (!pFromCard || pFromCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (pFromCard->GetCounterContainer()->HasAnyCounters())
		m_WithCounters.insert(pFromCard);
	else
		m_WithCounters.erase(pFromCard);
	return false;
}

bool CAkkiEmberKeeperCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard)
		return false;
	BOOL bModified = m_WithCounters.find(pCard) != m_WithCounters.end() || ModifiedComparer()(pCard);
	m_WithCounters.erase(pCard);
	return bModified == TRUE;
}

bool CAkkiEmberKeeperCard::BeforeSpirit(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_V_TOKEN_NAME, SPIRIT_V_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CAkkiRoninCard::CAkkiRoninCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Akki Ronin"), CardType::Creature, CREATURE_TYPE2(Goblin, Samurai), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
	, m_Alone(this)
{
	// Whenever a Samurai or Warrior you control attacks alone, you may discard a card. If you do, draw a card.
	m_Alone.AddTrigger(CAbility::ResolutionStartedCallback(this, &CAkkiRoninCard::BeforeLoot), TRUE);
}

bool CAkkiRoninCard::BeforeLoot(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() < nBefore)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CAtsushitheBlazingSkyCard::CAtsushitheBlazingSkyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Atsushi, the Blazing Sky"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dragon, Spirit), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// Flying, trample
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// When Atsushi dies, choose one - Exile the top two cards of your library. Until the end of your next turn, you may play those
	// cards; or create three Treasure tokens.
	// Partial: only the second mode (cards can't be played from exile).
	AddDiesTrigger(this, &CAtsushitheBlazingSkyCard::BeforeTreasures);
}

bool CAtsushitheBlazingSkyCard::BeforeTreasures(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CBronzeplateBoarCard::CBronzeplateBoarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bronzeplate Boar"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE(Boar), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
	, m_Reconfigure(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Equipped creature gets +3/+2 and has trample. Reconfigure {5}
	CEquipAbility* pEquip = m_Reconfigure.AddReconfigureAbilities(_T("5"));
	AddEquipBonus(pEquip, this, +3, +2, CreatureKeyword::Trample);
}

//____________________________________________________________________________
//
CGoroGoroDiscipleofRyuseiCard::CGoroGoroDiscipleofRyuseiCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goro-Goro, Disciple of Ryusei"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Goblin, Samurai), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// {R}: Creatures you control gain haste until end of turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, RED_MANA_TEXT));
		cpAbility->SetAbilityText(_T("{R}: Creatures you control gain haste until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoroGoroDiscipleofRyuseiCard::BeforeHaste));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{R}{R}: Create a 5/5 red Dragon Spirit creature token with flying. Activate only if you control an attacking modified
	// creature.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") RED_MANA_TEXT RED_MANA_TEXT));
		cpAbility->SetAbilityText(_T("{3}{R}{R}: Create a 5/5 red Dragon Spirit creature token with flying. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoroGoroDiscipleofRyuseiCard::BeforeDragon));
		AddAbility(cpAbility.GetPointer());
		AddPlayableIf(this, cpAbility.GetPointer(), &CGoroGoroDiscipleofRyuseiCard::ControlsAttackingModified);
	}
}

bool CGoroGoroDiscipleofRyuseiCard::BeforeHaste(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 0, 0, CreatureKeyword::Haste);
	return true;
}

bool CGoroGoroDiscipleofRyuseiCard::BeforeDragon(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DRAGON_SPIRIT_A_TOKEN_NAME, DRAGON_SPIRIT_A_TOKEN_ID, 1);
	return true;
}

BOOL CGoroGoroDiscipleofRyuseiCard::ControlsAttackingModified(BOOL bIncludeTricks)
{
	CPlayer* pController = GetController();
	if (!pController)
		return FALSE;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->IsAttacking() && ModifiedComparer()(pCreature))
			return TRUE;
	}
	return FALSE;
}

//____________________________________________________________________________
//
CGoShintaiofAncientWarsCard::CGoShintaiofAncientWarsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Go-Shintai of Ancient Wars"),
		CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary | CardType::Shrine,
		CreatureType(SingleCreatureType::Null), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// At the beginning of your end step, you may pay {1}. When you do, Go-Shintai of Ancient Wars deals X damage to target player or
	// planeswalker, where X is the number of Shrines you control.
	// Partial: the target is chosen as the ability triggers.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Planeswalker, false));
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoShintaiofAncientWarsCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CGoShintaiofAncientWarsCard::BeforeDamage(CAbilityAction* pAction)
{
	int nDamage = CountShrines(pAction->GetController());
	if (nDamage > 0)
		DealDamageToAnyTarget(this, pAction, nDamage);
	return false;
}

//____________________________________________________________________________
//
CHeikoYamazakitheGeneralCard::CHeikoYamazakitheGeneralCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Heiko Yamazaki, the General"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Samurai), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever a Samurai or Warrior you control attacks alone, you may cast target artifact card from your graveyard this turn.
	// Not implemented: casting other cards from the graveyard.
}

//____________________________________________________________________________
//
CIronhoofBoarCard::CIronhoofBoarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ironhoof Boar"), CardType::_ArtifactCreature, CREATURE_TYPE(Boar), nID,
		_T("5") RED_MANA_TEXT, Power(5), Life(4))
{
	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Channel - {1}{R}, Discard this card: Target creature gets +3/+1 and gains trample until end of turn.
	AddTargetChannelAbility(this, _T("1") RED_MANA_TEXT, new AnyCreatureComparer, Characteristic::Positive,
		_T("Channel - {1}{R}, Discard this card: Target creature gets +3/+1 and gains trample until end of turn. Activates"),
		&CIronhoofBoarCard::BeforePump);
}

bool CIronhoofBoarCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, +3, +1, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CKamiofIndustryCard::CKamiofIndustryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kami of Industry"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("4") RED_MANA_TEXT, Power(3), Life(6))
{
	// When this creature enters, return target artifact card with mana value 3 or less from your graveyard to the battlefield. It
	// gains haste. Sacrifice it at the beginning of the next end step. (as Kiki-Jiki)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CKamiofIndustryCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(
		new CardTypeComparer(CardType::Artifact, false), new ConvertedManaCostComparer<std::less_equal<int> >(3)));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CKamiofIndustryCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (pCard->GetCardType().IsCreature())
		PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);

	CCountedCardContainer cards;
	cards.AddCard(pCard, CardPlacement::Top);
	CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &cards).ApplyTo(pController);
	return false;
}

//____________________________________________________________________________
//
CLizardBladesCard::CLizardBladesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lizard Blades"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE(Lizard), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(1))
	, m_Reconfigure(this)
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Equipped creature has double strike. Reconfigure {2}
	CEquipAbility* pEquip = m_Reconfigure.AddReconfigureAbilities(_T("2"));
	AddEquipBonus(pEquip, this, 0, 0, CreatureKeyword::DoubleStrike);
}

//____________________________________________________________________________
//
COgreHeadHelmCard::COgreHeadHelmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ogre-Head Helm"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE(Ogre), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_Reconfigure(this)
{
	// Equipped creature gets +2/+2. Reconfigure {3}
	CEquipAbility* pEquip = m_Reconfigure.AddReconfigureAbilities(_T("3"));
	AddEquipBonus(pEquip, this, +2, +2, CreatureKeyword::Null);

	// Whenever this creature or equipped creature deals combat damage to a player, you may sacrifice it. If you do, discard your
	// hand, then draw three cards. (this creature: its own damage; equipped creature: the damage of the creature it's attached to)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback,
							   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COgreHeadHelmCard::BeforeSacrifice));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback,
							   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COgreHeadHelmCard::SetEquippedDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COgreHeadHelmCard::BeforeSacrifice));
		AddAbility(cpAbility.GetPointer());
	}
}

bool COgreHeadHelmCard::SetEquippedDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	return pFromCard && pFromCard != this && pFromCard == GetEquippedOn();
}

bool COgreHeadHelmCard::BeforeSacrifice(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CPlayer* pController = pAction->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pController).ApplyTo(this);
	if (GetZoneId() == ZoneId::Battlefield)
		return true;

	int nHand = pController->GetZoneById(ZoneId::Hand)->GetSize();
	if (nHand > 0)
		DiscardCards(GetGame(), pController, nHand);
	DrawCards(GetGame(), pController, 3);
	return true;
}

//____________________________________________________________________________
//
CPeerlessSamuraiCard::CPeerlessSamuraiCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Peerless Samurai"), CardType::Creature, CREATURE_TYPE2(Human, Samurai), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever a Samurai or Warrior you control attacks alone, the next spell you cast this turn costs {1} less to cast.
	// Not implemented: there's no cost reduction for the next spell.
}

//____________________________________________________________________________
//
CRabbitBatteryCard::CRabbitBatteryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rabbit Battery"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE(Rabbit), nID,
		RED_MANA_TEXT, Power(1), Life(1))
	, m_Reconfigure(this)
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Equipped creature gets +1/+1 and has haste. Reconfigure {R}
	CEquipAbility* pEquip = m_Reconfigure.AddReconfigureAbilities(RED_MANA_TEXT);
	AddEquipBonus(pEquip, this, +1, +1, CreatureKeyword::Haste);
}

//____________________________________________________________________________
//
CReinforcedRoninCard::CReinforcedRoninCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reinforced Ronin"), CardType::_ArtifactCreature, CREATURE_TYPE2(Human, Samurai), nID,
		RED_MANA_TEXT, Power(2), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// At the beginning of your end step, return this creature to its owner's hand.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReinforcedRoninCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}

	// Channel - {1}{R}, Discard this card: Draw a card.
	AddChannelAbility(this, _T("1") RED_MANA_TEXT, _T("Channel - {1}{R}, Discard this card: Draw a card. Activates"),
		&CReinforcedRoninCard::BeforeDraw);
}

bool CReinforcedRoninCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(this);
	return true;
}

bool CReinforcedRoninCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CScrapWelderCard::CScrapWelderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scrap Welder"), CardType::Creature, CREATURE_TYPE2(Goblin, Artificer), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(3))
{
	// {T}, Sacrifice an artifact with mana value X: Return target artifact card with mana value less than X from your graveyard to
	// the battlefield. It gains haste until end of turn. (one version of the ability for each X from 1 to 6)
	for (int nX = 1; nX <= 6; ++nX)
	{
		m_SacrificeFilters[nX - 1].AddComparer(new AndCardComparer(
			new CardTypeComparer(CardType::Artifact, false), new ConvertedManaCostComparer<std::equal_to<int> >(nX)));

		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
				new AndCardComparer(new CardTypeComparer(CardType::Artifact, false), new ConvertedManaCostComparer<std::less_equal<int> >(nX - 1)),
				FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilters[nX - 1]);
		cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		CString strText;
		strText.Format(_T("{T}, Sacrifice an artifact with mana value %d: Return target artifact card with mana value less than %d from your graveyard to the battlefield. Activates"), nX, nX);
		cpAbility->SetAbilityText(strText);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CScrapWelderCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CScrapWelderCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetCardType().IsCreature())
		PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);
	return false;
}

//____________________________________________________________________________
//
CScrapyardSteelbreakerCard::CScrapyardSteelbreakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scrapyard Steelbreaker"), CardType::_ArtifactCreature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(4))
	, m_OtherArtifactFilter(_T("another artifact"), _T("other artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact, false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {1}, Sacrifice another artifact: This creature gets +2/+1 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherArtifactFilter);
	cpAbility->SetAbilityText(_T("{1}, Sacrifice another artifact: This creature gets +2/+1 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CScrapyardSteelbreakerCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CScrapyardSteelbreakerCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +2, +1);
	return true;
}

//____________________________________________________________________________
//
CSimianSlingCard::CSimianSlingCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Simian Sling"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE(Monkey), nID,
		RED_MANA_TEXT, Power(1), Life(1))
	, m_Reconfigure(this)
{
	// Equipped creature gets +1/+1. Reconfigure {2}
	CEquipAbility* pEquip = m_Reconfigure.AddReconfigureAbilities(_T("2"));
	AddEquipBonus(pEquip, this, +1, +1, CreatureKeyword::Null);

	// Whenever this creature or equipped creature becomes blocked, it deals 1 damage to defending player. (the defending player is
	// the first opponent)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::BlockEventCallback,
							   &CWhenSelfAttackedBlocked::SetBlockedEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSimianSlingCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							   CWhenAttackedBlocked::EventCallback,
							   &CWhenAttackedBlocked::SetBlockedEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSimianSlingCard::SetEquippedBlockedContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSimianSlingCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSimianSlingCard::SetEquippedBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature) const
{
	return pCreature && pCreature != this && pCreature == GetEquippedOn();
}

bool CSimianSlingCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pAction->GetController());
	if (pOpponent)
		CLifeModifier(Life(-1), this, PreventableType::Preventable,
			DamageType::AbilityDamage | DamageType::NonCombatDamage).ApplyTo(pOpponent);
	return true;
}

//____________________________________________________________________________
//
CSokenzanSmelterCard::CSokenzanSmelterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sokenzan Smelter"), CardType::Creature, CREATURE_TYPE2(Goblin, Artificer), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// At the beginning of combat on your turn, you may pay {1} and sacrifice an artifact. If you do, create a 3/1 red Construct
	// artifact creature token with haste.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSokenzanSmelterCard::BeforeConstruct));
	AddAbility(cpAbility.GetPointer());
}

bool CSokenzanSmelterCard::BeforeConstruct(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pArtifacts = CCardFilter::GetFilter(_T("artifacts"));
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = pArtifacts->CountIncluded(pBattlefield->GetCardContainer());
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, pArtifacts, ZoneId::Graveyard, MoveType::Sacrifice);
	if (pArtifacts->CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
		CreateTokens(GetGame(), pController, CONSTRUCT_G_TOKEN_NAME, CONSTRUCT_G_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CThunderingRaijuCard::CThunderingRaijuCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thundering Raiju"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature attacks, put a +1/+1 counter on target creature you control. Then this creature deals X damage to each
	// opponent, where X is the number of modified creatures you control other than this creature.
	AddSelfAttackTargetTrigger(this, &CThunderingRaijuCard::BeforeCounter, Characteristic::Positive)->SetIncludeControllerCardsOnly();
}

bool CThunderingRaijuCard::BeforeCounter(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard);

	int nX = 0;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pOther = pBattlefield->GetAt(i);
		if (pOther != this && pOther->GetCardType().IsCreature() && ModifiedComparer()(pOther))
			++nX;
	}
	if (nX > 0)
		DamageEachOpponent(this, pController, nX);
	return false;
}

//____________________________________________________________________________
//
CTowashiSongshaperCard::CTowashiSongshaperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Towashi Songshaper"), CardType::_ArtifactCreature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Whenever another artifact you control enters, this creature gets +1/+0 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTowashiSongshaperCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CTowashiSongshaperCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +1, 0);
	return true;
}

//____________________________________________________________________________
//
CTwinshotSniperCard::CTwinshotSniperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Twinshot Sniper"), CardType::_ArtifactCreature, CREATURE_TYPE2(Goblin, Archer), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, it deals 2 damage to any target.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CTwinshotSniperCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)));
	pTargeting->SetIncludePlayers(TRUE);

	// Channel - {1}{R}, Discard this card: It deals 2 damage to any target.
	AddTargetChannelAbility(this, _T("1") RED_MANA_TEXT,
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)), Characteristic::Negative,
		_T("Channel - {1}{R}, Discard this card: It deals 2 damage to any target. Activates"),
		&CTwinshotSniperCard::BeforeDamage)->GetTargeting()->SetIncludePlayers(TRUE);
}

bool CTwinshotSniperCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	return false;
}

//____________________________________________________________________________
//
CUnstoppableOgreCard::CUnstoppableOgreCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unstoppable Ogre"), CardType::_ArtifactCreature, CREATURE_TYPE2(Ogre, Warrior), nID,
		_T("2") RED_MANA_TEXT, Power(4), Life(1))
{
	// When this creature enters, target creature can't block this turn.
	AddEnterTargetTrigger(this, &CUnstoppableOgreCard::BeforeCantBlock, false, Characteristic::Negative);
}

bool CUnstoppableOgreCard::BeforeCantBlock(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 0, 0, CreatureKeyword::CantBlock);
	return false;
}

//____________________________________________________________________________
//
CUpriserRenegadeCard::CUpriserRenegadeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Upriser Renegade"), CardType::Creature, CREATURE_TYPE2(Human, Samurai), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// This creature gets +2/+0 for each other modified creature you control. (one +2/+0 bonus for each count from 1 to 10, as
	// Toxrill)
	for (int n = 1; n <= 10; ++n)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new OtherModifiedCountComparer(this, n), Power(+2), Life(+0)));
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
#define KEIMI_TOKEN_NAME			_T("Keimi")
#define KEIMI_TOKEN_ID				55242

//____________________________________________________________________________
//
CBitingPalmNinjaCard::CBitingPalmNinjaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Biting-Palm Ninja"), CardType::Creature, CREATURE_TYPE2(Human, Ninja), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBitingPalmNinjaCard::OnSelected))
{
	// Ninjutsu {2}{B}
	AddNinjutsu(this, _T("2") BLACK_MANA_TEXT);

	// This creature enters with a menace counter on it.
	GetCounterContainer()->ScheduleCounter(MENACE_COUNTER, 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Whenever this creature deals combat damage to a player, you may remove a menace counter from it. When you do, that player
	// reveals their hand and you choose a nonland card from it. Exile that card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback,
						   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBitingPalmNinjaCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBitingPalmNinjaCard::BeforeReveal));
	AddAbility(cpAbility.GetPointer());
}

bool CBitingPalmNinjaCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	const Counter* pCounter = GetCounterContainer()->GetCounter(MENACE_COUNTER);
	if (!pCounter || pCounter->GetCount() <= 0)
		return false;
	triggerContext.nValue1 = (DWORD)pPlayer;
	return true;
}

bool CBitingPalmNinjaCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pPlayer = reinterpret_cast<CPlayer*>(GetTriggerValue1(pAction));
	const Counter* pCounter = GetCounterContainer()->GetCounter(MENACE_COUNTER);
	if (!pPlayer || GetZoneId() != ZoneId::Battlefield || !pCounter || pCounter->GetCount() <= 0)
		return true;

	CCardCounterModifier(MENACE_COUNTER, -1).ApplyTo(this);

	std::vector<SelectionEntry> entries;
	CZone* pHand = pPlayer->GetZoneById(ZoneId::Hand);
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
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CBitingPalmNinjaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && pCard->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CBladeoftheOniCard::CBladeoftheOniCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blade of the Oni"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE(Demon), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(1))
	, m_Reconfigure(this)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Equipped creature has base power and toughness 5/5, has menace, and is a black Demon in addition to its other colors and
	// types. Reconfigure {2}{B}{B}
	// Partial: the equipped creature doesn't become a black Demon.
	CEquipAbility* pEquip = m_Reconfigure.AddReconfigureAbilities(_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT);
	AddEquipBonus(pEquip, this, 0, 0, CreatureKeyword::CantBeBlockedBy1);

	CPowerModifier* pPower = new CPowerModifier;
	pPower->SetPowerDelta(Power(5));
	pPower->SetToBase(TRUE);
	pPower->SetReplacement(TRUE);
	pPower->SetOneTurnOnly(FALSE);
	pEquip->AddCreatureModifier(pPower);

	CLifeModifier* pLife = new CLifeModifier;
	pLife->SetLifeDelta(Life(5));
	pLife->SetToBase(TRUE);
	pLife->SetReplacement(TRUE);
	pLife->SetOneTurnOnly(FALSE);
	pEquip->AddCreatureModifier(pLife);
}

//____________________________________________________________________________
//
CChainflailCentipedeCard::CChainflailCentipedeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chainflail Centipede"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE(Insect), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_Reconfigure(this)
{
	// Reconfigure {2}
	m_Reconfigure.AddReconfigureAbilities(_T("2"));

	// Whenever this creature or equipped creature attacks, it gets +2/+0 until end of turn.
	AddSelfAttackTrigger(this, &CChainflailCentipedeCard::BeforeSelfPump);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CChainflailCentipedeCard::SetEquippedAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChainflailCentipedeCard::BeforeEquippedPump));
	AddAbility(cpAbility.GetPointer());
}

bool CChainflailCentipedeCard::SetEquippedAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	if (!pCreature || pCreature == this || pCreature != GetEquippedOn())
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CChainflailCentipedeCard::BeforeSelfPump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +2, 0);
	return true;
}

bool CChainflailCentipedeCard::BeforeEquippedPump(CAbilityAction* pAction)
{
	CCard* pCreature = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCreature, +2, 0);
	return true;
}

//____________________________________________________________________________
//
CDocksideChefCard::CDocksideChefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dockside Chef"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Human, Citizen), nID,
		BLACK_MANA_TEXT, Power(1), Life(2))
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)))
{
	// {1}{B}, Sacrifice an artifact or creature: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("1") BLACK_MANA_TEXT, 1));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CDokuchiShadowWalkerCard::CDokuchiShadowWalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dokuchi Shadow-Walker"), CardType::Creature, CREATURE_TYPE2(Ogre, Ninja), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(5))
{
	// Ninjutsu {3}{B}
	AddNinjutsu(this, _T("3") BLACK_MANA_TEXT);
}

//____________________________________________________________________________
//
CDokuchiSilencerCard::CDokuchiSilencerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dokuchi Silencer"), CardType::Creature, CREATURE_TYPE2(Human, Ninja), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// Ninjutsu {1}{B}
	AddNinjutsu(this, _T("1") BLACK_MANA_TEXT);

	// Whenever this creature deals combat damage to a player, you may discard a creature card. When you do, destroy target creature
	// or planeswalker that player controls.
	// Partial: the target is chosen as the ability triggers (a creature or planeswalker an opponent controls).
	CTargeting* pTargeting = AddCombatDamagePlayerTargetTrigger(this, &CDokuchiSilencerCard::BeforeDestroy, Characteristic::Negative, true);
	pTargeting->GetSubjectCardFilter().AddComparer(
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CDokuchiSilencerCard::BeforeDestroy(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = m_CreatureCardFilter.CountIncluded(pHand->GetCardContainer());
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 1, 1, &m_CreatureCardFilter, ZoneId::Graveyard, MoveType::Discard);
	if (m_CreatureCardFilter.CountIncluded(pHand->GetCardContainer()) >= nBefore)
		return false;

	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pController);
	return false;
}

//____________________________________________________________________________
//
CGoShintaiofHiddenCrueltyCard::CGoShintaiofHiddenCrueltyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Go-Shintai of Hidden Cruelty"),
		CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary | CardType::Shrine,
		CreatureType(SingleCreatureType::Null), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// At the beginning of your end step, you may pay {1}. When you do, destroy target creature with toughness X or less, where X is
	// the number of Shrines you control.
	// Partial: the target is chosen as the ability triggers, and its toughness is checked as it resolves.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoShintaiofHiddenCrueltyCard::BeforeDestroy));
	AddAbility(cpAbility.GetPointer());
}

bool CGoShintaiofHiddenCrueltyCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield &&
		GET_INTEGER(pCreature->GetToughness()) <= CountShrines(pAction->GetController()))
		DestroyPermanent(pCreature, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CGravelighterCard::CGravelighterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gravelighter"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, draw a card if a creature died this turn. Otherwise, each player sacrifices a creature of their
	// choice. (morbid as Innistrad)
	AddEnterTrigger(this, &CGravelighterCard::BeforeResolution);
}

bool CGravelighterCard::BeforeResolution(CAbilityAction* pAction)
{
	if (GetGame()->GetCertainTypeDiedCount(CardType::Creature) > 0)
	{
		DrawCards(GetGame(), pAction->GetController(), 1);
		return true;
	}
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		ChooseAndMove(GetGame(), GetGame()->GetPlayer(ip), ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")),
			ZoneId::Graveyard, MoveType::Sacrifice);
	return true;
}

//____________________________________________________________________________
//
CHidetsuguDevouringChaosCard::CHidetsuguDevouringChaosCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hidetsugu, Devouring Chaos"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Ogre, Demon), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(4))
{
	// {B}, Sacrifice a creature: Scry 2.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLACK_MANA_TEXT));
		cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetAbilityText(_T("{B}, Sacrifice a creature: Scry 2. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHidetsuguDevouringChaosCard::BeforeScry));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{R}, {T}: Exile the top card of your library. You may play that card this turn. When you exile a nonland card this way,
	// Hidetsugu deals damage equal to the exiled card's mana value to any target.
	// Partial: the exiled card can't be played, and the target is chosen as the ability is activated.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") RED_MANA_TEXT,
				new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false)), TRUE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(_T("{2}{R}, {T}: Exile the top card of your library. If it's a nonland card, deal damage equal to its mana value to any target. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHidetsuguDevouringChaosCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHidetsuguDevouringChaosCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CHidetsuguDevouringChaosCard::BeforeExile(CAbilityAction* pAction)
{
	CZone* pLibrary = pAction->GetController()->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return false;

	CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
	CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Exile && !pCard->GetCardType().IsLand())
	{
		int nDamage = (int)pCard->GetConvertedManaCost();
		if (nDamage > 0)
			DealDamageToAnyTarget(this, pAction, nDamage);
	}
	return false;
}

//____________________________________________________________________________
//
CInkriseInfiltratorCard::CInkriseInfiltratorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Inkrise Infiltrator"), CardType::Creature, CREATURE_TYPE2(Human, Ninja), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(2))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// {3}{B}: This creature gets +2/+2 until end of turn.
	AddPumpAbility(this, _T("3") BLACK_MANA_TEXT, _T("{3}{B}: This creature gets +2/+2 until end of turn. Activates"),
		&CInkriseInfiltratorCard::BeforePump);
}

bool CInkriseInfiltratorCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +2, +2);
	return true;
}

//____________________________________________________________________________
//
CJunjitheMidnightSkyCard::CJunjitheMidnightSkyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Junji, the Midnight Sky"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dragon, Spirit), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CJunjitheMidnightSkyCard::OnSelected))
{
	// Flying, menace
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When Junji dies, choose one - Each opponent discards two cards and loses 2 life; or put target non-Dragon creature card from a
	// graveyard onto the battlefield under your control. You lose 2 life.
	// Partial: the mode and the creature card are chosen as the ability resolves.
	AddDiesTrigger(this, &CJunjitheMidnightSkyCard::BeforeDies);
}

bool CJunjitheMidnightSkyCard::BeforeDies(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("Each opponent discards two cards and loses 2 life");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Put a non-Dragon creature card from a graveyard onto the battlefield under your control and lose 2 life");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), 0, 1);
	return true;
}

void CJunjitheMidnightSkyCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext2 == 2)
		{
			// The creature card put onto the battlefield
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, FALSE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
			CLifeModifier(Life(-2), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pSelectionPlayer);
			continue;
		}

		if (it->dwContext == 1)
		{
			CLifeModifier pLoss = CLifeModifier(Life(-2), this, PreventableType::NotPreventable, DamageType::NotDealingDamage);
			for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			{
				CPlayer* pPlayer = GetGame()->GetPlayer(ip);
				if (pPlayer == pSelectionPlayer)
					continue;
				DiscardCards(GetGame(), pPlayer, 2);
				pLoss.ApplyTo(pPlayer);
			}
			continue;
		}

		std::vector<SelectionEntry> entries;
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		{
			CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
			for (int i = 0; i < pGraveyard->GetSize(); ++i)
			{
				CCard* pCard = pGraveyard->GetAt(i);
				if (!pCard->GetCardType().IsCreature() || CreatureTypeComparer(CREATURE_TYPE(Dragon), false)(pCard))
					continue;
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
				entries.push_back(entry);
			}
		}
		if (entries.empty())
			CLifeModifier(Life(-2), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pSelectionPlayer);
		else
			m_Selection.AddSelectionRequest(entries, 1, 1, this, pSelectionPlayer, 0, 2);
	}
}

//____________________________________________________________________________
//
CKamiofRestlessShadowsCard::CKamiofRestlessShadowsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kami of Restless Shadows"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("4") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKamiofRestlessShadowsCard::OnSelected))
{
	// When this creature enters, choose one - Return up to one target Ninja or Rogue creature card from your graveyard to your hand;
	// or put target creature card from your graveyard on top of your library.
	// Partial: the mode and the card are chosen as the ability resolves.
	AddEnterTrigger(this, &CKamiofRestlessShadowsCard::BeforeChoose);
}

bool CKamiofRestlessShadowsCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("Return a Ninja or Rogue creature card from your graveyard to your hand");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Put a creature card from your graveyard on top of your library");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), 0, 1);
	return true;
}

void CKamiofRestlessShadowsCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext2 != 1)
		{
			// The chosen card (dwContext1: 1 to the hand, 2 on top of the library)
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, dwContext1 == 1 ? ZoneId::Hand : ZoneId::Library, TRUE, MoveType::Others).ApplyTo(pCard);
			continue;
		}

		std::vector<SelectionEntry> entries;
		CZone* pGraveyard = pSelectionPlayer->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			if (!pCard->GetCardType().IsCreature())
				continue;
			if (it->dwContext == 1 && !CreatureTypeComparer(CREATURE_TYPE2(Ninja, Rogue), false)(pCard))
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(it->dwContext == 1 ? _T("Return %s to your hand") : _T("Put %s on top of your library"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		if (!entries.empty())
			m_Selection.AddSelectionRequest(entries, it->dwContext == 1 ? 0 : 1, 1, this, pSelectionPlayer, it->dwContext, 2);
	}
}

//____________________________________________________________________________
//
CKamiofTerribleSecretsCard::CKamiofTerribleSecretsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kami of Terrible Secrets"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, if you control an artifact and an enchantment, you draw a card and you gain 1 life.
	AddEnterIfTrigger(this, &CKamiofTerribleSecretsCard::SetEnterContext, &CKamiofTerribleSecretsCard::BeforeDraw);
}

bool CKamiofTerribleSecretsCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetController() && ControlsArtifactAndEnchantment(GetController());
}

bool CKamiofTerribleSecretsCard::BeforeDraw(CAbilityAction* pAction)
{
	if (!ControlsArtifactAndEnchantment(pAction->GetController()))
		return true;
	DrawCards(GetGame(), pAction->GetController(), 1);
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLeechGauntletCard::CLeechGauntletCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Leech Gauntlet"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE(Leech), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_Reconfigure(this)
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Equipped creature has lifelink. Reconfigure {4}
	CEquipAbility* pEquip = m_Reconfigure.AddReconfigureAbilities(_T("4"));
	pEquip->AddCardModifier(new CCardKeywordModifier(CardKeyword::Lifelink, TRUE, FALSE));
}

//____________________________________________________________________________
//
CMukotaiAmbusherCard::CMukotaiAmbusherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mukotai Ambusher"), CardType::_ArtifactCreature, CREATURE_TYPE2(Rat, Ninja), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// Ninjutsu {1}{B}
	AddNinjutsu(this, _T("1") BLACK_MANA_TEXT);

	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CNashiMoonSagesScionCard::CNashiMoonSagesScionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nashi, Moon Sage's Scion"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Rat, Ninja), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(2))
{
	// Ninjutsu {3}{B}
	AddNinjutsu(this, _T("3") BLACK_MANA_TEXT);

	// Whenever Nashi deals combat damage to a player, exile the top card of each player's library. Until end of turn, you may play
	// one of those cards. If you cast a spell this way, pay life equal to its mana value rather than paying its mana cost.
	// Not implemented: cards can't be played from exile.
}

//____________________________________________________________________________
//
CNezumiBladeblesserCard::CNezumiBladeblesserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nezumi Bladeblesser"), CardType::Creature, CREATURE_TYPE2(Rat, Samurai), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// This creature has deathtouch as long as you control an artifact.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new SpecificCardComparer(this), Power(+0), Life(+0)));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Deathtouch);
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(1);
		AddAbility(cpAbility.GetPointer());
	}

	// This creature has menace as long as you control an enchantment.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new SpecificCardComparer(this), Power(+0), Life(+0), CreatureKeyword::CantBeBlockedBy1));
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(1);
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CNezumiProwlerCard::CNezumiProwlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nezumi Prowler"), CardType::_ArtifactCreature, CREATURE_TYPE2(Rat, Ninja), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// Ninjutsu {1}{B}
	AddNinjutsu(this, _T("1") BLACK_MANA_TEXT);

	// When this creature enters, target creature you control gains deathtouch and lifelink until end of turn.
	AddEnterTargetTrigger(this, &CNezumiProwlerCard::BeforeKeywords, false, Characteristic::Positive)->SetIncludeControllerCardsOnly();
}

bool CNezumiProwlerCard::BeforeKeywords(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardKeywordModifier(CardKeyword::Deathtouch, TRUE, TRUE).ApplyTo(pCard);
		CCardKeywordModifier(CardKeyword::Lifelink, TRUE, TRUE).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CTatsunariToadRiderCard::CTatsunariToadRiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tatsunari, Toad Rider"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Ninja), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_BlockerFilter(_T("a creature with flying or reach"), _T("creatures with flying or reach"),
		new OrCardComparer(new CreatureKeywordComparer(CreatureKeyword::Flying, false), new CreatureKeywordComparer(CreatureKeyword::Reach, false)))
{
	// Whenever you cast an enchantment spell, if you don't control a creature named Keimi, create Keimi, a legendary 3/3 black and
	// green Frog creature token with "Whenever you cast an enchantment spell, each opponent loses 1 life and you gain 1 life."
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTatsunariToadRiderCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTatsunariToadRiderCard::BeforeKeimi));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{G/U}: Tatsunari and target Frog you control can't be blocked this turn except by creatures with flying or reach. (one
	// version for each color of the hybrid mana)
	LPCTSTR costs[] = { _T("1") GREEN_MANA_TEXT, _T("1") BLUE_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, costs[i],
				new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Frog), false)), FALSE));
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetAbilityText(_T("{1}{G/U}: Tatsunari and target Frog you control can't be blocked this turn except by creatures with flying or reach. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTatsunariToadRiderCard::BeforeEvasion));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTatsunariToadRiderCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	CPlayer* pController = GetController();
	if (!pController)
		return false;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pPermanent = pBattlefield->GetAt(i);
		if (pPermanent->GetCardType().IsCreature() && pPermanent->GetPrintedCardName() == CString(_T("Keimi")))
			return false;
	}
	return true;
}

bool CTatsunariToadRiderCard::BeforeKeimi(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), KEIMI_TOKEN_NAME, KEIMI_TOKEN_ID, 1);
	return true;
}

bool CTatsunariToadRiderCard::BeforeEvasion(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE, &m_BlockerFilter);
	CCreatureCard* pFrog = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pFrog && pFrog->GetZoneId() == ZoneId::Battlefield && pFrog != this)
		pFrog->GetCreatureKeyword()->AddUnblockable(TRUE, &m_BlockerFilter);
	return false;
}

//____________________________________________________________________________
//
CUndercityScroungerCard::CUndercityScroungerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Undercity Scrounger"), CardType::_ArtifactCreature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(4))
{
	// {T}: Create a Treasure token. Activate only if a creature died this turn. (morbid as Innistrad)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("{T}: Create a Treasure token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUndercityScroungerCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());
	AddPlayableIf(this, cpAbility.GetPointer(), &CUndercityScroungerCard::CreatureDiedThisTurn);
}

BOOL CUndercityScroungerCard::CreatureDiedThisTurn(BOOL bIncludeTricks)
{
	return GetGame()->GetCertainTypeDiedCount(CardType::Creature) > 0;
}

bool CUndercityScroungerCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CUnforgivingOneCard::CUnforgivingOneCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unforgiving One"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever this creature attacks, return target creature card with mana value X or less from your graveyard to the battlefield,
	// where X is the number of modified creatures you control.
	// Partial: the mana value is checked as the ability resolves.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CUnforgivingOneCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CUnforgivingOneCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard && (int)pCard->GetConvertedManaCost() <= CountModifiedCreatures(pController))
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CVirusBeetleCard::CVirusBeetleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Virus Beetle"), CardType::_ArtifactCreature, CREATURE_TYPE(Insect), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, each opponent discards a card.
	AddEnterTrigger(this, &CVirusBeetleCard::BeforeDiscard);
}

bool CVirusBeetleCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CAcquisitionOctopusCard::CAcquisitionOctopusCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Acquisition Octopus"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE(Octopus), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
	, m_Reconfigure(this)
{
	// Whenever this creature or equipped creature deals combat damage to a player, draw a card.
	AddCombatDamagePlayerTrigger(this, &CAcquisitionOctopusCard::BeforeDraw);
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback,
							   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAcquisitionOctopusCard::SetEquippedDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAcquisitionOctopusCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// Reconfigure {2}
	m_Reconfigure.AddReconfigureAbilities(_T("2"));
}

bool CAcquisitionOctopusCard::SetEquippedDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	return pFromCard && pFromCard != this && pFromCard == GetEquippedOn();
}

bool CAcquisitionOctopusCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CArmguardFamiliarCard::CArmguardFamiliarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Armguard Familiar"), CardType::_ArtifactCreature | CardType::Equipment, CREATURE_TYPE(Beast), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_Ward(this)
	, m_Reconfigure(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// Equipped creature gets +2/+1 and has ward {2}. Reconfigure {4}
	// Partial: the equipped creature doesn't get ward.
	CEquipAbility* pEquip = m_Reconfigure.AddReconfigureAbilities(_T("4"));
	AddEquipBonus(pEquip, this, +2, +1, CreatureKeyword::Null);
}

//____________________________________________________________________________
//
CCovertTechnicianCard::CCovertTechnicianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Covert Technician"), CardType::_ArtifactCreature, CREATURE_TYPE2(Human, Ninja), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(4))
{
	// Ninjutsu {1}{U}
	AddNinjutsu(this, _T("1") BLUE_MANA_TEXT);

	// Whenever this creature deals combat damage to a player, you may put an artifact card with mana value less than or equal to
	// that damage from your hand onto the battlefield.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback,
						   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCovertTechnicianCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCovertTechnicianCard::BeforePut));
	AddAbility(cpAbility.GetPointer());
}

bool CCovertTechnicianCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)(-(int)damage.m_nLifeDelta);
	return true;
}

bool CCovertTechnicianCard::BeforePut(CAbilityAction* pAction)
{
	int nDamage = GetTriggerValue1(pAction);
	CCardFilter filter(_T("an artifact card"), _T("artifact cards"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact, false), new ConvertedManaCostComparer<std::less_equal<int> >(nDamage)));
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Hand, 0, 1, &filter, ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CFuturistOperativeCard::CFuturistOperativeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Futurist Operative"), CardType::Creature, CREATURE_TYPE2(Human, Ninja), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(4))
{
	// As long as this creature is tapped, it's a Human Citizen with base power and toughness 1/1 and can't be blocked.
	// Partial: it gets -2/-3 (from its printed 3/4) and doesn't change its creature types.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new TappedComparer),
				Power(-2), Life(-3), CreatureKeyword::Unblockable));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{U}: Untap this creature.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("{2}{U}: Untap this creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFuturistOperativeCard::BeforeUntap));
	AddAbility(cpAbility.GetPointer());
}

bool CFuturistOperativeCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CGoShintaiofLostWisdomCard::CGoShintaiofLostWisdomCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Go-Shintai of Lost Wisdom"),
		CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary | CardType::Shrine,
		CreatureType(SingleCreatureType::Null), nID,
		_T("1") BLUE_MANA_TEXT, Power(0), Life(4))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// At the beginning of your end step, you may pay {1}. When you do, target player mills X cards, where X is the number of
	// Shrines you control.
	// Partial: the player is chosen as the ability triggers.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoShintaiofLostWisdomCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());
}

bool CGoShintaiofLostWisdomCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	int nCount = CountShrines(pAction->GetController());
	if (pPlayer && nCount > 0)
		Mill(pPlayer, nCount);
	return false;
}

//____________________________________________________________________________
//
CGuardiansofOboroCard::CGuardiansofOboroCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Guardians of Oboro"), CardType::Creature, CREATURE_TYPE2(Moonfolk, Samurai), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(4))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// Modified creatures you control can attack as though they didn't have defender.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new AnyCreatureComparer, new ModifiedComparer),
			Power(+0), Life(+0), CreatureKeyword::DefenderMayAttack));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CJinGitaxiasProgressTyrantCard::CJinGitaxiasProgressTyrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jin-Gitaxias, Progress Tyrant"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Praetor), nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(5))
	, m_nCounterTurn(-1)
{
	// Whenever you cast an artifact, instant, or sorcery spell, copy that spell. You may choose new targets for the copy. This
	// ability triggers only once each turn.
	// Not implemented: copying the spell.

	// Whenever an opponent casts an artifact, instant, or sorcery spell, counter that spell. This ability triggers only once each
	// turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new CardTypeComparer(CardType::Artifact | CardType::Instant | CardType::Sorcery, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CJinGitaxiasProgressTyrantCard::SetCounterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJinGitaxiasProgressTyrantCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CJinGitaxiasProgressTyrantCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (!pCard || m_nCounterTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nCounterTurn = GetGame()->GetGameTurnNumber();
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CJinGitaxiasProgressTyrantCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pSpell = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	CPlayer* pController = pAction->GetController();
	if (pSpell && pSpell->GetZoneId() == ZoneId::Stack)
	{
		CStack& stack = GetGame()->GetStack();
		if (stack.CanCounterSpell(pController, pSpell, TRUE, ZoneId::Graveyard, CardPlacement::Top))
			stack.CounterSpell(pController, pSpell, TRUE, ZoneId::Graveyard, CardPlacement::Top);
	}
	return true;
}

//____________________________________________________________________________
//
CKairitheSwirlingSkyCard::CKairitheSwirlingSkyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kairi, the Swirling Sky"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dragon, Spirit), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(6))
	, m_Ward(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKairitheSwirlingSkyCard::OnSelected))
	, m_InstantSorceryFilter(_T("an instant or sorcery card"), _T("instant or sorcery cards"),
		new CardTypeComparer(CardType::Instant | CardType::Sorcery, false))
{
	// Flying, ward {3}
	GetCreatureKeyword()->AddFlying(FALSE);
	m_Ward.SetManaCost(_T("3"));

	// When Kairi dies, choose one - Return any number of target nonland permanents with total mana value 6 or less to their owners'
	// hands; or mill six cards, then return up to two instant and/or sorcery cards from your graveyard to your hand.
	// Partial: the mode and the permanents (one by one, with the remaining mana value) are chosen as the ability resolves.
	AddDiesTrigger(this, &CKairitheSwirlingSkyCard::BeforeDies);
}

bool CKairitheSwirlingSkyCard::BeforeDies(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("Return nonland permanents with total mana value 6 or less to their owners' hands");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Mill six cards, then return up to two instant and/or sorcery cards from your graveyard to your hand");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), 0, 1);
	return true;
}

void CKairitheSwirlingSkyCard::RequestBounce(CPlayer* pPlayer, int nBudget)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsLand() || (int)pCard->GetConvertedManaCost() > nBudget)
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Return %s to its owner's hand"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (entries.empty())
		return;
	SelectionEntry done;
	done.dwContext = 0;
	done.strText = _T("Return no more permanents");
	entries.push_back(done);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pPlayer, (DWORD)nBudget, 2);
}

void CKairitheSwirlingSkyCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext2 == 1)
		{
			if (it->dwContext == 1)
				RequestBounce(pSelectionPlayer, 6);
			else
			{
				Mill(pSelectionPlayer, 6);
				ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Graveyard, 0, 2, &m_InstantSorceryFilter, ZoneId::Hand, MoveType::Others);
			}
			return;
		}

		CCard* pCard = (CCard*)it->dwContext;
		if (!pCard)
			return;
		int nBudget = (int)dwContext1 - (int)pCard->GetConvertedManaCost();
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
		RequestBounce(pSelectionPlayer, nBudget);
		return;
	}
}

//____________________________________________________________________________
//
CMirrorshellCrabCard::CMirrorshellCrabCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mirrorshell Crab"), CardType::_ArtifactCreature, CREATURE_TYPE(Crab), nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(7))
	, m_Ward(this)
{
	// Ward {3}
	m_Ward.SetManaCost(_T("3"));

	// Channel - {2}{U}, Discard this card: Counter target spell or ability unless its controller pays {3}. (as Mana Leak)
	// Partial: it only counters spells.
	counted_ptr<CActivatedAbility<CCounterSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CCounterSpell>>(this, _T("2") BLUE_MANA_TEXT, new TrueCardComparer));
	cpAbility->SetCanBeDenied();
	cpAbility->GetDenialCost().SetManaCost(_T("3"));
	cpAbility->SetHandOnly();
	cpAbility->AddDiscardCost();
	cpAbility->SetAbilityText(_T("Channel - {2}{U}, Discard this card: Counter target spell unless its controller pays {3}. Activates"));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CMoonCircuitHackerCard::CMoonCircuitHackerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Moon-Circuit Hacker"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Human, Ninja), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_nEnteredTurn(-1)
{
	// Ninjutsu {U}
	AddNinjutsu(this, BLUE_MANA_TEXT);

	// (remembers the turn it entered, without the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMoonCircuitHackerCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever this creature deals combat damage to a player, you may draw a card. If you do, discard a card unless this creature
	// entered this turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback,
							   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMoonCircuitHackerCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMoonCircuitHackerCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nEnteredTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CMoonCircuitHackerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	if (m_nEnteredTurn != GetGame()->GetGameTurnNumber())
		DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMoonfolkPuzzlemakerCard::CMoonfolkPuzzlemakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Moonfolk Puzzlemaker"), CardType::_ArtifactCreature, CREATURE_TYPE2(Moonfolk, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(4))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever this creature becomes tapped, scry 1.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
						   CWhenSelfOrientationChanged::EventCallback,
						   &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMoonfolkPuzzlemakerCard::BeforeScry));
	AddAbility(cpAbility.GetPointer());
}

bool CMoonfolkPuzzlemakerCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMoonsnareSpecialistCard::CMoonsnareSpecialistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Moonsnare Specialist"), CardType::Creature, CREATURE_TYPE2(Human, Ninja), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Ninjutsu {2}{U}
	AddNinjutsu(this, _T("2") BLUE_MANA_TEXT);

	// When this creature enters, return up to one target creature to its owner's hand.
	AddEnterTargetTrigger(this, &CMoonsnareSpecialistCard::BeforeReturn, false, Characteristic::Negative)->SetSubjectCount(0, 1);
}

bool CMoonsnareSpecialistCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CNetworkDisruptorCard::CNetworkDisruptorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Network Disruptor"), CardType::_ArtifactCreature, CREATURE_TYPE2(Moonfolk, Rogue), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, tap target permanent.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CNetworkDisruptorCard::BeforeTap, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
}

bool CNetworkDisruptorCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CProsperousThiefCard::CProsperousThiefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Prosperous Thief"), CardType::Creature, CREATURE_TYPE2(Human, Ninja), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
	, m_nTurn(-1)
	, m_nStep(0)
{
	// Ninjutsu {1}{U}
	AddNinjutsu(this, _T("1") BLUE_MANA_TEXT);

	// Whenever one or more Ninja or Rogue creatures you control deal combat damage to a player, create a Treasure token. (the context
	// lets only the first one of each combat damage step through, as Storm the Vault)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE2(Ninja, Rogue), false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CProsperousThiefCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CProsperousThiefCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());
}

bool CProsperousThiefCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	int nStep = reinterpret_cast<int>(GetGame()->GetCurrentNode());
	if (m_nTurn == GetGame()->GetGameTurnNumber() && m_nStep == nStep)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	m_nStep = nStep;
	return true;
}

bool CProsperousThiefCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CReplicationSpecialistCard::CReplicationSpecialistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Replication Specialist"), CardType::Creature, CREATURE_TYPE2(Moonfolk, Artificer), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(4))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever a nontoken artifact you control enters, you may pay {1}{U}. If you do, create a token that's a copy of that artifact.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AndCardComparer(
		new CardTypeComparer(CardType::Artifact, false), new NegateCardComparer(new CardTypeComparer(CardType::Token, false))));
	cpAbility->SetResolutionCost(_T("1") BLUE_MANA_TEXT);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CReplicationSpecialistCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReplicationSpecialistCard::BeforeCopy));
	AddAbility(cpAbility.GetPointer());
}

bool CReplicationSpecialistCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	triggerContext.nValue1 = (DWORD)pCard;
	return pCard != NULL;
}

bool CReplicationSpecialistCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCard = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCopyModifier(GetGame(), this).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CSaibaTrespassersCard::CSaibaTrespassersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Saiba Trespassers"), CardType::_ArtifactCreature, CREATURE_TYPE2(Moonfolk, Rogue), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(5))
{
	// Channel - {3}{U}, Discard this card: Tap up to two target creatures you don't control. Those creatures don't untap during their
	// controller's next untap step.
	CActivatedAbility<CTargetSpell>* pChannel = AddTargetChannelAbility(this, _T("3") BLUE_MANA_TEXT, new AnyCreatureComparer,
		Characteristic::Negative,
		_T("Channel - {3}{U}, Discard this card: Tap up to two target creatures you don't control. They don't untap during their controller's next untap step. Activates"),
		&CSaibaTrespassersCard::BeforeTap);
	pChannel->GetTargeting()->SetSubjectCount(0, 2);
	pChannel->GetTargeting()->SetIncludeNonControllerCardsOnly();
}

bool CSaibaTrespassersCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetActionCardTargets(pAction, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		TapAndSkipUntap(creatures.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CSkyswimmerKoiCard::CSkyswimmerKoiCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skyswimmer Koi"), CardType::Creature, CREATURE_TYPE(Fish), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever an artifact you control enters, you may draw a card. If you do, discard a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkyswimmerKoiCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CSkyswimmerKoiCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTameshiRealityArchitectCard::CTameshiRealityArchitectCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tameshi, Reality Architect"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Moonfolk, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
	, m_nTurn(-1)
{
	// Whenever one or more noncreature permanents are returned to hand, draw a card. This ability triggers only once each turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Hand));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTameshiRealityArchitectCard::SetReturnContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTameshiRealityArchitectCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// {X}{W}, Return a land you control to its owner's hand: Return target artifact or enchantment card with mana value X or less from
	// your graveyard to the battlefield. Activate only as a sorcery.
	// Partial: the mana value is checked as the ability resolves.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, WHITE_MANA_TEXT,
				new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), FALSE));
		cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		cpAbility->GetCost().AddReturnFromPlayCardCost(1, CCardFilter::GetFilter(_T("lands")));
		cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("{X}{W}, Return a land you control to its owner's hand: Return target artifact or enchantment card with mana value X or less from your graveyard to the battlefield. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTameshiRealityArchitectCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTameshiRealityArchitectCard::SetReturnContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this || m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CTameshiRealityArchitectCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CTameshiRealityArchitectCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard && (int)pCard->GetConvertedManaCost() <= GetX(pAction))
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CThousandFacedShadowCard::CThousandFacedShadowCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thousand-Faced Shadow"), CardType::Creature, CREATURE_TYPE2(Human, Ninja), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
{
	// Ninjutsu {2}{U}{U}
	AddNinjutsu(this, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT);

	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters from your hand, if it's attacking, create a token that's a copy of another target attacking
	// creature. The token enters tapped and attacking.
	// Partial: the token enters tapped, but not attacking (a token can't enter attacking).
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AndCardComparer(
		new AttackingCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))));
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CThousandFacedShadowCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThousandFacedShadowCard::BeforeCopy));
	AddAbility(cpAbility.GetPointer());
}

bool CThousandFacedShadowCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pFromZone && pFromZone->GetZoneId() == ZoneId::Hand && IsAttacking();
}

bool CThousandFacedShadowCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCountedCardContainer tokens;
	CCardCopyModifier(GetGame(), this, NULL, NULL, &tokens).ApplyTo(pCard);
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
// The modified creatures the controller of the card controls (for CCountReduction)
static int CountYourModifiedCreatures(CCard* pCard)
{
	return pCard->GetController() ? CountModifiedCreatures(pCard->GetController()) : 0;
}

//____________________________________________________________________________
//
CAsariCaptainCard::CAsariCaptainCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Asari Captain"), CardType::Creature, CREATURE_TYPE2(Human, Samurai), nID,
		_T("3") RED_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(3))
	, m_Alone(this)
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever a Samurai or Warrior you control attacks alone, it gets +1/+0 until end of turn for each Samurai or Warrior you
	// control.
	m_Alone.AddTrigger(CAbility::ResolutionStartedCallback(this, &CAsariCaptainCard::BeforePump), FALSE);
}

bool CAsariCaptainCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCreature = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return true;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	int nCount = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE2(Samurai, Warrior), false)(creatures.GetAt(i)))
			++nCount;
	if (nCount > 0)
		PumpCreature(pCreature, nCount, 0);
	return true;
}

//____________________________________________________________________________
//
CAutomatedArtificerCard::CAutomatedArtificerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Automated Artificer"), CardType::_ArtifactCreature, CREATURE_TYPE(Artificer), nID,
		_T("2"), Power(1), Life(3))
{
	// {T}: Add {C}. Spend this mana only to activate an ability or cast an artifact spell.
	// Partial: the mana has no restriction.
	AddColorlessManaAbility(this);
}

//____________________________________________________________________________
//
CCircuitMenderCard::CCircuitMenderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Circuit Mender"), CardType::_ArtifactCreature, CREATURE_TYPE(Insect), nID,
		_T("3"), Power(2), Life(3))
{
	// When this creature enters, you gain 2 life.
	AddEnterTrigger(this, &CCircuitMenderCard::BeforeGainLife);
	// When this creature leaves the battlefield, draw a card.
	AddLeaveTrigger(this, &CCircuitMenderCard::BeforeDraw);
}

bool CCircuitMenderCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

bool CCircuitMenderCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CColossalSkyturtleCard::CColossalSkyturtleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Colossal Skyturtle"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Turtle), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(5))
	, m_Ward(this)
{
	// Flying, ward {2}
	GetCreatureKeyword()->AddFlying(FALSE);
	m_Ward.SetManaCost(_T("2"));

	// Channel - {2}{G}, Discard this card: Return target card from your graveyard to your hand.
	CActivatedAbility<CTargetSpell>* pChannel = AddTargetChannelAbility(this, _T("2") GREEN_MANA_TEXT, new TrueCardComparer,
		Characteristic::Positive, _T("Channel - {2}{G}, Discard this card: Return target card from your graveyard to your hand. Activates"),
		&CColossalSkyturtleCard::BeforeReturnCard);
	pChannel->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	pChannel->GetTargeting()->SetIncludeControllerCardsOnly();

	// Channel - {1}{U}, Discard this card: Return target creature to its owner's hand.
	AddTargetChannelAbility(this, _T("1") BLUE_MANA_TEXT, new AnyCreatureComparer, Characteristic::Negative,
		_T("Channel - {1}{U}, Discard this card: Return target creature to its owner's hand. Activates"),
		&CColossalSkyturtleCard::BeforeBounce);
}

bool CColossalSkyturtleCard::BeforeReturnCard(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

bool CColossalSkyturtleCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CDramatistsPuppetCard::CDramatistsPuppetCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dramatist's Puppet"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("4"), Power(2), Life(4))
{
	// When this creature enters, for each kind of counter on target permanent, put another counter of that kind on it or remove one
	// from it.
	// Partial: a counter of each kind is always put (as proliferate).
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CDramatistsPuppetCard::BeforeCounters, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
}

bool CDramatistsPuppetCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	std::vector<CString> kinds;
	pCard->GetCounterContainer()->ForEachCounter([&](Counter* pCounter) {
		if (pCounter->GetCount() > 0)
			kinds.push_back(pCounter->GetFullName());
	});
	for (size_t i = 0; i < kinds.size(); ++i)
		CCardCounterModifier(kinds[i], +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CEnthusiasticMechanautCard::CEnthusiasticMechanautCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Enthusiastic Mechanaut"), CardType::_ArtifactCreature, CREATURE_TYPE2(Goblin, Artificer), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Artifact spells you cast cost {1} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this, new CardTypeComparer(CardType::Artifact, false), _T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGloomshriekerCard::CGloomshriekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gloomshrieker"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Cat, Beast), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(1))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, return target permanent card from your graveyard to your hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGloomshriekerCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Permanent, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();

	// If this creature would die, exile it instead. (the replacement is given as it enters, without the stack, as Lava Coil)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGloomshriekerCard::SetExileContext));
	AddAbility(cpAbility.GetPointer());
}

bool CGloomshriekerCard::SetExileContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CReplacementKeywordModifier pModifier;
	pModifier.GetModifier().SetOneTurnOnly(FALSE);
	pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	pModifier.ApplyTo(const_cast<CGloomshriekerCard*>(this));
	return false;
}

bool CGloomshriekerCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CGreasefangOkibaBossCard::CGreasefangOkibaBossCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Greasefang, Okiba Boss"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Rat, Pilot), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(3))
{
	// At the beginning of combat on your turn, return target Vehicle card from your graveyard to the battlefield. It gains haste.
	// Return it to its owner's hand at the beginning of your next end step.
	// Partial: the Vehicle doesn't gain haste (it isn't a creature until it's crewed).
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new VehicleComparer);
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGreasefangOkibaBossCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CGreasefangOkibaBossCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CScheduledCardModifier pReturn = CScheduledCardModifier(GetGame(),
		new CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others),
		TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
	pReturn.ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CIronApprenticeCard::CIronApprenticeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Iron Apprentice"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("1"), Power(0), Life(0))
{
	// This creature enters with a +1/+1 counter on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// (keeps its counters as they change: they're removed before it dies; as The Ozolith)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CIronApprenticeCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, if it had counters on it, put those counters on target creature you control.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
									 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CIronApprenticeCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIronApprenticeCard::BeforeCounters));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CIronApprenticeCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	LPCTSTR name, int old, int n_value)
{
	if (pFromCard == this && GetZoneId() == ZoneId::Battlefield)
		m_Counters[CString(name)] = n_value;
	return false;
}

bool CIronApprenticeCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	for (std::map<CString, int>::const_iterator it = m_Counters.begin(); it != m_Counters.end(); ++it)
		if (it->second > 0)
			return true;
	return false;
}

bool CIronApprenticeCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		for (std::map<CString, int>::const_iterator it = m_Counters.begin(); it != m_Counters.end(); ++it)
			if (it->second > 0)
				CCardCounterModifier(it->first, it->second).ApplyTo(pCard);
	m_Counters.clear();
	return false;
}

//____________________________________________________________________________
//
CJukaiNaturalistCard::CJukaiNaturalistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jukai Naturalist"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Human, Monk), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Enchantment spells you cast cost {1} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this, new CardTypeComparer(CardType::_Enchantment, false), _T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CNaomiPillarofOrderCard::CNaomiPillarofOrderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Naomi, Pillar of Order"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Advisor), nID,
		_T("3") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Whenever Naomi enters or attacks, if you control an artifact and an enchantment, create a 2/2 white Samurai creature token with
	// vigilance.
	AddEnterIfTrigger(this, &CNaomiPillarofOrderCard::SetEnterContext, &CNaomiPillarofOrderCard::BeforeSamurai);
	AddSelfAttackTrigger(this, &CNaomiPillarofOrderCard::BeforeSamurai);
}

bool CNaomiPillarofOrderCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetController() && ControlsArtifactAndEnchantment(GetController());
}

bool CNaomiPillarofOrderCard::BeforeSamurai(CAbilityAction* pAction)
{
	if (ControlsArtifactAndEnchantment(pAction->GetController()))
		CreateTokens(GetGame(), pAction->GetController(), SAMURAI_A_TOKEN_NAME, SAMURAI_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CPapercraftDecoyCard::CPapercraftDecoyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Papercraft Decoy"), CardType::_ArtifactCreature, CREATURE_TYPE(Frog), nID,
		_T("2"), Power(2), Life(1))
{
	// When this creature leaves the battlefield, you may pay {2}. If you do, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("2"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPapercraftDecoyCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CPapercraftDecoyCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CPatchworkAutomatonCard::CPatchworkAutomatonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Patchwork Automaton"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("2"), Power(1), Life(1))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// Whenever you cast an artifact spell, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPatchworkAutomatonCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CPatchworkAutomatonCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this);
	return true;
}

//____________________________________________________________________________
//
CRaiyuuStormsEdgeCard::CRaiyuuStormsEdgeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Raiyuu, Storm's Edge"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Samurai), nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
	, m_Alone(this)
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// Whenever a Samurai or Warrior you control attacks alone, untap it. If it's the first combat phase of the turn, there is an
	// additional combat phase after this phase.
	// Partial: there's no additional combat phase.
	m_Alone.AddTrigger(CAbility::ResolutionStartedCallback(this, &CRaiyuuStormsEdgeCard::BeforeUntap), FALSE);
}

bool CRaiyuuStormsEdgeCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pCreature = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CReitoSentinelCard::CReitoSentinelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reito Sentinel"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("3"), Power(3), Life(3))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// When this creature enters, target player mills three cards.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CReitoSentinelCard::BeforeMill, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);

	// {3}: Put target card from a graveyard on the bottom of its owner's library.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3"), new TrueCardComparer, FALSE));
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("{3}: Put target card from a graveyard on the bottom of its owner's library. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReitoSentinelCard::BeforeBottom));
	AddAbility(cpAbility.GetPointer());
}

bool CReitoSentinelCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 3);
	return false;
}

bool CReitoSentinelCard::BeforeBottom(CAbilityAction* pAction)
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
CRisonaAsariCommanderCard::CRisonaAsariCommanderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Risona, Asari Commander"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Samurai), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever Risona deals combat damage to a player, if it doesn't have an indestructible counter on it, put an indestructible
	// counter on it.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback,
							   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRisonaAsariCommanderCard::SetCounterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRisonaAsariCommanderCard::BeforeAddCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever combat damage is dealt to you, remove an indestructible counter from Risona.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback,
							   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRisonaAsariCommanderCard::SetDamageToYouContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRisonaAsariCommanderCard::BeforeRemoveCounter));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRisonaAsariCommanderCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	const Counter* pCounter = GetCounterContainer()->GetCounter(INDESTRUCTIBLE_COUNTER);
	return !pCounter || pCounter->GetCount() <= 0;
}

bool CRisonaAsariCommanderCard::BeforeAddCounter(CAbilityAction* pAction)
{
	const Counter* pCounter = GetCounterContainer()->GetCounter(INDESTRUCTIBLE_COUNTER);
	if (GetZoneId() == ZoneId::Battlefield && (!pCounter || pCounter->GetCount() <= 0))
		CCardCounterModifier(INDESTRUCTIBLE_COUNTER, +1).ApplyTo(this);
	return true;
}

bool CRisonaAsariCommanderCard::SetDamageToYouContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	const Counter* pCounter = GetCounterContainer()->GetCounter(INDESTRUCTIBLE_COUNTER);
	return pToPlayer && pToPlayer == GetController() && pCounter && pCounter->GetCount() > 0;
}

bool CRisonaAsariCommanderCard::BeforeRemoveCounter(CAbilityAction* pAction)
{
	const Counter* pCounter = GetCounterContainer()->GetCounter(INDESTRUCTIBLE_COUNTER);
	if (GetZoneId() == ZoneId::Battlefield && pCounter && pCounter->GetCount() > 0)
		CCardCounterModifier(INDESTRUCTIBLE_COUNTER, -1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CRunawayTrashBotCard::CRunawayTrashBotCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Runaway Trash-Bot"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("3"), Power(0), Life(4))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// This creature gets +1/+0 for each artifact and/or enchantment card in your graveyard.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Graveyard,
			new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false)));
	cpAbility->SetChangePowerOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CSatsukitheLivingLoreCard::CSatsukitheLivingLoreCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Satsuki, the Living Lore"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Druid), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(1), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSatsukitheLivingLoreCard::OnSelected))
{
	// {T}: Put a lore counter on each Saga you control. Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("{T}: Put a lore counter on each Saga you control. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSatsukitheLivingLoreCard::BeforeLore));
		AddAbility(cpAbility.GetPointer());
	}

	// When Satsuki dies, choose up to one - Return target Saga or enchantment creature you control to its owner's hand; or return
	// target Saga card from your graveyard to your hand.
	// Partial: the mode and the card are chosen as the ability resolves.
	AddDiesTrigger(this, &CSatsukitheLivingLoreCard::BeforeDies);
}

bool CSatsukitheLivingLoreCard::BeforeLore(CAbilityAction* pAction)
{
	CCountedCardContainer sagas;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (CSagaSupport::Find(pBattlefield->GetAt(i)))
			sagas.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < sagas.GetSize(); ++i)
		if (sagas.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CSagaSupport::Find(sagas.GetAt(i))->AddLoreCounters(1);
	return true;
}

bool CSatsukitheLivingLoreCard::BeforeDies(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!CSagaSupport::Find(pCard) && !(pCard->GetCardType().IsCreature() && pCard->GetCardType().IsEnchantment()))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s to its owner's hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (!CSagaSupport::Find(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s from your graveyard to your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CSatsukitheLivingLoreCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (!pCard)
			continue;
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
		else if (pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CSearchlightCompanionCard::CSearchlightCompanionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Searchlight Companion"), CardType::_ArtifactCreature, CREATURE_TYPE(Drone), nID,
		_T("3"), Power(1), Life(1))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, create a 1/1 colorless Spirit creature token.
	AddEnterTrigger(this, &CSearchlightCompanionCard::BeforeSpirit);
}

bool CSearchlightCompanionCard::BeforeSpirit(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_V_TOKEN_NAME, SPIRIT_V_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CShrineStewardCard::CShrineStewardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shrine Steward"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("5"), Power(3), Life(2))
	, m_AuraShrineFilter(_T("an Aura or Shrine card"), _T("Aura or Shrine cards"),
		new CardTypeComparer(CardType::_Aura | CardType::Shrine, false))
{
	// When this creature enters, you may search your library for an Aura or Shrine card, reveal it, put it into your hand, then
	// shuffle.
	AddEnterTrigger(this, &CShrineStewardCard::BeforeSearch, true);
}

bool CShrineStewardCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_AuraShrineFilter);
	return true;
}

//____________________________________________________________________________
//
CSilverFurMasterCard::CSilverFurMasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Silver-Fur Master"), CardType::Creature, CREATURE_TYPE2(Rat, Ninja), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Ninjutsu {U}{B}
	AddNinjutsu(this, BLUE_MANA_TEXT BLACK_MANA_TEXT);

	// Ninjutsu abilities you activate cost {1} less to activate.
	// Not implemented: there's no cost reduction for abilities.

	// Other Ninja and Rogue creatures you control get +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE2(Ninja, Rogue), false),
				new NegateCardComparer(new SpecificCardComparer(this))),
			Power(+1), Life(+1)));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CTowashiGuideBotCard::CTowashiGuideBotCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Towashi Guide-Bot"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("4"), Power(2), Life(1))
{
	// When this creature enters, put a +1/+1 counter on target creature you control.
	AddEnterTargetTrigger(this, &CTowashiGuideBotCard::BeforeCounter, false, Characteristic::Positive)->SetIncludeControllerCardsOnly();

	// {4}, {T}: Draw a card. This ability costs {1} less to activate for each modified creature you control. (one version for each
	// reduction, as Ghalta)
	for (int k = 0; k <= 4; ++k)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, (LPCTSTR)MakeCost(4 - k, _T(""))));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("{4}, {T}: Draw a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTowashiGuideBotCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
		m_Reductions.push_back(CCountReduction(this, &CountYourModifiedCreatures, k, k == 4));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(cpAbility.GetPointer(), CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		cpAbility->Add(cpTrait.GetPointer());
	}
}

bool CTowashiGuideBotCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard);
	return false;
}

bool CTowashiGuideBotCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CWalkingSkyscraperCard::CWalkingSkyscraperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Walking Skyscraper"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("8"), Power(8), Life(8))
{
	// This spell costs {1} less to cast for each modified creature you control. (as the affinity of Throne of Eldraine)
	AddCountReductionSpells(this, m_Reductions, 8, _T(""), 1, &CountYourModifiedCreatures);

	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// This creature has hexproof as long as it's untapped.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new NegateCardComparer(new TappedComparer)),
			Power(+0), Life(+0)));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
