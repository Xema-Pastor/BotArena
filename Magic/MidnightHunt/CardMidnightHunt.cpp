#include "stdafx.h"
#include "CardMidnightHunt.h"

#define new DEBUG_NEW

#define DEFINE_CARD(C)	\
	if (!_tcslen(strCardName))	\
	{ cardClassNames.push_back(_T(#C)); }	\
	else	\
	if (!_tcsicmp(strCardName, _T(#C))) { cpCard = counted_ptr<CCard>(new C(pGame, uID)); break; }

//____________________________________________________________________________
//
// Helpers (from Ixalan, see no_vale/PATRONES_MOTOR.md)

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
// Helpers (Innistrad: Midnight Hunt)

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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CDesertedBeachCard);
		DEFINE_CARD(CHauntedRidgeCard);
		DEFINE_CARD(COvergrownFarmlandCard);
		DEFINE_CARD(CRockfallValeCard);
		DEFINE_CARD(CShipwreckMarshCard);
		DEFINE_CARD(CArlinnthePacksHopeCard);
		DEFINE_CARD(CArlinntheMoonsFuryCard);
		DEFINE_CARD(CTeferiWhoSlowstheSunsetCard);
		DEFINE_CARD(CWrennandSevenCard);
		DEFINE_CARD(CBorrowedTimeCard);
		DEFINE_CARD(CCandletrapCard);
		DEFINE_CARD(CCatharsCallCard);
		DEFINE_CARD(CCurseofShakenFaithCard);
		DEFINE_CARD(CCurseofSilenceCard);
		DEFINE_CARD(CCurseofSurveillanceCard);
		DEFINE_CARD(CGhoulishProcessionCard);
		DEFINE_CARD(CGraftedIdentityCard);
		DEFINE_CARD(CHowloftheHuntCard);
		DEFINE_CARD(CLockedintheCemeteryCard);
		DEFINE_CARD(CNecrosynthesisCard);
		DEFINE_CARD(COminousRoostCard);
		DEFINE_CARD(CSigardasSplendorCard);
		DEFINE_CARD(CTheMeathookMassacreCard);
		DEFINE_CARD(CUnnaturalGrowthCard);
		DEFINE_CARD(CBrambleArmorCard);
		DEFINE_CARD(CGeistflameReservoirCard);
		DEFINE_CARD(CHedgewitchsMaskCard);
		DEFINE_CARD(CJackoLanternCard);
		DEFINE_CARD(CMaskofGriselbrandCard);
		DEFINE_CARD(CMoonsilverKeyCard);
		DEFINE_CARD(CMysteriousTomeCard);
		DEFINE_CARD(CChillingChronicleCard);
		DEFINE_CARD(CSilverBoltCard);
		DEFINE_CARD(CStuffedBearCard);
		DEFINE_CARD(CTheCelestusCard);
		DEFINE_CARD(CAbandonthePostCard);
		DEFINE_CARD(CAngelfireIgnitionCard);
		DEFINE_CARD(CBurnDowntheHouseCard);
		DEFINE_CARD(CCantStayAwayCard);
		DEFINE_CARD(CCrawlfromtheCellarCard);
		DEFINE_CARD(CCroakingCounterpartCard);
		DEFINE_CARD(CDiregrafRebirthCard);
		DEFINE_CARD(CDireStrainRampageCard);
		DEFINE_CARD(CDryadsRevivalCard);
		DEFINE_CARD(CEatenAliveCard);
		DEFINE_CARD(CFoulPlayCard);
		DEFINE_CARD(CGhoulcallersHarvestCard);
		DEFINE_CARD(CHallowedRespiteCard);
		DEFINE_CARD(CHomesteadCourageCard);
		DEFINE_CARD(CHungryforMoreCard);
		DEFINE_CARD(CJointheDanceCard);
		DEFINE_CARD(CLightUptheNightCard);
		DEFINE_CARD(CNoWayOutCard);
		DEFINE_CARD(CPacksBetrayalCard);
		DEFINE_CARD(CPathtotheFestivalCard);
		DEFINE_CARD(CRiseoftheAntsCard);
		DEFINE_CARD(CRiteofOblivionCard);
		DEFINE_CARD(CSeizetheStormCard);
		DEFINE_CARD(CShadowbeastSightingCard);
		DEFINE_CARD(CStormtheFestivalCard);
		DEFINE_CARD(CSunsetRevelryCard);
		DEFINE_CARD(CTappingattheWindowCard);
		DEFINE_CARD(CUnnaturalMoonriseCard);
		DEFINE_CARD(CVanquishtheHordeCard);
		DEFINE_CARD(CVivisectionCard);
		DEFINE_CARD(CWaketoSlaughterCard);
		DEFINE_CARD(CWinterthornBlessingCard);
		DEFINE_CARD(CArcaneInfusionCard);
		DEFINE_CARD(CBlessedDefianceCard);
		DEFINE_CARD(CBloodlineCullingCard);
		DEFINE_CARD(CBloodPactCard);
		DEFINE_CARD(CBurntheAccursedCard);
		DEFINE_CARD(CCatharticPyreCard);
		DEFINE_CARD(CConsiderCard);
		DEFINE_CARD(CCorpseCobbleCard);
		DEFINE_CARD(CDefendtheCelestusCard);
		DEFINE_CARD(CDefenestrateCard);
		DEFINE_CARD(CDuelforDominanceCard);
		DEFINE_CARD(CElectricRevelationCard);
		DEFINE_CARD(CFadingHopeCard);
		DEFINE_CARD(CFaithfulMendingCard);
		DEFINE_CARD(CFatefulAbsenceCard);
		DEFINE_CARD(CFlareofFaithCard);
		DEFINE_CARD(CFliptheSwitchCard);
		DEFINE_CARD(CGeistwaveCard);
		DEFINE_CARD(CInfernalGraspCard);
		DEFINE_CARD(CLunarFrenzyCard);
		DEFINE_CARD(CMemoryDelugeCard);
		DEFINE_CARD(CMightoftheOldWaysCard);
		DEFINE_CARD(CMoonragersSlashCard);
		DEFINE_CARD(CNeonatesRushCard);
		DEFINE_CARD(COliviasMidnightAmbushCard);
		DEFINE_CARD(COtherworldlyGazeCard);
		DEFINE_CARD(CPlaywithFireCard);
		DEFINE_CARD(CRazetheEffigyCard);
		DEFINE_CARD(CRevengeoftheDrownedCard);
		DEFINE_CARD(CRiteofHarmonyCard);
		DEFINE_CARD(CRitualofHopeCard);
		DEFINE_CARD(CRottenReunionCard);
		DEFINE_CARD(CSacredFireCard);
		DEFINE_CARD(CSecretsoftheKeyCard);
		DEFINE_CARD(CStartleCard);
		DEFINE_CARD(CStolenVitalityCard);
		DEFINE_CARD(CSungoldBarrageCard);
		DEFINE_CARD(CThrabenExorcismCard);
		DEFINE_CARD(CTurntheEarthCard);
		DEFINE_CARD(CAdelineResplendentCatharCard);
		DEFINE_CARD(CAmbitiousFarmhandCard);
		DEFINE_CARD(CSeasonedCatharCard);
		DEFINE_CARD(CBelovedBeggarCard);
		DEFINE_CARD(CGenerousSoulCard);
		DEFINE_CARD(CBereavedSurvivorCard);
		DEFINE_CARD(CDauntlessAvengerCard);
		DEFINE_CARD(CBrutalCatharCard);
		DEFINE_CARD(CMoonrageBruteCard);
		DEFINE_CARD(CCandlegroveWitchCard);
		DEFINE_CARD(CCatharCommandoCard);
		DEFINE_CARD(CCelestusSanctifierCard);
		DEFINE_CARD(CChaplainofAlmsCard);
		DEFINE_CARD(CChapelShieldgeistCard);
		DEFINE_CARD(CClarionCatharsCard);
		DEFINE_CARD(CDuelcraftTrainerCard);
		DEFINE_CARD(CGavonyDawnguardCard);
		DEFINE_CARD(CGavonySilversmithCard);
		DEFINE_CARD(CGavonyTrapperCard);
		DEFINE_CARD(CIntrepidAdversaryCard);
		DEFINE_CARD(CLoyalGryffCard);
		DEFINE_CARD(CLunarchVeteranCard);
		DEFINE_CARD(CLuminousPhantomCard);
		DEFINE_CARD(CMourningPatrolCard);
		DEFINE_CARD(CMorningApparitionCard);
		DEFINE_CARD(COdricsOutriderCard);
		DEFINE_CARD(CRitualGuardianCard);
		DEFINE_CARD(CSearchPartyCaptainCard);
		DEFINE_CARD(CSigardianSaviorCard);
		DEFINE_CARD(CSoulGuideGryffCard);
		DEFINE_CARD(CSungoldSentinelCard);
		DEFINE_CARD(CUnrulyMobCard);
		DEFINE_CARD(CBirdAdmirerCard);
		DEFINE_CARD(CWingShredderCard);
		DEFINE_CARD(CBoundingWolfCard);
		DEFINE_CARD(CBriarbridgeTrackerCard);
		DEFINE_CARD(CBroodWeaverCard);
		DEFINE_CARD(CBurlyBreakerCard);
		DEFINE_CARD(CDireStrainDemolisherCard);
		DEFINE_CARD(CCandlelitCavalryCard);
		DEFINE_CARD(CContortionistTroupeCard);
		DEFINE_CARD(CDawnhartMentorCard);
		DEFINE_CARD(CDawnhartRejuvenatorCard);
		DEFINE_CARD(CDeathbonnetSproutCard);
		DEFINE_CARD(CDeathbonnetHulkCard);
		DEFINE_CARD(CEccentricFarmerCard);
		DEFINE_CARD(CHarvesttideSentryCard);
		DEFINE_CARD(CHoundTamerCard);
		DEFINE_CARD(CUntamedPupCard);
		DEFINE_CARD(COutlandLiberatorCard);
		DEFINE_CARD(CFrenziedTrapbreakerCard);
		DEFINE_CARD(CPestilentWolfCard);
		DEFINE_CARD(CPrimalAdversaryCard);
		DEFINE_CARD(CSaryththeVipersFangCard);
		DEFINE_CARD(CSnarlingWolfCard);
		DEFINE_CARD(CTimberlandGuideCard);
		DEFINE_CARD(CTirelessHaulerCard);
		DEFINE_CARD(CDireStrainBrawlerCard);
		DEFINE_CARD(CTovolarsHuntmasterCard);
		DEFINE_CARD(CTovolarsPackleaderCard);
		DEFINE_CARD(CWillowGeistCard);
		DEFINE_CARD(CArdentElementalistCard);
		DEFINE_CARD(CBloodthirstyAdversaryCard);
		DEFINE_CARD(CBrimstoneVandalCard);
		DEFINE_CARD(CFalkenrathPerforatorCard);
		DEFINE_CARD(CFalkenrathPitFighterCard);
		DEFINE_CARD(CFamishedForagersCard);
		DEFINE_CARD(CFangbladeBrigandCard);
		DEFINE_CARD(CFangbladeEvisceratorCard);
		DEFINE_CARD(CFestivalCrasherCard);
		DEFINE_CARD(CFlameChannelerCard);
		DEFINE_CARD(CEmbodimentofFlameCard);
		DEFINE_CARD(CHarvesttideInfiltratorCard);
		DEFINE_CARD(CHarvesttideAssailantCard);
		DEFINE_CARD(CLambholtHarrierCard);
		DEFINE_CARD(CMoonveilRegentCard);
		DEFINE_CARD(CMountedDreadknightCard);
		DEFINE_CARD(CObsessiveAstronomerCard);
		DEFINE_CARD(CPurifyingDragonCard);
		DEFINE_CARD(CRecklessStormseekerCard);
		DEFINE_CARD(CStormChargedSlasherCard);
		DEFINE_CARD(CSmolderingEggCard);
		DEFINE_CARD(CAshmouthDragonCard);
		DEFINE_CARD(CSpellrunePainterCard);
		DEFINE_CARD(CSpellruneHowlerCard);
		DEFINE_CARD(CSunstreakPhoenixCard);
		DEFINE_CARD(CTavernRuffianCard);
		DEFINE_CARD(CTavernSmasherCard);
		DEFINE_CARD(CVillageWatchCard);
		DEFINE_CARD(CVillageReaversCard);
		DEFINE_CARD(CVoldarenAmbusherCard);
		DEFINE_CARD(CVoldarenStingerCard);
		DEFINE_CARD(CArrogantOutlawCard);
		DEFINE_CARD(CBanebladeScoundrelCard);
		DEFINE_CARD(CBaneclawMarauderCard);
		DEFINE_CARD(CBatWhispererCard);
		DEFINE_CARD(CBloodtitheCollectorCard);
		DEFINE_CARD(CChampionofthePerishedCard);
		DEFINE_CARD(CCovertCutpurseCard);
		DEFINE_CARD(CCovetousGeistCard);
		DEFINE_CARD(CDiregrafHordeCard);
		DEFINE_CARD(CDreadhoundCard);
		DEFINE_CARD(CEcstaticAwakenerCard);
		DEFINE_CARD(CAwokenDemonCard);
		DEFINE_CARD(CGraveyardTrespasserCard);
		DEFINE_CARD(CGraveyardGluttonCard);
		DEFINE_CARD(CHobblingZombieCard);
		DEFINE_CARD(CJadarGhoulcallerofNephaliaCard);
		DEFINE_CARD(CJerrenCorruptedBishopCard);
		DEFINE_CARD(COrmendahltheCorrupterCard);
		DEFINE_CARD(CLordoftheForsakenCard);
		DEFINE_CARD(CMorbidOpportunistCard);
		DEFINE_CARD(CMorkrutBehemothCard);
		DEFINE_CARD(CNoviceOccultistCard);
		DEFINE_CARD(CShadyTravelerCard);
		DEFINE_CARD(CStalkingPredatorCard);
		DEFINE_CARD(CSiegeZombieCard);
		DEFINE_CARD(CSlaughterSpecialistCard);
		DEFINE_CARD(CStromkirkBloodthiefCard);
		DEFINE_CARD(CTaintedAdversaryCard);
		DEFINE_CARD(CBaithookAnglerCard);
		DEFINE_CARD(CHookHauntDrifterCard);
		DEFINE_CARD(CComponentCollectorCard);
		DEFINE_CARD(CCovetousCastawayCard);
		DEFINE_CARD(CGhostlyCastigatorCard);
		DEFINE_CARD(CDrownyardAmalgamCard);
		DEFINE_CARD(CFalconAbominationCard);
		DEFINE_CARD(CFirmamentSageCard);
		DEFINE_CARD(CGaledrifterCard);
		DEFINE_CARD(CWaildrifterCard);
		DEFINE_CARD(CLarderZombieCard);
		DEFINE_CARD(CMalevolentHermitCard);
		DEFINE_CARD(CBenevolentGeistCard);
		DEFINE_CARD(CNebelgastIntruderCard);
		DEFINE_CARD(COrganHoarderCard);
		DEFINE_CARD(COverwhelmedArchivistCard);
		DEFINE_CARD(CArchiveHauntCard);
		DEFINE_CARD(CPatricianGeistCard);
		DEFINE_CARD(CPhantomCarriageCard);
		DEFINE_CARD(CShipwreckSiftersCard);
		DEFINE_CARD(CSkaabWranglerCard);
		DEFINE_CARD(CSpectralAdversaryCard);
		DEFINE_CARD(CSuspiciousStowawayCard);
		DEFINE_CARD(CSeafaringWerewolfCard);
		DEFINE_CARD(CTriskaidekaphileCard);
		DEFINE_CARD(CUnblinkingObserverCard);
		DEFINE_CARD(CBladestitchedSkaabCard);
		DEFINE_CARD(CCrossroadsCandleguideCard);
		DEFINE_CARD(CDawnhartWardensCard);
		DEFINE_CARD(CDennickPiousApprenticeCard);
		DEFINE_CARD(CDennickPiousApparitionCard);
		DEFINE_CARD(CDevotedGrafkeeperCard);
		DEFINE_CARD(CDepartedSoulkeeperCard);
		DEFINE_CARD(CFleshtakerCard);
		DEFINE_CARD(CGrizzlyGhoulCard);
		DEFINE_CARD(CKatildaDawnhartPrimeCard);
		DEFINE_CARD(CKessigNaturalistCard);
		DEFINE_CARD(CLordoftheUlvenwaldCard);
		DEFINE_CARD(CLiesaForgottenArchangelCard);
		DEFINE_CARD(COldStickfingersCard);
		DEFINE_CARD(CRootcoilCreeperCard);
		DEFINE_CARD(CSigardaChampionofLightCard);
		DEFINE_CARD(CSlogurktheOverslimeCard);
		DEFINE_CARD(CStormSkreelixCard);
		DEFINE_CARD(CSunriseCavalierCard);
		DEFINE_CARD(CTovolarDireOverlordCard);
		DEFINE_CARD(CTovolartheMidnightScourgeCard);
		DEFINE_CARD(CVadrikAstralArchmageCard);
		DEFINE_CARD(CVampireSocialiteCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
CSlowlandBase::CSlowlandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2)
	: CNonbasicLandCard(pGame, strCardName, nID)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CSlowlandBase::OnZoneChanged))
{
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	LPCTSTR manas[] = { strMana1, strMana2 };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, manas[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
}

void CSlowlandBase::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;

	// Enters tapped unless you control two or more other lands (this land is already on the battlefield)
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield &&
		CCardFilter::GetFilter(_T("lands"))->CountIncluded(pBattlefield->GetCardContainer()) < 3)
	{
		GetOrientation()->Tap();
	}
}

//____________________________________________________________________________
//
CDesertedBeachCard::CDesertedBeachCard(CGame* pGame, UINT nID)
	: CSlowlandBase(pGame, _T("Deserted Beach"), nID, WHITE_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CHauntedRidgeCard::CHauntedRidgeCard(CGame* pGame, UINT nID)
	: CSlowlandBase(pGame, _T("Haunted Ridge"), nID, BLACK_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
COvergrownFarmlandCard::COvergrownFarmlandCard(CGame* pGame, UINT nID)
	: CSlowlandBase(pGame, _T("Overgrown Farmland"), nID, GREEN_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CRockfallValeCard::CRockfallValeCard(CGame* pGame, UINT nID)
	: CSlowlandBase(pGame, _T("Rockfall Vale"), nID, RED_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CShipwreckMarshCard::CShipwreckMarshCard(CGame* pGame, UINT nID)
	: CSlowlandBase(pGame, _T("Shipwreck Marsh"), nID, BLUE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
// The abilities of each face of a double-faced planeswalker (as Arlinn Kord in Shadows over Innistrad)
static void AddFaceTrait(CAbility* pAbility, CCard* pCard, CPlayableIfTrait::PlayableCallback callback)
{
	counted_ptr<CPlayableIfTrait> cpTrait(::CreateObject<CPlayableIfTrait>(pAbility, callback));
	pAbility->Add(cpTrait.GetPointer());
}

//____________________________________________________________________________
//
CArlinnthePacksHopeCard::CArlinnthePacksHopeCard(CGame* pGame, UINT nID)
	: CDoubleFacedPlaneswalkerCard(pGame, _T("Arlinn, the Pack's Hope"), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT,
		PlaneswalkerType::Arlinn, 4, _T("Arlinn, the Moon's Fury"))
	, m_DayNight(this)
{
	// Daybound // Nightbound (CDayNightSupport)

	// First face: Arlinn, the Pack's Hope
	{
		// +1: Until your next turn, you may cast creature spells as though they had flash, and each creature you control enters
		// with an additional +1/+1 counter on it.
		// Partial: the counter is put right after the creature enters.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("")));

		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), +1);
		cpAbility->GetResolutionModifier().CPlayerModifiers::push_back(
			new CTokenCreationModifier(GetGame(), _T("Arlinn, the Pack's Hope Effect"), 61180, 1, FALSE, ZoneId::_Effects));
		cpAbility->SetAbilityText(_T("+1: Until your next turn, you may cast creature spells as though they had flash, and each creature you control enters with an additional +1/+1 counter on it."));
		AddFaceTrait(cpAbility.GetPointer(), this, CPlayableIfTrait::PlayableCallback(this, &CDoubleFacedPlaneswalkerCard::CanPlayFirstFace));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// -3: Create two 2/2 green Wolf creature tokens.
		counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this,
				_T(""),
				_T("Wolf (K)"), 55004,
				2));

		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -3);
		AddFaceTrait(cpAbility.GetPointer(), this, CPlayableIfTrait::PlayableCallback(this, &CDoubleFacedPlaneswalkerCard::CanPlayFirstFace));
		AddAbility(cpAbility.GetPointer());
	}

	// Second face: Arlinn, the Moon's Fury
	{
		// +2: Add {R}{G}.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("")));

		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), +2);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArlinnthePacksHopeCard::BeforeAddMana));
		cpAbility->SetAbilityText(_T("+2: Add {R}{G}."));
		AddFaceTrait(cpAbility.GetPointer(), this, CPlayableIfTrait::PlayableCallback(this, &CDoubleFacedPlaneswalkerCard::CanPlaySecondFace));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// 0: Until end of turn, Arlinn becomes a 5/5 Werewolf creature with trample, indestructible, and haste.
		// (as the Gideons of Amonkhet: CIsAlsoAAbility with the ATokens token; damage to it removes loyalty counters)
		counted_ptr<CIsAlsoAAbility> cpAbility(
			::CreateObject<CIsAlsoAAbility>(this,
				_T(""),
				_T("Arlinn, the Moon's Fury (Werewolf)"), 64189));

		cpAbility->SetAbilityText(_T("0: Until end of turn, Arlinn becomes a 5/5 Werewolf creature with trample, indestructible, and haste. Activates"));
		AddFaceTrait(cpAbility.GetPointer(), this, CPlayableIfTrait::PlayableCallback(this, &CDoubleFacedPlaneswalkerCard::CanPlaySecondFace));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CArlinnthePacksHopeCard::BeforeAddMana(CAbilityAction* pAction)
{
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT GREEN_MANA_TEXT)).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CArlinntheMoonsFuryCard::CArlinntheMoonsFuryCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Arlinn, the Moon's Fury"), nID,
		_T(""),
		PlaneswalkerType::Arlinn, 0)
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CTeferiWhoSlowstheSunsetCard::CTeferiWhoSlowstheSunsetCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Teferi, Who Slows the Sunset"), nID,
		_T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT,
		PlaneswalkerType::Teferi, 4)
{
	// +1: Choose up to one target artifact, up to one target creature, and up to one target land. Untap the chosen permanents you
	// control. Tap the chosen permanents you don't control. You gain 2 life.
	// Partial: up to three target artifacts, creatures or lands (of any types).
	{
		CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, +1,
			new OrCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
				new CardTypeComparer(CardType::_Land, false)),
			FALSE, Characteristic::Neutral, &CTeferiWhoSlowstheSunsetCard::BeforeTapUntap);
		pAbility->GetTargeting()->SetSubjectCount(0, 3);
	}

	// -2: Look at the top three cards of your library. Put one of them into your hand and the rest on the bottom of your library
	// in any order.
	AddLoyaltyAbility(this, -2, _T("-2: Look at the top three cards of your library. Put one of them into your hand and the rest on the bottom of your library in any order."),
		&CTeferiWhoSlowstheSunsetCard::BeforeLook);

	// -7: You get an emblem with "Untap all permanents you control during each opponent's untap step" and "You draw a card during
	// each opponent's draw step."
	AddEmblemLoyaltyAbility(this, -7, _T("Teferi, Who Slows the Sunset Emblem"), 61181,
		_T("-7: You get an emblem with 'Untap all permanents you control during each opponent's untap step' and 'You draw a card during each opponent's draw step.'"));
}

bool CTeferiWhoSlowstheSunsetCard::BeforeTapUntap(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CCardOrientationModifier(pCard->GetController() != pController).ApplyTo(pCard);
	}
	GainLife(this, pController, 2);
	return false;
}

bool CTeferiWhoSlowstheSunsetCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 3, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CWrennandSevenCard::CWrennandSevenCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Wrenn and Seven"), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT,
		PlaneswalkerType::Wrenn, 5)
{
	// +1: Reveal the top four cards of your library. Put all land cards revealed this way into your hand and the rest into your
	// graveyard.
	AddLoyaltyAbility(this, +1, _T("+1: Reveal the top four cards of your library. Put all land cards revealed this way into your hand and the rest into your graveyard."),
		&CWrennandSevenCard::BeforeReveal);

	// 0: Put any number of land cards from your hand onto the battlefield tapped.
	AddLoyaltyAbility(this, 0, _T("0: Put any number of land cards from your hand onto the battlefield tapped."),
		&CWrennandSevenCard::BeforePutLands);

	// -3: Create a green Treefolk creature token with reach and "This token's power and toughness are each equal to the number of
	// lands you control."
	{
		counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this,
				_T(""),
				_T("Treefolk (A)"), 55211,
				1));

		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -3);
		AddAbility(cpAbility.GetPointer());
	}

	// -8: Return all permanent cards from your graveyard to your hand. You get an emblem with "You have no maximum hand size."
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("")));

		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -8);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWrennandSevenCard::BeforeReturn));
		cpAbility->GetResolutionModifier().CPlayerModifiers::push_back(
			new CTokenCreationModifier(GetGame(), _T("Wrenn and Seven Emblem"), 61182, 1, FALSE, ZoneId::_Effects));
		cpAbility->SetAbilityText(_T("-8: Return all permanent cards from your graveyard to your hand. You get an emblem with 'You have no maximum hand size.'"));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CWrennandSevenCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	for (int i = 0; i < 4 && pLibrary->GetSize() > 0; ++i)
	{
		CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
		if (pCard->GetCardType().IsLand())
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
		else
			CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others).ApplyTo(pCard);
	}
	return true;
}

bool CWrennandSevenCard::BeforePutLands(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);

	// The lands that enter are tapped: the permanents that weren't on the battlefield before
	CCountedCardContainer before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);

	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 99, CCardFilter::GetFilter(_T("lands")), ZoneId::Battlefield, MoveType::Others);

	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		bool bOld = false;
		for (int j = 0; j < before.GetSize() && !bOld; ++j)
			bOld = (before.GetAt(j) == pCard);
		if (!bOld && pCard->GetCardType().IsLand())
			CCardOrientationModifier(TRUE).ApplyTo(pCard);
	}
	return true;
}

bool CWrennandSevenCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);

	CCountedCardContainer cards;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (pGraveyard->GetAt(i)->GetCardType().IsPermanent())
			cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(cards.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CBorrowedTimeCard::CBorrowedTimeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Borrowed Time"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, exile target nonland permanent an opponent controls until this enchantment leaves the
	// battlefield. (as Portable Hole)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBorrowedTimeCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();

	AddLeaveTrigger(this, &CBorrowedTimeCard::BeforeReturn);
}

