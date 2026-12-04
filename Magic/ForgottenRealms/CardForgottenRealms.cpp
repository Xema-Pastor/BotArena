#include "stdafx.h"
#include "CardForgottenRealms.h"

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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CCaveoftheFrostDragonCard);
		DEFINE_CARD(CDenoftheBugbearCard);
		DEFINE_CARD(CHallofStormGiantsCard);
		DEFINE_CARD(CHiveoftheEyeTyrantCard);
		DEFINE_CARD(CLairoftheHydraCard);
		DEFINE_CARD(CDungeonDescentCard);
		DEFINE_CARD(CTempleoftheDragonQueenCard);
		DEFINE_CARD(CTreasureVaultCard);
		DEFINE_CARD(CEllywickTumblestrumCard);
		DEFINE_CARD(CGrandMasterofFlowersCard);
		DEFINE_CARD(CLolthSpiderQueenCard);
		DEFINE_CARD(CMordenkainenCard);
		DEFINE_CARD(CZarielArchdukeofAvernusCard);
		DEFINE_CARD(CBarbarianClassCard);
		DEFINE_CARD(CBardClassCard);
		DEFINE_CARD(CCharmedSleepCard);
		DEFINE_CARD(CClericClassCard);
		DEFINE_CARD(CDruidClassCard);
		DEFINE_CARD(CFighterClassCard);
		DEFINE_CARD(CFindthePathCard);
		DEFINE_CARD(CFlyCard);
		DEFINE_CARD(CMonkClassCard);
		DEFINE_CARD(CPaladinClassCard);
		DEFINE_CARD(CPrecipitousDropCard);
		DEFINE_CARD(CRangerClassCard);
		DEFINE_CARD(CRayofFrostCard);
		DEFINE_CARD(CRogueClassCard);
		DEFINE_CARD(CSkeletalSwarmingCard);
		DEFINE_CARD(CSorcererClassCard);
		DEFINE_CARD(CTeleportationCircleCard);
		DEFINE_CARD(CWarlockClassCard);
		DEFINE_CARD(CWizardClassCard);
		DEFINE_CARD(CMaceCard);
		DEFINE_CARD(CBagofHoldingCard);
		DEFINE_CARD(CBootsofSpeedCard);
		DEFINE_CARD(CDancingSwordCard);
		DEFINE_CARD(CDelversTorchCard);
		DEFINE_CARD(CDuelingRapierCard);
		DEFINE_CARD(CDungeonMapCard);
		DEFINE_CARD(CEyeofVecnaCard);
		DEFINE_CARD(CFiftyFeetofRopeCard);
		DEFINE_CARD(CGoblinMorningstarCard);
		DEFINE_CARD(CGreataxeCard);
		DEFINE_CARD(CHandofVecnaCard);
		DEFINE_CARD(CInstrumentoftheBardsCard);
		DEFINE_CARD(CLeatherArmorCard);
		DEFINE_CARD(CMimicCard);
		DEFINE_CARD(COrbofDragonkindCard);
		DEFINE_CARD(CPaladinsShieldCard);
		DEFINE_CARD(CPlateArmorCard);
		DEFINE_CARD(CPortableHoleCard);
		DEFINE_CARD(CPotionofHealingCard);
		DEFINE_CARD(CRangersLongbowCard);
		DEFINE_CARD(CReapersTalismanCard);
		DEFINE_CARD(CSpareDaggerCard);
		DEFINE_CARD(CSphereofAnnihilationCard);
		DEFINE_CARD(CSpikedPitTrapCard);
		DEFINE_CARD(CTheBlackstaffofWaterdeepCard);
		DEFINE_CARD(CTheBookofExaltedDeedsCard);
		DEFINE_CARD(CTheBookofVileDarknessCard);
		DEFINE_CARD(CTheDeckofManyThingsCard);
		DEFINE_CARD(CThievesToolsCard);
		DEFINE_CARD(CTreasureChestCard);
		DEFINE_CARD(CTrickstersTalismanCard);
		DEFINE_CARD(CVorpalSwordCard);
		DEFINE_CARD(CCheckforTrapsCard);
		DEFINE_CARD(CCompelledDuelCard);
		DEFINE_CARD(CDemogorgonsClutchesCard);
		DEFINE_CARD(CDevourIntellectCard);
		DEFINE_CARD(CFatesReversalCard);
		DEFINE_CARD(CGrimBountyCard);
		DEFINE_CARD(CImprovisedWeaponryCard);
		DEFINE_CARD(CKickintheDoorCard);
		DEFINE_CARD(CLongRestCard);
		DEFINE_CARD(CMagicMissileCard);
		DEFINE_CARD(CMeteorSwarmCard);
		DEFINE_CARD(CPowerofPersuasionCard);
		DEFINE_CARD(CPriceofLoyaltyCard);
		DEFINE_CARD(CSplitthePartyCard);
		DEFINE_CARD(CTashasHideousLaughterCard);
		DEFINE_CARD(CWishCard);
		DEFINE_CARD(CYouFindaCursedIdolCard);
		DEFINE_CARD(CYouMeetinaTavernCard);
		DEFINE_CARD(CBartheGateCard);
		DEFINE_CARD(CBullsStrengthCard);
		DEFINE_CARD(CBurningHandsCard);
		DEFINE_CARD(CChooseYourWeaponCard);
		DEFINE_CARD(CContactOtherPlaneCard);
		DEFINE_CARD(CCriticalHitCard);
		DEFINE_CARD(CDeadlyDisputeCard);
		DEFINE_CARD(CDivineSmiteCard);
		DEFINE_CARD(CDragonsFireCard);
		DEFINE_CARD(CEyesoftheBeholderCard);
		DEFINE_CARD(CFaridehsFireballCard);
		DEFINE_CARD(CFeignDeathCard);
		DEFINE_CARD(CHuntersMarkCard);
		DEFINE_CARD(CMordenkainensPolymorphCard);
		DEFINE_CARD(CPlummetCard);
		DEFINE_CARD(CPowerWordKillCard);
		DEFINE_CARD(CRallyManeuverCard);
		DEFINE_CARD(CRayofEnfeeblementCard);
		DEFINE_CARD(CShockingGraspCard);
		DEFINE_CARD(CSpoilsoftheHuntCard);
		DEFINE_CARD(CSuddenInsightCard);
		DEFINE_CARD(CUnexpectedWindfallCard);
		DEFINE_CARD(CWildShapeCard);
		DEFINE_CARD(CYouCometoaRiverCard);
		DEFINE_CARD(CYouCometotheGnollCampCard);
		DEFINE_CARD(CYouFindSomePrisonersCard);
		DEFINE_CARD(CYouFindtheVillainsLairCard);
		DEFINE_CARD(CYouHappenOnaGladeCard);
		DEFINE_CARD(CYouHearSomethingonWatchCard);
		DEFINE_CARD(CYoureAmbushedontheRoadCard);
		DEFINE_CARD(CYouSeeaGuardApproachCard);
		DEFINE_CARD(CYouSeeaPairofGoblinsCard);
		DEFINE_CARD(CArboreaPegasusCard);
		DEFINE_CARD(CBlinkDogCard);
		DEFINE_CARD(CCelestialUnicornCard);
		DEFINE_CARD(CCloisterGargoyleCard);
		DEFINE_CARD(CDawnbringerClericCard);
		DEFINE_CARD(CDevotedPaladinCard);
		DEFINE_CARD(CDragonsDiscipleCard);
		DEFINE_CARD(CDwarfholdChampionCard);
		DEFINE_CARD(CFlumphCard);
		DEFINE_CARD(CGloomStalkerCard);
		DEFINE_CARD(CGuardianofFaithCard);
		DEFINE_CARD(CHalfElfMonkCard);
		DEFINE_CARD(CIcingdeathFrostTyrantCard);
		DEFINE_CARD(CIngeniousSmithCard);
		DEFINE_CARD(CKeenEaredSentryCard);
		DEFINE_CARD(CLoyalWarhoundCard);
		DEFINE_CARD(CMonkoftheOpenHandCard);
		DEFINE_CARD(CMoonBlessedClericCard);
		DEFINE_CARD(CNadaarSelflessPaladinCard);
		DEFINE_CARD(COswaldFiddlebenderCard);
		DEFINE_CARD(CPlanarAllyCard);
		DEFINE_CARD(CPriestofAncientLoreCard);
		DEFINE_CARD(CRangersHawkCard);
		DEFINE_CARD(CSteadfastPaladinCard);
		DEFINE_CARD(CVeteranDungeoneerCard);
		DEFINE_CARD(CWhiteDragonCard);
		DEFINE_CARD(CBuletteCard);
		DEFINE_CARD(CCircleofDreamsDruidCard);
		DEFINE_CARD(CCircleoftheMoonDruidCard);
		DEFINE_CARD(CDireWolfProwlerCard);
		DEFINE_CARD(CElturgardRangerCard);
		DEFINE_CARD(CFroghemothCard);
		DEFINE_CARD(CGnollHunterCard);
		DEFINE_CARD(CGreenDragonCard);
		DEFINE_CARD(CHillGiantHerdgorgerCard);
		DEFINE_CARD(CInspiringBardCard);
		DEFINE_CARD(CIntrepidOutlanderCard);
		DEFINE_CARD(CLoathsomeTrollCard);
		DEFINE_CARD(CLurkingRoperCard);
		DEFINE_CARD(CNeverwinterDryadCard);
		DEFINE_CARD(COchreJellyCard);
		DEFINE_CARD(COldGnawboneCard);
		DEFINE_CARD(COwlbearCard);
		DEFINE_CARD(CProsperousInnkeeperCard);
		DEFINE_CARD(CPurpleWormCard);
		DEFINE_CARD(CScaledHerbalistCard);
		DEFINE_CARD(CSylvanShepherdCard);
		DEFINE_CARD(CTheTarrasqueCard);
		DEFINE_CARD(CUnderdarkBasiliskCard);
		DEFINE_CARD(CVarisSilverymoonRangerCard);
		DEFINE_CARD(CWanderingTroubadourCard);
		DEFINE_CARD(CWerewolfPackLeaderCard);
		DEFINE_CARD(CArmoryVeteranCard);
		DEFINE_CARD(CBattleCryGoblinCard);
		DEFINE_CARD(CBrazenDwarfCard);
		DEFINE_CARD(CEarthCultElementalCard);
		DEFINE_CARD(CFlameskullCard);
		DEFINE_CARD(CGoblinJavelineerCard);
		DEFINE_CARD(CHoardingOgreCard);
		DEFINE_CARD(CHobgoblinBanditLordCard);
		DEFINE_CARD(CHobgoblinCaptainCard);
		DEFINE_CARD(CHulkingBugbearCard);
		DEFINE_CARD(CInfernooftheStarMountsCard);
		DEFINE_CARD(CJadedSellSwordCard);
		DEFINE_CARD(CMinionoftheMightyCard);
		DEFINE_CARD(CPlunderingBarbarianCard);
		DEFINE_CARD(CRedDragonCard);
		DEFINE_CARD(CRustMonsterCard);
		DEFINE_CARD(CSwarmingGoblinsCard);
		DEFINE_CARD(CTigerTribeHunterCard);
		DEFINE_CARD(CValorSingerCard);
		DEFINE_CARD(CXornCard);
		DEFINE_CARD(CZaltoFireGiantDukeCard);
		DEFINE_CARD(CAcererakTheArchlichCard);
		DEFINE_CARD(CBalefulBeholderCard);
		DEFINE_CARD(CBlackDragonCard);
		DEFINE_CARD(CClatteringSkeletonsCard);
		DEFINE_CARD(CDeathPriestofMyrkulCard);
		DEFINE_CARD(CDriderCard);
		DEFINE_CARD(CDungeonCrawlerCard);
		DEFINE_CARD(CEbondeathDracolichCard);
		DEFINE_CARD(CForswornPaladinCard);
		DEFINE_CARD(CGelatinousCubeCard);
		DEFINE_CARD(CGrimWandererCard);
		DEFINE_CARD(CHeraldofHadarCard);
		DEFINE_CARD(CHiredHexbladeCard);
		DEFINE_CARD(CHoardRobberCard);
		DEFINE_CARD(CLightfootRogueCard);
		DEFINE_CARD(CManticoreCard);
		DEFINE_CARD(CSepulcherGhoulCard);
		DEFINE_CARD(CShamblingGhastCard);
		DEFINE_CARD(CSkullportMerchantCard);
		DEFINE_CARD(CVampireSpawnCard);
		DEFINE_CARD(CWestgateRegentCard);
		DEFINE_CARD(CWightCard);
		DEFINE_CARD(CYuanTiFangBladeCard);
		DEFINE_CARD(CZombieOgreCard);
		DEFINE_CARD(CAberrantMindSorcererCard);
		DEFINE_CARD(CAirCultElementalCard);
		DEFINE_CARD(CArcaneInvestigatorCard);
		DEFINE_CARD(CBlueDragonCard);
		DEFINE_CARD(CCleverConjurerCard);
		DEFINE_CARD(CDisplacerBeastCard);
		DEFINE_CARD(CDjinniWindseerCard);
		DEFINE_CARD(CDragonTurtleCard);
		DEFINE_CARD(CEccentricApprenticeCard);
		DEFINE_CARD(CFeywildTricksterCard);
		DEFINE_CARD(CGrazilaxxIllithidScholarCard);
		DEFINE_CARD(CGuildThiefCard);
		DEFINE_CARD(CIymrithDesertDoomCard);
		DEFINE_CARD(CMindFlayerCard);
		DEFINE_CARD(CPixieGuideCard);
		DEFINE_CARD(CRimeshieldFrostGiantCard);
		DEFINE_CARD(CScionofStygiaCard);
		DEFINE_CARD(CSecretDoorCard);
		DEFINE_CARD(CShortcutSeekerCard);
		DEFINE_CARD(CSilverRavenCard);
		DEFINE_CARD(CSoulknifeSpyCard);
		DEFINE_CARD(CYuanTiMalisonCard);
		DEFINE_CARD(CAdultGoldDragonCard);
		DEFINE_CARD(CBarrowinofClanUndurrCard);
		DEFINE_CARD(CBruenorBattlehammerCard);
		DEFINE_CARD(CDrizztDoUrdenCard);
		DEFINE_CARD(CFaridehDevilsChosenCard);
		DEFINE_CARD(CGretchenTitchwillowCard);
		DEFINE_CARD(CHamaPasharRuinSeekerCard);
		DEFINE_CARD(CIronGolemCard);
		DEFINE_CARD(CKalainReclusivePainterCard);
		DEFINE_CARD(CKrydleofBaldursGateCard);
		DEFINE_CARD(CMinscBelovedRangerCard);
		DEFINE_CARD(COrcusPrinceofUndeathCard);
		DEFINE_CARD(CShessraDeathsWhisperCard);
		DEFINE_CARD(CTargNarDemonFangGnollCard);
		DEFINE_CARD(CTiamatCard);
		DEFINE_CARD(CTrelasarraMoonDancerCard);
		DEFINE_CARD(CTriumphantAdventurerCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
CAfrCreatureLandBase::CAfrCreatureLandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana)
	: CNonbasicLandCard(pGame, strCardName, nID)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CAfrCreatureLandBase::OnZoneChanged))
{
	// If you control two or more other lands, this land enters tapped. (as the fastlands of Kaladesh)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// {T}: Add {mana}.
	AddTapManaAbility(this, strMana);
}

void CAfrCreatureLandBase::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;

	// This land is already on the battlefield: two or more other lands are three or more lands
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield &&
		CCardFilter::GetFilter(_T("lands"))->CountIncluded(pBattlefield->GetCardContainer()) > 2)
	{
		GetOrientation()->Tap();
	}
}

//____________________________________________________________________________
//
CCaveoftheFrostDragonCard::CCaveoftheFrostDragonCard(CGame* pGame, UINT nID)
	: CAfrCreatureLandBase(pGame, _T("Cave of the Frost Dragon"), nID, WHITE_MANA_TEXT)
{
	// {4}{W}: This land becomes a 3/4 white Dragon creature with flying until end of turn. It's still a land.
	counted_ptr<CIsAlsoAAbility> cpAbility(
		::CreateObject<CIsAlsoAAbility>(this, _T("4") WHITE_MANA_TEXT, _T("Dragon (AFR)"), 64179));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CDenoftheBugbearCard::CDenoftheBugbearCard(CGame* pGame, UINT nID)
	: CAfrCreatureLandBase(pGame, _T("Den of the Bugbear"), nID, RED_MANA_TEXT)
{
	// {3}{R}: Until end of turn, this land becomes a 3/2 red Goblin creature with "Whenever this creature attacks, create a 1/1
	// red Goblin creature token that's tapped and attacking." It's still a land.
	// Partial: the Goblin token is created tapped, but not attacking.
	counted_ptr<CIsAlsoAAbility> cpAbility(
		::CreateObject<CIsAlsoAAbility>(this, _T("3") RED_MANA_TEXT, _T("Goblin (AFR)"), 64180));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CHallofStormGiantsCard::CHallofStormGiantsCard(CGame* pGame, UINT nID)
	: CAfrCreatureLandBase(pGame, _T("Hall of Storm Giants"), nID, BLUE_MANA_TEXT)
	, m_Ward(this)
{
	// {5}{U}: Until end of turn, this land becomes a 7/7 blue Giant creature with ward {3}. It's still a land.
	counted_ptr<CIsAlsoAAbility> cpAbility(
		::CreateObject<CIsAlsoAAbility>(this, _T("5") BLUE_MANA_TEXT, _T("Giant (AFR)"), 64181));
	AddAbility(cpAbility.GetPointer());

	// The ward of the Giant is on the land, only while it's a creature
	m_Ward.SetManaCost(_T("3"));
	m_Ward.SetCreatureOnly(TRUE);
}

//____________________________________________________________________________
//
CHiveoftheEyeTyrantCard::CHiveoftheEyeTyrantCard(CGame* pGame, UINT nID)
	: CAfrCreatureLandBase(pGame, _T("Hive of the Eye Tyrant"), nID, BLACK_MANA_TEXT)
{
	// {3}{B}: Until end of turn, this land becomes a 3/3 black Beholder creature with menace and "Whenever this creature
	// attacks, exile target card from defending player's graveyard." It's still a land.
	counted_ptr<CIsAlsoAAbility> cpAbility(
		::CreateObject<CIsAlsoAAbility>(this, _T("3") BLACK_MANA_TEXT, _T("Beholder (AFR)"), 64182));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CLairoftheHydraCard::CLairoftheHydraCard(CGame* pGame, UINT nID)
	: CAfrCreatureLandBase(pGame, _T("Lair of the Hydra"), nID, GREEN_MANA_TEXT)
{
	// {X}{G}: Until end of turn, this land becomes an X/X green Hydra creature. It's still a land. X can't be 0.
	// (the Hydra (AFR) token of ATokens with its power and toughness set to X, as Destiny Spinner)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, GREEN_MANA_TEXT));
	cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpAbility->SetAbilityText(_T("{X}{G}: This land becomes an X/X green Hydra creature until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLairoftheHydraCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());
}

bool CLairoftheHydraCard::BeforeAnimate(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX <= 0 || GetZoneId() != ZoneId::Battlefield)
		return true;

	if (!GetIsAlsoA())
	{
		CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(_T("Hydra (AFR)"), 64183, pAction->GetController());
		CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
			TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
		pAnimate->ApplyTo(this);
		pRemove.ApplyTo(this);
	}

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetIsAlsoA());
	if (pCreature)
	{
		pCreature->SetPrintedPower(Power(nX));
		pCreature->SetPrintedToughness(Life(nX));
	}
	return true;
}

//____________________________________________________________________________
//
CDungeonDescentCard::CDungeonDescentCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Dungeon Descent"), nID)
	, m_LegendaryFilter(_T("an untapped legendary creature you control"), _T("untapped legendary creatures you control"),
		new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Legendary, false)))
{
	// This land enters tapped. {T}: Add {C}.
	SetIntoPlayTapped();
	AddTapManaAbility(this, _T("1"));

	// {4}, {T}, Tap an untapped legendary creature you control: Venture into the dungeon. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddTapCardCost(1, &m_LegendaryFilter);
	cpAbility->SetAbilityText(_T("{4}, {T}, Tap an untapped legendary creature you control: Venture into the dungeon. Activates"));
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDungeonDescentCard::BeforeVenture));
	AddAbility(cpAbility.GetPointer());
}

bool CDungeonDescentCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTempleoftheDragonQueenCard::CTempleoftheDragonQueenCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Temple of the Dragon Queen"), nID)
	, m_ColorSelection(pGame, CSelectionSupport::SelectionCallback(this, &CTempleoftheDragonQueenCard::OnColorSelected))
	, m_nColor(-1)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CTempleoftheDragonQueenCard::OnZoneChanged))
{
	// As this land enters, you may reveal a Dragon card from your hand. This land enters tapped unless you revealed a Dragon card
	// this way or you control a Dragon.
	// Partial: the Dragon card in the hand is revealed automatically (it isn't shown).
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// As this land enters, choose a color. (as Shimmerdrift Vale)
	// Partial: the color is chosen by a triggered ability right after it enters.
	AddEnterTrigger(this, &CTempleoftheDragonQueenCard::BeforeChoose);

	// {T}: Add one mana of the chosen color. (one mana ability for each color, playable only with that color chosen)
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	BOOL (CTempleoftheDragonQueenCard::*conditions[])(BOOL) = { &CTempleoftheDragonQueenCard::IsWhite, &CTempleoftheDragonQueenCard::IsBlue,
		&CTempleoftheDragonQueenCard::IsBlack, &CTempleoftheDragonQueenCard::IsRed, &CTempleoftheDragonQueenCard::IsGreen };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), conditions[i]);
		AddAbility(cpAbility.GetPointer());
	}
}

void CTempleoftheDragonQueenCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	// A Dragon card in the hand (revealed) or a Dragon on the battlefield
	CreatureTypeComparer dragon(CREATURE_TYPE(Dragon), false);
	CPlayer* pController = GetController();
	CZone* pZones[] = { pController->GetZoneById(ZoneId::Hand), pController->GetZoneById(ZoneId::Battlefield) };
	for (int z = 0; z < 2; ++z)
		for (int i = 0; i < pZones[z]->GetSize(); ++i)
		{
			CCard* pOther = pZones[z]->GetAt(i);
			if (pOther != this && dragon(pOther))
				return;
		}

	GetOrientation()->Tap();
}

bool CTempleoftheDragonQueenCard::BeforeChoose(CAbilityAction* pAction)
{
	m_nColor = -1;
	LPCTSTR names[] = { _T("white"), _T("blue"), _T("black"), _T("red"), _T("green") };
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

void CTempleoftheDragonQueenCard::OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_nColor = (int)it->dwContext;
}

//____________________________________________________________________________
//
CTreasureVaultCard::CTreasureVaultCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Treasure Vault"), nID, CardType::NonbasicLand | CardType::Artifact)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {X}{X}, {T}, Sacrifice this land: Create X Treasure tokens.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, TRUE);
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("{X}{X}, {T}, Sacrifice this land: Create X Treasure tokens. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTreasureVaultCard::BeforeTreasures));
	AddAbility(cpAbility.GetPointer());
}

bool CTreasureVaultCard::BeforeTreasures(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
		CreateTreasure(GetGame(), pAction->GetController(), nX);
	return true;
}

//____________________________________________________________________________
//
CEllywickTumblestrumCard::CEllywickTumblestrumCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Ellywick Tumblestrum"), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, PlaneswalkerType::Ellywick, 4)
	, m_CreatureSelection(pGame, CSelectionSupport::SelectionCallback(this, &CEllywickTumblestrumCard::OnCreatureSelected))
{
	// +1: Venture into the dungeon.
	AddLoyaltyAbility(this, +1, _T("+1: Venture into the dungeon. Activates"), &CEllywickTumblestrumCard::BeforeVenture);

	// -2: Look at the top six cards of your library. You may reveal a creature card from among them and put it into your hand.
	// If it's legendary, you gain 3 life. Put the rest on the bottom of your library in a random order.
	AddLoyaltyAbility(this, -2, _T("-2: Look at the top six cards of your library. You may put a creature card from among them into your hand. Activates"),
		&CEllywickTumblestrumCard::BeforeLook);

	// -7: You get an emblem with "Creatures you control have trample and haste and get +2/+2 for each differently named dungeon
	// you've completed."
	AddEmblemLoyaltyAbility(this, -7, _T("Ellywick Tumblestrum Emblem"), 61176,
		_T("-7: You get an emblem with \"Creatures you control have trample and haste and get +2/+2 for each differently named dungeon you've completed.\" Activates"));
}

bool CEllywickTumblestrumCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

bool CEllywickTumblestrumCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	int nCount = pLibrary->GetSize() < 6 ? pLibrary->GetSize() : 6;
	if (nCount <= 0)
		return true;

	// The creature cards among the top six (the selection puts the rest on the bottom)
	std::vector<SelectionEntry> entries;
	for (int i = pLibrary->GetSize() - 1; i >= pLibrary->GetSize() - nCount; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;

		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't put a creature card into your hand");
	entries.push_back(none);
	m_CreatureSelection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)nCount);
	return true;
}

void CEllywickTumblestrumCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CZone* pLibrary = pSelectionPlayer->GetZoneById(ZoneId::Library);
	int nCount = (int)dwContext1;
	if (nCount > pLibrary->GetSize())
		nCount = pLibrary->GetSize();

	// The top cards looked at (before the chosen one leaves the library)
	CCountedCardContainer looked;
	for (int i = pLibrary->GetSize() - 1; i >= pLibrary->GetSize() - nCount; --i)
		looked.AddCard(pLibrary->GetAt(i), CardPlacement::Top);

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || !it->dwContext)
			continue;

		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Library)
			continue;

		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		looked.RemoveCard(pCard);
		if (pCard->GetCardType().IsLegendary())
			GainLife(this, pSelectionPlayer, 3);
	}

	// The rest on the bottom of the library in a random order
	CCountedCardContainer rest;
	while (looked.GetSize() > 0)
	{
		int nIndex = GetGame()->IsThinking() ? 0 : (int)(pSelectionPlayer->GetRand() % looked.GetSize());
		CCard* pCard = looked.GetAt(nIndex);
		rest.AddCard(pCard, CardPlacement::Top);
		looked.RemoveCard(pCard);
	}
	if (rest.GetSize() > 0)
		pLibrary->ReorderCards(rest, CardPlacement::Bottom);
}

//____________________________________________________________________________
//
CGrandMasterofFlowersCard::CGrandMasterofFlowersCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Grand Master of Flowers"), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, PlaneswalkerType::Bahamut, 3)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CGrandMasterofFlowersCard::OnZoneChanged))
{
	// As long as Grand Master of Flowers has seven or more loyalty counters on him, he's a 7/7 Dragon God creature with flying
	// and indestructible. (the IsAlsoA token Bahamut (AFR) of ATokens, as the Gods of Theros: updated each time his loyalty
	// counters change, without the stack)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGrandMasterofFlowersCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// +1: Target creature without first strike, double strike, or vigilance can't attack or block until your next turn.
	AddTargetLoyaltyAbility(this, +1,
		new AndCardComparer(new AnyCreatureComparer,
			new AndCardComparer(new NegateCardComparer(new CreatureKeywordComparer(CreatureKeyword::FirstStrike, false)),
				new AndCardComparer(new NegateCardComparer(new CreatureKeywordComparer(CreatureKeyword::DoubleStrike, false)),
					new NegateCardComparer(new CreatureKeywordComparer(CreatureKeyword::Vigilance, false))))),
		FALSE, Characteristic::Negative, &CGrandMasterofFlowersCard::BeforeCantAttack);

	// +1: Search your library and/or graveyard for a card named Monk of the Open Hand, reveal it, and put it into your hand. If
	// you search your library this way, shuffle.
	AddLoyaltyAbility(this, +1, _T("+1: Search your library and/or graveyard for a card named Monk of the Open Hand. Activates"),
		&CGrandMasterofFlowersCard::BeforeSearch);
}

void CGrandMasterofFlowersCard::Update() const
{
	BOOL bCreature = GetZoneId() == ZoneId::Battlefield && GetLoyaltyCounter() && GetLoyaltyCounter()->GetCount() >= 7;
	CGrandMasterofFlowersCard* pThis = const_cast<CGrandMasterofFlowersCard*>(this);
	if (bCreature && !m_apAnimate.get() && !GetIsAlsoA())
	{
		m_apAnimate.reset(new CCardIsAlsoAModifier(_T("Bahamut (AFR)"), 64184, GetController()));
		m_apAnimate->ApplyTo(pThis);
	}
	else if (!bCreature && m_apAnimate.get())
	{
		if (GetIsAlsoA())
			m_apAnimate->RemoveFrom(pThis);
		m_apAnimate.reset();
	}
}

bool CGrandMasterofFlowersCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (pFromCard == this)
		Update();
	return false;
}

void CGrandMasterofFlowersCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	Update();
}

bool CGrandMasterofFlowersCard::BeforeCantAttack(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard)
		return false;

	CCreatureKeywordModifier* pModifier = new CCreatureKeywordModifier();
	pModifier->GetModifier().SetOneTurnOnly(FALSE);
	pModifier->GetModifier().SetToAdd(CreatureKeyword::CantAttack | CreatureKeyword::CantBlock);
	ApplyCreatureUntilYourNextTurn(pCard, pModifier, pAction->GetController());
	return false;
}

bool CGrandMasterofFlowersCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchNamedCardToHand(pAction->GetController(), _T("Monk of the Open Hand"));
	return true;
}

//____________________________________________________________________________
//
CLolthSpiderQueenCard::CLolthSpiderQueenCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Lolth, Spider Queen"), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, PlaneswalkerType::Lolth, 4)
{
	// Whenever a creature you control dies, put a loyalty counter on Lolth.
	AddAnotherCreatureDiesTrigger<CLolthSpiderQueenCard>(this, NULL, &CLolthSpiderQueenCard::BeforeLoyalty);

	// 0: You draw a card and you lose 1 life.
	AddLoyaltyAbility(this, 0, _T("0: You draw a card and you lose 1 life. Activates"), &CLolthSpiderQueenCard::BeforeDraw);

	// -3: Create two 2/1 black Spider creature tokens with reach and menace.
	AddLoyaltyAbility(this, -3, _T("-3: Create two 2/1 black Spider creature tokens with reach and menace. Activates"),
		&CLolthSpiderQueenCard::BeforeSpiders);

	// -8: You get an emblem with "Whenever an opponent is dealt combat damage by one or more creatures you control, if that
	// player lost less than 8 life this turn, they lose life equal to the difference."
	AddEmblemLoyaltyAbility(this, -8, _T("Lolth, Spider Queen Emblem"), 61177,
		_T("-8: You get an emblem with \"Whenever an opponent is dealt combat damage by one or more creatures you control, if that player lost less than 8 life this turn, they lose life equal to the difference.\" Activates"));
}