bool CBorrowedTimeCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CBorrowedTimeCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCandletrapCard::CCandletrapCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Candletrap"), nID,
		WHITE_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::Defender | CreatureKeyword::DealNoCombatDamage)
	, m_pEnchanted(NULL)
{
	// Enchanted creature has defender. Prevent all combat damage that would be dealt by enchanted creature.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// Coven - {2}{W}, Sacrifice this Aura: Exile enchanted creature. Activate only if you control three or more creatures with
	// different powers.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("2") WHITE_MANA_TEXT));

	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Coven - Exile enchanted creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCandletrapCard::BeforeExile));
	AddPlayableIf(this, cpAbility.GetPointer(), &CCandletrapCard::CanCoven);
	AddAbility(cpAbility.GetPointer());
}

BOOL CCandletrapCard::CanCoven(BOOL bIncludeTricks)
{
	// The enchanted creature is remembered here: the Aura is sacrificed as a cost
	m_pEnchanted = GetEnchantedOn();
	return m_pEnchanted && GetController() && HasCoven(GetController());
}

bool CCandletrapCard::BeforeExile(CAbilityAction* pAction)
{
	if (m_pEnchanted && m_pEnchanted->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(m_pEnchanted);
	m_pEnchanted = NULL;
	return true;
}

//____________________________________________________________________________
//
CCatharsCallCard::CCatharsCallCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Cathar's Call"), nID,
		_T("2") WHITE_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::Vigilance)
{
	// Enchanted creature has vigilance and "At the beginning of your end step, create a 1/1 white Human creature token."
	// (the trigger belongs to the Aura: the controller of the enchanted creature creates the token)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCatharsCallCard::SetEndStepContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCatharsCallCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CCatharsCallCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCard* pCreature = GetEnchantedOn();
	return pCreature && pCreature->GetController() == GetGame()->GetActivePlayer();
}

bool CCatharsCallCard::BeforeToken(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	CPlayer* pPlayer = pCreature ? pCreature->GetController() : pAction->GetController();
	CTokenCreationModifier(GetGame(), _T("Human (C)"), 62013, 1).ApplyTo(pPlayer);
	return true;
}

//____________________________________________________________________________
//
CCurseofShakenFaithCard::CCurseofShakenFaithCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Curse of Shaken Faith"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Enchantment)
{
	// Enchant player (as the Curses of Amonkhet: it always enchants the opponent)
	// Whenever enchanted player casts a spell other than the first spell they cast each turn or copies a spell, this Aura deals
	// 2 damage to them.
	// Partial: copies don't trigger it.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCurseofShakenFaithCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCurseofShakenFaithCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CCurseofShakenFaithCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	// The spell count already includes this spell
	CPlayer* pCaster = pCard ? pCard->GetController() : NULL;
	if (!pCaster || pCaster->GetTurnCastedSpellCount() < 2)
		return false;
	triggerContext.nValue1 = (DWORD)pCaster;
	return true;
}

bool CCurseofShakenFaithCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToPlayer(this, (CPlayer*)GetTriggerValue1(pAction), 2);
	return true;
}

//____________________________________________________________________________
//
CCurseofSilenceCard::CCurseofSilenceCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Curse of Silence"), CardType::GlobalEnchantment, nID,
		WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_NameSelection(pGame, CSelectionSupport::SelectionCallback(this, &CCurseofSilenceCard::OnNameSelected))
{
	// Enchant player (as the Curses of Amonkhet: it always enchants the opponent)
	// As this Aura enters, choose a card name.
	// Partial: the name is chosen right after it enters, among the names of the cards in the opponent's library (as Diviner's
	// Lockbox).
	AddEnterTrigger(this, &CCurseofSilenceCard::BeforeChooseName);

	// Spells with the chosen name enchanted player casts cost {2} more to cast.
	{
		counted_ptr<CConsExtraManaEnchantment> cpAbility(
			::CreateObject<CConsExtraManaEnchantment>(this,
				new ChosenNameComparer(&m_strChosenName),
				_T("2")));
		cpAbility->SetAffectOpponentCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever enchanted player casts a spell with the chosen name, you may sacrifice this Aura. If you do, draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCurseofSilenceCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCurseofSilenceCard::BeforeSacrifice));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCurseofSilenceCard::BeforeChooseName(CAbilityAction* pAction)
{
	m_Names.clear();
	CPlayer* pOpponent = GetGame()->GetNextPlayer(pAction->GetController());
	CZone* pLibrary = pOpponent->GetZoneById(ZoneId::Library);
	for (int i = 0; i < pLibrary->GetSize(); ++i)
	{
		CString strName = pLibrary->GetAt(i)->GetCardName(FALSE);
		if (std::find(m_Names.begin(), m_Names.end(), strName) == m_Names.end())
			m_Names.push_back(strName);
	}
	std::sort(m_Names.begin(), m_Names.end());

	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < m_Names.size(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText.Format(_T("Choose %s"), (LPCTSTR)m_Names[i]);
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_NameSelection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CCurseofSilenceCard::OnNameSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && (size_t)it->dwContext < m_Names.size())
			m_strChosenName = m_Names[(size_t)it->dwContext];
}

bool CCurseofSilenceCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return pCard && !m_strChosenName.IsEmpty() && pCard->GetCardName(FALSE) == m_strChosenName;
}

bool CCurseofSilenceCard::BeforeSacrifice(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pAction->GetController()).ApplyTo(this);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCurseofSurveillanceCard::CCurseofSurveillanceCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Curse of Surveillance"), CardType::GlobalEnchantment, nID,
		_T("4") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// Enchant player (as the Curses of Amonkhet: it always enchants the opponent)
	// At the beginning of enchanted player's upkeep, any number of target players other than that player each draw cards equal
	// to the number of Curses attached to that player.
	// Partial: you draw (no targets); the Curses are the permanents named "Curse of ..." you control.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCurseofSurveillanceCard::SetUpkeepContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCurseofSurveillanceCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CCurseofSurveillanceCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() != GetController();
}

bool CCurseofSurveillanceCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	int nCurses = 0;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardName(FALSE).Left(9) == _T("Curse of "))
			++nCurses;
	DrawCards(GetGame(), pController, nCurses);
	return true;
}

//____________________________________________________________________________
//
CGhoulishProcessionCard::CGhoulishProcessionCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ghoulish Procession"), CardType::GlobalEnchantment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_nLastTurn(-1)
{
	// Whenever one or more nontoken creatures die, create a 2/2 black Zombie creature token with decayed. This ability triggers
	// only once each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGhoulishProcessionCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGhoulishProcessionCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CGhoulishProcessionCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard->GetCardType().IsToken())
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn == m_nLastTurn)
		return false;
	m_nLastTurn = nTurn;
	return true;
}

bool CGhoulishProcessionCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Zombie (W)"), 55212, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGraftedIdentityCard::CGraftedIdentityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Grafted Identity"), CardType::EnchantCreature, nID)
{
	// As an additional cost to cast this spell, sacrifice a creature. Enchant creature. You control enchanted creature.
	// (as Control Magic)
	counted_ptr<CControlEnchant> cpSpell(
		::CreateObject<CControlEnchant>(this,
			_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT,
			new AnyCreatureComparer));

	cpSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	AddSpell(cpSpell.GetPointer());

	// Enchanted creature gets +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new EnchantedByComparer(this),
			Power(+1), Life(+1)));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CHowloftheHuntCard::CHowloftheHuntCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Howl of the Hunt"), nID,
		_T("2") GREEN_MANA_TEXT,
		Power(+2), Life(+2), CreatureKeyword::Vigilance)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this Aura enters, if enchanted creature is a Wolf or Werewolf, untap that creature.
	AddEnterTrigger(this, &CHowloftheHuntCard::BeforeUntap);
}

bool CHowloftheHuntCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield &&
		CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false)(pCreature))
		CCardOrientationModifier(FALSE).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CLockedintheCemeteryCard::CLockedintheCemeteryCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Locked in the Cemetery"), nID,
		_T("1") BLUE_MANA_TEXT,
		Power(+0), Life(+0))
{
	// Enchanted creature doesn't untap during its controller's untap step.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);

	// When this Aura enters, if there are five or more cards in your graveyard, tap enchanted creature.
	AddEnterTrigger(this, &CLockedintheCemeteryCard::BeforeTap);
}

bool CLockedintheCemeteryCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield &&
		pAction->GetController()->GetZoneById(ZoneId::Graveyard)->GetSize() >= 5)
		CCardOrientationModifier(TRUE).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CNecrosynthesisCard::CNecrosynthesisCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Necrosynthesis"), nID,
		_T("1") BLACK_MANA_TEXT,
		Power(+0), Life(+0))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	// Enchanted creature has "Whenever another creature dies, put a +1/+1 counter on this creature." (the trigger belongs to
	// the Aura, as Infernal Scarring)
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNecrosynthesisCard::SetOtherDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNecrosynthesisCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
	// When enchanted creature dies, look at the top X cards of your library, where X is its power. Put one of those cards into
	// your hand and the rest on the bottom of your library in a random order.
	// Partial: the rest go to the bottom in the order you choose.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNecrosynthesisCard::SetEnchantedDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNecrosynthesisCard::BeforeLook));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CNecrosynthesisCard::SetOtherDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && GetEnchantedOn() && pCard != GetEnchantedOn();
}

bool CNecrosynthesisCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCreature);
	return true;
}

bool CNecrosynthesisCard::SetEnchantedDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard != GetEnchantedOn())
		return false;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	int nPower = pCreature ? (int)pCreature->GetLastKnownPower() : 0;
	triggerContext.nValue1 = (DWORD)(nPower > 0 ? nPower : 0);
	return true;
}

bool CNecrosynthesisCard::BeforeLook(CAbilityAction* pAction)
{
	int nX = GetTriggerValue1(pAction);
	if (nX > 0)
		LookTopToHandRestBottom(GetGame(), pAction->GetController(), nX, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
COminousRoostCard::COminousRoostCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ominous Roost"), CardType::GlobalEnchantment, nID,
		_T("2") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters and whenever you cast a spell from your graveyard, create a 1/1 blue Bird creature token with
	// flying and "This token can block only creatures with flying."
	AddEnterTrigger(this, &COminousRoostCard::BeforeToken);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::Stack));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COminousRoostCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COminousRoostCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool COminousRoostCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool COminousRoostCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Bird (N)"), 55213, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSigardasSplendorCard::CSigardasSplendorCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sigarda's Splendor"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CSigardasSplendorCard::OnZoneChanged))
	, m_nNotedLife(0)
{
	// As this enchantment enters, note your life total.
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// At the beginning of your upkeep, draw a card if your life total is greater than or equal to the last noted life total for
	// this enchantment. Then note your life total.
	AddStepTrigger<CSigardasSplendorCard>(this, NodeId::UpkeepStep, false, NULL, &CSigardasSplendorCard::BeforeDraw);

	// Whenever you cast a white spell, you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::White, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSigardasSplendorCard::BeforeGainLife));
	AddAbility(cpAbility.GetPointer());
}

void CSigardasSplendorCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield)
		m_nNotedLife = GET_INTEGER(GetController()->GetLife());
}

bool CSigardasSplendorCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (GET_INTEGER(pController->GetLife()) >= m_nNotedLife)
		DrawCards(GetGame(), pController, 1);
	m_nNotedLife = GET_INTEGER(pController->GetLife());
	return true;
}

bool CSigardasSplendorCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTheMeathookMassacreCard::CTheMeathookMassacreCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Meathook Massacre"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		BLACK_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// {X}{B}{B}
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// When The Meathook Massacre enters, each creature gets -X/-X until end of turn.
	AddEnterTrigger(this, &CTheMeathookMassacreCard::BeforeShrink);

	// Whenever a creature you control dies, each opponent loses 1 life. Whenever a creature an opponent controls dies, you gain
	// 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTheMeathookMassacreCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheMeathookMassacreCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CTheMeathookMassacreCard::BeforeShrink(CAbilityAction* pAction)
{
	// X of the cast spell (0 if it entered without being cast)
	int nX = GetLastCastingExtraValue();
	if (nX <= 0)
		return true;

	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		const CCountedCardContainer& battlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardType().IsCreature())
				creatures.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), -nX, -nX);
	return true;
}

bool CTheMeathookMassacreCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || !pFromZone || !pFromZone->GetPlayer())
		return false;
	// 1: a creature you controlled; 2: a creature an opponent controlled
	triggerContext.nValue1 = (pFromZone->GetPlayer() == GetController()) ? 1 : 2;
	return true;
}

bool CTheMeathookMassacreCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (GetTriggerValue1(pAction) == 1)
	{
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			if (GetGame()->GetPlayer(ip) != pController)
				LoseLife(this, GetGame()->GetPlayer(ip), 1);
	}
	else
		GainLife(this, pController, 1);
	return true;
}

//____________________________________________________________________________
//
CUnnaturalGrowthCard::CUnnaturalGrowthCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Unnatural Growth"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of each combat, double the power and toughness of each creature you control until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUnnaturalGrowthCard::BeforeDouble));
	AddAbility(cpAbility.GetPointer());
}

bool CUnnaturalGrowthCard::BeforeDouble(CAbilityAction* pAction)
{
	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	CCountedCardContainer creatures;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature())
			creatures.AddCard(battlefield.GetAt(i), CardPlacement::Top);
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
CBrambleArmorCard::CBrambleArmorCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bramble Armor"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Artifact)
{
	// When this Equipment enters, attach it to target creature you control. (as Zendikar Rising)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBrambleArmorCard::BeforeAttach, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Equipped creature gets +2/+1. Equip {4}
	counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("4")));
	AddEquipBonus(cpAbility.GetPointer(), this, 2, 1, CreatureKeyword::Null);
	AddAbility(cpAbility.GetPointer());
}

bool CBrambleArmorCard::BeforeAttach(CAbilityAction* pAction)
{
	CCard* pCreature = GetTargetCreature(pAction);
	if (pCreature && GetZoneId() == ZoneId::Battlefield)
		AttachEquipment(this, pCreature);
	return false;
}

//____________________________________________________________________________
//
CGeistflameReservoirCard::CGeistflameReservoirCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Geistflame Reservoir"), CardType::Artifact, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Artifact)
{
	// Whenever you cast an instant or sorcery spell, put a charge counter on this artifact.
	AddInstantSorceryCastTrigger(this, &CGeistflameReservoirCard::BeforeCounter);

	// {1}{R}, {T}, Remove any number of charge counters from this artifact: It deals that much damage to any target.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T("1") RED_MANA_TEXT,
				NewCreatureOrPlaneswalkerComparer(), TRUE));

		cpAbility->AddTapCost();
		cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(CHARGE_COUNTER), SpecialNumber::AnyNegative);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGeistflameReservoirCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{R}, {T}: Exile the top card of your library. You may play that card this turn.
	// Not implemented: cards can't be played from exile.
}

bool CGeistflameReservoirCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(CHARGE_COUNTER, +1).ApplyTo(this);
	return true;
}

bool CGeistflameReservoirCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = -pAction->GetCostConfigEntry().GetExtraValue();
	if (nX > 0)
		DealDamageToAnyTarget(this, pAction, nX);
	return false;
}

//____________________________________________________________________________
//
CHedgewitchsMaskCard::CHedgewitchsMaskCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Hedgewitch's Mask"), CardType::Artifact | CardType::Equipment, nID,
		WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_CanBlockFilter(_T("a creature with power 3 or less"), _T("creatures with power 3 or less"),
		new CreaturePowerComparer<std::less_equal<int>>(3))
{
	// Equipped creature gets +1/+1. Equip {2}
	{
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("2")));
		AddEquipBonus(cpAbility.GetPointer(), this, 1, 1, CreatureKeyword::Null);
		AddAbility(cpAbility.GetPointer());
	}

	// Equipped creature can't be blocked by creatures with power 4 or greater.
	// (given as the equipped creature attacks, until end of turn, without the stack: it only matters while attacking)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHedgewitchsMaskCard::SetAttackContext));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHedgewitchsMaskCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature, AttackSubject attacked) const
{
	if (pCreature && EquippedByComparer(this)(pCreature))
		pCreature->GetCreatureKeyword()->AddUnblockable(TRUE, &m_CanBlockFilter);
	return false;
}

//____________________________________________________________________________
//
CJackoLanternCard::CJackoLanternCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Jack-o'-Lantern"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
{
	m_ThisCardFilter.AddComparer(new SpecificCardComparer(this));

	// {1}, {T}, Sacrifice this artifact: Exile up to one target card from a graveyard. Draw a card.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T("1"),
				new TrueCardComparer, FALSE));

		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting()->SetSubjectCount(0, 1);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJackoLanternCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}, Exile this card from your graveyard: Add one mana of any color.
	// Partial: it isn't a mana ability (it uses the stack); one ability for each color (as Scavenge for the cost).
	LPCTSTR manas[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	LPCTSTR texts[] = { _T("Add {W}. Activates"), _T("Add {U}. Activates"), _T("Add {B}. Activates"), _T("Add {R}. Activates"), _T("Add {G}. Activates") };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("1")));

		cpAbility->SetGraveyardOnly();
		cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_ThisCardFilter);
		cpAbility->SetAbilityText(texts[i]);
		cpAbility->GetResolutionModifier().CPlayerModifiers::push_back(
			new CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(manas[i])));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CJackoLanternCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CMaskofGriselbrandCard::CMaskofGriselbrandCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mask of Griselbrand"), CardType::_LegendaryArtifact | CardType::Equipment, nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature has flying and lifelink. Equip {3}
	{
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("3")));
		AddEquipBonus(cpAbility.GetPointer(), this, 0, 0, CreatureKeyword::Flying);
		cpAbility->AddCardModifier(new CCardKeywordModifier(CardKeyword::Lifelink, TRUE, FALSE));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever equipped creature dies, you may pay X life, where X is its power. If you do, draw X cards.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMaskofGriselbrandCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMaskofGriselbrandCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMaskofGriselbrandCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard != GetEquippedOn())
		return false;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	int nPower = pCreature ? (int)pCreature->GetLastKnownPower() : 0;
	triggerContext.nValue1 = (DWORD)(nPower > 0 ? nPower : 0);
	return true;
}

bool CMaskofGriselbrandCard::BeforeDraw(CAbilityAction* pAction)
{
	int nX = GetTriggerValue1(pAction);
	CPlayer* pController = pAction->GetController();
	if (nX <= 0 || GET_INTEGER(pController->GetLife()) < nX)
		return true;
	CLifeModifier(Life(-nX), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pController);
	DrawCards(GetGame(), pController, nX);
	return true;
}

//____________________________________________________________________________
//
CMoonsilverKeyCard::CMoonsilverKeyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Moonsilver Key"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
	, m_SearchFilter(_T("an artifact card with a mana ability or a basic land card"),
		_T("artifact cards with a mana ability or basic land cards"),
		new OrCardComparer(new ArtifactWithManaAbilityComparer, new CardTypeComparer(CardType::BasicLand, false)))
{
	// {1}, {T}, Sacrifice this artifact: Search your library for an artifact card with a mana ability or a basic land card,
	// reveal it, put it into your hand, then shuffle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("1")));

	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Search your library for an artifact card with a mana ability or a basic land card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMoonsilverKeyCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CMoonsilverKeyCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_SearchFilter);
	return true;
}

//____________________________________________________________________________
//
CMysteriousTomeCard::CMysteriousTomeCard(CGame* pGame, UINT nID)
	: CDoubleFacedInPlaySpellCard(pGame, _T("Mysterious Tome"), CardType::Artifact, nID,
		_T("2") BLUE_MANA_TEXT, _T("Chilling Chronicle"), AbilityType::Artifact)
{
	// First face: {2}, {T}: Draw a card. Transform this artifact.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("2")));

		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Draw a card. Transform this artifact. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMysteriousTomeCard::BeforeDraw));
		AddFaceTrait(cpAbility.GetPointer(), this, CPlayableIfTrait::PlayableCallback(this, &CDoubleFacedInPlaySpellCard::CanPlayFirstFace));
		AddAbility(cpAbility.GetPointer());
	}

	// Second face (Chilling Chronicle): {1}, {T}: Tap target nonland permanent. Transform this artifact.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T("1"),
				new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));

		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMysteriousTomeCard::BeforeTap));
		AddFaceTrait(cpAbility.GetPointer(), this, CPlayableIfTrait::PlayableCallback(this, &CDoubleFacedInPlaySpellCard::CanPlaySecondFace));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMysteriousTomeCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	if (GetZoneId() == ZoneId::Battlefield)
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CMysteriousTomeCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	if (GetZoneId() == ZoneId::Battlefield)
		CFaceTransformModifier().ApplyTo(this);
	return false;
}

//____________________________________________________________________________
//
CChillingChronicleCard::CChillingChronicleCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Chilling Chronicle"), CardType::Artifact, nID,
		_T(""), AbilityType::Artifact)
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CSilverBoltCard::CSilverBoltCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Silver Bolt"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
{
	// {3}, {T}, Sacrifice this artifact: It deals 3 damage to target creature. If a Werewolf is dealt damage this way, destroy it.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T("3"),
			new AnyCreatureComparer, FALSE));

	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSilverBoltCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CSilverBoltCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	BOOL bWerewolf = CreatureTypeComparer(CREATURE_TYPE(Werewolf), false)(pCard);
	DealDamageToCreature(this, pCard, 3);
	if (bWerewolf && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CStuffedBearCard::CStuffedBearCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Stuffed Bear"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// {2}: This artifact becomes a 4/4 green Bear artifact creature until end of turn.
	counted_ptr<CIsAlsoAAbility> cpAbility(
		::CreateObject<CIsAlsoAAbility>(this,
			_T("2"),
			_T("Stuffed Bear (Bear)"), 64190));

	cpAbility->SetAbilityText(_T("This artifact becomes a 4/4 green Bear artifact creature until end of turn. Activates"));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CTheCelestusCard::CTheCelestusCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Celestus"), CardType::_LegendaryArtifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_DayNight(this, FALSE)
{
	// If it's neither day nor night, it becomes day as The Celestus enters. (CDayNightSupport)

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// {3}, {T}: If it's night, it becomes day. Otherwise, it becomes night. Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("3")));

		cpAbility->AddTapCost();
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("If it's night, it becomes day. Otherwise, it becomes night. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheCelestusCard::BeforeToggle));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever day becomes night or night becomes day, you gain 1 life. You may draw a card. If you do, discard a card.
	// (two triggers: the second one is optional)
	AddDayNightTrigger(this, &CTheCelestusCard::BeforeGainLife);
	AddDayNightTrigger(this, &CTheCelestusCard::BeforeLoot, true);
}

bool CTheCelestusCard::BeforeToggle(CAbilityAction* pAction)
{
	if (IsNight(GetGame()))
		CDayNightSupport::BecomeDay(GetGame(), this);
	else
		CDayNightSupport::BecomeNight(GetGame(), this);
	return true;
}

bool CTheCelestusCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

bool CTheCelestusCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAbandonthePostCard::CAbandonthePostCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Abandon the Post"), CardType::Sorcery, nID)
{
	// Up to two target creatures can't block this turn.
	AddPostSpell(_T("1") RED_MANA_TEXT);
	// Flashback {3}{R}
	SetFlashback(AddPostSpell(_T("3") RED_MANA_TEXT));
}

CSpell* CAbandonthePostCard::AddPostSpell(LPCTSTR strCost)
{
	counted_ptr<CTargetChgPwrTghAttrSpell> cpSpell(
		::CreateObject<CTargetChgPwrTghAttrSpell>(this, AbilityType::Sorcery,
			strCost,
			Power(+0), Life(+0),
			CreatureKeyword::CantBlock, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable));

	cpSpell->GetTargeting()->SetSubjectCount(0, 2);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

//____________________________________________________________________________
//
CAngelfireIgnitionCard::CAngelfireIgnitionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Angelfire Ignition"), CardType::Sorcery, nID)
{
	// Put two +1/+1 counters on target creature. It gains vigilance, trample, lifelink, indestructible, and haste until end of
	// turn.
	AddCreatureSorcery(this, _T("1") RED_MANA_TEXT WHITE_MANA_TEXT, Characteristic::Positive, &CAngelfireIgnitionCard::BeforeResolution);
	// Flashback {2}{R}{W}
	SetFlashback(AddCreatureSorcery(this, _T("2") RED_MANA_TEXT WHITE_MANA_TEXT, Characteristic::Positive, &CAngelfireIgnitionCard::BeforeResolution));
}

bool CAngelfireIgnitionCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pCard);
	PumpCreature(pCard, 0, 0, CreatureKeyword::Vigilance | CreatureKeyword::Trample | CreatureKeyword::Haste);
	pCard->GetCardKeyword()->AddLifelink(TRUE);
	pCard->GetCardKeyword()->AddIndestructible(TRUE);
	return false;
}

//____________________________________________________________________________
//
CBurnDowntheHouseCard::CBurnDowntheHouseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Burn Down the House"), CardType::Sorcery, nID)
{
	// Choose one -
	// * Burn Down the House deals 5 damage to each creature and each planeswalker.
	AddSorcery(this, _T("3") RED_MANA_TEXT RED_MANA_TEXT, &CBurnDowntheHouseCard::BeforeDamage)
		->SetAbilityText(_T("5 damage to each creature and each planeswalker. Casts"));
	// * Create three 1/1 red Devil creature tokens with "When this token dies, it deals 1 damage to any target." They gain
	//   haste until end of turn.
	AddSorcery(this, _T("3") RED_MANA_TEXT RED_MANA_TEXT, &CBurnDowntheHouseCard::BeforeDevils)
		->SetAbilityText(_T("Create three 1/1 red Devil tokens with haste. Casts"));
}

bool CBurnDowntheHouseCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer permanents;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		const CCountedCardContainer& battlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardType().IsCreature() || battlefield.GetAt(i)->GetCardType().IsPlaneswalker())
				permanents.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < permanents.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, permanents.GetAt(i), 5);
	return true;
}

bool CBurnDowntheHouseCard::BeforeDevils(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Devil (A)"), 55079, 3, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(tokens.GetAt(i), 0, 0, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CCantStayAwayCard::CCantStayAwayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Can't Stay Away"), CardType::Sorcery, nID)
{
	// Return target creature card with mana value 3 or less from your graveyard to the battlefield. It gains "If this creature
	// would die, exile it instead."
	AddReturnSpell(WHITE_MANA_TEXT BLACK_MANA_TEXT);
	// Flashback {3}{W}{B}
	SetFlashback(AddReturnSpell(_T("3") WHITE_MANA_TEXT BLACK_MANA_TEXT));
}

CSpell* CCantStayAwayCard::AddReturnSpell(LPCTSTR strCost)
{
	return AddGraveyardSorcery(this, strCost,
		new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(3)),
		&CCantStayAwayCard::BeforeReturn);
}

bool CCantStayAwayCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	// (as Lava Coil, without the "this turn")
	CReplacementKeywordModifier pModifier;
	pModifier.GetModifier().SetOneTurnOnly(FALSE);
	pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	pModifier.ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CCrawlfromtheCellarCard::CCrawlfromtheCellarCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Crawl from the Cellar"), CardType::Sorcery, nID)
{
	// Return target creature card from your graveyard to your hand. Put a +1/+1 counter on up to one target Zombie you control.
	AddCrawlSpell(BLACK_MANA_TEXT);
	// Flashback {3}{B}
	SetFlashback(AddCrawlSpell(_T("3") BLACK_MANA_TEXT));
}

CSpell* CCrawlfromtheCellarCard::AddCrawlSpell(LPCTSTR strCost)
{
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			strCost,
			new AnyCreatureComparer, FALSE,
			new CreatureTypeComparer(CREATURE_TYPE(Zombie), false), FALSE, _T("")));

	cpSpell->GetTargeting1()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCrawlfromtheCellarCard::BeforeReturn));
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

bool CCrawlfromtheCellarCard::BeforeReturn(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleTargetAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleTargetAction)
		return true;

	CCountedCardContainer cards;
	pDoubleTargetAction->GetTargetGroup1().GetCardSubjects(cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(cards.GetAt(i));

	CCountedCardContainer zombies;
	pDoubleTargetAction->GetTargetGroup2().GetCardSubjects(zombies);
	for (int i = 0; i < zombies.GetSize(); ++i)
		if (zombies.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(zombies.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CCroakingCounterpartCard::CCroakingCounterpartCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Croaking Counterpart"), CardType::Sorcery, nID)
{
	// Create a token that's a copy of target non-Frog creature, except it's a 1/1 green Frog.
	// Partial: the copy is 1/1, but it keeps the colors and creature types of the original.
	AddCopySpell(_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT);
	// Flashback {3}{G}{U}
	SetFlashback(AddCopySpell(_T("3") GREEN_MANA_TEXT BLUE_MANA_TEXT));
}

CSpell* CCroakingCounterpartCard::AddCopySpell(LPCTSTR strCost)
{
	CTargetSpell* pSpell = AddCreatureSorcery(this, strCost, Characteristic::Positive, &CCroakingCounterpartCard::BeforeCopy);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Frog), false)));
	return pSpell;
}

bool CCroakingCounterpartCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCountedCardContainer tokens;
	CCardCopyModifier(GetGame(), this, NULL, NULL, &tokens).ApplyTo(pCard);
	for (int i = 0; i < tokens.GetSize(); ++i)
		SetBasePowerToughness(tokens.GetAt(i), 1, 1, FALSE);
	return false;
}

//____________________________________________________________________________
//
CDiregrafRebirthCard::CDiregrafRebirthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Diregraf Rebirth"), CardType::Sorcery, nID)
{
	// This spell costs {1} less to cast for each creature that died this turn.
	// Not implemented: the engine doesn't count the creatures that died this turn.

	// Return target creature card from your graveyard to the battlefield.
	AddReturnSpell(_T("3") BLACK_MANA_TEXT GREEN_MANA_TEXT);
	// Flashback {5}{B}{G}
	SetFlashback(AddReturnSpell(_T("5") BLACK_MANA_TEXT GREEN_MANA_TEXT));
}

CSpell* CDiregrafRebirthCard::AddReturnSpell(LPCTSTR strCost)
{
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			strCost,
			new AnyCreatureComparer,
			ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));

	cpSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

//____________________________________________________________________________
//
CDireStrainRampageCard::CDireStrainRampageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dire-Strain Rampage"), CardType::Sorcery, nID)
{
	// Destroy target artifact, enchantment, or land. If a land was destroyed this way, its controller may search their library
	// for up to two basic land cards, put them onto the battlefield tapped, then shuffle. Otherwise, its controller may search
	// their library for a basic land card, put it onto the battlefield tapped, then shuffle.
	AddRampageSpell(_T("1") RED_MANA_TEXT GREEN_MANA_TEXT);
	// Flashback {3}{R}{G}
	SetFlashback(AddRampageSpell(_T("3") RED_MANA_TEXT GREEN_MANA_TEXT));
}

CSpell* CDireStrainRampageCard::AddRampageSpell(LPCTSTR strCost)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			strCost,
			new CardTypeComparer(CardType::Artifact | CardType::_Enchantment | CardType::_Land, false), FALSE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDireStrainRampageCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

bool CDireStrainRampageCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	BOOL bLand = pCard->GetCardType().IsLand();
	CPlayer* pController = pCard->GetController();
	DestroyPermanent(pCard, pAction->GetController());
	if (pCard->GetZoneId() == ZoneId::Battlefield)
		return false;

	SearchToBattlefield(GetGame(), pController, bLand ? 2 : 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return false;
}

//____________________________________________________________________________
//
CDryadsRevivalCard::CDryadsRevivalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dryad's Revival"), CardType::Sorcery, nID)
{
	// Return target card from your graveyard to your hand.
	AddReturnSpell(_T("2") GREEN_MANA_TEXT);
	// Flashback {4}{G}
	SetFlashback(AddReturnSpell(_T("4") GREEN_MANA_TEXT));
}

CSpell* CDryadsRevivalCard::AddReturnSpell(LPCTSTR strCost)
{
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			strCost,
			new TrueCardComparer,
			ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others));

	cpSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

//____________________________________________________________________________
//
CEatenAliveCard::CEatenAliveCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Eaten Alive"), CardType::Sorcery, nID)
{
	// As an additional cost to cast this spell, sacrifice a creature or pay {3}{B}. Exile target creature or planeswalker.
	// (two spells, one for each additional cost)
	AddMoveSorcery(this, BLACK_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), ZoneId::Exile, MoveType::Others)
		->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));

	CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(),
		ZoneId::Exile, MoveType::Others);
	pSpell->SetAbilityText(_T("Pay {3}{B}. Casts"));
	pSpell->SetMainSpell(FALSE);
}

//____________________________________________________________________________
//
CFoulPlayCard::CFoulPlayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Foul Play"), CardType::Sorcery, nID)
{
	// Destroy target creature with power 2 or less. Investigate.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &CFoulPlayCard::BeforeDestroy);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new CreaturePowerComparer<std::less_equal<int>>(2));
}

bool CFoulPlayCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	CTokenCreationModifier(GetGame(), _T("Clue (A)"), 55085, 1).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CGhoulcallersHarvestCard::CGhoulcallersHarvestCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ghoulcaller's Harvest"), CardType::Sorcery, nID)
{
	// Create X 2/2 black Zombie creature tokens with decayed, where X is half the number of creature cards in your graveyard,
	// rounded up.
	AddSorcery(this, BLACK_MANA_TEXT GREEN_MANA_TEXT, &CGhoulcallersHarvestCard::BeforeTokens);
	// Flashback {3}{B}{G}
	SetFlashback(AddSorcery(this, _T("3") BLACK_MANA_TEXT GREEN_MANA_TEXT, &CGhoulcallersHarvestCard::BeforeTokens));
}

bool CGhoulcallersHarvestCard::BeforeTokens(CAbilityAction* pAction)
{
	int nX = (CountCreatureCardsInGraveyard(pAction->GetController()) + 1) / 2;
	CreateTokens(GetGame(), pAction->GetController(), _T("Zombie (W)"), 55212, nX);
	return true;
}

//____________________________________________________________________________
//
CHallowedRespiteCard::CHallowedRespiteCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hallowed Respite"), CardType::Sorcery, nID)
{
	// Exile target nonlegendary creature, then return it to the battlefield under its owner's control. If it entered under your
	// control, put a +1/+1 counter on it. Otherwise, tap it.
	AddRespiteSpell(WHITE_MANA_TEXT BLUE_MANA_TEXT);
	// Flashback {1}{W}{U}
	SetFlashback(AddRespiteSpell(_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT));
}

CSpell* CHallowedRespiteCard::AddRespiteSpell(LPCTSTR strCost)
{
	CTargetSpell* pSpell = AddCreatureSorcery(this, strCost, Characteristic::Positive, &CHallowedRespiteCard::BeforeFlicker);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::Legendary, false)));
	return pSpell;
}

bool CHallowedRespiteCard::BeforeFlicker(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	// (as Flicker in Aether Revolt)
	CPlayer* pOwner = pCard->GetOwner();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Exile)
		return false;
	CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pOwner).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	if (pCard->GetController() == pAction->GetController())
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	else
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CHomesteadCourageCard::CHomesteadCourageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Homestead Courage"), CardType::Sorcery, nID)
{
	// Put a +1/+1 counter on target creature you control. It gains vigilance until end of turn.
	AddCourageSpell(WHITE_MANA_TEXT);
	// Flashback {W}
	SetFlashback(AddCourageSpell(WHITE_MANA_TEXT));
}

CSpell* CHomesteadCourageCard::AddCourageSpell(LPCTSTR strCost)
{
	CTargetSpell* pSpell = AddCreatureSorcery(this, strCost, Characteristic::Positive, &CHomesteadCourageCard::BeforeCounter);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	return pSpell;
}

bool CHomesteadCourageCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	PumpCreature(pCard, 0, 0, CreatureKeyword::Vigilance);
	return false;
}

//____________________________________________________________________________
//
CHungryforMoreCard::CHungryforMoreCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hungry for More"), CardType::Sorcery, nID)
{
	// Create a 3/1 black and red Vampire creature token with trample, lifelink, and haste. Sacrifice it at the beginning of the
	// next end step.
	AddSorcery(this, BLACK_MANA_TEXT RED_MANA_TEXT, &CHungryforMoreCard::BeforeToken);
	// Flashback {1}{B}{R}
	SetFlashback(AddSorcery(this, _T("1") BLACK_MANA_TEXT RED_MANA_TEXT, &CHungryforMoreCard::BeforeToken));
}

bool CHungryforMoreCard::BeforeToken(CAbilityAction* pAction)
{
	// (the sacrifice as Fury Charm / Kiki-Jiki: End Step Sacrifice Effect)
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Vampire (F)"), 55214, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);

	CCountedCardContainer subjects;
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			subjects.AddCard(tokens.GetAt(i), CardPlacement::Top);
	if (subjects.GetSize() > 0)
		CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &subjects).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CJointheDanceCard::CJointheDanceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Join the Dance"), CardType::Sorcery, nID)
{
	// Create two 1/1 white Human creature tokens.
	AddSorcery(this, GREEN_MANA_TEXT WHITE_MANA_TEXT, &CJointheDanceCard::BeforeTokens);
	// Flashback {3}{G}{W}
	SetFlashback(AddSorcery(this, _T("3") GREEN_MANA_TEXT WHITE_MANA_TEXT, &CJointheDanceCard::BeforeTokens));
}

bool CJointheDanceCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Human (C)"), 62013, 2);
	return true;
}

//____________________________________________________________________________
//
CLightUptheNightCard::CLightUptheNightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Light Up the Night"), CardType::Sorcery, nID)
{
	// Light Up the Night deals X damage to any target. It deals X plus 1 damage instead if that target is a creature or
	// planeswalker.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), TRUE));

	SetX(cpSpell.GetPointer());
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLightUptheNightCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());

	// Flashback-{3}{R}, Remove X loyalty counters from among planeswalkers you control.
	// Not implemented: the cost of removing loyalty counters from among planeswalkers.
}

bool CLightUptheNightCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	CCard* pCard = pAction->GetAssociatedCard();
	DealDamageToAnyTarget(this, pAction, pCard ? nX + 1 : nX);
	return false;
}

//____________________________________________________________________________
//
CNoWayOutCard::CNoWayOutCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("No Way Out"), CardType::Sorcery, nID)
{
	// Target opponent discards two cards. You create a 2/2 black Zombie creature token with decayed.
	CTargetSpell* pSpell = AddPlayerSorcery(this, _T("2") BLACK_MANA_TEXT, &CNoWayOutCard::BeforeDiscard);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CNoWayOutCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		DiscardCards(GetGame(), pPlayer, 2);
	CTokenCreationModifier(GetGame(), _T("Zombie (W)"), 55212, 1).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CPacksBetrayalCard::CPacksBetrayalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pack's Betrayal"), CardType::Sorcery, nID)
{
	// Gain control of target creature until end of turn. Untap that creature. It gains haste until end of turn. If you control a
	// Wolf or Werewolf, scry 2.
	AddCreatureSorcery(this, _T("2") RED_MANA_TEXT, Characteristic::Negative, &CPacksBetrayalCard::BeforeControl);
}

bool CPacksBetrayalCard::BeforeControl(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		GainControlUntilEndOfTurn(this, pCard);

	CPlayer* pController = pAction->GetController();
	CreatureTypeComparer wolves(CREATURE_TYPE2(Wolf, Werewolf), false);
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature() && wolves(battlefield.GetAt(i)))
		{
			CScryModifier(GetGame(), 2, this).ApplyTo(pController);
			break;
		}
	return false;
}

//____________________________________________________________________________
//
CPathtotheFestivalCard::CPathtotheFestivalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Path to the Festival"), CardType::Sorcery, nID)
{
	// Search your library for a basic land card, put that card onto the battlefield tapped, then shuffle. Then if there are three
	// or more basic land types among lands you control, scry 1.
	AddSorcery(this, _T("2") GREEN_MANA_TEXT, &CPathtotheFestivalCard::BeforeSearch);
	// Flashback {4}{G}
	SetFlashback(AddSorcery(this, _T("4") GREEN_MANA_TEXT, &CPathtotheFestivalCard::BeforeSearch));
}

bool CPathtotheFestivalCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	SearchToBattlefield(GetGame(), pController, 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);

	CardType types[] = { CardType::Plains, CardType::Island, CardType::Swamp, CardType::Mountain, CardType::Forest };
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	int nTypes = 0;
	for (int t = 0; t < 5; ++t)
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (CardTypeComparer(types[t], false)(battlefield.GetAt(i)))
			{
				++nTypes;
				break;
			}
	if (nTypes >= 3)
		CScryModifier(GetGame(), 1, this).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CRiseoftheAntsCard::CRiseoftheAntsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rise of the Ants"), CardType::Sorcery, nID)
{
	// Create two 3/3 green Insect creature tokens. You gain 2 life.
	AddSorcery(this, _T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, &CRiseoftheAntsCard::BeforeTokens);
	// Flashback {6}{G}{G}
	SetFlashback(AddSorcery(this, _T("6") GREEN_MANA_TEXT GREEN_MANA_TEXT, &CRiseoftheAntsCard::BeforeTokens));
}

bool CRiseoftheAntsCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Insect (M)"), 55215, 2);
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CRiteofOblivionCard::CRiteofOblivionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rite of Oblivion"), CardType::Sorcery, nID)
	, m_NonlandFilter(_T("a nonland permanent"), _T("nonland permanents"),
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
{
	// As an additional cost to cast this spell, sacrifice a nonland permanent. Exile target nonland permanent.
	AddMoveSorcery(this, WHITE_MANA_TEXT BLACK_MANA_TEXT, new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
		ZoneId::Exile, MoveType::Others)->GetCost().AddSacrificeCardCost(1, &m_NonlandFilter);
	// Flashback {2}{W}{B} (and the additional cost)
	CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, _T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), ZoneId::Exile, MoveType::Others);
	pSpell->GetCost().AddSacrificeCardCost(1, &m_NonlandFilter);
	SetFlashback(pSpell);
}

//____________________________________________________________________________
//
CSeizetheStormCard::CSeizetheStormCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Seize the Storm"), CardType::Sorcery, nID)
{
	// Create a red Elemental creature token with trample and "This token's power and toughness are each equal to the number of
	// instant and sorcery cards in your graveyard plus the number of cards with flashback you own in exile."
	// Partial: the token doesn't count the cards with flashback in exile.
	AddSorcery(this, _T("4") RED_MANA_TEXT, &CSeizetheStormCard::BeforeToken);
	// Flashback {6}{R}
	SetFlashback(AddSorcery(this, _T("6") RED_MANA_TEXT, &CSeizetheStormCard::BeforeToken));
}

bool CSeizetheStormCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Elemental (BF)"), 55217, 1);
	return true;
}

//____________________________________________________________________________
//
CShadowbeastSightingCard::CShadowbeastSightingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shadowbeast Sighting"), CardType::Sorcery, nID)
{
	// Create a 4/4 green Beast creature token.
	AddSorcery(this, _T("3") GREEN_MANA_TEXT, &CShadowbeastSightingCard::BeforeToken);
	// Flashback {6}{G}
	SetFlashback(AddSorcery(this, _T("6") GREEN_MANA_TEXT, &CShadowbeastSightingCard::BeforeToken));
}

bool CShadowbeastSightingCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Beast (T)"), 55216, 1);
	return true;
}

//____________________________________________________________________________
//
CStormtheFestivalCard::CStormtheFestivalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Storm the Festival"), CardType::Sorcery, nID)
	, m_PermanentFilter(_T("a permanent card with mana value 5 or less"), _T("permanent cards with mana value 5 or less"),
		new AndCardComparer(new CardTypeComparer(CardType::_Permanent, false), new ConvertedManaCostComparer<std::less_equal<int>>(5)))
{
	// Look at the top five cards of your library. You may put up to two permanent cards with mana value 5 or less from among them
	// onto the battlefield. Put the rest on the bottom of your library in a random order.
	// Partial: the rest go to the bottom in the order you choose.
	AddSorcery(this, _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, &CStormtheFestivalCard::BeforeLook);
	// Flashback {7}{G}{G}{G}
	SetFlashback(AddSorcery(this, _T("7") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, &CStormtheFestivalCard::BeforeLook));
}

bool CStormtheFestivalCard::BeforeLook(CAbilityAction* pAction)
{
	// (as Gishath, Sun's Avatar)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 5,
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
CSunsetRevelryCard::CSunsetRevelryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sunset Revelry"), CardType::Sorcery, nID)
{
	// If an opponent has more life than you, you gain 4 life. If an opponent controls more creatures than you, create two 1/1
	// white Human creature tokens. If an opponent has more cards in hand than you, draw a card.
	AddSorcery(this, _T("1") WHITE_MANA_TEXT, &CSunsetRevelryCard::BeforeResolution);
}

bool CSunsetRevelryCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	BOOL bLife = FALSE, bCreatures = FALSE, bHand = FALSE;
	int nMyCreatures = 0;
	{
		const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardType().IsCreature())
				++nMyCreatures;
	}

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;
		if (GET_INTEGER(pOpponent->GetLife()) > GET_INTEGER(pController->GetLife()))
			bLife = TRUE;
		int nTheirs = 0;
		const CCountedCardContainer& battlefield = pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardType().IsCreature())
				++nTheirs;
		if (nTheirs > nMyCreatures)
			bCreatures = TRUE;
		if (pOpponent->GetZoneById(ZoneId::Hand)->GetSize() > pController->GetZoneById(ZoneId::Hand)->GetSize())
			bHand = TRUE;
	}

	if (bLife)
		GainLife(this, pController, 4);
	if (bCreatures)
		CreateTokens(GetGame(), pController, _T("Human (C)"), 62013, 2);
	if (bHand)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CTappingattheWindowCard::CTappingattheWindowCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tapping at the Window"), CardType::Sorcery, nID)
{
	// Look at the top three cards of your library. You may reveal a creature card from among them and put it into your hand.
	// Put the rest into your graveyard.
	AddSorcery(this, _T("1") GREEN_MANA_TEXT, &CTappingattheWindowCard::BeforeLook);
	// Flashback {2}{G}
	SetFlashback(AddSorcery(this, _T("2") GREEN_MANA_TEXT, &CTappingattheWindowCard::BeforeLook));
}

bool CTappingattheWindowCard::BeforeLook(CAbilityAction* pAction)
{
	// (as Ral, Izzet Viceroy)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 3, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, CCardFilter::GetFilter(_T("creatures")),
		ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CUnnaturalMoonriseCard::CUnnaturalMoonriseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unnatural Moonrise"), CardType::Sorcery, nID)
{
	// It becomes night. Until end of turn, target creature gets +1/+0 and gains trample and "Whenever this creature deals combat
	// damage to a player, draw a card."
	// Partial: the creature doesn't gain the draw trigger.
	AddCreatureSorcery(this, RED_MANA_TEXT GREEN_MANA_TEXT, Characteristic::Positive, &CUnnaturalMoonriseCard::BeforeNight);
	// Flashback {2}{R}{G}
	SetFlashback(AddCreatureSorcery(this, _T("2") RED_MANA_TEXT GREEN_MANA_TEXT, Characteristic::Positive, &CUnnaturalMoonriseCard::BeforeNight));
}

bool CUnnaturalMoonriseCard::BeforeNight(CAbilityAction* pAction)
{
	CDayNightSupport::BecomeNight(GetGame(), this);
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 1, 0, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CVanquishtheHordeCard::CVanquishtheHordeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Vanquish the Horde"), CardType::Sorcery, nID)
{
	// This spell costs {1} less to cast for each creature on the battlefield. Destroy all creatures.
	// (one version of the spell for each reduction, as Ghalta)
	AddSorcery(this, _T("6") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CVanquishtheHordeCard::BeforeDestroy);
	AddCountReductionSpells(this, m_Reductions, 6, WHITE_MANA_TEXT WHITE_MANA_TEXT, 1, &CountAllCreatures);
	for (int i = 1; i < GetSpells().GetSize(); ++i)
		GetSpells().GetAt(i)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVanquishtheHordeCard::BeforeDestroy));
}

bool CVanquishtheHordeCard::BeforeDestroy(CAbilityAction* pAction)
{
	DestroyAll(GetGame(), AnyCreatureComparer());
	return true;
}

//____________________________________________________________________________
//
CVivisectionCard::CVivisectionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Vivisection"), CardType::Sorcery, nID)
{
	// As an additional cost to cast this spell, sacrifice a creature. Draw three cards.
	AddSorcery(this, _T("3") BLUE_MANA_TEXT, &CVivisectionCard::BeforeDraw)
		->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
}

bool CVivisectionCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CWaketoSlaughterCard::CWaketoSlaughterCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wake to Slaughter"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CWaketoSlaughterCard::OnSelected))
{
	// Choose up to two target creature cards in your graveyard. An opponent chooses one of them. Return that card to your hand.
	// Return the other to the battlefield under your control. It gains haste. Exile it at the beginning of the next end step.
	AddWakeSpell(_T("3") BLACK_MANA_TEXT RED_MANA_TEXT);
	// Flashback {4}{B}{R}
	SetFlashback(AddWakeSpell(_T("4") BLACK_MANA_TEXT RED_MANA_TEXT));
}

CSpell* CWaketoSlaughterCard::AddWakeSpell(LPCTSTR strCost)
{
	CTargetSpell* pSpell = AddGraveyardSorcery(this, strCost, new AnyCreatureComparer, &CWaketoSlaughterCard::BeforeChoose);
	pSpell->GetTargeting()->SetSubjectCount(0, 2);
	return pSpell;
}

bool CWaketoSlaughterCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);

	m_Chosen.RemoveAll();
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			m_Chosen.AddCard(targets.GetAt(i), CardPlacement::Top);
	if (m_Chosen.GetSize() == 0)
		return false;

	// An opponent chooses the card that goes to the hand
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < m_Chosen.GetSize(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)m_Chosen.GetAt(i);
		entry.cpAssociatedCard = m_Chosen.GetAt(i);
		entry.strText.Format(_T("Return %s to its owner's hand"), (LPCTSTR)m_Chosen.GetAt(i)->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, GetGame()->GetNextPlayer(pController), (DWORD)pController);
	return false;
}

void CWaketoSlaughterCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pController = (CPlayer*)dwContext1;
	CCard* pToHand = NULL;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			pToHand = (CCard*)it->dwContext;

	for (int i = 0; i < m_Chosen.GetSize(); ++i)
	{
		CCard* pCard = m_Chosen.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		if (pCard == pToHand)
		{
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
			continue;
		}

		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);
		CScheduledCardModifier pExile = CScheduledCardModifier(GetGame(),
			new CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others),
			TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
		pExile.ApplyTo(pCard);
	}
	m_Chosen.RemoveAll();
}

//____________________________________________________________________________
//
CWinterthornBlessingCard::CWinterthornBlessingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Winterthorn Blessing"), CardType::Sorcery, nID)
{
	// Put a +1/+1 counter on up to one target creature you control. Tap up to one target creature you don't control, and that
	// creature doesn't untap during its controller's next untap step.
	AddBlessingSpell(GREEN_MANA_TEXT BLUE_MANA_TEXT);
	// Flashback {1}{G}{U}
	SetFlashback(AddBlessingSpell(_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT));
}

CSpell* CWinterthornBlessingCard::AddBlessingSpell(LPCTSTR strCost)
{
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			strCost,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));

	cpSpell->GetTargeting1()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWinterthornBlessingCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

bool CWinterthornBlessingCard::BeforeResolution(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleTargetAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleTargetAction)
		return true;

	CCountedCardContainer mine;
	pDoubleTargetAction->GetTargetGroup1().GetCardSubjects(mine);
	for (int i = 0; i < mine.GetSize(); ++i)
		if (mine.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(mine.GetAt(i));

	CCountedCardContainer theirs;
	pDoubleTargetAction->GetTargetGroup2().GetCardSubjects(theirs);
	for (int i = 0; i < theirs.GetSize(); ++i)
		TapAndSkipUntap(theirs.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
// Creates a 2/2 black Zombie creature token with decayed (Zombie (W))
static void CreateDecayedZombie(CGame* pGame, CPlayer* pPlayer)
{
	if (pPlayer)
		CTokenCreationModifier(pGame, _T("Zombie (W)"), 55212, 1).ApplyTo(pPlayer);
}

//____________________________________________________________________________
//
CArcaneInfusionCard::CArcaneInfusionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Arcane Infusion"), CardType::Instant, nID)
{
	// Look at the top four cards of your library. You may reveal an instant or sorcery card from among them and put it into your
	// hand. Put the rest on the bottom of your library in a random order.
	// Partial: the rest go to the bottom in the order you choose.
	AddInstant(this, BLUE_MANA_TEXT RED_MANA_TEXT, &CArcaneInfusionCard::BeforeLook);
	// Flashback {3}{U}{R}
	SetFlashback(AddInstant(this, _T("3") BLUE_MANA_TEXT RED_MANA_TEXT, &CArcaneInfusionCard::BeforeLook));
}

bool CArcaneInfusionCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 4, 0, 1, CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	return true;
}

//____________________________________________________________________________
//
CBlessedDefianceCard::CBlessedDefianceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Blessed Defiance"), CardType::Instant, nID)
	, m_pCreature(NULL)
	, m_nTurn(-1)
{
	// Target creature you control gets +2/+0 and gains lifelink until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, WHITE_MANA_TEXT, Characteristic::Positive, &CBlessedDefianceCard::BeforePump);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();

	// When that creature dies this turn, create a 1/1 white Spirit creature token with flying.
	// (the delayed trigger belongs to this card in the graveyard, as Abnormal Endurance in M19)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(
		::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBlessedDefianceCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlessedDefianceCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CBlessedDefianceCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pCard, 2, 0);
	pCard->GetCardKeyword()->AddLifelink(TRUE);
	m_pCreature = pCard;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CBlessedDefianceCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetZoneId() == ZoneId::Graveyard && pCard && pCard == m_pCreature && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CBlessedDefianceCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Spirit (S)"), 55076, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBloodlineCullingCard::CBloodlineCullingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bloodline Culling"), CardType::Instant, nID)
{
	// Choose one -
	// * Target creature gets -5/-5 until end of turn.
	AddPumpInstant(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, -5, -5);
	// * Creature tokens get -2/-2 until end of turn.
	AddInstant(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CBloodlineCullingCard::BeforeShrinkTokens)
		->SetAbilityText(_T("Creature tokens get -2/-2 until end of turn. Casts"));
}