bool CLolthSpiderQueenCard::BeforeLoyalty(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(LOYALTY_COUNTER, +1).ApplyTo(this);
	return true;
}

bool CLolthSpiderQueenCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	LoseLife(this, pController, 1);
	return true;
}

bool CLolthSpiderQueenCard::BeforeSpiders(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Spider (F)"), 55205, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMordenkainenCard::CMordenkainenCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Mordenkainen"), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, PlaneswalkerType::Mordenkainen, 5)
{
	// +2: Draw two cards, then put a card from your hand on the bottom of your library.
	AddLoyaltyAbility(this, +2, _T("+2: Draw two cards, then put a card from your hand on the bottom of your library. Activates"),
		&CMordenkainenCard::BeforeDraw);

	// -2: Create a blue Dog Illusion creature token with "This token's power and toughness are each equal to twice the number
	// of cards in your hand."
	AddLoyaltyAbility(this, -2, _T("-2: Create a blue Dog Illusion creature token. Activates"), &CMordenkainenCard::BeforeDog);

	// -10: Exchange your hand and library, then shuffle. You get an emblem with "You have no maximum hand size."
	AddLoyaltyAbility(this, -10, _T("-10: Exchange your hand and library, then shuffle. You get an emblem with \"You have no maximum hand size.\" Activates"),
		&CMordenkainenCard::BeforeExchange);
}

bool CMordenkainenCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	if (pController->GetZoneById(ZoneId::Hand)->GetSize() <= 0)
		return true;

	// (as Riverwise Augur, on the bottom)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Hand, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(1), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::PrimaryPlayer,
		CCardFilter::GetFilter(_T("cards")),
		ZoneId::Library,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Bottom,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);
	return true;
}

bool CMordenkainenCard::BeforeDog(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Dog Illusion (A)"), 55204, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CMordenkainenCard::BeforeExchange(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);

	CCountedCardContainer hand, library;
	for (int i = 0; i < pHand->GetSize(); ++i)
		hand.AddCard(pHand->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < pLibrary->GetSize(); ++i)
		library.AddCard(pLibrary->GetAt(i), CardPlacement::Top);

	for (int i = 0; i < library.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(library.GetAt(i));
	for (int i = 0; i < hand.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Hand, ZoneId::Library, TRUE, MoveType::Others, pController).ApplyTo(hand.GetAt(i));
	pLibrary->Shuffle();

	CTokenCreationModifier(GetGame(), _T("Mordenkainen Emblem"), 61178, 1, FALSE, ZoneId::_Effects).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CZarielArchdukeofAvernusCard::CZarielArchdukeofAvernusCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Zariel, Archduke of Avernus"), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, PlaneswalkerType::Zariel, 4)
{
	// +1: Creatures you control get +1/+0 and gain haste until end of turn.
	AddLoyaltyAbility(this, +1, _T("+1: Creatures you control get +1/+0 and gain haste until end of turn. Activates"),
		&CZarielArchdukeofAvernusCard::BeforePump);

	// 0: Create a 1/1 red Devil creature token with "When this token dies, it deals 1 damage to any target."
	AddLoyaltyAbility(this, 0, _T("0: Create a 1/1 red Devil creature token. Activates"), &CZarielArchdukeofAvernusCard::BeforeDevil);

	// -6: You get an emblem with "At the end of the first combat phase on your turn, untap target creature you control. After
	// this phase, there is an additional combat phase."
	// Partial: the additional combat phase comes after the main phase.
	AddEmblemLoyaltyAbility(this, -6, _T("Zariel, Archduke of Avernus Emblem"), 61179,
		_T("-6: You get an emblem with \"At the end of the first combat phase on your turn, untap target creature you control. After this phase, there is an additional combat phase.\" Activates"));
}

bool CZarielArchdukeofAvernusCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 0, CreatureKeyword::Haste);
	return true;
}

bool CZarielArchdukeofAvernusCard::BeforeDevil(CAbilityAction* pAction)
{
	// Devil (A) of Tokens2 (Shadows over Innistrad): its damage can't target planeswalkers
	CTokenCreationModifier(GetGame(), _T("Devil (A)"), 55079, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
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
CBarbarianClassCard::CBarbarianClassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Barbarian Class"), CardType::GlobalEnchantment, nID,
		RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Class(this)
{
	// If you would roll one or more dice, instead roll that many dice plus one and ignore the lowest roll.
	// (in the core: CDiceSupport::RollDie checks Barbarian Class by name)

	// {1}{R}: Level 2
	m_Class.AddLevelAbility(2, _T("1") RED_MANA_TEXT);

	// Whenever you roll one or more dice, target creature you control gets +2/+0 and gains menace until end of turn.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetTriggerIndex(DIE_ROLL_TRIGGER_ID);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBarbarianClassCard::SetRollContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBarbarianClassCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{R}: Level 3
	m_Class.AddLevelAbility(3, _T("2") RED_MANA_TEXT);

	// Creatures you control have haste.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+0), Life(+0), CreatureKeyword::Haste));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
		m_Class.AddLevelStatic(3, cpAbility.GetPointer());
	}
}

bool CBarbarianClassCard::SetRollContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	return m_Class.HasLevel(2) == TRUE;
}

bool CBarbarianClassCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard)
		PumpCreature(pCard, 2, 0, CreatureKeyword::CantBeBlockedBy1);
	return false;
}

//____________________________________________________________________________
//
CBardClassCard::CBardClassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bard Class"), CardType::GlobalEnchantment, nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Class(this)
{
	// Legendary creatures you control enter with an additional +1/+1 counter on them. (the counter is put in the context
	// function, without the stack, as Mysterious Pathlighter)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Legendary, false)));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBardClassCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {R}{G}: Level 2
	m_Class.AddLevelAbility(2, RED_MANA_TEXT GREEN_MANA_TEXT);

	// Legendary spells you cast cost {R}{G} less to cast. This effect reduces only the amount of colored mana you pay.
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this,
				new CardTypeComparer(CardType::Legendary, false),
				RED_MANA_TEXT GREEN_MANA_TEXT));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
		m_Class.AddLevelStatic(2, cpAbility.GetPointer());
	}

	// {3}{R}{G}: Level 3 - Whenever you cast a legendary spell, exile the top two cards of your library. You may play them
	// this turn.
	// Not implemented: cards can't be played from exile (level 3 isn't available).
}

bool CBardClassCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard && pCard != this)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CCharmedSleepCard::CCharmedSleepCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Charmed Sleep"), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT,
		Power(+0), Life(+0))
	, m_cpEventListener(VAR_NAME(m_cpListener), ResolutionCompletedEventSource::Listener::EventCallback(this,
		&CCharmedSleepCard::OnResolutionCompleted))
{
	// When this Aura enters, tap enchanted creature. Enchanted creature doesn't untap during its controller's untap step.
	// (as Claustrophobia: tapped when the Aura resolves)
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	m_pChgPwrTghAttrEnchant->GetResolutionCompletedEventSource()->AddListener(m_cpEventListener.GetPointer());
}

void CCharmedSleepCard::OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult)
{
	CCard* pTarget = pAbilityAction->GetAssociatedCard();
	if (bResult && pTarget)
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
}

//____________________________________________________________________________
//
bool CClericClassCard::s_bGaining = false;

CClericClassCard::CClericClassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Cleric Class"), CardType::GlobalEnchantment, nID,
		WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Class(this)
{
	// If you would gain life, you gain that much life plus 1 instead.
	// Partial: there are no replacement effects on life; whenever you gain life, you gain 1 more life (without the stack, as
	// Angel of Vitality).
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CClericClassCard::SetLifeContext));
		cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CClericClassCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{W}: Level 2
	m_Class.AddLevelAbility(2, _T("3") WHITE_MANA_TEXT);

	// Whenever you gain life, put a +1/+1 counter on target creature you control.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CClericClassCard::SetCounterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CClericClassCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// {4}{W}: Level 3
	m_Class.AddLevelAbility(3, _T("4") WHITE_MANA_TEXT);

	// When this Class becomes level 3, return target creature card from your graveyard to the battlefield. You gain life equal
	// to that creature's toughness.
	CTargeting* pTargeting = m_Class.AddBecomesLevelTargetTrigger(3,
		CAbility::ResolutionStartedCallback(this, &CClericClassCard::BeforeReturn), Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CClericClassCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return !s_bGaining && nToLife > nFromLife;
}

bool CClericClassCard::BeforeGainLife(CTriggeredAbility<>::TriggeredActionType* pAction)
{
	s_bGaining = true;
	GainLife(this, pAction->GetController(), 1);
	s_bGaining = false;
	return true;
}

bool CClericClassCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	// The extra life of level 1 is part of the same life gain
	return !s_bGaining && nToLife > nFromLife && m_Class.HasLevel(2);
}

bool CClericClassCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

bool CClericClassCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CPlayer* pController = pAction->GetController();
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		int nToughness = GET_INTEGER(pCreature->GetToughness());
		if (nToughness > 0)
			GainLife(this, pController, nToughness);
	}
	return false;
}

//____________________________________________________________________________
//
CDruidClassCard::CDruidClassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Druid Class"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Class(this)
{
	// Landfall - Whenever a land you control enters, you gain 1 life.
	AddLandfallTrigger(this, &CDruidClassCard::BeforeGainLife);

	// {2}{G}: Level 2
	m_Class.AddLevelAbility(2, _T("2") GREEN_MANA_TEXT);

	// You may play an additional land on each of your turns.
	{
		counted_ptr<CPlayExtraLandEnchantment> cpAbility(
			::CreateObject<CPlayExtraLandEnchantment>(this, +1));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
		m_Class.AddLevelStatic(2, cpAbility.GetPointer());
	}

	// {4}{G}: Level 3
	m_Class.AddLevelAbility(3, _T("4") GREEN_MANA_TEXT);

	// When this Class becomes level 3, target land you control becomes a creature with haste and "This creature's power and
	// toughness are each equal to the number of lands you control." It's still a land. (the IsAlsoA token Animated Land (AFR))
	CTargeting* pTargeting = m_Class.AddBecomesLevelTargetTrigger(3,
		CAbility::ResolutionStartedCallback(this, &CDruidClassCard::BeforeAnimate), Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CDruidClassCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

bool CDruidClassCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pLand = pAction->GetAssociatedCard();
	if (pLand && pLand->GetZoneId() == ZoneId::Battlefield && !pLand->GetIsAlsoA())
		CCardIsAlsoAModifier(_T("Animated Land (AFR)"), 64185, pAction->GetController()).ApplyTo(pLand);
	return false;
}

//____________________________________________________________________________
//
CFighterClassCard::CFighterClassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Fighter Class"), CardType::GlobalEnchantment, nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_EquipmentFilter(_T("an Equipment card"), _T("Equipment cards"), new CardTypeComparer(CardType::Equipment, false))
{
	// When this Class enters, search your library for an Equipment card, reveal it, put it into your hand, then shuffle.
	AddEnterTrigger(this, &CFighterClassCard::BeforeSearch);

	// {1}{R}{W}: Level 2 - Equip abilities you activate cost {2} less to activate.
	// {3}{R}{W}: Level 3 - Whenever a creature you control attacks, up to one target creature blocks it this combat if able.
	// Not implemented: the engine can't reduce the cost of equip abilities nor force a creature to block (levels 2 and 3 aren't
	// available).
}

bool CFighterClassCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_EquipmentFilter);
	return true;
}

//____________________________________________________________________________
//
CFindthePathCard::CFindthePathCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Find the Path"), CardType::EnchantLand, nID)
{
	// When this Aura enters, venture into the dungeon.
	AddEnterTrigger(this, &CFindthePathCard::BeforeVenture);

	// Enchant land. Enchanted land has "{T}: Add {G}{G}." (as Abundant Growth)
	counted_ptr<CCardKeywordEnchant> cpSpell(
		::CreateObject<CCardKeywordEnchant>(this,
			_T("2") GREEN_MANA_TEXT,
			new CardTypeComparer(CardType::_Land, false),
			CardKeyword::Null));
	cpSpell->GetCardKeywordMod().LinkCardModifier(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CFindthePathCard::CreateManaAbility)));
	AddSpell(cpSpell.GetPointer());
}

counted_ptr<CAbility> CFindthePathCard::CreateManaAbility(CCard* pCard)
{
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(pCard, _T(""), AbilityType::Activated, GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->GetCost().AddTapThisCardCost(pCard);
	return cpAbility.GetPointer();
}

bool CFindthePathCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFlyCard::CFlyCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Fly"), nID,
		BLUE_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::Flying)
{
	// Enchanted creature has "Whenever this creature deals combat damage to a player, venture into the dungeon." (the trigger
	// belongs to this Aura, as Curious Obsession; the creature's controller ventures)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EnchantedByComparer(this));
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFlyCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFlyCard::BeforeVenture));
	AddAbility(cpAbility.GetPointer());
}

bool CFlyCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (!pFromCard || !pFromCard->GetController())
		return false;
	triggerContext.nValue1 = (DWORD)pFromCard->GetController();
	return true;
}

bool CFlyCard::BeforeVenture(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	CDungeonSupport::Venture(pPlayer ? pPlayer : pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMonkClassCard::CMonkClassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Monk Class"), CardType::GlobalEnchantment, nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Class(this)
	, m_pReduction(NULL)
{
	// The second spell you cast each turn costs {1} less to cast. (the reduction is active only while you've cast exactly one
	// spell this turn: updated without the stack when you cast a spell, at the beginning of each turn and when it enters)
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
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMonkClassCard::SetCastContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UntapStep));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMonkClassCard::SetNodeContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMonkClassCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {W}{U}: Level 2
	m_Class.AddLevelAbility(2, WHITE_MANA_TEXT BLUE_MANA_TEXT);

	// When this Class becomes level 2, return up to one target nonland permanent to its owner's hand.
	CTargeting* pTargeting = m_Class.AddBecomesLevelTargetTrigger(2,
		CAbility::ResolutionStartedCallback(this, &CMonkClassCard::BeforeBounce), Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetSubjectCount(0, 1);

	// {1}{W}{U}: Level 3 - At the beginning of your upkeep, exile the top card of your library. For as long as it remains
	// exiled, it has "You may cast this card from exile as long as you've cast another spell this turn."
	// Not implemented: cards can't be cast from exile (level 3 isn't available).
}

void CMonkClassCard::UpdateReduction() const
{
	if (!m_pReduction || GetZoneId() != ZoneId::Battlefield || !GetController())
		return;

	if (GetController()->GetTurnCastedSpellCount() == 1)
		m_pReduction->StartEnchantment();
	else
		m_pReduction->EndEnchantment();
}

bool CMonkClassCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	UpdateReduction();
	return false;
}

bool CMonkClassCard::SetNodeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	UpdateReduction();
	return false;
}

bool CMonkClassCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	UpdateReduction();
	return false;
}

bool CMonkClassCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CPaladinClassCard::CPaladinClassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Paladin Class"), CardType::GlobalEnchantment, nID,
		WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Class(this)
	, m_DuringYourTurn(this)
{
	// Spells your opponents cast during your turn cost {1} more to cast. (as Thalia; started and ended with CDuringYourTurnSupport)
	{
		counted_ptr<CConsExtraManaEnchantment> cpAbility(
			::CreateObject<CConsExtraManaEnchantment>(this, new TrueCardComparer, _T("1")));
		cpAbility->SetAffectOpponentCardsOnly();
		AddAbility(cpAbility.GetPointer());
		m_DuringYourTurn.Add(cpAbility.GetPointer());
	}
	m_DuringYourTurn.AddTurnTriggers();

	// {2}{W}: Level 2
	m_Class.AddLevelAbility(2, _T("2") WHITE_MANA_TEXT);

	// Creatures you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+1), Life(+1), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
		m_Class.AddLevelStatic(2, cpAbility.GetPointer());
	}

	// {4}{W}: Level 3
	m_Class.AddLevelAbility(3, _T("4") WHITE_MANA_TEXT);

	// Whenever you attack, until end of turn, target attacking creature gets +1/+1 for each other attacking creature and gains
	// double strike. (once the attackers are declared, as Sparring Regimen)
	AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CPaladinClassCard::SetAttackContext,
		&CPaladinClassCard::BeforePump, Characteristic::Positive)->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
}

bool CPaladinClassCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (!m_Class.HasLevel(3))
		return false;

	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->IsAttacking())
			return true;
	}
	return false;
}

bool CPaladinClassCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	int nOthers = 0;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature != pCard && pCreature->GetCardType().IsCreature() && pCreature->IsAttacking())
			++nOthers;
	}
	PumpCreature(pCard, nOthers, nOthers, CreatureKeyword::DoubleStrike);
	return false;
}

//____________________________________________________________________________
//
CPrecipitousDropCard::CPrecipitousDropCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Precipitous Drop"), nID,
		_T("2") BLACK_MANA_TEXT,
		Power(-2), Life(-2))
{
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// When this Aura enters, venture into the dungeon.
	AddEnterTrigger(this, &CPrecipitousDropCard::BeforeVenture);

	// It gets -5/-5 instead as long as you've completed a dungeon. (-3/-3 more, as Sea Legs)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new EnchantedByComparer(this), new SourceCompletedDungeonComparer(this)),
			Power(-3), Life(-3), CreatureKeyword::Null));
	AddAbility(cpAbility.GetPointer());
}

bool CPrecipitousDropCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRangerClassCard::CRangerClassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ranger Class"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Class(this)
{
	// When this Class enters, create a 2/2 green Wolf creature token.
	AddEnterTrigger(this, &CRangerClassCard::BeforeWolf);

	// {1}{G}: Level 2
	m_Class.AddLevelAbility(2, _T("1") GREEN_MANA_TEXT);

	// Whenever you attack, put a +1/+1 counter on target attacking creature. (once the attackers are declared)
	AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CRangerClassCard::SetAttackContext,
		&CRangerClassCard::BeforeCounter, Characteristic::Positive)->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);

	// {3}{G}: Level 3 - You may look at the top card of your library any time. You may cast creature spells from the top of
	// your library.
	// Not implemented: spells can't be cast from the library (level 3 isn't available).
}

bool CRangerClassCard::BeforeWolf(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Wolf (L)"), 55082, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CRangerClassCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (!m_Class.HasLevel(2))
		return false;

	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->IsAttacking())
			return true;
	}
	return false;
}

bool CRangerClassCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CRayofFrostCard::CRayofFrostCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Ray of Frost"), nID,
		_T("1") BLUE_MANA_TEXT,
		Power(+0), Life(+0))
	, m_cpEventListener(VAR_NAME(m_cpListener), ResolutionCompletedEventSource::Listener::EventCallback(this,
		&CRayofFrostCard::OnResolutionCompleted))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this Aura enters, if enchanted creature is red, tap it. Enchanted creature doesn't untap during its controller's
	// untap step. (as Claustrophobia)
	// Partial: as long as enchanted creature is red, it doesn't lose its abilities.
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	m_pChgPwrTghAttrEnchant->GetResolutionCompletedEventSource()->AddListener(m_cpEventListener.GetPointer());
}

void CRayofFrostCard::OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult)
{
	CCard* pTarget = pAbilityAction->GetAssociatedCard();
	if (bResult && pTarget && (pTarget->GetCardType() & CardType::Red).Any())
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
}

//____________________________________________________________________________
//
CRogueClassCard::CRogueClassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Rogue Class"), CardType::GlobalEnchantment, nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Class(this)
{
	// Whenever a creature you control deals combat damage to a player, exile the top card of that player's library face down.
	// You may look at it for as long as it remains exiled.
	// Partial: the card is exiled face up.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRogueClassCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRogueClassCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{U}{B}: Level 2
	m_Class.AddLevelAbility(2, _T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT);

	// Creatures you control have menace.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+0), Life(+0), CreatureKeyword::CantBeBlockedBy1));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
		m_Class.AddLevelStatic(2, cpAbility.GetPointer());
	}

	// {2}{U}{B}: Level 3 - You may play cards exiled with this Class, and you may spend mana as though it were mana of any color
	// to cast those spells.
	// Not implemented: cards can't be played from exile (level 3 isn't available).
}

bool CRogueClassCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (!pFromCard || !pToPlayer || !pFromCard->GetCardType().IsCreature())
		return false;
	triggerContext.nValue1 = (DWORD)pToPlayer;
	return true;
}

bool CRogueClassCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (!pPlayer)
		return true;

	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() > 0)
		CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController())
			.ApplyTo(pLibrary->GetAt(pLibrary->GetSize() - 1));
	return true;
}

//____________________________________________________________________________
//
CSkeletalSwarmingCard::CSkeletalSwarmingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Skeletal Swarming"), CardType::GlobalEnchantment, nID,
		_T("3") BLACK_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CSkeletalSwarmingCard::OnZoneChanged))
{
	// Each Skeleton you control has trample, attacks each combat if able,
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Skeleton), false),
				Power(+0), Life(+0), CreatureKeyword::Trample | CreatureKeyword::MustAttackEachCombat));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// and gets +X/+0, where X is the number of other Skeletons you control. (a permanent +X/+0 on each Skeleton, updated without
	// the stack each time a card enters or leaves the battlefield, as Archpriest of Iona)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSkeletalSwarmingCard::SetMovedContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::_AllZones));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSkeletalSwarmingCard::SetMovedContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, create a tapped 1/1 black Skeleton creature token. If a creature died this turn,
	// create two of those tokens instead.
	AddStepTrigger<CSkeletalSwarmingCard>(this, NodeId::EndStep, false, NULL, &CSkeletalSwarmingCard::BeforeSkeletons);
}

void CSkeletalSwarmingCard::UpdateBonus() const
{
	if (GetZoneId() != ZoneId::Battlefield || !GetController())
		return;

	CreatureTypeComparer skeleton(CREATURE_TYPE(Skeleton), false);
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	std::vector<CCard*> skeletons;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsCreature() && skeleton(pCard))
			skeletons.push_back(pCard);
	}

	// The Skeletons that left the battlefield lost their bonus
	for (std::map<CCard*, int>::iterator it = m_Bonus.begin(); it != m_Bonus.end(); )
	{
		if (std::find(skeletons.begin(), skeletons.end(), it->first) == skeletons.end())
			m_Bonus.erase(it++);
		else
			++it;
	}

	int nBonus = (int)skeletons.size() - 1;
	for (size_t i = 0; i < skeletons.size(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(skeletons[i]);
		if (!pCreature)
			continue;
		int nOld = m_Bonus.count(skeletons[i]) ? m_Bonus[skeletons[i]] : 0;
		if (nBonus != nOld)
			CPowerModifier(Power(nBonus - nOld), FALSE).ApplyTo(pCreature);
		m_Bonus[skeletons[i]] = nBonus;
	}
}

void CSkeletalSwarmingCard::RemoveBonus() const
{
	for (std::map<CCard*, int>::iterator it = m_Bonus.begin(); it != m_Bonus.end(); ++it)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(it->first);
		if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield && it->second != 0)
			CPowerModifier(Power(-it->second), FALSE).ApplyTo(pCreature);
	}
	m_Bonus.clear();
}

bool CSkeletalSwarmingCard::SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	UpdateBonus();
	return false;
}

void CSkeletalSwarmingCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;

	if (pFromZone->GetZoneId() == ZoneId::Battlefield && pToZone->GetZoneId() != ZoneId::Battlefield)
		RemoveBonus();
	else if (pToZone->GetZoneId() == ZoneId::Battlefield)
		UpdateBonus();
}

bool CSkeletalSwarmingCard::BeforeSkeletons(CAbilityAction* pAction)
{
	int nCount = GetGame()->GetCertainTypeDiedCount(CardType::Creature) > 0 ? 2 : 1;
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Skeleton (C)"), 55202, nCount, FALSE, ZoneId::Battlefield, &tokens)
		.ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CSorcererClassCard::CSorcererClassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sorcerer Class"), CardType::GlobalEnchantment, nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Class(this)
	, m_nTurn(-1)
	, m_nSpells(0)
{
	// When this Class enters, draw two cards, then discard two cards.
	AddEnterTrigger(this, &CSorcererClassCard::BeforeLoot);

	// {U}{R}: Level 2
	m_Class.AddLevelAbility(2, BLUE_MANA_TEXT RED_MANA_TEXT);

	// Creatures you control have "{T}: Add {U} or {R}. Spend this mana only to cast an instant or sorcery spell or to gain a Class
	// level." (as Puresteel Paladin)
	// Partial: the mana can be spent on anything (there is no restricted mana).
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CSorcererClassCard::CreateBlueAbility)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CSorcererClassCard::CreateRedAbility)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
		m_Class.AddLevelStatic(2, cpAbility.GetPointer());
	}

	// {3}{U}{R}: Level 3
	m_Class.AddLevelAbility(3, _T("3") BLUE_MANA_TEXT RED_MANA_TEXT);

	// Whenever you cast an instant or sorcery spell, that spell deals damage to each opponent equal to the number of instant and
	// sorcery spells you've cast this turn.
	// Partial: the damage is dealt by this Class, and only the spells cast while it's on the battlefield are counted.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSorcererClassCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSorcererClassCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSorcererClassCard::BeforeLoot(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	DiscardCards(GetGame(), pController, 2);
	return true;
}

counted_ptr<CAbility> CSorcererClassCard::CreateBlueAbility(CCard* pCard)
{
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(pCard, _T(""), AbilityType::Activated, BLUE_MANA_TEXT));
	cpAbility->AddTapCost();
	return cpAbility.GetPointer();
}

counted_ptr<CAbility> CSorcererClassCard::CreateRedAbility(CCard* pCard)
{
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(pCard, _T(""), AbilityType::Activated, RED_MANA_TEXT));
	cpAbility->AddTapCost();
	return cpAbility.GetPointer();
}

bool CSorcererClassCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	// The instant and sorcery spells cast this turn are counted at every level
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn != m_nTurn)
	{
		m_nTurn = nTurn;
		m_nSpells = 0;
	}
	++m_nSpells;

	triggerContext.nValue1 = (DWORD)m_nSpells;
	return m_Class.HasLevel(3) == TRUE;
}

bool CSorcererClassCard::BeforeDamage(CAbilityAction* pAction)
{
	int nDamage = GetTriggerValue1(pAction);
	CPlayer* pController = pAction->GetController();
	for (int i = 0; i < GetGame()->GetPlayerCount(); ++i)
		if (GetGame()->GetPlayer(i) != pController)
			DealDamageToPlayer(this, GetGame()->GetPlayer(i), nDamage);
	return true;
}

//____________________________________________________________________________
//
CTeleportationCircleCard::CTeleportationCircleCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Teleportation Circle"), CardType::GlobalEnchantment, nID,
		_T("3") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of your end step, exile up to one target artifact or creature you control, then return that card to the
	// battlefield under its owner's control.
	CTargeting* pTargeting = AddStepTargetTrigger<CTeleportationCircleCard>(this, NodeId::EndStep, NULL,
		&CTeleportationCircleCard::BeforeFlicker, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CTeleportationCircleCard::BeforeFlicker(CAbilityAction* pAction)
{
	// (as Flicker in Aether Revolt)
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pOwner = pCard->GetOwner();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Exile)
		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pOwner).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CWarlockClassCard::CWarlockClassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Warlock Class"), CardType::GlobalEnchantment, nID,
		BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Class(this)
{
	// At the beginning of your end step, if a creature died this turn, each opponent loses 1 life.
	AddStepTrigger(this, NodeId::EndStep, false, &CWarlockClassCard::SetDiedContext, &CWarlockClassCard::BeforeDrain);

	// {1}{B}: Level 2
	m_Class.AddLevelAbility(2, _T("1") BLACK_MANA_TEXT);

	// When this Class becomes level 2, look at the top three cards of your library. Put one of them into your hand and the rest
	// into your graveyard.
	m_Class.AddBecomesLevelTrigger(2, CAbility::ResolutionStartedCallback(this, &CWarlockClassCard::BeforeLook));

	// {6}{B}: Level 3
	m_Class.AddLevelAbility(3, _T("6") BLACK_MANA_TEXT);

	// At the beginning of your end step, each opponent loses life equal to the life they lost this turn.
	AddStepTrigger(this, NodeId::EndStep, false, &CWarlockClassCard::SetLevel3Context, &CWarlockClassCard::BeforeLoseLife);
}

bool CWarlockClassCard::SetDiedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetCertainTypeDiedCount(CardType::Creature) > 0;
}

bool CWarlockClassCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int i = 0; i < GetGame()->GetPlayerCount(); ++i)
		if (GetGame()->GetPlayer(i) != pController)
			LoseLife(this, GetGame()->GetPlayer(i), 1);
	return true;
}

bool CWarlockClassCard::BeforeLook(CAbilityAction* pAction)
{
	// (as Professor Onyx)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 3, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(1), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("cards")),
		ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

bool CWarlockClassCard::SetLevel3Context(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_Class.HasLevel(3) == TRUE;
}

bool CWarlockClassCard::BeforeLoseLife(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int i = 0; i < GetGame()->GetPlayerCount(); ++i)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(i);
		if (pOpponent != pController)
			LoseLife(this, pOpponent, GET_INTEGER(pOpponent->GetLifeLossTakenThisTurn()));
	}
	return true;
}

//____________________________________________________________________________
//
CWizardClassCard::CWizardClassCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Wizard Class"), CardType::GlobalEnchantment, nID,
		BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Class(this)
{
	// You have no maximum hand size.
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::NoMaximumHandSize));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{U}: Level 2
	m_Class.AddLevelAbility(2, _T("2") BLUE_MANA_TEXT);

	// When this Class becomes level 2, draw two cards.
	m_Class.AddBecomesLevelTrigger(2, CAbility::ResolutionStartedCallback(this, &CWizardClassCard::BeforeDraw));

	// {4}{U}: Level 3
	m_Class.AddLevelAbility(3, _T("4") BLUE_MANA_TEXT);

	// Whenever you draw a card, put a +1/+1 counter on target creature you control.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWizardClassCard::SetDrawContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWizardClassCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CWizardClassCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

bool CWizardClassCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	return m_Class.HasLevel(3) == TRUE;
}