bool CBloodlineCullingCard::BeforeShrinkTokens(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		const CCountedCardContainer& battlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardType().IsCreature() && battlefield.GetAt(i)->GetCardType().IsToken())
				tokens.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < tokens.GetSize(); ++i)
		PumpCreature(tokens.GetAt(i), -2, -2);
	return true;
}

//____________________________________________________________________________
//
CBloodPactCard::CBloodPactCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Blood Pact"), CardType::Instant, nID)
{
	// Target player draws two cards and loses 2 life.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("2") BLACK_MANA_TEXT,
			FALSE_CARD_COMPARER, TRUE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodPactCard::BeforeDraw));
	AddSpell(cpSpell.GetPointer());
}

bool CBloodPactCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	DrawCards(GetGame(), pPlayer, 2);
	LoseLife(this, pPlayer, 2);
	return false;
}

//____________________________________________________________________________
//
CBurntheAccursedCard::CBurntheAccursedCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Burn the Accursed"), CardType::Instant, nID)
{
	// Burn the Accursed deals 5 damage to target creature and 2 damage to that creature's controller. If that creature would die
	// this turn, exile it instead.
	AddCreatureInstant(this, _T("4") RED_MANA_TEXT, Characteristic::Negative, &CBurntheAccursedCard::BeforeDamage);
}

bool CBurntheAccursedCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	// (as Lava Coil)
	CReplacementKeywordModifier pModifier;
	pModifier.GetModifier().SetOneTurnOnly(TRUE);
	pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	pModifier.ApplyTo(pCard);

	CPlayer* pController = pCard->GetController();
	DealDamageToCreature(this, pCard, 5);
	DealDamageToPlayer(this, pController, 2);
	return false;
}

//____________________________________________________________________________
//
CCatharticPyreCard::CCatharticPyreCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cathartic Pyre"), CardType::Instant, nID)
{
	// Choose one -
	// * Cathartic Pyre deals 3 damage to target creature or planeswalker.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant,
				_T("1") RED_MANA_TEXT,
				NewCreatureOrPlaneswalkerComparer(), FALSE));

		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCatharticPyreCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}
	// * Discard up to two cards, then draw that many cards.
	AddInstant(this, _T("1") RED_MANA_TEXT, &CCatharticPyreCard::BeforeRummage)
		->SetAbilityText(_T("Discard up to two cards, then draw that many cards. Casts"));
}

bool CCatharticPyreCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 3);
	return false;
}

bool CCatharticPyreCard::BeforeRummage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nBefore = pController->GetZoneById(ZoneId::Hand)->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	int nDiscarded = nBefore - pController->GetZoneById(ZoneId::Hand)->GetSize();
	DrawCards(GetGame(), pController, nDiscarded);
	return true;
}

//____________________________________________________________________________
//
CConsiderCard::CConsiderCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Consider"), CardType::Instant, nID)
{
	// Surveil 1. Draw a card.
	AddInstant(this, BLUE_MANA_TEXT, &CConsiderCard::BeforeSurveil);
}

bool CConsiderCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCorpseCobbleCard::CCorpseCobbleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Corpse Cobble"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, sacrifice any number of creatures. Create an X/X blue and black Zombie creature
	// token with menace, where X is the total power of the sacrificed creatures.
	// Flashback {3}{U}{B} (and any additional costs)
	// (one version for each number of sacrificed creatures, 1 to 5; the main spell sacrifices one)
	for (int nFlashback = 0; nFlashback < 2; ++nFlashback)
		for (int n = 1; n <= 5; ++n)
		{
			CGenericSpell* pSpell = AddInstant(this, nFlashback ? _T("3") BLUE_MANA_TEXT BLACK_MANA_TEXT : BLUE_MANA_TEXT BLACK_MANA_TEXT,
				&CCorpseCobbleCard::BeforeToken);
			pSpell->GetCost().AddSacrificeCardCost(n, CCardFilter::GetFilter(_T("creatures")));
			CString strText;
			strText.Format(_T("Sacrifice %d creature(s). Casts"), n);
			pSpell->SetAbilityText(strText);
			if (nFlashback)
				SetFlashback(pSpell);
			else if (n > 1)
				pSpell->SetMainSpell(FALSE);
		}
}

bool CCorpseCobbleCard::BeforeToken(CAbilityAction* pAction)
{
	int nX = 0;
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	if (pSacrificed)
		for (int i = 0; i < pSacrificed->GetSize(); ++i)
		{
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pSacrificed->GetAt(i));
			if (pCreature)
				nX += GET_INTEGER(pCreature->GetLastKnownPower());
		}
	CreateTokensWithCounters(this, pAction->GetController(), _T("Zombie (X)"), 55218, 1, nX);
	return true;
}

//____________________________________________________________________________
//
CDefendtheCelestusCard::CDefendtheCelestusCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Defend the Celestus"), CardType::Instant, nID)
{
	// Distribute three +1/+1 counters among one, two, or three target creatures you control.
	// Partial: three counters on one target creature, or one counter on each of two or three target creatures.
	{
		CTargetSpell* pSpell = AddCreatureInstant(this, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Characteristic::Positive,
			&CDefendtheCelestusCard::BeforeThree);
		pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		pSpell->SetAbilityText(_T("Three +1/+1 counters on target creature you control. Casts"));
	}
	{
		CTargetSpell* pSpell = AddCreatureInstant(this, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Characteristic::Positive,
			&CDefendtheCelestusCard::BeforeEach);
		pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		pSpell->GetTargeting()->SetSubjectCount(2, 3);
		pSpell->SetAbilityText(_T("A +1/+1 counter on each of two or three target creatures you control. Casts"));
		pSpell->SetMainSpell(FALSE);
	}
}

bool CDefendtheCelestusCard::BeforeThree(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +3).ApplyTo(pCard);
	return false;
}

bool CDefendtheCelestusCard::BeforeEach(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(targets.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CDefenestrateCard::CDefenestrateCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Defenestrate"), CardType::Instant, nID)
{
	// Destroy target creature without flying.
	AddMoveInstant(this, _T("2") BLACK_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer,
			new NegateCardComparer(new CreatureKeywordComparer(CreatureKeyword::Flying, false))),
		ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CDuelforDominanceCard::CDuelforDominanceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Duel for Dominance"), CardType::Instant, nID)
{
	// Coven - Choose target creature you control and target creature you don't control. If you control three or more creatures
	// with different powers, put a +1/+1 counter on the chosen creature you control. Then the chosen creatures fight each other.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			_T("1") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));

	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDuelforDominanceCard::BeforeFight));
	AddSpell(cpSpell.GetPointer());
}

bool CDuelforDominanceCard::BeforeFight(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleTargetAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleTargetAction)
		return true;

	CCountedCardContainer mine, theirs;
	pDoubleTargetAction->GetTargetGroup1().GetCardSubjects(mine);
	pDoubleTargetAction->GetTargetGroup2().GetCardSubjects(theirs);
	CCard* pMine = mine.GetSize() > 0 ? mine.GetAt(0) : NULL;
	CCard* pTheirs = theirs.GetSize() > 0 ? theirs.GetAt(0) : NULL;

	if (pMine && pMine->GetZoneId() == ZoneId::Battlefield && HasCoven(pAction->GetController()))
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pMine);
	if (pMine && pTheirs)
		Fight(pMine, pTheirs);
	return false;
}

//____________________________________________________________________________
//
CElectricRevelationCard::CElectricRevelationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Electric Revelation"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, discard a card. Draw two cards.
	AddInstant(this, _T("2") RED_MANA_TEXT, &CElectricRevelationCard::BeforeDraw)
		->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	// Flashback {3}{R} (and the additional cost)
	CGenericSpell* pSpell = AddInstant(this, _T("3") RED_MANA_TEXT, &CElectricRevelationCard::BeforeDraw);
	pSpell->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	SetFlashback(pSpell);
}

bool CElectricRevelationCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CFadingHopeCard::CFadingHopeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fading Hope"), CardType::Instant, nID)
{
	// Return target creature to its owner's hand. If its mana value was 3 or less, scry 1.
	AddCreatureInstant(this, BLUE_MANA_TEXT, Characteristic::Negative, &CFadingHopeCard::BeforeBounce);
}

bool CFadingHopeCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	int nManaValue = pCard->GetConvertedManaCost();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (nManaValue <= 3)
		CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CFaithfulMendingCard::CFaithfulMendingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Faithful Mending"), CardType::Instant, nID)
{
	// You gain 2 life, draw two cards, then discard two cards.
	AddInstant(this, WHITE_MANA_TEXT BLUE_MANA_TEXT, &CFaithfulMendingCard::BeforeLoot);
	// Flashback {1}{W}{U}
	SetFlashback(AddInstant(this, _T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, &CFaithfulMendingCard::BeforeLoot));
}

bool CFaithfulMendingCard::BeforeLoot(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	GainLife(this, pController, 2);
	DrawCards(GetGame(), pController, 2);
	DiscardCards(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CFatefulAbsenceCard::CFatefulAbsenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fateful Absence"), CardType::Instant, nID)
{
	// Destroy target creature or planeswalker. Its controller investigates.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("1") WHITE_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFatefulAbsenceCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CFatefulAbsenceCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CPlayer* pController = pCard->GetController();
	DestroyPermanent(pCard, pAction->GetController());
	Investigate(GetGame(), pController);
	return false;
}

//____________________________________________________________________________
//
CFlareofFaithCard::CFlareofFaithCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Flare of Faith"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 until end of turn. If it's a Human, instead it gets +3/+3 and gains indestructible until end of
	// turn.
	AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CFlareofFaithCard::BeforePump);
}

bool CFlareofFaithCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (CreatureTypeComparer(CREATURE_TYPE(Human), false)(pCard))
	{
		PumpCreature(pCard, 3, 3);
		pCard->GetCardKeyword()->AddIndestructible(TRUE);
	}
	else
		PumpCreature(pCard, 2, 2);
	return false;
}

//____________________________________________________________________________
//
CFliptheSwitchCard::CFliptheSwitchCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Flip the Switch"), CardType::Instant, nID)
{
	// Counter target spell unless its controller pays {4}. Create a 2/2 black Zombie creature token with decayed.
	// (as Mana Leak; partial: if the controller pays {4}, the token isn't created)
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant,
			_T("2") BLUE_MANA_TEXT,
			new TrueCardComparer));
	cpSpell->SetCanBeDenied();
	cpSpell->GetDenialCost().SetManaCost(_T("4"));
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFliptheSwitchCard::BeforeCounter));
	AddSpell(cpSpell.GetPointer());
}

bool CFliptheSwitchCard::BeforeCounter(CAbilityAction* pAction)
{
	CreateDecayedZombie(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGeistwaveCard::CGeistwaveCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Geistwave"), CardType::Instant, nID)
{
	// Return target nonland permanent to its owner's hand. If you controlled that permanent, draw a card.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("1") BLUE_MANA_TEXT,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGeistwaveCard::BeforeBounce));
	AddSpell(cpSpell.GetPointer());
}

bool CGeistwaveCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	BOOL bYours = (pCard->GetController() == pAction->GetController());
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (bYours)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CInfernalGraspCard::CInfernalGraspCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Infernal Grasp"), CardType::Instant, nID)
{
	// Destroy target creature. You lose 2 life.
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &CInfernalGraspCard::BeforeDestroy);
}

bool CInfernalGraspCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	LoseLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CLunarFrenzyCard::CLunarFrenzyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lunar Frenzy"), CardType::Instant, nID)
{
	// Target creature you control gets +X/+0 and gains first strike and trample until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, RED_MANA_TEXT, Characteristic::Positive, &CLunarFrenzyCard::BeforePump);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	SetX(pSpell);
}

bool CLunarFrenzyCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, GetX(pAction), 0, CreatureKeyword::FirstStrike | CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CMemoryDelugeCard::CMemoryDelugeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Memory Deluge"), CardType::Instant, nID)
{
	// Look at the top X cards of your library, where X is the amount of mana spent to cast this spell. Put two of them into your
	// hand and the rest on the bottom of your library in a random order.
	// Partial: the rest go to the bottom in the order you choose.
	AddInstant(this, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CMemoryDelugeCard::BeforeLook);
	// Flashback {5}{U}{U}
	SetFlashback(AddInstant(this, _T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CMemoryDelugeCard::BeforeLookFlashback));
}

bool CMemoryDelugeCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 4, 2, 2, CCardFilter::GetFilter(_T("cards")));
	return true;
}

bool CMemoryDelugeCard::BeforeLookFlashback(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 7, 2, 2, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CMightoftheOldWaysCard::CMightoftheOldWaysCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Might of the Old Ways"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 until end of turn. Coven - Then if you control three or more creatures with different powers,
	// draw a card.
	AddCreatureInstant(this, _T("1") GREEN_MANA_TEXT, Characteristic::Positive, &CMightoftheOldWaysCard::BeforePump);
}

bool CMightoftheOldWaysCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 2, 2);
	if (HasCoven(pAction->GetController()))
		DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CMoonragersSlashCard::CMoonragersSlashCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Moonrager's Slash"), CardType::Instant, nID)
{
	// Moonrager's Slash deals 3 damage to any target.
	CTargetChgLifeSpell* pSpell = AddDamageInstant(this, _T("2") RED_MANA_TEXT, 3, NewCreatureOrPlaneswalkerComparer(), TRUE);
	AddPlayableIf(this, pSpell, &CMoonragersSlashCard::CanCastAtDay);

	// This spell costs {2} less to cast if it's night. (a second spell, as Academy Journeymage)
	pSpell = AddDamageInstant(this, RED_MANA_TEXT, 3, NewCreatureOrPlaneswalkerComparer(), TRUE);
	pSpell->SetMainSpell(FALSE);
	AddPlayableIf(this, pSpell, &CMoonragersSlashCard::CanCastAtNight);
}

BOOL CMoonragersSlashCard::CanCastAtDay(BOOL bIncludeTricks)
{
	return !IsNight(GetGame());
}

BOOL CMoonragersSlashCard::CanCastAtNight(BOOL bIncludeTricks)
{
	return IsNight(GetGame());
}

//____________________________________________________________________________
//
CNeonatesRushCard::CNeonatesRushCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Neonate's Rush"), CardType::Instant, nID)
{
	// Neonate's Rush deals 1 damage to target creature and 1 damage to its controller. Draw a card.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("2") RED_MANA_TEXT, Characteristic::Negative, &CNeonatesRushCard::BeforeDamage);
	AddPlayableIf(this, pSpell, &CNeonatesRushCard::WithoutVampire);

	// This spell costs {1} less to cast if you control a Vampire. (a second spell)
	pSpell = AddCreatureInstant(this, _T("1") RED_MANA_TEXT, Characteristic::Negative, &CNeonatesRushCard::BeforeDamage);
	pSpell->SetMainSpell(FALSE);
	AddPlayableIf(this, pSpell, &CNeonatesRushCard::WithVampire);
}

BOOL CNeonatesRushCard::WithVampire(BOOL bIncludeTricks)
{
	if (!GetController())
		return FALSE;
	const CCountedCardContainer& battlefield = GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature() && CreatureTypeComparer(CREATURE_TYPE(Vampire), false)(battlefield.GetAt(i)))
			return TRUE;
	return FALSE;
}

BOOL CNeonatesRushCard::WithoutVampire(BOOL bIncludeTricks)
{
	return !WithVampire(bIncludeTricks);
}

bool CNeonatesRushCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CPlayer* pController = pCard->GetController();
		DealDamageToCreature(this, pCard, 1);
		DealDamageToPlayer(this, pController, 1);
	}
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
COliviasMidnightAmbushCard::COliviasMidnightAmbushCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Olivia's Midnight Ambush"), CardType::Instant, nID)
{
	// Target creature gets -2/-2 until end of turn. If it's night, that creature gets -13/-13 until end of turn instead.
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &COliviasMidnightAmbushCard::BeforeShrink);
}

bool COliviasMidnightAmbushCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	int n = IsNight(GetGame()) ? 13 : 2;
	PumpCreature(pCard, -n, -n);
	return false;
}

//____________________________________________________________________________
//
COtherworldlyGazeCard::COtherworldlyGazeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Otherworldly Gaze"), CardType::Instant, nID)
{
	// Surveil 3.
	AddInstant(this, BLUE_MANA_TEXT, &COtherworldlyGazeCard::BeforeSurveil);
	// Flashback {1}{U}
	SetFlashback(AddInstant(this, _T("1") BLUE_MANA_TEXT, &COtherworldlyGazeCard::BeforeSurveil));
}

bool COtherworldlyGazeCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 3, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPlaywithFireCard::CPlaywithFireCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Play with Fire"), CardType::Instant, nID)
{
	// Play with Fire deals 2 damage to any target. If a player is dealt damage this way, scry 1.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), TRUE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPlaywithFireCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CPlaywithFireCard::BeforeDamage(CAbilityAction* pAction)
{
	BOOL bPlayer = (pAction->GetAssociatedCard() == NULL && pAction->GetAssociatedPlayer() != NULL);
	DealDamageToAnyTarget(this, pAction, 2);
	if (bPlayer)
		CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CRazetheEffigyCard::CRazetheEffigyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Raze the Effigy"), CardType::Instant, nID)
{
	// Choose one -
	// * Destroy target artifact.
	AddMoveInstant(this, RED_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), ZoneId::Graveyard, MoveType::Destroy)
		->SetAbilityText(_T("Destroy target artifact. Casts"));
	// * Target attacking creature gets +2/+2 until end of turn.
	CTargetChgPwrTghAttrSpell* pSpell = AddPumpInstant(this, RED_MANA_TEXT, 2, 2);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	pSpell->SetAbilityText(_T("Target attacking creature gets +2/+2 until end of turn. Casts"));
}

//____________________________________________________________________________
//
CRevengeoftheDrownedCard::CRevengeoftheDrownedCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Revenge of the Drowned"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRevengeoftheDrownedCard::OnSelected))
{
	// Target creature's owner puts it on their choice of the top or bottom of their library. You create a 2/2 black Zombie
	// creature token with decayed.
	AddCreatureInstant(this, _T("3") BLUE_MANA_TEXT, Characteristic::Negative, &CRevengeoftheDrownedCard::BeforeTuck);
}

bool CRevengeoftheDrownedCard::BeforeTuck(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		// The owner chooses the top or the bottom
		std::vector<SelectionEntry> entries;
		{
			SelectionEntry entry;
			entry.dwContext = 1;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Put %s on top of the library"), (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		{
			SelectionEntry entry;
			entry.dwContext = 0;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Put %s on the bottom of the library"), (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pCard->GetOwner(), (DWORD)pCard);
	}
	CreateDecayedZombie(GetGame(), pAction->GetController());
	return false;
}

void CRevengeoftheDrownedCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	BOOL bTop = TRUE;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			bTop = (it->dwContext == 1);

	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others);
	pModifier.SetToTop(bTop);
	pModifier.ApplyTo(pCard);
}

//____________________________________________________________________________
//
CRiteofHarmonyCard::CRiteofHarmonyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rite of Harmony"), CardType::Instant, nID)
	, m_nTurn(-1)
{
	// Whenever a creature or enchantment you control enters this turn, draw a card.
	AddInstant(this, GREEN_MANA_TEXT WHITE_MANA_TEXT, &CRiteofHarmonyCard::BeforeResolution);
	// Flashback {2}{G}{W}
	SetFlashback(AddInstant(this, _T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT, &CRiteofHarmonyCard::BeforeResolution));

	// The delayed triggered ability belongs to this card in the graveyard or in exile (after flashback)
	ZoneId zones[] = { ZoneId::Graveyard, ZoneId::Exile };
	for (int z = 0; z < 2; ++z)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(
			::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetPlayableFrom(zones[z]);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRiteofHarmonyCard::SetEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRiteofHarmonyCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRiteofHarmonyCard::BeforeResolution(CAbilityAction* pAction)
{
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CRiteofHarmonyCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn || !pCard || pCard->GetController() != GetOwner())
		return false;
	if (GetZoneId() != ZoneId::Graveyard && GetZoneId() != ZoneId::Exile)
		return false;
	return pCard->GetCardType().IsCreature() || pCard->GetCardType().IsEnchantment();
}

bool CRiteofHarmonyCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), GetOwner(), 1);
	return true;
}

//____________________________________________________________________________
//
CRitualofHopeCard::CRitualofHopeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ritual of Hope"), CardType::Instant, nID)
{
	// Creatures you control get +1/+1 until end of turn. Coven - If you control three or more creatures with different powers,
	// creatures you control get +2/+1 until end of turn instead.
	AddInstant(this, _T("1") WHITE_MANA_TEXT, &CRitualofHopeCard::BeforePump);
}

bool CRitualofHopeCard::BeforePump(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nPower = HasCoven(pController) ? 2 : 1;
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	CCountedCardContainer creatures;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature())
			creatures.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), nPower, 1);
	return true;
}

//____________________________________________________________________________
//
CRottenReunionCard::CRottenReunionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rotten Reunion"), CardType::Instant, nID)
{
	// Exile up to one target card from a graveyard. Create a 2/2 black Zombie creature token with decayed.
	AddReunionSpell(BLACK_MANA_TEXT);
	// Flashback {1}{B}
	SetFlashback(AddReunionSpell(_T("1") BLACK_MANA_TEXT));
}

CSpell* CRottenReunionCard::AddReunionSpell(LPCTSTR strCost)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			strCost,
			new TrueCardComparer, FALSE));

	cpSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRottenReunionCard::BeforeExile));
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

bool CRottenReunionCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	CreateDecayedZombie(GetGame(), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CSacredFireCard::CSacredFireCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sacred Fire"), CardType::Instant, nID)
{
	// Sacred Fire deals 2 damage to any target and you gain 2 life.
	AddFireSpell(RED_MANA_TEXT WHITE_MANA_TEXT);
	// Flashback {4}{R}{W}
	SetFlashback(AddFireSpell(_T("4") RED_MANA_TEXT WHITE_MANA_TEXT));
}

CSpell* CSacredFireCard::AddFireSpell(LPCTSTR strCost)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			strCost,
			NewCreatureOrPlaneswalkerComparer(), TRUE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSacredFireCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

bool CSacredFireCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CSecretsoftheKeyCard::CSecretsoftheKeyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Secrets of the Key"), CardType::Instant, nID)
{
	// Investigate. If this spell was cast from a graveyard, investigate twice instead.
	AddInstant(this, BLUE_MANA_TEXT, &CSecretsoftheKeyCard::BeforeInvestigate);
	// Flashback {3}{U}
	SetFlashback(AddInstant(this, _T("3") BLUE_MANA_TEXT, &CSecretsoftheKeyCard::BeforeInvestigateTwice));
}

bool CSecretsoftheKeyCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

bool CSecretsoftheKeyCard::BeforeInvestigateTwice(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CStartleCard::CStartleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Startle"), CardType::Instant, nID)
{
	// Target creature gets -2/-0 until end of turn. Create a 2/2 black Zombie creature token with decayed. Draw a card.
	AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT, Characteristic::Negative, &CStartleCard::BeforeShrink);
}

bool CStartleCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -2, 0);
	CreateDecayedZombie(GetGame(), pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CStolenVitalityCard::CStolenVitalityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Stolen Vitality"), CardType::Instant, nID)
{
	// Target creature gets +3/+1 until end of turn. If it's your turn, that creature gains trample until end of turn. Otherwise,
	// it gains first strike until end of turn.
	AddCreatureInstant(this, _T("1") RED_MANA_TEXT, Characteristic::Positive, &CStolenVitalityCard::BeforePump);
}

bool CStolenVitalityCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	BOOL bYourTurn = (GetGame()->GetActivePlayer() == pAction->GetController());
	PumpCreature(pCard, 3, 1, bYourTurn ? CreatureKeyword::Trample : CreatureKeyword::FirstStrike);
	return false;
}

//____________________________________________________________________________
//
CSungoldBarrageCard::CSungoldBarrageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sungold Barrage"), CardType::Instant, nID)
{
	// Destroy target creature with toughness 4 or greater.
	AddMoveInstant(this, _T("2") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new CreatureToughnessComparer<std::greater_equal<int>>(4)),
		ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CThrabenExorcismCard::CThrabenExorcismCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Thraben Exorcism"), CardType::Instant, nID)
{
	// Exile target Spirit, creature with disturb, or enchantment.
	AddMoveInstant(this, _T("1") WHITE_MANA_TEXT, new SpiritDisturbEnchantmentComparer, ZoneId::Exile, MoveType::Others);
}

//____________________________________________________________________________
//
CTurntheEarthCard::CTurntheEarthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Turn the Earth"), CardType::Instant, nID)
{
	// Choose up to three target cards in graveyards. The owners of those cards shuffle them into their libraries. You gain 2
	// life.
	AddTurnSpell(GREEN_MANA_TEXT);
	// Flashback {1}{G}
	SetFlashback(AddTurnSpell(_T("1") GREEN_MANA_TEXT));
}

CSpell* CTurntheEarthCard::AddTurnSpell(LPCTSTR strCost)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			strCost,
			new TrueCardComparer, FALSE));

	cpSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting()->SetSubjectCount(0, 3);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Neutral);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTurntheEarthCard::BeforeShuffle));
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

bool CTurntheEarthCard::BeforeShuffle(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		CPlayer* pOwner = pCard->GetOwner();
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others).ApplyTo(pCard);
		pOwner->GetZoneById(ZoneId::Library)->Shuffle();
	}
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAdelineResplendentCatharCard::CAdelineResplendentCatharCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Adeline, Resplendent Cathar"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Knight), nID, _T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(0), Life(4))
	, m_nLastTurn(-1)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Adeline's power is equal to the number of creatures you control.
	{
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield, new AnyCreatureComparer));
		cpAbility->SetChangePowerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you attack, for each opponent, create a 1/1 white Human creature token that's tapped and attacking that player or
	// a planeswalker they control.
	// Partial: the tokens are created tapped, but not attacking.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAdelineResplendentCatharCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAdelineResplendentCatharCard::BeforeTokens));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAdelineResplendentCatharCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature, AttackSubject attacked) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn == m_nLastTurn)
		return false;
	m_nLastTurn = nTurn;
	return true;
}

bool CAdelineResplendentCatharCard::BeforeTokens(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		if (GetGame()->GetPlayer(ip) == pController)
			continue;
		CCountedCardContainer tokens;
		CTokenCreationModifier(GetGame(), _T("Human (C)"), 62013, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
		for (int i = 0; i < tokens.GetSize(); ++i)
			if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
				CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	}
	return true;
}

//____________________________________________________________________________
//
CAmbitiousFarmhandCard::CAmbitiousFarmhandCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Ambitious Farmhand"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1), Power(3), Life(3), _T("Seasoned Cathar"))
	, m_PlainsFilter(_T("a basic Plains card"), _T("basic Plains cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Plains, false)))
{
	// When this creature enters, you may search your library for a basic Plains card, reveal it, put it into your hand, then
	// shuffle.
	AddEnterIfTrigger(this, &CAmbitiousFarmhandCard::SetEnterContext, &CAmbitiousFarmhandCard::BeforeSearch);

	// Coven - {1}{W}{W}: Transform this creature. Activate only if you control three or more creatures with different powers.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT));

		cpAbility->SetAbilityText(_T("Coven - Transform this creature. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAmbitiousFarmhandCard::BeforeTransform));
		AddPlayableIf(this, cpAbility.GetPointer(), &CAmbitiousFarmhandCard::CanTransform);
		AddAbility(cpAbility.GetPointer());
	}

	// Seasoned Cathar: 3/3 Human Knight with lifelink
	SetSecondFaceTypes(this, SingleCreatureType::Knight, SingleCreatureType::Peasant);
	AddCardModifier(new CCardKeywordModifier(CardKeyword::Lifelink, TRUE, FALSE));
}

bool CAmbitiousFarmhandCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CAmbitiousFarmhandCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_PlainsFilter);
	return true;
}

BOOL CAmbitiousFarmhandCard::CanTransform(BOOL bIncludeTricks)
{
	return !GetOrientation()->IsSecondFaced() && GetController() && HasCoven(GetController());
}

bool CAmbitiousFarmhandCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

CSeasonedCatharCard::CSeasonedCatharCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Seasoned Cathar"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T(""), Power(3), Life(3), Power(1), Life(1), _T("Ambitious Farmhand"))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CBelovedBeggarCard::CBelovedBeggarCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Beloved Beggar"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("1") WHITE_MANA_TEXT, Power(0), Life(4), Power(4), Life(4), _T("Generous Soul"))
	, m_Disturb(this)
{
	// Disturb {4}{W}{W}
	m_Disturb.AddDisturbSpell(_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT);

	// Generous Soul: 4/4 Spirit with flying and vigilance (the exile is in CDisturbSupport)
	SetSecondFaceTypes(this, SingleCreatureType::Spirit, SingleCreatureType::Human, SingleCreatureType::Peasant);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying | CreatureKeyword::Vigilance);
}

CGenerousSoulCard::CGenerousSoulCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Generous Soul"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T(""), Power(4), Life(4), Power(0), Life(4), _T("Beloved Beggar"))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
}

//____________________________________________________________________________
//
CBereavedSurvivorCard::CBereavedSurvivorCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Bereaved Survivor"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(1), Power(3), Life(2), _T("Dauntless Avenger"))
{
	// When another creature you control dies, transform this creature.
	AddAnotherCreatureDiesTrigger(this, &CBereavedSurvivorCard::SetDiesContext, &CBereavedSurvivorCard::BeforeTransform);

	// Dauntless Avenger: Whenever this creature attacks, return target creature card with mana value 2 or less from your
	// graveyard to the battlefield tapped and attacking.
	// Partial: it returns tapped, but not attacking.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
									 CWhenSelfAttackedBlocked::AttackEventCallback,
									 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(
			new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(2)));
		cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBereavedSurvivorCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBereavedSurvivorCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}

	SetSecondFaceTypes(this, SingleCreatureType::Soldier, SingleCreatureType::Peasant);
}

bool CBereavedSurvivorCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && !GetOrientation()->IsSecondFaced();
}

bool CBereavedSurvivorCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CBereavedSurvivorCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CBereavedSurvivorCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController());
	pModifier.SetTapped(TRUE);
	pModifier.ApplyTo(pCard);
	return false;
}

CDauntlessAvengerCard::CDauntlessAvengerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Dauntless Avenger"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T(""), Power(3), Life(2), Power(2), Life(1), _T("Bereaved Survivor"))
{
	AddCardType(CardType::White, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CBrutalCatharCard::CBrutalCatharCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Brutal Cathar"), CardType::Creature, CREATURE_TYPE3(Human, Soldier, Werewolf), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2), Power(3), Life(3), _T("Moonrage Brute"))
	, m_DayNight(this)
{
	// Whenever this creature enters or transforms into Brutal Cathar, exile target creature an opponent controls until this
	// creature leaves the battlefield.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
									 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBrutalCatharCard::SetEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrutalCatharCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
	{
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
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBrutalCatharCard::SetTransformContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrutalCatharCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
	AddLeaveTrigger(this, &CBrutalCatharCard::BeforeReturn);

	// Daybound (CDayNightSupport)

	// Moonrage Brute: 3/3 Werewolf with first strike
	// Partial: without "Ward-Pay 3 life" (the ward would also be on the front face)
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human, SingleCreatureType::Soldier);
	SetSecondFaceKeywords(this, CreatureKeyword::FirstStrike);
}

bool CBrutalCatharCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CBrutalCatharCard::SetTransformContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	// Transformed into Brutal Cathar (the front face)
	return GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced();
}

bool CBrutalCatharCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CBrutalCatharCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

CMoonrageBruteCard::CMoonrageBruteCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Moonrage Brute"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(3), Life(3), Power(2), Life(2), _T("Brutal Cathar"))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFirstStrike(FALSE);
}

//____________________________________________________________________________
//
CCandlegroveWitchCard::CCandlegroveWitchCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Candlegrove Witch"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Coven - At the beginning of combat on your turn, if you control three or more creatures with different powers, this
	// creature gains flying until end of turn.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CCandlegroveWitchCard::SetCovenContext, &CCandlegroveWitchCard::BeforeFlying);
}

bool CCandlegroveWitchCard::SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController() && HasCoven(GetController());
}

bool CCandlegroveWitchCard::BeforeFlying(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CCatharCommandoCard::CCatharCommandoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cathar Commando"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// {1}, Sacrifice this creature: Destroy target artifact or enchantment.
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this, _T("1"),
			new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false),
			ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));

	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CCelestusSanctifierCard::CCelestusSanctifierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Celestus Sanctifier"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
	, m_DayNight(this, FALSE)
{
	// If it's neither day nor night, it becomes day as this creature enters. (CDayNightSupport)

	// Whenever day becomes night or night becomes day, look at the top two cards of your library. Put one of them into your
	// graveyard.
	AddDayNightTrigger(this, &CCelestusSanctifierCard::BeforeLook);
}

bool CCelestusSanctifierCard::BeforeLook(CAbilityAction* pAction)
{
	// (as Ral, Izzet Viceroy: one card into the graveyard, the other back on top)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 2, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(1), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("cards")),
		ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Library, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CChaplainofAlmsCard::CChaplainofAlmsCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Chaplain of Alms"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		WHITE_MANA_TEXT, Power(1), Life(1), Power(2), Life(1), _T("Chapel Shieldgeist"))
	, m_Ward(this)
	, m_Disturb(this)
{
	// First strike. Ward {1}
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	m_Ward.SetManaCost(_T("1"));

	// Disturb {3}{W}
	m_Disturb.AddDisturbSpell(_T("3") WHITE_MANA_TEXT);

	// Chapel Shieldgeist: 2/1 Spirit Cleric with flying and first strike
	// Partial: "Each creature you control has ward {1}" only gives ward to itself (the ward of the front face).
	SetSecondFaceTypes(this, SingleCreatureType::Spirit, SingleCreatureType::Human);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying);
}

CChapelShieldgeistCard::CChapelShieldgeistCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Chapel Shieldgeist"), CardType::Creature, CREATURE_TYPE2(Spirit, Cleric), nID,
		_T(""), Power(2), Life(1), Power(1), Life(1), _T("Chaplain of Alms"))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddFirstStrike(FALSE);
}

//____________________________________________________________________________
//
CClarionCatharsCard::CClarionCatharsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Clarion Cathars"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, create a 1/1 white Human creature token.
	AddEnterTrigger(this, &CClarionCatharsCard::BeforeToken);
}

bool CClarionCatharsCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Human (C)"), 62013, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDuelcraftTrainerCard::CDuelcraftTrainerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Duelcraft Trainer"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// Coven - At the beginning of combat on your turn, if you control three or more creatures with different powers, target
	// creature you control gains double strike until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CDuelcraftTrainerCard::SetCovenContext,
		&CDuelcraftTrainerCard::BeforeDoubleStrike, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CDuelcraftTrainerCard::SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController() && HasCoven(GetController());
}

bool CDuelcraftTrainerCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 0, 0, CreatureKeyword::DoubleStrike);
	return false;
}

//____________________________________________________________________________
//
CGavonyDawnguardCard::CGavonyDawnguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gavony Dawnguard"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
	, m_Ward(this)
	, m_DayNight(this, FALSE)
	, m_CreatureFilter(_T("a creature card with mana value 3 or less"), _T("creature cards with mana value 3 or less"),
		new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(3)))
{
	// Ward {1}
	m_Ward.SetManaCost(_T("1"));

	// If it's neither day nor night, it becomes day as this creature enters. (CDayNightSupport)

	// Whenever day becomes night or night becomes day, look at the top four cards of your library. You may reveal a creature card
	// with mana value 3 or less from among them and put it into your hand. Put the rest on the bottom of your library in any
	// order.
	AddDayNightTrigger(this, &CGavonyDawnguardCard::BeforeLook);
}

bool CGavonyDawnguardCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 4, 0, 1, &m_CreatureFilter);
	return true;
}

//____________________________________________________________________________
//
CGavonySilversmithCard::CGavonySilversmithCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gavony Silversmith"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// When this creature enters, put a +1/+1 counter on each of up to two target creatures. (as Naya Sojourners)
	typedef
		TTriggeredTargetAbility< CTriggeredModifyCardAbility, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetCardModifiers().push_back(new CCardCounterModifier(_T("+1/+1"), +1, false));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetSubjectCount(0, 2);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGavonyTrapperCard::CGavonyTrapperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gavony Trapper"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		WHITE_MANA_TEXT, Power(0), Life(2))
{
	// {2}, {T}: Tap target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T("2"),
			new AnyCreatureComparer, FALSE));

	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGavonyTrapperCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CGavonyTrapperCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CIntrepidAdversaryCard::CIntrepidAdversaryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Intrepid Adversary"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature enters, you may pay {1}{W} any number of times. When you pay this cost one or more times, put that many
	// valor counters on this creature.
	// Partial: the cost can be paid only once.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetResolutionCost(_T("1") WHITE_MANA_TEXT);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIntrepidAdversaryCard::BeforeValor));
		AddAbility(cpAbility.GetPointer());
	}

	// Creatures you control get +1/+1 for each valor counter on this creature. (one bonus for each number of counters)
	for (int n = 1; n <= 5; ++n)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+1), Life(+1)));
		cpAbility->GetEnchantmentCardFilter().AddComparer(new ValorCountersComparer(this, n));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
}

bool CIntrepidAdversaryCard::BeforeValor(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("valor counter"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CLoyalGryffCard::CLoyalGryffCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Loyal Gryff"), CardType::Creature, CREATURE_TYPE(Hippogriff), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_OtherCreatureFilter(_T("another creature you control"), _T("other creatures you control"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, you may return another creature you control to its owner's hand.
	AddEnterTrigger(this, &CLoyalGryffCard::BeforeReturn);
}

bool CLoyalGryffCard::BeforeReturn(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Battlefield, 0, 1, &m_OtherCreatureFilter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CLunarchVeteranCard::CLunarchVeteranCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Lunarch Veteran"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		WHITE_MANA_TEXT, Power(1), Life(1), Power(1), Life(1), _T("Luminous Phantom"))
	, m_Disturb(this)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	// Whenever another creature you control enters, you gain 1 life.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLunarchVeteranCard::SetEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLunarchVeteranCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}

	// Disturb {1}{W}
	m_Disturb.AddDisturbSpell(_T("1") WHITE_MANA_TEXT);

	// Luminous Phantom: 1/1 Spirit Cleric with flying and "Whenever another creature you control leaves the battlefield, you gain
	// 1 life."
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::_AllZones));

		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLunarchVeteranCard::SetLeaveContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLunarchVeteranCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}
	SetSecondFaceTypes(this, SingleCreatureType::Spirit, SingleCreatureType::Human);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying);
}

bool CLunarchVeteranCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && !GetOrientation()->IsSecondFaced();
}

bool CLunarchVeteranCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && GetOrientation()->IsSecondFaced() && moveType != MoveType::Phasing;
}

bool CLunarchVeteranCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

CLuminousPhantomCard::CLuminousPhantomCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Luminous Phantom"), CardType::Creature, CREATURE_TYPE2(Spirit, Cleric), nID,
		_T(""), Power(1), Life(1), Power(1), Life(1), _T("Lunarch Veteran"))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CMourningPatrolCard::CMourningPatrolCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Mourning Patrol"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3), Power(2), Life(1), _T("Morning Apparition"))
	, m_Disturb(this)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Disturb {3}{W}
	m_Disturb.AddDisturbSpell(_T("3") WHITE_MANA_TEXT);

	// Morning Apparition: 2/1 Spirit Soldier with flying and vigilance
	SetSecondFaceTypes(this, SingleCreatureType::Spirit, SingleCreatureType::Human);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying);
}

CMorningApparitionCard::CMorningApparitionCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Morning Apparition"), CardType::Creature, CREATURE_TYPE2(Spirit, Soldier), nID,
		_T(""), Power(2), Life(1), Power(2), Life(3), _T("Mourning Patrol"))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
}

//____________________________________________________________________________
//
COdricsOutriderCard::COdricsOutriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Odric's Outrider"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(4))
{
	// Whenever this creature or another creature you control dies, put a +1/+1 counter on target creature you control.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COdricsOutriderCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COdricsOutriderCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool COdricsOutriderCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != NULL;
}

bool COdricsOutriderCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CRitualGuardianCard::CRitualGuardianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ritual Guardian"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// Coven - At the beginning of combat on your turn, if you control three or more creatures with different powers, this
	// creature gains lifelink until end of turn.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CRitualGuardianCard::SetCovenContext, &CRitualGuardianCard::BeforeLifelink);
}

bool CRitualGuardianCard::SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController() && HasCoven(GetController());
}

bool CRitualGuardianCard::BeforeLifelink(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCardKeyword()->AddLifelink(TRUE);
	return true;
}

//____________________________________________________________________________
//
CSearchPartyCaptainCard::CSearchPartyCaptainCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Search Party Captain"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// This spell costs {1} less to cast for each creature you attacked with this turn. (one version for each reduction)
	AddCountReductionSpells(this, m_Reductions, 3, WHITE_MANA_TEXT, 1, &CountAttackedThisTurn);

	// When this creature enters, draw a card.
	AddEnterTrigger(this, &CSearchPartyCaptainCard::BeforeDraw);
}

bool CSearchPartyCaptainCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSigardianSaviorCard::CSigardianSaviorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Sigardian Savior"), CardType::Creature, CREATURE_TYPE(Angel), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
	, m_ReturnFilter(_T("a creature card with mana value 2 or less"), _T("creature cards with mana value 2 or less"),
		new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(2)))
{
	// When this creature enters, if you cast it, return up to two target creature cards with mana value 2 or less from your
	// graveyard to the battlefield.
	// Partial: the cards are chosen as the ability resolves (they aren't targeted).
	AddEnterIfTrigger(this, &CSigardianSaviorCard::SetCastContext, &CSigardianSaviorCard::BeforeReturn);
}

bool CSigardianSaviorCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CSigardianSaviorCard::BeforeReturn(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Graveyard, 0, 2, &m_ReturnFilter, ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CSoulGuideGryffCard::CSoulGuideGryffCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Soul-Guide Gryff"), CardType::Creature, CREATURE_TYPE2(Hippogriff, Spirit), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, exile up to one target card from a graveyard.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSoulGuideGryffCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetSubjectCount(0, 1);
}

bool CSoulGuideGryffCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSungoldSentinelCard::CSungoldSentinelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sungold Sentinel"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// Whenever this creature enters or attacks, exile up to one target card from a graveyard.
	{
		CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSungoldSentinelCard::BeforeExile, false, Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
		pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
		pTargeting->SetSubjectCount(0, 1);
	}
	{
		CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CSungoldSentinelCard::BeforeExile, Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
		pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
		pTargeting->SetSubjectCount(0, 1);
	}

	// Coven - {1}{W}: Choose a color. This creature gains hexproof from that color until end of turn and can't be blocked by
	// creatures of that color this turn. Activate only if you control three or more creatures with different powers.
	// Not implemented: hexproof from a color can't be given until end of turn.
}

bool CSungoldSentinelCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CUnrulyMobCard::CUnrulyMobCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unruly Mob"), CardType::Creature, CREATURE_TYPE(Human), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Whenever another creature you control dies, put a +1/+1 counter on this creature.
	AddAnotherCreatureDiesTrigger(this, &CUnrulyMobCard::SetDiesContext, &CUnrulyMobCard::BeforeCounter);
}

bool CUnrulyMobCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this;
}

bool CUnrulyMobCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBirdAdmirerCard::CBirdAdmirerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Bird Admirer"), CardType::Creature, CREATURE_TYPE3(Human, Archer, Werewolf), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(4), Power(3), Life(5), _T("Wing Shredder"))
	, m_DayNight(this)
{
	// Reach. Daybound (CDayNightSupport)
	GetCreatureKeyword()->AddReach(FALSE);

	// Wing Shredder: 3/5 Werewolf with reach
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human, SingleCreatureType::Archer);
}

CWingShredderCard::CWingShredderCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Wing Shredder"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(3), Life(5), Power(1), Life(4), _T("Bird Admirer"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddReach(FALSE);
}

//____________________________________________________________________________
//
CBoundingWolfCard::CBoundingWolfCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bounding Wolf"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
{
	// Flash. Reach
	GetCardKeyword()->AddFlash(FALSE);
	GetCreatureKeyword()->AddReach(FALSE);
}

//____________________________________________________________________________
//
CBriarbridgeTrackerCard::CBriarbridgeTrackerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Briarbridge Tracker"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, investigate.
	AddEnterTrigger(this, &CBriarbridgeTrackerCard::BeforeInvestigate);

	// As long as you control a token, this creature gets +2/+0.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+2), Life(+0)));
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::Token, false));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(1);
	AddAbility(cpAbility.GetPointer());
}

bool CBriarbridgeTrackerCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBroodWeaverCard::CBroodWeaverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brood Weaver"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		_T("3") GREEN_MANA_TEXT, Power(2), Life(4))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature dies, create a 1/2 green Spider creature token with reach.
	AddDiesTrigger(this, &CBroodWeaverCard::BeforeToken);
}

bool CBroodWeaverCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Spider (E)"), 55088, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBurlyBreakerCard::CBurlyBreakerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Burly Breaker"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(5), Power(8), Life(7), _T("Dire-Strain Demolisher"))
	, m_DayNight(this)
	, m_Ward(this)
{
	// Ward {1} (Dire-Strain Demolisher: Ward {3}). Daybound (CDayNightSupport)
	m_Ward.SetCostCallback(CWardSupport::CostCallback(this, &CBurlyBreakerCard::AddWardCost));

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

void CBurlyBreakerCard::AddWardCost(CCost& cost, CCard* pWardCard, CPlayer* pPayer)
{
	cost.SetManaCost(GetOrientation()->IsSecondFaced() ? _T("3") : _T("1"));
}

CDireStrainDemolisherCard::CDireStrainDemolisherCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Dire-Strain Demolisher"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(8), Life(7), Power(6), Life(5), _T("Burly Breaker"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CCandlelitCavalryCard::CCandlelitCavalryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Candlelit Cavalry"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("4") GREEN_MANA_TEXT, Power(5), Life(5))
{
	// Coven - At the beginning of combat on your turn, if you control three or more creatures with different powers, this
	// creature gains trample until end of turn.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CCandlelitCavalryCard::SetCovenContext, &CCandlelitCavalryCard::BeforeTrample);
}

bool CCandlelitCavalryCard::SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController() && HasCoven(GetController());
}

bool CCandlelitCavalryCard::BeforeTrample(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::Trample);
	return true;
}

//____________________________________________________________________________
//
CContortionistTroupeCard::CContortionistTroupeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Contortionist Troupe"), CardType::Creature, CREATURE_TYPE(Human), nID,
		GREEN_MANA_TEXT, Power(0), Life(0))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CContortionistTroupeCard::OnZoneChanged))
	, m_nX(0)
{
	// {X}{G}. This creature enters with X +1/+1 counters on it. (as Ivy Elemental)
	AddPlayableIf(this, GetSpells().GetAt(0), &CContortionistTroupeCard::Never);

	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(this, AbilityType::Creature, GREEN_MANA_TEXT));
	cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CContortionistTroupeCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());

	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Coven - At the beginning of your end step, if you control three or more creatures with different powers, put a +1/+1
	// counter on target creature you control.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::EndStep, &CContortionistTroupeCard::SetCovenContext,
		&CContortionistTroupeCard::BeforeCounter, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CContortionistTroupeCard::BeforeResolution(CAbilityAction* pAction)
{
	m_nX = GetX(pAction);
	return true;
}

void CContortionistTroupeCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;

	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield)
	{
		if (moveType == MoveType::Cast && m_nX > 0)
			CCardCounterModifier(_T("+1/+1"), m_nX).ApplyTo(this);
		m_nX = 0;
	}
}

bool CContortionistTroupeCard::SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return HasCoven(GetController());
}

bool CContortionistTroupeCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CDawnhartMentorCard::CDawnhartMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dawnhart Mentor"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") GREEN_MANA_TEXT, Power(0), Life(4))
{
	// When this creature enters, create a 1/1 white Human creature token.
	AddEnterTrigger(this, &CDawnhartMentorCard::BeforeToken);

	// Coven - {5}{G}: Target creature you control gets +3/+3 and gains trample until end of turn. Activate only if you control
	// three or more creatures with different powers.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T("5") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE));

	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDawnhartMentorCard::BeforePump));
	AddPlayableIf(this, cpAbility.GetPointer(), &CDawnhartMentorCard::CanCoven);
	AddAbility(cpAbility.GetPointer());
}

bool CDawnhartMentorCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Human (C)"), 62013, 1).ApplyTo(pAction->GetController());
	return true;
}

BOOL CDawnhartMentorCard::CanCoven(BOOL bIncludeTricks)
{
	return GetController() && HasCoven(GetController());
}

bool CDawnhartMentorCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 3, 3, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CDawnhartRejuvenatorCard::CDawnhartRejuvenatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dawnhart Rejuvenator"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("3") GREEN_MANA_TEXT, Power(2), Life(4))
{
	// When this creature enters, you gain 3 life.
	AddEnterTrigger(this, &CDawnhartRejuvenatorCard::BeforeGainLife);

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);
}

bool CDawnhartRejuvenatorCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CDeathbonnetSproutCard::CDeathbonnetSproutCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Deathbonnet Sprout"), CardType::Creature, CREATURE_TYPE(Fungus), nID,
		GREEN_MANA_TEXT, Power(1), Life(1), Power(3), Life(3), _T("Deathbonnet Hulk"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDeathbonnetSproutCard::OnSelected))
{
	// At the beginning of your upkeep, mill a card. Then if there are three or more creature cards in your graveyard, transform
	// this creature.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CDeathbonnetSproutCard::SetFrontUpkeepContext, &CDeathbonnetSproutCard::BeforeMill);

	// Deathbonnet Hulk: At the beginning of your upkeep, you may exile a card from a graveyard. If a creature card was exiled this
	// way, put a +1/+1 counter on this creature.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CDeathbonnetSproutCard::SetBackUpkeepContext, &CDeathbonnetSproutCard::BeforeChoose);

	SetSecondFaceTypes(this, SingleCreatureType::Horror, SingleCreatureType::Null);
}

bool CDeathbonnetSproutCard::SetFrontUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CDeathbonnetSproutCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 1);
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced() && CountCreatureCardsInGraveyard(pController) >= 3)
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CDeathbonnetSproutCard::SetBackUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CDeathbonnetSproutCard::BeforeChoose(CAbilityAction* pAction)
{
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
			entry.strText.Format(_T("Exile %s"), (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pAction->GetController());
	return true;
}

void CDeathbonnetSproutCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		BOOL bCreature = pCard->GetCardType().IsCreature();
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
		if (bCreature && GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	}
}

CDeathbonnetHulkCard::CDeathbonnetHulkCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Deathbonnet Hulk"), CardType::Creature, CREATURE_TYPE2(Fungus, Horror), nID,
		_T(""), Power(3), Life(3), Power(1), Life(1), _T("Deathbonnet Sprout"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CEccentricFarmerCard::CEccentricFarmerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Eccentric Farmer"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// When this creature enters, mill three cards, then you may return a land card from your graveyard to your hand.
	AddEnterTrigger(this, &CEccentricFarmerCard::BeforeMill);
}

bool CEccentricFarmerCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 3);
	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, CCardFilter::GetFilter(_T("lands")), ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CHarvesttideSentryCard::CHarvesttideSentryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Harvesttide Sentry"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(1))
	, m_CanBlockFilter(_T("a creature with power 3 or greater"), _T("creatures with power 3 or greater"),
		new CreaturePowerComparer<std::greater_equal<int>>(3))
{
	// Coven - At the beginning of combat on your turn, if you control three or more creatures with different powers, this
	// creature can't be blocked by creatures with power 2 or less this turn.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CHarvesttideSentryCard::SetCovenContext, &CHarvesttideSentryCard::BeforeEvasion);
}

bool CHarvesttideSentryCard::SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController() && HasCoven(GetController());
}

bool CHarvesttideSentryCard::BeforeEvasion(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE, &m_CanBlockFilter);
	return true;
}