bool CWizardClassCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CAfrSimpleEquipmentCard::CAfrSimpleEquipmentCard(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strEquipCost,
	int nPower, int nToughness, CreatureKeyword keywords)
	: CInPlaySpellCard(pGame, strCardName, CardType::Artifact | CardType::Equipment, nID, strCost, AbilityType::Artifact)
{
	AddSimpleEquip(this, strEquipCost, nPower, nToughness, keywords);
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

//____________________________________________________________________________
//
CMaceCard::CMaceCard(CGame* pGame, UINT nID)
	: CAfrSimpleEquipmentCard(pGame, _T("+2 Mace"), nID, _T("1") WHITE_MANA_TEXT, _T("3"), 2, 2, CreatureKeyword::Null)
{
	// Equipped creature gets +2/+2. Equip {3}
}

//____________________________________________________________________________
//
CBagofHoldingCard::CBagofHoldingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bag of Holding"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
{
	// Whenever you discard a card, exile that card from your graveyard.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBagofHoldingCard::SetDiscardContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBagofHoldingCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
	// {2}, {T}: Draw a card, then discard a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("{2}, {T}: Draw a card, then discard a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBagofHoldingCard::BeforeLoot));
		AddAbility(cpAbility.GetPointer());
	}
	// {4}, {T}, Sacrifice this artifact: Return all cards exiled with this artifact to their owner's hand.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("{4}, {T}, Sacrifice this artifact: Return all cards exiled with this artifact to their owner's hand. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBagofHoldingCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBagofHoldingCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	if (!pCard)
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CBagofHoldingCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			m_Exiled.AddCard(pCard, CardPlacement::Top);
	}
	return true;
}

bool CBagofHoldingCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

bool CBagofHoldingCard::BeforeReturn(CAbilityAction* pAction)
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
CBootsofSpeedCard::CBootsofSpeedCard(CGame* pGame, UINT nID)
	: CAfrSimpleEquipmentCard(pGame, _T("Boots of Speed"), nID, RED_MANA_TEXT, _T("1"), 1, 0, CreatureKeyword::Haste)
{
	// Equipped creature gets +1/+0 and has haste. Equip {1}
}

//____________________________________________________________________________
//
CDancingSwordCard::CDancingSwordCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dancing Sword"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Ward(this)
{
	// Equipped creature gets +2/+1. Equip {1} (not while it's a creature)
	CEquipAbility* pEquip = AddSimpleEquip(this, _T("1"), 2, 1, CreatureKeyword::Null);
	AddPlayableIf(this, pEquip, &CDancingSwordCard::CanEquip);

	// When equipped creature dies, you may have this Equipment become a 2/1 Construct artifact creature with flying and ward {1}.
	// If you do, it isn't an Equipment. (the equipped creature gets the trigger, as Skullclamp; the creature is the IsAlsoA token
	// Construct (AFR) and the ward is on this card, only while it's a creature)
	pEquip->AddCardModifier(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CDancingSwordCard::CreateDiesAbility)));
	m_Ward.SetManaCost(_T("1"));
	m_Ward.SetCreatureOnly(TRUE);
}

counted_ptr<CAbility> CDancingSwordCard::CreateDiesAbility(CCard* pCard)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDancingSwordCard::BeforeAnimate));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CDancingSwordCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || GetIsAlsoA())
		return true;

	UnequipAll(this);
	CCardIsAlsoAModifier(_T("Construct (AFR)"), 64186, GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CDelversTorchCard::CDelversTorchCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Delver's Torch"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +1/+1. Equip {3}
	AddSimpleEquip(this, _T("3"), 1, 1, CreatureKeyword::Null);

	// Whenever equipped creature attacks, venture into the dungeon. (as Sigiled Sword of Valeron)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDelversTorchCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDelversTorchCard::BeforeVenture));
	AddAbility(cpAbility.GetPointer());
}

bool CDelversTorchCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	return pCreature && EquippedByComparer(this)(pCreature);
}

bool CDelversTorchCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDuelingRapierCard::CDuelingRapierCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dueling Rapier"), CardType::Artifact | CardType::Equipment, nID,
		RED_MANA_TEXT, AbilityType::Artifact)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this Equipment enters, attach it to target creature you control.
	AddEnterTargetTrigger(this, &CDuelingRapierCard::BeforeAttach, false, Characteristic::Positive)->SetIncludeControllerCardsOnly();

	// Equipped creature gets +2/+0. Equip {4}
	AddSimpleEquip(this, _T("4"), 2, 0, CreatureKeyword::Null);
}

bool CDuelingRapierCard::BeforeAttach(CAbilityAction* pAction)
{
	AttachEquipment(this, pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CDungeonMapCard::CDungeonMapCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dungeon Map"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {3}, {T}: Venture into the dungeon. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("{3}, {T}: Venture into the dungeon. Activates"));
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDungeonMapCard::BeforeVenture));
	AddAbility(cpAbility.GetPointer());
}

bool CDungeonMapCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CEyeofVecnaCard::CEyeofVecnaCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Eye of Vecna"), CardType::Artifact | CardType::Legendary, nID,
		_T("2"), AbilityType::Artifact)
{
	// When Eye of Vecna enters, you draw a card and you lose 2 life.
	AddEnterTrigger(this, &CEyeofVecnaCard::BeforeDraw);

	// At the beginning of your upkeep, you may pay {2}. If you do, you draw a card and you lose 2 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("2"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEyeofVecnaCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CEyeofVecnaCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	LoseLife(this, pController, 2);
	return true;
}

//____________________________________________________________________________
//
CFiftyFeetofRopeCard::CFiftyFeetofRopeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Fifty Feet of Rope"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
{
	// Climb Over - {T}: Target Wall can't block this turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
				new CreatureTypeComparer(CREATURE_TYPE(Wall), false), FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFiftyFeetofRopeCard::BeforeCantBlock));
		AddAbility(cpAbility.GetPointer());
	}
	// Tie Up - {3}, {T}: Target creature doesn't untap during its controller's next untap step.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3"), new AnyCreatureComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFiftyFeetofRopeCard::BeforeTieUp));
		AddAbility(cpAbility.GetPointer());
	}
	// Rappel Down - {4}, {T}: Venture into the dungeon. Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Rappel Down - {4}, {T}: Venture into the dungeon. Activates"));
		SetSorcerySpeed(cpAbility.GetPointer());
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFiftyFeetofRopeCard::BeforeVenture));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CFiftyFeetofRopeCard::BeforeCantBlock(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PumpCreature(targets.GetAt(i), 0, 0, CreatureKeyword::CantBlock);
	return true;
}

bool CFiftyFeetofRopeCard::BeforeTieUp(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		SkipNextUntapStep(targets.GetAt(i));
	return true;
}

bool CFiftyFeetofRopeCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGoblinMorningstarCard::CGoblinMorningstarCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Goblin Morningstar"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +1/+0 and has trample. Equip {1}{R}
	AddSimpleEquip(this, _T("1") RED_MANA_TEXT, 1, 0, CreatureKeyword::Trample);

	// When this Equipment enters, roll a d20.
	// 1-9 | Create a 1/1 red Goblin creature token.
	// 10-20 | Create a 1/1 red Goblin creature token, then attach this Equipment to it.
	AddEnterTrigger(this, &CGoblinMorningstarCard::BeforeRoll);
}

bool CGoblinMorningstarCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	if (nRoll >= 10)
		CreateTokenAndAttach(this, pController, _T("Goblin (C)"), 2702);
	else
		CTokenCreationModifier(GetGame(), _T("Goblin (C)"), 2702, 1).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CGreataxeCard::CGreataxeCard(CGame* pGame, UINT nID)
	: CAfrSimpleEquipmentCard(pGame, _T("Greataxe"), nID, _T("1"), _T("5"), 4, 0, CreatureKeyword::Null)
{
	// Equipped creature gets +4/+0. Equip {5}
}

//____________________________________________________________________________
//
CHandofVecnaCard::CHandofVecnaCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Hand of Vecna"), CardType::Artifact | CardType::Equipment | CardType::Legendary, nID,
		_T("3"), AbilityType::Artifact)
{
	// At the beginning of combat on your turn, equipped creature or a creature you control named Vecna gets +X/+X until end of
	// turn, where X is the number of cards in your hand.
	// Partial: the equipped creature gets the bonus (a creature named Vecna only if it isn't equipped).
	AddStepTrigger<CHandofVecnaCard>(this, NodeId::BeginningOfCombatStep, false, NULL, &CHandofVecnaCard::BeforePump);

	// Equip-Pay 1 life for each card in your hand. (one version for each hand size, up to seven)
	BOOL (CHandofVecnaCard::*conditions[])(BOOL) = { &CHandofVecnaCard::HandIs0, &CHandofVecnaCard::HandIs1,
		&CHandofVecnaCard::HandIs2, &CHandofVecnaCard::HandIs3, &CHandofVecnaCard::HandIs4, &CHandofVecnaCard::HandIs5,
		&CHandofVecnaCard::HandIs6, &CHandofVecnaCard::HandIs7 };
	for (int n = 0; n < 8; ++n)
	{
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("")));
		if (n > 0)
			cpAbility->AddPayLifeDeltaCost(Life(-n));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHandofVecnaCard::BeforeEquip));
		AddPlayableIf(this, cpAbility.GetPointer(), conditions[n]);
		AddAbility(cpAbility.GetPointer());
	}

	// Equip {2}
	counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("2")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHandofVecnaCard::BeforeEquip));
	AddAbility(cpAbility.GetPointer());
}

BOOL CHandofVecnaCard::HandIs(int nCount) const
{
	int nHand = GetController() ? GetController()->GetZoneById(ZoneId::Hand)->GetSize() : 0;
	return nCount >= 7 ? nHand >= 7 : nHand == nCount;
}

bool CHandofVecnaCard::BeforeEquip(CAbilityAction* pAction)
{
	// Only one of the equip abilities is attached at a time
	UnequipAll(this);
	return true;
}

bool CHandofVecnaCard::BeforePump(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = pController->GetZoneById(ZoneId::Hand)->GetSize();

	CCard* pTarget = NULL;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize() && !pTarget; ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature() && EquippedByComparer(this)(pBattlefield->GetAt(i)))
			pTarget = pBattlefield->GetAt(i);
	for (int i = 0; i < pBattlefield->GetSize() && !pTarget; ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature() && pBattlefield->GetAt(i)->GetCardName(FALSE) == _T("Vecna"))
			pTarget = pBattlefield->GetAt(i);

	if (pTarget && nX > 0)
		PumpCreature(pTarget, nX, nX);
	return true;
}

//____________________________________________________________________________
//
CInstrumentoftheBardsCard::CInstrumentoftheBardsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Instrument of the Bards"), CardType::Artifact | CardType::Legendary, nID,
		GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CInstrumentoftheBardsCard::OnCardSelected))
{
	// At the beginning of your upkeep, you may put a harmony counter on Instrument of the Bards.
	AddStepTrigger<CInstrumentoftheBardsCard>(this, NodeId::UpkeepStep, true, NULL, &CInstrumentoftheBardsCard::BeforeCounter);

	// {3}{G}, {T}: Search your library for a creature card with mana value equal to the number of harmony counters on Instrument
	// of the Bards, reveal it, and put it into your hand. If that card is legendary, create a Treasure token. Then shuffle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("{3}{G}, {T}: Search your library for a creature card with mana value equal to the number of harmony counters. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInstrumentoftheBardsCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CInstrumentoftheBardsCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("harmony counter"), +1).ApplyTo(this);
	return true;
}

bool CInstrumentoftheBardsCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCounters = CountCounters(this, _T("harmony counter"));
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pLibrary->GetSize(); ++i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (!pCard->GetCardType().IsCreature() || pCard->GetConvertedManaCost() != nCounters)
			continue;

		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	if (entries.empty())
	{
		pLibrary->Shuffle();
		return true;
	}

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't find a creature card");
	entries.push_back(none);
	m_CardSelection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CInstrumentoftheBardsCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || !it->dwContext)
			continue;

		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Library)
			continue;

		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (pCard->GetCardType().IsLegendary())
			CreateTreasure(GetGame(), pSelectionPlayer, 1);
	}
	pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
}

//____________________________________________________________________________
//
CLeatherArmorCard::CLeatherArmorCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Leather Armor"), CardType::Artifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
{
	// Equipped creature gets +0/+1 and has ward {1}. Equip {0}. Activate only once each turn.
	// Partial: the equipped creature doesn't have ward (ward can't be given to other cards).
	CEquipAbility* pEquip = AddSimpleEquip(this, _T("0"), 0, 1, CreatureKeyword::Null);
	pEquip->SetMaxTurnUsageCount(1);
}

//____________________________________________________________________________
//
CMimicCard::CMimicCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mimic"), CardType::Artifact | CardType::Treasure, nID,
		_T("2"), AbilityType::Artifact)
{
	// {T}, Sacrifice this artifact: Add one mana of any color.
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		AddAbility(cpAbility.GetPointer());
	}

	// {2}: This artifact becomes a Shapeshifter artifact creature with base power and toughness 3/3 until end of turn.
	counted_ptr<CIsAlsoAAbility> cpAbility(
		::CreateObject<CIsAlsoAAbility>(this, _T("2"), _T("Shapeshifter (AFR)"), 64187));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
COrbofDragonkindCard::COrbofDragonkindCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Orb of Dragonkind"), CardType::Artifact, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Artifact)
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &COrbofDragonkindCard::OnCardSelected))
{
	// {1}, {T}: Add two mana in any combination of colors. Spend this mana only to cast Dragon spells or activate abilities of
	// Dragons.
	// Not implemented: there is no restricted mana.

	// {R}, {T}, Sacrifice this artifact: Look at the top seven cards of your library. You may reveal a Dragon card from among them
	// and put it into your hand. Put the rest on the bottom of your library in a random order.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, RED_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("{R}, {T}, Sacrifice this artifact: Look at the top seven cards of your library. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COrbofDragonkindCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool COrbofDragonkindCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	int nCount = pLibrary->GetSize() < 7 ? pLibrary->GetSize() : 7;
	if (nCount <= 0)
		return true;

	CreatureTypeComparer dragon(CREATURE_TYPE(Dragon), false);
	std::vector<SelectionEntry> entries;
	for (int i = pLibrary->GetSize() - 1; i >= pLibrary->GetSize() - nCount; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (!dragon(pCard))
			continue;

		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't put a Dragon card into your hand");
	entries.push_back(none);
	m_CardSelection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)nCount);
	return true;
}

void COrbofDragonkindCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CZone* pLibrary = pSelectionPlayer->GetZoneById(ZoneId::Library);
	int nCount = (int)dwContext1;
	if (nCount > pLibrary->GetSize())
		nCount = pLibrary->GetSize();

	CCountedCardContainer looked;
	for (int i = pLibrary->GetSize() - 1; i >= pLibrary->GetSize() - nCount; --i)
		looked.AddCard(pLibrary->GetAt(i), CardPlacement::Top);

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || !it->dwContext)
			continue;

		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Library)
			continue;
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		looked.RemoveCard(pCard);
	}
	PutOnBottomRandomly(pSelectionPlayer, looked);
}

//____________________________________________________________________________
//
CPaladinsShieldCard::CPaladinsShieldCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Paladin's Shield"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this Equipment enters, attach it to target creature you control.
	AddEnterTargetTrigger(this, &CPaladinsShieldCard::BeforeAttach, false, Characteristic::Positive)->SetIncludeControllerCardsOnly();

	// Equipped creature gets +0/+2. Equip {3}
	AddSimpleEquip(this, _T("3"), 0, 2, CreatureKeyword::Null);
}

bool CPaladinsShieldCard::BeforeAttach(CAbilityAction* pAction)
{
	AttachEquipment(this, pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CPlateArmorCard::CPlateArmorCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Plate Armor"), CardType::Artifact | CardType::Equipment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +3/+3 and has ward {1}.
	// Partial: the equipped creature doesn't have ward (ward can't be given to other cards).
	// Equip {3}. This ability costs {1} less to activate for each other Equipment you control. (one version for each number of
	// other Equipment, as Ghalta)
	LPCTSTR costs[] = { _T("3"), _T("2"), _T("1"), _T("0") };
	BOOL (CPlateArmorCard::*conditions[])(BOOL) = { &CPlateArmorCard::Others0, &CPlateArmorCard::Others1,
		&CPlateArmorCard::Others2, &CPlateArmorCard::Others3 };
	for (int n = 0; n < 4; ++n)
	{
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, costs[n]));
		AddEquipBonus(cpAbility.GetPointer(), this, 3, 3, CreatureKeyword::Null);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPlateArmorCard::BeforeEquip));
		AddPlayableIf(this, cpAbility.GetPointer(), conditions[n]);
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CPlateArmorCard::OthersAre(int nCount) const
{
	int nOthers = GetController() ? CountEquipment(GetController()) - 1 : 0;
	return nCount >= 3 ? nOthers >= 3 : nOthers == nCount;
}

bool CPlateArmorCard::BeforeEquip(CAbilityAction* pAction)
{
	// Only one of the equip abilities is attached at a time
	UnequipAll(this);
	return true;
}

//____________________________________________________________________________
//
CPortableHoleCard::CPortableHoleCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Portable Hole"), CardType::Artifact, nID,
		WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// When this artifact enters, exile target nonland permanent an opponent controls with mana value 2 or less until this
	// artifact leaves the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CPortableHoleCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(2));
	pTargeting->SetIncludeNonControllerCardsOnly();

	AddLeaveTrigger(this, &CPortableHoleCard::BeforeReturn);
}

bool CPortableHoleCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CPortableHoleCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPotionofHealingCard::CPotionofHealingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Potion of Healing"), CardType::Artifact, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// When this artifact enters, draw a card.
	AddEnterTrigger(this, &CPotionofHealingCard::BeforeDraw);

	// {W}, {T}, Sacrifice this artifact: You gain 3 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, WHITE_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("{W}, {T}, Sacrifice this artifact: You gain 3 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPotionofHealingCard::BeforeGainLife));
	AddAbility(cpAbility.GetPointer());
}

bool CPotionofHealingCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CPotionofHealingCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CRangersLongbowCard::CRangersLongbowCard(CGame* pGame, UINT nID)
	: CAfrSimpleEquipmentCard(pGame, _T("Ranger's Longbow"), nID, _T("1") GREEN_MANA_TEXT, _T("3"), 2, 1, CreatureKeyword::Reach)
{
	// Equipped creature gets +2/+1 and has reach. Equip {3}
}

//____________________________________________________________________________
//
CReapersTalismanCard::CReapersTalismanCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Reaper's Talisman"), CardType::Artifact | CardType::Equipment, nID,
		BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// Equip {2}
	AddSimpleEquip(this, _T("2"), 0, 0, CreatureKeyword::Null);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > AttackAbility;
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingAloneEventCallback > AloneAbility;

	// Whenever equipped creature attacks, it gains deathtouch until end of turn.
	{
		counted_ptr<AttackAbility> cpAbility(::CreateObject<AttackAbility>(this));
		cpAbility->SetOptionalType(AttackAbility::OptionalType::Required);
		cpAbility->SetContextFunction(AttackAbility::ContextFunction(this, &CReapersTalismanCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReapersTalismanCard::BeforeDeathtouch));
		AddAbility(cpAbility.GetPointer());
	}
	// Whenever equipped creature attacks alone, defending player loses 2 life and you gain 2 life.
	{
		counted_ptr<AloneAbility> cpAbility(::CreateObject<AloneAbility>(this));
		cpAbility->SetOptionalType(AloneAbility::OptionalType::Required);
		cpAbility->SetContextFunction(AloneAbility::ContextFunction(this, &CReapersTalismanCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReapersTalismanCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CReapersTalismanCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	if (!pCreature || !EquippedByComparer(this)(pCreature))
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CReapersTalismanCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	CCard* pCreature = (CCard*)GetTriggerValue1(pAction);
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCardKeyword()->AddDeathtouch(TRUE);
	return true;
}

bool CReapersTalismanCard::BeforeDrain(CAbilityAction* pAction)
{
	// The defending player: the opponent (a two-player game)
	DrainOpponents(this, pAction->GetController(), 2, TRUE);
	return true;
}

//____________________________________________________________________________
//
CSpareDaggerCard::CSpareDaggerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Spare Dagger"), CardType::Artifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
{
	// Equipped creature gets +1/+0. Equip {1}
	AddSimpleEquip(this, _T("1"), 1, 0, CreatureKeyword::Null);

	// Equipped creature has "Whenever this creature attacks, you may sacrifice Spare Dagger. When you do, this creature deals 1
	// damage to any target." (the trigger belongs to this Equipment; the target is chosen when it triggers)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
								 CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSpareDaggerCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpareDaggerCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CSpareDaggerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	if (!pCreature || !EquippedByComparer(this)(pCreature))
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CSpareDaggerCard::BeforeDamage(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return false;

	CCard* pCreature = (CCard*)GetTriggerValue1(pAction);
	SacrificeSelf(this, pAction->GetController());
	if (pCreature)
		DealDamageToAnyTarget(pCreature, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CSphereofAnnihilationCard::CSphereofAnnihilationCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sphere of Annihilation"), CardType::Artifact, nID,
		BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CSphereofAnnihilationCard::OnZoneChanged))
{
	// {X}{B}: This artifact enters with X void counters on it. (as Quarantine Field)
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// At the beginning of your upkeep, exile this artifact, all creatures and planeswalkers with mana value less than or equal to
	// the number of void counters on it, and all creature and planeswalker cards in graveyards with mana value less than or equal
	// to the number of void counters on it.
	AddStepTrigger<CSphereofAnnihilationCard>(this, NodeId::UpkeepStep, false, NULL, &CSphereofAnnihilationCard::BeforeExile);
}

void CSphereofAnnihilationCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;

	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield && moveType == MoveType::Cast)
	{
		int nX = GetLastCastingExtraValue();
		if (nX > 0)
			CCardCounterModifier(_T("void counter"), nX).ApplyTo(this);
	}
}

bool CSphereofAnnihilationCard::BeforeExile(CAbilityAction* pAction)
{
	int nVoid = CountCounters(this, _T("void counter"));
	CPlayer* pController = pAction->GetController();

	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(this);

	CCountedCardContainer cards;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		ZoneId zones[] = { ZoneId::Battlefield, ZoneId::Graveyard };
		for (int z = 0; z < 2; ++z)
		{
			CZone* pZone = pPlayer->GetZoneById(zones[z]);
			for (int i = 0; i < pZone->GetSize(); ++i)
			{
				CCard* pCard = pZone->GetAt(i);
				if ((pCard->GetCardType().IsCreature() || pCard->GetCardType().IsPlaneswalker()) &&
					pCard->GetConvertedManaCost() <= nVoid)
					cards.AddCard(pCard, CardPlacement::Top);
			}
		}
	}

	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Battlefield || pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(pCard->GetZoneId(), ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CSpikedPitTrapCard::CSpikedPitTrapCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Spiked Pit Trap"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// {5}, {T}, Sacrifice this artifact: Choose target creature, then roll a d20.
	// 1-9 | This artifact deals 5 damage to that creature.
	// 10-20 | This artifact deals 5 damage to that creature. Create a Treasure token.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("5"), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpikedPitTrapCard::BeforeRoll));
	AddAbility(cpAbility.GetPointer());
}

bool CSpikedPitTrapCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);

	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	for (int i = 0; i < targets.GetSize(); ++i)
		DealDamageToCreature(this, targets.GetAt(i), 5);
	if (nRoll >= 10)
		CreateTreasure(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CTheBlackstaffofWaterdeepCard::CTheBlackstaffofWaterdeepCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Blackstaff of Waterdeep"), CardType::Artifact | CardType::Legendary, nID,
		BLUE_MANA_TEXT, AbilityType::Artifact)
	, m_pAnimated(NULL)
{
	// You may choose not to untap The Blackstaff of Waterdeep during your untap step.
	GetCardKeyword()->AddCanChooseNotUntap(FALSE);

	// Animate Walking Statue - {1}{U}, {T}: Another target nontoken artifact you control becomes a 4/4 artifact creature for as
	// long as The Blackstaff of Waterdeep remains tapped. Activate only as a sorcery. (the IsAlsoA token Animated Artifact (AFR),
	// removed when it untaps or leaves the battlefield, as Skilled Animator)
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") BLUE_MANA_TEXT,
				new CardTypeComparer(CardType::Artifact, false), FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::Token, false)));
		cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		SetSorcerySpeed(cpAbility.GetPointer());
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheBlackstaffofWaterdeepCard::BeforeAnimate));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
							   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetUntapEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTheBlackstaffofWaterdeepCard::SetUntapContext));
		AddAbility(cpAbility.GetPointer());
	}
	AddLeaveTrigger(this, &CTheBlackstaffofWaterdeepCard::BeforeLeave);
}

bool CTheBlackstaffofWaterdeepCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	if (targets.GetSize() == 0 || !GetOrientation()->IsTapped())
		return true;

	CCard* pCard = targets.GetAt(0);
	if (pCard->GetZoneId() != ZoneId::Battlefield || pCard->GetIsAlsoA() || pCard->GetCardType().IsCreature())
		return true;

	RemoveAnimation();
	m_apAnimate.reset(new CCardIsAlsoAModifier(_T("Animated Artifact (AFR)"), 64188, pAction->GetController()));
	m_apAnimate->ApplyTo(pCard);
	m_pAnimated = pCard;
	return true;
}

bool CTheBlackstaffofWaterdeepCard::SetUntapContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	RemoveAnimation();
	return false;
}

bool CTheBlackstaffofWaterdeepCard::BeforeLeave(CAbilityAction* pAction)
{
	RemoveAnimation();
	return true;
}

void CTheBlackstaffofWaterdeepCard::RemoveAnimation() const
{
	if (m_apAnimate.get() && m_pAnimated && m_pAnimated->GetZoneId() == ZoneId::Battlefield && m_pAnimated->GetIsAlsoA())
		m_apAnimate->RemoveFrom(m_pAnimated);
	m_apAnimate.reset();
	m_pAnimated = NULL;
}

//____________________________________________________________________________
//
CTheBookofExaltedDeedsCard::CTheBookofExaltedDeedsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Book of Exalted Deeds"), CardType::Artifact | CardType::Legendary, nID,
		WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// At the beginning of your end step, if you gained 3 or more life this turn, create a 3/3 white Angel creature token with
	// flying.
	AddStepTrigger(this, NodeId::EndStep, false, &CTheBookofExaltedDeedsCard::SetLifeContext, &CTheBookofExaltedDeedsCard::BeforeAngel);

	// {W}{W}{W}, {T}, Exile The Book of Exalted Deeds: Put an enlightened counter on target Angel. It gains "You can't lose the
	// game and your opponents can't win the game." Activate only as a sorcery.
	// Partial: the Angel gets "You can't lose the game" (as Platinum Angel); pending to test in a game.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT,
			new CreatureTypeComparer(CREATURE_TYPE(Angel), false), FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddExileCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheBookofExaltedDeedsCard::BeforeEnlighten));
	AddAbility(cpAbility.GetPointer());
}

bool CTheBookofExaltedDeedsCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GET_INTEGER(GetController()->GetLifeGainThisTurn()) >= 3;
}

bool CTheBookofExaltedDeedsCard::BeforeAngel(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Angel (K)"), 55070, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CTheBookofExaltedDeedsCard::BeforeEnlighten(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pAngel = targets.GetAt(i);
		if (pAngel->GetZoneId() != ZoneId::Battlefield)
			continue;
		CCardCounterModifier(_T("enlightened counter"), +1).ApplyTo(pAngel);
		CCardAbilityModifier(CCardAbilityModifier::CreateAbilityCallback(this, &CTheBookofExaltedDeedsCard::CreateCantLoseAbility))
			.ApplyTo(pAngel);
	}
	return true;
}

counted_ptr<CAbility> CTheBookofExaltedDeedsCard::CreateCantLoseAbility(CCard* pCard)
{
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(pCard, PlayerEffectType::CantLoseGame));
	cpAbility->SetAffectControllerOnly();
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CTheBookofVileDarknessCard::CTheBookofVileDarknessCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Book of Vile Darkness"), CardType::Artifact | CardType::Legendary, nID,
		BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// At the beginning of your end step, if you lost 2 or more life this turn, create a 2/2 black Zombie creature token.
	AddStepTrigger(this, NodeId::EndStep, false, &CTheBookofVileDarknessCard::SetLifeContext, &CTheBookofVileDarknessCard::BeforeZombie);

	// {T}, Exile The Book of Vile Darkness and artifacts you control named Eye of Vecna and Hand of Vecna: Create Vecna, a
	// legendary 8/8 black Zombie God creature token with indestructible and all triggered abilities of the exiled cards. (the
	// Vecna token of Tokens2 has those abilities)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->AddExileCost();
	cpAbility->SetAbilityText(_T("{T}, Exile The Book of Vile Darkness, Eye of Vecna and Hand of Vecna: Create Vecna. Activates"));
	AddPlayableIf(this, cpAbility.GetPointer(), &CTheBookofVileDarknessCard::CanCreateVecna);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheBookofVileDarknessCard::BeforeVecna));
	AddAbility(cpAbility.GetPointer());
}

bool CTheBookofVileDarknessCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GET_INTEGER(GetController()->GetLifeLossTakenThisTurn()) >= 2;
}

bool CTheBookofVileDarknessCard::BeforeZombie(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Zombie (P)"), 55009, 1).ApplyTo(pAction->GetController());
	return true;
}

CCard* CTheBookofVileDarknessCard::FindNamed(LPCTSTR strName) const
{
	if (!GetController())
		return NULL;
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsArtifact() && pBattlefield->GetAt(i)->GetCardName(FALSE) == strName)
			return pBattlefield->GetAt(i);
	return NULL;
}

BOOL CTheBookofVileDarknessCard::CanCreateVecna(BOOL bIncludeTricks)
{
	return FindNamed(_T("Eye of Vecna")) && FindNamed(_T("Hand of Vecna"));
}

bool CTheBookofVileDarknessCard::BeforeVecna(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pEye = FindNamed(_T("Eye of Vecna"));
	CCard* pHand = FindNamed(_T("Hand of Vecna"));
	if (!pEye || !pHand)
		return true;

	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pEye);
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pHand);
	CTokenCreationModifier(GetGame(), _T("Vecna"), 55206, 1).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CTheDeckofManyThingsCard::CTheDeckofManyThingsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Deck of Many Things"), CardType::Artifact | CardType::Legendary, nID,
		_T("5"), AbilityType::Artifact)
	, m_CreatureSelection(pGame, CSelectionSupport::SelectionCallback(this, &CTheDeckofManyThingsCard::OnCreatureSelected))
{
	// {2}, {T}: Roll a d20 and subtract the number of cards in your hand. If the result is 0 or less, discard your hand.
	// 1-9 | Return a card at random from your graveyard to your hand.
	// 10-19 | Draw two cards.
	// 20 | Put a creature card from any graveyard onto the battlefield under your control. When that creature dies, its owner
	// loses the game.
	// Partial: the owner of the creature doesn't lose the game when it dies.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("{2}, {T}: Roll a d20 and subtract the number of cards in your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheDeckofManyThingsCard::BeforeRoll));
	AddAbility(cpAbility.GetPointer());
}

bool CTheDeckofManyThingsCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nResult = CDiceSupport::RollDie(pController, 20, this) - pHand->GetSize();

	if (nResult <= 0)
	{
		CCountedCardContainer hand;
		for (int i = 0; i < pHand->GetSize(); ++i)
			hand.AddCard(pHand->GetAt(i), CardPlacement::Top);
		for (int i = 0; i < hand.GetSize(); ++i)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pController).ApplyTo(hand.GetAt(i));
	}
	else if (nResult <= 9)
	{
		CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
		if (pGraveyard->GetSize() > 0)
		{
			int nIndex = GetGame()->IsThinking() ? 0 : (int)(pController->GetRand() % pGraveyard->GetSize());
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pGraveyard->GetAt(nIndex));
		}
	}
	else if (nResult <= 19)
		DrawCards(GetGame(), pController, 2);
	else
	{
		std::vector<SelectionEntry> entries;
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		{
			CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
			for (int i = 0; i < pGraveyard->GetSize(); ++i)
			{
				CCard* pCard = pGraveyard->GetAt(i);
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
			m_CreatureSelection.AddSelectionRequest(entries, 1, 1, this, pController);
	}
	return true;
}

void CTheDeckofManyThingsCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		{
			CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, FALSE, MoveType::Others, pSelectionPlayer);
			pModifier.SetToPlayer(pSelectionPlayer);
			pModifier.ApplyTo(pCard);
		}
	}
}

//____________________________________________________________________________
//
CThievesToolsCard::CThievesToolsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Thieves' Tools"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// When this Equipment enters, create a Treasure token.
	AddEnterTrigger(this, &CThievesToolsCard::BeforeTreasure);

	// Equipped creature can't be blocked as long as its power is 3 or less.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new EquippedByComparer(this), new CreaturePowerComparer<std::less_equal<int>>(3)),
			Power(+0), Life(+0), CreatureKeyword::Unblockable));
	AddAbility(cpAbility.GetPointer());

	// Equip {2}
	AddSimpleEquip(this, _T("2"), 0, 0, CreatureKeyword::Null);
}

bool CThievesToolsCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTreasureChestCard::CTreasureChestCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Treasure Chest"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CTreasureChestCard::OnCardSelected))
{
	// {4}, Sacrifice this artifact: Roll a d20.
	// 1 | Trapped! - You lose 3 life.
	// 2-9 | Create five Treasure tokens.
	// 10-19 | You gain 3 life and draw three cards.
	// 20 | Search your library for a card. If it's an artifact card, you may put it onto the battlefield. Otherwise, put that card
	// into your hand. Then shuffle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("{4}, Sacrifice this artifact: Roll a d20. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTreasureChestCard::BeforeRoll));
	AddAbility(cpAbility.GetPointer());
}

bool CTreasureChestCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	if (nRoll <= 1)
		LoseLife(this, pController, 3);
	else if (nRoll <= 9)
		CreateTreasure(GetGame(), pController, 5);
	else if (nRoll <= 19)
	{
		GainLife(this, pController, 3);
		DrawCards(GetGame(), pController, 3);
	}
	else
	{
		CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
		std::vector<SelectionEntry> entries;
		for (int i = 0; i < pLibrary->GetSize(); ++i)
		{
			CCard* pCard = pLibrary->GetAt(i);
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(pCard->GetCardType().IsArtifact() ? _T("Put %s onto the battlefield") : _T("Put %s into your hand"),
				(LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		if (entries.empty())
			pLibrary->Shuffle();
		else
			m_CardSelection.AddSelectionRequest(entries, 1, 1, this, pController);
	}
	return true;
}

void CTreasureChestCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	// Partial: an artifact card is always put onto the battlefield
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (!pCard || pCard->GetZoneId() != ZoneId::Library)
			continue;
		ZoneId toZone = pCard->GetCardType().IsArtifact() ? ZoneId::Battlefield : ZoneId::Hand;
		CMoveCardModifier(ZoneId::Library, toZone, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
	pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
}

//____________________________________________________________________________
//
CTrickstersTalismanCard::CTrickstersTalismanCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Trickster's Talisman"), CardType::Artifact | CardType::Equipment, nID,
		BLUE_MANA_TEXT, AbilityType::Artifact)
{
	// Invoke Duplicity - Equipped creature gets +1/+1 and has "Whenever this creature deals combat damage to a player, you may
	// sacrifice Trickster's Talisman. If you do, create a token that's a copy of this creature." (the trigger belongs to this
	// Equipment, as Curious Obsession)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EquippedByComparer(this));
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTrickstersTalismanCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTrickstersTalismanCard::BeforeCopy));
	AddAbility(cpAbility.GetPointer());

	// Equip {2}
	AddSimpleEquip(this, _T("2"), 1, 1, CreatureKeyword::Null);
}

bool CTrickstersTalismanCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (!pFromCard)
		return false;
	triggerContext.nValue1 = (DWORD)pFromCard;
	return true;
}

bool CTrickstersTalismanCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCreature = (CCard*)GetTriggerValue1(pAction);
	if (GetZoneId() != ZoneId::Battlefield || !pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return true;

	CCardCopyModifier(GetGame(), this).ApplyTo(pCreature);
	SacrificeSelf(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CVorpalSwordCard::CVorpalSwordCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Vorpal Sword"), CardType::Artifact | CardType::Equipment, nID,
		BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_nActiveTurn(-1)
{
	// Equipped creature gets +2/+0 and has deathtouch. Equip {B}{B}
	CEquipAbility* pEquip = AddSimpleEquip(this, BLACK_MANA_TEXT BLACK_MANA_TEXT, 2, 0, CreatureKeyword::Null);
	AddEquipCardKeyword(pEquip, CardKeyword::Deathtouch);

	// {5}{B}{B}{B}: Until end of turn, this Equipment gains "Whenever equipped creature deals combat damage to a player, that
	// player loses the game." (the trigger works only in the turn of the activation)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT));
		cpAbility->SetAbilityText(_T("{5}{B}{B}{B}: Until end of turn, whenever equipped creature deals combat damage to a player, that player loses the game. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVorpalSwordCard::BeforeActivate));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EquippedByComparer(this));
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVorpalSwordCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVorpalSwordCard::BeforeLose));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CVorpalSwordCard::BeforeActivate(CAbilityAction* pAction)
{
	m_nActiveTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CVorpalSwordCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (!pToPlayer || GetGame()->GetGameTurnNumber() != m_nActiveTurn)
		return false;
	triggerContext.nValue1 = (DWORD)pToPlayer;
	return true;
}

bool CVorpalSwordCard::BeforeLose(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (pPlayer)
		pPlayer->SetLostByOtherReasons();
	return true;
}

//____________________________________________________________________________
//
// "If mana from a Treasure was spent to cast this spell": the engine doesn't know where the mana came from, so the spell has a
// second version that sacrifices a Treasure instead of paying one mana symbol (as if that Treasure paid it)
static void SetTreasureVersion(CSpell* pSpell)
{
	pSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("Treasures")));
	pSpell->SetAbilityText(_T("Casts with mana from a Treasure"));
	pSpell->SetMainSpell(FALSE);
}

//____________________________________________________________________________
//
CCheckforTrapsCard::CCheckforTrapsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Check for Traps"), CardType::Sorcery, nID)
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CCheckforTrapsCard::OnCardSelected))
{
	// Target opponent reveals their hand. You choose a nonland card from it. Exile that card. If an instant card or a card with
	// flash is exiled this way, they lose 1 life. Otherwise, you lose 1 life.
	AddPlayerSorcery(this, _T("1") BLACK_MANA_TEXT, &CCheckforTrapsCard::BeforeReveal)->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CCheckforTrapsCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	CPlayer* pController = pAction->GetController();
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
		entry.strText.Format(_T("Exile %s"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	// Nothing exiled: you lose 1 life
	if (entries.empty())
		LoseLife(this, pController, 1);
	else
		m_CardSelection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)pOpponent);
	return false;
}

void CCheckforTrapsCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pOpponent = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (!pCard || pCard->GetZoneId() != ZoneId::Hand)
			continue;

		BOOL bInstant = pCard->GetCardType().IsInstant() || pCard->GetCardKeyword()->HasFlash();
		CMoveCardModifier(ZoneId::Hand, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		LoseLife(this, bInstant ? pOpponent : pSelectionPlayer, 1);
	}
}

//____________________________________________________________________________
//
CCompelledDuelCard::CCompelledDuelCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Compelled Duel"), CardType::Sorcery, nID)
{
	// Target creature gets +3/+3 until end of turn and must be blocked this turn if able.
	// Partial: there is no "must be blocked"; the creature only gets +3/+3.
	AddCreatureSorcery(this, _T("1") GREEN_MANA_TEXT, Characteristic::Positive, &CCompelledDuelCard::BeforePump);
}

bool CCompelledDuelCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PumpCreature(targets.GetAt(i), 3, 3);
	return false;
}

//____________________________________________________________________________
//
CDemogorgonsClutchesCard::CDemogorgonsClutchesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Demogorgon's Clutches"), CardType::Sorcery, nID)
{
	// Target opponent discards two cards, mills two cards, and loses 2 life.
	AddPlayerSorcery(this, _T("2") BLACK_MANA_TEXT, &CDemogorgonsClutchesCard::BeforeDiscard)->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CDemogorgonsClutchesCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	DiscardCards(GetGame(), pOpponent, 2);
	Mill(pOpponent, 2);
	LoseLife(this, pOpponent, 2);
	return false;
}

//____________________________________________________________________________
//
CDevourIntellectCard::CDevourIntellectCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Devour Intellect"), CardType::Sorcery, nID)
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CDevourIntellectCard::OnCardSelected))
{
	// Target opponent discards a card.
	AddPlayerSorcery(this, BLACK_MANA_TEXT, &CDevourIntellectCard::BeforeDiscard)->GetTargeting()->SetIncludeOpponentPlayersOnly();

	// If mana from a Treasure was spent to cast this spell, instead that player reveals their hand, you choose a nonland card
	// from it, then that player discards that card. (the version that sacrifices a Treasure instead of paying {B})
	CTargetSpell* pTreasure = AddPlayerSorcery(this, _T(""), &CDevourIntellectCard::BeforeChoose);
	pTreasure->GetTargeting()->SetIncludeOpponentPlayersOnly();
	SetTreasureVersion(pTreasure);
}

bool CDevourIntellectCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		DiscardCards(GetGame(), pOpponent, 1);
	return false;
}

bool CDevourIntellectCard::BeforeChoose(CAbilityAction* pAction)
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
		entry.strText.Format(_T("Discard %s"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_CardSelection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pOpponent);
	return false;
}

void CDevourIntellectCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pOpponent = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && pCard->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pOpponent).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CFatesReversalCard::CFatesReversalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fates' Reversal"), CardType::Sorcery, nID)
{
	// Return up to one target creature card from your graveyard to your hand. Venture into the dungeon.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("1") BLACK_MANA_TEXT, Characteristic::Positive, &CFatesReversalCard::BeforeReturn);
	pSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting()->SetSubjectCount(0, 1);
}

bool CFatesReversalCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(targets.GetAt(i));

	CDungeonSupport::Venture(pController);
	return false;
}

//____________________________________________________________________________
//
CGrimBountyCard::CGrimBountyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Grim Bounty"), CardType::Sorcery, nID)
{
	// Destroy target creature or planeswalker. Create a Treasure token.
	CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT,
		NewCreatureOrPlaneswalkerComparer(), ZoneId::Graveyard, MoveType::Destroy);
	pSpell->GetResolutionModifier().CPlayerModifiers::push_back(
		new CTokenCreationModifier(pGame, TREASURE_TOKEN_NAME, TREASURE_TOKEN_ID, 1));
}

//____________________________________________________________________________
//
CImprovisedWeaponryCard::CImprovisedWeaponryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Improvised Weaponry"), CardType::Sorcery, nID)
{
	// Improvised Weaponry deals 2 damage to any target. Create a Treasure token.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CImprovisedWeaponryCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CImprovisedWeaponryCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CKickintheDoorCard::CKickintheDoorCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Kick in the Door"), CardType::Sorcery, nID)
	, m_NonWallFilter(_T("a creature that isn't a Wall"), _T("creatures that aren't Walls"),
		new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Wall), false)))
{
	// Put a +1/+1 counter on target creature. That creature gains haste until end of turn and can't be blocked by Walls this
	// turn. Venture into the dungeon.
	AddCreatureSorcery(this, RED_MANA_TEXT, Characteristic::Positive, &CKickintheDoorCard::BeforeCounter);
}

bool CKickintheDoorCard::BeforeCounter(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(targets.GetAt(i));
		if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
			continue;
		AddPlusCounter(pCreature, 1);
		PumpCreature(pCreature, 0, 0, CreatureKeyword::Haste);
		pCreature->GetCreatureKeyword()->AddUnblockable(TRUE, &m_NonWallFilter);
	}

	CDungeonSupport::Venture(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CLongRestCard::CLongRestCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Long Rest"), CardType::Sorcery, nID)
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CLongRestCard::OnCardSelected))
	, m_nRemaining(0)
	, m_nReturned(0)
{
	// Return X target cards with different mana values from your graveyard to your hand. If eight or more cards were returned to
	// your hand this way, your life total becomes equal to your starting life total. Exile Long Rest.
	// Partial: the cards are chosen as the spell resolves (one at a time, each with a different mana value).
	CGenericSpell* pSpell = AddSorcery(this, GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, &CLongRestCard::BeforeReturn);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	pSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
}

bool CLongRestCard::BeforeReturn(CAbilityAction* pAction)
{
	m_nRemaining = GetX(pAction);
	m_nReturned = 0;
	m_UsedValues.clear();
	RequestNext(pAction->GetController());
	return true;
}

void CLongRestCard::RequestNext(CPlayer* pPlayer)
{
	std::vector<SelectionEntry> entries;
	if (m_nRemaining > 0)
	{
		CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			if (pCard == this || m_UsedValues.count(pCard->GetConvertedManaCost()))
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Return %s"), (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}

	if (entries.empty())
	{
		Finish(pPlayer);
		return;
	}

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't return more cards");
	entries.push_back(none);
	m_CardSelection.AddSelectionRequest(entries, 1, 1, this, pPlayer);
}

void CLongRestCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		CCard* pCard = (CCard*)it->dwContext;
		if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		{
			Finish(pSelectionPlayer);
			return;
		}

		m_UsedValues.insert(pCard->GetConvertedManaCost());
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		++m_nReturned;
		--m_nRemaining;
		RequestNext(pSelectionPlayer);
		return;
	}
}

void CLongRestCard::Finish(CPlayer* pPlayer)
{
	if (m_nReturned >= 8)
	{
		int nDelta = GET_INTEGER(pPlayer->GetStartingLife()) - GET_INTEGER(pPlayer->GetLife());
		if (nDelta != 0)
			CLifeModifier(Life(nDelta), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pPlayer);
	}
	m_nRemaining = 0;
}

//____________________________________________________________________________
//
CMagicMissileCard::CMagicMissileCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Magic Missile"), CardType::Sorcery, nID)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Magic Missile deals 3 damage divided as you choose among one, two, or three targets. (as Forked Bolt)
	// Partial: planeswalkers can't be targeted.
	CTargetChgLifeSpell* pSpell = AddDamageSorcery(this, _T("1") RED_MANA_TEXT RED_MANA_TEXT, 3, new AnyCreatureComparer, TRUE);
	pSpell->GetTargeting()->SetSubjectCount(1, 3);
	pSpell->GetTargeting()->SetDistributeValues();
}

//____________________________________________________________________________
//
CMeteorSwarmCard::CMeteorSwarmCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Meteor Swarm"), CardType::Sorcery, nID)
{
	// Meteor Swarm deals 8 damage divided as you choose among X target creatures and/or planeswalkers. (one version for each X,
	// from 1 to 5)
	// Partial: planeswalkers can't be targeted.
	LPCTSTR costs[] = { _T("1") RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT, _T("2") RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT, _T("4") RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT,
		_T("5") RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT };
	for (int n = 1; n <= 5; ++n)
	{
		CTargetChgLifeSpell* pSpell = AddDamageSorcery(this, costs[n - 1], 8, new AnyCreatureComparer, FALSE);
		pSpell->GetTargeting()->SetSubjectCount(n, n);
		pSpell->GetTargeting()->SetDistributeValues();
		if (n > 1)
		{
			CString strText;
			strText.Format(_T("X=%d. Casts"), n);
			pSpell->SetAbilityText(strText);
			pSpell->SetMainSpell(FALSE);
		}
	}
}

//____________________________________________________________________________
//
CPowerofPersuasionCard::CPowerofPersuasionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Power of Persuasion"), CardType::Sorcery, nID)
	, m_PlacementSelection(pGame, CSelectionSupport::SelectionCallback(this, &CPowerofPersuasionCard::OnPlacementSelected))
{
	// Choose target creature an opponent controls, then roll a d20.
	// 1-9 | Return it to its owner's hand.
	// 10-19 | Its owner puts it on their choice of the top or bottom of their library.
	// 20 | Gain control of it until the end of your next turn.
	AddCreatureSorcery(this, _T("2") BLUE_MANA_TEXT, Characteristic::Negative, &CPowerofPersuasionCard::BeforeRoll)
		->GetTargeting()->SetIncludeNonControllerCardsOnly();
}

bool CPowerofPersuasionCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	if (targets.GetSize() == 0)
		return false;

	CCard* pCard = targets.GetAt(0);
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	if (nRoll <= 9)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	else if (nRoll <= 19)
	{
		std::vector<SelectionEntry> entries;
		SelectionEntry top;
		top.dwContext = 1;
		top.strText.Format(_T("Put %s on the top of your library"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(top);
		SelectionEntry bottom;
		bottom.dwContext = 0;
		bottom.strText.Format(_T("Put %s on the bottom of your library"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(bottom);
		m_PlacementSelection.AddSelectionRequest(entries, 1, 1, this, pCard->GetOwner(), (DWORD)pCard);
	}
	else
	{
		// Until the end of your next turn (the cleanup step of the controller's next turn)
		CGainControlModifier(GetGame(), this).ApplyTo(pCard);
		CScheduledCardModifier pReturn = CScheduledCardModifier(GetGame(), new CGainControlModifier(GetGame(), this, true),
			TurnNumberDelta(1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::ApplyToLater,
			CScheduledCardModifier::DeltaOption::CustomPlayerTurn, pController);
		pReturn.ApplyTo(pCard);
	}
	return false;
}

void CPowerofPersuasionCard::OnPlacementSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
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
		if (it->dwContext == 0)
			pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
		return;
	}
}

//____________________________________________________________________________
//
CPriceofLoyaltyCard::CPriceofLoyaltyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Price of Loyalty"), CardType::Sorcery, nID)
{
	// Gain control of target creature until end of turn. Untap that creature. It gains haste until end of turn.
	AddCreatureSorcery(this, _T("2") RED_MANA_TEXT, Characteristic::Negative, &CPriceofLoyaltyCard::BeforeControl);

	// If mana from a Treasure was spent to cast this spell, that creature gets +2/+0 until end of turn. (the version that
	// sacrifices a Treasure instead of paying {R})
	SetTreasureVersion(AddCreatureSorcery(this, _T("2"), Characteristic::Negative, &CPriceofLoyaltyCard::BeforeControlTreasure));
}

bool CPriceofLoyaltyCard::BeforeControl(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		GainControlUntilEndOfTurn(this, targets.GetAt(i));
	return false;
}

bool CPriceofLoyaltyCard::BeforeControlTreasure(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		GainControlUntilEndOfTurn(this, targets.GetAt(i));
		PumpCreature(targets.GetAt(i), 2, 0);
	}
	return false;
}

//____________________________________________________________________________
//
CSplitthePartyCard::CSplitthePartyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Split the Party"), CardType::Sorcery, nID)
	, m_CreatureSelection(pGame, CSelectionSupport::SelectionCallback(this, &CSplitthePartyCard::OnCreaturesSelected))
{
	// Choose target player. Return half the creatures they control to their owner's hand, rounded up. (you choose them)
	AddPlayerSorcery(this, _T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CSplitthePartyCard::BeforeReturn);
}

bool CSplitthePartyCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;

	std::vector<SelectionEntry> entries;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	int nCount = ((int)entries.size() + 1) / 2;
	if (nCount > 0)
		m_CreatureSelection.AddSelectionRequest(entries, nCount, nCount, this, pAction->GetController());
	return false;
}

void CSplitthePartyCard::OnCreaturesSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CTashasHideousLaughterCard::CTashasHideousLaughterCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tasha's Hideous Laughter"), CardType::Sorcery, nID)
{
	// Each opponent exiles cards from the top of their library until that player has exiled cards with total mana value 20 or
	// greater.
	AddSorcery(this, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CTashasHideousLaughterCard::BeforeExile);
}

bool CTashasHideousLaughterCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;

		CZone* pLibrary = pOpponent->GetZoneById(ZoneId::Library);
		int nTotal = 0;
		while (nTotal < 20 && pLibrary->GetSize() > 0)
		{
			CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
			nTotal += pCard->GetConvertedManaCost();
			CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pOpponent).ApplyTo(pCard);
			if (pCard->GetZoneId() == ZoneId::Library)
				break;
		}
	}
	return true;
}

//____________________________________________________________________________
//
CWishCard::CWishCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wish"), CardType::Sorcery, nID)
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CWishCard::OnCardSelected))
{
	// You may play a card you own from outside the game this turn.
	// Partial: the card (from the sideboard, as Learn) is put into your hand.
	AddSorcery(this, _T("2") RED_MANA_TEXT, &CWishCard::BeforeWish);
}

bool CWishCard::BeforeWish(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetController();
	CZone* pSideboard = pPlayer->GetZoneById(ZoneId::_Sideboard);
	if (!pSideboard)
		return true;

	std::set<CString> names;
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pSideboard->GetSize(); ++i)
	{
		CCard* pCard = pSideboard->GetAt(i);
		if (pCard->GetOwner() != pPlayer)
			continue;
		CString strName = pCard->GetCardName(FALSE);
		if (names.find(strName) != names.end())
			continue;
		names.insert(strName);

		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), (LPCTSTR)strName);
		entries.push_back(entry);
	}
	if (entries.empty())
		return true;

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't take a card");
	entries.push_back(none);
	m_CardSelection.AddSelectionRequest(entries, 1, 1, this, pPlayer);
	return true;
}

void CWishCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || !it->dwContext)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::_Sideboard)
			pCard->Move(pSelectionPlayer->GetZoneById(ZoneId::Hand), pSelectionPlayer, MoveType::Others);
	}
}

//____________________________________________________________________________
//
CYouFindaCursedIdolCard::CYouFindaCursedIdolCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("You Find a Cursed Idol"), CardType::Sorcery, nID)
{
	// Choose one -
	// - Smash It - Destroy target artifact.
	AddMoveSorcery(this, _T("1") GREEN_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), ZoneId::Graveyard, MoveType::Destroy)
		->SetAbilityText(_T("Smash It - Destroy target artifact. Casts"));
	// - Lift the Curse - Destroy target enchantment.
	AddMoveSorcery(this, _T("1") GREEN_MANA_TEXT, new CardTypeComparer(CardType::_Enchantment, false), ZoneId::Graveyard, MoveType::Destroy)
		->SetAbilityText(_T("Lift the Curse - Destroy target enchantment. Casts"));
	// - Steal Its Eyes - Create a Treasure token and venture into the dungeon.
	AddSorcery(this, _T("1") GREEN_MANA_TEXT, &CYouFindaCursedIdolCard::BeforeStealEyes)
		->SetAbilityText(_T("Steal Its Eyes - Create a Treasure token and venture into the dungeon. Casts"));
}

bool CYouFindaCursedIdolCard::BeforeStealEyes(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreateTreasure(GetGame(), pController, 1);
	CDungeonSupport::Venture(pController);
	return true;
}

//____________________________________________________________________________
//
CYouMeetinaTavernCard::CYouMeetinaTavernCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("You Meet in a Tavern"), CardType::Sorcery, nID)
	, m_CreatureFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// Choose one -
	// - Form a Party - Look at the top five cards of your library. You may reveal any number of creature cards from among them and
	//   put them into your hand. Put the rest on the bottom of your library in a random order.
	//   Partial: the rest go to the bottom in the order you choose.
	AddSorcery(this, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, &CYouMeetinaTavernCard::BeforeFormParty)
		->SetAbilityText(_T("Form a Party - Look at the top five cards of your library. Casts"));
	// - Start a Brawl - Creatures you control get +2/+2 until end of turn.
	AddSorcery(this, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, &CYouMeetinaTavernCard::BeforeBrawl)
		->SetAbilityText(_T("Start a Brawl - Creatures you control get +2/+2 until end of turn. Casts"));
}

bool CYouMeetinaTavernCard::BeforeFormParty(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 5, 0, 5, &m_CreatureFilter);
	return true;
}

bool CYouMeetinaTavernCard::BeforeBrawl(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 2, 2);
	return true;
}

//____________________________________________________________________________
//
CBartheGateCard::CBartheGateCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bar the Gate"), CardType::Instant, nID)
{
	// Counter target creature or planeswalker spell. Venture into the dungeon.
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("2") BLUE_MANA_TEXT,
			new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false)));
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBartheGateCard::BeforeCounter));
	AddSpell(cpSpell.GetPointer());
}

bool CBartheGateCard::BeforeCounter(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBullsStrengthCard::CBullsStrengthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bull's Strength"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 and gains trample until end of turn. Untap it.
	AddCreatureInstant(this, _T("1") GREEN_MANA_TEXT, Characteristic::Positive, &CBullsStrengthCard::BeforePump);
}

bool CBullsStrengthCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		PumpCreature(targets.GetAt(i), 2, 2, CreatureKeyword::Trample);
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(FALSE).ApplyTo(targets.GetAt(i));
	}
	return false;
}

//____________________________________________________________________________
//
CBurningHandsCard::CBurningHandsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Burning Hands"), CardType::Instant, nID)
{
	// Burning Hands deals 2 damage to target creature or planeswalker. If that permanent is green, Burning Hands deals 6
	// damage instead.
	AddCreatureOrPlaneswalkerInstant(this, _T("1") RED_MANA_TEXT, &CBurningHandsCard::BeforeDamage);
}

bool CBurningHandsCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		DealDamageToCreatureOrPlaneswalker(this, pCard, (pCard->GetCardType() & CardType::Green).Any() ? 6 : 2);
	}
	return false;
}

//____________________________________________________________________________
//
CChooseYourWeaponCard::CChooseYourWeaponCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Choose Your Weapon"), CardType::Instant, nID)
{
	// Choose one -
	// - Two-Weapon Fighting - Double target creature's power and toughness until end of turn.
	AddCreatureInstant(this, _T("2") GREEN_MANA_TEXT, Characteristic::Positive, &CChooseYourWeaponCard::BeforeDouble)
		->SetAbilityText(_T("Two-Weapon Fighting - Double target creature's power and toughness until end of turn. Casts"));
	// - Archery - This spell deals 5 damage to target creature with flying.
	AddDamageInstant(this, _T("2") GREEN_MANA_TEXT, 5,
		new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false)), FALSE)
		->SetAbilityText(_T("Archery - This spell deals 5 damage to target creature with flying. Casts"));
}

bool CChooseYourWeaponCard::BeforeDouble(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(targets.GetAt(i));
		if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
			DoublePowerToughness(pCreature);
	}
	return false;
}

//____________________________________________________________________________
//
CContactOtherPlaneCard::CContactOtherPlaneCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Contact Other Plane"), CardType::Instant, nID)
{
	// Roll a d20.
	// 1-9 | Draw two cards.
	// 10-19 | Scry 2, then draw two cards.
	// 20 | Scry 3, then draw three cards.
	AddInstant(this, _T("3") BLUE_MANA_TEXT, &CContactOtherPlaneCard::BeforeRoll);
}

bool CContactOtherPlaneCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	if (nRoll >= 20)
	{
		CScryModifier(GetGame(), 3, this).ApplyTo(pController);
		DrawCards(GetGame(), pController, 3);
	}
	else
	{
		if (nRoll >= 10)
			CScryModifier(GetGame(), 2, this).ApplyTo(pController);
		DrawCards(GetGame(), pController, 2);
	}
	return true;
}

//____________________________________________________________________________
//
CCriticalHitCard::CCriticalHitCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Critical Hit"), CardType::Instant, nID)
{
	// Target creature gains double strike until end of turn.
	AddPumpInstant(this, _T("1") RED_MANA_TEXT, 0, 0, CreatureKeyword::DoubleStrike);

	// When you roll a natural 20, return this card from your graveyard to your hand. (as Blood Operative: a trigger of this card
	// in the graveyard, with CDiceSupport::GetLastResult)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(DIE_ROLL_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Graveyard);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCriticalHitCard::SetRollContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCriticalHitCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CCriticalHitCard::SetRollContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	return GetZoneId() == ZoneId::Graveyard && GetOwner() && CDiceSupport::GetLastResult(GetOwner()) == 20;
}

bool CCriticalHitCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, GetOwner()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CDeadlyDisputeCard::CDeadlyDisputeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deadly Dispute"), CardType::Instant, nID)
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false))
{
	// As an additional cost to cast this spell, sacrifice an artifact or creature.
	// Draw two cards and create a Treasure token.
	AddInstant(this, _T("1") BLACK_MANA_TEXT, &CDeadlyDisputeCard::BeforeDraw)->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
}

bool CDeadlyDisputeCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	CreateTreasure(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CDivineSmiteCard::CDivineSmiteCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Divine Smite"), CardType::Instant, nID)
{
	// Target creature or planeswalker an opponent controls phases out. If that permanent is black, exile it instead.
	// (phasing as Teferi, Master of Time: Divine Smite is in PhasingCardNameComparer)
	AddCreatureOrPlaneswalkerInstant(this, _T("1") WHITE_MANA_TEXT, &CDivineSmiteCard::BeforeSmite)
		->GetTargeting()->SetIncludeNonControllerCardsOnly();
}

bool CDivineSmiteCard::BeforeSmite(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		if ((pCard->GetCardType() & CardType::Black).Any())
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
		else
			PhaseOut(pCard, TRUE);
	}
	return false;
}