//____________________________________________________________________________
//
CHoundTamerCard::CHoundTamerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Hound Tamer"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3), Power(4), Life(4), _T("Untamed Pup"))
	, m_DayNight(this)
{
	// Trample. Daybound (CDayNightSupport)
	GetCreatureKeyword()->AddTrample(FALSE);

	// {3}{G}: Put a +1/+1 counter on target creature. (both faces)
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3") GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
		AddAbility(cpAbility.GetPointer());
	}

	// Untamed Pup: Other Wolves and Werewolves you control have trample.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false), new BackFaceUpComparer(this)),
				Power(+0), Life(+0), CreatureKeyword::Trample));
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

CUntamedPupCard::CUntamedPupCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Untamed Pup"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(4), Life(4), Power(3), Life(3), _T("Hound Tamer"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
COutlandLiberatorCard::COutlandLiberatorCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Outland Liberator"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2), Power(3), Life(3), _T("Frenzied Trapbreaker"))
	, m_DayNight(this)
{
	// {1}, Sacrifice this creature: Destroy target artifact or enchantment. (both faces) Daybound (CDayNightSupport)
	AddSacrificeDestroyArtifactAbility(this, _T("1"));

	// Frenzied Trapbreaker: Whenever this creature attacks, destroy target artifact or enchantment defending player controls.
	// (an artifact or enchantment an opponent controls, as Kogla, the Titan Ape)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
									 CWhenSelfAttackedBlocked::AttackEventCallback,
									 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false));
		cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COutlandLiberatorCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COutlandLiberatorCard::BeforeDestroy));
		AddAbility(cpAbility.GetPointer());
	}

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool COutlandLiberatorCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool COutlandLiberatorCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

CFrenziedTrapbreakerCard::CFrenziedTrapbreakerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Frenzied Trapbreaker"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(3), Life(3), Power(2), Life(2), _T("Outland Liberator"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CPestilentWolfCard::CPestilentWolfCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pestilent Wolf"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// {2}{G}: This creature gains deathtouch until end of turn.
	AddPumpAbility(this, _T("2") GREEN_MANA_TEXT, _T("This creature gains deathtouch until end of turn. Activates"),
		&CPestilentWolfCard::BeforeDeathtouch);
}

bool CPestilentWolfCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCardKeyword()->AddDeathtouch(TRUE);
	return true;
}

//____________________________________________________________________________
//
CPrimalAdversaryCard::CPrimalAdversaryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Primal Adversary"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, you may pay {1}{G} any number of times. When you pay this cost one or more times, put that many
	// +1/+1 counters on this creature, then up to that many target lands you control become 3/3 Wolf creatures with haste that
	// are still lands.
	// Partial: the cost can be paid only once (up to one target land).
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1") GREEN_MANA_TEXT);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPrimalAdversaryCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());
}

bool CPrimalAdversaryCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);

	// (as Wakeroot Elemental: IsAlsoA token Wolf (MID) in ATokens)
	CCard* pLand = pAction->GetAssociatedCard();
	if (pLand && pLand->GetZoneId() == ZoneId::Battlefield && !pLand->GetIsAlsoA())
		CCardIsAlsoAModifier(_T("Wolf (MID)"), 64191, pAction->GetController()).ApplyTo(pLand);
	return false;
}

//____________________________________________________________________________
//
CSaryththeVipersFangCard::CSaryththeVipersFangCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Saryth, the Viper's Fang"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(4))
{
	// Other tapped creatures you control have deathtouch.
	// Other untapped creatures you control have hexproof.
	// (pending to test in a game that the keywords follow the tapping and untapping)
	for (int i = 0; i < 2; ++i)
	{
		CardComparer* pComparer = (i == 0) ? (CardComparer*)new TappedComparer : (CardComparer*)new NegateCardComparer(new TappedComparer);
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, pComparer),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(i == 0 ? CardKeyword::Deathtouch : CardKeyword::Hexproof);
		cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// {1}, {T}: Untap another target creature or land you control.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"),
			new AndCardComparer(new CardTypeComparer(CardType::Creature | CardType::_Land, false),
				new NegateCardComparer(new SpecificCardComparer(this))), FALSE));

	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSaryththeVipersFangCard::BeforeUntap));
	AddAbility(cpAbility.GetPointer());
}

bool CSaryththeVipersFangCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSnarlingWolfCard::CSnarlingWolfCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Snarling Wolf"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// {1}{G}: This creature gets +2/+2 until end of turn. Activate only once each turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("1") GREEN_MANA_TEXT));

	cpAbility->SetAbilityText(_T("This creature gets +2/+2 until end of turn. Activates"));
	cpAbility->SetMaxTurnUsageCount(1);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSnarlingWolfCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CSnarlingWolfCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CTimberlandGuideCard::CTimberlandGuideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Timberland Guide"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, put a +1/+1 counter on target creature.
	AddEnterTargetTrigger(this, &CTimberlandGuideCard::BeforeCounter, false, Characteristic::Positive);
}

bool CTimberlandGuideCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CTirelessHaulerCard::CTirelessHaulerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Tireless Hauler"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("4") GREEN_MANA_TEXT, Power(4), Life(5), Power(6), Life(6), _T("Dire-Strain Brawler"))
	, m_DayNight(this)
{
	// Vigilance. Daybound (CDayNightSupport)
	GetCreatureKeyword()->AddVigilance(FALSE);

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

CDireStrainBrawlerCard::CDireStrainBrawlerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Dire-Strain Brawler"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(6), Life(6), Power(4), Life(5), _T("Tireless Hauler"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddVigilance(FALSE);
}

//____________________________________________________________________________
//
CTovolarsHuntmasterCard::CTovolarsHuntmasterCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Tovolar's Huntmaster"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6), Power(7), Life(7), _T("Tovolar's Packleader"))
	, m_DayNight(this)
{
	// When this creature enters, create two 2/2 green Wolf creature tokens. (both faces: Tovolar's Packleader "whenever this
	// creature enters or attacks"). Daybound (CDayNightSupport)
	AddEnterTrigger(this, &CTovolarsHuntmasterCard::BeforeWolves);

	// Tovolar's Packleader: Whenever this creature attacks, create two 2/2 green Wolf creature tokens.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::AttackEventCallback,
							   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTovolarsHuntmasterCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTovolarsHuntmasterCard::BeforeWolves));
		AddAbility(cpAbility.GetPointer());
	}

	// Tovolar's Packleader: {2}{G}{G}: Another target Wolf or Werewolf you control fights target creature you don't control.
	{
		counted_ptr<CActivatedAbility<CDoubleTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDoubleTargetSpell>>(this,
				_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT,
				new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false),
					new NegateCardComparer(new SpecificCardComparer(this))), FALSE,
				new AnyCreatureComparer, FALSE, _T("")));

		cpAbility->GetTargeting1()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->GetTargeting2()->SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTovolarsHuntmasterCard::BeforeFight));
		AddFaceTrait(cpAbility.GetPointer(), this, SecondFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool CTovolarsHuntmasterCard::BeforeWolves(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Wolf (K)"), 55004, 2);
	return true;
}

bool CTovolarsHuntmasterCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CTovolarsHuntmasterCard::BeforeFight(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleTargetAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleTargetAction)
		return true;

	CCountedCardContainer mine, theirs;
	pDoubleTargetAction->GetTargetGroup1().GetCardSubjects(mine);
	pDoubleTargetAction->GetTargetGroup2().GetCardSubjects(theirs);
	if (mine.GetSize() > 0 && theirs.GetSize() > 0)
		Fight(mine.GetAt(0), theirs.GetAt(0));
	return false;
}

CTovolarsPackleaderCard::CTovolarsPackleaderCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Tovolar's Packleader"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(7), Life(7), Power(6), Life(6), _T("Tovolar's Huntmaster"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CWillowGeistCard::CWillowGeistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Willow Geist"), CardType::Creature, CREATURE_TYPE2(Treefolk, Spirit), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
	, m_nLastPower(0)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > LeaveAbility;

	// Whenever one or more cards leave your graveyard, put a +1/+1 counter on this creature. (as Quintorius, Field Historian)
	{
		counted_ptr<LeaveAbility> cpAbility(::CreateObject<LeaveAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));
		cpAbility->SetOptionalType(LeaveAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetContextFunction(LeaveAbility::ContextFunction(this, &CWillowGeistCard::SetLeaveContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWillowGeistCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, you gain life equal to its power.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWillowGeistCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWillowGeistCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CWillowGeistCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode);
}

bool CWillowGeistCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

bool CWillowGeistCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	int nPower = GET_INTEGER(GetLastKnownPower());
	triggerContext.nValue1 = (DWORD)(nPower > 0 ? nPower : 0);
	return true;
}

bool CWillowGeistCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), GetTriggerValue1(pAction));
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CArdentElementalistCard::CArdentElementalistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ardent Elementalist"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, return target instant or sorcery card from your graveyard to your hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CArdentElementalistCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CArdentElementalistCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CBloodthirstyAdversaryCard::CBloodthirstyAdversaryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bloodthirsty Adversary"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature enters, you may pay {2}{R} any number of times. When you pay this cost one or more times, put that many
	// +1/+1 counters on this creature, then exile up to that many target instant and/or sorcery cards with mana value 3 or less
	// from your graveyard and copy them. You may cast any number of the copies without paying their mana costs.
	// Partial: the cost can be paid only once, and only the counter is put (spells can't be cast without paying their costs).
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("2") RED_MANA_TEXT);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodthirstyAdversaryCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CBloodthirstyAdversaryCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CBrimstoneVandalCard::CBrimstoneVandalCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brimstone Vandal"), CardType::Creature, CREATURE_TYPE(Devil), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
	, m_DayNight(this, FALSE)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// If it's neither day nor night, it becomes day as this creature enters. (CDayNightSupport)

	// Whenever day becomes night or night becomes day, this creature deals 1 damage to each opponent.
	AddDayNightTrigger(this, &CBrimstoneVandalCard::BeforeDamage);
}

bool CBrimstoneVandalCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFalkenrathPerforatorCard::CFalkenrathPerforatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Falkenrath Perforator"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
{
	// Whenever this creature attacks, it deals 1 damage to defending player. (the opponent, in a two-player game)
	AddSelfAttackTrigger(this, &CFalkenrathPerforatorCard::BeforeDamage);
}

bool CFalkenrathPerforatorCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFalkenrathPitFighterCard::CFalkenrathPitFighterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Falkenrath Pit Fighter"), CardType::Creature, CREATURE_TYPE2(Vampire, Warrior), nID,
		RED_MANA_TEXT, Power(2), Life(1))
	, m_VampireFilter(_T("a Vampire"), _T("Vampires"), new CreatureTypeComparer(CREATURE_TYPE(Vampire), false))
{
	// {1}{R}, Discard a card, Sacrifice a Vampire: Draw two cards. Activate only if an opponent lost life this turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("1") RED_MANA_TEXT));

	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_VampireFilter);
	cpAbility->SetAbilityText(_T("Draw two cards. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFalkenrathPitFighterCard::BeforeDraw));
	AddPlayableIf(this, cpAbility.GetPointer(), &CFalkenrathPitFighterCard::CanDraw);
	AddAbility(cpAbility.GetPointer());
}

BOOL CFalkenrathPitFighterCard::CanDraw(BOOL bIncludeTricks)
{
	return GetController() && OpponentLostLifeThisTurn(GetController());
}

bool CFalkenrathPitFighterCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CFamishedForagersCard::CFamishedForagersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Famished Foragers"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
{
	// When this creature enters, if an opponent lost life this turn, add {R}{R}{R}.
	AddEnterIfTrigger(this, &CFamishedForagersCard::SetEnterContext, &CFamishedForagersCard::BeforeMana);

	// {2}{R}, Discard a card: Draw a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("2") RED_MANA_TEXT));

	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetAbilityText(_T("Draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFamishedForagersCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CFamishedForagersCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return OpponentLostLifeThisTurn(GetController()) == TRUE;
}

bool CFamishedForagersCard::BeforeMana(CAbilityAction* pAction)
{
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT)).ApplyTo(pAction->GetController());
	return true;
}

bool CFamishedForagersCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFangbladeBrigandCard::CFangbladeBrigandCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Fangblade Brigand"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(4), Power(4), Life(5), _T("Fangblade Eviscerator"))
	, m_DayNight(this)
{
	// {1}{R}: This creature gets +1/+0 and gains first strike until end of turn. (both faces) Daybound (CDayNightSupport)
	AddPumpAbility(this, _T("1") RED_MANA_TEXT, _T("This creature gets +1/+0 and gains first strike until end of turn. Activates"),
		&CFangbladeBrigandCard::BeforeFirstStrike);

	// Fangblade Eviscerator: {4}{R}: Creatures you control get +2/+0 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("4") RED_MANA_TEXT));

	cpAbility->SetAbilityText(_T("Creatures you control get +2/+0 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFangbladeBrigandCard::BeforePumpAll));
	AddFaceTrait(cpAbility.GetPointer(), this, SecondFaceCallback(this));
	AddAbility(cpAbility.GetPointer());

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool CFangbladeBrigandCard::BeforeFirstStrike(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 0, CreatureKeyword::FirstStrike);
	return true;
}

bool CFangbladeBrigandCard::BeforePumpAll(CAbilityAction* pAction)
{
	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	CCountedCardContainer creatures;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature())
			creatures.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), 2, 0);
	return true;
}

CFangbladeEvisceratorCard::CFangbladeEvisceratorCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Fangblade Eviscerator"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(4), Life(5), Power(3), Life(4), _T("Fangblade Brigand"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CFestivalCrasherCard::CFestivalCrasherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Festival Crasher"), CardType::Creature, CREATURE_TYPE(Devil), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// Whenever you cast an instant or sorcery spell, this creature gets +2/+0 until end of turn.
	AddInstantSorceryCastTrigger(this, &CFestivalCrasherCard::BeforePump);
}

bool CFestivalCrasherCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
//
CFlameChannelerCard::CFlameChannelerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Flame Channeler"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2), Power(3), Life(3), _T("Embodiment of Flame"))
{
	// When a spell you control deals damage, transform this creature.
	// Embodiment of Flame: Whenever a spell you control deals damage, put a flame counter on this creature.
	// (one trigger for damage to players and another for damage to creatures; the resolution depends on the face)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFlameChannelerCard::SetPlayerDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFlameChannelerCard::BeforeResolution));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::CreatureEventCallback, &CWhenDamageDealt::SetCreatureEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFlameChannelerCard::SetCreatureDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFlameChannelerCard::BeforeResolution));
		AddAbility(cpAbility.GetPointer());
	}

	// Embodiment of Flame: {1}, Remove a flame counter from this creature: Exile the top card of your library. You may play that
	// card this turn.
	// Not implemented: cards can't be played from exile.

	SetSecondFaceTypes(this, SingleCreatureType::Elemental, SingleCreatureType::Human);
}

bool CFlameChannelerCard::SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	return pFromCard && pFromCard->GetController() == GetController() &&
		(pFromCard->GetCardType().IsInstant() || pFromCard->GetCardType().IsSorcery());
}

bool CFlameChannelerCard::SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	return pFromCard && pFromCard->GetController() == GetController() &&
		(pFromCard->GetCardType().IsInstant() || pFromCard->GetCardType().IsSorcery());
}

bool CFlameChannelerCard::BeforeResolution(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	if (GetOrientation()->IsSecondFaced())
		CCardCounterModifier(_T("flame counter"), +1).ApplyTo(this);
	else
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

CEmbodimentofFlameCard::CEmbodimentofFlameCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Embodiment of Flame"), CardType::Creature, CREATURE_TYPE2(Elemental, Wizard), nID,
		_T(""), Power(3), Life(3), Power(2), Life(2), _T("Flame Channeler"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CHarvesttideInfiltratorCard::CHarvesttideInfiltratorCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Harvesttide Infiltrator"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2), Power(4), Life(4), _T("Harvesttide Assailant"))
	, m_DayNight(this)
{
	// Trample. Daybound (CDayNightSupport)
	GetCreatureKeyword()->AddTrample(FALSE);
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

CHarvesttideAssailantCard::CHarvesttideAssailantCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Harvesttide Assailant"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(4), Life(4), Power(3), Life(2), _T("Harvesttide Infiltrator"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CLambholtHarrierCard::CLambholtHarrierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lambholt Harrier"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// {3}{R}: Target creature can't block this turn.
	counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
			_T("3") RED_MANA_TEXT,
			Power(+0), Life(+0),
			CreatureKeyword::CantBlock, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable));

	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CMoonveilRegentCard::CMoonveilRegentCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Moonveil Regent"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(4))
{
	// Whenever you cast a spell, you may discard your hand. If you do, draw a card for each of that spell's colors.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMoonveilRegentCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMoonveilRegentCard::BeforeDiscard));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, it deals X damage to any target, where X is the number of colors among permanents you control.
	{
		CTargeting* pTargeting = AddDiesTargetTrigger(this, &CMoonveilRegentCard::BeforeDamage, Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
		pTargeting->SetIncludePlayers(TRUE);
	}
}

bool CMoonveilRegentCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	triggerContext.nValue1 = (DWORD)(pCard ? CountCardColors(pCard) : 0);
	return pCard != NULL;
}

bool CMoonveilRegentCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCountedCardContainer cards;
	for (int i = 0; i < pHand->GetSize(); ++i)
		cards.AddCard(pHand->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard).ApplyTo(cards.GetAt(i));
	DrawCards(GetGame(), pController, GetTriggerValue1(pAction));
	return true;
}

bool CMoonveilRegentCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = CountColorBits(GetColorsAmongPermanents(pAction->GetController()));
	DealDamageToAnyTarget(this, pAction, nX);
	return false;
}

//____________________________________________________________________________
//
CMountedDreadknightCard::CMountedDreadknightCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mounted Dreadknight"), CardType::Creature, CREATURE_TYPE2(Vampire, Knight), nID,
		_T("4") RED_MANA_TEXT, Power(5), Life(4))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CMountedDreadknightCard::OnZoneChanged))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// This creature enters with a +1/+1 counter on it if an opponent lost life this turn. (as Golgari Raiders)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

void CMountedDreadknightCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield &&
		OpponentLostLifeThisTurn(GetController()))
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
}

//____________________________________________________________________________
//
CObsessiveAstronomerCard::CObsessiveAstronomerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Obsessive Astronomer"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_DayNight(this, FALSE)
{
	// If it's neither day nor night, it becomes day as this creature enters. (CDayNightSupport)

	// Whenever day becomes night or night becomes day, discard up to two cards, then draw that many cards.
	AddDayNightTrigger(this, &CObsessiveAstronomerCard::BeforeRummage);
}

bool CObsessiveAstronomerCard::BeforeRummage(CAbilityAction* pAction)
{
	DiscardUpToTwoThenDraw(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPurifyingDragonCard::CPurifyingDragonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Purifying Dragon"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(3))
{
	// Whenever this creature attacks, it deals 1 damage to target creature defending player controls. If that creature is a
	// Zombie, this creature deals 2 damage to it instead.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CPurifyingDragonCard::BeforeDamage, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CPurifyingDragonCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pCard, CreatureTypeComparer(CREATURE_TYPE(Zombie), false)(pCard) ? 2 : 1);
	return false;
}

//____________________________________________________________________________
//
CRecklessStormseekerCard::CRecklessStormseekerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Reckless Stormseeker"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3), Power(3), Life(4), _T("Storm-Charged Slasher"))
	, m_DayNight(this)
{
	// At the beginning of combat on your turn, target creature you control gets +1/+0 and gains haste until end of turn.
	// Storm-Charged Slasher: ... gets +2/+0 and gains trample and haste until end of turn. Daybound (CDayNightSupport)
	CTargeting* pTargeting = AddStepTargetTrigger<CRecklessStormseekerCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CRecklessStormseekerCard::BeforePump, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool CRecklessStormseekerCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (GetOrientation()->IsSecondFaced())
		PumpCreature(pCard, 2, 0, CreatureKeyword::Trample | CreatureKeyword::Haste);
	else
		PumpCreature(pCard, 1, 0, CreatureKeyword::Haste);
	return false;
}

CStormChargedSlasherCard::CStormChargedSlasherCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Storm-Charged Slasher"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(3), Life(4), Power(2), Life(3), _T("Reckless Stormseeker"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CSmolderingEggCard::CSmolderingEggCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Smoldering Egg"), CardType::Creature, CREATURE_TYPE2(Dragon, Egg), nID,
		_T("1") RED_MANA_TEXT, Power(0), Life(4), Power(4), Life(4), _T("Ashmouth Dragon"))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// Whenever you cast an instant or sorcery spell, put a number of ember counters on this creature equal to the amount of mana
	// spent to cast that spell. Then if this creature has seven or more ember counters on it, remove them and transform this
	// creature.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSmolderingEggCard::SetFrontCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSmolderingEggCard::BeforeEmber));
		AddAbility(cpAbility.GetPointer());
	}

	// Ashmouth Dragon: Whenever you cast an instant or sorcery spell, this creature deals 2 damage to any target.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSmolderingEggCard::SetBackCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSmolderingEggCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}

	// Ashmouth Dragon: 4/4 Dragon with flying (and without defender)
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Egg);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying, CreatureKeyword::Defender);
}

bool CSmolderingEggCard::SetFrontCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (GetOrientation()->IsSecondFaced() || !pCard)
		return false;
	triggerContext.nValue1 = (DWORD)pCard->GetLastCastingManaCost().GetTotal();
	return true;
}

bool CSmolderingEggCard::BeforeEmber(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || GetOrientation()->IsSecondFaced())
		return true;
	int nMana = GetTriggerValue1(pAction);
	if (nMana > 0)
		CCardCounterModifier(_T("ember counter"), nMana).ApplyTo(this);

	int nEmbers = GetCounterContainer()->GetCounter(_T("ember counter"))->GetCount();
	if (nEmbers >= 7)
	{
		CCardCounterModifier(_T("ember counter"), -nEmbers).ApplyTo(this);
		CFaceTransformModifier().ApplyTo(this);
	}
	return true;
}

bool CSmolderingEggCard::SetBackCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CSmolderingEggCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	return false;
}

CAshmouthDragonCard::CAshmouthDragonCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Ashmouth Dragon"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T(""), Power(4), Life(4), Power(0), Life(4), _T("Smoldering Egg"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CSpellrunePainterCard::CSpellrunePainterCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Spellrune Painter"), CardType::Creature, CREATURE_TYPE3(Human, Shaman, Werewolf), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3), Power(3), Life(4), _T("Spellrune Howler"))
	, m_DayNight(this)
{
	// Whenever you cast an instant or sorcery spell, this creature gets +1/+1 until end of turn.
	// Spellrune Howler: ... +2/+2 until end of turn. Daybound (CDayNightSupport)
	AddInstantSorceryCastTrigger(this, &CSpellrunePainterCard::BeforePump);

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human, SingleCreatureType::Shaman);
}

bool CSpellrunePainterCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	int n = GetOrientation()->IsSecondFaced() ? 2 : 1;
	PumpCreature(this, n, n);
	return true;
}

CSpellruneHowlerCard::CSpellruneHowlerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Spellrune Howler"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(3), Life(4), Power(2), Life(3), _T("Spellrune Painter"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CSunstreakPhoenixCard::CSunstreakPhoenixCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Sunstreak Phoenix"), CardType::Creature, CREATURE_TYPE(Phoenix), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(2))
	, m_DayNight(this, FALSE)
{
	// If it's neither day nor night, it becomes day as this creature enters. (CDayNightSupport)

	// Whenever day becomes night or night becomes day, you may pay {1}{R}. If you do, return this card from your graveyard to the
	// battlefield tapped. (a trigger of this card in the graveyard)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetTriggerIndex(DAY_NIGHT_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Graveyard);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1") RED_MANA_TEXT);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSunstreakPhoenixCard::SetGraveyardContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSunstreakPhoenixCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CSunstreakPhoenixCard::SetGraveyardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	return GetZoneId() == ZoneId::Graveyard;
}

bool CSunstreakPhoenixCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return true;
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController());
	pModifier.SetTapped(TRUE);
	pModifier.ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CTavernRuffianCard::CTavernRuffianCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Tavern Ruffian"), CardType::Creature, CREATURE_TYPE3(Human, Warrior, Werewolf), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(5), Power(6), Life(5), _T("Tavern Smasher"))
	, m_DayNight(this)
{
	// Daybound (CDayNightSupport)
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human, SingleCreatureType::Warrior);
}

CTavernSmasherCard::CTavernSmasherCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Tavern Smasher"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(6), Life(5), Power(2), Life(5), _T("Tavern Ruffian"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CVillageWatchCard::CVillageWatchCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Village Watch"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(3), Power(5), Life(4), _T("Village Reavers"))
	, m_DayNight(this)
{
	// Haste. Daybound (CDayNightSupport)
	GetCreatureKeyword()->AddHaste(FALSE);

	// Village Reavers: Wolves and Werewolves you control have haste. (it's a Werewolf: it has haste too)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false), new BackFaceUpComparer(this)),
			Power(+0), Life(+0), CreatureKeyword::Haste));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

CVillageReaversCard::CVillageReaversCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Village Reavers"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(5), Life(4), Power(4), Life(3), _T("Village Watch"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CVoldarenAmbusherCard::CVoldarenAmbusherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voldaren Ambusher"), CardType::Creature, CREATURE_TYPE2(Vampire, Archer), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, if an opponent lost life this turn, it deals X damage to up to one target creature or
	// planeswalker, where X is the number of Vampires you control.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVoldarenAmbusherCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVoldarenAmbusherCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CVoldarenAmbusherCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return OpponentLostLifeThisTurn(GetController()) == TRUE;
}

bool CVoldarenAmbusherCard::BeforeDamage(CAbilityAction* pAction)
{
	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	int nX = 0;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature() && CreatureTypeComparer(CREATURE_TYPE(Vampire), false)(battlefield.GetAt(i)))
			++nX;
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), nX);
	return false;
}

//____________________________________________________________________________
//
CVoldarenStingerCard::CVoldarenStingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voldaren Stinger"), CardType::Creature, CREATURE_TYPE2(Vampire, Warrior), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// This creature has first strike as long as it's attacking.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new AttackingCreatureComparer),
				Power(+0), Life(+0), CreatureKeyword::FirstStrike));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{R}: This creature gets +2/+0 until end of turn.
	AddPumpAbility(this, _T("2") RED_MANA_TEXT, _T("This creature gets +2/+0 until end of turn. Activates"), &CVoldarenStingerCard::BeforePump);
}

bool CVoldarenStingerCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CArrogantOutlawCard::CArrogantOutlawCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Arrogant Outlaw"), CardType::Creature, CREATURE_TYPE2(Vampire, Noble), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, if an opponent lost life this turn, each opponent loses 2 life and you gain 2 life.
	AddEnterIfTrigger(this, &CArrogantOutlawCard::SetEnterContext, &CArrogantOutlawCard::BeforeDrain);
}