//____________________________________________________________________________
//
CDragonsFireCard::CDragonsFireCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dragon's Fire"), CardType::Instant, nID)
{
	// Dragon's Fire deals 3 damage to target creature or planeswalker.
	AddCreatureOrPlaneswalkerInstant(this, _T("1") RED_MANA_TEXT, &CDragonsFireCard::BeforeDamage);

	// As an additional cost to cast this spell, you may reveal a Dragon card from your hand or choose a Dragon you control. If
	// you did, Dragon's Fire deals damage equal to the power of that card or creature instead.
	// Partial: the version with a Dragon uses the greatest power among the Dragon cards in your hand and the Dragons you control.
	CTargetSpell* pDragon = AddCreatureOrPlaneswalkerInstant(this, _T("1") RED_MANA_TEXT, &CDragonsFireCard::BeforeDragonDamage);
	pDragon->SetAbilityText(_T("With a Dragon. Casts"));
	pDragon->SetMainSpell(FALSE);
	AddPlayableIf(this, pDragon, &CDragonsFireCard::HasDragon);
}

int CDragonsFireCard::GetDragonPower() const
{
	int nPower = -1;
	if (!GetController())
		return nPower;

	CreatureTypeComparer dragon(CREATURE_TYPE(Dragon), false);
	CZone* pZones[] = { GetController()->GetZoneById(ZoneId::Hand), GetController()->GetZoneById(ZoneId::Battlefield) };
	for (int z = 0; z < 2; ++z)
		for (int i = 0; i < pZones[z]->GetSize(); ++i)
		{
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pZones[z]->GetAt(i));
			if (pCreature && (const CCard*)pCreature != (const CCard*)this && dragon(pCreature) && (int)pCreature->GetPower() > nPower)
				nPower = (int)pCreature->GetPower();
		}
	return nPower;
}

bool CDragonsFireCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, targets.GetAt(i), 3);
	return false;
}

bool CDragonsFireCard::BeforeDragonDamage(CAbilityAction* pAction)
{
	int nPower = GetDragonPower();
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, targets.GetAt(i), nPower >= 0 ? nPower : 3);
	return false;
}

//____________________________________________________________________________
//
CEyesoftheBeholderCard::CEyesoftheBeholderCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Eyes of the Beholder"), CardType::Instant, nID)
{
	// Target creature gets -11/-11 until end of turn.
	AddPumpInstant(this, _T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, -11, -11);
}

//____________________________________________________________________________
//
CFaridehsFireballCard::CFaridehsFireballCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Farideh's Fireball"), CardType::Instant, nID)
{
	// Farideh's Fireball deals 5 damage to target creature or planeswalker. Roll a d20.
	// 1-9 | Farideh's Fireball deals 2 damage to each player.
	// 10-20 | Farideh's Fireball deals 2 damage to each opponent.
	AddCreatureOrPlaneswalkerInstant(this, _T("3") RED_MANA_TEXT RED_MANA_TEXT, &CFaridehsFireballCard::BeforeDamage);
}

bool CFaridehsFireballCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, targets.GetAt(i), 5);

	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (nRoll <= 9 || pPlayer != pController)
			DealDamageToPlayer(this, pPlayer, 2);
	}
	return false;
}

//____________________________________________________________________________
//
CFeignDeathCard::CFeignDeathCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Feign Death"), CardType::Instant, nID)
	, m_pTarget(NULL)
	, m_nTurn(-1)
{
	// Until end of turn, target creature gains "When this creature dies, return it to the battlefield tapped under its owner's
	// control with a +1/+1 counter on it." (as Abnormal Endurance: a trigger of this card in the graveyard)
	AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Positive, &CFeignDeathCard::BeforeGrant);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFeignDeathCard::SetTriggerContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFeignDeathCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CFeignDeathCard::BeforeGrant(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	m_pTarget = pCard;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CFeignDeathCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pTarget && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CFeignDeathCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = m_pTarget;
	m_pTarget = NULL;
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others);
		pModifier.SetTapped(TRUE);
		pModifier.ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(pCard, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CHuntersMarkCard::CHuntersMarkCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hunter's Mark"), CardType::Instant, nID)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Target creature you control gets +1/+1 until end of turn. Then it deals damage equal to its power to target creature or
	// planeswalker you don't control.
	// This spell costs {3} less to cast if it targets a blue permanent you don't control. (a second version for blue targets)
	for (int n = 0; n < 2; ++n)
	{
		CardComparer* pComparer2 = n == 0 ? NewCreatureOrPlaneswalkerComparer()
			: new AndCardComparer(NewCreatureOrPlaneswalkerComparer(), new CardTypeComparer(CardType::Blue, false));
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
				n == 0 ? _T("3") GREEN_MANA_TEXT : GREEN_MANA_TEXT,
				new AnyCreatureComparer, FALSE,
				pComparer2, FALSE, _T("")));
		cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHuntersMarkCard::BeforeFight));
		if (n == 1)
		{
			cpSpell->SetAbilityText(_T("Targeting a blue permanent. Casts"));
			cpSpell->SetMainSpell(FALSE);
		}
		AddSpell(cpSpell.GetPointer());
	}
}

bool CHuntersMarkCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard1);
	if (!pCreature)
		return false;

	PumpCreature(pCreature, 1, 1);
	if (pCard2)
		DealDamageToCreatureOrPlaneswalker(pCreature, pCard2, (int)pCreature->GetPower());
	return false;
}

//____________________________________________________________________________
//
CMordenkainensPolymorphCard::CMordenkainensPolymorphCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mordenkainen's Polymorph"), CardType::Instant, nID)
{
	// Until end of turn, target creature becomes a Dragon with base power and toughness 4/4 and gains flying.
	// Partial: the creature keeps its creature types.
	AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT, Characteristic::Positive, &CMordenkainensPolymorphCard::BeforePolymorph);
}

bool CMordenkainensPolymorphCard::BeforePolymorph(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		SetBasePowerToughness(targets.GetAt(i), 4, 4, TRUE);
		PumpCreature(targets.GetAt(i), 0, 0, CreatureKeyword::Flying);
	}
	return false;
}

//____________________________________________________________________________
//
CPlummetCard::CPlummetCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Plummet"), CardType::Instant, nID)
{
	// Destroy target creature with flying.
	AddMoveInstant(this, _T("1") GREEN_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false)),
		ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CPowerWordKillCard::CPowerWordKillCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Power Word Kill"), CardType::Instant, nID)
{
	// Destroy target non-Angel, non-Demon, non-Devil, non-Dragon creature.
	AddMoveInstant(this, _T("1") BLACK_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer,
			new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE4(Angel, Demon, Devil, Dragon), false))),
		ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CRallyManeuverCard::CRallyManeuverCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rally Maneuver"), CardType::Instant, nID)
{
	// Target creature gets +2/+0 and gains first strike until end of turn. Up to one other target creature gets +0/+2 and gains
	// lifelink until end of turn.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, _T("2") WHITE_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRallyManeuverCard::BeforePump));
	AddSpell(cpSpell.GetPointer());
}

bool CRallyManeuverCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (pCard1)
		PumpCreature(pCard1, 2, 0, CreatureKeyword::FirstStrike);
	if (pCard2 && pCard2 != pCard1)
	{
		PumpCreature(pCard2, 0, 2);
		pCard2->GetCardKeyword()->AddLifelink(TRUE);
	}
	return false;
}

//____________________________________________________________________________
//
CRayofEnfeeblementCard::CRayofEnfeeblementCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ray of Enfeeblement"), CardType::Instant, nID)
{
	// Target creature gets -4/-1 until end of turn. If that creature is white, it gets -4/-4 until end of turn instead.
	AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Negative, &CRayofEnfeeblementCard::BeforeShrink);
}

bool CRayofEnfeeblementCard::BeforeShrink(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PumpCreature(targets.GetAt(i), -4, (targets.GetAt(i)->GetCardType() & CardType::White).Any() ? -4 : -1);
	return false;
}

//____________________________________________________________________________
//
CShockingGraspCard::CShockingGraspCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shocking Grasp"), CardType::Instant, nID)
{
	// Target creature gets -2/-0 until end of turn. Draw a card.
	AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT, Characteristic::Negative, &CShockingGraspCard::BeforeShrink);
}

bool CShockingGraspCard::BeforeShrink(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PumpCreature(targets.GetAt(i), -2, 0);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CSpoilsoftheHuntCard::CSpoilsoftheHuntCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Spoils of the Hunt"), CardType::Instant, nID)
{
	// Target creature you control gets +1/+0 until end of turn for each mana from a Treasure that was spent to cast this spell.
	// Then that creature deals damage equal to its power to target creature an opponent controls.
	// Partial: one version for each number of Treasures (0 to 3) that are sacrificed instead of paying mana.
	LPCTSTR costs[] = { _T("2") GREEN_MANA_TEXT, _T("2"), _T("1"), _T("") };
	for (int n = 0; n < 4; ++n)
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, costs[n],
				new AnyCreatureComparer, FALSE,
				new AnyCreatureComparer, FALSE, _T("")));
		cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpoilsoftheHuntCard::BeforeFight));
		if (n > 0)
		{
			cpSpell->GetCost().AddSacrificeCardCost(n, CCardFilter::GetFilter(_T("Treasures")));
			CString strText;
			strText.Format(_T("With mana from %d Treasure%s. Casts"), n, n > 1 ? _T("s") : _T(""));
			cpSpell->SetAbilityText(strText);
			cpSpell->SetMainSpell(FALSE);
		}
		m_pSpells[n] = cpSpell.GetPointer();
		AddSpell(cpSpell.GetPointer());
	}
}

bool CSpoilsoftheHuntCard::BeforeFight(CAbilityAction* pAction)
{
	int nTreasures = 0;
	for (int n = 0; n < 4; ++n)
		if (m_pSpells[n] == pAction->GetAbility())
			nTreasures = n;

	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard1);
	if (!pCreature)
		return false;

	if (nTreasures > 0)
		PumpCreature(pCreature, nTreasures, 0);
	if (pCard2)
		DealDamageToCreature(pCreature, pCard2, (int)pCreature->GetPower());
	return false;
}

//____________________________________________________________________________
//
CSuddenInsightCard::CSuddenInsightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sudden Insight"), CardType::Instant, nID)
{
	// Draw a card for each different mana value among nonland cards in your graveyard.
	AddInstant(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CSuddenInsightCard::BeforeDraw);
}

bool CSuddenInsightCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::set<int> values;
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (!pGraveyard->GetAt(i)->GetCardType().IsLand())
			values.insert(pGraveyard->GetAt(i)->GetConvertedManaCost());
	if (!values.empty())
		DrawCards(GetGame(), pController, (int)values.size());
	return true;
}

//____________________________________________________________________________
//
CUnexpectedWindfallCard::CUnexpectedWindfallCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unexpected Windfall"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, discard a card.
	// Draw two cards and create two Treasure tokens.
	AddInstant(this, _T("2") RED_MANA_TEXT RED_MANA_TEXT, &CUnexpectedWindfallCard::BeforeDraw)
		->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
}

bool CUnexpectedWindfallCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	CreateTreasure(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CWildShapeCard::CWildShapeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wild Shape"), CardType::Instant, nID)
{
	// Choose one. Until end of turn, target creature you control has that base power and toughness, becomes that creature type,
	// and gains that ability.
	// Partial: the creature keeps its creature types.
	// - 1/3 Turtle with hexproof. - 1/5 Spider with reach. - 3/3 Elephant with trample.
	CTargetSpell* pSpells[3];
	pSpells[0] = AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CWildShapeCard::BeforeTurtle);
	pSpells[0]->SetAbilityText(_T("1/3 Turtle with hexproof. Casts"));
	pSpells[1] = AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CWildShapeCard::BeforeSpider);
	pSpells[1]->SetAbilityText(_T("1/5 Spider with reach. Casts"));
	pSpells[2] = AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CWildShapeCard::BeforeElephant);
	pSpells[2]->SetAbilityText(_T("3/3 Elephant with trample. Casts"));
	for (int i = 0; i < 3; ++i)
		pSpells[i]->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CWildShapeCard::BeforeTurtle(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		SetBasePowerToughness(targets.GetAt(i), 1, 3, TRUE);
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			targets.GetAt(i)->GetCardKeyword()->AddHexproof(TRUE);
	}
	return false;
}

bool CWildShapeCard::BeforeSpider(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		SetBasePowerToughness(targets.GetAt(i), 1, 5, TRUE);
		PumpCreature(targets.GetAt(i), 0, 0, CreatureKeyword::Reach);
	}
	return false;
}

bool CWildShapeCard::BeforeElephant(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		SetBasePowerToughness(targets.GetAt(i), 3, 3, TRUE);
		PumpCreature(targets.GetAt(i), 0, 0, CreatureKeyword::Trample);
	}
	return false;
}

//____________________________________________________________________________
//
CYouCometoaRiverCard::CYouCometoaRiverCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("You Come to a River"), CardType::Instant, nID)
{
	// Choose one -
	// - Fight the Current - Return target nonland permanent to its owner's hand.
	AddMoveInstant(this, _T("1") BLUE_MANA_TEXT, new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
		ZoneId::Hand, MoveType::Others)->SetAbilityText(_T("Fight the Current - Return target nonland permanent to its owner's hand. Casts"));
	// - Find a Crossing - Target creature gets +1/+0 until end of turn and can't be blocked this turn.
	AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT, Characteristic::Positive, &CYouCometoaRiverCard::BeforeCrossing)
		->SetAbilityText(_T("Find a Crossing - Target creature gets +1/+0 until end of turn and can't be blocked this turn. Casts"));
}

bool CYouCometoaRiverCard::BeforeCrossing(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PumpCreature(targets.GetAt(i), 1, 0, CreatureKeyword::Unblockable);
	return false;
}

//____________________________________________________________________________
//
CYouCometotheGnollCampCard::CYouCometotheGnollCampCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("You Come to the Gnoll Camp"), CardType::Instant, nID)
{
	// Choose one -
	// - Intimidate Them - Up to two target creatures can't block this turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") RED_MANA_TEXT, Characteristic::Negative,
		&CYouCometotheGnollCampCard::BeforeIntimidate);
	pSpell->GetTargeting()->SetSubjectCount(0, 2);
	pSpell->SetAbilityText(_T("Intimidate Them - Up to two target creatures can't block this turn. Casts"));
	// - Fend Them Off - Target creature gets +3/+1 until end of turn.
	AddPumpInstant(this, _T("1") RED_MANA_TEXT, 3, 1)->SetAbilityText(_T("Fend Them Off - Target creature gets +3/+1 until end of turn. Casts"));
}

bool CYouCometotheGnollCampCard::BeforeIntimidate(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PumpCreature(targets.GetAt(i), 0, 0, CreatureKeyword::CantBlock);
	return false;
}

//____________________________________________________________________________
//
CYouFindSomePrisonersCard::CYouFindSomePrisonersCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("You Find Some Prisoners"), CardType::Instant, nID)
{
	// Choose one -
	// - Break Their Chains - Destroy target artifact.
	AddMoveInstant(this, _T("1") RED_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false), ZoneId::Graveyard, MoveType::Destroy)
		->SetAbilityText(_T("Break Their Chains - Destroy target artifact. Casts"));
	// - Interrogate Them - Exile the top three cards of target opponent's library. Choose one of them. Until the end of your next
	//   turn, you may play that card, and you may spend mana as though it were mana of any color to cast it.
	// Not implemented: cards can't be played from exile.
}

//____________________________________________________________________________
//
CYouFindtheVillainsLairCard::CYouFindtheVillainsLairCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("You Find the Villains' Lair"), CardType::Instant, nID)
{
	// Choose one -
	// - Foil Their Scheme - Counter target spell.
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, new TrueCardComparer));
	cpSpell->SetAbilityText(_T("Foil Their Scheme - Counter target spell. Casts"));
	AddSpell(cpSpell.GetPointer());
	// - Learn Their Secrets - Draw two cards, then discard two cards.
	AddInstant(this, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CYouFindtheVillainsLairCard::BeforeLoot)
		->SetAbilityText(_T("Learn Their Secrets - Draw two cards, then discard two cards. Casts"));
}

bool CYouFindtheVillainsLairCard::BeforeLoot(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	DiscardCards(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CYouHappenOnaGladeCard::CYouHappenOnaGladeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("You Happen On a Glade"), CardType::Instant, nID)
{
	// Choose one -
	// - Journey On - Search your library for up to two basic land cards, reveal them, put them into your hand, then shuffle.
	AddInstant(this, _T("2") GREEN_MANA_TEXT, &CYouHappenOnaGladeCard::BeforeJourney)
		->SetAbilityText(_T("Journey On - Search your library for up to two basic land cards. Casts"));
	// - Make Camp - Return target permanent card from your graveyard to your hand.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("2") GREEN_MANA_TEXT, Characteristic::Positive,
		&CYouHappenOnaGladeCard::BeforeMakeCamp);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(NewPermanentCardComparer());
	pSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	pSpell->SetAbilityText(_T("Make Camp - Return target permanent card from your graveyard to your hand. Casts"));
}

bool CYouHappenOnaGladeCard::BeforeJourney(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 2, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

bool CYouHappenOnaGladeCard::BeforeMakeCamp(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(targets.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CYouHearSomethingonWatchCard::CYouHearSomethingonWatchCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("You Hear Something on Watch"), CardType::Instant, nID)
{
	// Choose one -
	// - Rouse the Party - Creatures you control get +1/+1 until end of turn.
	AddInstant(this, _T("1") WHITE_MANA_TEXT, &CYouHearSomethingonWatchCard::BeforeRouse)
		->SetAbilityText(_T("Rouse the Party - Creatures you control get +1/+1 until end of turn. Casts"));
	// - Set Off Traps - This spell deals 5 damage to target attacking creature.
	AddDamageInstant(this, _T("1") WHITE_MANA_TEXT, 5, new AttackingCreatureComparer, FALSE)
		->SetAbilityText(_T("Set Off Traps - This spell deals 5 damage to target attacking creature. Casts"));
}

bool CYouHearSomethingonWatchCard::BeforeRouse(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1);
	return true;
}

//____________________________________________________________________________
//
CYoureAmbushedontheRoadCard::CYoureAmbushedontheRoadCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("You're Ambushed on the Road"), CardType::Instant, nID)
{
	// Choose one -
	// - Make a Retreat - Return target creature you control to its owner's hand.
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, WHITE_MANA_TEXT, new AnyCreatureComparer, ZoneId::Hand, MoveType::Others);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	pSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	pSpell->SetAbilityText(_T("Make a Retreat - Return target creature you control to its owner's hand. Casts"));
	// - Stand and Fight - Target creature gets +1/+3 until end of turn.
	AddPumpInstant(this, WHITE_MANA_TEXT, 1, 3)->SetAbilityText(_T("Stand and Fight - Target creature gets +1/+3 until end of turn. Casts"));
}

//____________________________________________________________________________
//
CYouSeeaGuardApproachCard::CYouSeeaGuardApproachCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("You See a Guard Approach"), CardType::Instant, nID)
{
	// Choose one -
	// - Distract the Guard - Tap target creature.
	AddCreatureInstant(this, BLUE_MANA_TEXT, Characteristic::Negative, &CYouSeeaGuardApproachCard::BeforeTap)
		->SetAbilityText(_T("Distract the Guard - Tap target creature. Casts"));
	// - Hide - Target creature you control gains hexproof until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, BLUE_MANA_TEXT, Characteristic::Positive, &CYouSeeaGuardApproachCard::BeforeHide);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	pSpell->SetAbilityText(_T("Hide - Target creature you control gains hexproof until end of turn. Casts"));
}

bool CYouSeeaGuardApproachCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(targets.GetAt(i));
	return false;
}

bool CYouSeeaGuardApproachCard::BeforeHide(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			targets.GetAt(i)->GetCardKeyword()->AddHexproof(TRUE);
	return false;
}

//____________________________________________________________________________
//
CYouSeeaPairofGoblinsCard::CYouSeeaPairofGoblinsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("You See a Pair of Goblins"), CardType::Instant, nID)
{
	// Choose one -
	// - Charge Them - Creatures you control get +2/+0 until end of turn.
	AddInstant(this, _T("2") RED_MANA_TEXT, &CYouSeeaPairofGoblinsCard::BeforeCharge)
		->SetAbilityText(_T("Charge Them - Creatures you control get +2/+0 until end of turn. Casts"));
	// - Befriend Them - Create two 1/1 red Goblin creature tokens.
	AddInstant(this, _T("2") RED_MANA_TEXT, &CYouSeeaPairofGoblinsCard::BeforeBefriend)
		->SetAbilityText(_T("Befriend Them - Create two 1/1 red Goblin creature tokens. Casts"));
}

bool CYouSeeaPairofGoblinsCard::BeforeCharge(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 2, 0);
	return true;
}

bool CYouSeeaPairofGoblinsCard::BeforeBefriend(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Goblin (C)"), 2702, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CArboreaPegasusCard::CArboreaPegasusCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Arborea Pegasus"), CardType::Creature, CREATURE_TYPE(Pegasus), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// When this creature enters, target creature gets +1/+1 and gains flying until end of turn.
	AddEnterTargetTrigger(this, &CArboreaPegasusCard::BeforePump, false, Characteristic::Positive);
}

bool CArboreaPegasusCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard)
		PumpCreature(pCard, 1, 1, CreatureKeyword::Flying);
	return false;
}

//____________________________________________________________________________
//
CBlinkDogCard::CBlinkDogCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blink Dog"), CardType::Creature, CREATURE_TYPE(Dog), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Teleport - {3}{W}: This creature phases out. (Blink Dog is in PhasingCardNameComparer)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") WHITE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Teleport - {3}{W}: This creature phases out. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlinkDogCard::BeforePhase));
	AddAbility(cpAbility.GetPointer());
}

bool CBlinkDogCard::BeforePhase(CAbilityAction* pAction)
{
	PhaseOut(this, TRUE);
	return true;
}

//____________________________________________________________________________
//
CCelestialUnicornCard::CCelestialUnicornCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Celestial Unicorn"), CardType::Creature, CREATURE_TYPE(Unicorn), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// Whenever you gain life, put a +1/+1 counter on this creature. (as Ajani's Pridemate)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCelestialUnicornCard::SetLifeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCelestialUnicornCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CCelestialUnicornCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife;
}

bool CCelestialUnicornCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CCloisterGargoyleCard::CCloisterGargoyleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cloister Gargoyle"), CardType::_ArtifactCreature, CREATURE_TYPE(Gargoyle), nID,
		_T("2") WHITE_MANA_TEXT, Power(0), Life(4))
{
	// When this creature enters, venture into the dungeon.
	AddEnterTrigger(this, &CCloisterGargoyleCard::BeforeVenture);

	// As long as you've completed a dungeon, this creature gets +3/+0 and has flying.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new SourceCompletedDungeonComparer(this)),
			Power(+3), Life(+0), CreatureKeyword::Flying));
	AddAbility(cpAbility.GetPointer());
}

bool CCloisterGargoyleCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDawnbringerClericCard::CDawnbringerClericCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dawnbringer Cleric"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDawnbringerClericCard::OnSelected))
{
	// When this creature enters, choose one -
	// - Cure Wounds - You gain 2 life.
	// - Dispel Magic - Destroy target enchantment.
	// - Gentle Repose - Exile target card from a graveyard.
	// Partial: the mode is chosen as the ability resolves, and the enchantment or the card is chosen then (it isn't targeted).
	AddEnterTrigger(this, &CDawnbringerClericCard::BeforeChoose);
}

bool CDawnbringerClericCard::BeforeChoose(CAbilityAction* pAction)
{
	LPCTSTR modes[] = { _T("Cure Wounds - You gain 2 life"), _T("Dispel Magic - Destroy an enchantment"),
		_T("Gentle Repose - Exile a card from a graveyard") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)(i + 1);
		entry.strText = modes[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), SELECTION_MODE);
	return true;
}

void CDawnbringerClericCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext1 == SELECTION_MODE)
		{
			if (it->dwContext == 1)
			{
				GainLife(this, pSelectionPlayer, 2);
				return;
			}

			// The enchantments on the battlefield or the cards in the graveyards
			std::vector<SelectionEntry> entries;
			for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			{
				CZone* pZone = GetGame()->GetPlayer(ip)->GetZoneById(it->dwContext == 2 ? ZoneId::Battlefield : ZoneId::Graveyard);
				for (int i = 0; i < pZone->GetSize(); ++i)
				{
					CCard* pCard = pZone->GetAt(i);
					if (it->dwContext == 2 && !(pCard->GetCardType() & CardType::_Enchantment).Any())
						continue;
					SelectionEntry entry;
					entry.dwContext = (DWORD)pCard;
					entry.cpAssociatedCard = pCard;
					entry.strText.Format(it->dwContext == 2 ? _T("Destroy %s") : _T("Exile %s"), (LPCTSTR)pCard->GetCardName(TRUE));
					entries.push_back(entry);
				}
			}
			if (!entries.empty())
				m_Selection.AddSelectionRequest(entries, 1, 1, this, pSelectionPlayer,
					it->dwContext == 2 ? SELECTION_ENCHANTMENT : SELECTION_GRAVEYARD);
			return;
		}

		CCard* pCard = (CCard*)it->dwContext;
		if (dwContext1 == SELECTION_ENCHANTMENT && pCard->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy, pSelectionPlayer).ApplyTo(pCard);
		else if (dwContext1 == SELECTION_GRAVEYARD && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		return;
	}
}

//____________________________________________________________________________
//
CDevotedPaladinCard::CDevotedPaladinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Devoted Paladin"), CardType::Creature, CREATURE_TYPE2(Orc, Knight), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Beacon of Hope - When this creature enters, creatures you control get +1/+1 and gain vigilance until end of turn.
	AddEnterTrigger(this, &CDevotedPaladinCard::BeforePump);
}

bool CDevotedPaladinCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1, CreatureKeyword::Vigilance);
	return true;
}

//____________________________________________________________________________
//
CDragonsDiscipleCard::CDragonsDiscipleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dragon's Disciple"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(3))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CDragonsDiscipleCard::OnZoneChanged))
{
	// As this creature enters, you may reveal a Dragon card from your hand. If you do or if you control a Dragon, this creature
	// enters with a +1/+1 counter on it. (as Temple of the Dragon Queen: the Dragon card is revealed automatically)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Dragons you control have ward {1}.
	// Not implemented: ward can't be given to other permanents.
}

void CDragonsDiscipleCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	CreatureTypeComparer dragon(CREATURE_TYPE(Dragon), false);
	CPlayer* pController = GetController();
	CZone* pZones[] = { pController->GetZoneById(ZoneId::Hand), pController->GetZoneById(ZoneId::Battlefield) };
	for (int z = 0; z < 2; ++z)
		for (int i = 0; i < pZones[z]->GetSize(); ++i)
			if (pZones[z]->GetAt(i) != this && dragon(pZones[z]->GetAt(i)))
			{
				AddPlusCounter(this, 1);
				return;
			}
}

//____________________________________________________________________________
//
CDwarfholdChampionCard::CDwarfholdChampionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dwarfhold Champion"), CardType::Creature, CREATURE_TYPE2(Dwarf, Warrior), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
{
	// As long as this creature is equipped, it gets +0/+2.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new EquippedCreatureComparer),
			Power(+0), Life(+2), CreatureKeyword::Null));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CFlumphCard::CFlumphCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Flumph"), CardType::Creature, CREATURE_TYPE(Jellyfish), nID,
		_T("1") WHITE_MANA_TEXT, Power(0), Life(4))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// Whenever this creature is dealt damage, you and target opponent each draw a card.
	// Partial: the opponent isn't targeted (a two-player game).
	AddEnrageTrigger(this, &CFlumphCard::SetDamageContext, &CFlumphCard::BeforeDraw);
}

bool CFlumphCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	return pToCreature == this;
}

bool CFlumphCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pController);
	if (pOpponent)
		DrawCards(GetGame(), pOpponent, 1);
	return true;
}

//____________________________________________________________________________
//
CGloomStalkerCard::CGloomStalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gloom Stalker"), CardType::Creature, CREATURE_TYPE2(Dwarf, Ranger), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// As long as you've completed a dungeon, this creature has double strike.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new SourceCompletedDungeonComparer(this)),
			Power(+0), Life(+0), CreatureKeyword::DoubleStrike));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGuardianofFaithCard::CGuardianofFaithCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Guardian of Faith"), CardType::Creature, CREATURE_TYPE2(Spirit, Knight), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(2))
{
	// Flash. Vigilance
	GetCardKeyword()->AddFlash(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, any number of other target creatures you control phase out. (Guardian of Faith is in
	// PhasingCardNameComparer)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGuardianofFaithCard::BeforePhase, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 20);
}

bool CGuardianofFaithCard::BeforePhase(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetAnyCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PhaseOut(targets.GetAt(i), TRUE);
	return false;
}

//____________________________________________________________________________
//
CHalfElfMonkCard::CHalfElfMonkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Half-Elf Monk"), CardType::Creature, CREATURE_TYPE3(Human, Elf, Monk), nID,
		_T("3") WHITE_MANA_TEXT, Power(1), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Stunning Strike - {1}{W}, {T}: Tap target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHalfElfMonkCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CHalfElfMonkCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(targets.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CIcingdeathFrostTyrantCard::CIcingdeathFrostTyrantCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Icingdeath, Frost Tyrant"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Dragon), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When Icingdeath, Frost Tyrant dies, create Icingdeath, Frost Tongue, a legendary white Equipment artifact token with
	// "Equipped creature gets +2/+0," "Whenever equipped creature attacks, tap target creature defending player controls," and
	// equip {2}. (Tokens2)
	AddDiesTrigger(this, &CIcingdeathFrostTyrantCard::BeforeToken);
}

bool CIcingdeathFrostTyrantCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Icingdeath, Frost Tongue"), 55207, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CIngeniousSmithCard::CIngeniousSmithCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ingenious Smith"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CIngeniousSmithCard::OnCardSelected))
	, m_nTurn(-1)
{
	// When this creature enters, look at the top four cards of your library. You may reveal an artifact card from among them and
	// put it into your hand. Put the rest on the bottom of your library in a random order.
	AddEnterTrigger(this, &CIngeniousSmithCard::BeforeLook);

	// Whenever one or more artifacts you control enter, put a +1/+1 counter on this creature. This ability triggers only once
	// each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CIngeniousSmithCard::SetArtifactContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIngeniousSmithCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CIngeniousSmithCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	int nCount = pLibrary->GetSize() < 4 ? pLibrary->GetSize() : 4;
	if (nCount <= 0)
		return true;

	std::vector<SelectionEntry> entries;
	for (int i = pLibrary->GetSize() - 1; i >= pLibrary->GetSize() - nCount; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (!pCard->GetCardType().IsArtifact())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't put an artifact card into your hand");
	entries.push_back(none);
	m_CardSelection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)nCount);
	return true;
}

void CIngeniousSmithCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CZone* pLibrary = pSelectionPlayer->GetZoneById(ZoneId::Library);
	int nCount = (int)dwContext1;
	if (nCount > pLibrary->GetSize())
		nCount = pLibrary->GetSize();

	CCountedCardContainer looked;
	for (int i = pLibrary->GetSize() - 1; i >= pLibrary->GetSize() - nCount; --i)
		looked.AddCard(pLibrary->GetAt(i), CardPlacement::Top);

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || !it->dwContext)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Library)
			continue;
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		looked.RemoveCard(pCard);
	}
	PutOnBottomRandomly(pSelectionPlayer, looked);
}

bool CIngeniousSmithCard::SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn == m_nTurn)
		return false;
	m_nTurn = nTurn;
	return true;
}

bool CIngeniousSmithCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CKeenEaredSentryCard::CKeenEaredSentryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Keen-Eared Sentry"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// You have hexproof. (as Teyo, the Shieldmage)
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::CantBeTargetedByOpponentsSpells));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::CantBeTargetedByOpponentsAbilities));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Each opponent can't venture into the dungeon more than once each turn. (in the core: CDungeonSupport::Venture checks
	// Keen-Eared Sentry by name)
}

//____________________________________________________________________________
//
CLoyalWarhoundCard::CLoyalWarhoundCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Loyal Warhound"), CardType::Creature, CREATURE_TYPE(Dog), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
	, m_PlainsFilter(_T("a basic Plains card"), _T("basic Plains cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Plains, false)))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, if an opponent controls more lands than you, search your library for a basic Plains card, put it
	// onto the battlefield tapped, then shuffle.
	AddEnterIfTrigger(this, &CLoyalWarhoundCard::SetEnterContext, &CLoyalWarhoundCard::BeforeSearch);
}

bool CLoyalWarhoundCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CPlayer* pController = GetController();
	const CCardFilter* pLands = CCardFilter::GetFilter(_T("lands"));
	int nMine = pLands->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent != pController && pLands->CountIncluded(pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > nMine)
			return true;
	}
	return false;
}

bool CLoyalWarhoundCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_PlainsFilter, TRUE);
	return true;
}

//____________________________________________________________________________
//
CMonkoftheOpenHandCard::CMonkoftheOpenHandCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Monk of the Open Hand"), CardType::Creature, CREATURE_TYPE2(Elf, Monk), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Flurry of Blows - Whenever you cast your second spell each turn, put a +1/+1 counter on this creature.
	AddSecondSpellTrigger(this, &CMonkoftheOpenHandCard::SetSpellContext, &CMonkoftheOpenHandCard::BeforeCounter);
}

bool CMonkoftheOpenHandCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController() && GetController()->GetTurnCastedSpellCount() == 2;
}

bool CMonkoftheOpenHandCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CMoonBlessedClericCard::CMoonBlessedClericCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Moon-Blessed Cleric"), CardType::Creature, CREATURE_TYPE3(Human, Elf, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
	, m_EnchantmentFilter(_T("an enchantment card"), _T("enchantment cards"), new CardTypeComparer(CardType::_Enchantment, false))
{
	// Divine Intervention - When this creature enters, you may search your library for an enchantment card, reveal it, then
	// shuffle and put that card on top.
	AddEnterTrigger(this, &CMoonBlessedClericCard::BeforeSearch, true);
}

bool CMoonBlessedClericCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToTop(GetGame(), pAction->GetController(), &m_EnchantmentFilter);
	return true;
}

//____________________________________________________________________________
//
CNadaarSelflessPaladinCard::CNadaarSelflessPaladinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nadaar, Selfless Paladin"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dragon, Knight), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever Nadaar enters or attacks, venture into the dungeon.
	AddEnterTrigger(this, &CNadaarSelflessPaladinCard::BeforeVenture);
	AddSelfAttackTrigger(this, &CNadaarSelflessPaladinCard::BeforeVenture);

	// Other creatures you control get +1/+1 as long as you've completed a dungeon.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new AnyCreatureComparer, new SourceCompletedDungeonComparer(this)),
			Power(+1), Life(+1), CreatureKeyword::Null));
	cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CNadaarSelflessPaladinCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
COswaldFiddlebenderCard::COswaldFiddlebenderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Oswald Fiddlebender"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Gnome, Artificer), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &COswaldFiddlebenderCard::OnCardSelected))
{
	// Magical Tinkering - {W}, {T}, Sacrifice an artifact: Search your library for an artifact card with mana value equal to 1
	// plus the sacrificed artifact's mana value, put it onto the battlefield, then shuffle. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, WHITE_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("artifacts")));
	cpAbility->SetAbilityText(_T("Magical Tinkering - {W}, {T}, Sacrifice an artifact: Search your library for an artifact card. Activates"));
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COswaldFiddlebenderCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool COswaldFiddlebenderCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	int nValue = 1 + ((pSacrificed && pSacrificed->GetSize() > 0) ? pSacrificed->GetAt(0)->GetConvertedManaCost() : 0);

	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pLibrary->GetSize(); ++i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (!pCard->GetCardType().IsArtifact() || pCard->GetConvertedManaCost() != nValue)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s onto the battlefield"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	if (entries.empty())
	{
		pLibrary->Shuffle();
		return true;
	}

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't find an artifact card");
	entries.push_back(none);
	m_CardSelection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void COswaldFiddlebenderCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || !it->dwContext)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
	pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
}

//____________________________________________________________________________
//
CPlanarAllyCard::CPlanarAllyCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Planar Ally"), CardType::Creature, CREATURE_TYPE(Angel), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Whenever this creature attacks, venture into the dungeon.
	AddSelfAttackTrigger(this, &CPlanarAllyCard::BeforeVenture);
}

bool CPlanarAllyCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPriestofAncientLoreCard::CPriestofAncientLoreCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Priest of Ancient Lore"), CardType::Creature, CREATURE_TYPE2(Dwarf, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, you gain 1 life and draw a card.
	AddEnterTrigger(this, &CPriestofAncientLoreCard::BeforeDraw);
}

bool CPriestofAncientLoreCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	GainLife(this, pController, 1);
	DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CRangersHawkCard::CRangersHawkCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Ranger's Hawk"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
	, m_OtherCreatureFilter(_T("another untapped creature you control"), _T("other untapped creatures you control"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {3}, {T}, Tap another untapped creature you control: Venture into the dungeon. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddTapCardCost(1, &m_OtherCreatureFilter);
	cpAbility->SetAbilityText(_T("{3}, {T}, Tap another untapped creature you control: Venture into the dungeon. Activates"));
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRangersHawkCard::BeforeVenture));
	AddAbility(cpAbility.GetPointer());
}

bool CRangersHawkCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSteadfastPaladinCard::CSteadfastPaladinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Steadfast Paladin"), CardType::Creature, CREATURE_TYPE2(Dwarf, Knight), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CVeteranDungeoneerCard::CVeteranDungeoneerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Veteran Dungeoneer"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, venture into the dungeon.
	AddEnterTrigger(this, &CVeteranDungeoneerCard::BeforeVenture);
}

bool CVeteranDungeoneerCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CWhiteDragonCard::CWhiteDragonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("White Dragon"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Cold Breath - When this creature enters, tap target creature an opponent controls. That creature doesn't untap during its
	// controller's next untap step.
	AddEnterTargetTrigger(this, &CWhiteDragonCard::BeforeTap, false, Characteristic::Negative)->SetIncludeNonControllerCardsOnly();
}

bool CWhiteDragonCard::BeforeTap(CAbilityAction* pAction)
{
	TapAndSkipUntap(pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBuletteCard::CBuletteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bulette"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// At the beginning of your end step, if a creature died this turn, put a +1/+1 counter on this creature.
	AddStepTrigger(this, NodeId::EndStep, false, &CBuletteCard::SetDiedContext, &CBuletteCard::BeforeCounter);
}

bool CBuletteCard::SetDiedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetCertainTypeDiedCount(CardType::Creature) > 0;
}

bool CBuletteCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CCircleofDreamsDruidCard::CCircleofDreamsDruidCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Circle of Dreams Druid"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(1))
{
	// {T}: Add {G} for each creature you control. (the mana is added in its resolution, as Nyx Lotus)
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Add {G} for each creature you control"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCircleofDreamsDruidCard::BeforeMana));
	AddAbility(cpAbility.GetPointer());
}

bool CCircleofDreamsDruidCard::BeforeMana(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCreatures = CountCreatures(GetGame(), pController);
	CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(GREEN_MANA_TEXT));
	for (int i = 0; i < nCreatures; ++i)
		pModifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CCircleoftheMoonDruidCard::CCircleoftheMoonDruidCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Circle of the Moon Druid"), CardType::Creature, CREATURE_TYPE3(Human, Elf, Druid), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(4))
{
	// Bear Form - During your turn, this creature is a Bear with base power and toughness 4/2.
	// Partial: at the beginning of your upkeep (or when it enters during your turn) it gets base power and toughness 4/2 until end
	// of turn; it keeps its creature types.
	AddStepTrigger<CCircleoftheMoonDruidCard>(this, NodeId::UpkeepStep, false, NULL, &CCircleoftheMoonDruidCard::BeforeBearForm);
	AddEnterIfTrigger(this, &CCircleoftheMoonDruidCard::SetEnterContext, &CCircleoftheMoonDruidCard::BeforeBearForm);
}

bool CCircleoftheMoonDruidCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetGame()->GetActivePlayer() == GetController();
}

bool CCircleoftheMoonDruidCard::BeforeBearForm(CAbilityAction* pAction)
{
	SetBasePowerToughness(this, 4, 2, TRUE);
	return true;
}

//____________________________________________________________________________
//
CDireWolfProwlerCard::CDireWolfProwlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dire Wolf Prowler"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// {1}{G}: This creature gets +2/+2 and gains haste until end of turn. Activate only once each turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("{1}{G}: +2/+2 and haste until end of turn. Activates"));
	cpAbility->SetMaxTurnUsageCount(1);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDireWolfProwlerCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CDireWolfProwlerCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 2, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CElturgardRangerCard::CElturgardRangerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elturgard Ranger"), CardType::Creature, CREATURE_TYPE3(Human, Elf, Ranger), nID,
		_T("4") GREEN_MANA_TEXT, Power(4), Life(1))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, create a 2/2 green Wolf creature token.
	AddEnterTrigger(this, &CElturgardRangerCard::BeforeWolf);
}

bool CElturgardRangerCard::BeforeWolf(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Wolf (L)"), 55082, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFroghemothCard::CFroghemothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Froghemoth"), CardType::Creature, CREATURE_TYPE2(Frog, Horror), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CFroghemothCard::OnCardsSelected))
{
	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature deals combat damage to a player, exile up to that many target cards from their graveyard. Put a
	// +1/+1 counter on this creature for each creature card exiled this way. You gain 1 life for each noncreature card exiled this
	// way. (as Gishath: the damage and the player in the context)
	// Partial: the cards are chosen as the ability resolves (they aren't targeted).
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFroghemothCard::SetDamageContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CFroghemothCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CFroghemothCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)(-(int)damage.m_nLifeDelta);
	triggerContext.nValue2 = (DWORD)pPlayer;
	return pPlayer != NULL;
}

bool CFroghemothCard::BeforeExile(TriggeredAbility::TriggeredActionType* pAction)
{
	int nMax = (int)pAction->GetTriggerContext().nValue1;
	CPlayer* pPlayer = (CPlayer*)pAction->GetTriggerContext().nValue2;
	if (!pPlayer || nMax <= 0)
		return true;

	std::vector<SelectionEntry> entries;
	CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile %s"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_CardSelection.AddSelectionRequest(entries, 0, nMax < (int)entries.size() ? nMax : (int)entries.size(), this, pAction->GetController());
	return true;
}

void CFroghemothCard::OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nCreatures = 0;
	int nOthers = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		BOOL bCreature = pCard->GetCardType().IsCreature();
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (bCreature)
			++nCreatures;
		else
			++nOthers;
	}
	if (nCreatures > 0 && GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, nCreatures);
	if (nOthers > 0)
		GainLife(this, pSelectionPlayer, nOthers);
}

//____________________________________________________________________________
//
CGnollHunterCard::CGnollHunterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gnoll Hunter"), CardType::Creature, CREATURE_TYPE(Gnoll), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Pack tactics - Whenever this creature attacks, if you attacked with creatures with total power 6 or greater this combat, put
	// a +1/+1 counter on this creature.
	AddSelfAttackTrigger(this, &CGnollHunterCard::BeforeCounter);
}

bool CGnollHunterCard::BeforeCounter(CAbilityAction* pAction)
{
	if (TotalAttackingPower(pAction->GetController()) >= 6 && GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CGreenDragonCard::CGreenDragonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Green Dragon"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
	, m_nPoisonTurn(-1)
{
	// Poison Breath - When this creature enters, until end of turn, whenever a creature an opponent controls is dealt damage,
	// destroy it.
	// Partial: the delayed effect is a trigger of this creature (it ends if the creature leaves the battlefield).
	AddEnterTrigger(this, &CGreenDragonCard::BeforePoison);
	AddEnrageTrigger(this, &CGreenDragonCard::SetDamageContext, &CGreenDragonCard::BeforeDestroy);
}

bool CGreenDragonCard::BeforePoison(CAbilityAction* pAction)
{
	m_nPoisonTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CGreenDragonCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	if (!pToCreature || GetGame()->GetGameTurnNumber() != m_nPoisonTurn || pToCreature->GetController() == GetController())
		return false;
	triggerContext.nValue1 = (DWORD)pToCreature;
	return true;
}

bool CGreenDragonCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	DestroyPermanent(pCard, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHillGiantHerdgorgerCard::CHillGiantHerdgorgerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hill Giant Herdgorger"), CardType::Creature, CREATURE_TYPE(Giant), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(6))
{
	// When this creature enters, you gain 3 life.
	AddEnterTrigger(this, &CHillGiantHerdgorgerCard::BeforeGainLife);
}

bool CHillGiantHerdgorgerCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CInspiringBardCard::CInspiringBardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Inspiring Bard"), CardType::Creature, CREATURE_TYPE2(Elf, Bard), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInspiringBardCard::OnSelected))
{
	// When this creature enters, choose one -
	// - Bardic Inspiration - Target creature gets +2/+2 until end of turn.
	// - Song of Rest - You gain 3 life.
	// Partial: the mode and the creature are chosen as the ability resolves (the creature isn't targeted).
	AddEnterTrigger(this, &CInspiringBardCard::BeforeChoose);
}

bool CInspiringBardCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<SelectionEntry> entries;
	SelectionEntry life;
	life.dwContext = 0;
	life.strText = _T("Song of Rest - You gain 3 life");
	entries.push_back(life);

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (!pCard->GetCardType().IsCreature())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Bardic Inspiration - %s gets +2/+2"), (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CInspiringBardCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (!it->dwContext)
			GainLife(this, pSelectionPlayer, 3);
		else
			PumpCreature((CCard*)it->dwContext, 2, 2);
		return;
	}
}

//____________________________________________________________________________
//
CIntrepidOutlanderCard::CIntrepidOutlanderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Intrepid Outlander"), CardType::Creature, CREATURE_TYPE2(Orc, Ranger), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Pack tactics - Whenever this creature attacks, if you attacked with creatures with total power 6 or greater this combat,
	// venture into the dungeon.
	AddSelfAttackTrigger(this, &CIntrepidOutlanderCard::BeforeVenture);
}

bool CIntrepidOutlanderCard::BeforeVenture(CAbilityAction* pAction)
{
	if (TotalAttackingPower(pAction->GetController()) >= 6)
		CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLoathsomeTrollCard::CLoathsomeTrollCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Loathsome Troll"), CardType::Creature, CREATURE_TYPE(Troll), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(2))
{
	// {3}{G}: Roll a d20. Activate only if this card is in your graveyard.
	// 1-9 | Put this card on top of your library.
	// 10-19 | Return this card to your hand.
	// 20 | Return this card to the battlefield tapped.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") GREEN_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetAbilityText(_T("{3}{G}: Roll a d20 (from your graveyard). Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLoathsomeTrollCard::BeforeRoll));
	AddAbility(cpAbility.GetPointer());
}

bool CLoathsomeTrollCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	if (GetZoneId() != ZoneId::Graveyard)
		return true;

	if (nRoll <= 9)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pController).ApplyTo(this);
	else if (nRoll <= 19)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(this);
	else
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController);
		pModifier.SetTapped(TRUE);
		pModifier.ApplyTo(this);
	}
	return true;
}

//____________________________________________________________________________
//
CLurkingRoperCard::CLurkingRoperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lurking Roper"), CardType::Creature, CREATURE_TYPE(Horror), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(5))
{
	// This creature doesn't untap during your untap step.
	GetCardKeyword()->AddNoUntapInUntapPhase();

	// Whenever you gain life, untap this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLurkingRoperCard::SetLifeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLurkingRoperCard::BeforeUntap));
	AddAbility(cpAbility.GetPointer());
}

bool CLurkingRoperCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife;
}

bool CLurkingRoperCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CNeverwinterDryadCard::CNeverwinterDryadCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Neverwinter Dryad"), CardType::Creature, CREATURE_TYPE(Dryad), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
	, m_ForestFilter(_T("a basic Forest card"), _T("basic Forest cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Forest, false)))
{
	// {2}, Sacrifice this creature: Search your library for a basic Forest card, put it onto the battlefield tapped, then shuffle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("{2}, Sacrifice this creature: Search your library for a basic Forest card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNeverwinterDryadCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CNeverwinterDryadCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_ForestFilter, TRUE);
	return true;
}

//____________________________________________________________________________
//
COchreJellyCard::COchreJellyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ochre Jelly"), CardType::Creature, CREATURE_TYPE(Ooze), nID,
		GREEN_MANA_TEXT, Power(0), Life(0))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &COchreJellyCard::OnZoneChanged))
	, m_nX(0)
	, m_nCounters(0)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// {X}{G}. This creature enters with X +1/+1 counters on it. (as Ivy Elemental)
	AddPlayableIf(this, GetSpells().GetAt(0), &COchreJellyCard::Never);

	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(this, AbilityType::Creature, GREEN_MANA_TEXT));
	cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COchreJellyCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());

	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Split - When this creature dies, if it had two or more +1/+1 counters on it, create a token that's a copy of it at the
	// beginning of the next end step. The token enters with half that many +1/+1 counters on it, rounded down.
	// Partial: the token is created when the ability resolves (not at the next end step). The counters are remembered while it
	// is on the battlefield, as The Ozolith.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COchreJellyCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}
	AddDiesTrigger(this, &COchreJellyCard::BeforeSplit);
}

bool COchreJellyCard::BeforeResolution(CAbilityAction* pAction)
{
	m_nX = GetX(pAction);
	return true;
}

void COchreJellyCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;

	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield)
	{
		m_nCounters = 0;
		if (moveType == MoveType::Cast && m_nX > 0)
			CCardCounterModifier(_T("+1/+1"), m_nX).ApplyTo(this);
		m_nX = 0;
	}
}

bool COchreJellyCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (pFromCard == this && GetZoneId() == ZoneId::Battlefield && CString(name) == _T("+1/+1"))
		m_nCounters = n_value;
	return false;
}

bool COchreJellyCard::BeforeSplit(CAbilityAction* pAction)
{
	int nCounters = m_nCounters;
	m_nCounters = 0;
	if (nCounters < 2 || GetZoneId() != ZoneId::Graveyard)
		return true;

	CCountedCardContainer tokens;
	CCardCopyModifier(GetGame(), this, NULL, NULL, &tokens).ApplyTo(this);
	for (int i = 0; i < tokens.GetSize(); ++i)
		AddPlusCounter(tokens.GetAt(i), nCounters / 2);
	return true;
}

//____________________________________________________________________________
//
COldGnawboneCard::COldGnawboneCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Old Gnawbone"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Dragon), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(7))
{
	// Whenever a creature you control deals combat damage to a player, create that many Treasure tokens.
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COldGnawboneCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COldGnawboneCard::BeforeTreasures));
	AddAbility(cpAbility.GetPointer());
}

bool COldGnawboneCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (!pFromCard || !pToPlayer || !pFromCard->GetCardType().IsCreature())
		return false;
	triggerContext.nValue1 = (DWORD)(-(int)damage.m_nLifeDelta);
	return true;
}

bool COldGnawboneCard::BeforeTreasures(CAbilityAction* pAction)
{
	int nCount = GetTriggerValue1(pAction);
	if (nCount > 0)
		CreateTreasure(GetGame(), pAction->GetController(), nCount);
	return true;
}

//____________________________________________________________________________
//
COwlbearCard::COwlbearCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Owlbear"), CardType::Creature, CREATURE_TYPE2(Bird, Bear), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Keen Senses - When this creature enters, draw a card.
	AddEnterTrigger(this, &COwlbearCard::BeforeDraw);
}

bool COwlbearCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CProsperousInnkeeperCard::CProsperousInnkeeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Prosperous Innkeeper"), CardType::Creature, CREATURE_TYPE2(Halfling, Citizen), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, create a Treasure token.
	AddEnterTrigger(this, &CProsperousInnkeeperCard::BeforeTreasure);

	// Whenever another creature you control enters, you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CProsperousInnkeeperCard::BeforeGainLife));
	AddAbility(cpAbility.GetPointer());
}

bool CProsperousInnkeeperCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CProsperousInnkeeperCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CPurpleWormCard::CPurpleWormCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Purple Worm"), CardType::Creature, CREATURE_TYPE(Worm), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(8), Life(7))
	, m_Ward(this)
{
	// This spell costs {2} less to cast if a creature died this turn. (a second spell, as Academy Journeymage)
	AddPlayableIf(this, GetSpells().GetAt(0), &CPurpleWormCard::NoCreatureDied);
	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, TRUE));
	cpSpell->SetMainSpell(FALSE);
	AddPlayableIf(this, cpSpell.GetPointer(), &CPurpleWormCard::CreatureDied);
	AddSpell(cpSpell.GetPointer());

	// Ward {2}
	m_Ward.SetManaCost(_T("2"));
}

//____________________________________________________________________________
//
CScaledHerbalistCard::CScaledHerbalistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scaled Herbalist"), CardType::Creature, CREATURE_TYPE2(Lizard, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
{
	// {T}: You may put a land card from your hand onto the battlefield.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("{T}: You may put a land card from your hand onto the battlefield. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CScaledHerbalistCard::BeforeLand));
	AddAbility(cpAbility.GetPointer());
}

bool CScaledHerbalistCard::BeforeLand(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("lands")),
		ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CSylvanShepherdCard::CSylvanShepherdCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sylvan Shepherd"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature attacks, roll a d20. 1-9 | You gain 1 life. 10-19 | You gain 2 life. 20 | You gain 5 life.
	AddSelfAttackTrigger(this, &CSylvanShepherdCard::BeforeRoll);
}

bool CSylvanShepherdCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	GainLife(this, pController, nRoll >= 20 ? 5 : (nRoll >= 10 ? 2 : 1));
	return true;
}

//____________________________________________________________________________
//
CTheTarrasqueCard::CTheTarrasqueCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("The Tarrasque"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Dinosaur), nID,
		_T("6") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(10), Life(10))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CTheTarrasqueCard::OnZoneChanged))
	, m_Ward(this)
{
	// The Tarrasque has haste and ward {10} as long as it was cast.
	// Partial: it always has ward {10}; the haste is given when it enters cast.
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
	m_Ward.SetManaCost(_T("10"));

	// Whenever The Tarrasque attacks, it fights target creature defending player controls.
	AddSelfAttackTargetTrigger(this, &CTheTarrasqueCard::BeforeFight, Characteristic::Negative)->SetIncludeNonControllerCardsOnly();
}

void CTheTarrasqueCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield && moveType == MoveType::Cast)
		GetCreatureKeyword()->AddHaste(FALSE);
}

bool CTheTarrasqueCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && GetZoneId() == ZoneId::Battlefield)
		Fight(this, pCard);
	return false;
}

//____________________________________________________________________________
//
CUnderdarkBasiliskCard::CUnderdarkBasiliskCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Underdark Basilisk"), CardType::Creature, CREATURE_TYPE(Basilisk), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(2))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);
}

//____________________________________________________________________________
//
CVarisSilverymoonRangerCard::CVarisSilverymoonRangerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Varis, Silverymoon Ranger"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Human, Elf, Ranger), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Ward(this)
	, m_nTurn(-1)
{
	// Reach, ward {1}
	GetCreatureKeyword()->AddReach(FALSE);
	m_Ward.SetManaCost(_T("1"));

	// Whenever you cast a creature or planeswalker spell, venture into the dungeon. This ability triggers only once each turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVarisSilverymoonRangerCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVarisSilverymoonRangerCard::BeforeVenture));
		AddAbility(cpAbility.GetPointer());
	}
	// Whenever you complete a dungeon, create a 2/2 green Wolf creature token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetTriggerIndex(DUNGEON_COMPLETED_TRIGGER_ID);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVarisSilverymoonRangerCard::BeforeWolf));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CVarisSilverymoonRangerCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn == m_nTurn)
		return false;
	m_nTurn = nTurn;
	return true;
}

bool CVarisSilverymoonRangerCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

bool CVarisSilverymoonRangerCard::BeforeWolf(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Wolf (L)"), 55082, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CWanderingTroubadourCard::CWanderingTroubadourCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wandering Troubadour"), CardType::Creature, CREATURE_TYPE2(Dragon, Bard), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(2))
	, m_nLandTurn(-1)
{
	// At the beginning of your end step, if you had a land enter the battlefield under your control this turn, venture into the
	// dungeon. (the lands are recorded while this creature is on the battlefield, without the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("lands")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWanderingTroubadourCard::SetLandContext));
		AddAbility(cpAbility.GetPointer());
	}
	AddStepTrigger(this, NodeId::EndStep, false, &CWanderingTroubadourCard::SetEndStepContext, &CWanderingTroubadourCard::BeforeVenture);
}

bool CWanderingTroubadourCard::SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nLandTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CWanderingTroubadourCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nLandTurn == GetGame()->GetGameTurnNumber();
}

bool CWanderingTroubadourCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CWerewolfPackLeaderCard::CWerewolfPackLeaderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Werewolf Pack Leader"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Pack tactics - Whenever this creature attacks, if you attacked with creatures with total power 6 or greater this combat,
	// draw a card.
	AddSelfAttackTrigger(this, &CWerewolfPackLeaderCard::BeforeDraw);

	// {3}{G}: Until end of turn, this creature has base power and toughness 5/3, gains trample, and isn't a Human.
	// Partial: it stays a Human.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("{3}{G}: Base power and toughness 5/3 and trample until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWerewolfPackLeaderCard::BeforeTransform));
	AddAbility(cpAbility.GetPointer());
}

bool CWerewolfPackLeaderCard::BeforeDraw(CAbilityAction* pAction)
{
	if (TotalAttackingPower(pAction->GetController()) >= 6)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CWerewolfPackLeaderCard::BeforeTransform(CAbilityAction* pAction)
{
	SetBasePowerToughness(this, 5, 3, TRUE);
	PumpCreature(this, 0, 0, CreatureKeyword::Trample);
	return true;
}

//____________________________________________________________________________
//
CArmoryVeteranCard::CArmoryVeteranCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Armory Veteran"), CardType::Creature, CREATURE_TYPE2(Orc, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// As long as this creature is equipped, it has menace.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new EquippedCreatureComparer),
			Power(+0), Life(+0), CreatureKeyword::CantBeBlockedBy1));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBattleCryGoblinCard::CBattleCryGoblinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Battle Cry Goblin"), CardType::Creature, CREATURE_TYPE(Goblin), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// {1}{R}: Goblins you control get +1/+0 and gain haste until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") RED_MANA_TEXT));
	cpAbility->SetAbilityText(_T("{1}{R}: Goblins you control get +1/+0 and gain haste until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBattleCryGoblinCard::BeforePump));
	AddAbility(cpAbility.GetPointer());

	// Pack tactics - Whenever this creature attacks, if you attacked with creatures with total power 6 or greater this combat,
	// create a 1/1 red Goblin creature token that's tapped and attacking.
	// Partial: the token is created tapped, but not attacking.
	AddSelfAttackTrigger(this, &CBattleCryGoblinCard::BeforeGoblin);
}

bool CBattleCryGoblinCard::BeforePump(CAbilityAction* pAction)
{
	CreatureTypeComparer goblin(CREATURE_TYPE(Goblin), false);
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer goblins;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature() && goblin(pBattlefield->GetAt(i)))
			goblins.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < goblins.GetSize(); ++i)
		PumpCreature(goblins.GetAt(i), 1, 0, CreatureKeyword::Haste);
	return true;
}

bool CBattleCryGoblinCard::BeforeGoblin(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (TotalAttackingPower(pController) < 6)
		return true;

	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Goblin (C)"), 2702, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	for (int i = 0; i < tokens.GetSize(); ++i)
		CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CBrazenDwarfCard::CBrazenDwarfCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brazen Dwarf"), CardType::Creature, CREATURE_TYPE2(Dwarf, Shaman), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// Whenever you roll one or more dice, this creature deals 1 damage to each opponent.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(DIE_ROLL_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrazenDwarfCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CBrazenDwarfCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			DealDamageToPlayer(this, GetGame()->GetPlayer(ip), 1);
	return true;
}

//____________________________________________________________________________
//
CEarthCultElementalCard::CEarthCultElementalCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Earth-Cult Elemental"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(6), Life(6))
	, m_PermanentFilter(_T("a permanent"), _T("permanents"), new TrueCardComparer)
{
	// Siege Monster - When this creature enters, roll a d20.
	// 1-9 | Each player sacrifices a permanent of their choice.
	// 10-19 | Each opponent sacrifices a permanent of their choice.
	// 20 | Each opponent sacrifices two permanents of their choice.
	AddEnterTrigger(this, &CEarthCultElementalCard::BeforeRoll);
}

bool CEarthCultElementalCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pController && nRoll >= 10)
			continue;
		int nCount = nRoll >= 20 ? 2 : 1;
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, nCount, nCount, &m_PermanentFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	}
	return true;
}

//____________________________________________________________________________
//
CFlameskullCard::CFlameskullCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Flameskull"), CardType::Creature, CREATURE_TYPE(Skeleton), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(1))
{
	// This creature can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// Rejuvenation - When this creature dies, exile it. If you do, exile the top card of your library. Until the end of your next
	// turn, you may play one of those cards.
	// Not implemented: cards can't be played from exile.
}