bool CArrogantOutlawCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return OpponentLostLifeThisTurn(GetController()) == TRUE;
}

bool CArrogantOutlawCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponentsAndGain(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CBanebladeScoundrelCard::CBanebladeScoundrelCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Baneblade Scoundrel"), CardType::Creature, CREATURE_TYPE3(Human, Rogue, Werewolf), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(3), Power(5), Life(4), _T("Baneclaw Marauder"))
	, m_DayNight(this)
	, m_nBlockTurn(-1)
{
	// Whenever this creature becomes blocked, each creature blocking it gets -1/-1 until end of turn. (both faces: one trigger
	// for each blocking creature) Daybound (CDayNightSupport)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::BlockEventCallback,
							   &CWhenSelfAttackedBlocked::SetBlockedEachTimeEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBanebladeScoundrelCard::SetBlockedContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBanebladeScoundrelCard::BeforeShrink));
		AddAbility(cpAbility.GetPointer());
	}

	// Baneclaw Marauder: Whenever a creature blocking this creature dies, that creature's controller loses 1 life.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBanebladeScoundrelCard::SetBlockerDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBanebladeScoundrelCard::BeforeLoseLife));
		AddAbility(cpAbility.GetPointer());
	}

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human, SingleCreatureType::Rogue);
}

bool CBanebladeScoundrelCard::SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature, CCreatureCard* pBlocker, int nCount, int nIndex) const
{
	// The blocking creature (the parameter that isn't this creature)
	CCreatureCard* pOther = ((const CCard*)pCreature == (const CCard*)this) ? pBlocker : pCreature;
	if (!pOther)
		return false;

	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn != m_nBlockTurn)
	{
		m_nBlockTurn = nTurn;
		m_Blockers.clear();
	}
	m_Blockers.push_back(pOther);
	triggerContext.nValue1 = (DWORD)pOther;
	return true;
}

bool CBanebladeScoundrelCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pBlocker = (CCard*)GetTriggerValue1(pAction);
	if (pBlocker && pBlocker->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pBlocker, -1, -1);
	return true;
}

bool CBanebladeScoundrelCard::SetBlockerDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!GetOrientation()->IsSecondFaced() || GetGame()->GetGameTurnNumber() != m_nBlockTurn || !pFromZone)
		return false;
	if (std::find(m_Blockers.begin(), m_Blockers.end(), (const CCard*)pCard) == m_Blockers.end())
		return false;
	triggerContext.nValue1 = (DWORD)pFromZone->GetPlayer();
	return true;
}

bool CBanebladeScoundrelCard::BeforeLoseLife(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (pPlayer)
		LoseLife(this, pPlayer, 1);
	return true;
}

CBaneclawMarauderCard::CBaneclawMarauderCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Baneclaw Marauder"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(5), Life(4), Power(4), Life(3), _T("Baneblade Scoundrel"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CBatWhispererCard::CBatWhispererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bat Whisperer"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(2))
{
	// When this creature enters, if an opponent lost life this turn, create a 1/1 black Bat creature token with flying.
	AddEnterIfTrigger(this, &CBatWhispererCard::SetEnterContext, &CBatWhispererCard::BeforeToken);
}

bool CBatWhispererCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return OpponentLostLifeThisTurn(GetController()) == TRUE;
}

bool CBatWhispererCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Bat (A)"), 2803, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBloodtitheCollectorCard::CBloodtitheCollectorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Bloodtithe Collector"), CardType::Creature, CREATURE_TYPE2(Vampire, Noble), nID,
		_T("4") BLACK_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, if an opponent lost life this turn, each opponent discards a card.
	AddEnterIfTrigger(this, &CBloodtitheCollectorCard::SetEnterContext, &CBloodtitheCollectorCard::BeforeDiscard);
}

bool CBloodtitheCollectorCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return OpponentLostLifeThisTurn(GetController()) == TRUE;
}

bool CBloodtitheCollectorCard::BeforeDiscard(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	return true;
}

//____________________________________________________________________________
//
CChampionofthePerishedCard::CChampionofthePerishedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Champion of the Perished"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Whenever another Zombie you control enters, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Zombie), false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CChampionofthePerishedCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChampionofthePerishedCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CChampionofthePerishedCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && pCard->GetCardType().IsCreature();
}

bool CChampionofthePerishedCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CCovertCutpurseCard::CCovertCutpurseCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Covert Cutpurse"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(1), Power(2), Life(2), _T("Covetous Geist"))
	, m_Disturb(this)
{
	// When this creature enters, destroy target creature you don't control that was dealt damage this turn.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
									 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new DamagedThisTurnComparer);
		cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCovertCutpurseCard::SetEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCovertCutpurseCard::BeforeDestroy));
		AddAbility(cpAbility.GetPointer());
	}

	// Disturb {4}{B}
	m_Disturb.AddDisturbSpell(_T("4") BLACK_MANA_TEXT);

	// Covetous Geist: 2/2 Spirit Rogue with flying and deathtouch
	SetSecondFaceTypes(this, SingleCreatureType::Spirit, SingleCreatureType::Human);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying);
	AddCardModifier(new CCardKeywordModifier(CardKeyword::Deathtouch, TRUE, FALSE));
}

bool CCovertCutpurseCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CCovertCutpurseCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

CCovetousGeistCard::CCovetousGeistCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Covetous Geist"), CardType::Creature, CREATURE_TYPE2(Spirit, Rogue), nID,
		_T(""), Power(2), Life(2), Power(2), Life(1), _T("Covert Cutpurse"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);
}

//____________________________________________________________________________
//
CDiregrafHordeCard::CDiregrafHordeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Diregraf Horde"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("4") BLACK_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, create two 2/2 black Zombie creature tokens with decayed. When you do, exile up to two target
	// cards from graveyards.
	// Partial: the targets are chosen when the ability triggers.
	counted_ptr<EnterAbility> cpAbility(::CreateObject<EnterAbility>(this));

	cpAbility->SetOptionalType(EnterAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetSubjectCount(0, 2);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDiregrafHordeCard::BeforeTokens));
	AddAbility(cpAbility.GetPointer());
}

bool CDiregrafHordeCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Zombie (W)"), 55212, 2);

	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(targets.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CDreadhoundCard::CDreadhoundCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dreadhound"), CardType::Creature, CREATURE_TYPE2(Demon, Dog), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(6))
{
	// When this creature enters, mill three cards.
	AddEnterTrigger(this, &CDreadhoundCard::BeforeMill);

	// Whenever a creature dies or a creature card is put into a graveyard from a library, each opponent loses 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	ZoneId fromZones[] = { ZoneId::Battlefield, ZoneId::Library };
	for (int z = 0; z < 2; ++z)
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, fromZones[z], ZoneId::Graveyard));
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDreadhoundCard::SetCreatureContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDreadhoundCard::BeforeLoseLife));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDreadhoundCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	return true;
}

bool CDreadhoundCard::SetCreatureContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard != this && pCard->GetCardType().IsCreature();
}

bool CDreadhoundCard::BeforeLoseLife(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			LoseLife(this, GetGame()->GetPlayer(ip), 1);
	return true;
}

//____________________________________________________________________________
//
CEcstaticAwakenerCard::CEcstaticAwakenerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Ecstatic Awakener"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		BLACK_MANA_TEXT, Power(1), Life(1), Power(4), Life(4), _T("Awoken Demon"))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {2}{B}, Sacrifice another creature: Draw a card, then transform this creature. Activate only once each turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("2") BLACK_MANA_TEXT));

	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
	cpAbility->SetMaxTurnUsageCount(1);
	cpAbility->SetAbilityText(_T("Draw a card, then transform this creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEcstaticAwakenerCard::BeforeDraw));
	AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
	AddAbility(cpAbility.GetPointer());

	// Awoken Demon: 4/4 Demon
	SetSecondFaceTypes(this, SingleCreatureType::Demon, SingleCreatureType::Human, SingleCreatureType::Wizard);
}

bool CEcstaticAwakenerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

CAwokenDemonCard::CAwokenDemonCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Awoken Demon"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T(""), Power(4), Life(4), Power(1), Life(1), _T("Ecstatic Awakener"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CGraveyardTrespasserCard::CGraveyardTrespasserCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Graveyard Trespasser"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(3), Power(4), Life(4), _T("Graveyard Glutton"))
	, m_DayNight(this)
	, m_Ward(this)
{
	// Ward-Discard a card. (both faces) Daybound (CDayNightSupport)
	m_Ward.SetDiscardCost(1, CCardFilter::GetFilter(_T("cards")));

	// Whenever this creature enters or attacks, exile up to one target card from a graveyard. If a creature card was exiled this
	// way, each opponent loses 1 life and you gain 1 life.
	AddExileTriggers(FALSE);
	// Graveyard Glutton: ... exile up to two target cards from graveyards. For each creature card exiled this way, ...
	AddExileTriggers(TRUE);

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

void CGraveyardTrespasserCard::AddExileTriggers(BOOL bBackFace)
{
	{
		counted_ptr<EnterAbility> cpAbility(::CreateObject<EnterAbility>(this));
		cpAbility->SetOptionalType(EnterAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new TrueCardComparer);
		cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting().SetSubjectCount(0, bBackFace ? 2 : 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(EnterAbility::ContextFunction(this,
			bBackFace ? &CGraveyardTrespasserCard::SetBackEnterContext : &CGraveyardTrespasserCard::SetFrontEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGraveyardTrespasserCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<AttackAbility> cpAbility(::CreateObject<AttackAbility>(this));
		cpAbility->SetOptionalType(AttackAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new TrueCardComparer);
		cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting().SetSubjectCount(0, bBackFace ? 2 : 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(AttackAbility::ContextFunction(this,
			bBackFace ? &CGraveyardTrespasserCard::SetBackAttackContext : &CGraveyardTrespasserCard::SetFrontAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGraveyardTrespasserCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGraveyardTrespasserCard::SetFrontEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CGraveyardTrespasserCard::SetBackEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CGraveyardTrespasserCard::SetFrontAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CGraveyardTrespasserCard::SetBackAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CGraveyardTrespasserCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	int nCreatures = 0;
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		BOOL bCreature = pCard->GetCardType().IsCreature();
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
		if (bCreature && pCard->GetZoneId() == ZoneId::Exile)
			++nCreatures;
	}
	for (int i = 0; i < nCreatures; ++i)
		DrainOpponentsAndGain(this, pAction->GetController(), 1);
	return false;
}

CGraveyardGluttonCard::CGraveyardGluttonCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Graveyard Glutton"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(4), Life(4), Power(3), Life(3), _T("Graveyard Trespasser"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CHobblingZombieCard::CHobblingZombieCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hobbling Zombie"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When this creature dies, create a 2/2 black Zombie creature token with decayed.
	AddDiesTrigger(this, &CHobblingZombieCard::BeforeToken);
}

bool CHobblingZombieCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Zombie (W)"), 55212, 1);
	return true;
}

//____________________________________________________________________________
//
CJadarGhoulcallerofNephaliaCard::CJadarGhoulcallerofNephaliaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jadar, Ghoulcaller of Nephalia"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Wizard), nID, _T("1") BLACK_MANA_TEXT, Power(1), Life(1))
{
	// At the beginning of your end step, if you control no creatures with decayed, create a 2/2 black Zombie creature token with
	// decayed.
	AddStepTrigger(this, NodeId::EndStep, false, &CJadarGhoulcallerofNephaliaCard::SetEndStepContext, &CJadarGhoulcallerofNephaliaCard::BeforeToken);
}

bool CJadarGhoulcallerofNephaliaCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	DecayedCreatureComparer decayed;
	const CCountedCardContainer& battlefield = GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (decayed(battlefield.GetAt(i)))
			return false;
	return true;
}

bool CJadarGhoulcallerofNephaliaCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Zombie (W)"), 55212, 1);
	return true;
}

//____________________________________________________________________________
//
CJerrenCorruptedBishopCard::CJerrenCorruptedBishopCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Jerren, Corrupted Bishop"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Cleric), nID, _T("2") BLACK_MANA_TEXT, Power(2), Life(3), Power(6), Life(6), _T("Ormendahl, the Corrupter"))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Whenever Jerren enters or another nontoken Human you control dies, you lose 1 life and create a 1/1 white Human creature
	// token.
	AddEnterIfTrigger(this, &CJerrenCorruptedBishopCard::SetEnterContext, &CJerrenCorruptedBishopCard::BeforeHuman);
	AddAnotherCreatureDiesTrigger(this, &CJerrenCorruptedBishopCard::SetHumanDiesContext, &CJerrenCorruptedBishopCard::BeforeHuman);

	// {2}: Target Human you control gains lifelink until end of turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"),
				new CreatureTypeComparer(CREATURE_TYPE(Human), false), FALSE));
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJerrenCorruptedBishopCard::BeforeLifelink));
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, if you have exactly 13 life, you may pay {4}{B}{B}. If you do, transform Jerren.
	{
		CAbility* pAbility = AddStepTrigger(this, NodeId::EndStep, true, &CJerrenCorruptedBishopCard::SetEndStepContext,
			&CJerrenCorruptedBishopCard::BeforeTransform);
		dynamic_cast<CTriggeredAbility<>*>(pAbility)->SetResolutionCost(_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT);
	}

	// Ormendahl, the Corrupter: Sacrifice another creature: Draw a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
		cpAbility->SetAbilityText(_T("Draw a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJerrenCorruptedBishopCard::BeforeDraw));
		AddFaceTrait(cpAbility.GetPointer(), this, SecondFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}

	// Ormendahl, the Corrupter: 6/6 Demon with flying, trample and lifelink
	SetSecondFaceTypes(this, SingleCreatureType::Demon, SingleCreatureType::Human, SingleCreatureType::Cleric);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying | CreatureKeyword::Trample);
	AddCardModifier(new CCardKeywordModifier(CardKeyword::Lifelink, TRUE, FALSE));
}

bool CJerrenCorruptedBishopCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CJerrenCorruptedBishopCard::SetHumanDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && !GetOrientation()->IsSecondFaced() && !pCard->GetCardType().IsToken() &&
		CreatureTypeComparer(CREATURE_TYPE(Human), false)(pCard);
}

bool CJerrenCorruptedBishopCard::BeforeHuman(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetController(), 1);
	CTokenCreationModifier(GetGame(), _T("Human (C)"), 62013, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CJerrenCorruptedBishopCard::BeforeLifelink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		pCard->GetCardKeyword()->AddLifelink(TRUE);
	return false;
}

bool CJerrenCorruptedBishopCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !GetOrientation()->IsSecondFaced() && GET_INTEGER(GetController()->GetLife()) == 13;
}

bool CJerrenCorruptedBishopCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CJerrenCorruptedBishopCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

COrmendahltheCorrupterCard::COrmendahltheCorrupterCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Ormendahl, the Corrupter"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE(Demon), nID, _T(""), Power(6), Life(6), Power(2), Life(3), _T("Jerren, Corrupted Bishop"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CLordoftheForsakenCard::CLordoftheForsakenCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Lord of the Forsaken"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(6))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// {B}, Sacrifice another creature: Target player mills three cards.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, BLACK_MANA_TEXT, FALSE_CARD_COMPARER, TRUE));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLordoftheForsakenCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}

	// Pay 1 life: Add {C}. Spend this mana only to cast a spell from your graveyard.
	// Not implemented: there is no restricted mana.
}

bool CLordoftheForsakenCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 3);
	return false;
}

//____________________________________________________________________________
//
CMorbidOpportunistCard::CMorbidOpportunistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Morbid Opportunist"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(3))
	, m_nLastTurn(-1)
{
	// Whenever one or more other creatures die, draw a card. This ability triggers only once each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMorbidOpportunistCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMorbidOpportunistCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CMorbidOpportunistCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard == this)
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn == m_nLastTurn)
		return false;
	m_nLastTurn = nTurn;
	return true;
}

bool CMorbidOpportunistCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMorkrutBehemothCard::CMorkrutBehemothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Morkrut Behemoth"), CardType::Creature, CREATURE_TYPE2(Zombie, Giant), nID,
		_T("4") BLACK_MANA_TEXT, Power(7), Life(6))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// As an additional cost to cast this spell, sacrifice a creature or pay {1}{B}. (two spells, as Eaten Alive)
	GetSpells().GetAt(0)->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));

	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, TRUE));
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetAbilityText(_T("Pay {1}{B}. Casts"));
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CNoviceOccultistCard::CNoviceOccultistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Novice Occultist"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(2))
{
	// When this creature dies, you draw a card and you lose 1 life.
	AddDiesTrigger(this, &CNoviceOccultistCard::BeforeDraw);
}

bool CNoviceOccultistCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CShadyTravelerCard::CShadyTravelerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Shady Traveler"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3), Power(4), Life(4), _T("Stalking Predator"))
	, m_DayNight(this)
{
	// Menace. Daybound (CDayNightSupport)
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

CStalkingPredatorCard::CStalkingPredatorCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Stalking Predator"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(4), Life(4), Power(2), Life(3), _T("Shady Traveler"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
}

//____________________________________________________________________________
//
CSiegeZombieCard::CSiegeZombieCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Siege Zombie"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_UntappedCreatureFilter(_T("an untapped creature"), _T("untapped creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new TappedComparer)))
{
	// Tap three untapped creatures you control: Each opponent loses 1 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));

	cpAbility->GetCost().AddTapCardCost(3, &m_UntappedCreatureFilter);
	cpAbility->SetAbilityText(_T("Each opponent loses 1 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSiegeZombieCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CSiegeZombieCard::BeforeDrain(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			LoseLife(this, GetGame()->GetPlayer(ip), 1);
	return true;
}

//____________________________________________________________________________
//
CSlaughterSpecialistCard::CSlaughterSpecialistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Slaughter Specialist"), CardType::Creature, CREATURE_TYPE2(Vampire, Warrior), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, each opponent creates a 1/1 white Human creature token.
	AddEnterTrigger(this, &CSlaughterSpecialistCard::BeforeTokens);

	// Whenever a creature an opponent controls dies, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSlaughterSpecialistCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSlaughterSpecialistCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CSlaughterSpecialistCard::BeforeTokens(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			CTokenCreationModifier(GetGame(), _T("Human (C)"), 62013, 1).ApplyTo(GetGame()->GetPlayer(ip));
	return true;
}

bool CSlaughterSpecialistCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pFromZone && pFromZone->GetPlayer() && pFromZone->GetPlayer() != GetController();
}

bool CSlaughterSpecialistCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CStromkirkBloodthiefCard::CStromkirkBloodthiefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stromkirk Bloodthief"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// At the beginning of your end step, if an opponent lost life this turn, put a +1/+1 counter on target Vampire you control.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::EndStep, &CStromkirkBloodthiefCard::SetEndStepContext,
		&CStromkirkBloodthiefCard::BeforeCounter, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Vampire), false));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CStromkirkBloodthiefCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return OpponentLostLifeThisTurn(GetController()) == TRUE;
}

bool CStromkirkBloodthiefCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CTaintedAdversaryCard::CTaintedAdversaryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tainted Adversary"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When this creature enters, you may pay {2}{B} any number of times. When you pay this cost one or more times, put that many
	// +1/+1 counters on this creature, then create twice that many 2/2 black Zombie creature tokens with decayed.
	// Partial: the cost can be paid only once.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("2") BLACK_MANA_TEXT);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTaintedAdversaryCard::BeforeZombies));
	AddAbility(cpAbility.GetPointer());
}

bool CTaintedAdversaryCard::BeforeZombies(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	CreateTokens(GetGame(), pAction->GetController(), _T("Zombie (W)"), 55212, 2);
	return true;
}

//____________________________________________________________________________
//
CBaithookAnglerCard::CBaithookAnglerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Baithook Angler"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1), Power(1), Life(2), _T("Hook-Haunt Drifter"))
	, m_Disturb(this)
{
	// Disturb {1}{U}
	m_Disturb.AddDisturbSpell(_T("1") BLUE_MANA_TEXT);

	// Hook-Haunt Drifter: 1/2 Spirit with flying
	SetSecondFaceTypes(this, SingleCreatureType::Spirit, SingleCreatureType::Human, SingleCreatureType::Peasant);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying);
}

CHookHauntDrifterCard::CHookHauntDrifterCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Hook-Haunt Drifter"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T(""), Power(1), Life(2), Power(2), Life(1), _T("Baithook Angler"))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CComponentCollectorCard::CComponentCollectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Component Collector"), CardType::Creature, CREATURE_TYPE(Homunculus), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(4))
	, m_DayNight(this, FALSE)
{
	// If it's neither day nor night, it becomes day as this creature enters. (CDayNightSupport)

	// Whenever day becomes night or night becomes day, you may tap or untap target nonland permanent.
	// (it untaps a tapped permanent and taps an untapped one)
	CTargeting* pTargeting = AddDayNightTargetTrigger(this, &CComponentCollectorCard::BeforeTapUntap, Characteristic::Neutral);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetSubjectCount(0, 1);
}

bool CComponentCollectorCard::BeforeTapUntap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(!pCard->GetOrientation()->IsTapped()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CCovetousCastawayCard::CCovetousCastawayCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Covetous Castaway"), CardType::Creature, CREATURE_TYPE(Human), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3), Power(3), Life(4), _T("Ghostly Castigator"))
	, m_Disturb(this)
{
	// When this creature dies, mill three cards. (the back face is exiled instead)
	AddDiesTrigger(this, &CCovetousCastawayCard::BeforeMill);

	// Disturb {3}{U}{U}
	m_Disturb.AddDisturbSpell(_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT);

	// Ghostly Castigator: When this creature enters, you may shuffle up to three target cards from your graveyard into your
	// library.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
									 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new TrueCardComparer);
		cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetSubjectCount(0, 3);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCovetousCastawayCard::SetEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCovetousCastawayCard::BeforeShuffle));
		AddAbility(cpAbility.GetPointer());
	}

	// Ghostly Castigator: 3/4 Spirit with flying
	SetSecondFaceTypes(this, SingleCreatureType::Spirit, SingleCreatureType::Human);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying);
}

bool CCovetousCastawayCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	return true;
}

bool CCovetousCastawayCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CCovetousCastawayCard::BeforeShuffle(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others).ApplyTo(targets.GetAt(i));
	pAction->GetController()->GetZoneById(ZoneId::Library)->Shuffle();
	return false;
}

CGhostlyCastigatorCard::CGhostlyCastigatorCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Ghostly Castigator"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T(""), Power(3), Life(4), Power(1), Life(3), _T("Covetous Castaway"))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CDrownyardAmalgamCard::CDrownyardAmalgamCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Drownyard Amalgam"), CardType::Creature, CREATURE_TYPE2(Zombie, Horror), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(6))
{
	// When this creature enters, target player mills three cards.
	AddEnterTargetPlayerTrigger(this, &CDrownyardAmalgamCard::BeforeMill, Characteristic::Neutral);

	// {2}{U}: This creature can't be blocked this turn.
	AddPumpAbility(this, _T("2") BLUE_MANA_TEXT, _T("This creature can't be blocked this turn. Activates"),
		&CDrownyardAmalgamCard::BeforeUnblockable);
}

bool CDrownyardAmalgamCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 3);
	return false;
}

bool CDrownyardAmalgamCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE);
	return true;
}

//____________________________________________________________________________
//
CFalconAbominationCard::CFalconAbominationCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Falcon Abomination"), CardType::Creature, CREATURE_TYPE2(Zombie, Bird), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, create a 2/2 black Zombie creature token with decayed.
	AddEnterTrigger(this, &CFalconAbominationCard::BeforeToken);
}

bool CFalconAbominationCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Zombie (W)"), 55212, 1);
	return true;
}

//____________________________________________________________________________
//
CFirmamentSageCard::CFirmamentSageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Firmament Sage"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(3))
	, m_DayNight(this, FALSE)
{
	// If it's neither day nor night, it becomes day as this creature enters. (CDayNightSupport)

	// Whenever day becomes night or night becomes day, draw a card.
	AddDayNightTrigger(this, &CFirmamentSageCard::BeforeDraw);
}

bool CFirmamentSageCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGaledrifterCard::CGaledrifterCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Galedrifter"), CardType::Creature, CREATURE_TYPE(Hippogriff), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(2), Power(2), Life(2), _T("Waildrifter"))
	, m_Disturb(this)
{
	// Flying. Disturb {4}{U}
	GetCreatureKeyword()->AddFlying(FALSE);
	m_Disturb.AddDisturbSpell(_T("4") BLUE_MANA_TEXT);

	// Waildrifter: 2/2 Hippogriff Spirit with flying
	SetSecondFaceTypes(this, SingleCreatureType::Spirit, SingleCreatureType::Null);
}

CWaildrifterCard::CWaildrifterCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Waildrifter"), CardType::Creature, CREATURE_TYPE2(Hippogriff, Spirit), nID,
		_T(""), Power(2), Life(2), Power(3), Life(2), _T("Galedrifter"))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CLarderZombieCard::CLarderZombieCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Larder Zombie"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		BLUE_MANA_TEXT, Power(1), Life(3))
	, m_UntappedCreatureFilter(_T("an untapped creature"), _T("untapped creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new TappedComparer)))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// Tap three untapped creatures you control: Surveil 1.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));

	cpAbility->GetCost().AddTapCardCost(3, &m_UntappedCreatureFilter);
	cpAbility->SetAbilityText(_T("Surveil 1. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLarderZombieCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CLarderZombieCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMalevolentHermitCard::CMalevolentHermitCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Malevolent Hermit"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1), Power(2), Life(2), _T("Benevolent Geist"))
	, m_Disturb(this)
{
	// {U}, Sacrifice this creature: Counter target noncreature spell unless its controller pays {3}. (as Mana Leak)
	{
		counted_ptr<CActivatedAbility<CCounterSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CCounterSpell>>(this,
				BLUE_MANA_TEXT,
				new NegateCardComparer(new CardTypeComparer(CardType::Creature, false))));

		cpAbility->AddSacrificeCost();
		cpAbility->SetCanBeDenied();
		cpAbility->GetDenialCost().SetManaCost(_T("3"));
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}

	// Disturb {2}{U}
	m_Disturb.AddDisturbSpell(_T("2") BLUE_MANA_TEXT);

	// Benevolent Geist: Noncreature spells you control can't be countered. (they get the keyword while they're on the stack)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)), new BackFaceUpComparer(this)),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::CantBeCountered);
		cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
		cpAbility->SetAffectCardsInTheseZones(ZoneId::Stack);
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Benevolent Geist: 2/2 Spirit Wizard with flying
	SetSecondFaceTypes(this, SingleCreatureType::Spirit, SingleCreatureType::Human);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying);
}

CBenevolentGeistCard::CBenevolentGeistCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Benevolent Geist"), CardType::Creature, CREATURE_TYPE2(Spirit, Wizard), nID,
		_T(""), Power(2), Life(2), Power(2), Life(1), _T("Malevolent Hermit"))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CNebelgastIntruderCard::CNebelgastIntruderCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Nebelgast Intruder"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, up to one target creature an opponent controls gets -2/-0 until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CNebelgastIntruderCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CNebelgastIntruderCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -2, 0);
	return false;
}

//____________________________________________________________________________
//
COrganHoarderCard::COrganHoarderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Organ Hoarder"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, look at the top three cards of your library, then put one of them into your hand and the rest
	// into your graveyard.
	AddEnterTrigger(this, &COrganHoarderCard::BeforeLook);
}

bool COrganHoarderCard::BeforeLook(CAbilityAction* pAction)
{
	// (as Ral, Izzet Viceroy)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 3, CZoneModifier::RoleType::PrimaryPlayer);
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
COverwhelmedArchivistCard::COverwhelmedArchivistCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Overwhelmed Archivist"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2), Power(2), Life(1), _T("Archive Haunt"))
	, m_Disturb(this)
{
	// When this creature enters, draw a card, then discard a card.
	AddEnterIfTrigger(this, &COverwhelmedArchivistCard::SetEnterContext, &COverwhelmedArchivistCard::BeforeLoot);

	// Disturb {3}{U}
	m_Disturb.AddDisturbSpell(_T("3") BLUE_MANA_TEXT);

	// Archive Haunt: Whenever this creature attacks, draw a card, then discard a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::AttackEventCallback,
							   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COverwhelmedArchivistCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COverwhelmedArchivistCard::BeforeLoot));
		AddAbility(cpAbility.GetPointer());
	}

	// Archive Haunt: 2/1 Spirit Wizard with flying
	SetSecondFaceTypes(this, SingleCreatureType::Spirit, SingleCreatureType::Human);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying);
}

bool COverwhelmedArchivistCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool COverwhelmedArchivistCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool COverwhelmedArchivistCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

CArchiveHauntCard::CArchiveHauntCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Archive Haunt"), CardType::Creature, CREATURE_TYPE2(Spirit, Wizard), nID,
		_T(""), Power(2), Life(1), Power(3), Life(2), _T("Overwhelmed Archivist"))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CPatricianGeistCard::CPatricianGeistCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Patrician Geist"), CardType::Creature, CREATURE_TYPE2(Spirit, Knight), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Other Spirits you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Spirit), false),
				Power(+1), Life(+1)));
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Spells you cast from your graveyard cost {1} less to cast. (as Gravebreaker Lamia)
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new InGraveyardComparer, _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CPhantomCarriageCard::CPhantomCarriageCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Phantom Carriage"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
	, m_SearchFilter(_T("a card with flashback or disturb"), _T("cards with flashback or disturb"), new FlashbackOrDisturbComparer)
{
	// When this creature enters, you may search your library for a card with flashback or disturb, put it into your graveyard,
	// then shuffle.
	AddEnterTrigger(this, &CPhantomCarriageCard::BeforeSearch, true);
}

bool CPhantomCarriageCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToGraveyard(GetGame(), pAction->GetController(), 1, &m_SearchFilter);
	return true;
}

//____________________________________________________________________________
//
CShipwreckSiftersCard::CShipwreckSiftersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shipwreck Sifters"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(2))
{
	// When this creature enters, draw a card, then discard a card.
	AddEnterTrigger(this, &CShipwreckSiftersCard::BeforeLoot);

	// Whenever you discard a Spirit card or a card with disturb, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CShipwreckSiftersCard::SetDiscardContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShipwreckSiftersCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CShipwreckSiftersCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

bool CShipwreckSiftersCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	return pCard && (CreatureTypeComparer(CREATURE_TYPE(Spirit), false)(pCard) || CDisturbSupport::Find(pCard) != NULL);
}

bool CShipwreckSiftersCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CSkaabWranglerCard::CSkaabWranglerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skaab Wrangler"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_UntappedCreatureFilter(_T("an untapped creature"), _T("untapped creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new TappedComparer)))
{
	// Tap three untapped creatures you control: Tap target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));

	cpAbility->GetCost().AddTapCardCost(3, &m_UntappedCreatureFilter);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkaabWranglerCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CSkaabWranglerCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSpectralAdversaryCard::CSpectralAdversaryCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Spectral Adversary"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, you may pay {1}{U} any number of times. When you pay this cost one or more times, put that many
	// +1/+1 counters on this creature, then up to that many other target artifacts, creatures, and/or enchantments phase out.
	// Partial: the cost can be paid only once (up to one target). Phasing: CardFilter.cpp (PhasingCardNameComparer).
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1") BLUE_MANA_TEXT);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(
		new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature | CardType::_Enchantment, false),
			new NegateCardComparer(new SpecificCardComparer(this))));
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpectralAdversaryCard::BeforePhase));
	AddAbility(cpAbility.GetPointer());
}

bool CSpectralAdversaryCard::BeforePhase(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PhaseOut(pCard, TRUE);
	return false;
}

//____________________________________________________________________________
//
CSuspiciousStowawayCard::CSuspiciousStowawayCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Suspicious Stowaway"), CardType::Creature, CREATURE_TYPE3(Human, Rogue, Werewolf), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(1), Power(2), Life(1), _T("Seafaring Werewolf"))
	, m_DayNight(this)
{
	// This creature can't be blocked. (both faces) Daybound (CDayNightSupport)
	GetCreatureKeyword()->AddUnblockable(FALSE);

	// Whenever this creature deals combat damage to a player, draw a card, then discard a card.
	// Seafaring Werewolf: Whenever this creature deals combat damage to a player, draw a card.
	AddCombatDamagePlayerTrigger(this, &CSuspiciousStowawayCard::BeforeDraw);

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human, SingleCreatureType::Rogue);
}

bool CSuspiciousStowawayCard::BeforeDraw(CAbilityAction* pAction)
{
	if (GetOrientation()->IsSecondFaced())
		DrawCards(GetGame(), pAction->GetController(), 1);
	else
		Loot(GetGame(), pAction->GetController());
	return true;
}

CSeafaringWerewolfCard::CSeafaringWerewolfCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Seafaring Werewolf"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(2), Life(1), Power(1), Life(1), _T("Suspicious Stowaway"))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddUnblockable(FALSE);
}

//____________________________________________________________________________
//
CTriskaidekaphileCard::CTriskaidekaphileCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Triskaidekaphile"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// You have no maximum hand size.
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::NoMaximumHandSize));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your upkeep, if you have exactly thirteen cards in your hand, you win the game. (each opponent loses
	// the game, as Liliana's Contract)
	{
		counted_ptr<WinAbility> cpAbility(::CreateObject<WinAbility>(this, NodeId::UpkeepStep));

		cpAbility->SetOptionalType(WinAbility::OptionalType::Required);
		cpAbility->SetTriggerToPlayerOption(TriggerToPlayerOption::TriggerToOpponents);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(WinAbility::ContextFunction(this, &CTriskaidekaphileCard::SetWinContext));
		cpAbility->SetBeforeResolveSelectionCallback(WinAbility::BeforeResolveSelectionCallback(this, &CTriskaidekaphileCard::BeforeWin));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{U}: Draw a card.
	AddPumpAbility(this, _T("3") BLUE_MANA_TEXT, _T("Draw a card. Activates"), &CTriskaidekaphileCard::BeforeDraw);
}

bool CTriskaidekaphileCard::SetWinContext(CTriggeredLoseGameAbility::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->GetZoneById(ZoneId::Hand)->GetSize() == 13;
}

bool CTriskaidekaphileCard::BeforeWin(WinAbility::TriggeredActionType* pAction)
{
	return GetController()->GetZoneById(ZoneId::Hand)->GetSize() == 13;
}

bool CTriskaidekaphileCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CUnblinkingObserverCard::CUnblinkingObserverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unblinking Observer"), CardType::Creature, CREATURE_TYPE(Homunculus), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// {T}: Add {U}. Spend this mana only to pay a disturb cost or cast an instant or sorcery spell.
	// Partial: the mana can be spent on anything (there is no restricted mana).
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, BLUE_MANA_TEXT));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBladestitchedSkaabCard::CBladestitchedSkaabCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bladestitched Skaab"), CardType::Creature, CREATURE_TYPE2(Zombie, Soldier), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(3))
{
	// Other Zombies you control get +1/+0.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new CreatureTypeComparer(CREATURE_TYPE(Zombie), false),
			Power(+1), Life(+0)));
	cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CCrossroadsCandleguideCard::CCrossroadsCandleguideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Crossroads Candleguide"), CardType::_ArtifactCreature, CREATURE_TYPE(Scarecrow), nID,
		_T("4"), Power(3), Life(4))
{
	// When this creature enters, exile up to one target card from a graveyard.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCrossroadsCandleguideCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetSubjectCount(0, 1);

	// {2}: Add one mana of any color.
	LPCTSTR manas[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T("2"), AbilityType::Activated, manas[i]));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCrossroadsCandleguideCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CDawnhartWardensCard::CDawnhartWardensCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dawnhart Wardens"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Coven - At the beginning of combat on your turn, if you control three or more creatures with different powers, creatures
	// you control get +1/+0 until end of turn.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CDawnhartWardensCard::SetCovenContext, &CDawnhartWardensCard::BeforePump);
}

bool CDawnhartWardensCard::SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController() && HasCoven(GetController());
}

bool CDawnhartWardensCard::BeforePump(CAbilityAction* pAction)
{
	PumpYourCreatures(pAction->GetController(), 1, 0);
	return true;
}

//____________________________________________________________________________
//
CDennickPiousApprenticeCard::CDennickPiousApprenticeCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Dennick, Pious Apprentice"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Soldier), nID, WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3), Power(3), Life(2),
		_T("Dennick, Pious Apparition"))
	, m_Disturb(this)
	, m_nLastTurn(-1)
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Cards in graveyards can't be the targets of spells or abilities.
	// Not implemented: the engine can't prevent targeting cards in graveyards.

	// Disturb {2}{W}{U}
	m_Disturb.AddDisturbSpell(_T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT);

	// Dennick, Pious Apparition: Whenever one or more creature cards are put into graveyards from anywhere, investigate. This
	// ability triggers only once each turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Graveyard));
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDennickPiousApprenticeCard::SetCreatureCardContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDennickPiousApprenticeCard::BeforeInvestigate));
		AddAbility(cpAbility.GetPointer());
	}

	// Dennick, Pious Apparition: 3/2 Spirit Soldier with flying (and without lifelink)
	SetSecondFaceTypes(this, SingleCreatureType::Spirit, SingleCreatureType::Human);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying);
	AddCardModifier(new CCardKeywordModifier(CardKeyword::Lifelink, FALSE, FALSE));
}

bool CDennickPiousApprenticeCard::SetCreatureCardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!GetOrientation()->IsSecondFaced() || !pCard || !pCard->GetCardType().IsCreature())
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn == m_nLastTurn)
		return false;
	m_nLastTurn = nTurn;
	return true;
}

bool CDennickPiousApprenticeCard::BeforeInvestigate(CAbilityAction* pAction)
{
	Investigate(GetGame(), pAction->GetController());
	return true;
}

CDennickPiousApparitionCard::CDennickPiousApparitionCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Dennick, Pious Apparition"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Spirit, Soldier), nID, _T(""), Power(3), Life(2), Power(2), Life(3), _T("Dennick, Pious Apprentice"))
{
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CDevotedGrafkeeperCard::CDevotedGrafkeeperCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Devoted Grafkeeper"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(1), Power(3), Life(1), _T("Departed Soulkeeper"))
	, m_Disturb(this)
{
	// When this creature enters, mill two cards.
	AddEnterIfTrigger(this, &CDevotedGrafkeeperCard::SetEnterContext, &CDevotedGrafkeeperCard::BeforeMill);

	// Whenever you cast a spell from your graveyard, tap target creature you don't control.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::Stack));
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDevotedGrafkeeperCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDevotedGrafkeeperCard::BeforeTap));
		AddAbility(cpAbility.GetPointer());
	}

	// Disturb {1}{W}{U}
	m_Disturb.AddDisturbSpell(_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT);

	// Departed Soulkeeper: 3/1 Spirit with flying that can block only creatures with flying
	SetSecondFaceTypes(this, SingleCreatureType::Spirit, SingleCreatureType::Human, SingleCreatureType::Peasant);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying | CreatureKeyword::OnlyBlockFlying);
}

bool CDevotedGrafkeeperCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CDevotedGrafkeeperCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return true;
}

bool CDevotedGrafkeeperCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && !GetOrientation()->IsSecondFaced();
}

bool CDevotedGrafkeeperCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

CDepartedSoulkeeperCard::CDepartedSoulkeeperCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Departed Soulkeeper"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T(""), Power(3), Life(1), Power(2), Life(1), _T("Devoted Grafkeeper"))
{
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddCanOnlyBlockFlying(FALSE);
}

//____________________________________________________________________________
//
CFleshtakerCard::CFleshtakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fleshtaker"), CardType::Creature, CREATURE_TYPE2(Human, Assassin), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Whenever you sacrifice another creature, you gain 1 life and scry 1.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFleshtakerCard::SetSacrificeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFleshtakerCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}, Sacrifice another creature: This creature gets +2/+2 until end of turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
		cpAbility->SetAbilityText(_T("This creature gets +2/+2 until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFleshtakerCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CFleshtakerCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && moveType == MoveType::Sacrifice;
}

bool CFleshtakerCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

bool CFleshtakerCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CGrizzlyGhoulCard::CGrizzlyGhoulCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grizzly Ghoul"), CardType::Creature, CREATURE_TYPE2(Zombie, Bear), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(3))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CGrizzlyGhoulCard::OnZoneChanged))
	, m_nTurn(-1)
	, m_nDied(0)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// This creature enters with a +1/+1 counter on it for each creature that died this turn.
	// (the creatures that die are counted from any zone, without triggering, as Arclight Phoenix)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(
			::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetPlayableFrom(ZoneId::_AllZones);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGrizzlyGhoulCard::SetDiesContext));
		AddAbility(cpAbility.GetPointer());
	}
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

bool CGrizzlyGhoulCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn != m_nTurn)
	{
		m_nTurn = nTurn;
		m_nDied = 0;
	}
	if (pCard && pCard != this)
		++m_nDied;
	return false;
}

void CGrizzlyGhoulCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield &&
		GetGame()->GetGameTurnNumber() == m_nTurn && m_nDied > 0)
		CCardCounterModifier(_T("+1/+1"), m_nDied).ApplyTo(this);
}

//____________________________________________________________________________
//
CKatildaDawnhartPrimeCard::CKatildaDawnhartPrimeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Katilda, Dawnhart Prime"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Protection from Werewolves. Human creatures you control have "{T}: Add one mana of any of this creature's colors."
	// Not implemented: protection from a creature type, and granting mana abilities.
	// (Katilda itself has the mana ability: {T}: Add {G} or {W})
	LPCTSTR manas[] = { GREEN_MANA_TEXT, WHITE_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, manas[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}

	// {4}{G}{W}, {T}: Put a +1/+1 counter on each creature you control.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") GREEN_MANA_TEXT WHITE_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on each creature you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKatildaDawnhartPrimeCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CKatildaDawnhartPrimeCard::BeforeCounters(CAbilityAction* pAction)
{
	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	CCountedCardContainer creatures;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature())
			creatures.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	for (int i = 0; i < creatures.GetSize(); ++i)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CKessigNaturalistCard::CKessigNaturalistCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Kessig Naturalist"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2), Power(3), Life(3), _T("Lord of the Ulvenwald"))
	, m_DayNight(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKessigNaturalistCard::OnManaSelected))
{
	// Whenever this creature attacks, add {R} or {G}. Until end of turn, you don't lose this mana as steps and phases end.
	// (both faces) Partial: the mana is lost as the step ends. Daybound (CDayNightSupport)
	AddSelfAttackTrigger(this, &CKessigNaturalistCard::BeforeMana);

	// Lord of the Ulvenwald: Other Wolves and Werewolves you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false), new BackFaceUpComparer(this)),
				Power(+1), Life(+1)));
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool CKessigNaturalistCard::BeforeMana(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Add {R}");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Add {G}");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CKessigNaturalistCard::OnManaSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			CManaPoolModifier(CManaPoolModifier::Operation::Add,
				CManaPool::CManaPool(it->dwContext == 0 ? RED_MANA_TEXT : GREEN_MANA_TEXT)).ApplyTo(pSelectionPlayer);
}

CLordoftheUlvenwaldCard::CLordoftheUlvenwaldCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Lord of the Ulvenwald"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(3), Life(3), Power(2), Life(2), _T("Kessig Naturalist"))
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CLiesaForgottenArchangelCard::CLiesaForgottenArchangelCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Liesa, Forgotten Archangel"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Angel), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(5))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Whenever another nontoken creature you control dies, return that card to its owner's hand at the beginning of the next end
	// step.
	AddAnotherCreatureDiesTrigger(this, &CLiesaForgottenArchangelCard::SetDiesContext, &CLiesaForgottenArchangelCard::BeforeReturn);

	// If a creature an opponent controls would die, exile it instead.
	// Not implemented: there are no replacement effects for all the creatures of a player.
}

bool CLiesaForgottenArchangelCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard == this || pCard->GetCardType().IsToken())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CLiesaForgottenArchangelCard::BeforeReturn(CAbilityAction* pAction)
{
	// (as Tiana, Ship's Caretaker)
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return true;
	CScheduledCardModifier pReturn = CScheduledCardModifier(GetGame(),
		new CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others),
		TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
	pReturn.ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
COldStickfingersCard::COldStickfingersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Old Stickfingers"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Horror), nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(0), Life(0))
{
	// {X}{B}{G}. When you cast this spell, reveal cards from the top of your library until you reveal X creature cards. Put all
	// creature cards revealed this way into your graveyard, then put the rest on the bottom of your library in a random order.
	// (creature spell with {X} as Ivy Elemental) Partial: the cards are revealed as the spell resolves.
	AddPlayableIf(this, GetSpells().GetAt(0), &COldStickfingersCard::Never);

	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(this, AbilityType::Creature, BLACK_MANA_TEXT GREEN_MANA_TEXT));
	cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COldStickfingersCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());

	// Old Stickfingers's power and toughness are each equal to the number of creature cards in your graveyard.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Graveyard, new AnyCreatureComparer));
	AddAbility(cpAbility.GetPointer());
}

bool COldStickfingersCard::BeforeResolution(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);

	CCountedCardContainer rest;
	int nFound = 0;
	for (int i = pLibrary->GetSize() - 1; i >= 0 && nFound < nX; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (pCard->GetCardType().IsCreature())
		{
			CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others).ApplyTo(pCard);
			++nFound;
		}
		else
			rest.AddCard(pCard, CardPlacement::Top);
	}
	PutOnBottomRandomly(pController, rest);
	return true;
}

//____________________________________________________________________________
//
CRootcoilCreeperCard::CRootcoilCreeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rootcoil Creeper"), CardType::Creature, CREATURE_TYPE2(Plant, Horror), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
{
	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// {T}: Add two mana of any one color. Spend this mana only to cast spells from your graveyard.
	// Not implemented: there is no restricted mana.

	// {G}{U}, {T}, Exile this creature: Return target card with flashback you own from exile to your hand.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, GREEN_MANA_TEXT BLUE_MANA_TEXT, new FlashbackOrDisturbComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddExileCost();
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Exile);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRootcoilCreeperCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CRootcoilCreeperCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Exile)
		CMoveCardModifier(ZoneId::Exile, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSigardaChampionofLightCard::CSigardaChampionofLightCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Sigarda, Champion of Light"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Angel), nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
	, m_HumanFilter(_T("a Human creature card"), _T("Human creature cards"),
		new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Human), false)))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Humans you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Human), false),
				Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Coven - Whenever Sigarda attacks, if you control three or more creatures with different powers, look at the top five cards
	// of your library. You may reveal a Human creature card from among them and put it into your hand. Put the rest on the bottom
	// of your library in a random order. (partial: in the order you choose)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::AttackEventCallback,
							   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSigardaChampionofLightCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSigardaChampionofLightCard::BeforeLook));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSigardaChampionofLightCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return HasCoven(GetController()) == TRUE;
}

bool CSigardaChampionofLightCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 5, 0, 1, &m_HumanFilter);
	return true;
}

//____________________________________________________________________________
//
CSlogurktheOverslimeCard::CSlogurktheOverslimeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Slogurk, the Overslime"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Ooze), nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever a land card is put into your graveyard from anywhere, put a +1/+1 counter on Slogurk.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Graveyard));
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("lands")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSlogurktheOverslimeCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// Remove three +1/+1 counters from Slogurk: Return it to its owner's hand.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(_T("+1/+1")), -3);
		cpAbility->SetAbilityText(_T("Return Slogurk to its owner's hand. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSlogurktheOverslimeCard::BeforeBounce));
		AddAbility(cpAbility.GetPointer());
	}

	// When Slogurk leaves the battlefield, return up to three target land cards from your graveyard to your hand.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
									 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
		cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetSubjectCount(0, 3);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSlogurktheOverslimeCard::BeforeReturnLands));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSlogurktheOverslimeCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

bool CSlogurktheOverslimeCard::BeforeBounce(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(this);
	return true;
}

bool CSlogurktheOverslimeCard::BeforeReturnLands(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(targets.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CStormSkreelixCard::CStormSkreelixCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Storm Skreelix"), CardType::Creature, CREATURE_TYPE2(Drake, Horror), nID,
		_T("3") BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(4))
{
	// Instant and sorcery spells you cast cost {1} less to cast.
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new CardTypeComparer(CardType::Instant | CardType::Sorcery, false), _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you cast an instant or sorcery spell, this creature gets +2/+0 until end of turn.
	AddInstantSorceryCastTrigger(this, &CStormSkreelixCard::BeforePump);
}

bool CStormSkreelixCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
//
CSunriseCavalierCard::CSunriseCavalierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sunrise Cavalier"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
	, m_DayNight(this, FALSE)
{
	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// If it's neither day nor night, it becomes day as this creature enters. (CDayNightSupport)

	// Whenever day becomes night or night becomes day, put a +1/+1 counter on target creature you control.
	CTargeting* pTargeting = AddDayNightTargetTrigger(this, &CSunriseCavalierCard::BeforeCounter, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CSunriseCavalierCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CTovolarDireOverlordCard::CTovolarDireOverlordCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Tovolar, Dire Overlord"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Werewolf), nID, _T("1") RED_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3), Power(4), Life(4),
		_T("Tovolar, the Midnight Scourge"))
	, m_DayNight(this)
{
	// Whenever a Wolf or Werewolf you control deals combat damage to a player, draw a card. (both faces) Daybound (CDayNightSupport)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTovolarDireOverlordCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTovolarDireOverlordCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your upkeep, if you control three or more Wolves and/or Werewolves, it becomes night. Then transform any
	// number of Human Werewolves you control. (the daybound permanents transform as it becomes night)
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CTovolarDireOverlordCard::SetUpkeepContext, &CTovolarDireOverlordCard::BeforeNight);

	// Tovolar, the Midnight Scourge: {X}{R}{G}: Target Wolf or Werewolf you control gets +X/+0 and gains trample until end of turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, RED_MANA_TEXT GREEN_MANA_TEXT,
				new CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false), FALSE));
		cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTovolarDireOverlordCard::BeforePump));
		AddFaceTrait(cpAbility.GetPointer(), this, SecondFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool CTovolarDireOverlordCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	return pFromCard && pFromCard->GetCardType().IsCreature() && pToPlayer != GetController() &&
		CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false)(pFromCard);
}

bool CTovolarDireOverlordCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CTovolarDireOverlordCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !GetOrientation()->IsSecondFaced() && CountWolvesAndWerewolves(GetController()) >= 3;
}

bool CTovolarDireOverlordCard::BeforeNight(CAbilityAction* pAction)
{
	if (CountWolvesAndWerewolves(pAction->GetController()) >= 3)
		CDayNightSupport::BecomeNight(GetGame(), this);
	return true;
}

bool CTovolarDireOverlordCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, GetX(pAction), 0, CreatureKeyword::Trample);
	return false;
}

CTovolartheMidnightScourgeCard::CTovolartheMidnightScourgeCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Tovolar, the Midnight Scourge"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE(Werewolf), nID, _T(""), Power(4), Life(4), Power(3), Life(3), _T("Tovolar, Dire Overlord"))
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CVadrikAstralArchmageCard::CVadrikAstralArchmageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vadrik, Astral Archmage"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT, Power(1), Life(2))
	, m_DayNight(this, FALSE)
{
	// If it's neither day nor night, it becomes day as Vadrik enters. (CDayNightSupport)

	// Instant and sorcery spells you cast cost {X} less to cast, where X is Vadrik's power. (one {1} reduction for each point of
	// power, up to 10)
	for (int n = 1; n <= 10; ++n)
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this,
				new AndCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false), new SourcePowerAtLeastComparer(this, n)),
				_T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever day becomes night or night becomes day, put a +1/+1 counter on Vadrik.
	AddDayNightTrigger(this, &CVadrikAstralArchmageCard::BeforeCounter);
}

bool CVadrikAstralArchmageCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CVampireSocialiteCard::CVampireSocialiteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vampire Socialite"), CardType::Creature, CREATURE_TYPE2(Vampire, Noble), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, if an opponent lost life this turn, put a +1/+1 counter on each other Vampire you control.
	AddEnterIfTrigger(this, &CVampireSocialiteCard::SetEnterContext, &CVampireSocialiteCard::BeforeCounters);

	// As long as an opponent lost life this turn, each other Vampire you control enters with an additional +1/+1 counter on it.
	// (put as it enters, without the stack, as Rhythm of the Wild)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVampireSocialiteCard::SetOtherEnterContext));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CVampireSocialiteCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return OpponentLostLifeThisTurn(GetController()) == TRUE;
}

bool CVampireSocialiteCard::BeforeCounters(CAbilityAction* pAction)
{
	CreatureTypeComparer vampires(CREATURE_TYPE(Vampire), false);
	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	CCountedCardContainer others;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i) != this && battlefield.GetAt(i)->GetCardType().IsCreature() && vampires(battlefield.GetAt(i)))
			others.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	for (int i = 0; i < others.GetSize(); ++i)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(others.GetAt(i));
	return true;
}

bool CVampireSocialiteCard::SetOtherEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this || !pCard->GetCardType().IsCreature() || !pFromZone || pFromZone->GetZoneId() == ZoneId::Battlefield)
		return false;
	if (CreatureTypeComparer(CREATURE_TYPE(Vampire), false)(pCard) && OpponentLostLifeThisTurn(GetController()))
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