//____________________________________________________________________________
//
CGoblinJavelineerCard::CGoblinJavelineerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goblin Javelineer"), CardType::Creature, CREATURE_TYPE2(Goblin, Warrior), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature becomes blocked, it deals 1 damage to target creature blocking it.
	// Partial: the damage is dealt to the creature that blocked it (it isn't targeted).
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback, &CWhenSelfAttackedBlocked::SetBlockedEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGoblinJavelineerCard::SetBlockedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoblinJavelineerCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CGoblinJavelineerCard::SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature1, CCreatureCard* pCreature2, int nValue1, int nValue2) const
{
	CCreatureCard* pBlocker = pCreature1 != this ? pCreature1 : pCreature2;
	if (!pBlocker || pBlocker == this)
		return false;
	triggerContext.nValue1 = (DWORD)pBlocker;
	return true;
}

bool CGoblinJavelineerCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreature(this, (CCard*)GetTriggerValue1(pAction), 1);
	return true;
}

//____________________________________________________________________________
//
CHoardingOgreCard::CHoardingOgreCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hoarding Ogre"), CardType::Creature, CREATURE_TYPE(Ogre), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(3))
{
	// Whenever this creature attacks, roll a d20. 1-9 | One Treasure. 10-19 | Two Treasures. 20 | Three Treasures.
	AddSelfAttackTrigger(this, &CHoardingOgreCard::BeforeRoll);
}

bool CHoardingOgreCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	CreateTreasure(GetGame(), pController, nRoll >= 20 ? 3 : (nRoll >= 10 ? 2 : 1));
	return true;
}

//____________________________________________________________________________
//
CHobgoblinBanditLordCard::CHobgoblinBanditLordCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hobgoblin Bandit Lord"), CardType::Creature, CREATURE_TYPE2(Goblin, Rogue), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, Power(2), Life(3))
	, m_nTurn(-1)
	, m_nGoblins(0)
{
	// Other Goblins you control get +1/+1.
	AddOtherTypeLord(this, CREATURE_TYPE(Goblin), 1, CreatureKeyword::Null);

	// (the Goblins that enter under your control are counted while this creature is on the battlefield, without the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Goblin), false)));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHobgoblinBanditLordCard::SetGoblinContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {R}, {T}: This creature deals damage equal to the number of Goblins that entered the battlefield under your control this
	// turn to any target.
	// Partial: only the Goblins that entered while this creature was on the battlefield (including itself) are counted.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHobgoblinBanditLordCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

int CHobgoblinBanditLordCard::GetGoblinsThisTurn() const
{
	return m_nTurn == GetGame()->GetGameTurnNumber() ? m_nGoblins : 0;
}

bool CHobgoblinBanditLordCard::SetGoblinContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn != m_nTurn)
	{
		m_nTurn = nTurn;
		m_nGoblins = 0;
	}
	++m_nGoblins;
	return false;
}

bool CHobgoblinBanditLordCard::BeforeDamage(CAbilityAction* pAction)
{
	int nDamage = GetGoblinsThisTurn();
	if (nDamage > 0)
		DealDamageToAnyTarget(this, pAction, nDamage);
	return false;
}

//____________________________________________________________________________
//
CHobgoblinCaptainCard::CHobgoblinCaptainCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hobgoblin Captain"), CardType::Creature, CREATURE_TYPE2(Goblin, Barbarian), nID,
		_T("1") RED_MANA_TEXT, Power(3), Life(1))
{
	// Pack tactics - Whenever this creature attacks, if you attacked with creatures with total power 6 or greater this combat,
	// this creature gains first strike until end of turn.
	AddSelfAttackTrigger(this, &CHobgoblinCaptainCard::BeforeFirstStrike);
}

bool CHobgoblinCaptainCard::BeforeFirstStrike(CAbilityAction* pAction)
{
	if (TotalAttackingPower(pAction->GetController()) >= 6)
		PumpCreature(this, 0, 0, CreatureKeyword::FirstStrike);
	return true;
}

//____________________________________________________________________________
//
CHulkingBugbearCard::CHulkingBugbearCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hulking Bugbear"), CardType::Creature, CREATURE_TYPE(Goblin), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);
}

//____________________________________________________________________________
//
CInfernooftheStarMountsCard::CInfernooftheStarMountsCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Inferno of the Star Mounts"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Dragon), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(6), Life(6))
{
	// This spell can't be countered. Flying, haste
	GetCardKeyword()->AddCantBeCountered(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// {R}: Inferno of the Star Mounts gets +1/+0 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, RED_MANA_TEXT));
	cpAbility->SetAbilityText(_T("{R}: +1/+0 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInfernooftheStarMountsCard::BeforePump));
	AddAbility(cpAbility.GetPointer());

	// When its power becomes 20 this way, it deals 20 damage to any target. (a reflexive trigger, fired by the pump)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpTrigger(::CreateObject<TriggeredAbility>(this));
	cpTrigger->GetTrigger().SetTriggerIndex(INFERNO_TRIGGER_ID);
	cpTrigger->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpTrigger->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpTrigger->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpTrigger->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpTrigger->GetTargeting().GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	cpTrigger->GetTargeting().SetIncludePlayers(TRUE);
	cpTrigger->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpTrigger->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInfernooftheStarMountsCard::BeforeDamage));
	AddAbility(cpTrigger.GetPointer());
}

bool CInfernooftheStarMountsCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	int nBefore = (int)GetPower();
	PumpCreature(this, 1, 0);
	if (nBefore < 20 && (int)GetPower() == 20)
	{
		CSpecialEffectModifier pTrigger(this, INFERNO_TRIGGER_ID);
		pTrigger.ApplyTo(this);
	}
	return true;
}

bool CInfernooftheStarMountsCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 20);
	return false;
}

//____________________________________________________________________________
//
CJadedSellSwordCard::CJadedSellSwordCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jaded Sell-Sword"), CardType::Creature, CREATURE_TYPE2(Dragon, Warrior), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
	, m_bTreasure(FALSE)
{
	// When this creature enters, if mana from a Treasure was spent to cast it, it gains first strike and haste until end of turn.
	// (the version of the spell that sacrifices a Treasure instead of paying {R}, as Devour Intellect)
	GetSpells().GetAt(0)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJadedSellSwordCard::BeforeNormal));
	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("3"), TRUE));
	cpSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("Treasures")));
	cpSpell->SetAbilityText(_T("Casts with mana from a Treasure"));
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJadedSellSwordCard::BeforeTreasure));
	AddSpell(cpSpell.GetPointer());

	AddEnterIfTrigger(this, &CJadedSellSwordCard::SetEnterContext, &CJadedSellSwordCard::BeforeHaste);
}

bool CJadedSellSwordCard::BeforeNormal(CAbilityAction* pAction)
{
	m_bTreasure = FALSE;
	return true;
}

bool CJadedSellSwordCard::BeforeTreasure(CAbilityAction* pAction)
{
	m_bTreasure = TRUE;
	return true;
}

bool CJadedSellSwordCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && m_bTreasure;
}

bool CJadedSellSwordCard::BeforeHaste(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 0, CreatureKeyword::FirstStrike | CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CMinionoftheMightyCard::CMinionoftheMightyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Minion of the Mighty"), CardType::Creature, CREATURE_TYPE(Kobold), nID,
		RED_MANA_TEXT, Power(0), Life(1))
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CMinionoftheMightyCard::OnCardSelected))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Pack tactics - Whenever this creature attacks, if you attacked with creatures with total power 6 or greater this combat, you
	// may put a Dragon creature card from your hand onto the battlefield tapped and attacking.
	// Partial: the Dragon enters tapped, but not attacking.
	AddSelfAttackTrigger(this, &CMinionoftheMightyCard::BeforeDragon);
}

bool CMinionoftheMightyCard::BeforeDragon(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (TotalAttackingPower(pController) < 6)
		return true;

	CreatureTypeComparer dragon(CREATURE_TYPE(Dragon), false);
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (!pCard->GetCardType().IsCreature() || !dragon(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s onto the battlefield tapped"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
		return true;

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't put a Dragon onto the battlefield");
	entries.push_back(none);
	m_CardSelection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CMinionoftheMightyCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || !it->dwContext)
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
CPlunderingBarbarianCard::CPlunderingBarbarianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Plundering Barbarian"), CardType::Creature, CREATURE_TYPE2(Dwarf, Barbarian), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CPlunderingBarbarianCard::OnSelected))
{
	// When this creature enters, choose one -
	// - Smash the Chest - Destroy target artifact.
	// - Pry It Open - Create a Treasure token.
	// Partial: the mode and the artifact are chosen as the ability resolves (the artifact isn't targeted).
	AddEnterTrigger(this, &CPlunderingBarbarianCard::BeforeChoose);
}

bool CPlunderingBarbarianCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry treasure;
	treasure.dwContext = 0;
	treasure.strText = _T("Pry It Open - Create a Treasure token");
	entries.push_back(treasure);

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (!pCard->GetCardType().IsArtifact())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Smash the Chest - Destroy %s"), (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CPlunderingBarbarianCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (!it->dwContext)
			CreateTreasure(GetGame(), pSelectionPlayer, 1);
		else
			DestroyPermanent((CCard*)it->dwContext, pSelectionPlayer);
		return;
	}
}

//____________________________________________________________________________
//
CRedDragonCard::CRedDragonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Red Dragon"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// Fire Breath - When this creature enters, it deals 4 damage to each opponent.
	AddEnterTrigger(this, &CRedDragonCard::BeforeDamage);
}

bool CRedDragonCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			DealDamageToPlayer(this, GetGame()->GetPlayer(ip), 4);
	return true;
}

//____________________________________________________________________________
//
CRustMonsterCard::CRustMonsterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rust Monster"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(1))
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// Sacrifice an artifact: This creature gets +2/+0 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("artifacts")));
	cpAbility->SetAbilityText(_T("Sacrifice an artifact: +2/+0 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRustMonsterCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CRustMonsterCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
//
CSwarmingGoblinsCard::CSwarmingGoblinsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Swarming Goblins"), CardType::Creature, CREATURE_TYPE(Goblin), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(3))
{
	// When this creature enters, roll a d20. 1-9 | One 1/1 red Goblin. 10-19 | Two. 20 | Three.
	AddEnterTrigger(this, &CSwarmingGoblinsCard::BeforeRoll);
}

bool CSwarmingGoblinsCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	CTokenCreationModifier(GetGame(), _T("Goblin (C)"), 2702, nRoll >= 20 ? 3 : (nRoll >= 10 ? 2 : 1)).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CTigerTribeHunterCard::CTigerTribeHunterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tiger-Tribe Hunter"), CardType::Creature, CREATURE_TYPE2(Human, Barbarian), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
	, m_CreatureSelection(pGame, CSelectionSupport::SelectionCallback(this, &CTigerTribeHunterCard::OnCreatureSelected))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Pack tactics - Whenever this creature attacks, if you attacked with creatures with total power 6 or greater this combat, you
	// may sacrifice another creature. When you do, this creature deals damage equal to the sacrificed creature's power to target
	// creature.
	// Partial: the target creature is chosen when the ability triggers.
	AddSelfAttackTargetTrigger(this, &CTigerTribeHunterCard::BeforeSacrifice, Characteristic::Negative);
}

bool CTigerTribeHunterCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || TotalAttackingPower(pController) < 6)
		return false;

	std::vector<SelectionEntry> entries;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard == this || !pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Sacrifice %s"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
		return false;

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't sacrifice a creature");
	entries.push_back(none);
	m_CreatureSelection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)pTarget);
	return false;
}

void CTigerTribeHunterCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTarget = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || !it->dwContext)
			continue;
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>((CCard*)it->dwContext);
		if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
			continue;
		int nPower = (int)pCreature->GetPower();
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(pCreature);
		if (nPower > 0)
			DealDamageToCreature(this, pTarget, nPower);
	}
}

//____________________________________________________________________________
//
CValorSingerCard::CValorSingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Valor Singer"), CardType::Creature, CREATURE_TYPE2(Tiefling, Bard), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
{
	// Combat Inspiration - At the beginning of combat on your turn, target creature you control gets +1/+0 until end of turn.
	AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CValorSingerCard::SetCombatContext, &CValorSingerCard::BeforePump,
		Characteristic::Positive)->SetIncludeControllerCardsOnly();
}

bool CValorSingerCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController();
}

bool CValorSingerCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard)
		PumpCreature(pCard, 1, 0);
	return false;
}

//____________________________________________________________________________
//
CXornCard::CXornCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Xorn"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
{
	// If you would create one or more Treasure tokens, instead create those tokens plus an additional Treasure token. (in the
	// core: CTokenCreationModifier checks Xorn by name)
}

//____________________________________________________________________________
//
CZaltoFireGiantDukeCard::CZaltoFireGiantDukeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zalto, Fire Giant Duke"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Giant, Barbarian), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(7), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever Zalto is dealt damage, venture into the dungeon.
	AddEnrageTrigger(this, &CZaltoFireGiantDukeCard::SetDamageContext, &CZaltoFireGiantDukeCard::BeforeVenture);
}

bool CZaltoFireGiantDukeCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	return pToCreature == this;
}

bool CZaltoFireGiantDukeCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAcererakTheArchlichCard::CAcererakTheArchlichCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Acererak the Archlich"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Zombie, Wizard), nID,
		_T("2") BLACK_MANA_TEXT, Power(5), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAcererakTheArchlichCard::OnChoice))
{
	// When Acererak enters, if you haven't completed Tomb of Annihilation, return Acererak to its owner's hand and venture into
	// the dungeon.
	AddEnterIfTrigger(this, &CAcererakTheArchlichCard::SetEnterContext, &CAcererakTheArchlichCard::BeforeReturn);

	// Whenever Acererak attacks, for each opponent, you create a 2/2 black Zombie creature token unless that player sacrifices a
	// creature of their choice.
	AddSelfAttackTrigger(this, &CAcererakTheArchlichCard::BeforeAttack);
}

bool CAcererakTheArchlichCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !CDungeonSupport::HasCompleted(GetController(), DUNGEON_ID_TOMB_OF_ANNIHILATION);
}

bool CAcererakTheArchlichCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(this);
	CDungeonSupport::Venture(pController);
	return true;
}

bool CAcererakTheArchlichCard::BeforeAttack(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;

		if (CountCreatures(GetGame(), pOpponent) == 0)
		{
			CTokenCreationModifier(GetGame(), _T("Zombie (P)"), 55009, 1).ApplyTo(pController);
			continue;
		}

		// (as Demanding Dragon: the opponent chooses)
		std::vector<SelectionEntry> entries;
		SelectionEntry sacrifice;
		sacrifice.dwContext = 1;
		sacrifice.strText = _T("Sacrifice a creature");
		entries.push_back(sacrifice);
		SelectionEntry zombie;
		zombie.dwContext = 0;
		zombie.strText = _T("Let your opponent create a 2/2 Zombie");
		entries.push_back(zombie);
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pOpponent, (DWORD)pController);
	}
	return true;
}

void CAcererakTheArchlichCard::OnChoice(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pController = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext)
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")),
				ZoneId::Graveyard, MoveType::Sacrifice);
		else
			CTokenCreationModifier(GetGame(), _T("Zombie (P)"), 55009, 1).ApplyTo(pController);
		return;
	}
}

//____________________________________________________________________________
//
CBalefulBeholderCard::CBalefulBeholderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Baleful Beholder"), CardType::Creature, CREATURE_TYPE(Beholder), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBalefulBeholderCard::OnSelected))
	, m_EnchantmentFilter(_T("an enchantment"), _T("enchantments"), new CardTypeComparer(CardType::_Enchantment, false))
{
	// When this creature enters, choose one -
	// - Antimagic Cone - Each opponent sacrifices an enchantment of their choice.
	// - Fear Ray - Creatures you control gain menace until end of turn.
	AddEnterTrigger(this, &CBalefulBeholderCard::BeforeChoose);
}

bool CBalefulBeholderCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry cone;
	cone.dwContext = 1;
	cone.strText = _T("Antimagic Cone - Each opponent sacrifices an enchantment");
	entries.push_back(cone);
	SelectionEntry ray;
	ray.dwContext = 2;
	ray.strText = _T("Fear Ray - Creatures you control gain menace until end of turn");
	entries.push_back(ray);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CBalefulBeholderCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
		{
			for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
				if (GetGame()->GetPlayer(ip) != pSelectionPlayer)
					ChooseAndMove(GetGame(), GetGame()->GetPlayer(ip), ZoneId::Battlefield, 1, 1, &m_EnchantmentFilter,
						ZoneId::Graveyard, MoveType::Sacrifice);
		}
		else
			PumpCreatures(GetGame(), pSelectionPlayer, 0, 0, CreatureKeyword::CantBeBlockedBy1);
		return;
	}
}

//____________________________________________________________________________
//
CBlackDragonCard::CBlackDragonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Black Dragon"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Acid Breath - When this creature enters, target creature an opponent controls gets -3/-3 until end of turn.
	AddEnterTargetTrigger(this, &CBlackDragonCard::BeforeShrink, false, Characteristic::Negative)->SetIncludeNonControllerCardsOnly();
}

bool CBlackDragonCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard)
		PumpCreature(pCard, -3, -3);
	return false;
}

//____________________________________________________________________________
//
CClatteringSkeletonsCard::CClatteringSkeletonsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Clattering Skeletons"), CardType::Creature, CREATURE_TYPE(Skeleton), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(3))
{
	// When this creature dies, venture into the dungeon.
	AddDiesTrigger(this, &CClatteringSkeletonsCard::BeforeVenture);
}

bool CClatteringSkeletonsCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDeathPriestofMyrkulCard::CDeathPriestofMyrkulCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Death-Priest of Myrkul"), CardType::Creature, CREATURE_TYPE2(Tiefling, Cleric), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Skeletons, Vampires, and Zombies you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE3(Skeleton, Vampire, Zombie), false),
				Power(+1), Life(+1), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, if a creature died this turn, you may pay {1}. If you do, create a 1/1 black Skeleton
	// creature token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetResolutionCost(_T("1"));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDeathPriestofMyrkulCard::SetDiedContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDeathPriestofMyrkulCard::BeforeSkeleton));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDeathPriestofMyrkulCard::SetDiedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetCertainTypeDiedCount(CardType::Creature) > 0;
}

bool CDeathPriestofMyrkulCard::BeforeSkeleton(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Skeleton (C)"), 55202, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDriderCard::CDriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Drider"), CardType::Creature, CREATURE_TYPE2(Elf, Spider), nID,
		_T("4") BLACK_MANA_TEXT, Power(4), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever this creature deals combat damage to a player, create a 2/1 black Spider creature token with reach and menace.
	AddCombatDamagePlayerTrigger(this, &CDriderCard::BeforeSpider);
}

bool CDriderCard::BeforeSpider(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Spider (F)"), 55205, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDungeonCrawlerCard::CDungeonCrawlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dungeon Crawler"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		BLACK_MANA_TEXT, Power(2), Life(1))
{
	// This creature enters tapped.
	SetIntoPlayTapped();

	// Whenever you complete a dungeon, you may return this card from your graveyard to your hand. (as Blood Operative: a trigger of
	// this card in the graveyard)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(DUNGEON_COMPLETED_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Graveyard);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDungeonCrawlerCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CDungeonCrawlerCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, GetOwner()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CEbondeathDracolichCard::CEbondeathDracolichCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Ebondeath, Dracolich"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Zombie, Dragon), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(2))
	, m_nDiedTurn(-1)
{
	// Flash. Ebondeath enters tapped.
	GetCardKeyword()->AddFlash(FALSE);
	SetIntoPlayTapped();

	// You may cast this card from your graveyard if a creature not named Ebondeath, Dracolich died this turn. (as Skyclave Shade:
	// the deaths are recorded in every zone, without triggering, and a second spell is cast from the graveyard)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEbondeathDracolichCard::SetDiedContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CSpell> cpSpell(
			::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, TRUE));
		cpSpell->SetGraveyardOnly();
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetAbilityText(_T("Casts from your graveyard"));
		AddPlayableIf(this, cpSpell.GetPointer(), &CEbondeathDracolichCard::CanCastFromGraveyard);
		AddSpell(cpSpell.GetPointer());
	}
}

bool CEbondeathDracolichCard::SetDiedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard && pCard->GetCardName(FALSE) != _T("Ebondeath, Dracolich"))
		m_nDiedTurn = GetGame()->GetGameTurnNumber();
	return false;
}

BOOL CEbondeathDracolichCard::CanCastFromGraveyard(BOOL bIncludeTricks)
{
	return GetZoneId() == ZoneId::Graveyard && m_nDiedTurn == GetGame()->GetGameTurnNumber();
}

//____________________________________________________________________________
//
CForswornPaladinCard::CForswornPaladinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Forsworn Paladin"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// {1}{B}, {T}, Pay 1 life: Create a Treasure token.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->AddPayLifeDeltaCost(Life(-1));
		cpAbility->SetAbilityText(_T("{1}{B}, {T}, Pay 1 life: Create a Treasure token. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CForswornPaladinCard::BeforeTreasure));
		AddAbility(cpAbility.GetPointer());
	}
	// {2}{B}: Target creature gets +2/+0 until end of turn. If mana from a Treasure was spent to activate this ability, that creature
	// also gains deathtouch until end of turn. (the version that sacrifices a Treasure instead of paying {B}, as Devour Intellect)
	for (int n = 0; n < 2; ++n)
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, n == 0 ? _T("2") BLACK_MANA_TEXT : _T("2"), new AnyCreatureComparer, FALSE));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		if (n == 1)
		{
			cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("Treasures")));
			cpAbility->SetAbilityText(_T("With mana from a Treasure: +2/+0 and deathtouch. Activates"));
		}
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this,
			n == 0 ? &CForswornPaladinCard::BeforePump : &CForswornPaladinCard::BeforePumpTreasure));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CForswornPaladinCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CForswornPaladinCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PumpCreature(targets.GetAt(i), 2, 0);
	return true;
}

bool CForswornPaladinCard::BeforePumpTreasure(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		PumpCreature(targets.GetAt(i), 2, 0);
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			targets.GetAt(i)->GetCardKeyword()->AddDeathtouch(TRUE);
	}
	return true;
}

//____________________________________________________________________________
//
CGelatinousCubeCard::CGelatinousCubeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gelatinous Cube"), CardType::Creature, CREATURE_TYPE(Ooze), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(3))
{
	// Engulf - When this creature enters, exile target non-Ooze creature an opponent controls until this creature leaves the
	// battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGelatinousCubeCard::BeforeEngulf, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Ooze), false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CGelatinousCubeCard::BeforeReturn);

	// Dissolve - {X}{B}: Put target creature card with mana value X exiled with this creature into its owner's graveyard.
	// Partial: the card is chosen as the ability resolves (the first exiled creature card with mana value X).
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLACK_MANA_TEXT));
	cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpAbility->SetAbilityText(_T("Dissolve - {X}{B}: Put a creature card with mana value X exiled with this creature into its owner's graveyard. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGelatinousCubeCard::BeforeDissolve));
	AddAbility(cpAbility.GetPointer());
}

bool CGelatinousCubeCard::BeforeEngulf(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CGelatinousCubeCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

bool CGelatinousCubeCard::BeforeDissolve(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	for (int i = 0; i < m_Exiled.GetSize(); ++i)
	{
		CCard* pCard = m_Exiled.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Exile && pCard->GetCardType().IsCreature() && pCard->GetConvertedManaCost() == nX)
		{
			m_Exiled.RemoveCard(pCard);
			CMoveCardModifier(ZoneId::Exile, ZoneId::Graveyard, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
			break;
		}
	}
	return true;
}

//____________________________________________________________________________
//
CGrimWandererCard::CGrimWandererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grim Wanderer"), CardType::Creature, CREATURE_TYPE2(Goblin, Warlock), nID,
		_T("1") BLACK_MANA_TEXT, Power(5), Life(3))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Tragic Backstory - Cast this spell only if a creature died this turn.
	AddPlayableIf(this, GetSpells().GetAt(0), &CGrimWandererCard::CreatureDied);
}

//____________________________________________________________________________
//
CHeraldofHadarCard::CHeraldofHadarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Herald of Hadar"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("4") BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Circle of Death - {5}{B}: Roll a d20.
	// 1-9 | Each opponent loses 2 life.
	// 10-19 | Each opponent loses 2 life and you gain 2 life.
	// 20 | Each opponent loses 2 life and you gain 2 life. Create two Treasure tokens.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5") BLACK_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Circle of Death - {5}{B}: Roll a d20. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeraldofHadarCard::BeforeRoll));
	AddAbility(cpAbility.GetPointer());
}

bool CHeraldofHadarCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	DrainOpponents(this, pController, 2, nRoll >= 10);
	if (nRoll >= 20)
		CreateTreasure(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CHiredHexbladeCard::CHiredHexbladeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hired Hexblade"), CardType::Creature, CREATURE_TYPE2(Elf, Warlock), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_bTreasure(FALSE)
{
	// When this creature enters, if mana from a Treasure was spent to cast it, you draw a card and you lose 1 life.
	// (the version of the spell that sacrifices a Treasure instead of paying {B}, as Jaded Sell-Sword)
	GetSpells().GetAt(0)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHiredHexbladeCard::BeforeNormal));
	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("1"), TRUE));
	cpSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("Treasures")));
	cpSpell->SetAbilityText(_T("Casts with mana from a Treasure"));
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHiredHexbladeCard::BeforeTreasure));
	AddSpell(cpSpell.GetPointer());

	AddEnterIfTrigger(this, &CHiredHexbladeCard::SetEnterContext, &CHiredHexbladeCard::BeforeDraw);
}

bool CHiredHexbladeCard::BeforeNormal(CAbilityAction* pAction)
{
	m_bTreasure = FALSE;
	return true;
}

bool CHiredHexbladeCard::BeforeTreasure(CAbilityAction* pAction)
{
	m_bTreasure = TRUE;
	return true;
}

bool CHiredHexbladeCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && m_bTreasure;
}

bool CHiredHexbladeCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CHoardRobberCard::CHoardRobberCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hoard Robber"), CardType::Creature, CREATURE_TYPE2(Tiefling, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(3))
{
	// Whenever this creature deals combat damage to a player, create a Treasure token.
	AddCombatDamagePlayerTrigger(this, &CHoardRobberCard::BeforeTreasure);
}

bool CHoardRobberCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLightfootRogueCard::CLightfootRogueCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lightfoot Rogue"), CardType::Creature, CREATURE_TYPE2(Halfling, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// Sneak Attack - Whenever this creature attacks, roll a d20.
	// 1-9 | Deathtouch. 10-19 | +1/+0 and deathtouch. 20 | +3/+0, first strike and deathtouch (until end of turn).
	AddSelfAttackTrigger(this, &CLightfootRogueCard::BeforeRoll);
}

bool CLightfootRogueCard::BeforeRoll(CAbilityAction* pAction)
{
	int nRoll = CDiceSupport::RollDie(pAction->GetController(), 20, this);
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	GetCardKeyword()->AddDeathtouch(TRUE);
	if (nRoll >= 20)
		PumpCreature(this, 3, 0, CreatureKeyword::FirstStrike);
	else if (nRoll >= 10)
		PumpCreature(this, 1, 0);
	return true;
}

//____________________________________________________________________________
//
CManticoreCard::CManticoreCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Manticore"), CardType::Creature, CREATURE_TYPE(Manticore), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Tail Spikes - When this creature enters, destroy target creature an opponent controls that was dealt damage this turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CManticoreCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new DamagedThisTurnComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CManticoreCard::BeforeDestroy(CAbilityAction* pAction)
{
	DestroyPermanent(pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CSepulcherGhoulCard::CSepulcherGhoulCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sepulcher Ghoul"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Sacrifice another creature: This creature gets +2/+2 until end of turn. Activate only once each turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
	cpAbility->SetMaxTurnUsageCount(1);
	cpAbility->SetAbilityText(_T("Sacrifice another creature: +2/+2 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSepulcherGhoulCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CSepulcherGhoulCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CShamblingGhastCard::CShamblingGhastCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shambling Ghast"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature dies, choose one -
	// - Target creature an opponent controls gets -1/-1 until end of turn.
	// - Create a Treasure token.
	// Partial (as Voracious Hydra): with a target the first mode, without a target the second one.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CShamblingGhastCard::BeforeDies, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CShamblingGhastCard::BeforeDies(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard)
		PumpCreature(pCard, -1, -1);
	else
		CreateTreasure(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CSkullportMerchantCard::CSkullportMerchantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skullport Merchant"), CardType::Creature, CREATURE_TYPE2(Dwarf, Citizen), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(4))
	, m_SacrificeFilter(_T("another creature or a Treasure"), _T("other creatures or Treasures"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature | CardType::Treasure, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// When this creature enters, create a Treasure token.
	AddEnterTrigger(this, &CSkullportMerchantCard::BeforeTreasure);

	// {1}{B}, Sacrifice another creature or a Treasure: Draw a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("{1}{B}, Sacrifice another creature or a Treasure: Draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkullportMerchantCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CSkullportMerchantCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CSkullportMerchantCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CVampireSpawnCard::CVampireSpawnCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vampire Spawn"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// When this creature enters, each opponent loses 2 life and you gain 2 life.
	AddEnterTrigger(this, &CVampireSpawnCard::BeforeDrain);
}

bool CVampireSpawnCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 2, TRUE);
	return true;
}

//____________________________________________________________________________
//
CWestgateRegentCard::CWestgateRegentCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Westgate Regent"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
	, m_Ward(this)
{
	// Ward-Discard a card.
	m_Ward.SetDiscardCost(1, CCardFilter::GetFilter(_T("cards")));

	// Whenever this creature deals combat damage to a player, put that many +1/+1 counters on it. (as Gishath)
	counted_ptr<AfrCombatDamageAbility> cpAbility(::CreateObject<AfrCombatDamageAbility>(this));
	cpAbility->SetOptionalType(AfrCombatDamageAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetContextFunction(AfrCombatDamageAbility::ContextFunction(this, &CWestgateRegentCard::SetDamageContext));
	cpAbility->SetBeforeResolveSelectionCallback(AfrCombatDamageAbility::BeforeResolveSelectionCallback(this, &CWestgateRegentCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CWestgateRegentCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)(-(int)damage.m_nLifeDelta);
	return true;
}

bool CWestgateRegentCard::BeforeCounters(AfrCombatDamageAbility::TriggeredActionType* pAction)
{
	int nCount = (int)pAction->GetTriggerContext().nValue1;
	if (nCount > 0 && GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, nCount);
	return true;
}

//____________________________________________________________________________
//
CWightCard::CWightCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wight"), CardType::Creature, CREATURE_TYPE2(Zombie, Soldier), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_nTurn(-1)
{
	// This creature enters tapped.
	SetIntoPlayTapped();

	// Life Drain - Whenever a creature dealt damage by this creature this turn dies, create a tapped 2/2 black Zombie creature
	// token and exile that card. (the damaged creatures are recorded without triggering, as Fraying Sanity)
	{
		counted_ptr<DamageAbility> cpAbility(::CreateObject<DamageAbility>(this));
		cpAbility->SetOptionalType(DamageAbility::OptionalType::Required);
		cpAbility->SetContextFunction(DamageAbility::ContextFunction(this, &CWightCard::SetDamageContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWightCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWightCard::BeforeZombie));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CWightCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, Damage damage) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn != m_nTurn)
	{
		m_nTurn = nTurn;
		m_Damaged.clear();
	}
	if (pCreature && std::find(m_Damaged.begin(), m_Damaged.end(), pCreature) == m_Damaged.end())
		m_Damaged.push_back(pCreature);
	return false;
}

bool CWightCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || m_nTurn != GetGame()->GetGameTurnNumber() ||
		std::find(m_Damaged.begin(), m_Damaged.end(), pCard) == m_Damaged.end())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CWightCard::BeforeZombie(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Zombie (P)"), 55009, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	for (int i = 0; i < tokens.GetSize(); ++i)
		CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));

	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CYuanTiFangBladeCard::CYuanTiFangBladeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yuan-Ti Fang-Blade"), CardType::Creature, CREATURE_TYPE2(Snake, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever this creature deals combat damage to a player, venture into the dungeon.
	AddCombatDamagePlayerTrigger(this, &CYuanTiFangBladeCard::BeforeVenture);
}

bool CYuanTiFangBladeCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CZombieOgreCard::CZombieOgreCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zombie Ogre"), CardType::Creature, CREATURE_TYPE2(Zombie, Ogre), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(5))
{
	// At the beginning of your end step, if a creature died this turn, venture into the dungeon.
	AddStepTrigger(this, NodeId::EndStep, false, &CZombieOgreCard::SetDiedContext, &CZombieOgreCard::BeforeVenture);
}

bool CZombieOgreCard::SetDiedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetCertainTypeDiedCount(CardType::Creature) > 0;
}

bool CZombieOgreCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CAberrantMindSorcererCard::CAberrantMindSorcererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Aberrant Mind Sorcerer"), CardType::Creature, CREATURE_TYPE4(Human, Elf, Shaman, Sorcerer), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(4))
{
	// Psionic Spells - When this creature enters, choose target instant or sorcery card in your graveyard, then roll a d20.
	// 1-9 | You may put that card on top of your library.
	// 10-20 | Return that card to your hand.
	// Partial: with 1-9 the card is always put on top of the library.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CAberrantMindSorcererCard::BeforeRoll, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CAberrantMindSorcererCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = pAction->GetAssociatedCard();
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier(ZoneId::Graveyard, nRoll >= 10 ? ZoneId::Hand : ZoneId::Library, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CAirCultElementalCard::CAirCultElementalCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Air-Cult Elemental"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(5))
{
	// Whirlwind - When this creature enters, return up to one other target creature to its owner's hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CAirCultElementalCard::BeforeBounce, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetSubjectCount(0, 1);
}

bool CAirCultElementalCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CArcaneInvestigatorCard::CArcaneInvestigatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Arcane Investigator"), CardType::Creature, CREATURE_TYPE2(Elf, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Search the Room - {5}{U}: Roll a d20.
	// 1-9 | Draw a card.
	// 10-20 | Look at the top three cards of your library. Put one of them into your hand and the rest on the bottom of your
	// library in any order.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Search the Room - {5}{U}: Roll a d20. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArcaneInvestigatorCard::BeforeRoll));
	AddAbility(cpAbility.GetPointer());
}

bool CArcaneInvestigatorCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	if (nRoll >= 10)
		LookTopToHandRestBottom(GetGame(), pController, 3, 1, 1, CCardFilter::GetFilter(_T("cards")));
	else
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CBlueDragonCard::CBlueDragonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Blue Dragon"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(5))
{
	// Lightning Breath - When this creature enters, until your next turn, target creature an opponent controls gets -3/-0, up to one
	// other target creature gets -2/-0, and up to one other target creature gets -1/-0.
	// Partial: only the first target (-3/-0).
	AddEnterTargetTrigger(this, &CBlueDragonCard::BeforeBreath, false, Characteristic::Negative)->SetIncludeNonControllerCardsOnly();
}

bool CBlueDragonCard::BeforeBreath(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard)
		ApplyCreatureUntilYourNextTurn(pCard, new CPowerModifier(Power(-3), FALSE), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CCleverConjurerCard::CCleverConjurerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Clever Conjurer"), CardType::Creature, CREATURE_TYPE2(Gnome, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Mage Hand - {T}: Untap target permanent not named Clever Conjurer. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			new NegateCardComparer(new CardNameComparer(_T("Clever Conjurer"))), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCleverConjurerCard::BeforeUntap));
	AddAbility(cpAbility.GetPointer());
}

bool CCleverConjurerCard::BeforeUntap(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(FALSE).ApplyTo(targets.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CDisplacerBeastCard::CDisplacerBeastCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Displacer Beast"), CardType::Creature, CREATURE_TYPE2(Cat, Beast), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, venture into the dungeon.
	AddEnterTrigger(this, &CDisplacerBeastCard::BeforeVenture);

	// Displacement - {3}{U}: Return this creature to its owner's hand.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Displacement - {3}{U}: Return this creature to its owner's hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDisplacerBeastCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CDisplacerBeastCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

bool CDisplacerBeastCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CDjinniWindseerCard::CDjinniWindseerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Djinni Windseer"), CardType::Creature, CREATURE_TYPE(Djinn), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, roll a d20. 1-9 | Scry 1. 10-19 | Scry 2. 20 | Scry 3.
	AddEnterTrigger(this, &CDjinniWindseerCard::BeforeRoll);
}

bool CDjinniWindseerCard::BeforeRoll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nRoll = CDiceSupport::RollDie(pController, 20, this);
	CScryModifier(GetGame(), nRoll >= 20 ? 3 : (nRoll >= 10 ? 2 : 1), this).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CDragonTurtleCard::CDragonTurtleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dragon Turtle"), CardType::Creature, CREATURE_TYPE2(Dragon, Turtle), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(5))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Drag Below - When this creature enters, tap it and up to one target creature an opponent controls. They don't untap during
	// their controllers' next untap steps.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CDragonTurtleCard::BeforeTap, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CDragonTurtleCard::BeforeTap(CAbilityAction* pAction)
{
	TapAndSkipUntap(this);
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard)
		TapAndSkipUntap(pCard);
	return false;
}

//____________________________________________________________________________
//
CEccentricApprenticeCard::CEccentricApprenticeCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Eccentric Apprentice"), CardType::Creature, CREATURE_TYPE2(Tiefling, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, venture into the dungeon.
	AddEnterTrigger(this, &CEccentricApprenticeCard::BeforeVenture);

	// At the beginning of combat on your turn, if you've completed a dungeon, up to one target creature becomes a Bird with base
	// power and toughness 1/1 and flying until end of turn.
	// Partial: the creature keeps its creature types.
	AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CEccentricApprenticeCard::SetCombatContext,
		&CEccentricApprenticeCard::BeforeBird, Characteristic::Negative)->SetSubjectCount(0, 1);
}

bool CEccentricApprenticeCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

bool CEccentricApprenticeCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController() && CDungeonSupport::HasCompletedDungeon(GetController());
}

bool CEccentricApprenticeCard::BeforeBird(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard)
	{
		SetBasePowerToughness(pCard, 1, 1, TRUE);
		PumpCreature(pCard, 0, 0, CreatureKeyword::Flying);
	}
	return false;
}

//____________________________________________________________________________
//
CFeywildTricksterCard::CFeywildTricksterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Feywild Trickster"), CardType::Creature, CREATURE_TYPE2(Gnome, Warlock), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you roll one or more dice, create a 1/1 blue Faerie Dragon creature token with flying.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(DIE_ROLL_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFeywildTricksterCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CFeywildTricksterCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Faerie Dragon (A)"), 55208, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGrazilaxxIllithidScholarCard::CGrazilaxxIllithidScholarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grazilaxx, Illithid Scholar"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Horror), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(2))
	, m_nTurn(-1)
{
	// Whenever a creature you control becomes blocked, you may return it to its owner's hand.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							   CWhenAttackedBlocked::EventCallback, &CWhenAttackedBlocked::SetBlockedEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGrazilaxxIllithidScholarCard::SetBlockedContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrazilaxxIllithidScholarCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
	// Whenever one or more creatures you control deal combat damage to a player, draw a card. (once each turn)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGrazilaxxIllithidScholarCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrazilaxxIllithidScholarCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGrazilaxxIllithidScholarCard::SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature) const
{
	if (!pCreature || pCreature->GetController() != GetController())
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CGrazilaxxIllithidScholarCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return true;
}

bool CGrazilaxxIllithidScholarCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (!pFromCard || !pToPlayer || !pFromCard->GetCardType().IsCreature())
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn == m_nTurn)
		return false;
	m_nTurn = nTurn;
	return true;
}

bool CGrazilaxxIllithidScholarCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGuildThiefCard::CGuildThiefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Guild Thief"), CardType::Creature, CREATURE_TYPE2(Orc, Rogue), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(1))
{
	// Whenever this creature deals combat damage to a player, put a +1/+1 counter on it.
	AddCombatDamagePlayerTrigger(this, &CGuildThiefCard::BeforeCounter);

	// Cunning Action - {3}{U}: This creature can't be blocked this turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Cunning Action - {3}{U}: This creature can't be blocked this turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGuildThiefCard::BeforeUnblockable));
	AddAbility(cpAbility.GetPointer());
}

bool CGuildThiefCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

bool CGuildThiefCard::BeforeUnblockable(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 0, CreatureKeyword::Unblockable);
	return true;
}

//____________________________________________________________________________
//
CIymrithDesertDoomCard::CIymrithDesertDoomCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Iymrith, Desert Doom"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Dragon), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(5))
	, m_Ward(this)
{
	// Iymrith has ward {4} as long as it's untapped.
	// Partial: it always has ward {4}.
	m_Ward.SetManaCost(_T("4"));

	// Whenever Iymrith deals combat damage to a player, draw a card. Then if you have fewer than three cards in hand, draw cards
	// equal to the difference.
	AddCombatDamagePlayerTrigger(this, &CIymrithDesertDoomCard::BeforeDraw);
}

bool CIymrithDesertDoomCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	int nHand = pController->GetZoneById(ZoneId::Hand)->GetSize();
	if (nHand < 3)
		DrawCards(GetGame(), pController, 3 - nHand);
	return true;
}

//____________________________________________________________________________
//
CMindFlayerCard::CMindFlayerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mind Flayer"), CardType::Creature, CREATURE_TYPE(Horror), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
	, m_pControlled(NULL)
{
	// Dominate Monster - When this creature enters, gain control of target creature for as long as you control this creature.
	// Partial: control returns when this creature leaves the battlefield (not if another player gains control of it).
	AddEnterTargetTrigger(this, &CMindFlayerCard::BeforeControl, false, Characteristic::Negative)->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CMindFlayerCard::BeforeLeave);
}

bool CMindFlayerCard::BeforeControl(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield)
		return false;

	CGainControlModifier(GetGame(), this).ApplyTo(pCard);
	m_pControlled = pCard;
	return false;
}

bool CMindFlayerCard::BeforeLeave(CAbilityAction* pAction)
{
	CCard* pCard = m_pControlled;
	m_pControlled = NULL;
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CGainControlModifier(GetGame(), this, true).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CPixieGuideCard::CPixieGuideCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Pixie Guide"), CardType::Creature, CREATURE_TYPE(Faerie), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// Grant an Advantage - If you would roll one or more dice, instead roll that many dice plus one and ignore the lowest roll.
	// (in the core: CDiceSupport::RollDie checks Pixie Guide by name)
}

//____________________________________________________________________________
//
CRimeshieldFrostGiantCard::CRimeshieldFrostGiantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rimeshield Frost Giant"), CardType::Creature, CREATURE_TYPE2(Giant, Warrior), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(5))
	, m_Ward(this)
{
	// Ward {3}
	m_Ward.SetManaCost(_T("3"));
}

//____________________________________________________________________________
//
CScionofStygiaCard::CScionofStygiaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scion of Stygia"), CardType::Creature, CREATURE_TYPE2(Tiefling, Shaman), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Cone of Cold - When this creature enters, choose target creature an opponent controls, then roll a d20.
	// 1-9 | Tap that creature.
	// 10-20 | Tap that creature. It doesn't untap during its controller's next untap step.
	AddEnterTargetTrigger(this, &CScionofStygiaCard::BeforeRoll, false, Characteristic::Negative)->SetIncludeNonControllerCardsOnly();
}

bool CScionofStygiaCard::BeforeRoll(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nRoll = CDiceSupport::RollDie(pAction->GetController(), 20, this);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	if (nRoll >= 10)
		TapAndSkipUntap(pCard);
	else
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSecretDoorCard::CSecretDoorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Secret Door"), CardType::_ArtifactCreature, CREATURE_TYPE(Wall), nID,
		BLUE_MANA_TEXT, Power(0), Life(4))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// {4}{U}: Venture into the dungeon. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("{4}{U}: Venture into the dungeon. Activates"));
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSecretDoorCard::BeforeVenture));
	AddAbility(cpAbility.GetPointer());
}

bool CSecretDoorCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CShortcutSeekerCard::CShortcutSeekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shortcut Seeker"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(5))
{
	// Whenever this creature deals combat damage to a player, venture into the dungeon.
	AddCombatDamagePlayerTrigger(this, &CShortcutSeekerCard::BeforeVenture);
}

bool CShortcutSeekerCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSilverRavenCard::CSilverRavenCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Silver Raven"), CardType::_ArtifactCreature, CREATURE_TYPE(Bird), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, scry 1.
	AddEnterTrigger(this, &CSilverRavenCard::BeforeScry);
}

bool CSilverRavenCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSoulknifeSpyCard::CSoulknifeSpyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Soulknife Spy"), CardType::Creature, CREATURE_TYPE2(Elf, Rogue), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// Whenever this creature deals combat damage to a player, draw a card.
	AddCombatDamagePlayerTrigger(this, &CSoulknifeSpyCard::BeforeDraw);
}

bool CSoulknifeSpyCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CYuanTiMalisonCard::CYuanTiMalisonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yuan-Ti Malison"), CardType::Creature, CREATURE_TYPE2(Snake, Rogue), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// This creature can't be blocked as long as it's attacking alone. (when it attacks alone it can't be blocked this turn, without
	// the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::AttackEventCallback, &CWhenSelfAttackedBlocked::SetAttackingAloneEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CYuanTiMalisonCard::SetAloneContext));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever this creature deals combat damage to a player, venture into the dungeon.
	AddCombatDamagePlayerTrigger(this, &CYuanTiMalisonCard::BeforeVenture);
}

bool CYuanTiMalisonCard::SetAloneContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	const_cast<CYuanTiMalisonCard*>(this)->GetCreatureKeyword()->AddUnblockable(TRUE);
	return false;
}

bool CYuanTiMalisonCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CAdultGoldDragonCard::CAdultGoldDragonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Adult Gold Dragon"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("3") RED_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(3))
{
	// Flying, lifelink, haste
	GetCardKeyword()->AddLifelink(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
}

//____________________________________________________________________________
//
CBarrowinofClanUndurrCard::CBarrowinofClanUndurrCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Barrowin of Clan Undurr"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dwarf, Cleric), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// When Barrowin enters, venture into the dungeon.
	AddEnterTrigger(this, &CBarrowinofClanUndurrCard::BeforeVenture);

	// Whenever Barrowin attacks, return up to one creature card with mana value 3 or less from your graveyard to the battlefield if
	// you've completed a dungeon.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CBarrowinofClanUndurrCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(3));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CBarrowinofClanUndurrCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

bool CBarrowinofClanUndurrCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard && CDungeonSupport::HasCompletedDungeon(pController))
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CBruenorBattlehammerCard::CBruenorBattlehammerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bruenor Battlehammer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dwarf, Warrior), nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT, Power(5), Life(3))
{
	// Each creature you control gets +2/+0 for each Equipment attached to it. (one +2/+0 bonus for each number of Equipment, up to
	// three)
	for (int n = 1; n <= 3; ++n)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new EquipmentAttachedComparer(n),
				Power(+2), Life(+0), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// You may pay {0} rather than pay the equip cost of the first equip ability you activate each turn.
	// Not implemented: the engine can't change the cost of equip abilities.
}

//____________________________________________________________________________
//
CDrizztDoUrdenCard::CDrizztDoUrdenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Drizzt Do'Urden"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elf, Ranger), nID,
		_T("3") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// When Drizzt enters, create Guenhwyvar, a legendary 4/1 green Cat creature token with trample.
	AddEnterTrigger(this, &CDrizztDoUrdenCard::BeforeToken);

	// Whenever a creature dies, if it had power greater than Drizzt's power, put a number of +1/+1 counters on Drizzt equal to the
	// difference.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDrizztDoUrdenCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDrizztDoUrdenCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CDrizztDoUrdenCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Guenhwyvar"), 55209, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CDrizztDoUrdenCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || pCreature == this)
		return false;
	int nDifference = (int)pCreature->GetLastKnownPower() - (int)GetPower();
	if (nDifference <= 0)
		return false;
	triggerContext.nValue1 = (DWORD)nDifference;
	return true;
}

bool CDrizztDoUrdenCard::BeforeCounters(CAbilityAction* pAction)
{
	int nCount = GetTriggerValue1(pAction);
	if (nCount > 0 && GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, nCount);
	return true;
}

//____________________________________________________________________________
//
CFaridehDevilsChosenCard::CFaridehDevilsChosenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Farideh, Devil's Chosen"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Tiefling, Warlock), nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
{
	// Dark One's Own Luck - Whenever you roll one or more dice, Farideh gains flying and menace until end of turn. If any of those
	// results was 10 or higher, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(DIE_ROLL_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFaridehDevilsChosenCard::SetRollContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFaridehDevilsChosenCard::BeforeLuck));
	AddAbility(cpAbility.GetPointer());
}

bool CFaridehDevilsChosenCard::SetRollContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	triggerContext.nValue1 = (DWORD)CDiceSupport::GetLastResult(GetController());
	return true;
}

bool CFaridehDevilsChosenCard::BeforeLuck(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 0, CreatureKeyword::Flying | CreatureKeyword::CantBeBlockedBy1);
	if (GetTriggerValue1(pAction) >= 10)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGretchenTitchwillowCard::CGretchenTitchwillowCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gretchen Titchwillow"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Halfling, Druid), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(0), Life(4))
{
	// {2}{G}{U}: Draw a card. You may put a land card from your hand onto the battlefield.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("{2}{G}{U}: Draw a card. You may put a land card from your hand onto the battlefield. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGretchenTitchwillowCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CGretchenTitchwillowCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("lands")), ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CHamaPasharRuinSeekerCard::CHamaPasharRuinSeekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hama Pashar, Ruin Seeker"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Room abilities of dungeons you own trigger an additional time. (in the core: CDungeonSupport checks Hama Pashar by name)
}

//____________________________________________________________________________
//
CIronGolemCard::CIronGolemCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Iron Golem"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("4"), Power(5), Life(3))
{
	// Vigilance. This creature attacks or blocks each combat if able.
	// Partial: it attacks each combat if able (there is no "blocks if able").
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddMustAttackEachCombat(FALSE);
}

//____________________________________________________________________________
//
CKalainReclusivePainterCard::CKalainReclusivePainterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kalain, Reclusive Painter"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Human, Elf, Bard), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, Power(1), Life(2))
{
	// When Kalain enters, create a Treasure token.
	AddEnterTrigger(this, &CKalainReclusivePainterCard::BeforeTreasure);

	// Other creatures you control enter with an additional +1/+1 counter on them for each mana from a Treasure spent to cast them.
	// Not implemented: the engine doesn't know which mana was spent.
}

bool CKalainReclusivePainterCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKrydleofBaldursGateCard::CKrydleofBaldursGateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Krydle of Baldur's Gate"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Human, Elf, Rogue), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(3))
{
	// Whenever Krydle deals combat damage to a player, that player loses 1 life and mills a card, then you gain 1 life and scry 1.
	{
		counted_ptr<AfrCombatDamageAbility> cpAbility(::CreateObject<AfrCombatDamageAbility>(this));
		cpAbility->SetOptionalType(AfrCombatDamageAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetContextFunction(AfrCombatDamageAbility::ContextFunction(this, &CKrydleofBaldursGateCard::SetDamageContext));
		cpAbility->SetBeforeResolveSelectionCallback(AfrCombatDamageAbility::BeforeResolveSelectionCallback(this, &CKrydleofBaldursGateCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}
	// Whenever you attack, you may pay {2}. If you do, target creature can't be blocked this turn. (once the attackers are declared)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::DeclareAttackersStep2));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetResolutionCost(_T("2"));
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKrydleofBaldursGateCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKrydleofBaldursGateCard::BeforeUnblockable));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKrydleofBaldursGateCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue2 = (DWORD)pPlayer;
	return pPlayer != NULL;
}

bool CKrydleofBaldursGateCard::BeforeDrain(AfrCombatDamageAbility::TriggeredActionType* pAction)
{
	CPlayer* pPlayer = (CPlayer*)pAction->GetTriggerContext().nValue2;
	CPlayer* pController = pAction->GetController();
	if (pPlayer)
	{
		LoseLife(this, pPlayer, 1);
		Mill(pPlayer, 1);
	}
	GainLife(this, pController, 1);
	CScryModifier(GetGame(), 1, this).ApplyTo(pController);
	return true;
}

bool CKrydleofBaldursGateCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	// You attacked with at least one creature (as Sparring Regimen)
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->IsAttacking())
			return true;
	}
	return false;
}

bool CKrydleofBaldursGateCard::BeforeUnblockable(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Unblockable);
	return false;
}

//____________________________________________________________________________
//
CMinscBelovedRangerCard::CMinscBelovedRangerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Minsc, Beloved Ranger"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Ranger), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// When Minsc enters, create Boo, a legendary 1/1 red Hamster creature token with trample and haste.
	AddEnterTrigger(this, &CMinscBelovedRangerCard::BeforeBoo);

	// {X}: Until end of turn, target creature you control has base power and toughness X/X and becomes a Giant in addition to its
	// other types. Activate only as a sorcery.
	// Partial: it doesn't become a Giant.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));
	cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMinscBelovedRangerCard::BeforeGiant));
	AddAbility(cpAbility.GetPointer());
}

bool CMinscBelovedRangerCard::BeforeBoo(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Boo"), 55210, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CMinscBelovedRangerCard::BeforeGiant(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		SetBasePowerToughness(targets.GetAt(i), nX, nX, TRUE);
	return true;
}

//____________________________________________________________________________
//
COrcusPrinceofUndeathCard::COrcusPrinceofUndeathCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Orcus, Prince of Undeath"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Demon), nID,
		_T("2") BLACK_MANA_TEXT RED_MANA_TEXT, Power(5), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &COrcusPrinceofUndeathCard::OnSelected))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &COrcusPrinceofUndeathCard::OnZoneChanged))
	, m_nX(0)
	, m_nEnteredX(0)
	, m_nRemaining(0)
	, m_nCount(0)
{
	// Flying, trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// {X}{2}{B}{R} (as Ivy Elemental: the main spell can't be cast, the X spell remembers X)
	AddPlayableIf(this, GetSpells().GetAt(0), &COrcusPrinceofUndeathCard::Never);
	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(this, AbilityType::Creature, _T("2") BLACK_MANA_TEXT RED_MANA_TEXT));
	cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COrcusPrinceofUndeathCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// When Orcus enters, choose one -
	// - Each other creature gets -X/-X until end of turn. You lose X life.
	// - Return up to X target creature cards with total mana value X or less from your graveyard to the battlefield. They gain haste
	//   until end of turn.
	// Partial: the mode and the cards are chosen as the ability resolves (the cards aren't targeted).
	AddEnterTrigger(this, &COrcusPrinceofUndeathCard::BeforeChoose);
}

bool COrcusPrinceofUndeathCard::BeforeResolution(CAbilityAction* pAction)
{
	m_nX = GetX(pAction);
	return true;
}

void COrcusPrinceofUndeathCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield)
	{
		m_nEnteredX = moveType == MoveType::Cast ? m_nX : 0;
		m_nX = 0;
	}
}

bool COrcusPrinceofUndeathCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry shrink;
	shrink.dwContext = 1;
	shrink.strText.Format(_T("Each other creature gets -%d/-%d until end of turn. You lose %d life"), m_nEnteredX, m_nEnteredX, m_nEnteredX);
	entries.push_back(shrink);
	SelectionEntry reanimate;
	reanimate.dwContext = 2;
	reanimate.strText.Format(_T("Return up to %d creature cards with total mana value %d or less from your graveyard"), m_nEnteredX, m_nEnteredX);
	entries.push_back(reanimate);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), SELECTION_MODE);
	return true;
}

void COrcusPrinceofUndeathCard::RequestNextCard(CPlayer* pPlayer)
{
	std::vector<SelectionEntry> entries;
	if (m_nCount > 0)
	{
		CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			if (!pCard->GetCardType().IsCreature() || pCard->GetConvertedManaCost() > m_nRemaining)
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Return %s"), (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (entries.empty())
		return;

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't return more cards");
	entries.push_back(none);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pPlayer, SELECTION_CARD);
}

void COrcusPrinceofUndeathCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext1 == SELECTION_MODE)
		{
			int nX = m_nEnteredX;
			if (it->dwContext == 1)
			{
				if (nX > 0)
				{
					for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
					{
						CCountedCardContainer creatures;
						GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
						for (int i = 0; i < creatures.GetSize(); ++i)
							if (creatures.GetAt(i) != this)
								PumpCreature(creatures.GetAt(i), -nX, -nX);
					}
					LoseLife(this, pSelectionPlayer, nX);
				}
			}
			else
			{
				m_nRemaining = nX;
				m_nCount = nX;
				RequestNextCard(pSelectionPlayer);
			}
			return;
		}

		CCard* pCard = (CCard*)it->dwContext;
		if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
			return;

		m_nRemaining -= pCard->GetConvertedManaCost();
		--m_nCount;
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);
		RequestNextCard(pSelectionPlayer);
		return;
	}
}

//____________________________________________________________________________
//
CShessraDeathsWhisperCard::CShessraDeathsWhisperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shessra, Death's Whisper"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Human, Elf, Warlock), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(1), Life(3))
{
	// Bewitching Whispers - When Shessra enters, target creature blocks this turn if able.
	// Not implemented: there is no "blocks if able".

	// Whispers of the Grave - At the beginning of your end step, if a creature died this turn, you may pay 2 life. If you do, draw a
	// card. (the life is paid as the optional ability resolves)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CShessraDeathsWhisperCard::SetDiedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShessraDeathsWhisperCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CShessraDeathsWhisperCard::SetDiedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetCertainTypeDiedCount(CardType::Creature) > 0;
}

bool CShessraDeathsWhisperCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	LoseLife(this, pController, 2);
	DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CTargNarDemonFangGnollCard::CTargNarDemonFangGnollCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Targ Nar, Demon-Fang Gnoll"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Gnoll), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Pack tactics - Whenever Targ Nar attacks, if you attacked with creatures with total power 6 or greater this combat, attacking
	// creatures get +1/+0 until end of turn.
	AddSelfAttackTrigger(this, &CTargNarDemonFangGnollCard::BeforePack);

	// {2}{R}{G}: Double Targ Nar's power and toughness until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") RED_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("{2}{R}{G}: Double Targ Nar's power and toughness until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTargNarDemonFangGnollCard::BeforeDouble));
	AddAbility(cpAbility.GetPointer());
}

bool CTargNarDemonFangGnollCard::BeforePack(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (TotalAttackingPower(pController) < 6)
		return true;

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
			if (pCreature && pCreature->IsAttacking())
				PumpCreature(pCreature, 1, 0);
		}
	}
	return true;
}

bool CTargNarDemonFangGnollCard::BeforeDouble(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		DoublePowerToughness(this);
	return true;
}

//____________________________________________________________________________
//
CTiamatCard::CTiamatCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Tiamat"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dragon, God), nID,
		_T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(7))
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CTiamatCard::OnCardsSelected))
{
	// When Tiamat enters, if you cast it, search your library for up to five Dragon cards not named Tiamat that each have different
	// names, reveal them, put them into your hand, then shuffle. (one entry for each name)
	AddEnterIfTrigger(this, &CTiamatCard::SetEnterContext, &CTiamatCard::BeforeSearch);
}

bool CTiamatCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CTiamatCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CreatureTypeComparer dragon(CREATURE_TYPE(Dragon), false);
	std::set<CString> names;
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pLibrary->GetSize(); ++i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		CString strName = pCard->GetCardName(FALSE);
		if (!dragon(pCard) || strName == _T("Tiamat") || names.find(strName) != names.end())
			continue;
		names.insert(strName);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), (LPCTSTR)strName);
		entries.push_back(entry);
	}

	if (entries.empty())
		pLibrary->Shuffle();
	else
		m_CardSelection.AddSelectionRequest(entries, 0, entries.size() < 5 ? (int)entries.size() : 5, this, pController);
	return true;
}

void CTiamatCard::OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && pCard->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
	pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
}

//____________________________________________________________________________
//
CTrelasarraMoonDancerCard::CTrelasarraMoonDancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Trelasarra, Moon Dancer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elf, Cleric), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you gain life, put a +1/+1 counter on Trelasarra and scry 1.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTrelasarraMoonDancerCard::SetLifeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTrelasarraMoonDancerCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CTrelasarraMoonDancerCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife;
}

bool CTrelasarraMoonDancerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTriumphantAdventurerCard::CTriumphantAdventurerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Triumphant Adventurer"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(1))
	, m_DuringYourTurn(this)
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// During your turn, this creature has first strike. (CDuringYourTurnSupport)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+0), Life(+0), CreatureKeyword::FirstStrike));
		AddAbility(cpAbility.GetPointer());
		m_DuringYourTurn.Add(cpAbility.GetPointer());
	}
	m_DuringYourTurn.AddTurnTriggers();

	// Whenever this creature attacks, venture into the dungeon.
	AddSelfAttackTrigger(this, &CTriumphantAdventurerCard::BeforeVenture);
}

bool CTriumphantAdventurerCard::BeforeVenture(CAbilityAction* pAction)
{
	CDungeonSupport::Venture(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
