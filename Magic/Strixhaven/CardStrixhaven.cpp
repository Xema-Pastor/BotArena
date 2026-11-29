#include "stdafx.h"
#include "CardStrixhaven.h"

#define new DEBUG_NEW

#define DEFINE_CARD(C)	\
	if (!_tcslen(strCardName))	\
	{ cardClassNames.push_back(_T(#C)); }	\
	else	\
	if (!_tcsicmp(strCardName, _T(#C))) { cpCard = counted_ptr<CCard>(new C(pGame, uID)); break; }

//____________________________________________________________________________
//
// Helpers (from Ixalan, see no_vale/PATRONES_MOTOR.md)

// Sagas (as Dominaria and M19)
#define SAGA_CHAPTER(n, C, f)	m_Saga.AddChapter(n, CAbility::ResolutionStartedCallback(this, &C::f))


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

//____________________________________________________________________________
//
// Strixhaven helpers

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

// Learn: see CLearnSupport in the .h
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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CAccessTunnelCard);
		DEFINE_CARD(CArchwayCommonsCard);
		DEFINE_CARD(CFrostboilSnarlCard);
		DEFINE_CARD(CFurycalmSnarlCard);
		DEFINE_CARD(CNecroblossomSnarlCard);
		DEFINE_CARD(CShineshadowSnarlCard);
		DEFINE_CARD(CVineglimmerSnarlCard);
		DEFINE_CARD(CHallOfOraclesCard);
		DEFINE_CARD(CLoreholdCampusCard);
		DEFINE_CARD(CPrismariCampusCard);
		DEFINE_CARD(CQuandrixCampusCard);
		DEFINE_CARD(CSilverquillCampusCard);
		DEFINE_CARD(CWitherbloomCampusCard);
		DEFINE_CARD(CTheBiblioplexCard);
		DEFINE_CARD(CKasminaEnigmaSageCard);
		DEFINE_CARD(CMilaCraftyCompanionCard);
		DEFINE_CARD(CLukkaWaywardBonderCard);
		DEFINE_CARD(CProfessorOnyxCard);
		DEFINE_CARD(CRowanScholarofSparksCard);
		DEFINE_CARD(CWillScholarofFrostCard);
		DEFINE_CARD(CDetentionVortexCard);
		DEFINE_CARD(CDramaticFinaleCard);
		DEFINE_CARD(CLoreholdExcavationCard);
		DEFINE_CARD(CSparringRegimenCard);
		DEFINE_CARD(CLetterOfAcceptanceCard);
		DEFINE_CARD(CPestilentCauldronCard);
		DEFINE_CARD(CRestorativeBurstCard);
		DEFINE_CARD(CPoetsQuillCard);
		DEFINE_CARD(CSpellSatchelCard);
		DEFINE_CARD(CStrixhavenStadiumCard);
		DEFINE_CARD(CTeamPennantCard);
		DEFINE_CARD(CZephyrBootsCard);
		DEFINE_CARD(CAcademicProbationCard);
		DEFINE_CARD(CAetherHelixCard);
		DEFINE_CARD(CBasicConjurationCard);
		DEFINE_CARD(CBlotOutTheSkyCard);
		DEFINE_CARD(CBodyOfResearchCard);
		DEFINE_CARD(CConfrontThePastCard);
		DEFINE_CARD(CContainmentBreachCard);
		DEFINE_CARD(CCrackleWithPowerCard);
		DEFINE_CARD(CCramSessionCard);
		DEFINE_CARD(CCullingRitualCard);
		DEFINE_CARD(CCulminationOfStudiesCard);
		DEFINE_CARD(CDeadlyBrewCard);
		DEFINE_CARD(CDevastatingMasteryCard);
		DEFINE_CARD(CDevouringTendrilsCard);
		DEFINE_CARD(CDraconicInterventionCard);
		DEFINE_CARD(CDragonsApproachCard);
		DEFINE_CARD(CElementalMasterpieceCard);
		DEFINE_CARD(CElementalSummoningCard);
		DEFINE_CARD(CEmergentSequenceCard);
		DEFINE_CARD(CEnvironmentalSciencesCard);
		DEFINE_CARD(CEssenceInfusionCard);
		DEFINE_CARD(CExhilaratingElocutionCard);
		DEFINE_CARD(CExpandedAnatomyCard);
		DEFINE_CARD(CExponentialGrowthCard);
		DEFINE_CARD(CFerventMasteryCard);
		DEFINE_CARD(CFieldTripCard);
		DEFINE_CARD(CFractalSummoningCard);
		DEFINE_CARD(CGoBlankCard);
		DEFINE_CARD(CGoldenRatioCard);
		DEFINE_CARD(CGuidingVoiceCard);
		DEFINE_CARD(CHumiliateCard);
		DEFINE_CARD(CHuntForSpecimensCard);
		DEFINE_CARD(CIgneousInspirationCard);
		DEFINE_CARD(CIlluminateHistoryCard);
		DEFINE_CARD(CIngeniousMasteryCard);
		DEFINE_CARD(CInklingSummoningCard);
		DEFINE_CARD(CIntroductionToAnnihilationCard);
		DEFINE_CARD(CIntroductionToProphecyCard);
		DEFINE_CARD(CLeylineInvocationCard);
		DEFINE_CARD(CMageDuelCard);
		DEFINE_CARD(CMageHuntersOnslaughtCard);
		DEFINE_CARD(CMascotExhibitionCard);
		DEFINE_CARD(CMascotInterceptionCard);
		DEFINE_CARD(CMentorsGuidanceCard);
		DEFINE_CARD(CMultipleChoiceCard);
		DEFINE_CARD(CNecroticFumesCard);
		DEFINE_CARD(CPestSummoningCard);
		DEFINE_CARD(CPigmentStormCard);
		DEFINE_CARD(CReconstructHistoryCard);
		DEFINE_CARD(CReduceToMemoryCard);
		DEFINE_CARD(CRipApartCard);
		DEFINE_CARD(CRiseOfExtusCard);
		DEFINE_CARD(CSecretRendezvousCard);
		DEFINE_CARD(CSerpentineCurveCard);
		DEFINE_CARD(CSilverquillCommandCard);
		DEFINE_CARD(CSolveTheEquationCard);
		DEFINE_CARD(CSpiritSummoningCard);
		DEFINE_CARD(CStartFromScratchCard);
		DEFINE_CARD(CTeachingsOfTheArchaicsCard);
		DEFINE_CARD(CTemptedByTheOriqCard);
		DEFINE_CARD(CThrillingDiscoveryCard);
		DEFINE_CARD(CVerdantMasteryCard);
		DEFINE_CARD(CWitherbloomCommandCard);
		DEFINE_CARD(CAcademicDisputeCard);
		DEFINE_CARD(CArcaneSubtractionCard);
		DEFINE_CARD(CEnthusiasticStudyCard);
		DEFINE_CARD(CBeamingDefianceCard);
		DEFINE_CARD(CBigPlayCard);
		DEFINE_CARD(CChargeThroughCard);
		DEFINE_CARD(CClosingStatementCard);
		DEFINE_CARD(CCrushingDisappointmentCard);
		DEFINE_CARD(CCurateCard);
		DEFINE_CARD(CEurekaMomentCard);
		DEFINE_CARD(CExplosiveWelcomeCard);
		DEFINE_CARD(CFlunkCard);
		DEFINE_CARD(CFortifyingDraughtCard);
		DEFINE_CARD(CHarnessInfinityCard);
		DEFINE_CARD(CHeatedDebateCard);
		DEFINE_CARD(CMortalitySpearCard);
		DEFINE_CARD(CResculptCard);
		DEFINE_CARD(CSquareUpCard);
		DEFINE_CARD(CSuddenBreakthroughCard);
		DEFINE_CARD(CTeachByExampleCard);
		DEFINE_CARD(CTendThePestsCard);
		DEFINE_CARD(CBalefulMasteryCard);
		DEFINE_CARD(CBuryInBooksCard);
		DEFINE_CARD(CCreativeOutburstCard);
		DEFINE_CARD(CDecisiveDenialCard);
		DEFINE_CARD(CDefendTheCampusCard);
		DEFINE_CARD(CDivideByZeroCard);
		DEFINE_CARD(CExpelCard);
		DEFINE_CARD(CFirstDayOfClassCard);
		DEFINE_CARD(CFractureCard);
		DEFINE_CARD(CInfuseWithVitalityCard);
		DEFINE_CARD(CLashOfMaliceCard);
		DEFINE_CARD(CLoreholdCommandCard);
		DEFINE_CARD(CMagmaOpusCard);
		DEFINE_CARD(CMakeYourMarkCard);
		DEFINE_CARD(CPlumbTheForbiddenCard);
		DEFINE_CARD(CPopQuizCard);
		DEFINE_CARD(CPracticalResearchCard);
		DEFINE_CARD(CPrismariCommandCard);
		DEFINE_CARD(CProfessorsWarningCard);
		DEFINE_CARD(CQuandrixCommandCard);
		DEFINE_CARD(CRejectCard);
		DEFINE_CARD(CRushedRebirthCard);
		DEFINE_CARD(CSemestersEndCard);
		DEFINE_CARD(CShowOfConfidenceCard);
		DEFINE_CARD(CSnowDayCard);
		DEFINE_CARD(CStudyBreakCard);
		DEFINE_CARD(CTangletrapCard);
		DEFINE_CARD(CTestOfTalentsCard);
		DEFINE_CARD(CUmbralJukeCard);
		DEFINE_CARD(CVanishingVerseCard);
		DEFINE_CARD(CAgelessGuardianCard);
		DEFINE_CARD(CCleverLumimancerCard);
		DEFINE_CARD(CCombatProfessorCard);
		DEFINE_CARD(CDuelingCoachCard);
		DEFINE_CARD(CEagerFirstYearCard);
		DEFINE_CARD(CEliteSpellbinderCard);
		DEFINE_CARD(CLeoninLightscribeCard);
		DEFINE_CARD(CMavindaStudentsAdvocateCard);
		DEFINE_CARD(CPilgrimOfTheAgesCard);
		DEFINE_CARD(CPillardropRescuerCard);
		DEFINE_CARD(CProfessorOfSymbologyCard);
		DEFINE_CARD(CSelflessGlyphweaverCard);
		DEFINE_CARD(CDeadlyVanityCard);
		DEFINE_CARD(CShaileDeanOfRadianceCard);
		DEFINE_CARD(CEmbroseDeanOfShadowCard);
		DEFINE_CARD(CStarPupilCard);
		DEFINE_CARD(CStonebindersFamiliarCard);
		DEFINE_CARD(CStoneriseSpiritCard);
		DEFINE_CARD(CStrictProctorCard);
		DEFINE_CARD(CThunderousOratorCard);
		DEFINE_CARD(CAccomplishedAlchemistCard);
		DEFINE_CARD(CAugmenterPugilistCard);
		DEFINE_CARD(CEchoingEquationCard);
		DEFINE_CARD(CBayouGroffCard);
		DEFINE_CARD(CBlexVexingPestCard);
		DEFINE_CARD(CSearchForBlexCard);
		DEFINE_CARD(CBookwurmCard);
		DEFINE_CARD(CDragonsguardEliteCard);
		DEFINE_CARD(CGnarledProfessorCard);
		DEFINE_CARD(CHonorTrollCard);
		DEFINE_CARD(CKarokWranglerCard);
		DEFINE_CARD(CKianneDeanOfSubstanceCard);
		DEFINE_CARD(CImbrahamDeanOfTheoryCard);
		DEFINE_CARD(CMasterSymmetristCard);
		DEFINE_CARD(COvergrownArchCard);
		DEFINE_CARD(CProfessorOfZoomancyCard);
		DEFINE_CARD(CRecklessAmplimancerCard);
		DEFINE_CARD(CScurridColonyCard);
		DEFINE_CARD(CSpinedKarokCard);
		DEFINE_CARD(CSpringmaneCervinCard);
		DEFINE_CARD(CArdentDustspeakerCard);
		DEFINE_CARD(CBloodAgeGeneralCard);
		DEFINE_CARD(CConspiracyTheoristCard);
		DEFINE_CARD(CEfreetFlamepainterCard);
		DEFINE_CARD(CFlamescrollCelebrantCard);
		DEFINE_CARD(CRevelInSilenceCard);
		DEFINE_CARD(CFumingEffigyCard);
		DEFINE_CARD(CHallMonitorCard);
		DEFINE_CARD(CIllustriousHistorianCard);
		DEFINE_CARD(CPillardropWardenCard);
		DEFINE_CARD(CPlarggDeanOfChaosCard);
		DEFINE_CARD(CAugustaDeanOfOrderCard);
		DEFINE_CARD(CRetrieverPhoenixCard);
		DEFINE_CARD(CStormKilnArtistCard);
		DEFINE_CARD(CTomeShredderCard);
		DEFINE_CARD(CTwinscrollShamanCard);
		DEFINE_CARD(CArrogantPoetCard);
		DEFINE_CARD(CBrackishTrudgeCard);
		DEFINE_CARD(CCallousBloodmageCard);
		DEFINE_CARD(CEyetwitchCard);
		DEFINE_CARD(CLeechFanaticCard);
		DEFINE_CARD(CMageHunterCard);
		DEFINE_CARD(CNoviceDissectorCard);
		DEFINE_CARD(COriqLoremageCard);
		DEFINE_CARD(CPromisingDuskmageCard);
		DEFINE_CARD(CSedgemoorWitchCard);
		DEFINE_CARD(CSpecterOfTheFensCard);
		DEFINE_CARD(CTenuredInkcasterCard);
		DEFINE_CARD(CUnwillingIngredientCard);
		DEFINE_CARD(CValentinDeanOfTheVeinCard);
		DEFINE_CARD(CLisetteDeanOfTheRootCard);
		DEFINE_CARD(CArchmageEmeritusCard);
		DEFINE_CARD(CBurrogBefuddlerCard);
		DEFINE_CARD(CDreamStrixCard);
		DEFINE_CARD(CFrostTricksterCard);
		DEFINE_CARD(CJadziOracleOfArcaviosCard);
		DEFINE_CARD(CJourneyToTheOracleCard);
		DEFINE_CARD(CKelpieGuideCard);
		DEFINE_CARD(CSoothsayerAdeptCard);
		DEFINE_CARD(CSymmetrySageCard);
		DEFINE_CARD(CTorrentSculptorCard);
		DEFINE_CARD(CFlamethrowerSonataCard);
		DEFINE_CARD(CUvildaDeanOfPerfectionCard);
		DEFINE_CARD(CNassariDeanOfExpressionCard);
		DEFINE_CARD(CVortexRunnerCard);
		DEFINE_CARD(CWaterfallAerialistCard);
		DEFINE_CARD(CWormholeSerpentCard);
		DEFINE_CARD(CBeledrosWitherbloomCard);
		DEFINE_CARD(CBiblioplexAssistantCard);
		DEFINE_CARD(CBiomathematicianCard);
		DEFINE_CARD(CBladeHistorianCard);
		DEFINE_CARD(CBloodResearcherCard);
		DEFINE_CARD(CCampusGuideCard);
		DEFINE_CARD(CCodieVociferousCodexCard);
		DEFINE_CARD(CCogworkArchivistCard);
		DEFINE_CARD(CDaemogothTitanCard);
		DEFINE_CARD(CDaemogothWoeEaterCard);
		DEFINE_CARD(CDinaSoulSteeperCard);
		DEFINE_CARD(CElementalExpressionistCard);
		DEFINE_CARD(CExtusOriqOverlordCard);
		DEFINE_CARD(CAwakenTheBloodAvatarCard);
		DEFINE_CARD(CGalazethPrismariCard);
		DEFINE_CARD(CHofriGhostforgeCard);
		DEFINE_CARD(CKillianInkDuelistCard);
		DEFINE_CARD(CLoreholdApprenticeCard);
		DEFINE_CARD(CLoreholdPledgemageCard);
		DEFINE_CARD(CMaelstromMuseCard);
		DEFINE_CARD(CManifestationSageCard);
		DEFINE_CARD(CMolderingKarokCard);
		DEFINE_CARD(CNeedlethornDrakeCard);
		DEFINE_CARD(COggyarBattleSeerCard);
		DEFINE_CARD(COwlinShieldmageCard);
		DEFINE_CARD(CPrismariApprenticeCard);
		DEFINE_CARD(CPrismariPledgemageCard);
		DEFINE_CARD(CQuandrixApprenticeCard);
		DEFINE_CARD(CQuandrixCultivatorCard);
		DEFINE_CARD(CQuandrixPledgemageCard);
		DEFINE_CARD(CQuintoriusFieldHistorianCard);
		DEFINE_CARD(CRadiantScrollwielderCard);
		DEFINE_CARD(CReflectiveGolemCard);
		DEFINE_CARD(CRelicSlothCard);
		DEFINE_CARD(CReturnedPastcallerCard);
		DEFINE_CARD(CRoothaMercurialArtistCard);
		DEFINE_CARD(CShadewingLaureateCard);
		DEFINE_CARD(CShadrixSilverquillCard);
		DEFINE_CARD(CSilverquillApprenticeCard);
		DEFINE_CARD(CSilverquillPledgemageCard);
		DEFINE_CARD(CSilverquillSilencerCard);
		DEFINE_CARD(CSpectacleMageCard);
		DEFINE_CARD(CSpitefulSquadCard);
		DEFINE_CARD(CStoneboundMentorCard);
		DEFINE_CARD(CTanazirQuandrixCard);
		DEFINE_CARD(CVelomachusLoreholdCard);
		DEFINE_CARD(CVenerableWarsingerCard);
		DEFINE_CARD(CWanderingArchaicCard);
		DEFINE_CARD(CExploreTheVastlandsCard);
		DEFINE_CARD(CWitherbloomApprenticeCard);
		DEFINE_CARD(CWitherbloomPledgemageCard);
		DEFINE_CARD(CZimoneQuandrixProdigyCard);
		DEFINE_CARD(CExcavatedWallCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
// Lands

CSnarlBase::CSnarlBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strFilterName, LPCTSTR strFilterNames,
	CardType landTypes, LPCTSTR strMana1, LPCTSTR strMana2)
	: CNonbasicLandCard(pGame, strCardName, nID, CardType::NonbasicLand)
	, m_CardFilter(strFilterName, strFilterNames, new CardTypeComparer(landTypes, false))
{
	// As this land enters, you may reveal a <type 1> or <type 2> card from your hand. If you don't, this land enters tapped.
	// (as Port Town: the reveal is done by Card.cpp for the lands named "... Snarl")
	GetCardKeyword()->AddMovementReplacement(FALSE, ZoneId::_AllZones, ZoneId::Battlefield, MoveType::Others, 1, _T("reveal"), &m_CardFilter);

	// {T}: Add {C1} or {C2}.
	AddTapManaAbility(this, strMana1);
	AddTapManaAbility(this, strMana2);
}

CCampusBase::CCampusBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2)
	: CNonbasicLandCard(pGame, strCardName, nID, CardType::NonbasicLand)
{
	// This land enters tapped.
	SetIntoPlayTapped();

	// {T}: Add {C1} or {C2}.
	AddTapManaAbility(this, strMana1);
	AddTapManaAbility(this, strMana2);

	// {4}, {T}: Scry 1.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Scry 1. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCampusBase::BeforeScry));
	AddAbility(cpAbility.GetPointer());
}

bool CCampusBase::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CAccessTunnelCard::CAccessTunnelCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Access Tunnel"), nID, CardType::NonbasicLand)
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {3}, {T}: Target creature with power 3 or less can't be blocked this turn.
	counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
			_T("3"),
			Power(+0), Life(+0),
			CreatureKeyword::Unblockable, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable));

	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new CreaturePowerComparer<std::less_equal<int>>(3));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CArchwayCommonsCard::CArchwayCommonsCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Archway Commons"), nID, CardType::NonbasicLand)
{
	// This land enters tapped.
	SetIntoPlayTapped();

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// When this land enters, sacrifice it unless you pay {1}. (as Gateway Plaza and Rupture Spire)
	typedef
		TTriggeredAbility< CTriggeredCreateTemporaryAbilityAbility, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback,
						   &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetCreateAbilityCallback(
		CCreateTempTriggeredAbilityAbility::CreateAbilityCallback2(this,
			&CArchwayCommonsCard::CreateTemporaryAbility), _T("1"),
		CCreateTempTriggeredAbilityAbility::PreRemoveAbilityCallback(this,
			&CArchwayCommonsCard::PreRemoveAbilityCallback));

	cpAbility->AddAbilityTag(AbilityTag(ZoneId::Battlefield, ZoneId::Graveyard));
	AddAbility(cpAbility.GetPointer());
}

CCard* CArchwayCommonsCard::CreateTemporaryAbility()
{
	return this;
}

void CArchwayCommonsCard::PreRemoveAbilityCallback(CCard* pCard, CPlayer* pTriggeredPlayer)
{
	CMoveCardModifier modifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice);
	modifier.ApplyTo(pCard);
}

//____________________________________________________________________________
//
CFrostboilSnarlCard::CFrostboilSnarlCard(CGame* pGame, UINT nID)
	: CSnarlBase(pGame, _T("Frostboil Snarl"), nID, _T("an Island or a Mountain"), _T("Islands or Mountains"),
		CardType::Island | CardType::Mountain, BLUE_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CFurycalmSnarlCard::CFurycalmSnarlCard(CGame* pGame, UINT nID)
	: CSnarlBase(pGame, _T("Furycalm Snarl"), nID, _T("a Mountain or a Plains"), _T("Mountains or Plains"),
		CardType::Mountain | CardType::Plains, RED_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CNecroblossomSnarlCard::CNecroblossomSnarlCard(CGame* pGame, UINT nID)
	: CSnarlBase(pGame, _T("Necroblossom Snarl"), nID, _T("a Swamp or a Forest"), _T("Swamps or Forests"),
		CardType::Swamp | CardType::Forest, BLACK_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CShineshadowSnarlCard::CShineshadowSnarlCard(CGame* pGame, UINT nID)
	: CSnarlBase(pGame, _T("Shineshadow Snarl"), nID, _T("a Plains or a Swamp"), _T("Plains or Swamps"),
		CardType::Plains | CardType::Swamp, WHITE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CVineglimmerSnarlCard::CVineglimmerSnarlCard(CGame* pGame, UINT nID)
	: CSnarlBase(pGame, _T("Vineglimmer Snarl"), nID, _T("a Forest or an Island"), _T("Forests or Islands"),
		CardType::Forest | CardType::Island, GREEN_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CHallOfOraclesCard::CHallOfOraclesCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Hall of Oracles"), nID, CardType::NonbasicLand)
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {1}, {T}: Add one mana of any color.
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpMana(
			::CreateObject<CManaProductionAbility>(this, _T("1"), AbilityType::Activated, colors[i]));
		cpMana->AddTapCost();
		AddAbility(cpMana.GetPointer());
	}

	// {T}: Put a +1/+1 counter on target creature. Activate only as a sorcery and only if you've cast an instant or sorcery
	// spell this turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
	AddPlayableIf(this, cpAbility.GetPointer(), &CHallOfOraclesCard::CanCounter);
	AddAbility(cpAbility.GetPointer());
}

BOOL CHallOfOraclesCard::CanCounter(BOOL bIncludeTricks)
{
	return GetController()->GetCertainTypeCastedCount(CardType::Instant | CardType::Sorcery) > 0;
}

//____________________________________________________________________________
//
CLoreholdCampusCard::CLoreholdCampusCard(CGame* pGame, UINT nID)
	: CCampusBase(pGame, _T("Lorehold Campus"), nID, RED_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CPrismariCampusCard::CPrismariCampusCard(CGame* pGame, UINT nID)
	: CCampusBase(pGame, _T("Prismari Campus"), nID, BLUE_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CQuandrixCampusCard::CQuandrixCampusCard(CGame* pGame, UINT nID)
	: CCampusBase(pGame, _T("Quandrix Campus"), nID, GREEN_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CSilverquillCampusCard::CSilverquillCampusCard(CGame* pGame, UINT nID)
	: CCampusBase(pGame, _T("Silverquill Campus"), nID, WHITE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CWitherbloomCampusCard::CWitherbloomCampusCard(CGame* pGame, UINT nID)
	: CCampusBase(pGame, _T("Witherbloom Campus"), nID, BLACK_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CTheBiblioplexCard::CTheBiblioplexCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("The Biblioplex"), nID, CardType::NonbasicLand)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTheBiblioplexCard::OnTopSelected))
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {2}, {T}: Look at the top card of your library. If it's an instant or sorcery card, you may reveal it and put it into
	// your hand. If you don't put the card into your hand, you may put it into your graveyard. Activate only if you have
	// exactly zero or seven cards in hand.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Look at the top card of your library. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheBiblioplexCard::BeforeLook));
	AddPlayableIf(this, cpAbility.GetPointer(), &CTheBiblioplexCard::CanLook);
	AddAbility(cpAbility.GetPointer());
}

BOOL CTheBiblioplexCard::CanLook(BOOL bIncludeTricks)
{
	int nHand = GetController()->GetZoneById(ZoneId::Hand)->GetSize();
	return nHand == 0 || nHand == 7;
}

bool CTheBiblioplexCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (!pLibrary->GetSize())
		return true;

	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);

	std::vector<SelectionEntry> entries;

	if (CardTypeComparer(CardType::Instant | CardType::Sorcery, false)(pTop))
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.cpAssociatedCard = pTop;
		entry.strText.Format(_T("Reveal %s and put it into your hand"), pTop->GetCardName());
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.cpAssociatedCard = pTop;
		entry.strText.Format(_T("Put %s into your graveyard"), pTop->GetCardName());
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 3;
		entry.cpAssociatedCard = pTop;
		entry.strText.Format(_T("Leave %s on top of your library"), pTop->GetCardName());
		entries.push_back(entry);
	}

	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController, (DWORD)pTop);
	return true;
}

void CTheBiblioplexCard::OnTopSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTop = (CCard*)dwContext1;
	if (!pTop || pTop->GetZoneId() != ZoneId::Library)
		return;

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 1)
				pTop->Move(pSelectionPlayer->GetZoneById(ZoneId::Hand), pSelectionPlayer, MoveType::Others);
			else if (it->dwContext == 2)
				pTop->Move(pSelectionPlayer->GetZoneById(ZoneId::Graveyard), pSelectionPlayer, MoveType::Others);
			return;
		}
}

//____________________________________________________________________________
//
// Planeswalkers

// Strixhaven tokens (Tokens2) and emblems (Effects)
#define FRACTAL_A_TOKEN_NAME		_T("Fractal (A)")
#define FRACTAL_A_TOKEN_ID			55196
#define ELEMENTAL_BE_TOKEN_NAME		_T("Elemental (BE)")
#define ELEMENTAL_BE_TOKEN_ID		55197

//____________________________________________________________________________
//
CKasminaEnigmaSageCard::CKasminaEnigmaSageCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Kasmina, Enigma Sage"), nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, PlaneswalkerType::Kasmina, 2)
{
	// Each other planeswalker you control has the loyalty abilities of Kasmina.
	// Not implemented: abilities can't be granted to other planeswalkers.

	// +2: Scry 1.
	AddLoyaltyAbility(this, +2, _T("+2: Scry 1. Activates"), &CKasminaEnigmaSageCard::BeforeScry);

	// -X: Create a 0/0 green and blue Fractal creature token. Put X +1/+1 counters on it.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), SpecialNumber::AnyNegative);
	cpAbility->SetAbilityText(_T("-X: Create a 0/0 green and blue Fractal creature token with X +1/+1 counters. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKasminaEnigmaSageCard::BeforeFractal));
	AddAbility(cpAbility.GetPointer());

	// -8: Search your library for an instant or sorcery card that shares a color with this planeswalker, exile that card, then
	// shuffle. You may cast that card without paying its mana cost.
	// Not implemented: a card can't be cast without paying its mana cost.
}

bool CKasminaEnigmaSageCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

bool CKasminaEnigmaSageCard::BeforeFractal(CAbilityAction* pAction)
{
	int nX = -pAction->GetCostConfigEntry().GetExtraValue();
	CreateTokensWithCounters(this, pAction->GetController(), FRACTAL_A_TOKEN_NAME, FRACTAL_A_TOKEN_ID, 1, nX);
	return true;
}

//____________________________________________________________________________
//
CMilaCraftyCompanionCard::CMilaCraftyCompanionCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Lukka, Wayward Bonder"),
		CardType::Planeswalker | CardType::Legendary | CardType::Red, 6,
		pGame, _T("Mila, Crafty Companion"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Fox), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(3))
	, m_nTurn(-1)
	, m_pAttacker(NULL)
{
	// Whenever an opponent attacks one or more planeswalkers you control, put a loyalty counter on each planeswalker you
	// control. (as Oath of Kaya; once for each attacking player and turn)
	{
		counted_ptr<AttackTriggeredAbility> cpAbility(::CreateObject<AttackTriggeredAbility>(this));

		cpAbility->SetOptionalType(AttackTriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(AttackTriggeredAbility::ContextFunction(this, &CMilaCraftyCompanionCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMilaCraftyCompanionCard::BeforeLoyalty));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a permanent you control becomes the target of a spell or ability an opponent controls, you may draw a card.
	// (as Ward: the top of the stack is the opponent's spell or ability that targets it)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
							   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, FALSE));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMilaCraftyCompanionCard::SetTargetedContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMilaCraftyCompanionCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// Lukka, Wayward Bonder {4}{R}{R} (Legendary Planeswalker): the back face enters as another object (SetSeparateBackFace),
	// the next entry of the .rc (as Valki, God of Lies)
	SetSeparateBackFace();
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Creature, _T("4") RED_MANA_TEXT RED_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts Lukka, Wayward Bonder"));
	SetBackFaceSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

bool CMilaCraftyCompanionCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	CPlaneswalkerCard* pPlaneswalker = attacked.cpPlaneswalker.GetPointer();
	if (!pCreature || !pPlaneswalker || pPlaneswalker->GetController() != GetController())
		return false;

	const CPlayer* pAttacker = pCreature->GetController();
	if (pAttacker == GetController())
		return false;

	// One or more planeswalkers: only the first attacker of that player this turn
	if (m_nTurn == GetGame()->GetGameTurnNumber() && m_pAttacker == pAttacker)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	m_pAttacker = pAttacker;
	return true;
}

bool CMilaCraftyCompanionCard::BeforeLoyalty(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer planeswalkers;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsPlaneswalker())
			planeswalkers.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < planeswalkers.GetSize(); ++i)
		CCardCounterModifier(LOYALTY_COUNTER, +1).ApplyTo(planeswalkers.GetAt(i));
	return true;
}

bool CMilaCraftyCompanionCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pByPlayer) const
{
	if (IsBackFaceUp() || !pByPlayer || pByPlayer == GetController())
		return false;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || pCard->GetController() != GetController())
		return false;

	CStack& stack = GetGame()->GetStack();
	if (!stack.GetStackSize())
		return false;

	const CStackAbilityAction* pTopAction = stack.GetTopAction();
	return pTopAction && pTopAction->GetController() == pByPlayer && CWardSupport::TargetsCard(pTopAction, pCard);
}

bool CMilaCraftyCompanionCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLukkaWaywardBonderCard::CLukkaWaywardBonderCard(CGame* pGame, UINT nID)
	: CTransformedPlaneswalkerCard(pGame, _T("Lukka, Wayward Bonder"), nID, PlaneswalkerType::Lukka, 5, CardType::Red)
{
	// +1: You may discard a card. If you do, draw a card. If a creature card was discarded this way, draw two cards instead.
	AddLoyaltyAbility(this, +1, _T("+1: You may discard a card. If you do, draw a card (two if it was a creature card). Activates"),
		&CLukkaWaywardBonderCard::BeforeRummage);

	// -2: Return target creature card from your graveyard to the battlefield. It gains haste. Exile it at the beginning of
	// your next upkeep. (as Sorin, Vengeful Bloodlord)
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpReturn(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this,
			_T(""),
			new AnyCreatureComparer,
			ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));

	cpReturn->GetCost().AddCounterCost(GetLoyaltyCounter(), -2);
	cpReturn->GetTargeting()->SetIncludeControllerCardsOnly();
	cpReturn->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpReturn->SetAbilityText(_T("-2: Return target creature card from your graveyard to the battlefield. It gains haste."));
	cpReturn->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLukkaWaywardBonderCard::BeforeReturn));
	AddAbility(cpReturn.GetPointer());

	// -7: You get an emblem with "Whenever a creature you control enters, it deals damage equal to its power to any target."
	AddEmblemLoyaltyAbility(this, -7, _T("Lukka, Wayward Bonder Emblem"), 61171,
		_T("-7: You get an emblem with \"Whenever a creature you control enters, it deals damage equal to its power to any target.\""));
}

bool CLukkaWaywardBonderCard::BeforeRummage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() >= nBefore)
		return true;

	// The discarded card is on top of the graveyard
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	CCard* pDiscarded = pGraveyard->GetSize() ? pGraveyard->GetAt(pGraveyard->GetSize() - 1) : NULL;
	DrawCards(GetGame(), pController, (pDiscarded && pDiscarded->GetCardType().IsCreature()) ? 2 : 1);
	return true;
}

bool CLukkaWaywardBonderCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	// It gains haste
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (pCreature)
		pCreature->GetCreatureKeyword()->AddHaste(FALSE);

	// Exile it at the beginning of your next upkeep
	CScheduledCardModifier pExile = CScheduledCardModifier(GetGame(),
		new CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController),
		TurnNumberDelta(-1), NodeId::UpkeepStep, false, CScheduledCardModifier::Operation::ApplyToLater,
		CScheduledCardModifier::DeltaOption::CustomPlayerTurn, pController);
	pExile.ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CProfessorOnyxCard::CProfessorOnyxCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Professor Onyx"), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, PlaneswalkerType::Liliana, 5)
	, m_GreatestPowerFilter(_T("a creature with the greatest power"), _T("creatures with the greatest power"), new GreatestPowerComparer)
	, m_TormentSelection(pGame, CSelectionSupport::SelectionCallback(this, &CProfessorOnyxCard::OnTormentSelected))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, each opponent loses 2 life and you gain 2 life.
	AddMagecraftTrigger(this, &CProfessorOnyxCard::BeforeDrain);

	// +1: You lose 1 life. Look at the top three cards of your library. Put one of them into your hand and the rest into your
	// graveyard.
	AddLoyaltyAbility(this, +1, _T("+1: You lose 1 life. Look at the top three cards of your library. Activates"),
		&CProfessorOnyxCard::BeforeLook);

	// -3: Each opponent sacrifices a creature with the greatest power among creatures that player controls.
	AddLoyaltyAbility(this, -3, _T("-3: Each opponent sacrifices a creature with the greatest power. Activates"),
		&CProfessorOnyxCard::BeforeSacrifice);

	// -8: Each opponent may discard a card. If they don't, they lose 3 life. Repeat this process six more times.
	AddLoyaltyAbility(this, -8, _T("-8: Each opponent discards a card or loses 3 life, seven times. Activates"),
		&CProfessorOnyxCard::BeforeTorment);
}

bool CProfessorOnyxCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 2, TRUE);
	return true;
}

bool CProfessorOnyxCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	LoseLife(this, pController, 1);

	// (as Ral, Izzet Viceroy)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 3, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(1), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("cards")),
		ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pController);
	return true;
}

bool CProfessorOnyxCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent != pController)
			ChooseAndMove(GetGame(), pOpponent, ZoneId::Battlefield, 1, 1, &m_GreatestPowerFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	}
	return true;
}

bool CProfessorOnyxCard::BeforeTorment(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
		{
			AskOpponent(pController, ip, 1);
			break;
		}
	return true;
}

// The opponent of index nPlayerIndex chooses (round nRound of 7); then the next round, or the next opponent
void CProfessorOnyxCard::AskOpponent(CPlayer* pController, int nPlayerIndex, int nRound)
{
	CPlayer* pOpponent = GetGame()->GetPlayer(nPlayerIndex);

	std::vector<SelectionEntry> entries;
	if (pOpponent->GetZoneById(ZoneId::Hand)->GetSize() > 0)
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("Discard a card (%d of 7)"), nRound);
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText.Format(_T("Lose 3 life (%d of 7)"), nRound);
		entries.push_back(entry);
	}

	m_TormentSelection.AddSelectionRequest(entries, 1, 1, NULL, pOpponent, (DWORD)pController, (DWORD)nPlayerIndex, (DWORD)nRound);
}

void CProfessorOnyxCard::OnTormentSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pController = (CPlayer*)dwContext1;
	int nPlayerIndex = (int)dwContext2;
	int nRound = (int)dwContext3;

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 1)
				DiscardCards(GetGame(), pSelectionPlayer, 1);
			else
				LoseLife(this, pSelectionPlayer, 3);
			break;
		}

	// Repeat this process six more times, then the next opponent
	if (nRound < 7)
	{
		AskOpponent(pController, nPlayerIndex, nRound + 1);
		return;
	}
	for (int ip = nPlayerIndex + 1; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
		{
			AskOpponent(pController, ip, 1);
			return;
		}
}

//____________________________________________________________________________
//
CRowanScholarofSparksCard::CRowanScholarofSparksCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CPlaneswalkerCard>(_T("Will, Scholar of Frost"),
		CardType::Planeswalker | CardType::Legendary | CardType::Blue, 5,
		pGame, _T("Rowan, Scholar of Sparks"), nID,
		_T("2") RED_MANA_TEXT, PlaneswalkerType::Rowan, 2)
{
	// Instant and sorcery spells you cast cost {1} less to cast.
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new CardTypeComparer(CardType::Instant | CardType::Sorcery, false), _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// +1: Rowan deals 1 damage to each opponent. If you've drawn three or more cards this turn, she deals 3 damage to each
	// opponent instead.
	AddLoyaltyAbility(this, +1, _T("+1: Rowan deals 1 damage to each opponent (3 if you've drawn three or more cards this turn). Activates"),
		&CRowanScholarofSparksCard::BeforeDamage);

	// -4: You get an emblem with "Whenever you cast an instant or sorcery spell, you may pay {2}. If you do, copy that spell.
	// You may choose new targets for the copy."
	AddEmblemLoyaltyAbility(this, -4, _T("Rowan, Scholar of Sparks Emblem"), 61172,
		_T("-4: You get an emblem with \"Whenever you cast an instant or sorcery spell, you may pay {2}. If you do, copy that spell.\""));

	// Will, Scholar of Frost {4}{U} (Legendary Planeswalker): the back face enters as another object (SetSeparateBackFace), the
	// next entry of the .rc
	SetSeparateBackFace();
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("4") BLUE_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts Will, Scholar of Frost"));
	SetBackFaceSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

bool CRowanScholarofSparksCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DamageEachOpponent(this, pController, pController->GetTurnDrawCount() >= 3 ? 3 : 1);
	return true;
}

//____________________________________________________________________________
//
CWillScholarofFrostCard::CWillScholarofFrostCard(CGame* pGame, UINT nID)
	: CTransformedPlaneswalkerCard(pGame, _T("Will, Scholar of Frost"), nID, PlaneswalkerType::Will, 4, CardType::Blue)
{
	// Instant and sorcery spells you cast cost {1} less to cast.
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new CardTypeComparer(CardType::Instant | CardType::Sorcery, false), _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// +1: Up to one target creature has base power and toughness 0/2 until your next turn.
	AddTargetLoyaltyAbility(this, +1, new AnyCreatureComparer, FALSE, Characteristic::Negative,
		&CWillScholarofFrostCard::BeforeBase)->GetTargeting()->SetSubjectCount(0, 1);

	// -3: Draw two cards.
	AddLoyaltyAbility(this, -3, _T("-3: Draw two cards. Activates"), &CWillScholarofFrostCard::BeforeDraw);

	// -7: Exile up to five target permanents. For each permanent exiled this way, its controller creates a 4/4 blue and red
	// Elemental creature token.
	AddTargetLoyaltyAbility(this, -7, new TrueCardComparer, FALSE, Characteristic::Negative,
		&CWillScholarofFrostCard::BeforeExile)->GetTargeting()->SetSubjectCount(0, 5);
}

bool CWillScholarofFrostCard::BeforeBase(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	CPlayer* pController = pAction->GetController();
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (!pCard->GetCardType().IsCreature() || pCard->GetZoneId() != ZoneId::Battlefield)
			continue;

		// Base power and toughness 0/2 (as SetBasePowerToughness), removed at the beginning of your next turn
		CPowerModifier* pPower = new CPowerModifier();
		pPower->SetPowerDelta(Power(0));
		pPower->SetToBase(TRUE);
		pPower->SetReplacement(TRUE);
		pPower->SetOneTurnOnly(FALSE);
		ApplyCreatureUntilYourNextTurn(pCard, pPower, pController);

		CLifeModifier* pLife = new CLifeModifier();
		pLife->SetLifeDelta(Life(2));
		pLife->SetToBase(TRUE);
		pLife->SetReplacement(TRUE);
		pLife->SetOneTurnOnly(FALSE);
		ApplyCreatureUntilYourNextTurn(pCard, pLife, pController);
	}
	return false;
}

bool CWillScholarofFrostCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

bool CWillScholarofFrostCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;

		CPlayer* pPlayer = pCard->GetController();
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			CTokenCreationModifier(GetGame(), ELEMENTAL_BE_TOKEN_NAME, ELEMENTAL_BE_TOKEN_ID, 1).ApplyTo(pPlayer);
	}
	return false;
}

//____________________________________________________________________________
//
// Enchantments

#define INKLING_A_TOKEN_NAME		_T("Inkling (A)")
#define INKLING_A_TOKEN_ID			55198
#define SPIRIT_U_TOKEN_NAME			_T("Spirit (U)")
#define SPIRIT_U_TOKEN_ID			55199

//____________________________________________________________________________
//
CDetentionVortexCard::CDetentionVortexCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Detention Vortex"), CardType::EnchantPermanent, nID)
	, m_CardFilter(_T("enchanted by this"), _T("enchanted by this"), new EnchantedByComparer(this))
{
	// Enchant nonland permanent. Enchanted permanent's activated abilities can't be activated. (as Faith's Fetters)
	{
		counted_ptr<CCardKeywordEnchant> cpSpell(
			::CreateObject<CCardKeywordEnchant>(this,
				WHITE_MANA_TEXT,
				new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
				CardKeyword::Null));

		CCantActivateAbilitiesModifier* pModifier = new CCantActivateAbilitiesModifier(GetGame(), &m_CardFilter);
		cpSpell->GetCardKeywordMod().LinkCardModifier(pModifier);
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

		AddSpell(cpSpell.GetPointer());
	}

	// Enchanted permanent can't attack or block.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+0), Life(+0), CreatureKeyword::CantAttack | CreatureKeyword::CantBlock));

		cpAbility->GetEnchantmentCardFilter().AddComparer(new EnchantedByComparer(this));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}: Destroy this Aura. Only your opponents may activate this ability and only as a sorcery.
	// Not implemented: the opponents can't activate the abilities of a permanent they don't control.
}

//____________________________________________________________________________
//
CDramaticFinaleCard::CDramaticFinaleCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dramatic Finale"), CardType::GlobalEnchantment, nID,
		WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_nTurn(-1)
{
	// {W/B}{W/B}{W/B}{W/B}
	AddHybridPermanentSpells(this, _T(""), 4, WHITE_MANA_TEXT, BLACK_MANA_TEXT);

	// Creature tokens you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Token, false)),
				Power(+1), Life(+1)));

		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever one or more nontoken creatures you control die, create a 2/1 white and black Inkling creature token with flying.
	// This ability triggers only once each turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddNegateComparer(new CardTypeComparer(CardType::Token, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDramaticFinaleCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDramaticFinaleCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDramaticFinaleCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	// Only once each turn
	if (m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CDramaticFinaleCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), INKLING_A_TOKEN_NAME, INKLING_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLoreholdExcavationCard::CLoreholdExcavationCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Lorehold Excavation"), CardType::GlobalEnchantment, nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// At the beginning of your end step, mill a card. If a land card was milled this way, you gain 1 life. Otherwise, this
	// enchantment deals 1 damage to each opponent.
	AddStepTrigger<CLoreholdExcavationCard>(this, NodeId::EndStep, false, NULL, &CLoreholdExcavationCard::BeforeMill);

	// {5}, Exile a creature card from your graveyard: Create a tapped 3/2 red and white Spirit creature token.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5")));
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_CreatureCardFilter);
	cpAbility->SetAbilityText(_T("Create a tapped 3/2 red and white Spirit creature token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLoreholdExcavationCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CLoreholdExcavationCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCard* pTop = pLibrary->GetSize() ? pLibrary->GetAt(pLibrary->GetSize() - 1) : NULL;
	Mill(pController, 1);

	if (pTop && pTop->GetZoneId() == ZoneId::Graveyard && pTop->GetCardType().IsLand())
		GainLife(this, pController, 1);
	else
		DamageEachOpponent(this, pController, 1);
	return true;
}

bool CLoreholdExcavationCard::BeforeToken(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), SPIRIT_U_TOKEN_NAME, SPIRIT_U_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens)
		.ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CSparringRegimenCard::CSparringRegimenCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sparring Regimen"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Learn(this)
{
	// When this enchantment enters, learn.
	AddEnterTrigger(this, &CSparringRegimenCard::BeforeLearn);

	// Whenever you attack, put a +1/+1 counter on target attacking creature and untap it. (once the attackers are declared)
	AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CSparringRegimenCard::SetAttackContext,
		&CSparringRegimenCard::BeforeCounter, Characteristic::Positive)->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
}

bool CSparringRegimenCard::BeforeLearn(CAbilityAction* pAction)
{
	m_Learn.Learn(pAction->GetController());
	return true;
}

// You attacked with at least one creature
bool CSparringRegimenCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->IsAttacking())
			return true;
	}
	return false;
}

bool CSparringRegimenCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
// Artifacts

#define PEST_A_TOKEN_NAME			_T("Pest (A)")
#define PEST_A_TOKEN_ID				55200

//____________________________________________________________________________
//
CLetterOfAcceptanceCard::CLetterOfAcceptanceCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Letter of Acceptance"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// {2}, {T}, Sacrifice this artifact: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("2"), 1));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CPestilentCauldronCard::CPestilentCauldronCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CInPlaySpellCard>(_T("Restorative Burst"), CardType::Sorcery | CardType::Green, 5,
		pGame, _T("Pestilent Cauldron"), CardType::Artifact, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_ExileSelection(pGame, CSelectionSupport::SelectionCallback(this, &CPestilentCauldronCard::OnExileSelected))
{
	// {T}, Discard a card: Create a 1/1 black and green Pest creature token with "When this token dies, you gain 1 life."
	{
		counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T(""),
				PEST_A_TOKEN_NAME, PEST_A_TOKEN_ID, 1));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}, {T}: Each opponent mills cards equal to the amount of life you gained this turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Each opponent mills cards equal to the amount of life you gained this turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPestilentCauldronCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}

	// {4}, {T}: Exile four target cards from a single graveyard. Draw a card.
	// Partial: the player whose graveyard it is is the target; the four cards are chosen on resolution.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("4"), FALSE_CARD_COMPARER, TRUE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPestilentCauldronCard::BeforeExile));
		AddPlayableIf(this, cpAbility.GetPointer(), &CPestilentCauldronCard::CanExile);
		AddAbility(cpAbility.GetPointer());
	}

	// Restorative Burst {3}{G}{G} (Sorcery): Return up to two target creature, land, and/or planeswalker cards from your
	// graveyard to your hand. Each player gains 4 life. Exile Restorative Burst.
	{
		counted_ptr<CTargetMoveCardSpell> cpSpell(
			::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
				_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT,
				new CardTypeComparer(CardType::Creature | CardType::_Land | CardType::Planeswalker, false),
				ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others));
		cpSpell->GetTargeting()->SetSubjectCount(0, 2);
		cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetAbilityText(_T("Casts Restorative Burst"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPestilentCauldronCard::BeforeBurst));
		cpSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CPestilentCauldronCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nLife = GET_INTEGER(pController->GetLifeGainThisTurn());
	if (nLife <= 0)
		return true;

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			Mill(GetGame()->GetPlayer(ip), nLife);
	return true;
}

// A graveyard has four or more cards
BOOL CPestilentCauldronCard::CanExile(BOOL bIncludeTricks)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard)->GetSize() >= 4)
			return TRUE;
	return FALSE;
}

bool CPestilentCauldronCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;

	CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
	if (pGraveyard->GetSize() <= 4)
	{
		CCountedCardContainer cards;
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
		for (int i = 0; i < cards.GetSize(); ++i)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(cards.GetAt(i));
		DrawCards(GetGame(), pController, 1);
		return false;
	}

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile %s"), pCard->GetCardName());
		entries.push_back(entry);
	}
	m_ExileSelection.AddSelectionRequest(entries, 4, 4, NULL, pController);
	return false;
}

void CPestilentCauldronCard::OnExileSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		}
	DrawCards(GetGame(), pSelectionPlayer, 1);
}

// Restorative Burst: each player gains 4 life (the targets are returned by the spell)
bool CPestilentCauldronCard::BeforeBurst(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		GainLife(this, GetGame()->GetPlayer(ip), 4);
	return true;
}

//____________________________________________________________________________
//
CRestorativeBurstCard::CRestorativeBurstCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Restorative Burst"), CardType::Sorcery, nID)
{
	// The back face of Pestilent Cauldron (its spell is in that card)
}

//____________________________________________________________________________
//
CPoetsQuillCard::CPoetsQuillCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Poet's Quill"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_Learn(this)
{
	// When this Equipment enters, learn.
	AddEnterTrigger(this, &CPoetsQuillCard::BeforeLearn);

	// Equipped creature gets +1/+1 and has lifelink. Equip {1}{B}
	CEquipAbility* pEquip = AddSimpleEquip(this, _T("1") BLACK_MANA_TEXT, 1, 1, CreatureKeyword::Null);
	AddEquipCardKeyword(pEquip, CardKeyword::Lifelink);
}

bool CPoetsQuillCard::BeforeLearn(CAbilityAction* pAction)
{
	m_Learn.Learn(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSpellSatchelCard::CSpellSatchelCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Spell Satchel"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, put a book counter on this artifact.
	AddMagecraftTrigger(this, &CSpellSatchelCard::BeforeCounter);

	// {T}, Remove a book counter from this artifact: Add {C}.
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("1")));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(_T("book counter")), -1);
		AddAbility(cpAbility.GetPointer());
	}

	// {3}, {T}, Remove three book counters from this artifact: Draw a card.
	{
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("3"), 1));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(_T("book counter")), -3);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSpellSatchelCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("book counter"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CStrixhavenStadiumCard::CStrixhavenStadiumCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Strixhaven Stadium"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// {T}: Add {C}. Put a point counter on this artifact. (the counter in the resolution of the mana ability, as Altar of the
	// Pantheon)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("1")));
		cpAbility->AddTapCost();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStrixhavenStadiumCard::BeforePointCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a creature deals combat damage to you, remove a point counter from this artifact.
	{
		counted_ptr<DamageTriggeredAbility> cpAbility(::CreateObject<DamageTriggeredAbility>(this));
		cpAbility->SetOptionalType(DamageTriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(DamageTriggeredAbility::ContextFunction(this, &CStrixhavenStadiumCard::SetDamagedContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStrixhavenStadiumCard::BeforeRemove));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a creature you control deals combat damage to an opponent, put a point counter on this artifact. Then if it has
	// ten or more point counters on it, remove them all and that player loses the game.
	{
		counted_ptr<DamageTriggeredAbility> cpAbility(::CreateObject<DamageTriggeredAbility>(this));
		cpAbility->SetOptionalType(DamageTriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetToOpponentsOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(DamageTriggeredAbility::ContextFunction(this, &CStrixhavenStadiumCard::SetDamageContext));
		cpAbility->SetBeforeResolveSelectionCallback(DamageTriggeredAbility::BeforeResolveSelectionCallback(this, &CStrixhavenStadiumCard::BeforeAdd));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CStrixhavenStadiumCard::BeforePointCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("point counter"), +1).ApplyTo(this);
	return true;
}

bool CStrixhavenStadiumCard::SetDamagedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	return pFromCard && pFromCard->GetCardType().IsCreature();
}

bool CStrixhavenStadiumCard::BeforeRemove(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && GetCounterContainer()->GetCounter(_T("point counter"))->GetCount() > 0)
		CCardCounterModifier(_T("point counter"), -1).ApplyTo(this);
	return true;
}

bool CStrixhavenStadiumCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (!pFromCard || !pFromCard->GetCardType().IsCreature() || !pToPlayer)
		return false;

	triggerContext.nValue1 = (DWORD)pToPlayer;
	return true;
}

bool CStrixhavenStadiumCard::BeforeAdd(DamageTriggeredAbility::TriggeredActionType* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CCardCounterModifier(_T("point counter"), +1).ApplyTo(this);

	int nCount = GetCounterContainer()->GetCounter(_T("point counter"))->GetCount();
	if (nCount >= 10)
	{
		CCardCounterModifier(_T("point counter"), -nCount).ApplyTo(this);
		CPlayer* pPlayer = (CPlayer*)pAction->GetTriggerContext().nValue1;
		if (pPlayer)
			pPlayer->SetLostByOtherReasons();
	}
	return true;
}

//____________________________________________________________________________
//
CTeamPennantCard::CTeamPennantCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Team Pennant"), CardType::Artifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
{
	// Equipped creature gets +1/+1 and has vigilance and trample.
	// Equip creature token {1}
	{
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("1"),
			new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Token, false))));
		AddEquipBonus(cpAbility.GetPointer(), this, 1, 1, CreatureKeyword::Vigilance | CreatureKeyword::Trample);
		AddAbility(cpAbility.GetPointer());
	}

	// Equip {3}
	AddSimpleEquip(this, _T("3"), 1, 1, CreatureKeyword::Vigilance | CreatureKeyword::Trample);
}

//____________________________________________________________________________
//
CZephyrBootsCard::CZephyrBootsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Zephyr Boots"), CardType::Artifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
{
	// Equipped creature has flying. Equip {2}
	AddSimpleEquip(this, _T("2"), 0, 0, CreatureKeyword::Flying);

	// Whenever equipped creature deals combat damage to a player, draw a card, then discard a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EquippedByComparer(this));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZephyrBootsCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CZephyrBootsCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
// Sorceries

#define FRACTAL_B_TOKEN_NAME		_T("Fractal (B)")
#define FRACTAL_B_TOKEN_ID			64178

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

//____________________________________________________________________________
//
CStxCommandBase::CStxCommandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, BOOL bInstant)
	: CCard(pGame, strCardName, bInstant ? CardType::Instant : CardType::Sorcery, nID)
	, m_AbilityType(bInstant ? AbilityType::Instant : AbilityType::Sorcery)
{
}

// One spell for each pair of modes (called from the constructor of the card): a CDoubleTargetSpell if both modes have
// targets, a CTargetSpell if only one has, a CGenericSpell if none has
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
CAcademicProbationCard::CAcademicProbationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Academic Probation"), CardType::Sorcery | CardType::Lesson, nID)
{
	// Choose one -
	// * Choose a nonland card name. Opponents can't cast spells with the chosen name until your next turn.
	// Not implemented: a card name can't be chosen.
	// * Choose target nonland permanent. Until your next turn, it can't attack or block, and its activated abilities can't be
	// activated.
	// Partial: its activated abilities can still be activated.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") WHITE_MANA_TEXT,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAcademicProbationCard::BeforeProbation));
	AddSpell(cpSpell.GetPointer());
}

bool CAcademicProbationCard::BeforeProbation(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		CreatureKeywordUntilYourNextTurn(pCard, CreatureKeyword::CantAttack | CreatureKeyword::CantBlock, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CAetherHelixCard::CAetherHelixCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Aether Helix"), CardType::Sorcery, nID)
{
	// Return target permanent to its owner's hand. Return target permanent card from your graveyard to your hand.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, _T("3") GREEN_MANA_TEXT BLUE_MANA_TEXT,
			new TrueCardComparer, FALSE,
			NewPermanentCardComparer(), FALSE, _T("")));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->GetTargeting2()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting2()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAetherHelixCard::BeforeReturn));
	AddSpell(cpSpell.GetPointer());
}

bool CAetherHelixCard::BeforeReturn(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CCountedCardContainer cards1, cards2;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(cards1);
	pDoubleAction->GetTargetGroup2().GetCardSubjects(cards2);

	if (cards1.GetSize() > 0 && cards1.GetAt(0)->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards1.GetAt(0));
	if (cards2.GetSize() > 0 && cards2.GetAt(0)->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards2.GetAt(0));
	return false;
}

//____________________________________________________________________________
//
CBasicConjurationCard::CBasicConjurationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Basic Conjuration"), CardType::Sorcery | CardType::Lesson, nID)
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// Look at the top six cards of your library. You may reveal a creature card from among them and put it into your hand. Put
	// the rest on the bottom of your library in a random order. You gain 3 life.
	AddSorcery(this, _T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, &CBasicConjurationCard::BeforeLook);
}

bool CBasicConjurationCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 6, 0, 1, &m_CreatureCardFilter);
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CBlotOutTheSkyCard::CBlotOutTheSkyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Blot Out the Sky"), CardType::Sorcery, nID)
{
	// Create X tapped 2/1 white and black Inkling creature tokens with flying. If X is 6 or more, destroy all noncreature,
	// nonland permanents.
	SetX(AddSorcery(this, WHITE_MANA_TEXT BLACK_MANA_TEXT, &CBlotOutTheSkyCard::BeforeTokens));
}

bool CBlotOutTheSkyCard::BeforeTokens(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
	{
		CCountedCardContainer tokens;
		CTokenCreationModifier(GetGame(), INKLING_A_TOKEN_NAME, INKLING_A_TOKEN_ID, nX, FALSE, ZoneId::Battlefield, &tokens)
			.ApplyTo(pAction->GetController());
		for (int i = 0; i < tokens.GetSize(); ++i)
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	}

	if (nX >= 6)
		DestroyAll(GetGame(), AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)),
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false))));
	return true;
}

//____________________________________________________________________________
//
CBodyOfResearchCard::CBodyOfResearchCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Body of Research"), CardType::Sorcery, nID)
{
	// Create a 0/0 green and blue Fractal creature token. Put X +1/+1 counters on it, where X is the number of cards in your
	// library.
	AddSorcery(this, GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT,
		&CBodyOfResearchCard::BeforeFractal);
}

bool CBodyOfResearchCard::BeforeFractal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreateTokensWithCounters(this, pController, FRACTAL_A_TOKEN_NAME, FRACTAL_A_TOKEN_ID, 1,
		pController->GetZoneById(ZoneId::Library)->GetSize());
	return true;
}

//____________________________________________________________________________
//
CConfrontThePastCard::CConfrontThePastCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Confront the Past"), CardType::Sorcery | CardType::Lesson, nID)
{
	// Choose one -
	// * Return target planeswalker card with mana value X or less from your graveyard to the battlefield. (as Sorin, Vengeful
	// Bloodlord: the mana value is checked on resolution)
	{
		counted_ptr<CTargetMoveCardSpell> cpSpell(
			::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery, BLACK_MANA_TEXT,
				new CardTypeComparer(CardType::Planeswalker, false),
				ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));
		SetX(cpSpell.GetPointer());
		cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetAbilityText(_T("Return target planeswalker card with mana value X or less from your graveyard to the battlefield"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CConfrontThePastCard::BeforeReturn));
		AddSpell(cpSpell.GetPointer());
	}
	// * Remove twice X loyalty counters from target planeswalker an opponent controls.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, BLACK_MANA_TEXT,
				new CardTypeComparer(CardType::Planeswalker, false), FALSE));
		SetX(cpSpell.GetPointer());
		cpSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Remove twice X loyalty counters from target planeswalker an opponent controls"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CConfrontThePastCard::BeforeRemove));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CConfrontThePastCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard && (int)pCard->GetConvertedManaCost() <= GetX(pAction))
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

bool CConfrontThePastCard::BeforeRemove(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	int nX = GetX(pAction);
	if (pCard && nX > 0)
		CCardCounterModifier(LOYALTY_COUNTER, -2 * nX).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CContainmentBreachCard::CContainmentBreachCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Containment Breach"), CardType::Sorcery | CardType::Lesson, nID)
{
	// Destroy target artifact or enchantment. If its mana value is 2 or less, create a 1/1 black and green Pest creature token
	// with "When this token dies, you gain 1 life."
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") GREEN_MANA_TEXT,
			new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CContainmentBreachCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CContainmentBreachCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	int nManaValue = (int)pCard->GetConvertedManaCost();
	DestroyPermanent(pCard, pAction->GetController());
	if (nManaValue <= 2)
		CreateTokens(GetGame(), pAction->GetController(), PEST_A_TOKEN_NAME, PEST_A_TOKEN_ID, 1);
	return false;
}

//____________________________________________________________________________
//
CCrackleWithPowerCard::CCrackleWithPowerCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Crackle with Power"), CardType::Sorcery, nID)
{
	// Crackle with Power deals five times X damage to each of up to X targets.
	// Partial: one version for each X from 1 to 4.
	for (int nX = 1; nX <= 4; ++nX)
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, MakeCost(3 * nX, RED_MANA_TEXT RED_MANA_TEXT),
				NewCreatureOrPlaneswalkerComparer(), TRUE));
		cpSpell->GetTargeting()->SetSubjectCount(1, nX);
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		CString strText;
		strText.Format(_T("X = %d: %d damage to each of up to %d targets"), nX, 5 * nX, nX);
		cpSpell->SetAbilityText(strText);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCrackleWithPowerCard::BeforeDamage));
		if (nX > 1)
			cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
		m_pSpells[nX - 1] = cpSpell.GetPointer();
	}
}

bool CCrackleWithPowerCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = 0;
	for (int i = 0; i < 4; ++i)
		if (m_pSpells[i] == pAction->GetAbility())
			nX = i + 1;

	CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
	if (!pTargetAction || nX <= 0)
		return false;

	CCountedCardContainer cards;
	pTargetAction->GetTargetGroup().GetCardSubjects(cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(i), 5 * nX);

	for (CSubjectGroup::PlayerSubjectIterator it = pTargetAction->GetTargetGroup().PlayerSubjectBegin();
		it != pTargetAction->GetTargetGroup().PlayerSubjectEnd(); ++it)
		DealDamageToPlayer(this, const_cast<CPlayer*>(*it), 5 * nX);
	return false;
}

//____________________________________________________________________________
//
CCramSessionCard::CCramSessionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cram Session"), CardType::Sorcery, nID)
	, m_Learn(this)
{
	// {1}{B/G}: You gain 4 life. Learn.
	AddHybridSorcery(this, _T("1"), 1, BLACK_MANA_TEXT, GREEN_MANA_TEXT, &CCramSessionCard::BeforeLearn);
}

bool CCramSessionCard::BeforeLearn(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 4);
	m_Learn.Learn(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCullingRitualCard::CCullingRitualCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Culling Ritual"), CardType::Sorcery, nID)
	, m_ManaSelection(pGame, CSelectionSupport::SelectionCallback(this, &CCullingRitualCard::OnManaSelected))
{
	// Destroy each nonland permanent with mana value 2 or less. Add {B} or {G} for each permanent destroyed this way.
	AddSorcery(this, _T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, &CCullingRitualCard::BeforeDestroy);
}

bool CCullingRitualCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (!pCard->GetCardType().IsLand() && (int)pCard->GetConvertedManaCost() <= 2)
				cards.AddCard(pCard, CardPlacement::Top);
		}
	}

	int nDestroyed = 0;
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		DestroyPermanent(cards.GetAt(i), pAction->GetController());
		if (cards.GetAt(i)->GetZoneId() != ZoneId::Battlefield)
			++nDestroyed;
	}
	if (nDestroyed <= 0)
		return true;

	// {B} or {G} for each one: the player chooses how many of each
	std::vector<SelectionEntry> entries;
	for (int nBlack = nDestroyed; nBlack >= 0; --nBlack)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)nBlack;
		entry.strText.Format(_T("Add %d {B} and %d {G}"), nBlack, nDestroyed - nBlack);
		entries.push_back(entry);
	}
	m_ManaSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), (DWORD)nDestroyed);
	return true;
}

void CCullingRitualCard::OnManaSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nTotal = (int)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			int nBlack = (int)it->dwContext;
			CString strMana;
			for (int i = 0; i < nBlack; ++i)
				strMana += BLACK_MANA_TEXT;
			for (int i = nBlack; i < nTotal; ++i)
				strMana += GREEN_MANA_TEXT;
			CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool((LPCTSTR)strMana)).ApplyTo(pSelectionPlayer);
			break;
		}
}

//____________________________________________________________________________
//
CCulminationOfStudiesCard::CCulminationOfStudiesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Culmination of Studies"), CardType::Sorcery, nID)
{
	// Exile the top X cards of your library. For each land card exiled this way, create a Treasure token. For each blue card
	// exiled this way, draw a card. For each red card exiled this way, Culmination of Studies deals 1 damage to each opponent.
	SetX(AddSorcery(this, BLUE_MANA_TEXT RED_MANA_TEXT, &CCulminationOfStudiesCard::BeforeExile));
}

bool CCulminationOfStudiesCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);

	int nLands = 0, nBlue = 0, nRed = 0;
	for (int n = GetX(pAction); n > 0 && pLibrary->GetSize() > 0; --n)
	{
		CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
		CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
		if (pCard->GetZoneId() != ZoneId::Exile)
			break;
		if (pCard->GetCardType().IsLand())
			++nLands;
		if (CardTypeComparer(CardType::Blue, false)(pCard))
			++nBlue;
		if (CardTypeComparer(CardType::Red, false)(pCard))
			++nRed;
	}

	if (nLands > 0)
		CreateTreasure(GetGame(), pController, nLands);
	if (nBlue > 0)
		DrawCards(GetGame(), pController, nBlue);
	if (nRed > 0)
		DamageEachOpponent(this, pController, nRed);
	return true;
}

//____________________________________________________________________________
//
CDeadlyBrewCard::CDeadlyBrewCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deadly Brew"), CardType::Sorcery, nID)
	, m_SacrificeFilter(_T("a creature or planeswalker"), _T("creatures or planeswalkers"),
		new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false))
{
	// Each player sacrifices a creature or planeswalker of their choice. If you sacrificed a permanent this way, you may return
	// another permanent card from your graveyard to your hand.
	AddSorcery(this, BLACK_MANA_TEXT GREEN_MANA_TEXT, &CDeadlyBrewCard::BeforeSacrifice);
}

bool CDeadlyBrewCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	BOOL bSacrificed = FALSE;
	CCard* pSacrificed = NULL;

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		int nBefore = m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer());
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
		if (pPlayer == pController && m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
		{
			bSacrificed = TRUE;
			CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
			if (pGraveyard->GetSize())
				pSacrificed = pGraveyard->GetAt(pGraveyard->GetSize() - 1);
		}
	}

	if (bSacrificed)
	{
		CCardFilter filter;
		filter.AddComparer(NewPermanentCardComparer());
		if (pSacrificed)
			filter.AddComparer(new NegateCardComparer(new SpecificCardComparer(pSacrificed)));
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &filter, ZoneId::Hand, MoveType::Others);
	}
	return true;
}

//____________________________________________________________________________
//
CDevastatingMasteryCard::CDevastatingMasteryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Devastating Mastery"), CardType::Sorcery, nID)
	, m_NonlandFilter(_T("a nonland permanent"), _T("nonland permanents"), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
{
	// Destroy all nonland permanents.
	AddSorcery(this, _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, &CDevastatingMasteryCard::BeforeDestroy);

	// You may pay {2}{W}{W} rather than pay this spell's mana cost. If the {2}{W}{W} cost was paid, an opponent chooses up to two
	// nonland permanents they control and returns them to their owner's hand.
	CGenericSpell* pMastery = AddSorcery(this, _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CDevastatingMasteryCard::BeforeMastery);
	pMastery->SetAbilityText(_T("Casts for {2}{W}{W} (an opponent returns up to two nonland permanents)"));
	pMastery->SetMainSpell(FALSE);
}

bool CDevastatingMasteryCard::BeforeDestroy(CAbilityAction* pAction)
{
	DestroyAll(GetGame(), NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	return true;
}

bool CDevastatingMasteryCard::BeforeMastery(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pAction->GetController());
	if (pOpponent)
		ChooseAndMove(GetGame(), pOpponent, ZoneId::Battlefield, 0, 2, &m_NonlandFilter, ZoneId::Hand, MoveType::Others);
	return BeforeDestroy(pAction);
}

//____________________________________________________________________________
//
CDevouringTendrilsCard::CDevouringTendrilsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Devouring Tendrils"), CardType::Sorcery, nID)
{
	// Target creature you control deals damage equal to its power to target creature or planeswalker you don't control. When the
	// permanent you don't control dies this turn, you gain 2 life.
	// Partial: without the life gain.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, _T("1") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			NewCreatureOrPlaneswalkerComparer(), FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDevouringTendrilsCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CDevouringTendrilsCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard1);
	if (pCreature && pCard2)
		DealDamageToCreatureOrPlaneswalker(pCreature, pCard2, (int)pCreature->GetPower());
	return false;
}

//____________________________________________________________________________
//
CDraconicInterventionCard::CDraconicInterventionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Draconic Intervention"), CardType::Sorcery, nID)
{
	// As an additional cost to cast this spell, exile an instant or sorcery card from your graveyard.
	// Draconic Intervention deals X damage to each non-Dragon creature, where X is the exiled card's mana value. If a creature
	// dealt damage this way would die this turn, exile it instead. Exile Draconic Intervention.
	CGenericSpell* pSpell = AddSorcery(this, _T("2") RED_MANA_TEXT RED_MANA_TEXT, &CDraconicInterventionCard::BeforeDamage);
	pSpell->GetCost().AddExileGraveyardCardCost(1, CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	pSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
}

bool CDraconicInterventionCard::BeforeDamage(CAbilityAction* pAction)
{
	const CCountedCardContainer* pExiled = pAction->GetCostConfigEntry().GetExileGraveyardCards();
	int nX = (pExiled && pExiled->GetSize() > 0) ? (int)pExiled->GetAt(0)->GetConvertedManaCost() : 0;
	if (nX <= 0)
		return true;

	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);

	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		if (CreatureTypeComparer(CREATURE_TYPE(Dragon), false)(pCard) || pCard->GetZoneId() != ZoneId::Battlefield)
			continue;

		// If it would die this turn, exile it instead (as Necrotic Wound)
		CReplacementKeywordModifier pModifier;
		pModifier.GetModifier().SetOneTurnOnly(TRUE);
		pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
		pModifier.ApplyTo(pCard);

		DealSpellDamage(this, pCard, NULL, nX);
	}
	return true;
}

//____________________________________________________________________________
//
CDragonsApproachCard::CDragonsApproachCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dragon's Approach"), CardType::Sorcery, nID)
	, m_DragonFilter(_T("a Dragon creature card"), _T("Dragon creature cards"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new CreatureTypeComparer(CREATURE_TYPE(Dragon), false)))
{
	// Dragon's Approach deals 3 damage to each opponent.
	AddSorcery(this, _T("2") RED_MANA_TEXT, &CDragonsApproachCard::BeforeDamage);

	// You may exile this spell and four cards named Dragon's Approach from your graveyard. If you do, search your library for a
	// Dragon creature card, put it onto the battlefield, then shuffle. (chosen as it's cast: a second version)
	CGenericSpell* pSearch = AddSorcery(this, _T("2") RED_MANA_TEXT, &CDragonsApproachCard::BeforeSearch);
	pSearch->SetAbilityText(_T("Casts and exiles it and four Dragon's Approach to search for a Dragon"));
	pSearch->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
	pSearch->SetMainSpell(FALSE);
	AddPlayableIf(this, pSearch, &CDragonsApproachCard::CanSearch);

	// A deck can have any number of cards named Dragon's Approach.
}

bool CDragonsApproachCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 3);
	return true;
}

BOOL CDragonsApproachCard::CanSearch(BOOL bIncludeTricks)
{
	CZone* pGraveyard = GetController()->GetZoneById(ZoneId::Graveyard);
	int nCount = 0;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (pGraveyard->GetAt(i)->GetPrintedCardName() == _T("Dragon's Approach"))
			++nCount;
	return nCount >= 4;
}

bool CDragonsApproachCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DamageEachOpponent(this, pController, 3);

	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	CCountedCardContainer cards;
	for (int i = 0; i < pGraveyard->GetSize() && cards.GetSize() < 4; ++i)
		if (pGraveyard->GetAt(i)->GetPrintedCardName() == _T("Dragon's Approach"))
			cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	if (cards.GetSize() < 4)
		return true;

	for (int i = 0; i < cards.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(cards.GetAt(i));
	SearchToBattlefield(GetGame(), pController, 1, &m_DragonFilter, FALSE);
	return true;
}

//____________________________________________________________________________
//
CElementalMasterpieceCard::CElementalMasterpieceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Elemental Masterpiece"), CardType::Sorcery, nID)
{
	// Create two 4/4 blue and red Elemental creature tokens.
	AddSorcery(this, _T("5") BLUE_MANA_TEXT RED_MANA_TEXT, &CElementalMasterpieceCard::BeforeTokens);

	// {U/R}{U/R}, Discard this card: Create a Treasure token. (from the hand, one ability for each combination, as Tetzimoc)
	std::vector<CString> costs;
	GetHybridCosts(_T(""), 2, BLUE_MANA_TEXT, RED_MANA_TEXT, costs);
	for (size_t i = 0; i < costs.size(); ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		cpAbility->SetPlayableFrom(ZoneId::Hand);
		cpAbility->GetCost().AddDiscardThisCardCost(this);
		cpAbility->SetAbilityText(_T("Discard this card: Create a Treasure token. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElementalMasterpieceCard::BeforeTreasure));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CElementalMasterpieceCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ELEMENTAL_BE_TOKEN_NAME, ELEMENTAL_BE_TOKEN_ID, 2);
	return true;
}

bool CElementalMasterpieceCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CElementalSummoningCard::CElementalSummoningCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Elemental Summoning"), CardType::Sorcery | CardType::Lesson, nID)
{
	// {3}{U/R}{U/R}: Create a 4/4 blue and red Elemental creature token.
	AddHybridSorcery(this, _T("3"), 2, BLUE_MANA_TEXT, RED_MANA_TEXT, &CElementalSummoningCard::BeforeToken);
}

bool CElementalSummoningCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ELEMENTAL_BE_TOKEN_NAME, ELEMENTAL_BE_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CEmergentSequenceCard::CEmergentSequenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Emergent Sequence"), CardType::Sorcery, nID)
{
	// Search your library for a basic land card, put it onto the battlefield tapped, then shuffle. That land becomes a 0/0 green
	// and blue Fractal creature that's still a land. Put a +1/+1 counter on it for each land you had enter the battlefield under
	// your control this turn. (the land is a Fractal (B) of ATokens, as Crawling Barrens)
	AddSorcery(this, _T("1") GREEN_MANA_TEXT, &CEmergentSequenceCard::BeforeSearch);
}

bool CEmergentSequenceCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);

	std::set<CCard*> before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.insert(pBattlefield->GetAt(i));

	SearchToBattlefield(GetGame(), pController, 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);

	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pLand = pBattlefield->GetAt(i);
		if (before.find(pLand) != before.end() || !pLand->GetCardType().IsLand())
			continue;

		CCardIsAlsoAModifier(FRACTAL_B_TOKEN_NAME, FRACTAL_B_TOKEN_ID, pController).ApplyTo(pLand);
		int nLands = pController->GetCertainTypeEnteredBattlefieldCount(CardType::_Land);
		if (nLands > 0)
			CCardCounterModifier(_T("+1/+1"), nLands).ApplyTo(pLand);
		break;
	}
	return true;
}

//____________________________________________________________________________
//
CEnvironmentalSciencesCard::CEnvironmentalSciencesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Environmental Sciences"), CardType::Sorcery | CardType::Lesson, nID)
{
	// Search your library for a basic land card, reveal it, put it into your hand, then shuffle. You gain 2 life.
	AddSorcery(this, _T("2"), &CEnvironmentalSciencesCard::BeforeSearch);
}

bool CEnvironmentalSciencesCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CEssenceInfusionCard::CEssenceInfusionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Essence Infusion"), CardType::Sorcery, nID)
{
	// Put two +1/+1 counters on target creature. It gains lifelink until end of turn.
	AddCreatureSorcery(this, _T("1") BLACK_MANA_TEXT, Characteristic::Positive, &CEssenceInfusionCard::BeforeCounters);
}

bool CEssenceInfusionCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pCard);
		GainCardKeyword(pCard, CardKeyword::Lifelink);
	}
	return false;
}

//____________________________________________________________________________
//
CExhilaratingElocutionCard::CExhilaratingElocutionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Exhilarating Elocution"), CardType::Sorcery, nID)
{
	// Put two +1/+1 counters on target creature you control. Other creatures you control get +1/+1 until end of turn.
	AddCreatureSorcery(this, _T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, Characteristic::Positive,
		&CExhilaratingElocutionCard::BeforeCounters)->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CExhilaratingElocutionCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pCard);

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i) != pCard)
			PumpCreature(creatures.GetAt(i), 1, 1);
	return false;
}

//____________________________________________________________________________
//
CExpandedAnatomyCard::CExpandedAnatomyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Expanded Anatomy"), CardType::Sorcery | CardType::Lesson, nID)
{
	// Put two +1/+1 counters on target creature. It gains vigilance until end of turn.
	AddCreatureSorcery(this, _T("3"), Characteristic::Positive, &CExpandedAnatomyCard::BeforeCounters);
}

bool CExpandedAnatomyCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pCard);
		PumpCreature(pCard, 0, 0, CreatureKeyword::Vigilance);
	}
	return false;
}

//____________________________________________________________________________
//
CExponentialGrowthCard::CExponentialGrowthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Exponential Growth"), CardType::Sorcery, nID)
{
	// Until end of turn, double target creature's power X times.
	// Partial: one version for each X from 1 to 4.
	for (int nX = 1; nX <= 4; ++nX)
	{
		CTargetSpell* pSpell = AddCreatureSorcery(this, MakeCost(2 * nX, GREEN_MANA_TEXT GREEN_MANA_TEXT), Characteristic::Positive,
			&CExponentialGrowthCard::BeforeDouble);
		CString strText;
		strText.Format(_T("X = %d: double target creature's power %d times"), nX, nX);
		pSpell->SetAbilityText(strText);
		if (nX > 1)
			pSpell->SetMainSpell(FALSE);
		m_pSpells[nX - 1] = pSpell;
	}
}

bool CExponentialGrowthCard::BeforeDouble(CAbilityAction* pAction)
{
	int nX = 0;
	for (int i = 0; i < 4; ++i)
		if (m_pSpells[i] == pAction->GetAbility())
			nX = i + 1;

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetFirstCardTarget(pAction));
	if (!pCreature || nX <= 0)
		return false;

	// Doubling the power X times: +P * (2^X - 1) (a negative power doesn't double)
	int nPower = (int)pCreature->GetPower();
	if (nPower > 0)
		PumpCreature(pCreature, nPower * ((1 << nX) - 1), 0);
	return false;
}

//____________________________________________________________________________
//
CFerventMasteryCard::CFerventMasteryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fervent Mastery"), CardType::Sorcery, nID)
{
	// Search your library for up to three cards, put them into your hand, shuffle, then discard three cards at random.
	AddSorcery(this, _T("3") RED_MANA_TEXT RED_MANA_TEXT, &CFerventMasteryCard::BeforeSearch);

	// You may pay {2}{R}{R} rather than pay this spell's mana cost. If the {2}{R}{R} cost was paid, an opponent discards any
	// number of cards, then draws that many cards.
	CGenericSpell* pMastery = AddSorcery(this, _T("2") RED_MANA_TEXT RED_MANA_TEXT, &CFerventMasteryCard::BeforeMastery);
	pMastery->SetAbilityText(_T("Casts for {2}{R}{R} (an opponent discards any number of cards, then draws that many)"));
	pMastery->SetMainSpell(FALSE);
}

void CFerventMasteryCard::SearchAndDiscard(CPlayer* pController)
{
	SearchToHand(GetGame(), pController, 3, CCardFilter::GetFilter(_T("cards")));

	// Discard three cards at random
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	for (int i = 0; i < 3 && pHand->GetSize() > 0; ++i)
	{
		CCard* pCard = pHand->GetAt(pController->GetRand() % pHand->GetSize());
		CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard).ApplyTo(pCard);
	}
}

bool CFerventMasteryCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchAndDiscard(pAction->GetController());
	return true;
}

bool CFerventMasteryCard::BeforeMastery(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pAction->GetController());
	if (pOpponent)
		DiscardAnyThenDraw(GetGame(), pOpponent);
	SearchAndDiscard(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFieldTripCard::CFieldTripCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Field Trip"), CardType::Sorcery, nID)
	, m_BasicForestFilter(_T("a basic Forest card"), _T("basic Forest cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Forest, false)))
	, m_Learn(this)
{
	// Search your library for a basic Forest card, put that card onto the battlefield tapped, then shuffle. Learn.
	AddSorcery(this, _T("2") GREEN_MANA_TEXT, &CFieldTripCard::BeforeSearch);
}

bool CFieldTripCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_BasicForestFilter, TRUE);
	m_Learn.Learn(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFractalSummoningCard::CFractalSummoningCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fractal Summoning"), CardType::Sorcery | CardType::Lesson, nID)
{
	// {X}{G/U}{G/U}: Create a 0/0 green and blue Fractal creature token. Put X +1/+1 counters on it.
	AddHybridSorcery(this, _T(""), 2, GREEN_MANA_TEXT, BLUE_MANA_TEXT, &CFractalSummoningCard::BeforeFractal, TRUE);
}

bool CFractalSummoningCard::BeforeFractal(CAbilityAction* pAction)
{
	CreateTokensWithCounters(this, pAction->GetController(), FRACTAL_A_TOKEN_NAME, FRACTAL_A_TOKEN_ID, 1, GetX(pAction));
	return true;
}

//____________________________________________________________________________
//
CGoBlankCard::CGoBlankCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Go Blank"), CardType::Sorcery, nID)
{
	// Target player discards two cards. Then exile that player's graveyard.
	AddPlayerSorcery(this, _T("2") BLACK_MANA_TEXT, &CGoBlankCard::BeforeDiscard);
}

bool CGoBlankCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;

	DiscardCards(GetGame(), pPlayer, 2);

	CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
	CCountedCardContainer cards;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CGoldenRatioCard::CGoldenRatioCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Golden Ratio"), CardType::Sorcery, nID)
{
	// Draw a card for each different power among creatures you control.
	AddSorcery(this, _T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, &CGoldenRatioCard::BeforeDraw);
}

bool CGoldenRatioCard::BeforeDraw(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);

	std::set<int> powers;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature)
			powers.insert((int)pCreature->GetPower());
	}
	if (!powers.empty())
		DrawCards(GetGame(), pAction->GetController(), (int)powers.size());
	return true;
}

//____________________________________________________________________________
//
CGuidingVoiceCard::CGuidingVoiceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Guiding Voice"), CardType::Sorcery, nID)
	, m_Learn(this)
{
	// Put a +1/+1 counter on target creature. Learn.
	AddCreatureSorcery(this, WHITE_MANA_TEXT, Characteristic::Positive, &CGuidingVoiceCard::BeforeCounter);
}

bool CGuidingVoiceCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	m_Learn.Learn(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CHumiliateCard::CHumiliateCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Humiliate"), CardType::Sorcery, nID)
	, m_NonlandFilter(_T("a nonland card"), _T("nonland cards"), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
	, m_CreatureSelection(pGame, CSelectionSupport::SelectionCallback(this, &CHumiliateCard::OnCreatureSelected))
{
	// Target opponent reveals their hand. You choose a nonland card from it. That player discards that card. Put a +1/+1 counter
	// on a creature you control. (as Dark Inquiry)
	counted_ptr<CTargetPlayerDiscardCardSpell> cpSpell(
		::CreateObject<CTargetPlayerDiscardCardSpell>(this, AbilityType::Sorcery, WHITE_MANA_TEXT BLACK_MANA_TEXT,
			1, MoveType::Discard, ZoneId::Graveyard, TRUE, FALSE, &m_NonlandFilter));
	cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHumiliateCard::BeforeDiscard));
	AddSpell(cpSpell.GetPointer());
}

// Put a +1/+1 counter on a creature you control (chosen on resolution; then the spell does the discard)
bool CHumiliateCard::BeforeDiscard(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	if (creatures.GetSize() == 1)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures.GetAt(0));
	else if (creatures.GetSize() > 1)
	{
		std::vector<SelectionEntry> entries;
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)creatures.GetAt(i);
			entry.cpAssociatedCard = creatures.GetAt(i);
			entry.strText.Format(_T("Put a +1/+1 counter on %s"), creatures.GetAt(i)->GetCardName());
			entries.push_back(entry);
		}
		m_CreatureSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	}
	return true;
}

void CHumiliateCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() == ZoneId::Battlefield)
				CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
			break;
		}
}

//____________________________________________________________________________
//
CHuntForSpecimensCard::CHuntForSpecimensCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hunt for Specimens"), CardType::Sorcery, nID)
	, m_Learn(this)
{
	// Create a 1/1 black and green Pest creature token with "When this token dies, you gain 1 life." Learn.
	AddSorcery(this, _T("1") BLACK_MANA_TEXT, &CHuntForSpecimensCard::BeforeToken);
}

bool CHuntForSpecimensCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), PEST_A_TOKEN_NAME, PEST_A_TOKEN_ID, 1);
	m_Learn.Learn(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CIgneousInspirationCard::CIgneousInspirationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Igneous Inspiration"), CardType::Sorcery, nID)
	, m_Learn(this)
{
	// Igneous Inspiration deals 3 damage to any target. Learn.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIgneousInspirationCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CIgneousInspirationCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 3);
	m_Learn.Learn(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CIlluminateHistoryCard::CIlluminateHistoryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Illuminate History"), CardType::Sorcery | CardType::Lesson, nID)
{
	// Discard any number of cards, then draw that many cards. Then if there are seven or more cards in your graveyard, create a
	// 3/2 red and white Spirit creature token.
	AddSorcery(this, _T("2") RED_MANA_TEXT RED_MANA_TEXT, &CIlluminateHistoryCard::BeforeDiscard);
}

bool CIlluminateHistoryCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DiscardAnyThenDraw(GetGame(), pController);
	if (pController->GetZoneById(ZoneId::Graveyard)->GetSize() >= 7)
		CreateTokens(GetGame(), pController, SPIRIT_U_TOKEN_NAME, SPIRIT_U_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CIngeniousMasteryCard::CIngeniousMasteryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ingenious Mastery"), CardType::Sorcery, nID)
{
	// You draw X cards.
	SetX(AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CIngeniousMasteryCard::BeforeDraw));

	// You may pay {2}{U} rather than pay this spell's mana cost. If the {2}{U} cost was paid, you draw three cards, then an
	// opponent creates two Treasure tokens and they scry 2.
	CGenericSpell* pMastery = AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CIngeniousMasteryCard::BeforeMastery);
	pMastery->SetAbilityText(_T("Casts for {2}{U} (draw three cards; an opponent creates two Treasures and scries 2)"));
	pMastery->SetMainSpell(FALSE);
}

bool CIngeniousMasteryCard::BeforeDraw(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
		DrawCards(GetGame(), pAction->GetController(), nX);
	return true;
}

bool CIngeniousMasteryCard::BeforeMastery(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pAction->GetController());
	if (pOpponent)
	{
		CreateTreasure(GetGame(), pOpponent, 2);
		CScryModifier(GetGame(), 2).ApplyTo(pOpponent);
	}
	return true;
}

//____________________________________________________________________________
//
CInklingSummoningCard::CInklingSummoningCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Inkling Summoning"), CardType::Sorcery | CardType::Lesson, nID)
{
	// {1}{W/B}{W/B}: Create a 2/1 white and black Inkling creature token with flying.
	AddHybridSorcery(this, _T("1"), 2, WHITE_MANA_TEXT, BLACK_MANA_TEXT, &CInklingSummoningCard::BeforeToken);
}

bool CInklingSummoningCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), INKLING_A_TOKEN_NAME, INKLING_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CIntroductionToAnnihilationCard::CIntroductionToAnnihilationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Introduction to Annihilation"), CardType::Sorcery | CardType::Lesson, nID)
{
	// Exile target nonland permanent. Its controller draws a card.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("5"),
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIntroductionToAnnihilationCard::BeforeExile));
	AddSpell(cpSpell.GetPointer());
}

bool CIntroductionToAnnihilationCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	CPlayer* pPlayer = pCard->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	DrawCards(GetGame(), pPlayer, 1);
	return false;
}

//____________________________________________________________________________
//
CIntroductionToProphecyCard::CIntroductionToProphecyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Introduction to Prophecy"), CardType::Sorcery | CardType::Lesson, nID)
{
	// Scry 2, then draw a card.
	AddSorcery(this, _T("3"), &CIntroductionToProphecyCard::BeforeScry);
}

bool CIntroductionToProphecyCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLeylineInvocationCard::CLeylineInvocationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Leyline Invocation"), CardType::Sorcery, nID)
{
	// Create a 0/0 green and blue Fractal creature token. Put X +1/+1 counters on it, where X is the number of lands you control.
	AddSorcery(this, _T("5") GREEN_MANA_TEXT, &CLeylineInvocationCard::BeforeFractal);
}

bool CLeylineInvocationCard::BeforeFractal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nLands = CCardFilter::GetFilter(_T("lands"))->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	CreateTokensWithCounters(this, pController, FRACTAL_A_TOKEN_NAME, FRACTAL_A_TOKEN_ID, 1, nLands);
	return true;
}

//____________________________________________________________________________
//
CMageDuelCard::CMageDuelCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mage Duel"), CardType::Sorcery, nID)
{
	// This spell costs {2} less to cast if you've cast another instant or sorcery spell this turn.
	// Target creature you control gets +1/+2 until end of turn. Then it fights target creature you don't control.
	LPCTSTR costs[] = { _T("2") GREEN_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, costs[i],
				new AnyCreatureComparer, FALSE,
				new AnyCreatureComparer, FALSE, _T("")));
		cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMageDuelCard::BeforeFight));
		if (i > 0)
		{
			cpSpell->SetMainSpell(FALSE);
			AddPlayableIf(this, cpSpell.GetPointer(), &CMageDuelCard::CanReduce);
		}
		AddSpell(cpSpell.GetPointer());
	}
}

BOOL CMageDuelCard::CanReduce(BOOL bIncludeTricks)
{
	return CastInstantOrSorceryThisTurn(GetController());
}

bool CMageDuelCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (!pCard1)
		return false;

	PumpCreature(pCard1, 1, 2);
	if (pCard2)
		Fight(pCard1, pCard2);
	return false;
}

//____________________________________________________________________________
//
CMageHuntersOnslaughtCard::CMageHuntersOnslaughtCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mage Hunters' Onslaught"), CardType::Sorcery, nID)
{
	// Destroy target creature or planeswalker.
	AddMoveSorcery(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), ZoneId::Graveyard, MoveType::Destroy);

	// Whenever a creature blocks this turn, its controller loses 1 life.
	// Not implemented: there is no delayed trigger from a resolved sorcery.
}

//____________________________________________________________________________
//
CMascotExhibitionCard::CMascotExhibitionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mascot Exhibition"), CardType::Sorcery | CardType::Lesson, nID)
{
	// Create a 2/1 white and black Inkling creature token with flying, a 3/2 red and white Spirit creature token, and a 4/4 blue
	// and red Elemental creature token.
	AddSorcery(this, _T("7"), &CMascotExhibitionCard::BeforeTokens);
}

bool CMascotExhibitionCard::BeforeTokens(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreateTokens(GetGame(), pController, INKLING_A_TOKEN_NAME, INKLING_A_TOKEN_ID, 1);
	CreateTokens(GetGame(), pController, SPIRIT_U_TOKEN_NAME, SPIRIT_U_TOKEN_ID, 1);
	CreateTokens(GetGame(), pController, ELEMENTAL_BE_TOKEN_NAME, ELEMENTAL_BE_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CMascotInterceptionCard::CMascotInterceptionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mascot Interception"), CardType::Sorcery, nID)
{
	// Gain control of target creature until end of turn. Untap that creature. It gets +2/+0 and gains haste until end of turn.
	AddCreatureSorcery(this, _T("3") RED_MANA_TEXT, Characteristic::Negative, &CMascotInterceptionCard::BeforeControl);

	// This spell costs {3} less to cast if it targets a creature token. (a second version for creature tokens)
	CTargetSpell* pReduced = AddCreatureSorcery(this, RED_MANA_TEXT, Characteristic::Negative, &CMascotInterceptionCard::BeforeControl);
	pReduced->GetTargeting()->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Token, false));
	pReduced->SetAbilityText(_T("Casts for {R} on a creature token"));
	pReduced->SetMainSpell(FALSE);
}

bool CMascotInterceptionCard::BeforeControl(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		GainControlUntilEndOfTurn(this, pCard);
		PumpCreature(pCard, 2, 0);
	}
	return false;
}

//____________________________________________________________________________
//
CMentorsGuidanceCard::CMentorsGuidanceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mentor's Guidance"), CardType::Sorcery, nID)
{
	// When you cast this spell, copy it if you control a planeswalker, Cleric, Druid, Shaman, Warlock, or Wizard.
	// Scry 1, then draw a card.
	// Partial: instead of a copy, the spell does its effect twice on resolution if you control one of them.
	AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CMentorsGuidanceCard::BeforeDraw);
}

bool CMentorsGuidanceCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();

	BOOL bCopy = FALSE;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize() && !bCopy; ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsPlaneswalker() ||
			CreatureTypeComparer(CREATURE_TYPE(Cleric), false)(pCard) || CreatureTypeComparer(CREATURE_TYPE(Druid), false)(pCard) ||
			CreatureTypeComparer(CREATURE_TYPE(Shaman), false)(pCard) || CreatureTypeComparer(CREATURE_TYPE(Warlock), false)(pCard) ||
			CreatureTypeComparer(CREATURE_TYPE(Wizard), false)(pCard))
			bCopy = TRUE;
	}

	for (int n = bCopy ? 2 : 1; n > 0; --n)
	{
		CScryModifier(GetGame(), 1, this).ApplyTo(pController);
		DrawCards(GetGame(), pController, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CMultipleChoiceCard::CMultipleChoiceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Multiple Choice"), CardType::Sorcery, nID)
	, m_CreatureFilter(_T("a creature"), _T("creatures"), new AnyCreatureComparer)
{
	// If X is 1, scry 1, then draw a card.
	// If X is 2, you may choose a player. They return a creature they control to its owner's hand.
	// If X is 3, create a 4/4 blue and red Elemental creature token.
	// If X is 4 or more, do all of the above.
	// Partial: one version for each X from 1 to 4; the player of X = 2 is a target.
	CGenericSpell* pX1 = AddSorcery(this, _T("1") BLUE_MANA_TEXT, &CMultipleChoiceCard::BeforeX1);
	pX1->SetAbilityText(_T("X = 1: Scry 1, then draw a card"));

	CTargetSpell* pX2 = AddPlayerSorcery(this, _T("2") BLUE_MANA_TEXT, &CMultipleChoiceCard::BeforeX2);
	pX2->SetAbilityText(_T("X = 2: Target player returns a creature they control to its owner's hand"));
	pX2->SetMainSpell(FALSE);

	CGenericSpell* pX3 = AddSorcery(this, _T("3") BLUE_MANA_TEXT, &CMultipleChoiceCard::BeforeX3);
	pX3->SetAbilityText(_T("X = 3: Create a 4/4 blue and red Elemental creature token"));
	pX3->SetMainSpell(FALSE);

	CTargetSpell* pX4 = AddPlayerSorcery(this, _T("4") BLUE_MANA_TEXT, &CMultipleChoiceCard::BeforeX4);
	pX4->SetAbilityText(_T("X = 4: Do all of the above"));
	pX4->SetMainSpell(FALSE);
}

void CMultipleChoiceCard::ScryAndDraw(CPlayer* pController)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pController);
	DrawCards(GetGame(), pController, 1);
}

void CMultipleChoiceCard::ReturnCreature(CPlayer* pPlayer)
{
	if (pPlayer)
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &m_CreatureFilter, ZoneId::Hand, MoveType::Others);
}

bool CMultipleChoiceCard::BeforeX1(CAbilityAction* pAction)
{
	ScryAndDraw(pAction->GetController());
	return true;
}

bool CMultipleChoiceCard::BeforeX2(CAbilityAction* pAction)
{
	ReturnCreature(pAction->GetAssociatedPlayer());
	return false;
}

bool CMultipleChoiceCard::BeforeX3(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ELEMENTAL_BE_TOKEN_NAME, ELEMENTAL_BE_TOKEN_ID, 1);
	return true;
}

bool CMultipleChoiceCard::BeforeX4(CAbilityAction* pAction)
{
	ScryAndDraw(pAction->GetController());
	ReturnCreature(pAction->GetAssociatedPlayer());
	CreateTokens(GetGame(), pAction->GetController(), ELEMENTAL_BE_TOKEN_NAME, ELEMENTAL_BE_TOKEN_ID, 1);
	return false;
}

//____________________________________________________________________________
//
CNecroticFumesCard::CNecroticFumesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Necrotic Fumes"), CardType::Sorcery | CardType::Lesson, nID)
{
	// As an additional cost to cast this spell, exile a creature you control.
	// Exile target creature or planeswalker.
	CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT,
		NewCreatureOrPlaneswalkerComparer(), ZoneId::Exile, MoveType::Others);
	pSpell->GetCost().AddExileCardCost(1, CCardFilter::GetFilter(_T("creatures")));
}

//____________________________________________________________________________
//
CPestSummoningCard::CPestSummoningCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pest Summoning"), CardType::Sorcery | CardType::Lesson, nID)
{
	// {1}{B/G}{B/G}: Create two 1/1 black and green Pest creature tokens with "When this token dies, you gain 1 life."
	AddHybridSorcery(this, _T("1"), 2, BLACK_MANA_TEXT, GREEN_MANA_TEXT, &CPestSummoningCard::BeforeTokens);
}

bool CPestSummoningCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), PEST_A_TOKEN_NAME, PEST_A_TOKEN_ID, 2);
	return true;
}

//____________________________________________________________________________
//
CPigmentStormCard::CPigmentStormCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pigment Storm"), CardType::Sorcery, nID)
{
	// Pigment Storm deals 5 damage to target creature. Excess damage is dealt to that creature's controller instead.
	AddCreatureSorcery(this, _T("3") RED_MANA_TEXT RED_MANA_TEXT, Characteristic::Negative, &CPigmentStormCard::BeforeDamage);
}

bool CPigmentStormCard::BeforeDamage(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetFirstCardTarget(pAction));
	if (!pCreature)
		return false;

	// The excess damage: over the lethal damage (its toughness minus the damage already marked on it)
	int nLethal = GET_INTEGER(pCreature->GetToughness()) - GET_INTEGER(pCreature->GetDamage());
	if (nLethal < 0)
		nLethal = 0;
	int nToCreature = nLethal < 5 ? nLethal : 5;
	CPlayer* pPlayer = pCreature->GetController();

	DealSpellDamage(this, pCreature, NULL, nToCreature);
	if (5 - nToCreature > 0)
		DealSpellDamage(this, NULL, pPlayer, 5 - nToCreature);
	return false;
}

//____________________________________________________________________________
//
CReconstructHistoryCard::CReconstructHistoryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Reconstruct History"), CardType::Sorcery, nID)
	, m_ArtifactFilter(_T("an artifact card"), _T("artifact cards"), new CardTypeComparer(CardType::Artifact, false))
	, m_EnchantmentFilter(_T("an enchantment card"), _T("enchantment cards"), new CardTypeComparer(CardType::_Enchantment, false))
	, m_InstantFilter(_T("an instant card"), _T("instant cards"), new CardTypeComparer(CardType::Instant, false))
	, m_SorceryFilter(_T("a sorcery card"), _T("sorcery cards"), new CardTypeComparer(CardType::Sorcery, false))
	, m_PlaneswalkerFilter(_T("a planeswalker card"), _T("planeswalker cards"), new CardTypeComparer(CardType::Planeswalker, false))
{
	// Return up to one target artifact card, up to one target enchantment card, up to one target instant card, up to one target
	// sorcery card, and up to one target planeswalker card from your graveyard to your hand. Exile Reconstruct History.
	// Partial: the cards are chosen on resolution (they aren't targets).
	CGenericSpell* pSpell = AddSorcery(this, _T("2") RED_MANA_TEXT WHITE_MANA_TEXT, &CReconstructHistoryCard::BeforeReturn);
	pSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
}

bool CReconstructHistoryCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* filters[] = { &m_ArtifactFilter, &m_EnchantmentFilter, &m_InstantFilter, &m_SorceryFilter, &m_PlaneswalkerFilter };
	for (int i = 0; i < 5; ++i)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, filters[i], ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CReduceToMemoryCard::CReduceToMemoryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Reduce to Memory"), CardType::Sorcery | CardType::Lesson, nID)
{
	// Exile target nonland permanent. Its controller creates a 3/2 red and white Spirit creature token.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReduceToMemoryCard::BeforeExile));
	AddSpell(cpSpell.GetPointer());
}

bool CReduceToMemoryCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	CPlayer* pPlayer = pCard->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CreateTokens(GetGame(), pPlayer, SPIRIT_U_TOKEN_NAME, SPIRIT_U_TOKEN_ID, 1);
	return false;
}

//____________________________________________________________________________
//
CRipApartCard::CRipApartCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rip Apart"), CardType::Sorcery, nID)
{
	// Choose one -
	// * Rip Apart deals 3 damage to target creature or planeswalker.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, RED_MANA_TEXT WHITE_MANA_TEXT,
				NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Rip Apart deals 3 damage to target creature or planeswalker"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRipApartCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}
	// * Destroy target artifact or enchantment.
	CTargetMoveCardSpell* pDestroy = AddMoveSorcery(this, RED_MANA_TEXT WHITE_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target artifact or enchantment"));
}

bool CRipApartCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		DealDamageToCreatureOrPlaneswalker(this, pCard, 3);
	return false;
}

//____________________________________________________________________________
//
CRiseOfExtusCard::CRiseOfExtusCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rise of Extus"), CardType::Sorcery, nID)
	, m_Learn(this)
{
	// {4}{W/B}{W/B}: Exile target creature. Exile up to one target instant or sorcery card from a graveyard. Learn.
	std::vector<CString> costs;
	GetHybridCosts(_T("4"), 2, WHITE_MANA_TEXT, BLACK_MANA_TEXT, costs);
	for (size_t i = 0; i < costs.size(); ++i)
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, costs[i],
				new AnyCreatureComparer, FALSE,
				new CardTypeComparer(CardType::Instant | CardType::Sorcery, false), FALSE, _T("")));
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->GetTargeting2()->SetSubjectZoneId(ZoneId::Graveyard);
		cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRiseOfExtusCard::BeforeExile));
		if (i > 0)
			cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
	}
}

bool CRiseOfExtusCard::BeforeExile(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (pDoubleAction)
	{
		CCountedCardContainer cards1, cards2;
		pDoubleAction->GetTargetGroup1().GetCardSubjects(cards1);
		pDoubleAction->GetTargetGroup2().GetCardSubjects(cards2);

		if (cards1.GetSize() > 0 && cards1.GetAt(0)->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards1.GetAt(0));
		if (cards2.GetSize() > 0 && cards2.GetAt(0)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards2.GetAt(0));
	}
	m_Learn.Learn(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CSecretRendezvousCard::CSecretRendezvousCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Secret Rendezvous"), CardType::Sorcery, nID)
{
	// You and target opponent each draw three cards.
	AddPlayerSorcery(this, _T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CSecretRendezvousCard::BeforeDraw)
		->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CSecretRendezvousCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	if (pAction->GetAssociatedPlayer())
		DrawCards(GetGame(), pAction->GetAssociatedPlayer(), 3);
	return false;
}

//____________________________________________________________________________
//
CSerpentineCurveCard::CSerpentineCurveCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Serpentine Curve"), CardType::Sorcery, nID)
{
	// Create a 0/0 green and blue Fractal creature token. Put X +1/+1 counters on it, where X is one plus the total number of
	// instant and sorcery cards you own in exile and in your graveyard.
	AddSorcery(this, _T("3") BLUE_MANA_TEXT, &CSerpentineCurveCard::BeforeFractal);
}

bool CSerpentineCurveCard::BeforeFractal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CardTypeComparer comparer(CardType::Instant | CardType::Sorcery, false);
	int nX = 1;
	ZoneId zones[] = { ZoneId::Exile, ZoneId::Graveyard };
	for (int z = 0; z < 2; ++z)
	{
		CZone* pZone = pController->GetZoneById(zones[z]);
		for (int i = 0; i < pZone->GetSize(); ++i)
			if (comparer(pZone->GetAt(i)) && pZone->GetAt(i)->GetOwner() == pController)
				++nX;
	}
	CreateTokensWithCounters(this, pController, FRACTAL_A_TOKEN_NAME, FRACTAL_A_TOKEN_ID, 1, nX);
	return true;
}

//____________________________________________________________________________
//
CSilverquillCommandCard::CSilverquillCommandCard(CGame* pGame, UINT nID)
	: CStxCommandBase(pGame, _T("Silverquill Command"), nID)
	, m_CreatureFilter(_T("a creature"), _T("creatures"), new AnyCreatureComparer)
{
	// Choose two -
	// * Target creature gets +3/+3 and gains flying until end of turn.
	// * Return target creature card with mana value 2 or less from your graveyard to the battlefield.
	// * Target player draws a card and loses 1 life.
	// * Target opponent sacrifices a creature of their choice.
	AddModeSpells(_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT);
}

CardComparer* CSilverquillCommandCard::NewModeComparer(int nMode) const
{
	switch (nMode)
	{
	case 0: return new AnyCreatureComparer;
	case 1: return new AndCardComparer(new CardTypeComparer(CardType::Creature, false),
				new ConvertedManaCostComparer<std::less_equal<int> >(2));
	default: return FALSE_CARD_COMPARER;
	}
}

BOOL CSilverquillCommandCard::ModeTargetsPlayers(int nMode) const
{
	return nMode >= 2;
}

void CSilverquillCommandCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	switch (nMode)
	{
	case 0:
		pTargeting->SetDefaultCharacteristic(Characteristic::Positive);
		break;
	case 1:
		pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
		pTargeting->SetIncludeControllerCardsOnly();
		pTargeting->SetDefaultCharacteristic(Characteristic::Positive);
		break;
	case 2:
		pTargeting->SetDefaultCharacteristic(Characteristic::Positive);
		break;
	case 3:
		pTargeting->SetIncludeOpponentPlayersOnly();
		pTargeting->SetDefaultCharacteristic(Characteristic::Negative);
		break;
	}
}

LPCTSTR CSilverquillCommandCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0: return _T("Target creature gets +3/+3 and flying");
	case 1: return _T("Return target creature card with mana value 2 or less");
	case 2: return _T("Target player draws a card and loses 1 life");
	default: return _T("Target opponent sacrifices a creature");
	}
}

void CSilverquillCommandCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	group.GetCardSubjects(cards);
	CCard* pCard = cards.GetSize() > 0 ? cards.GetAt(0) : NULL;
	CPlayer* pPlayer = group.PlayerSubjectBegin() != group.PlayerSubjectEnd() ? const_cast<CPlayer*>(*group.PlayerSubjectBegin()) : NULL;

	switch (nMode)
	{
	case 0:
		if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(pCard, 3, 3, CreatureKeyword::Flying);
		break;
	case 1:
		if (pCard && pCard->GetZoneId() == ZoneId::Graveyard && (int)pCard->GetConvertedManaCost() <= 2)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
		break;
	case 2:
		if (pPlayer)
		{
			DrawCards(GetGame(), pPlayer, 1);
			LoseLife(this, pPlayer, 1);
		}
		break;
	case 3:
		if (pPlayer)
			ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &m_CreatureFilter, ZoneId::Graveyard, MoveType::Sacrifice);
		break;
	}
}

//____________________________________________________________________________
//
CSolveTheEquationCard::CSolveTheEquationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Solve the Equation"), CardType::Sorcery, nID)
{
	// Search your library for an instant or sorcery card, reveal it, put it into your hand, then shuffle.
	AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CSolveTheEquationCard::BeforeSearch);
}

bool CSolveTheEquationCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	return true;
}

//____________________________________________________________________________
//
CSpiritSummoningCard::CSpiritSummoningCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Spirit Summoning"), CardType::Sorcery | CardType::Lesson, nID)
{
	// {1}{R/W}{R/W}: Create a 3/2 red and white Spirit creature token.
	AddHybridSorcery(this, _T("1"), 2, RED_MANA_TEXT, WHITE_MANA_TEXT, &CSpiritSummoningCard::BeforeToken);
}

bool CSpiritSummoningCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_U_TOKEN_NAME, SPIRIT_U_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CStartFromScratchCard::CStartFromScratchCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Start from Scratch"), CardType::Sorcery | CardType::Lesson, nID)
{
	// Choose one -
	// * Start from Scratch deals 1 damage to any target.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") RED_MANA_TEXT,
				NewCreatureOrPlaneswalkerComparer(), TRUE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Start from Scratch deals 1 damage to any target"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStartFromScratchCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}
	// * Destroy target artifact.
	CTargetMoveCardSpell* pDestroy = AddMoveSorcery(this, _T("2") RED_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact, false), ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target artifact"));
}

bool CStartFromScratchCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CTeachingsOfTheArchaicsCard::CTeachingsOfTheArchaicsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Teachings of the Archaics"), CardType::Sorcery | CardType::Lesson, nID)
{
	// If an opponent has more cards in hand than you, draw two cards. Draw three cards instead if an opponent has at least four
	// more cards in hand than you.
	AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CTeachingsOfTheArchaicsCard::BeforeDraw);
}

bool CTeachingsOfTheArchaicsCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nHand = pController->GetZoneById(ZoneId::Hand)->GetSize();

	int nMost = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
		{
			int nOpponent = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Hand)->GetSize();
			if (nOpponent > nMost)
				nMost = nOpponent;
		}

	if (nMost >= nHand + 4)
		DrawCards(GetGame(), pController, 3);
	else if (nMost > nHand)
		DrawCards(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CTemptedByTheOriqCard::CTemptedByTheOriqCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tempted by the Oriq"), CardType::Sorcery, nID)
{
	// For each opponent, gain control of up to one target creature or planeswalker that player controls with mana value 3 or
	// less.
	// Partial: one target (for the opponent of a two-player game).
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT,
			new AndCardComparer(NewCreatureOrPlaneswalkerComparer(), new ConvertedManaCostComparer<std::less_equal<int> >(3)), FALSE));
	cpSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTemptedByTheOriqCard::BeforeControl));
	AddSpell(cpSpell.GetPointer());
}

bool CTemptedByTheOriqCard::BeforeControl(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CGainControlModifier(GetGame(), this).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CThrillingDiscoveryCard::CThrillingDiscoveryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Thrilling Discovery"), CardType::Sorcery, nID)
	, m_DiscardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CThrillingDiscoveryCard::OnDiscardSelected))
{
	// You gain 2 life. Then you may discard two cards. If you do, draw three cards.
	AddSorcery(this, RED_MANA_TEXT WHITE_MANA_TEXT, &CThrillingDiscoveryCard::BeforeDiscovery);
}

bool CThrillingDiscoveryCard::BeforeDiscovery(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	GainLife(this, pController, 2);
	if (pController->GetZoneById(ZoneId::Hand)->GetSize() < 2)
		return true;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Discard two cards, then draw three cards");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't discard");
		entries.push_back(entry);
	}
	m_DiscardSelection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CThrillingDiscoveryCard::OnDiscardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 1 && pSelectionPlayer->GetZoneById(ZoneId::Hand)->GetSize() >= 2)
			{
				DiscardCards(GetGame(), pSelectionPlayer, 2);
				DrawCards(GetGame(), pSelectionPlayer, 3);
			}
			break;
		}
}

//____________________________________________________________________________
//
CVerdantMasteryCard::CVerdantMasteryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Verdant Mastery"), CardType::Sorcery, nID)
{
	// Search your library for up to four basic land cards and reveal them. Put two of them onto the battlefield tapped under
	// your control and the rest into your hand. Then shuffle.
	// Partial: two searches (two lands onto the battlefield, then two into the hand).
	AddSorcery(this, _T("5") GREEN_MANA_TEXT, &CVerdantMasteryCard::BeforeSearch);

	// You may pay {3}{G} rather than pay this spell's mana cost. Put one of them onto the battlefield tapped under an opponent's
	// control if the {3}{G} cost was paid.
	CGenericSpell* pMastery = AddSorcery(this, _T("3") GREEN_MANA_TEXT, &CVerdantMasteryCard::BeforeMastery);
	pMastery->SetAbilityText(_T("Casts for {3}{G} (one of the lands enters under an opponent's control)"));
	pMastery->SetMainSpell(FALSE);
}

bool CVerdantMasteryCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	SearchToBattlefield(GetGame(), pController, 2, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	SearchToHand(GetGame(), pController, 2, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

bool CVerdantMasteryCard::BeforeMastery(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pController);
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);

	// One land onto the battlefield tapped under an opponent's control
	std::set<CCard*> before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.insert(pBattlefield->GetAt(i));
	SearchToBattlefield(GetGame(), pController, 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	if (pOpponent)
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pLand = pBattlefield->GetAt(i);
			if (before.find(pLand) == before.end() && pLand->GetCardType().IsLand())
			{
				CTransferControlModifier(GetGame(), pLand, pLand).ApplyTo(pOpponent);
				break;
			}
		}

	// Two onto the battlefield tapped under your control and the rest into your hand
	SearchToBattlefield(GetGame(), pController, 2, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	SearchToHand(GetGame(), pController, 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

//____________________________________________________________________________
//
CWitherbloomCommandCard::CWitherbloomCommandCard(CGame* pGame, UINT nID)
	: CStxCommandBase(pGame, _T("Witherbloom Command"), nID)
	, m_LandCardFilter(_T("a land card"), _T("land cards"), new CardTypeComparer(CardType::_Land, false))
{
	// Choose two -
	// * Target player mills three cards, then you return a land card from your graveyard to your hand.
	// * Destroy target noncreature, nonland permanent with mana value 2 or less.
	// * Target creature gets -3/-1 until end of turn.
	// * Target opponent loses 2 life and you gain 2 life.
	AddModeSpells(BLACK_MANA_TEXT GREEN_MANA_TEXT);
}

CardComparer* CWitherbloomCommandCard::NewModeComparer(int nMode) const
{
	switch (nMode)
	{
	case 1: return new AndCardComparer(
				new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)),
					new NegateCardComparer(new CardTypeComparer(CardType::_Land, false))),
				new ConvertedManaCostComparer<std::less_equal<int> >(2));
	case 2: return new AnyCreatureComparer;
	default: return FALSE_CARD_COMPARER;
	}
}

BOOL CWitherbloomCommandCard::ModeTargetsPlayers(int nMode) const
{
	return nMode == 0 || nMode == 3;
}

void CWitherbloomCommandCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	if (nMode == 3)
		pTargeting->SetIncludeOpponentPlayersOnly();
	pTargeting->SetDefaultCharacteristic(Characteristic::Negative);
}

LPCTSTR CWitherbloomCommandCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0: return _T("Target player mills three cards; return a land card");
	case 1: return _T("Destroy target noncreature, nonland permanent with mana value 2 or less");
	case 2: return _T("Target creature gets -3/-1");
	default: return _T("Target opponent loses 2 life and you gain 2 life");
	}
}

void CWitherbloomCommandCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	group.GetCardSubjects(cards);
	CCard* pCard = (cards.GetSize() > 0 && cards.GetAt(0)->GetZoneId() == ZoneId::Battlefield) ? cards.GetAt(0) : NULL;
	CPlayer* pPlayer = group.PlayerSubjectBegin() != group.PlayerSubjectEnd() ? const_cast<CPlayer*>(*group.PlayerSubjectBegin()) : NULL;
	CPlayer* pController = pAction->GetController();

	switch (nMode)
	{
	case 0:
		if (pPlayer)
			Mill(pPlayer, 3);
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &m_LandCardFilter, ZoneId::Hand, MoveType::Others);
		break;
	case 1:
		if (pCard)
			DestroyPermanent(pCard, pController);
		break;
	case 2:
		if (pCard)
			PumpCreature(pCard, -3, -1);
		break;
	case 3:
		if (pPlayer)
		{
			LoseLife(this, pPlayer, 2);
			GainLife(this, pController, 2);
		}
		break;
	}
}

//____________________________________________________________________________
//
// Instants

#define CHANDRA_THE_FIREBRAND_EFFECT_NAME	_T("Chandra, the Firebrand Effect")
#define CHANDRA_THE_FIREBRAND_EFFECT_ID		61018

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

//____________________________________________________________________________
//
CAcademicDisputeCard::CAcademicDisputeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Academic Dispute"), CardType::Instant, nID)
	, m_Learn(this)
{
	// Target creature blocks this turn if able. You may have it gain reach until end of turn. Learn.
	// Partial: the engine has no "blocks if able" (it gains reach).
	AddCreatureInstant(this, RED_MANA_TEXT, Characteristic::Negative, &CAcademicDisputeCard::BeforeEffect);
}

bool CAcademicDisputeCard::BeforeEffect(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Reach);
	m_Learn.Learn(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CArcaneSubtractionCard::CArcaneSubtractionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Arcane Subtraction"), CardType::Instant, nID)
	, m_Learn(this)
{
	// Target creature gets -4/-0 until end of turn. Learn.
	AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT, Characteristic::Negative, &CArcaneSubtractionCard::BeforeEffect);
}

bool CArcaneSubtractionCard::BeforeEffect(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		PumpCreature(pCard, -4, 0);
	m_Learn.Learn(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CEnthusiasticStudyCard::CEnthusiasticStudyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Enthusiastic Study"), CardType::Instant, nID)
	, m_Learn(this)
{
	// Target creature gets +3/+1 and gains trample until end of turn. Learn.
	AddCreatureInstant(this, _T("2") RED_MANA_TEXT, Characteristic::Positive, &CEnthusiasticStudyCard::BeforeEffect);
}

bool CEnthusiasticStudyCard::BeforeEffect(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		PumpCreature(pCard, 3, 1, CreatureKeyword::Trample);
	m_Learn.Learn(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CBalefulMasteryCard::CBalefulMasteryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Baleful Mastery"), CardType::Instant, nID)
{
	// Exile target creature or planeswalker.
	AddCreatureOrPlaneswalkerInstant(this, _T("3") BLACK_MANA_TEXT, &CBalefulMasteryCard::BeforeExile);

	// You may pay {1}{B} rather than pay this spell's mana cost. If the {1}{B} cost was paid, an opponent draws a card.
	CTargetSpell* pMastery = AddCreatureOrPlaneswalkerInstant(this, _T("1") BLACK_MANA_TEXT, &CBalefulMasteryCard::BeforeMastery);
	pMastery->SetAbilityText(_T("Casts for {1}{B} (an opponent draws a card)"));
	pMastery->SetMainSpell(FALSE);
}

bool CBalefulMasteryCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

bool CBalefulMasteryCard::BeforeMastery(CAbilityAction* pAction)
{
	BeforeExile(pAction);
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pAction->GetController());
	if (pOpponent)
		DrawCards(GetGame(), pOpponent, 1);
	return false;
}

//____________________________________________________________________________
//
CBeamingDefianceCard::CBeamingDefianceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Beaming Defiance"), CardType::Instant, nID)
{
	// Target creature you control gets +2/+2 and gains hexproof until end of turn.
	AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CBeamingDefianceCard::BeforeEffect)
		->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CBeamingDefianceCard::BeforeEffect(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		PumpCreature(pCard, 2, 2);
		GainCardKeyword(pCard, CardKeyword::Hexproof);
	}
	return false;
}

//____________________________________________________________________________
//
CBigPlayCard::CBigPlayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Big Play"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 and gains reach until end of turn. Put a +1/+1 counter on it.
	AddCreatureInstant(this, _T("1") GREEN_MANA_TEXT, Characteristic::Positive, &CBigPlayCard::BeforeEffect);
}

bool CBigPlayCard::BeforeEffect(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		PumpCreature(pCard, 2, 2, CreatureKeyword::Reach);
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CBuryInBooksCard::CBuryInBooksCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bury in Books"), CardType::Instant, nID)
{
	// Put target creature into its owner's library second from the top.
	AddCreatureInstant(this, _T("4") BLUE_MANA_TEXT, Characteristic::Negative, &CBuryInBooksCard::BeforeBury);

	// This spell costs {2} less to cast if it targets an attacking creature. (a second version for attacking creatures)
	CTargetSpell* pReduced = AddCreatureInstant(this, _T("2") BLUE_MANA_TEXT, Characteristic::Negative, &CBuryInBooksCard::BeforeBury);
	pReduced->GetTargeting()->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	pReduced->SetAbilityText(_T("Casts for {2}{U} on an attacking creature"));
	pReduced->SetMainSpell(FALSE);
}

bool CBuryInBooksCard::BeforeBury(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	// Second from the top (as Teferi, Hero of Dominaria): the top card goes back over it
	CZone* pLibrary = pCard->GetOwner()->GetZoneById(ZoneId::Library);
	CCountedCardContainer top;
	if (pLibrary->GetSize() > 0)
		top.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1), CardPlacement::Top);

	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Library && top.GetSize() > 0)
		pLibrary->ReorderCards(top, CardPlacement::Top);
	return false;
}

//____________________________________________________________________________
//
CChargeThroughCard::CChargeThroughCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Charge Through"), CardType::Instant, nID)
{
	// Target creature gains trample until end of turn. Draw a card.
	AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CChargeThroughCard::BeforeEffect);
}

bool CChargeThroughCard::BeforeEffect(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Trample);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CClosingStatementCard::CClosingStatementCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Closing Statement"), CardType::Instant, nID)
{
	// This spell costs {2} less to cast during your end step.
	// Destroy target creature or planeswalker you don't control. Put a +1/+1 counter on up to one target creature you control.
	LPCTSTR costs[] = { _T("3") WHITE_MANA_TEXT BLACK_MANA_TEXT, _T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, costs[i],
				NewCreatureOrPlaneswalkerComparer(), FALSE,
				new AnyCreatureComparer, FALSE, _T("")));
		cpSpell->GetTargeting1()->SetIncludeNonControllerCardsOnly();
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->GetTargeting2()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CClosingStatementCard::BeforeEffect));
		if (i > 0)
		{
			cpSpell->SetAbilityText(_T("Casts for {1}{W}{B} during your end step"));
			cpSpell->SetMainSpell(FALSE);
			AddPlayableIf(this, cpSpell.GetPointer(), &CClosingStatementCard::IsYourEndStep);
		}
		AddSpell(cpSpell.GetPointer());
	}
}

BOOL CClosingStatementCard::IsYourEndStep(BOOL bIncludeTricks)
{
	CNode* pNode = GetGame()->GetCurrentNode();
	return GetGame()->GetActivePlayer() == GetController() && pNode && pNode->GetNodeId() == NodeId::EndStep;
}

bool CClosingStatementCard::BeforeEffect(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CCard* pCard1 = GetGroupCard(pDoubleAction->GetTargetGroup1());
	CCard* pCard2 = GetGroupCard(pDoubleAction->GetTargetGroup2());
	if (pCard1 && pCard1->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard1, pAction->GetController());
	if (pCard2 && pCard2->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard2);
	return false;
}

//____________________________________________________________________________
//
CCreativeOutburstCard::CCreativeOutburstCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Creative Outburst"), CardType::Instant, nID)
{
	// Creative Outburst deals 5 damage to any target. Look at the top five cards of your library. Put one of them into your
	// hand and the rest on the bottom of your library in a random order.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCreativeOutburstCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());

	// {U/R}{U/R}, Discard this card: Create a Treasure token.
	AddDiscardTreasureAbilities(this, &CCreativeOutburstCard::BeforeTreasure);
}

bool CCreativeOutburstCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 5);
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 5, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return false;
}

bool CCreativeOutburstCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCrushingDisappointmentCard::CCrushingDisappointmentCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Crushing Disappointment"), CardType::Instant, nID)
{
	// Each player loses 2 life. You draw two cards.
	AddInstant(this, _T("3") BLACK_MANA_TEXT, &CCrushingDisappointmentCard::BeforeEffect);
}

bool CCrushingDisappointmentCard::BeforeEffect(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		LoseLife(this, GetGame()->GetPlayer(ip), 2);
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CCurateCard::CCurateCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Curate"), CardType::Instant, nID)
{
	// Surveil 2. Draw a card.
	AddInstant(this, _T("1") BLUE_MANA_TEXT, &CCurateCard::BeforeEffect);
}

bool CCurateCard::BeforeEffect(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CDecisiveDenialCard::CDecisiveDenialCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Decisive Denial"), CardType::Instant, nID)
{
	// Choose one -
	// * Target creature you control fights target creature you don't control.
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, GREEN_MANA_TEXT BLUE_MANA_TEXT,
				new AnyCreatureComparer, FALSE,
				new AnyCreatureComparer, FALSE, _T("")));
		cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Target creature you control fights target creature you don't control"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDecisiveDenialCard::BeforeFight));
		AddSpell(cpSpell.GetPointer());
	}
	// * Counter target noncreature spell unless its controller pays {3}. (as Mana Leak)
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, GREEN_MANA_TEXT BLUE_MANA_TEXT,
				new NegateCardComparer(new CardTypeComparer(CardType::Creature, false))));
		cpSpell->SetCanBeDenied();
		cpSpell->GetDenialCost().SetManaCost(_T("3"));
		cpSpell->SetAbilityText(_T("Counter target noncreature spell unless its controller pays {3}"));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CDecisiveDenialCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (pCard1 && pCard2)
		Fight(pCard1, pCard2);
	return false;
}

//____________________________________________________________________________
//
CDefendTheCampusCard::CDefendTheCampusCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Defend the Campus"), CardType::Instant, nID)
{
	// Choose one -
	// * Creatures you control get +1/+1 until end of turn.
	CGenericSpell* pPump = AddInstant(this, _T("3") WHITE_MANA_TEXT, &CDefendTheCampusCard::BeforePump);
	pPump->SetAbilityText(_T("Creatures you control get +1/+1 until end of turn"));

	// * Destroy target creature with power 4 or greater.
	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, _T("3") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::greater_equal<int> >(4)),
		ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target creature with power 4 or greater"));
}

bool CDefendTheCampusCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1);
	return true;
}

//____________________________________________________________________________
//
CDivideByZeroCard::CDivideByZeroCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Divide by Zero"), CardType::Instant, nID)
	, m_Learn(this)
{
	// Return target spell or permanent with mana value 1 or greater to its owner's hand. Learn.
	// Partial: only permanents (not spells).
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("2") BLUE_MANA_TEXT,
		new ConvertedManaCostComparer<std::greater_equal<int> >(1), ZoneId::Hand, MoveType::Others);
	pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDivideByZeroCard::BeforeLearn));
}

bool CDivideByZeroCard::BeforeLearn(CAbilityAction* pAction)
{
	m_Learn.Learn(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CEurekaMomentCard::CEurekaMomentCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Eureka Moment"), CardType::Instant, nID)
{
	// Draw two cards. You may put a land card from your hand onto the battlefield.
	AddInstant(this, _T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT, &CEurekaMomentCard::BeforeEffect);
}

bool CEurekaMomentCard::BeforeEffect(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("lands")), ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CExpelCard::CExpelCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Expel"), CardType::Instant, nID)
{
	// Exile target tapped creature.
	AddMoveInstant(this, _T("2") WHITE_MANA_TEXT, new AndCardComparer(new AnyCreatureComparer, new TappedComparer),
		ZoneId::Exile, MoveType::Others);
}

//____________________________________________________________________________
//
CExplosiveWelcomeCard::CExplosiveWelcomeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Explosive Welcome"), CardType::Instant, nID)
{
	// Explosive Welcome deals 5 damage to any target and 3 damage to any other target. Add {R}{R}{R}.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, _T("7") RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), TRUE,
			NewCreatureOrPlaneswalkerComparer(), TRUE, _T(""), TRUE));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CExplosiveWelcomeCard::BeforeEffect));
	AddSpell(cpSpell.GetPointer());
}

bool CExplosiveWelcomeCard::BeforeEffect(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (pDoubleAction)
	{
		DealDamageToGroup(this, pDoubleAction->GetTargetGroup1(), 5);
		DealDamageToGroup(this, pDoubleAction->GetTargetGroup2(), 3);
	}
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT))
		.ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CFirstDayOfClassCard::CFirstDayOfClassCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("First Day of Class"), CardType::Instant, nID)
	, m_Learn(this)
	, m_nTurn(-1)
{
	// Whenever a creature you control enters this turn, put a +1/+1 counter on it and it gains haste until end of turn. Learn.
	AddInstant(this, _T("1") RED_MANA_TEXT, &CFirstDayOfClassCard::BeforeLearn);

	// The delayed ability: a trigger of this card in the graveyard during the turn it resolved (as Abnormal Endurance)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFirstDayOfClassCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFirstDayOfClassCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CFirstDayOfClassCard::BeforeLearn(CAbilityAction* pAction)
{
	m_nTurn = GetGame()->GetGameTurnNumber();
	m_Learn.Learn(pAction->GetController());
	return true;
}

bool CFirstDayOfClassCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || m_nTurn != GetGame()->GetGameTurnNumber() || GetZoneId() != ZoneId::Graveyard)
		return false;

	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CFirstDayOfClassCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
		PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);
	}
	return true;
}

//____________________________________________________________________________
//
CFlunkCard::CFlunkCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Flunk"), CardType::Instant, nID)
{
	// Target creature gets -X/-X until end of turn, where X is 7 minus the number of cards in that creature's controller's hand.
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &CFlunkCard::BeforeEffect);
}

bool CFlunkCard::BeforeEffect(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	int nX = 7 - pCard->GetController()->GetZoneById(ZoneId::Hand)->GetSize();
	if (nX > 0)
		PumpCreature(pCard, -nX, -nX);
	return false;
}

//____________________________________________________________________________
//
CFortifyingDraughtCard::CFortifyingDraughtCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fortifying Draught"), CardType::Instant, nID)
{
	// You gain 2 life. Target creature gets +X/+X until end of turn, where X is the amount of life you gained this turn.
	AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CFortifyingDraughtCard::BeforeEffect);
}

bool CFortifyingDraughtCard::BeforeEffect(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	GainLife(this, pController, 2);

	CCard* pCard = GetFirstCardTarget(pAction);
	int nX = GET_INTEGER(pController->GetLifeGainThisTurn());
	if (pCard && nX > 0)
		PumpCreature(pCard, nX, nX);
	return false;
}

//____________________________________________________________________________
//
CFractureCard::CFractureCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fracture"), CardType::Instant, nID)
{
	// Destroy target artifact, enchantment, or planeswalker.
	AddMoveInstant(this, WHITE_MANA_TEXT BLACK_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact | CardType::_Enchantment | CardType::Planeswalker, false),
		ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CHarnessInfinityCard::CHarnessInfinityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Harness Infinity"), CardType::Instant, nID)
{
	// Exchange your hand and graveyard. Exile Harness Infinity.
	CGenericSpell* pSpell = AddInstant(this,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT,
		&CHarnessInfinityCard::BeforeEffect);
	pSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
}

bool CHarnessInfinityCard::BeforeEffect(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);

	CCountedCardContainer hand, graveyard;
	for (int i = 0; i < pHand->GetSize(); ++i)
		hand.AddCard(pHand->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		graveyard.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);

	for (int i = 0; i < hand.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Others).ApplyTo(hand.GetAt(i));
	for (int i = 0; i < graveyard.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(graveyard.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CHeatedDebateCard::CHeatedDebateCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Heated Debate"), CardType::Instant, nID)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Heated Debate deals 4 damage to target creature or planeswalker.
	AddCreatureOrPlaneswalkerInstant(this, _T("2") RED_MANA_TEXT, &CHeatedDebateCard::BeforeEffect);
}

bool CHeatedDebateCard::BeforeEffect(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		DealDamageToCreatureOrPlaneswalker(this, pCard, 4);
	return false;
}

//____________________________________________________________________________
//
CInfuseWithVitalityCard::CInfuseWithVitalityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Infuse with Vitality"), CardType::Instant, nID)
	, m_pTarget(NULL)
	, m_nTurn(-1)
{
	// Until end of turn, target creature gains deathtouch and "When this creature dies, return it to the battlefield tapped
	// under its owner's control." You gain 2 life.
	AddCreatureInstant(this, BLACK_MANA_TEXT GREEN_MANA_TEXT, Characteristic::Positive, &CInfuseWithVitalityCard::BeforeVitality);

	// The granted ability: a trigger of this card in the graveyard that remembers the creature until end of turn (as Abnormal
	// Endurance)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CInfuseWithVitalityCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInfuseWithVitalityCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CInfuseWithVitalityCard::BeforeVitality(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);

	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	GainCardKeyword(pCard, CardKeyword::Deathtouch);
	m_pTarget = pCard;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CInfuseWithVitalityCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pTarget && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CInfuseWithVitalityCard::BeforeReturn(CAbilityAction* pAction)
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
CLashOfMaliceCard::CLashOfMaliceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lash of Malice"), CardType::Instant, nID)
{
	// Target creature gets +2/-2 until end of turn.
	AddPumpInstant(this, BLACK_MANA_TEXT, 2, -2);
}

//____________________________________________________________________________
//
CLoreholdCommandCard::CLoreholdCommandCard(CGame* pGame, UINT nID)
	: CStxCommandBase(pGame, _T("Lorehold Command"), nID, TRUE)
	, m_PermanentFilter(_T("a permanent"), _T("permanents"), new TrueCardComparer)
{
	// Choose two -
	// * Create a 3/2 red and white Spirit creature token.
	// * Creatures you control get +1/+0 and gain indestructible and haste until end of turn.
	// * Lorehold Command deals 3 damage to any target. Target player gains 3 life.
	// * Sacrifice a permanent, then draw two cards.
	// Partial: the life of the third mode is gained by you (it has only the damage target).
	AddModeSpells(_T("3") RED_MANA_TEXT WHITE_MANA_TEXT);
}

BOOL CLoreholdCommandCard::ModeHasTargets(int nMode) const
{
	return nMode == 2;
}

CardComparer* CLoreholdCommandCard::NewModeComparer(int nMode) const
{
	return NewCreatureOrPlaneswalkerComparer();
}

BOOL CLoreholdCommandCard::ModeTargetsPlayers(int nMode) const
{
	return TRUE;
}

void CLoreholdCommandCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetDefaultCharacteristic(Characteristic::Negative);
}

LPCTSTR CLoreholdCommandCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0: return _T("Create a 3/2 Spirit");
	case 1: return _T("Creatures you control get +1/+0, indestructible and haste");
	case 2: return _T("3 damage to any target; gain 3 life");
	default: return _T("Sacrifice a permanent, then draw two cards");
	}
}

void CLoreholdCommandCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	switch (nMode)
	{
	case 0:
		CreateTokens(GetGame(), pController, SPIRIT_U_TOKEN_NAME, SPIRIT_U_TOKEN_ID, 1);
		break;
	case 1:
		{
			CCountedCardContainer creatures;
			GetCreatures(GetGame(), pController, TRUE, creatures);
			for (int i = 0; i < creatures.GetSize(); ++i)
			{
				PumpCreature(creatures.GetAt(i), 1, 0, CreatureKeyword::Haste);
				GainCardKeyword(creatures.GetAt(i), CardKeyword::Indestructible);
			}
		}
		break;
	case 2:
		DealDamageToGroup(this, group, 3);
		GainLife(this, pController, 3);
		break;
	case 3:
		ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_PermanentFilter, ZoneId::Graveyard, MoveType::Sacrifice);
		DrawCards(GetGame(), pController, 2);
		break;
	}
}

//____________________________________________________________________________
//
CMagmaOpusCard::CMagmaOpusCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Magma Opus"), CardType::Instant, nID)
	, m_TapSelection(pGame, CSelectionSupport::SelectionCallback(this, &CMagmaOpusCard::OnTapSelected))
{
	// Magma Opus deals 4 damage divided as you choose among any number of targets. Tap two target permanents. Create a 4/4 blue
	// and red Elemental creature token. Draw two cards.
	// Partial: the damage can't target planeswalkers, and the two permanents to tap are chosen on resolution.
	CTargetChgLifeSpell* pSpell = AddDamageInstant(this, _T("6") BLUE_MANA_TEXT RED_MANA_TEXT, 4, new AnyCreatureComparer, TRUE);
	pSpell->GetTargeting()->SetSubjectCount(1, 4);
	pSpell->GetTargeting()->SetDistributeValues();
	pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMagmaOpusCard::BeforeOpus));

	// {U/R}{U/R}, Discard this card: Create a Treasure token.
	AddDiscardTreasureAbilities(this, &CMagmaOpusCard::BeforeTreasure);
}

bool CMagmaOpusCard::BeforeOpus(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreateTokens(GetGame(), pController, ELEMENTAL_BE_TOKEN_NAME, ELEMENTAL_BE_TOKEN_ID, 1);
	DrawCards(GetGame(), pController, 2);

	// Tap two permanents (chosen on resolution among the untapped ones)
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetOrientation()->IsTapped())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Tap %s"), pCard->GetCardName());
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_TapSelection.AddSelectionRequest(entries, 0, entries.size() < 2 ? (int)entries.size() : 2, NULL, pController);
	return true;	// the spell deals the damage
}

void CMagmaOpusCard::OnTapSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() == ZoneId::Battlefield)
				CCardOrientationModifier(TRUE).ApplyTo(pCard);
		}
}

bool CMagmaOpusCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMakeYourMarkCard::CMakeYourMarkCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Make Your Mark"), CardType::Instant, nID)
	, m_pTarget(NULL)
	, m_nTurn(-1)
{
	// {R/W}: Target creature gets +1/+0 until end of turn. When that creature dies this turn, create a 3/2 red and white Spirit
	// creature token.
	std::vector<CString> costs;
	GetHybridCosts(_T(""), 1, RED_MANA_TEXT, WHITE_MANA_TEXT, costs);
	for (size_t i = 0; i < costs.size(); ++i)
	{
		CTargetSpell* pSpell = AddCreatureInstant(this, costs[i], Characteristic::Positive, &CMakeYourMarkCard::BeforePump);
		if (i > 0)
			pSpell->SetMainSpell(FALSE);
	}

	// The delayed ability: a trigger of this card in the graveyard (as Abnormal Endurance)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMakeYourMarkCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMakeYourMarkCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CMakeYourMarkCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	PumpCreature(pCard, 1, 0);
	m_pTarget = pCard;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CMakeYourMarkCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pTarget && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CMakeYourMarkCard::BeforeToken(CAbilityAction* pAction)
{
	m_pTarget = NULL;
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_U_TOKEN_NAME, SPIRIT_U_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CMortalitySpearCard::CMortalitySpearCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mortality Spear"), CardType::Instant, nID)
{
	// Destroy target nonland permanent.
	AddMoveInstant(this, _T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), ZoneId::Graveyard, MoveType::Destroy);

	// This spell costs {2} less to cast if you gained life this turn.
	CTargetMoveCardSpell* pReduced = AddMoveInstant(this, BLACK_MANA_TEXT GREEN_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), ZoneId::Graveyard, MoveType::Destroy);
	pReduced->SetAbilityText(_T("Casts for {B}{G} (you gained life this turn)"));
	pReduced->SetMainSpell(FALSE);
	AddPlayableIf(this, pReduced, &CMortalitySpearCard::GainedLife);
}

BOOL CMortalitySpearCard::GainedLife(BOOL bIncludeTricks)
{
	return GetController()->GetLifeGainThisTurn() > Life(0);
}

bool CMortalitySpearCard::BeforeEffect(CAbilityAction* pAction)
{
	return true;
}

//____________________________________________________________________________
//
CPlumbTheForbiddenCard::CPlumbTheForbiddenCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Plumb the Forbidden"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, you may sacrifice one or more creatures. When you do, copy this spell for each
	// creature sacrificed this way. You draw a card and lose 1 life.
	// Partial: one version for each number of creatures sacrificed (0 to 3); the effect is done once more for each one.
	for (int n = 0; n <= 3; ++n)
	{
		CGenericSpell* pSpell = AddInstant(this, _T("1") BLACK_MANA_TEXT, &CPlumbTheForbiddenCard::BeforeDraw);
		if (n > 0)
		{
			pSpell->GetCost().AddSacrificeCardCost(n, CCardFilter::GetFilter(_T("creatures")));
			CString strText;
			strText.Format(_T("Casts sacrificing %d creature(s)"), n);
			pSpell->SetAbilityText(strText);
			pSpell->SetMainSpell(FALSE);
		}
		m_pSpells[n] = pSpell;
	}
}

bool CPlumbTheForbiddenCard::BeforeDraw(CAbilityAction* pAction)
{
	int nTimes = 1;
	for (int n = 0; n <= 3; ++n)
		if (m_pSpells[n] == pAction->GetAbility())
			nTimes = n + 1;

	for (int i = 0; i < nTimes; ++i)
	{
		DrawCards(GetGame(), pAction->GetController(), 1);
		LoseLife(this, pAction->GetController(), 1);
	}
	return true;
}

//____________________________________________________________________________
//
CPopQuizCard::CPopQuizCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pop Quiz"), CardType::Instant, nID)
	, m_Learn(this)
{
	// Draw a card. Learn.
	AddInstant(this, _T("2") BLUE_MANA_TEXT, &CPopQuizCard::BeforeDraw);
}

bool CPopQuizCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	m_Learn.Learn(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPracticalResearchCard::CPracticalResearchCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Practical Research"), CardType::Instant, nID)
	, m_DiscardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CPracticalResearchCard::OnDiscardSelected))
{
	// Draw four cards. Then discard two cards unless you discard an instant or sorcery card.
	AddInstant(this, _T("3") BLUE_MANA_TEXT RED_MANA_TEXT, &CPracticalResearchCard::BeforeDraw);
}

bool CPracticalResearchCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 4);

	const CCardFilter* pFilter = CCardFilter::GetFilter(_T("instant cards or sorcery cards"));
	if (!pFilter->CountIncluded(pController->GetZoneById(ZoneId::Hand)->GetCardContainer()))
	{
		DiscardCards(GetGame(), pController, 2);
		return true;
	}

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Discard an instant or sorcery card");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Discard two cards");
		entries.push_back(entry);
	}
	m_DiscardSelection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CPracticalResearchCard::OnDiscardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 1)
				ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("instant cards or sorcery cards")),
					ZoneId::Graveyard, MoveType::Discard);
			else
				DiscardCards(GetGame(), pSelectionPlayer, 2);
			break;
		}
}

//____________________________________________________________________________
//
CPrismariCommandCard::CPrismariCommandCard(CGame* pGame, UINT nID)
	: CStxCommandBase(pGame, _T("Prismari Command"), nID, TRUE)
{
	// Choose two -
	// * Prismari Command deals 2 damage to any target.
	// * Target player draws two cards, then discards two cards.
	// * Target player creates a Treasure token.
	// * Destroy target artifact.
	AddModeSpells(_T("1") BLUE_MANA_TEXT RED_MANA_TEXT);
}

CardComparer* CPrismariCommandCard::NewModeComparer(int nMode) const
{
	switch (nMode)
	{
	case 0: return NewCreatureOrPlaneswalkerComparer();
	case 3: return new CardTypeComparer(CardType::Artifact, false);
	default: return FALSE_CARD_COMPARER;
	}
}

BOOL CPrismariCommandCard::ModeTargetsPlayers(int nMode) const
{
	return nMode <= 2;
}

void CPrismariCommandCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetDefaultCharacteristic(nMode == 1 || nMode == 2 ? Characteristic::Positive : Characteristic::Negative);
}

LPCTSTR CPrismariCommandCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0: return _T("2 damage to any target");
	case 1: return _T("Target player draws two cards, then discards two");
	case 2: return _T("Target player creates a Treasure");
	default: return _T("Destroy target artifact");
	}
}

void CPrismariCommandCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CPlayer* pPlayer = GetGroupPlayer(group);
	switch (nMode)
	{
	case 0:
		DealDamageToGroup(this, group, 2);
		break;
	case 1:
		if (pPlayer)
		{
			DrawCards(GetGame(), pPlayer, 2);
			DiscardCards(GetGame(), pPlayer, 2);
		}
		break;
	case 2:
		if (pPlayer)
			CreateTreasure(GetGame(), pPlayer, 1);
		break;
	case 3:
		{
			CCard* pCard = GetGroupCard(group);
			if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
				DestroyPermanent(pCard, pAction->GetController());
		}
		break;
	}
}

//____________________________________________________________________________
//
CProfessorsWarningCard::CProfessorsWarningCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Professor's Warning"), CardType::Instant, nID)
{
	// Choose one -
	// * Put a +1/+1 counter on target creature.
	AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Positive, &CProfessorsWarningCard::BeforeCounter)
		->SetAbilityText(_T("Put a +1/+1 counter on target creature"));
	// * Target creature gains indestructible until end of turn.
	AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Positive, &CProfessorsWarningCard::BeforeIndestructible)
		->SetAbilityText(_T("Target creature gains indestructible until end of turn"));
}

bool CProfessorsWarningCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

bool CProfessorsWarningCard::BeforeIndestructible(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		GainCardKeyword(pCard, CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CQuandrixCommandCard::CQuandrixCommandCard(CGame* pGame, UINT nID)
	: CStxCommandBase(pGame, _T("Quandrix Command"), nID, TRUE)
{
	// Choose two -
	// * Return target creature or planeswalker to its owner's hand.
	// * Counter target artifact or enchantment spell.
	// * Put two +1/+1 counters on target creature.
	// * Target player shuffles up to three target cards from their graveyard into their library.
	// Partial: without the counter mode (it can't be combined with targets on the battlefield), and the player chooses the cards
	// of the last mode.
	AddModeSpells(_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT);
}

BOOL CQuandrixCommandCard::ModeAvailable(int nMode) const
{
	return nMode != 1;
}

CardComparer* CQuandrixCommandCard::NewModeComparer(int nMode) const
{
	switch (nMode)
	{
	case 0: return NewCreatureOrPlaneswalkerComparer();
	case 2: return new AnyCreatureComparer;
	default: return FALSE_CARD_COMPARER;
	}
}

BOOL CQuandrixCommandCard::ModeTargetsPlayers(int nMode) const
{
	return nMode == 3;
}

void CQuandrixCommandCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetDefaultCharacteristic(nMode == 0 ? Characteristic::Negative : Characteristic::Positive);
}

LPCTSTR CQuandrixCommandCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0: return _T("Return target creature or planeswalker to its owner's hand");
	case 1: return _T("Counter target artifact or enchantment spell");
	case 2: return _T("Put two +1/+1 counters on target creature");
	default: return _T("Target player shuffles up to three cards from their graveyard into their library");
	}
}

void CQuandrixCommandCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CCard* pCard = GetGroupCard(group);
	if (pCard && pCard->GetZoneId() != ZoneId::Battlefield)
		pCard = NULL;

	switch (nMode)
	{
	case 0:
		if (pCard)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
		break;
	case 2:
		if (pCard)
			CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pCard);
		break;
	case 3:
		{
			CPlayer* pPlayer = GetGroupPlayer(group);
			if (pPlayer)
			{
				ChooseAndMove(GetGame(), pPlayer, ZoneId::Graveyard, 0, 3, CCardFilter::GetFilter(_T("cards")), ZoneId::Library, MoveType::Others);
				pPlayer->GetZoneById(ZoneId::Library)->Shuffle();
			}
		}
		break;
	}
}

//____________________________________________________________________________
//
CRejectCard::CRejectCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Reject"), CardType::Instant, nID)
{
	// Counter target creature or planeswalker spell unless its controller pays {3}. If that spell is countered this way, exile
	// it instead of putting it into its owner's graveyard. (as Mana Leak and Dissipate)
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT,
			new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false)));
	cpSpell->SetCanBeDenied();
	cpSpell->GetDenialCost().SetManaCost(_T("3"));
	cpSpell->SetToZone(ZoneId::Exile, TRUE);
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CResculptCard::CResculptCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Resculpt"), CardType::Instant, nID)
{
	// Exile target artifact or creature. Its controller creates a 4/4 blue and red Elemental creature token.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT,
			new CardTypeComparer(CardType::Artifact | CardType::Creature, false), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CResculptCard::BeforeEffect));
	AddSpell(cpSpell.GetPointer());
}

bool CResculptCard::BeforeEffect(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	CPlayer* pPlayer = pCard->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CreateTokens(GetGame(), pPlayer, ELEMENTAL_BE_TOKEN_NAME, ELEMENTAL_BE_TOKEN_ID, 1);
	return false;
}

//____________________________________________________________________________
//
CRushedRebirthCard::CRushedRebirthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rushed Rebirth"), CardType::Instant, nID)
	, m_pTarget(NULL)
	, m_nTurn(-1)
	, m_nManaValue(0)
{
	// Choose target creature. When that creature dies this turn, search your library for a creature card with lesser mana value,
	// put it onto the battlefield tapped, then shuffle.
	AddCreatureInstant(this, BLACK_MANA_TEXT GREEN_MANA_TEXT, Characteristic::Positive, &CRushedRebirthCard::BeforeChoose);

	// The delayed ability: a trigger of this card in the graveyard (as Abnormal Endurance)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRushedRebirthCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRushedRebirthCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CRushedRebirthCard::BeforeChoose(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	m_pTarget = pCard;
	m_nTurn = GetGame()->GetGameTurnNumber();
	m_nManaValue = (int)pCard->GetConvertedManaCost();
	return false;
}

bool CRushedRebirthCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pTarget && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CRushedRebirthCard::BeforeSearch(CAbilityAction* pAction)
{
	m_pTarget = NULL;

	CCardFilter filter;
	filter.AddComparer(new CardTypeComparer(CardType::Creature, false));
	filter.AddComparer(new ConvertedManaCostComparer<std::less<int> >(m_nManaValue));
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &filter, TRUE);
	return true;
}

//____________________________________________________________________________
//
CSemestersEndCard::CSemestersEndCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Semester's End"), CardType::Instant, nID)
	, m_nTurn(-1)
{
	// Exile any number of target creatures and/or planeswalkers you control. At the beginning of the next end step, return each
	// of them to the battlefield under its owner's control. Each of them enters with an additional +1/+1 counter on it if it's a
	// creature and an additional loyalty counter on it if it's a planeswalker.
	// Partial: up to five targets; they return at the end step of this turn (the counters are put as they return).
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("3") WHITE_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetSubjectCount(1, 5);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSemestersEndCard::BeforeExile));
	AddSpell(cpSpell.GetPointer());

	// The delayed ability: a trigger of this card in the graveyard at the beginning of the end step (as Arclight Phoenix)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSemestersEndCard::SetEndStepContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSemestersEndCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CSemestersEndCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile && !pCard->GetCardType().IsToken())
			m_Exiled.AddCard(pCard, CardPlacement::Top);
	}
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CSemestersEndCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetZoneId() == ZoneId::Graveyard && m_Exiled.GetSize() > 0 && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CSemestersEndCard::BeforeReturn(CAbilityAction* pAction)
{
	while (m_Exiled.GetSize() > 0)
	{
		CCard* pCard = m_Exiled.GetAt(0);
		m_Exiled.RemoveCard(pCard);
		if (pCard->GetZoneId() != ZoneId::Exile)
			continue;

		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others).ApplyTo(pCard);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		if (pCard->GetCardType().IsCreature())
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
		if (pCard->GetCardType().IsPlaneswalker())
			CCardCounterModifier(LOYALTY_COUNTER, +1).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CShowOfConfidenceCard::CShowOfConfidenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Show of Confidence"), CardType::Instant, nID)
{
	// When you cast this spell, copy it for each other instant and sorcery spell you've cast this turn. You may choose new
	// targets for the copies. Put a +1/+1 counter on target creature. It gains vigilance until end of turn.
	// Partial: the copies aren't made; the target gets one more counter for each other instant and sorcery spell.
	AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CShowOfConfidenceCard::BeforeCounter);
}

bool CShowOfConfidenceCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard)
		return false;

	// This spell is counted among the instant and sorcery spells cast this turn
	int nCount = pAction->GetController()->GetCertainTypeCastedCount(CardType::Instant | CardType::Sorcery);
	if (nCount < 1)
		nCount = 1;
	CCardCounterModifier(_T("+1/+1"), nCount).ApplyTo(pCard);
	PumpCreature(pCard, 0, 0, CreatureKeyword::Vigilance);
	return false;
}

//____________________________________________________________________________
//
CSnowDayCard::CSnowDayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Snow Day"), CardType::Instant, nID)
{
	// Tap up to two target creatures. Those creatures don't untap during their controller's next untap step. Draw two cards,
	// then discard a card.
	AddCreatureInstant(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Characteristic::Negative, &CSnowDayCard::BeforeTap)
		->GetTargeting()->SetSubjectCount(0, 2);
}

bool CSnowDayCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		TapAndSkipUntap(cards.GetAt(i));

	DrawCards(GetGame(), pAction->GetController(), 2);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CSquareUpCard::CSquareUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Square Up"), CardType::Instant, nID)
{
	// {1}{G/U}: Target creature has base power and toughness 4/4 until end of turn.
	std::vector<CString> costs;
	GetHybridCosts(_T("1"), 1, GREEN_MANA_TEXT, BLUE_MANA_TEXT, costs);
	for (size_t i = 0; i < costs.size(); ++i)
	{
		CTargetSpell* pSpell = AddCreatureInstant(this, costs[i], Characteristic::Positive, &CSquareUpCard::BeforeEffect);
		if (i > 0)
			pSpell->SetMainSpell(FALSE);
	}
}

bool CSquareUpCard::BeforeEffect(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		SetBasePowerToughness(pCard, 4, 4, TRUE);
	return false;
}

//____________________________________________________________________________
//
CStudyBreakCard::CStudyBreakCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Study Break"), CardType::Instant, nID)
	, m_Learn(this)
{
	// Tap up to two target creatures. Learn.
	AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Negative, &CStudyBreakCard::BeforeTap)
		->GetTargeting()->SetSubjectCount(0, 2);
}

bool CStudyBreakCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(cards.GetAt(i));
	m_Learn.Learn(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CSuddenBreakthroughCard::CSuddenBreakthroughCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sudden Breakthrough"), CardType::Instant, nID)
{
	// Target creature gets +2/+0 and gains first strike until end of turn. Create a Treasure token.
	AddCreatureInstant(this, _T("1") RED_MANA_TEXT, Characteristic::Positive, &CSuddenBreakthroughCard::BeforeEffect);
}

bool CSuddenBreakthroughCard::BeforeEffect(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
		PumpCreature(pCard, 2, 0, CreatureKeyword::FirstStrike);
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CTangletrapCard::CTangletrapCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tangletrap"), CardType::Instant, nID)
{
	// Choose one -
	// * Tangletrap deals 5 damage to target creature with flying.
	CTargetChgLifeSpell* pDamage = AddDamageInstant(this, _T("1") GREEN_MANA_TEXT, 5,
		new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false)), FALSE);
	pDamage->SetAbilityText(_T("Tangletrap deals 5 damage to target creature with flying"));
	// * Destroy target artifact.
	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, _T("1") GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact, false), ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target artifact"));
}

//____________________________________________________________________________
//
CTeachByExampleCard::CTeachByExampleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Teach by Example"), CardType::Instant, nID)
{
	// {U/R}{U/R}: When you next cast an instant or sorcery spell this turn, copy that spell. You may choose new targets for the
	// copy. (the effect of Chandra, the Firebrand, in Effects)
	std::vector<CString> costs;
	GetHybridCosts(_T(""), 2, BLUE_MANA_TEXT, RED_MANA_TEXT, costs);
	for (size_t i = 0; i < costs.size(); ++i)
	{
		CGenericSpell* pSpell = AddInstant(this, costs[i], &CTeachByExampleCard::BeforeEffect);
		if (i > 0)
			pSpell->SetMainSpell(FALSE);
	}
}

bool CTeachByExampleCard::BeforeEffect(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), CHANDRA_THE_FIREBRAND_EFFECT_NAME, CHANDRA_THE_FIREBRAND_EFFECT_ID, 1, FALSE, ZoneId::_Effects)
		.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTendThePestsCard::CTendThePestsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tend the Pests"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, sacrifice a creature.
	// Create X 1/1 black and green Pest creature tokens with "When this token dies, you gain 1 life," where X is the sacrificed
	// creature's power. (as Severed Strands)
	CGenericSpell* pSpell = AddInstant(this, BLACK_MANA_TEXT GREEN_MANA_TEXT, &CTendThePestsCard::BeforeEffect);
	pSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
}

bool CTendThePestsCard::BeforeEffect(CAbilityAction* pAction)
{
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	if (!pSacrificed || pSacrificed->GetSize() == 0)
		return true;

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pSacrificed->GetAt(0));
	if (pCreature)
		CreateTokens(GetGame(), pAction->GetController(), PEST_A_TOKEN_NAME, PEST_A_TOKEN_ID, GET_INTEGER(pCreature->GetLastKnownPower()));
	return true;
}

//____________________________________________________________________________
//
CTestOfTalentsCard::CTestOfTalentsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Test of Talents"), CardType::Instant, nID)
{
	// Counter target instant or sorcery spell. Search its controller's graveyard, hand, and library for any number of cards with
	// the same name as that spell and exile them. That player shuffles, then draws a card for each card exiled from their hand
	// this way. (the countered spell is exiled, as Dissipate)
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT,
			new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)));
	cpSpell->SetToZone(ZoneId::Exile, TRUE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTestOfTalentsCard::BeforeCounter));
	AddSpell(cpSpell.GetPointer());
}

bool CTestOfTalentsCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pSpell = pAction->GetAssociatedCard();
	if (!pSpell)
		return true;

	CPlayer* pPlayer = pSpell->GetController();
	CString strName = pSpell->GetPrintedCardName();

	int nFromHand = 0;
	ZoneId zones[] = { ZoneId::Graveyard, ZoneId::Hand, ZoneId::Library };
	for (int z = 0; z < 3; ++z)
	{
		CZone* pZone = pPlayer->GetZoneById(zones[z]);
		CCountedCardContainer cards;
		for (int i = 0; i < pZone->GetSize(); ++i)
			if (pZone->GetAt(i) != pSpell && pZone->GetAt(i)->GetPrintedCardName() == strName)
				cards.AddCard(pZone->GetAt(i), CardPlacement::Top);
		for (int i = 0; i < cards.GetSize(); ++i)
		{
			CMoveCardModifier(zones[z], ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
			if (zones[z] == ZoneId::Hand && cards.GetAt(i)->GetZoneId() == ZoneId::Exile)
				++nFromHand;
		}
	}

	pPlayer->GetZoneById(ZoneId::Library)->Shuffle();
	if (nFromHand > 0)
		DrawCards(GetGame(), pPlayer, nFromHand);
	return true;
}

//____________________________________________________________________________
//
CUmbralJukeCard::CUmbralJukeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Umbral Juke"), CardType::Instant, nID)
	, m_SacrificeFilter(_T("a creature or planeswalker"), _T("creatures or planeswalkers"),
		new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false))
{
	// Choose one -
	// * Target player sacrifices a creature or planeswalker of their choice.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") BLACK_MANA_TEXT, FALSE_CARD_COMPARER, TRUE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Target player sacrifices a creature or planeswalker"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUmbralJukeCard::BeforeSacrifice));
		AddSpell(cpSpell.GetPointer());
	}
	// * Create a 2/1 white and black Inkling creature token with flying.
	AddInstant(this, _T("2") BLACK_MANA_TEXT, &CUmbralJukeCard::BeforeToken)
		->SetAbilityText(_T("Create a 2/1 white and black Inkling creature token with flying"));
}

bool CUmbralJukeCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	return false;
}

bool CUmbralJukeCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), INKLING_A_TOKEN_NAME, INKLING_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CVanishingVerseCard::CVanishingVerseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Vanishing Verse"), CardType::Instant, nID)
{
	// Exile target monocolored permanent.
	AddMoveInstant(this, WHITE_MANA_TEXT BLACK_MANA_TEXT, new MonocoloredComparer, ZoneId::Exile, MoveType::Others);
}

//____________________________________________________________________________
//
// White creatures

CAgelessGuardianCard::CAgelessGuardianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ageless Guardian"), CardType::Creature, CREATURE_TYPE2(Spirit, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(4))
{
}

//____________________________________________________________________________
//
CCleverLumimancerCard::CCleverLumimancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Clever Lumimancer"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		WHITE_MANA_TEXT, Power(0), Life(1))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, this creature gets +2/+2 until end of turn.
	AddMagecraftTrigger(this, &CCleverLumimancerCard::BeforePump);
}

bool CCleverLumimancerCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CCombatProfessorCard::CCombatProfessorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Combat Professor"), CardType::Creature, CREATURE_TYPE2(Bird, Cleric), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// At the beginning of combat on your turn, target creature you control gets +1/+0 and gains vigilance until end of turn.
	AddStepTargetTrigger<CCombatProfessorCard>(this, NodeId::BeginningOfCombatStep, NULL, &CCombatProfessorCard::BeforePump,
		Characteristic::Positive)->SetIncludeControllerCardsOnly();
}

bool CCombatProfessorCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 1, 0, CreatureKeyword::Vigilance);
	return false;
}

//____________________________________________________________________________
//
CDuelingCoachCard::CDuelingCoachCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dueling Coach"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, put a +1/+1 counter on target creature.
	AddEnterTargetTrigger(this, &CDuelingCoachCard::BeforeCounter, false, Characteristic::Positive);

	// {4}{W}, {T}: Put a +1/+1 counter on each creature you control with a +1/+1 counter on it.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") WHITE_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on each creature you control with a +1/+1 counter on it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDuelingCoachCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CDuelingCoachCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

bool CDuelingCoachCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	CardCounterComparer<std::greater_equal<int> > hasCounter(_T("+1/+1"), 1);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (hasCounter(creatures.GetAt(i)))
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CEagerFirstYearCard::CEagerFirstYearCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Eager First-Year"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, this creature gets +1/+0 until end of turn.
	AddMagecraftTrigger(this, &CEagerFirstYearCard::BeforePump);
}

bool CEagerFirstYearCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 0);
	return true;
}

//____________________________________________________________________________
//
CEliteSpellbinderCard::CEliteSpellbinderCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Elite Spellbinder"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(1))
{
	// When this creature enters, look at target opponent's hand. You may exile a nonland card from it. For as long as that card
	// remains exiled, its owner may play it. A spell cast this way costs {2} more to cast.
	// Not implemented: the engine can't play a card from exile.
}

//____________________________________________________________________________
//
CLeoninLightscribeCard::CLeoninLightscribeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Leonin Lightscribe"), CardType::Creature, CREATURE_TYPE2(Cat, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, creatures you control get +1/+1 until end of turn.
	AddMagecraftTrigger(this, &CLeoninLightscribeCard::BeforePump);
}

bool CLeoninLightscribeCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1);
	return true;
}

//____________________________________________________________________________
//
CMavindaStudentsAdvocateCard::CMavindaStudentsAdvocateCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Mavinda, Students' Advocate"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Bird, Advisor), nID, _T("2") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// {0}: You may cast target instant or sorcery card from your graveyard this turn. If that spell doesn't target a creature you
	// control, it costs {8} more to cast this way. If that spell would be put into your graveyard, exile it instead. Activate
	// only once each turn.
	// Not implemented: the engine can't let other cards be cast from the graveyard this turn.
}

//____________________________________________________________________________
//
CPilgrimOfTheAgesCard::CPilgrimOfTheAgesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pilgrim of the Ages"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(1))
	, m_BasicPlainsFilter(_T("a basic Plains card"), _T("basic Plains cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Plains, false)))
{
	// When this creature enters, you may search your library for a basic Plains card, reveal it, put it into your hand, then
	// shuffle.
	AddEnterTrigger(this, &CPilgrimOfTheAgesCard::BeforeSearch, true);

	// {6}: Return this card from your graveyard to your hand. (as Jungle Creeper)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("6")));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPilgrimOfTheAgesCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CPilgrimOfTheAgesCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_BasicPlainsFilter);
	return true;
}

bool CPilgrimOfTheAgesCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CPillardropRescuerCard::CPillardropRescuerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Pillardrop Rescuer"), CardType::Creature, CREATURE_TYPE2(Spirit, Cleric), nID,
		_T("4") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, return target creature card with mana value 3 or less from your graveyard to your hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CPillardropRescuerCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(new CardTypeComparer(CardType::Creature, false),
		new ConvertedManaCostComparer<std::less_equal<int> >(3)));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CPillardropRescuerCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CProfessorOfSymbologyCard::CProfessorOfSymbologyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Professor of Symbology"), CardType::Creature, CREATURE_TYPE2(Kor, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
	, m_Learn(this)
{
	// When this creature enters, learn.
	AddEnterTrigger(this, &CProfessorOfSymbologyCard::BeforeLearn);
}

bool CProfessorOfSymbologyCard::BeforeLearn(CAbilityAction* pAction)
{
	m_Learn.Learn(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSelflessGlyphweaverCard::CSelflessGlyphweaverCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Deadly Vanity"), CardType::Sorcery | CardType::Black, 8,
		pGame, _T("Selfless Glyphweaver"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_KeepSelection(pGame, CSelectionSupport::SelectionCallback(this, &CSelflessGlyphweaverCard::OnKeepSelected))
{
	// Exile this creature: Creatures you control gain indestructible until end of turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddExileCost();
		cpAbility->SetAbilityText(_T("Exile this creature: Creatures you control gain indestructible until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSelflessGlyphweaverCard::BeforeIndestructible));
		AddAbility(cpAbility.GetPointer());
	}

	// Deadly Vanity {5}{B}{B}{B} (Sorcery): Choose a creature or planeswalker, then destroy all other creatures and planeswalkers.
	{
		counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery,
			_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT));
		cpSpell->SetAbilityText(_T("Casts Deadly Vanity"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSelflessGlyphweaverCard::BeforeVanity));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CSelflessGlyphweaverCard::BeforeIndestructible(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		GainCardKeyword(creatures.GetAt(i), CardKeyword::Indestructible);
	return true;
}

// Deadly Vanity: the controller chooses the creature or planeswalker that stays
bool CSelflessGlyphweaverCard::BeforeVanity(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (!pCard->GetCardType().IsCreature() && !pCard->GetCardType().IsPlaneswalker())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Keep %s"), pCard->GetCardName());
			entries.push_back(entry);
		}
	}

	if (entries.size() > 1)
		m_KeepSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CSelflessGlyphweaverCard::OnKeepSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			DestroyAllBut((CCard*)it->dwContext, pSelectionPlayer);
			break;
		}
}

void CSelflessGlyphweaverCard::DestroyAllBut(CCard* pKept, CPlayer* pController)
{
	CCountedCardContainer cards;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard != pKept && (pCard->GetCardType().IsCreature() || pCard->GetCardType().IsPlaneswalker()))
				cards.AddCard(pCard, CardPlacement::Top);
		}
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		DestroyPermanent(cards.GetAt(i), pController);
}

//____________________________________________________________________________
//
CDeadlyVanityCard::CDeadlyVanityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deadly Vanity"), CardType::Sorcery, nID)
{
	// The back face of Selfless Glyphweaver (its spell is in that card)
}

//____________________________________________________________________________
//
CShaileDeanOfRadianceCard::CShaileDeanOfRadianceCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Embrose, Dean of Shadow"),
		CardType::Creature | CardType::Legendary | CardType::Black, 4,
		pGame, _T("Shaile, Dean of Radiance"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Bird, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
	, m_nTurn(-1)
{
	// Flying, vigilance
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// (records the creatures that enter under your control this turn, in any zone of this card)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CShaileDeanOfRadianceCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Put a +1/+1 counter on each creature that entered the battlefield under your control this turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Put a +1/+1 counter on each creature that entered under your control this turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShaileDeanOfRadianceCard::BeforeCounters));
		AddAbility(cpAbility.GetPointer());
	}

	// Embrose, Dean of Shadow {2}{B}{B} (Legendary Creature - Human Warlock 4/4): the back face enters as another object
	// (SetSeparateBackFace), the next entry of the .rc
	SetSeparateBackFace();
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Creature, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts Embrose, Dean of Shadow"));
	SetBackFaceSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

bool CShaileDeanOfRadianceCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_Entered.clear();
	}
	if (pCard)
		m_Entered.push_back(pCard);
	return false;
}

bool CShaileDeanOfRadianceCard::BeforeCounters(CAbilityAction* pAction)
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
		return true;

	CPlayer* pController = pAction->GetController();
	for (size_t i = 0; i < m_Entered.size(); ++i)
	{
		CCard* pCard = m_Entered[i];
		if (pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetController() == pController && pCard->GetCardType().IsCreature())
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CEmbroseDeanOfShadowCard::CEmbroseDeanOfShadowCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Embrose, Dean of Shadow"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Warlock), nID, Power(4), Life(4), CardType::Black)
{
	// {T}: Put a +1/+1 counter on another target creature, then Embrose deals 2 damage to that creature.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
				new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))), FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEmbroseDeanOfShadowCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}

	// (keeps the +1/+1 counters of your creatures as they change, as Skyclave Shadowcat)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEmbroseDeanOfShadowCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a creature you control with a +1/+1 counter on it dies, draw a card.
	AddAnotherCreatureDiesTrigger(this, &CEmbroseDeanOfShadowCard::SetDiesContext, &CEmbroseDeanOfShadowCard::BeforeDraw);
}

bool CEmbroseDeanOfShadowCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard)
	{
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
		DealDamageToCreature(this, pCard, 2);
	}
	return false;
}

bool CEmbroseDeanOfShadowCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (pFromCard && pFromCard->GetZoneId() == ZoneId::Battlefield && (CString)name == _T("+1/+1"))
		m_Counters[pFromCard] = n_value;
	return false;
}

bool CEmbroseDeanOfShadowCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	std::map<CCard*, int>::iterator it = m_Counters.find(pCard);
	if (it == m_Counters.end())
		return false;
	int nCounters = it->second;
	m_Counters.erase(it);
	return nCounters > 0;
}

bool CEmbroseDeanOfShadowCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CStarPupilCard::CStarPupilCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Star Pupil"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		WHITE_MANA_TEXT, Power(0), Life(0))
	, m_nCounters(0)
{
	// This creature enters with a +1/+1 counter on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// (keeps its +1/+1 counters as they change, as Skyclave Shadowcat)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStarPupilCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, put its counters on target creature you control.
	// Partial: only its +1/+1 counters.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CStarPupilCard::BeforeCounters, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CStarPupilCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (pFromCard == this && GetZoneId() == ZoneId::Battlefield && (CString)name == _T("+1/+1"))
		m_nCounters = n_value;
	return false;
}

bool CStarPupilCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nCounters = m_nCounters;
	m_nCounters = 0;
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nCounters > 0)
		CCardCounterModifier(_T("+1/+1"), nCounters).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CStonebindersFamiliarCard::CStonebindersFamiliarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stonebinder's Familiar"), CardType::Creature, CREATURE_TYPE2(Spirit, Dog), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
	, m_nTurn(-1)
{
	// Whenever one or more cards are put into exile during your turn, put a +1/+1 counter on this creature. This ability
	// triggers only once each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Exile));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStonebindersFamiliarCard::SetExileContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStonebindersFamiliarCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CStonebindersFamiliarCard::SetExileContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetGame()->GetActivePlayer() != GetController() || m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CStonebindersFamiliarCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CStoneriseSpiritCard::CStoneriseSpiritCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Stonerise Spirit"), CardType::Creature, CREATURE_TYPE2(Spirit, Bird), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(2))
{
	// {4}, Exile a card from your graveyard: Target creature gains flying until end of turn.
	counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
			_T("4"),
			Power(+0), Life(+0),
			CreatureKeyword::Flying, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable));
	cpAbility->GetCost().AddExileGraveyardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CStrictProctorCard::CStrictProctorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Strict Proctor"), CardType::Creature, CREATURE_TYPE2(Spirit, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(3))
{
	// Whenever a permanent entering causes a triggered ability to trigger, counter that ability unless its controller pays {2}.
	// Not implemented: the engine has no event for a triggered ability that triggers.
}

//____________________________________________________________________________
//
CThunderousOratorCard::CThunderousOratorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thunderous Orator"), CardType::Creature, CREATURE_TYPE2(Kor, Wizard), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature attacks, it gains flying until end of turn if you control a creature with flying. The same is true
	// for first strike, double strike, deathtouch, indestructible, lifelink, menace, and trample.
	AddSelfAttackTrigger(this, &CThunderousOratorCard::BeforeKeywords);
}

bool CThunderousOratorCard::BeforeKeywords(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);

	CreatureKeyword creatureKeywords[] = { CreatureKeyword::Flying, CreatureKeyword::FirstStrike, CreatureKeyword::DoubleStrike,
		CreatureKeyword::CantBeBlockedBy1, CreatureKeyword::Trample };
	for (int k = 0; k < 5; ++k)
		for (int i = 0; i < creatures.GetSize(); ++i)
			if (creatures.GetAt(i) != this && CreatureKeywordComparer(creatureKeywords[k], false)(creatures.GetAt(i)))
			{
				PumpCreature(this, 0, 0, creatureKeywords[k]);
				break;
			}

	CardKeyword cardKeywords[] = { CardKeyword::Deathtouch, CardKeyword::Indestructible, CardKeyword::Lifelink };
	for (int k = 0; k < 3; ++k)
		for (int i = 0; i < creatures.GetSize(); ++i)
			if (creatures.GetAt(i) != this && CardKeywordComparer(cardKeywords[k], false)(creatures.GetAt(i)))
			{
				GainCardKeyword(this, cardKeywords[k]);
				break;
			}
	return true;
}

//____________________________________________________________________________
//
// Green creatures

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

//____________________________________________________________________________
//
CAccomplishedAlchemistCard::CAccomplishedAlchemistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Accomplished Alchemist"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("3") GREEN_MANA_TEXT, Power(2), Life(5))
{
	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// {T}: Add X mana of any one color, where X is the amount of life you gained this turn. (one mana ability for each color;
	// the mana is added in its resolution, as Nyx Lotus)
	typedef bool (CAccomplishedAlchemistCard::*Callback)(CAbilityAction*);
	Callback callbacks[] = { &CAccomplishedAlchemistCard::BeforeWhite, &CAccomplishedAlchemistCard::BeforeBlue,
		&CAccomplishedAlchemistCard::BeforeBlack, &CAccomplishedAlchemistCard::BeforeRed, &CAccomplishedAlchemistCard::BeforeGreen };
	LPCTSTR texts[] = { _T("Add {W} for each life you gained this turn"), _T("Add {U} for each life you gained this turn"),
		_T("Add {B} for each life you gained this turn"), _T("Add {R} for each life you gained this turn"),
		_T("Add {G} for each life you gained this turn") };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(texts[i]);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, callbacks[i]));
		AddAbility(cpAbility.GetPointer());
	}
}

void CAccomplishedAlchemistCard::AddLifeMana(CPlayer* pPlayer, LPCTSTR strMana)
{
	int nX = GET_INTEGER(pPlayer->GetLifeGainThisTurn());
	CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(strMana));
	for (int i = 0; i < nX; ++i)
		pModifier.ApplyTo(pPlayer);
}

bool CAccomplishedAlchemistCard::BeforeWhite(CAbilityAction* pAction)
{
	AddLifeMana(pAction->GetController(), WHITE_MANA_TEXT);
	return true;
}

bool CAccomplishedAlchemistCard::BeforeBlue(CAbilityAction* pAction)
{
	AddLifeMana(pAction->GetController(), BLUE_MANA_TEXT);
	return true;
}

bool CAccomplishedAlchemistCard::BeforeBlack(CAbilityAction* pAction)
{
	AddLifeMana(pAction->GetController(), BLACK_MANA_TEXT);
	return true;
}

bool CAccomplishedAlchemistCard::BeforeRed(CAbilityAction* pAction)
{
	AddLifeMana(pAction->GetController(), RED_MANA_TEXT);
	return true;
}

bool CAccomplishedAlchemistCard::BeforeGreen(CAbilityAction* pAction)
{
	AddLifeMana(pAction->GetController(), GREEN_MANA_TEXT);
	return true;
}

//____________________________________________________________________________
//
CAugmenterPugilistCard::CAugmenterPugilistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Augmenter Pugilist"), CardType::Creature, CREATURE_TYPE2(Troll, Druid), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// As long as you control eight or more lands, this creature gets +5/+5.
	AddLandsBonus(this, 8, 5, 5);

	// Echoing Equation {3}{U}{U} (Sorcery): Choose target creature you control. Each other creature you control becomes a copy of
	// it until end of turn, except those creatures aren't legendary.
	// Not implemented: a permanent can't become a copy of another one (the back face can't be cast).
}

//____________________________________________________________________________
//
CEchoingEquationCard::CEchoingEquationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Echoing Equation"), CardType::Sorcery, nID)
{
	// The back face of Augmenter Pugilist (not implemented: it can't be cast)
}

//____________________________________________________________________________
//
CBayouGroffCard::CBayouGroffCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bayou Groff"), CardType::Creature, CREATURE_TYPE2(Plant, Dog), nID,
		_T("1") GREEN_MANA_TEXT, Power(5), Life(4))
{
	// As an additional cost to cast this spell, sacrifice a creature or pay {3}. (as Daring Buccaneer)
	GetSpells().GetAt(0)->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));

	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("4") GREEN_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts paying {3} instead of sacrificing a creature"));
	cpSpell->SetMainSpell(FALSE);
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CBlexVexingPestCard::CBlexVexingPestCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Search for Blex"), CardType::Sorcery | CardType::Black, 4,
		pGame, _T("Blex, Vexing Pest"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Pest), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
{
	// Other Pests, Bats, Insects, Snakes, and Spiders you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE4(Pest, Bat, Insect, Snake) | CREATURE_TYPE(Spider), false),
				Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		AddAbility(cpAbility.GetPointer());
	}

	// When Blex dies, you gain 4 life.
	AddDiesTrigger(this, &CBlexVexingPestCard::BeforeLife);

	// Search for Blex {2}{B}{B} (Sorcery): Look at the top five cards of your library. You may put any number of them into your
	// hand and the rest into your graveyard. You lose 3 life for each card you put into your hand this way.
	{
		counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery,
			_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT));
		cpSpell->SetAbilityText(_T("Casts Search for Blex"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlexVexingPestCard::BeforeSearch));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CBlexVexingPestCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 4);
	return true;
}

bool CBlexVexingPestCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();

	// (as Ral, Izzet Viceroy)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 5, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(5),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("cards")),
		ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pController);

	int nPut = pHand->GetSize() - nBefore;
	if (nPut > 0)
		LoseLife(this, pController, 3 * nPut);
	return true;
}

//____________________________________________________________________________
//
CSearchForBlexCard::CSearchForBlexCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Search for Blex"), CardType::Sorcery, nID)
{
	// The back face of Blex, Vexing Pest (its spell is in that card)
}

//____________________________________________________________________________
//
CBookwurmCard::CBookwurmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bookwurm"), CardType::Creature, CREATURE_TYPE(Wurm), nID,
		_T("7") GREEN_MANA_TEXT, Power(7), Life(7))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, you gain 3 life and draw a card.
	AddEnterTrigger(this, &CBookwurmCard::BeforeDraw);

	// {2}{G}: Put this card from your graveyard into your library third from the top.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") GREEN_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetAbilityText(_T("Put this card from your graveyard into your library third from the top. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBookwurmCard::BeforeLibrary));
	AddAbility(cpAbility.GetPointer());
}

bool CBookwurmCard::BeforeDraw(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

// Third from the top (as Teferi, Hero of Dominaria): the two top cards go back over it
bool CBookwurmCard::BeforeLibrary(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return true;

	CZone* pLibrary = GetOwner()->GetZoneById(ZoneId::Library);
	CCountedCardContainer top;
	for (int i = pLibrary->GetSize() - 2; i < pLibrary->GetSize(); ++i)
		if (i >= 0)
			top.AddCard(pLibrary->GetAt(i), CardPlacement::Top);

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others).ApplyTo(this);
	if (GetZoneId() == ZoneId::Library && top.GetSize() > 0)
		pLibrary->ReorderCards(top, CardPlacement::Top);
	return true;
}

//____________________________________________________________________________
//
CDragonsguardEliteCard::CDragonsguardEliteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dragonsguard Elite"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, put a +1/+1 counter on this creature.
	AddMagecraftTrigger(this, &CDragonsguardEliteCard::BeforeCounter);

	// {4}{G}{G}: Double the number of +1/+1 counters on this creature.
	AddSelfAbility(this, _T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, _T("Double the number of +1/+1 counters on this creature. Activates"),
		&CDragonsguardEliteCard::BeforeDouble);
}

bool CDragonsguardEliteCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

bool CDragonsguardEliteCard::BeforeDouble(CAbilityAction* pAction)
{
	DoublePlusCounters(this);
	return true;
}

//____________________________________________________________________________
//
CGnarledProfessorCard::CGnarledProfessorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gnarled Professor"), CardType::Creature, CREATURE_TYPE2(Treefolk, Druid), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(4))
	, m_Learn(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, learn.
	AddEnterTrigger(this, &CGnarledProfessorCard::BeforeLearn);
}

bool CGnarledProfessorCard::BeforeLearn(CAbilityAction* pAction)
{
	m_Learn.Learn(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
bool CHonorTrollCard::s_bGaining = false;

CHonorTrollCard::CHonorTrollCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Honor Troll"), CardType::Creature, CREATURE_TYPE2(Troll, Druid), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// If you would gain life, you gain that much life plus 1 instead.
	// Partial: there are no replacement effects on life; whenever you gain life, you gain 1 more life (without the stack), as
	// Angel of Vitality.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHonorTrollCard::SetLifeContext));
		cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CHonorTrollCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}

	// This creature gets +2/+1 as long as you have 25 or more life.
	AddLifeBonus(this, 25, +2, +1, CreatureKeyword::Null);
}

bool CHonorTrollCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return !s_bGaining && nToLife > nFromLife;
}

bool CHonorTrollCard::BeforeGainLife(CTriggeredAbility<>::TriggeredActionType* pAction)
{
	s_bGaining = true;
	GainLife(this, pAction->GetController(), 1);
	s_bGaining = false;
	return true;
}

//____________________________________________________________________________
//
CKarokWranglerCard::CKarokWranglerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Karok Wrangler"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("4") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, put a +1/+1 counter on target creature you control.
	CTargeting* pTargeting = AddMagecraftTargetTrigger(this, &CKarokWranglerCard::BeforeCounter, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CKarokWranglerCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CKianneDeanOfSubstanceCard::CKianneDeanOfSubstanceCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Imbraham, Dean of Theory"),
		CardType::Creature | CardType::Legendary | CardType::Blue, 4,
		pGame, _T("Kianne, Dean of Substance"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elf, Druid), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// {T}: Exile the top card of your library. If it's a land card, put it into your hand. Otherwise, put a study counter on it.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Exile the top card of your library (a land into your hand, otherwise a study counter). Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKianneDeanOfSubstanceCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// {4}{G}: Create a 0/0 green and blue Fractal creature token. Put a +1/+1 counter on it for each different mana value among
	// nonland cards you own in exile with study counters on them.
	AddSelfAbility(this, _T("4") GREEN_MANA_TEXT, _T("Create a Fractal with a +1/+1 counter for each mana value with study counters. Activates"),
		&CKianneDeanOfSubstanceCard::BeforeFractal);

	// Imbraham, Dean of Theory {2}{U}{U} (Legendary Creature - Bird Wizard 3/3): the back face enters as another object
	// (SetSeparateBackFace), the next entry of the .rc
	SetSeparateBackFace();
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Creature, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts Imbraham, Dean of Theory"));
	SetBackFaceSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

bool CKianneDeanOfSubstanceCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (!pLibrary->GetSize())
		return true;

	CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
	CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Exile)
		return true;

	if (pCard->GetCardType().IsLand())
		CMoveCardModifier(ZoneId::Exile, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	else
		CCardCounterModifier(_T("study counter"), +1).ApplyTo(pCard);
	return true;
}

bool CKianneDeanOfSubstanceCard::BeforeFractal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pExile = pController->GetZoneById(ZoneId::Exile);
	CardCounterComparer<std::greater_equal<int> > hasStudy(_T("study counter"), 1);

	std::set<int> manaValues;
	for (int i = 0; i < pExile->GetSize(); ++i)
	{
		CCard* pCard = pExile->GetAt(i);
		if (pCard->GetOwner() == pController && !pCard->GetCardType().IsLand() && hasStudy(pCard))
			manaValues.insert((int)pCard->GetConvertedManaCost());
	}
	CreateTokensWithCounters(this, pController, FRACTAL_A_TOKEN_NAME, FRACTAL_A_TOKEN_ID, 1, (int)manaValues.size());
	return true;
}

//____________________________________________________________________________
//
CImbrahamDeanOfTheoryCard::CImbrahamDeanOfTheoryCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Imbraham, Dean of Theory"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Bird, Wizard), nID, Power(3), Life(3), CardType::Blue)
	, m_StudyFilter(_T("a card with a study counter"), _T("cards with study counters"),
		new CardCounterComparer<std::greater_equal<int> >(_T("study counter"), 1))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// {X}{U}{U}, {T}: Exile the top X cards of your library and put a study counter on each of them. Then you may put a card you
	// own in exile with a study counter on it into your hand.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLUE_MANA_TEXT BLUE_MANA_TEXT));
	SetX(cpAbility.GetPointer());
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Exile the top X cards of your library with study counters. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CImbrahamDeanOfTheoryCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CImbrahamDeanOfTheoryCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	for (int n = GetX(pAction); n > 0 && pLibrary->GetSize() > 0; --n)
	{
		CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
		CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
		if (pCard->GetZoneId() != ZoneId::Exile)
			break;
		CCardCounterModifier(_T("study counter"), +1).ApplyTo(pCard);
	}

	ChooseAndMove(GetGame(), pController, ZoneId::Exile, 0, 1, &m_StudyFilter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CMasterSymmetristCard::CMasterSymmetristCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Master Symmetrist"), CardType::Creature, CREATURE_TYPE2(Rhino, Druid), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever a creature you control with power equal to its toughness attacks, it gains trample until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMasterSymmetristCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMasterSymmetristCard::BeforeTrample));
	AddAbility(cpAbility.GetPointer());
}

bool CMasterSymmetristCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	if (!pCreature || GET_INTEGER(pCreature->GetPower()) != GET_INTEGER(pCreature->GetToughness()))
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CMasterSymmetristCard::BeforeTrample(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Trample);
	return true;
}

//____________________________________________________________________________
//
COvergrownArchCard::COvergrownArchCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Overgrown Arch"), CardType::Creature, CREATURE_TYPE2(Plant, Wall), nID,
		_T("1") GREEN_MANA_TEXT, Power(0), Life(4))
	, m_Learn(this)
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// {T}: You gain 1 life.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("You gain 1 life. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COvergrownArchCard::BeforeLife));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, Sacrifice this creature: Learn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("Learn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COvergrownArchCard::BeforeLearn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool COvergrownArchCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

bool COvergrownArchCard::BeforeLearn(CAbilityAction* pAction)
{
	m_Learn.Learn(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CProfessorOfZoomancyCard::CProfessorOfZoomancyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Professor of Zoomancy"), CardType::Creature, CREATURE_TYPE2(Bear, Druid), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(3))
{
	// When this creature enters, create a 1/1 black and green Pest creature token with "When this token dies, you gain 1 life."
	AddEnterTrigger(this, &CProfessorOfZoomancyCard::BeforeToken);
}

bool CProfessorOfZoomancyCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), PEST_A_TOKEN_NAME, PEST_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CRecklessAmplimancerCard::CRecklessAmplimancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reckless Amplimancer"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// {4}{G}: Double this creature's power and toughness until end of turn.
	AddSelfAbility(this, _T("4") GREEN_MANA_TEXT, _T("Double this creature's power and toughness until end of turn. Activates"),
		&CRecklessAmplimancerCard::BeforeDouble);
}

bool CRecklessAmplimancerCard::BeforeDouble(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		DoublePowerToughness(this);
	return true;
}

//____________________________________________________________________________
//
CScurridColonyCard::CScurridColonyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scurrid Colony"), CardType::Creature, CREATURE_TYPE(Squirrel), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// This creature gets +2/+2 as long as you control eight or more lands.
	AddLandsBonus(this, 8, 2, 2);
}

//____________________________________________________________________________
//
CSpinedKarokCard::CSpinedKarokCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spined Karok"), CardType::Creature, CREATURE_TYPE(Crocodile), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(4))
{
}

//____________________________________________________________________________
//
CSpringmaneCervinCard::CSpringmaneCervinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Springmane Cervin"), CardType::Creature, CREATURE_TYPE(Elk), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, you gain 2 life.
	AddEnterTrigger(this, &CSpringmaneCervinCard::BeforeLife);
}

bool CSpringmaneCervinCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
// Red creatures

CArdentDustspeakerCard::CArdentDustspeakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ardent Dustspeaker"), CardType::Creature, CREATURE_TYPE2(Minotaur, Shaman), nID,
		_T("4") RED_MANA_TEXT, Power(3), Life(4))
{
	// Whenever this creature attacks, you may put an instant or sorcery card from your graveyard on the bottom of your library.
	// If you do, exile the top two cards of your library. You may play those cards this turn.
	// Not implemented: the engine can't play cards from exile.
}

//____________________________________________________________________________
//
CBloodAgeGeneralCard::CBloodAgeGeneralCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blood Age General"), CardType::Creature, CREATURE_TYPE2(Spirit, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// {T}: Attacking Spirits get +1/+0 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Attacking Spirits get +1/+0 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodAgeGeneralCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CBloodAgeGeneralCard::BeforePump(CAbilityAction* pAction)
{
	CreatureTypeComparer spirit(CREATURE_TYPE(Spirit), false);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
			if (pCreature && pCreature->IsAttacking() && spirit(pCreature))
				PumpCreature(pCreature, 1, 0);
		}
	}
	return true;
}

//____________________________________________________________________________
//
CConspiracyTheoristCard::CConspiracyTheoristCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Conspiracy Theorist"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature attacks, you may pay {1} and discard a card. If you do, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CConspiracyTheoristCard::BeforeRummage));
	AddAbility(cpAbility.GetPointer());

	// Whenever you discard one or more nonland cards, you may exile one of them from your graveyard. If you do, you may cast it
	// this turn.
	// Not implemented: the engine can't cast a card from exile.
}

bool CConspiracyTheoristCard::BeforeRummage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	DiscardCards(GetGame(), pController, 1);
	if (pHand->GetSize() < nBefore)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CEfreetFlamepainterCard::CEfreetFlamepainterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Efreet Flamepainter"), CardType::Creature, CREATURE_TYPE2(Efreet, Shaman), nID,
		_T("3") RED_MANA_TEXT, Power(1), Life(4))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Whenever this creature deals combat damage to a player, you may cast target instant or sorcery card from your graveyard
	// without paying its mana cost. If that spell would be put into your graveyard, exile it instead.
	// Not implemented: a card can't be cast without paying its mana cost.
}

//____________________________________________________________________________
//
CFlamescrollCelebrantCard::CFlamescrollCelebrantCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Revel in Silence"), CardType::Instant | CardType::White, 2,
		pGame, _T("Flamescroll Celebrant"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
	, m_PlaneswalkerFilter(_T("a planeswalker"), _T("planeswalkers"), new CardTypeComparer(CardType::Planeswalker, false))
{
	// Whenever an opponent activates an ability that isn't a mana ability, this creature deals 1 damage to that player.
	// Not implemented: the engine has no event for activated abilities.

	// {1}{R}: This creature gets +2/+0 until end of turn.
	AddSelfAbility(this, _T("1") RED_MANA_TEXT, _T("This creature gets +2/+0 until end of turn. Activates"),
		&CFlamescrollCelebrantCard::BeforePump);

	// Revel in Silence {W}{W} (Instant): Your opponents can't cast spells or activate planeswalkers' loyalty abilities this turn.
	// Exile Revel in Silence.
	{
		counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Instant, WHITE_MANA_TEXT WHITE_MANA_TEXT));
		cpSpell->SetAbilityText(_T("Casts Revel in Silence"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFlamescrollCelebrantCard::BeforeSilence));
		cpSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CFlamescrollCelebrantCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 0);
	return true;
}

// Revel in Silence (as Veil of Summer: the player effects are removed in the cleanup step)
bool CFlamescrollCelebrantCard::BeforeSilence(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nSpells = reinterpret_cast<int>(CCardFilter::GetFilter(_T("cards")));
	int nPlaneswalkers = reinterpret_cast<int>(&m_PlaneswalkerFilter);

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;

		CPlayerEffectModifier(PlayerEffectType::CantPlaySpells, nSpells).ApplyTo(pOpponent);
		CScheduledPlayerModifier pRemoveSpells = CScheduledPlayerModifier(GetGame(),
			new CPlayerEffectModifier(PlayerEffectType::CantPlaySpells, nSpells),
			TurnNumberDelta(-1), NodeId::CleanupStep2, CScheduledPlayerModifier::Operation::RemoveFromLater);
		pRemoveSpells.ApplyTo(pOpponent);

		CPlayerEffectModifier(PlayerEffectType::CantPlayActivatedAbilities2, nPlaneswalkers).ApplyTo(pOpponent);
		CScheduledPlayerModifier pRemoveAbilities = CScheduledPlayerModifier(GetGame(),
			new CPlayerEffectModifier(PlayerEffectType::CantPlayActivatedAbilities2, nPlaneswalkers),
			TurnNumberDelta(-1), NodeId::CleanupStep2, CScheduledPlayerModifier::Operation::RemoveFromLater);
		pRemoveAbilities.ApplyTo(pOpponent);
	}
	return true;
}

//____________________________________________________________________________
//
CRevelInSilenceCard::CRevelInSilenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Revel in Silence"), CardType::Instant, nID)
{
	// The back face of Flamescroll Celebrant (its spell is in that card)
}

//____________________________________________________________________________
//
CFumingEffigyCard::CFumingEffigyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fuming Effigy"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
{
	// Whenever one or more cards leave your graveyard, this creature deals 1 damage to each opponent.
	// (the cards that leave together, in the same turn, step and stack, trigger it once)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFumingEffigyCard::SetLeaveContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFumingEffigyCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CFumingEffigyCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CStack& stack = GetGame()->GetStack();
	int nTurn = GetGame()->GetGameTurnNumber();
	int nStackSize = stack.GetStackSize();
	int nTopActionID = nStackSize ? stack.GetTopAction()->GetActionID() : -1;
	CNode* pNode = GetGame()->GetCurrentNode();
	int nNode = reinterpret_cast<int>(pNode);	// the current step (its node object)

	if (nTurn == m_nTurn && nStackSize == m_nStackSize && nTopActionID == m_nTopActionID && nNode == m_nNode)
		return false;

	m_nTurn = nTurn;
	m_nStackSize = nStackSize;
	m_nTopActionID = nTopActionID;
	m_nNode = nNode;
	return true;
}

bool CFumingEffigyCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CHallMonitorCard::CHallMonitorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hall Monitor"), CardType::Creature, CREATURE_TYPE2(Lizard, Shaman), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// {1}{R}, {T}: Target creature can't block this turn.
	counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
			_T("1") RED_MANA_TEXT,
			Power(+0), Life(+0),
			CreatureKeyword::CantBlock, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CIllustriousHistorianCard::CIllustriousHistorianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Illustrious Historian"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
	, m_ThisCardFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	// {5}, Exile this card from your graveyard: Create a tapped 3/2 red and white Spirit creature token. (as Embalm)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5")));
	cpAbility->SetGraveyardOnly();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_ThisCardFilter);
	cpAbility->SetAbilityText(_T("Create a tapped 3/2 red and white Spirit creature token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIllustriousHistorianCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CIllustriousHistorianCard::BeforeToken(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), SPIRIT_U_TOKEN_NAME, SPIRIT_U_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens)
		.ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CPillardropWardenCard::CPillardropWardenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pillardrop Warden"), CardType::Creature, CREATURE_TYPE2(Spirit, Dwarf), nID,
		_T("3") RED_MANA_TEXT, Power(1), Life(5))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {2}, {T}, Sacrifice this creature: Return target instant or sorcery card from your graveyard to your hand. Activate only as
	// a sorcery.
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this,
			_T("2"),
			new CardTypeComparer(CardType::Instant | CardType::Sorcery, false),
			ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CPlarggDeanOfChaosCard::CPlarggDeanOfChaosCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Augusta, Dean of Order"),
		CardType::Creature | CardType::Legendary | CardType::White, 3,
		pGame, _T("Plargg, Dean of Chaos"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Orc, Shaman), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// {T}, Discard a card: Draw a card.
	{
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T(""), 1));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
		AddAbility(cpAbility.GetPointer());
	}

	// {4}{R}, {T}: Reveal cards from the top of your library until you reveal a nonlegendary, nonland card with mana value 3 or
	// less. You may cast that card without paying its mana cost. Put all revealed cards not cast this way on the bottom of your
	// library in a random order.
	// Not implemented: a card can't be cast without paying its mana cost.

	// Augusta, Dean of Order {2}{W} (Legendary Creature - Human Cleric 1/3): the back face enters as another object
	// (SetSeparateBackFace), the next entry of the .rc
	SetSeparateBackFace();
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Creature, _T("2") WHITE_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts Augusta, Dean of Order"));
	SetBackFaceSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CAugustaDeanOfOrderCard::CAugustaDeanOfOrderCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Augusta, Dean of Order"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Cleric), nID, Power(1), Life(3), CardType::White)
	, m_TapSelection(pGame, CSelectionSupport::SelectionCallback(this, &CAugustaDeanOfOrderCard::OnTapSelected))
{
	// Other tapped creatures you control get +1/+0.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new TappedComparer),
				Power(+1), Life(+0)));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		AddAbility(cpAbility.GetPointer());
	}

	// Other untapped creatures you control get +0/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new TappedComparer)),
				Power(+0), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you attack, untap each creature you control, then tap any number of creatures you control. (once the attackers are
	// declared, as Sparring Regimen)
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CAugustaDeanOfOrderCard::SetAttackContext,
		&CAugustaDeanOfOrderCard::BeforeUntap);
}

// You attacked with at least one creature
bool CAugustaDeanOfOrderCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->IsAttacking())
			return true;
	}
	return false;
}

bool CAugustaDeanOfOrderCard::BeforeUntap(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		CCardOrientationModifier(FALSE).ApplyTo(pCard);

		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Tap %s"), pCard->GetCardName());
		entries.push_back(entry);
	}

	if (!entries.empty())
		m_TapSelection.AddSelectionRequest(entries, 0, (int)entries.size(), NULL, pController);
	return true;
}

void CAugustaDeanOfOrderCard::OnTapSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() == ZoneId::Battlefield)
				CCardOrientationModifier(TRUE).ApplyTo(pCard);
		}
}

//____________________________________________________________________________
//
CRetrieverPhoenixCard::CRetrieverPhoenixCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Retriever Phoenix"), CardType::Creature, CREATURE_TYPE(Phoenix), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(2))
	, m_Learn(this)
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature enters, if you cast it, learn.
	AddEnterIfTrigger(this, &CRetrieverPhoenixCard::SetCastContext, &CRetrieverPhoenixCard::BeforeLearn);

	// As long as this card is in your graveyard, if you would learn, you may instead return this card to the battlefield.
	// Not implemented: there are no replacement effects on learn.
}

bool CRetrieverPhoenixCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CRetrieverPhoenixCard::BeforeLearn(CAbilityAction* pAction)
{
	m_Learn.Learn(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CStormKilnArtistCard::CStormKilnArtistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Storm-Kiln Artist"), CardType::Creature, CREATURE_TYPE2(Dwarf, Shaman), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(2))
{
	// This creature gets +1/+0 for each artifact you control. (as Nim Grotesque)
	{
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield,
				new CardTypeComparer(CardType::Artifact, false)));
		cpAbility->SetChangePowerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Magecraft - Whenever you cast or copy an instant or sorcery spell, create a Treasure token.
	AddMagecraftTrigger(this, &CStormKilnArtistCard::BeforeTreasure);
}

bool CStormKilnArtistCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTomeShredderCard::CTomeShredderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tome Shredder"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// {T}, Exile an instant or sorcery card from your graveyard: Put a +1/+1 counter on this creature.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on this creature. Activates"));
	cpAbility->GetResolutionModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CTwinscrollShamanCard::CTwinscrollShamanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Twinscroll Shaman"), CardType::Creature, CREATURE_TYPE2(Dwarf, Shaman), nID,
		_T("2") RED_MANA_TEXT, Power(1), Life(2))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);
}

//____________________________________________________________________________
//
// Black creatures

CArrogantPoetCard::CArrogantPoetCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Arrogant Poet"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// Whenever this creature attacks, you may pay 2 life. If you do, it gains flying until end of turn. (the life is paid in the
	// resolution of the optional trigger, as Blood Operative)
	AddSelfAttackTrigger(this, &CArrogantPoetCard::BeforeFlying, true);
}

bool CArrogantPoetCard::BeforeFlying(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (pController->GetLife() < Life(2) || GetZoneId() != ZoneId::Battlefield)
		return true;

	LoseLife(this, pController, 2);
	PumpCreature(this, 0, 0, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CBrackishTrudgeCard::CBrackishTrudgeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brackish Trudge"), CardType::Creature, CREATURE_TYPE2(Fungus, Beast), nID,
		_T("2") BLACK_MANA_TEXT, Power(4), Life(2))
{
	// This creature enters tapped.
	SetIntoPlayTapped();

	// {1}{B}: Return this card from your graveyard to your hand. Activate only if you gained life this turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrackishTrudgeCard::BeforeReturn));
	AddPlayableIf(this, cpAbility.GetPointer(), &CBrackishTrudgeCard::GainedLife);
	AddAbility(cpAbility.GetPointer());
}

BOOL CBrackishTrudgeCard::GainedLife(BOOL bIncludeTricks)
{
	return GetController()->GetLifeGainThisTurn() > Life(0);
}

bool CBrackishTrudgeCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CCallousBloodmageCard::CCallousBloodmageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Callous Bloodmage"), CardType::Creature, CREATURE_TYPE2(Vampire, Warlock), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_ModeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CCallousBloodmageCard::OnModeSelected))
{
	// When this creature enters, choose one -
	// * Create a 1/1 black and green Pest creature token with "When this token dies, you gain 1 life."
	// * You draw a card and you lose 1 life.
	// * Exile target player's graveyard.
	// Partial: the mode is chosen on resolution, and the player of the last mode isn't a target.
	AddEnterTrigger(this, &CCallousBloodmageCard::BeforeChoose);
}

bool CCallousBloodmageCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Create a 1/1 Pest creature token");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Draw a card and lose 1 life");
		entries.push_back(entry);
	}
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pPlayer;
		entry.strText.Format(_T("Exile %s's graveyard"), pPlayer->GetPlayerName());
		entries.push_back(entry);
	}
	m_ModeSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CCallousBloodmageCard::OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 1)
				CreateTokens(GetGame(), pSelectionPlayer, PEST_A_TOKEN_NAME, PEST_A_TOKEN_ID, 1);
			else if (it->dwContext == 2)
			{
				DrawCards(GetGame(), pSelectionPlayer, 1);
				LoseLife(this, pSelectionPlayer, 1);
			}
			else
			{
				CPlayer* pPlayer = (CPlayer*)it->dwContext;
				CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
				CCountedCardContainer cards;
				for (int i = 0; i < pGraveyard->GetSize(); ++i)
					cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
				for (int i = 0; i < cards.GetSize(); ++i)
					CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(cards.GetAt(i));
			}
			break;
		}
}

//____________________________________________________________________________
//
CEyetwitchCard::CEyetwitchCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Eyetwitch"), CardType::Creature, CREATURE_TYPE2(Eye, Bat), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
	, m_Learn(this)
{
	// When this creature dies, learn.
	AddDiesTrigger(this, &CEyetwitchCard::BeforeLearn);
}

bool CEyetwitchCard::BeforeLearn(CAbilityAction* pAction)
{
	m_Learn.Learn(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLeechFanaticCard::CLeechFanaticCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Leech Fanatic"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_DuringYourTurn(this)
{
	// During your turn, this creature has lifelink. (as Nahiri, Storm of Stone)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+0), Life(+0)));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
	AddAbility(cpAbility.GetPointer());
	m_DuringYourTurn.Add(cpAbility.GetPointer());
	m_DuringYourTurn.AddTurnTriggers();
}

//____________________________________________________________________________
//
CMageHunterCard::CMageHunterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mage Hunter"), CardType::Creature, CREATURE_TYPE(Horror), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(4))
{
	// Whenever an opponent casts or copies an instant or sorcery spell, they lose 1 life.
	// Partial: the copies don't trigger it.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMageHunterCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMageHunterCard::BeforeLoseLife));
	AddAbility(cpAbility.GetPointer());
}

bool CMageHunterCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (!pCard)
		return false;
	triggerContext.nValue1 = (DWORD)pCard->GetController();
	return true;
}

bool CMageHunterCard::BeforeLoseLife(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (pPlayer)
		LoseLife(this, pPlayer, 1);
	return true;
}

//____________________________________________________________________________
//
CNoviceDissectorCard::CNoviceDissectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Novice Dissector"), CardType::Creature, CREATURE_TYPE2(Troll, Warlock), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {1}, Sacrifice another creature: Put a +1/+1 counter on target creature. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), new AnyCreatureComparer, FALSE));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
COriqLoremageCard::COriqLoremageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Oriq Loremage"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// {T}: Search your library for a card, put it into your graveyard, then shuffle. If it's an instant or sorcery card, put a
	// +1/+1 counter on this creature.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Search your library for a card and put it into your graveyard. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COriqLoremageCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool COriqLoremageCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nBefore = pGraveyard->GetSize();
	SearchToGraveyard(GetGame(), pController, 1, CCardFilter::GetFilter(_T("cards")));

	if (pGraveyard->GetSize() > nBefore)
	{
		CCard* pCard = pGraveyard->GetAt(pGraveyard->GetSize() - 1);
		if (CardTypeComparer(CardType::Instant | CardType::Sorcery, false)(pCard) && GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	}
	return true;
}

//____________________________________________________________________________
//
CPromisingDuskmageCard::CPromisingDuskmageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Promising Duskmage"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_nCounters(0)
{
	// (keeps its +1/+1 counters as they change, as Skyclave Shadowcat)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPromisingDuskmageCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, if it had a +1/+1 counter on it, draw a card.
	AddDiesTrigger(this, &CPromisingDuskmageCard::BeforeDraw);
}

bool CPromisingDuskmageCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (pFromCard == this && GetZoneId() == ZoneId::Battlefield && (CString)name == _T("+1/+1"))
		m_nCounters = n_value;
	return false;
}

bool CPromisingDuskmageCard::BeforeDraw(CAbilityAction* pAction)
{
	int nCounters = m_nCounters;
	m_nCounters = 0;
	if (nCounters > 0)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSedgemoorWitchCard::CSedgemoorWitchCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sedgemoor Witch"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_Ward(this)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Ward-Pay 3 life.
	m_Ward.SetLifeCost(3);

	// Magecraft - Whenever you cast or copy an instant or sorcery spell, create a 1/1 black and green Pest creature token with
	// "When this token dies, you gain 1 life."
	AddMagecraftTrigger(this, &CSedgemoorWitchCard::BeforeToken);
}

bool CSedgemoorWitchCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), PEST_A_TOKEN_NAME, PEST_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CSpecterOfTheFensCard::CSpecterOfTheFensCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Specter of the Fens"), CardType::Creature, CREATURE_TYPE(Specter), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// {5}{B}: Target opponent loses 2 life and you gain 2 life.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("5") BLACK_MANA_TEXT, FALSE_CARD_COMPARER, TRUE));
	cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpecterOfTheFensCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CSpecterOfTheFensCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
	{
		LoseLife(this, pPlayer, 2);
		GainLife(this, pAction->GetController(), 2);
	}
	return false;
}

//____________________________________________________________________________
//
CTenuredInkcasterCard::CTenuredInkcasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tenured Inkcaster"), CardType::Creature, CREATURE_TYPE2(Vampire, Warlock), nID,
		_T("4") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, put a +1/+1 counter on target creature.
	AddEnterTargetTrigger(this, &CTenuredInkcasterCard::BeforeCounter, false, Characteristic::Positive);

	// Whenever a creature you control with a +1/+1 counter on it attacks, each opponent loses 1 life and you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTenuredInkcasterCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTenuredInkcasterCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CTenuredInkcasterCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

bool CTenuredInkcasterCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	return pCreature && CardCounterComparer<std::greater_equal<int> >(_T("+1/+1"), 1)(pCreature);
}

bool CTenuredInkcasterCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

//____________________________________________________________________________
//
CUnwillingIngredientCard::CUnwillingIngredientCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unwilling Ingredient"), CardType::Creature, CREATURE_TYPE(Frog), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
	, m_ThisCardFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// {2}{B}, Exile this card from your graveyard: You draw a card and you lose 1 life. (as Embalm)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
	cpAbility->SetGraveyardOnly();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_ThisCardFilter);
	cpAbility->SetAbilityText(_T("You draw a card and you lose 1 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUnwillingIngredientCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CUnwillingIngredientCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CValentinDeanOfTheVeinCard::CValentinDeanOfTheVeinCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Lisette, Dean of the Root"),
		CardType::Creature | CardType::Legendary | CardType::Green, 4,
		pGame, _T("Valentin, Dean of the Vein"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Warlock), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Menace, lifelink
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// If a nontoken creature an opponent controls would die, exile it instead. When you do, you may pay {2}. If you do, create a
	// 1/1 black and green Pest creature token with "When this token dies, you gain 1 life."
	// Partial: it isn't a replacement effect; when it dies, it's exiled from the graveyard (and you may pay {2} for the Pest).
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromOpponentsOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CValentinDeanOfTheVeinCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CValentinDeanOfTheVeinCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetResolutionCost(_T("2"));
		cpAbility->GetTrigger().SetFromOpponentsOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CValentinDeanOfTheVeinCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CValentinDeanOfTheVeinCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}

	// Lisette, Dean of the Root {2}{G}{G} (Legendary Creature - Human Druid 4/4): the back face enters as another object
	// (SetSeparateBackFace), the next entry of the .rc
	SetSeparateBackFace();
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Creature, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts Lisette, Dean of the Root"));
	SetBackFaceSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

bool CValentinDeanOfTheVeinCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || !pCard->GetCardType().IsCreature() || pCard->GetCardType().IsToken() || pCard == this)
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CValentinDeanOfTheVeinCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return true;
}

bool CValentinDeanOfTheVeinCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), PEST_A_TOKEN_NAME, PEST_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CLisetteDeanOfTheRootCard::CLisetteDeanOfTheRootCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Lisette, Dean of the Root"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Human, Druid), nID, Power(4), Life(4), CardType::Green)
{
	// Whenever you gain life, you may pay {1}. If you do, put a +1/+1 counter on each creature you control and those creatures
	// gain trample until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLisetteDeanOfTheRootCard::SetLifeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLisetteDeanOfTheRootCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CLisetteDeanOfTheRootCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife;
}

bool CLisetteDeanOfTheRootCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures.GetAt(i));
		PumpCreature(creatures.GetAt(i), 0, 0, CreatureKeyword::Trample);
	}
	return true;
}

//____________________________________________________________________________
//
// Blue creatures

CArchmageEmeritusCard::CArchmageEmeritusCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Archmage Emeritus"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, draw a card.
	AddMagecraftTrigger(this, &CArchmageEmeritusCard::BeforeDraw);
}

bool CArchmageEmeritusCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBurrogBefuddlerCard::CBurrogBefuddlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Burrog Befuddler"), CardType::Creature, CREATURE_TYPE2(Frog, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, target creature an opponent controls gets -1/-0 until end of turn.
	AddEnterTargetTrigger(this, &CBurrogBefuddlerCard::BeforeShrink, false, Characteristic::Negative)->SetIncludeNonControllerCardsOnly();
}

bool CBurrogBefuddlerCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -1, 0);
	return false;
}

//____________________________________________________________________________
//
CDreamStrixCard::CDreamStrixCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Dream Strix"), CardType::Creature, CREATURE_TYPE2(Bird, Illusion), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
	, m_Learn(this)
{
	// When this creature becomes the target of a spell, sacrifice it. (as Departed Deckhand: the top of the stack is a spell
	// that targets it)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
							   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, TRUE));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDreamStrixCard::SetTargetedContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDreamStrixCard::BeforeSacrifice));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, learn.
	AddDiesTrigger(this, &CDreamStrixCard::BeforeLearn);
}

bool CDreamStrixCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pByPlayer) const
{
	if (GetZoneId() != ZoneId::Battlefield)
		return false;

	CStack& stack = GetGame()->GetStack();
	if (!stack.GetStackSize())
		return false;
	const CStackAbilityAction* pTopAction = stack.GetTopAction();
	return pTopAction && pTopAction->IsSpell() && CWardSupport::TargetsCard(pTopAction, this);
}

bool CDreamStrixCard::BeforeSacrifice(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pAction->GetController()).ApplyTo(this);
	return true;
}

bool CDreamStrixCard::BeforeLearn(CAbilityAction* pAction)
{
	m_Learn.Learn(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFrostTricksterCard::CFrostTricksterCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Frost Trickster"), CardType::Creature, CREATURE_TYPE2(Bird, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, tap target creature an opponent controls. That creature doesn't untap during its controller's
	// next untap step.
	AddEnterTargetTrigger(this, &CFrostTricksterCard::BeforeTap, false, Characteristic::Negative)->SetIncludeNonControllerCardsOnly();
}

bool CFrostTricksterCard::BeforeTap(CAbilityAction* pAction)
{
	TapAndSkipUntap(pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CJadziOracleOfArcaviosCard::CJadziOracleOfArcaviosCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Journey to the Oracle"), CardType::Sorcery | CardType::Green, 4,
		pGame, _T("Jadzi, Oracle of Arcavios"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("6") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(5))
{
	// Discard a card: Return Jadzi to its owner's hand.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
		cpAbility->SetAbilityText(_T("Return Jadzi to its owner's hand. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJadziOracleOfArcaviosCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}

	// Magecraft - Whenever you cast or copy an instant or sorcery spell, reveal the top card of your library. If it's a nonland
	// card, you may cast it by paying {1} rather than paying its mana cost. If it's a land card, put it onto the battlefield.
	// Partial: a nonland card can't be cast this way (only the land is put onto the battlefield).
	AddMagecraftTrigger(this, &CJadziOracleOfArcaviosCard::BeforeReveal);

	// Journey to the Oracle {2}{G}{G} (Sorcery): You may put any number of land cards from your hand onto the battlefield. Then
	// if you control eight or more lands, you may discard a card. If you do, return Journey to the Oracle to its owner's hand.
	// Partial: Journey to the Oracle doesn't return to its owner's hand.
	{
		counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery,
			_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT));
		cpSpell->SetAbilityText(_T("Casts Journey to the Oracle"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJadziOracleOfArcaviosCard::BeforeJourney));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CJadziOracleOfArcaviosCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(this);
	return true;
}

bool CJadziOracleOfArcaviosCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (!pLibrary->GetSize())
		return true;

	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if (pTop->GetCardType().IsLand())
		CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pTop);
	return true;
}

bool CJadziOracleOfArcaviosCard::BeforeJourney(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nLands = pController->GetZoneById(ZoneId::Hand)->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, nLands, CCardFilter::GetFilter(_T("lands")), ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CJourneyToTheOracleCard::CJourneyToTheOracleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Journey to the Oracle"), CardType::Sorcery, nID)
{
	// The back face of Jadzi, Oracle of Arcavios (its spell is in that card)
}

//____________________________________________________________________________
//
CKelpieGuideCard::CKelpieGuideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kelpie Guide"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// {T}: Untap another target permanent you control.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
				new NegateCardComparer(new SpecificCardComparer(this)), FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(FALSE));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Tap target permanent. Activate only if you control eight or more lands.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new TrueCardComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(TRUE));
		AddPlayableIf(this, cpAbility.GetPointer(), &CKelpieGuideCard::ControlsEightLands);
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CKelpieGuideCard::ControlsEightLands(BOOL bIncludeTricks)
{
	return CCardFilter::GetFilter(_T("lands"))->CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) >= 8;
}

//____________________________________________________________________________
//
CSoothsayerAdeptCard::CSoothsayerAdeptCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Soothsayer Adept"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// {1}{U}, {T}: Draw a card, then discard a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLUE_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Draw a card, then discard a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSoothsayerAdeptCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CSoothsayerAdeptCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSymmetrySageCard::CSymmetrySageCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Symmetry Sage"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		BLUE_MANA_TEXT, Power(0), Life(2))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, target creature you control has base power 2 until end of
	// turn.
	CTargeting* pTargeting = AddMagecraftTargetTrigger(this, &CSymmetrySageCard::BeforeBasePower, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CSymmetrySageCard::BeforeBasePower(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;

	// Base power 2 (as SetBasePowerToughness, only the power)
	CPowerModifier powerModifier;
	powerModifier.SetPowerDelta(Power(2));
	powerModifier.SetToBase(TRUE);
	powerModifier.SetReplacement(TRUE);
	powerModifier.SetOneTurnOnly(TRUE);
	powerModifier.ApplyTo(pCreature);
	return false;
}

//____________________________________________________________________________
//
CTorrentSculptorCard::CTorrentSculptorCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Flamethrower Sonata"), CardType::Sorcery | CardType::Red, 2,
		pGame, _T("Torrent Sculptor"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// When this creature enters, exile an instant or sorcery card from your graveyard. Put a number of +1/+1 counters on this
	// creature equal to half that card's mana value, rounded up.
	AddEnterIfTrigger(this, &CTorrentSculptorCard::SetEnterContext, &CTorrentSculptorCard::BeforeExile);

	// Flamethrower Sonata {1}{R} (Sorcery): Discard a card, then draw a card. When you discard an instant or sorcery card this
	// way, Flamethrower Sonata deals damage equal to that card's mana value to target creature or planeswalker you don't control.
	// Partial: the target is chosen as the spell is cast (up to one).
	{
		counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
		cpSpell->GetTargeting()->SetSubjectCount(0, 1);
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Casts Flamethrower Sonata"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTorrentSculptorCard::BeforeSonata));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CTorrentSculptorCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !IsBackFaceUp();
}

bool CTorrentSculptorCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pExile = pController->GetZoneById(ZoneId::Exile);
	int nBefore = pExile->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, CCardFilter::GetFilter(_T("instant cards or sorcery cards")),
		ZoneId::Exile, MoveType::Others);
	if (pExile->GetSize() <= nBefore || GetZoneId() != ZoneId::Battlefield)
		return true;

	int nManaValue = (int)pExile->GetAt(pExile->GetSize() - 1)->GetConvertedManaCost();
	int nCounters = (nManaValue + 1) / 2;
	if (nCounters > 0)
		CCardCounterModifier(_T("+1/+1"), nCounters).ApplyTo(this);
	return true;
}

bool CTorrentSculptorCard::BeforeSonata(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nBefore = pGraveyard->GetSize();
	DiscardCards(GetGame(), pController, 1);

	CCard* pDiscarded = (pGraveyard->GetSize() > nBefore) ? pGraveyard->GetAt(pGraveyard->GetSize() - 1) : NULL;
	DrawCards(GetGame(), pController, 1);

	if (pDiscarded && CardTypeComparer(CardType::Instant | CardType::Sorcery, false)(pDiscarded))
	{
		CCard* pTarget = GetFirstCardTarget(pAction);
		if (pTarget)
			DealDamageToCreatureOrPlaneswalker(this, pTarget, (int)pDiscarded->GetConvertedManaCost());
	}
	return false;
}

//____________________________________________________________________________
//
CFlamethrowerSonataCard::CFlamethrowerSonataCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Flamethrower Sonata"), CardType::Sorcery, nID)
{
	// The back face of Torrent Sculptor (its spell is in that card)
}

//____________________________________________________________________________
//
CUvildaDeanOfPerfectionCard::CUvildaDeanOfPerfectionCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Nassari, Dean of Expression"),
		CardType::Creature | CardType::Legendary | CardType::Red, 5,
		pGame, _T("Uvilda, Dean of Perfection"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Djinn, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// {T}: You may exile an instant or sorcery card from your hand and put three refine counters on it. It gains "At the
	// beginning of your upkeep, if this card is exiled, remove a refine counter from it" and "When the last refine counter is
	// removed from this card, if it's exiled, you may cast it. It costs {4} less to cast this way."
	// Not implemented: the engine can't cast cards from exile.

	// Nassari, Dean of Expression {3}{R}{R} (Legendary Creature - Efreet Shaman 4/4): the back face enters as another object
	// (SetSeparateBackFace), the next entry of the .rc
	SetSeparateBackFace();
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Creature, _T("3") RED_MANA_TEXT RED_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts Nassari, Dean of Expression"));
	SetBackFaceSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CNassariDeanOfExpressionCard::CNassariDeanOfExpressionCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Nassari, Dean of Expression"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Efreet, Shaman), nID, Power(4), Life(4), CardType::Red)
{
	// At the beginning of your upkeep, exile the top card of each opponent's library. Until end of turn, you may cast spells from
	// among those exiled cards, and you may spend mana as though it were mana of any color to cast those spells.
	// Whenever you cast a spell from exile, put a +1/+1 counter on Nassari.
	// Not implemented: the engine can't cast cards from exile.
}

//____________________________________________________________________________
//
CVortexRunnerCard::CVortexRunnerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vortex Runner"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// As long as you control eight or more lands, this creature gets +1/+0 and can't be blocked.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+1), Life(+0), CreatureKeyword::Unblockable));
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(8);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CWaterfallAerialistCard::CWaterfallAerialistCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Waterfall Aerialist"), CardType::Creature, CREATURE_TYPE2(Djinn, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(1))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));
}

//____________________________________________________________________________
//
CWormholeSerpentCard::CWormholeSerpentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wormhole Serpent"), CardType::Creature, CREATURE_TYPE(Serpent), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(5))
{
	// {3}{U}: Target creature can't be blocked this turn.
	counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
			_T("3") BLUE_MANA_TEXT,
			Power(+0), Life(+0),
			CreatureKeyword::Unblockable, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
// Multicolored and colorless creatures

#define AVATAR_B_TOKEN_NAME			_T("Avatar (B)")
#define AVATAR_B_TOKEN_ID			55201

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

//____________________________________________________________________________
//
CBeledrosWitherbloomCard::CBeledrosWitherbloomCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Beledros Witherbloom"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elder, Dragon), nID,
		_T("5") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// At the beginning of each upkeep, create a 1/1 black and green Pest creature token with "When this token dies, you gain 1
	// life."
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBeledrosWitherbloomCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}

	// Pay 10 life: Untap all lands you control. Activate only once each turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddPayLifeDeltaCost(Life(-10));
		cpAbility->SetMaxTurnUsageCount(1);
		cpAbility->SetAbilityText(_T("Untap all lands you control. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBeledrosWitherbloomCard::BeforeUntap));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBeledrosWitherbloomCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), PEST_A_TOKEN_NAME, PEST_A_TOKEN_ID, 1);
	return true;
}

bool CBeledrosWitherbloomCard::BeforeUntap(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer lands;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsLand())
			lands.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < lands.GetSize(); ++i)
		CCardOrientationModifier(FALSE).ApplyTo(lands.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CBiblioplexAssistantCard::CBiblioplexAssistantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Biblioplex Assistant"), CardType::_ArtifactCreature, CREATURE_TYPE(Gargoyle), nID,
		_T("4"), Power(2), Life(1))
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, put up to one target instant or sorcery card from your graveyard on top of your library.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBiblioplexAssistantCard::BeforeTop, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CBiblioplexAssistantCard::BeforeTop(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CBiomathematicianCard::CBiomathematicianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Biomathematician"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, create a 0/0 green and blue Fractal creature token. Put a +1/+1 counter on each Fractal you
	// control.
	AddEnterTrigger(this, &CBiomathematicianCard::BeforeFractal);
}

bool CBiomathematicianCard::BeforeFractal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreateTokens(GetGame(), pController, FRACTAL_A_TOKEN_NAME, FRACTAL_A_TOKEN_ID, 1);

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	CreatureTypeComparer fractal(CREATURE_TYPE(Fractal), false);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (fractal(creatures.GetAt(i)))
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CBladeHistorianCard::CBladeHistorianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blade Historian"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT, Power(2), Life(3))
{
	// {R/W}{R/W}{R/W}{R/W}
	AddHybridPermanentSpells(this, _T(""), 4, RED_MANA_TEXT, WHITE_MANA_TEXT);

	// Attacking creatures you control have double strike.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AttackingCreatureComparer,
			Power(+0), Life(+0), CreatureKeyword::DoubleStrike));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBloodResearcherCard::CBloodResearcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blood Researcher"), CardType::Creature, CREATURE_TYPE2(Vampire, Druid), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever you gain life, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBloodResearcherCard::SetLifeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodResearcherCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CBloodResearcherCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife;
}

bool CBloodResearcherCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CCampusGuideCard::CCampusGuideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Campus Guide"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("2"), Power(2), Life(1))
{
	// When this creature enters, you may search your library for a basic land card, reveal it, then shuffle and put that card
	// on top.
	AddEnterTrigger(this, &CCampusGuideCard::BeforeSearch, true);
}

bool CCampusGuideCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToTop(GetGame(), pAction->GetController(), CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

//____________________________________________________________________________
//
CCodieVociferousCodexCard::CCodieVociferousCodexCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Codie, Vociferous Codex"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE2(Book, Construct), nID, _T("3"), Power(1), Life(4))
	, m_PermanentCardFilter(_T("a permanent card"), _T("permanent cards"), NewPermanentCardComparer())
{
	// You can't cast permanent spells. (as Gaddock Teeg)
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::CantPlaySpells, (int)&m_PermanentCardFilter));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// {4}, {T}: Add {W}{U}{B}{R}{G}. When you next cast a spell this turn, exile cards from the top of your library until you
	// exile an instant or sorcery card with lesser mana value. Until end of turn, you may cast that card without paying its mana
	// cost. Put each other card exiled this way on the bottom of your library in a random order.
	// Partial: only the mana (a card can't be cast without paying its mana cost).
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T("4"), AbilityType::Activated,
				WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CCogworkArchivistCard::CCogworkArchivistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cogwork Archivist"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("6"), Power(4), Life(5))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {2}, {T}: Put target card from a graveyard on the bottom of its owner's library.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new TrueCardComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCogworkArchivistCard::BeforeBottom));
	AddAbility(cpAbility.GetPointer());
}

bool CCogworkArchivistCard::BeforeBottom(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
		{
			CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others);
			pModifier.SetToTop(FALSE);
			pModifier.ApplyTo(cards.GetAt(i));
		}
	return false;
}

//____________________________________________________________________________
//
CDaemogothTitanCard::CDaemogothTitanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Daemogoth Titan"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(11), Life(10))
{
	// {B/G}{B/G}{B/G}{B/G}
	AddHybridPermanentSpells(this, _T(""), 4, BLACK_MANA_TEXT, GREEN_MANA_TEXT);

	// Whenever this creature attacks or blocks, sacrifice a creature.
	AddSelfAttackTrigger(this, &CDaemogothTitanCard::BeforeSacrifice);
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::BlockEventCallback,
							   &CWhenSelfAttackedBlocked::SetBlockingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDaemogothTitanCard::BeforeSacrifice));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDaemogothTitanCard::BeforeSacrifice(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")),
		ZoneId::Graveyard, MoveType::Sacrifice);
	return true;
}

//____________________________________________________________________________
//
CDaemogothWoeEaterCard::CDaemogothWoeEaterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Daemogoth Woe-Eater"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(6))
{
	// {1}{B}{B/G}{G}
	AddAltCostSpell(this, _T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT);

	// At the beginning of your upkeep, sacrifice a creature.
	AddStepTrigger<CDaemogothWoeEaterCard>(this, NodeId::UpkeepStep, false, NULL, &CDaemogothWoeEaterCard::BeforeSacrifice);

	// When you sacrifice this creature, each opponent discards a card, you draw a card, and you gain 2 life.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDaemogothWoeEaterCard::SetSacrificedContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDaemogothWoeEaterCard::BeforeEffects));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDaemogothWoeEaterCard::BeforeSacrifice(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")),
		ZoneId::Graveyard, MoveType::Sacrifice);
	return true;
}

bool CDaemogothWoeEaterCard::SetSacrificedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Sacrifice;
}

bool CDaemogothWoeEaterCard::BeforeEffects(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	DrawCards(GetGame(), pController, 1);
	GainLife(this, pController, 2);
	return true;
}

//____________________________________________________________________________
//
CDinaSoulSteeperCard::CDinaSoulSteeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dina, Soul Steeper"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dryad, Druid), nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(1), Life(3))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Whenever you gain life, each opponent loses 1 life.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDinaSoulSteeperCard::SetLifeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDinaSoulSteeperCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}, Sacrifice another creature: Dina gets +X/+0 until end of turn, where X is the sacrificed creature's power.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
		cpAbility->SetAbilityText(_T("Dina gets +X/+0 until end of turn, where X is the sacrificed creature's power. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDinaSoulSteeperCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDinaSoulSteeperCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife;
}

bool CDinaSoulSteeperCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, FALSE);
	return true;
}

bool CDinaSoulSteeperCard::BeforePump(CAbilityAction* pAction)
{
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	if (!pSacrificed || pSacrificed->GetSize() == 0 || GetZoneId() != ZoneId::Battlefield)
		return true;

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pSacrificed->GetAt(0));
	int nX = pCreature ? GET_INTEGER(pCreature->GetLastKnownPower()) : 0;
	if (nX > 0)
		PumpCreature(this, nX, 0);
	return true;
}

//____________________________________________________________________________
//
CElementalExpressionistCard::CElementalExpressionistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elemental Expressionist"), CardType::Creature, CREATURE_TYPE2(Orc, Wizard), nID,
		BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
	, m_nTurn(-1)
{
	// {U/R}{U/R}{U/R}{U/R}
	AddHybridPermanentSpells(this, _T(""), 4, BLUE_MANA_TEXT, RED_MANA_TEXT);

	// Magecraft - Whenever you cast or copy an instant or sorcery spell, choose target creature you control. Until end of turn, it
	// gains "If this creature would leave the battlefield, exile it instead of putting it anywhere else" and "When this creature
	// is put into exile, create a 4/4 blue and red Elemental creature token."
	// Partial: it isn't a replacement effect; when the creature leaves the battlefield this turn (while this creature is on the
	// battlefield), it's exiled from the zone it went to and the Elemental is created.
	CTargeting* pTargeting = AddMagecraftTargetTrigger(this, &CElementalExpressionistCard::BeforeMark, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::_AllZones));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CElementalExpressionistCard::SetLeaveContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElementalExpressionistCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CElementalExpressionistCard::BeforeMark(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	if (m_nTurn != GetGame()->GetGameTurnNumber())
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_Marked.clear();
	}
	m_Marked.push_back(pCard);
	return false;
}

bool CElementalExpressionistCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || m_nTurn != GetGame()->GetGameTurnNumber())
		return false;

	int nCount = 0;
	for (std::vector<CCard*>::iterator it = m_Marked.begin(); it != m_Marked.end(); )
		if (*it == pCard)
		{
			++nCount;
			it = m_Marked.erase(it);
		}
		else
			++it;
	if (nCount == 0)
		return false;

	triggerContext.nValue1 = (DWORD)pCard;
	triggerContext.nValue2 = (DWORD)nCount;
	return true;
}

bool CElementalExpressionistCard::BeforeExile(CAbilityAction* pAction)
{
	CTriggeredAbility<>::TriggeredActionType* pTriggeredAction = dynamic_cast<CTriggeredAbility<>::TriggeredActionType*>(pAction);
	if (!pTriggeredAction)
		return true;

	CCard* pCard = (CCard*)pTriggeredAction->GetTriggerContext().nValue1;
	int nCount = (int)pTriggeredAction->GetTriggerContext().nValue2;

	ZoneId zone = pCard->GetZoneId();
	if (!pCard->GetCardType().IsToken() && (zone == ZoneId::Graveyard || zone == ZoneId::Hand || zone == ZoneId::Library))
		CMoveCardModifier(zone, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);

	CreateTokens(GetGame(), pAction->GetController(), ELEMENTAL_BE_TOKEN_NAME, ELEMENTAL_BE_TOKEN_ID, nCount);
	return true;
}

//____________________________________________________________________________
//
CExtusOriqOverlordCard::CExtusOriqOverlordCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Awaken the Blood Avatar"), CardType::Sorcery | CardType::Black | CardType::Red, 8,
		pGame, _T("Extus, Oriq Overlord"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(4))
	, m_CreatureFilter(_T("a creature"), _T("creatures"), new AnyCreatureComparer)
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Magecraft - Whenever you cast or copy an instant or sorcery spell, return target nonlegendary creature card from your
	// graveyard to your hand.
	CTargeting* pTargeting = AddMagecraftTargetTrigger(this, &CExtusOriqOverlordCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(new CardTypeComparer(CardType::Creature, false),
		new NegateCardComparer(new CardTypeComparer(CardType::Legendary, false))));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();

	// Awaken the Blood Avatar {6}{B}{R} (Sorcery): As an additional cost to cast this spell, you may sacrifice any number of
	// creatures. This spell costs {2} less to cast for each creature sacrificed this way. Each opponent sacrifices a creature of
	// their choice. Create a 3/6 black and red Avatar creature token with haste and "Whenever this token attacks, it deals 3
	// damage to each opponent."
	// (one version for each number of creatures sacrificed, 0 to 3)
	for (int n = 0; n <= 3; ++n)
	{
		counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery,
			MakeCost(6 - 2 * n, BLACK_MANA_TEXT RED_MANA_TEXT)));
		CString strText;
		if (n > 0)
		{
			cpSpell->GetCost().AddSacrificeCardCost(n, CCardFilter::GetFilter(_T("creatures")));
			strText.Format(_T("Casts Awaken the Blood Avatar sacrificing %d creature(s)"), n);
		}
		else
			strText = _T("Casts Awaken the Blood Avatar");
		cpSpell->SetAbilityText(strText);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CExtusOriqOverlordCard::BeforeAvatar));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CExtusOriqOverlordCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

bool CExtusOriqOverlordCard::BeforeAvatar(CAbilityAction* pAction)
{
	EachOpponentSacrifices(GetGame(), pAction->GetController(), &m_CreatureFilter);
	CreateTokens(GetGame(), pAction->GetController(), AVATAR_B_TOKEN_NAME, AVATAR_B_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CAwakenTheBloodAvatarCard::CAwakenTheBloodAvatarCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Awaken the Blood Avatar"), CardType::Sorcery, nID)
{
	// The back face of Extus, Oriq Overlord (its spells are in that card)
}

//____________________________________________________________________________
//
CGalazethPrismariCard::CGalazethPrismariCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Galazeth Prismari"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elder, Dragon), nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT, Power(3), Life(4))
{
	// When Galazeth Prismari enters, create a Treasure token.
	AddEnterTrigger(this, &CGalazethPrismariCard::BeforeTreasure);

	// Artifacts you control have "{T}: Add one mana of any color. Spend this mana only to cast an instant or sorcery spell."
	// Not implemented: the engine has no restricted mana.
}

bool CGalazethPrismariCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CHofriGhostforgeCard::CHofriGhostforgeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hofri Ghostforge"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dwarf, Cleric), nID,
		_T("3") RED_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(5))
{
	// Spirits you control get +1/+1 and have trample and haste.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Spirit), false),
				Power(+1), Life(+1), CreatureKeyword::Trample | CreatureKeyword::Haste));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever another nontoken creature you control dies, exile it. If you do, create a token that's a copy of that creature,
	// except it's a Spirit in addition to its other types and it has "When this token leaves the battlefield, return the exiled
	// card to its owner's graveyard."
	// Partial: the token isn't a Spirit and the exiled card isn't returned.
	AddAnotherCreatureDiesTrigger(this, &CHofriGhostforgeCard::SetDiesContext, &CHofriGhostforgeCard::BeforeCopy);
}

bool CHofriGhostforgeCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this || pCard->GetCardType().IsToken())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CHofriGhostforgeCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return true;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Exile)
		CCardCopyModifier(GetGame(), this).ApplyTo(pCard);	// (as Quasiduplicate)
	return true;
}

//____________________________________________________________________________
//
CKillianInkDuelistCard::CKillianInkDuelistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Killian, Ink Duelist"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Lifelink, menace
	GetCardKeyword()->AddLifelink(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Spells you cast that target a creature cost {2} less to cast.
	// Not implemented: the engine has no cost reduction that depends on the targets.
}

//____________________________________________________________________________
//
CLoreholdApprenticeCard::CLoreholdApprenticeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lorehold Apprentice"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, until end of turn, Spirit creatures you control gain
	// "{T}: This creature deals 1 damage to each opponent."
	// Not implemented: activated abilities can't be granted until end of turn.
}

//____________________________________________________________________________
//
CLoreholdPledgemageCard::CLoreholdPledgemageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lorehold Pledgemage"), CardType::Creature, CREATURE_TYPE2(Kor, Shaman), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
{
	// {1}{R/W}{R/W}
	AddHybridPermanentSpells(this, _T("1"), 2, RED_MANA_TEXT, WHITE_MANA_TEXT);

	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// Magecraft - Whenever you cast or copy an instant or sorcery spell, this creature gets +1/+0 until end of turn.
	AddMagecraftTrigger(this, &CLoreholdPledgemageCard::BeforePump);
}

bool CLoreholdPledgemageCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 0);
	return true;
}

//____________________________________________________________________________
//
CMaelstromMuseCard::CMaelstromMuseCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Maelstrom Muse"), CardType::Creature, CREATURE_TYPE2(Djinn, Wizard), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(4))
{
	// {1}{U}{U/R}{R}
	AddAltCostSpell(this, _T("1") BLUE_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT);

	// Whenever this creature attacks, the next instant or sorcery spell you cast this turn costs {X} less to cast, where X is this
	// creature's power as this ability resolves.
	// Not implemented: the engine has no reduction for the next spell.
}

//____________________________________________________________________________
//
CManifestationSageCard::CManifestationSageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Manifestation Sage"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
{
	// {G/U}{G/U}{G/U}{G/U}
	AddHybridPermanentSpells(this, _T(""), 4, GREEN_MANA_TEXT, BLUE_MANA_TEXT);

	// When this creature enters, create a 0/0 green and blue Fractal creature token. Put X +1/+1 counters on it, where X is the
	// number of cards in your hand.
	AddEnterTrigger(this, &CManifestationSageCard::BeforeFractal);
}

bool CManifestationSageCard::BeforeFractal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreateTokensWithCounters(this, pController, FRACTAL_A_TOKEN_NAME, FRACTAL_A_TOKEN_ID, 1,
		pController->GetZoneById(ZoneId::Hand)->GetSize());
	return true;
}

//____________________________________________________________________________
//
CMolderingKarokCard::CMolderingKarokCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Moldering Karok"), CardType::Creature, CREATURE_TYPE2(Zombie, Crocodile), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Trample, lifelink
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CNeedlethornDrakeCard::CNeedlethornDrakeCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Needlethorn Drake"), CardType::Creature, CREATURE_TYPE(Drake), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(1), Life(1))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);
}

//____________________________________________________________________________
//
COggyarBattleSeerCard::COggyarBattleSeerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Oggyar Battle-Seer"), CardType::Creature, CREATURE_TYPE2(Ogre, Shaman), nID,
		_T("3") BLUE_MANA_TEXT RED_MANA_TEXT, Power(3), Life(4))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// {T}: Scry 1.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Scry 1. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COggyarBattleSeerCard::BeforeScry));
	AddAbility(cpAbility.GetPointer());
}

bool COggyarBattleSeerCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
COwlinShieldmageCard::COwlinShieldmageCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Owlin Shieldmage"), CardType::Creature, CREATURE_TYPE2(Bird, Warlock), nID,
		_T("3") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Ward(this)
{
	// Ward-Pay 3 life.
	m_Ward.SetLifeCost(3);
}

//____________________________________________________________________________
//
CPrismariApprenticeCard::CPrismariApprenticeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Prismari Apprentice"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, this creature can't be blocked this turn. If that spell
	// has mana value 5 or greater, put a +1/+1 counter on this creature. (the mana value in the trigger context)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPrismariApprenticeCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPrismariApprenticeCard::BeforeUnblockable));
	AddAbility(cpAbility.GetPointer());
}

bool CPrismariApprenticeCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	triggerContext.nValue1 = pCard ? (DWORD)pCard->GetConvertedManaCost() : 0;
	return true;
}

bool CPrismariApprenticeCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	PumpCreature(this, 0, 0, CreatureKeyword::Unblockable);
	if (GetTriggerValue1(pAction) >= 5)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CPrismariPledgemageCard::CPrismariPledgemageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Prismari Pledgemage"), CardType::Creature, CREATURE_TYPE2(Orc, Wizard), nID,
		BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
{
	// {U/R}{U/R}
	AddHybridPermanentSpells(this, _T(""), 2, BLUE_MANA_TEXT, RED_MANA_TEXT);

	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// Magecraft - Whenever you cast or copy an instant or sorcery spell, this creature can attack this turn as though it didn't
	// have defender.
	AddMagecraftTrigger(this, &CPrismariPledgemageCard::BeforeAttack);
}

bool CPrismariPledgemageCard::BeforeAttack(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddDefenderMayAttack(TRUE);
	return true;
}

//____________________________________________________________________________
//
CQuandrixApprenticeCard::CQuandrixApprenticeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Quandrix Apprentice"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, look at the top three cards of your library. You may
	// reveal a land card from among them and put that card into your hand. Put the rest on the bottom of your library in any order.
	AddMagecraftTrigger(this, &CQuandrixApprenticeCard::BeforeLook);
}

bool CQuandrixApprenticeCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHand(GetGame(), pAction->GetController(), 3, CCardFilter::GetFilter(_T("lands")));
	return true;
}

//____________________________________________________________________________
//
CQuandrixCultivatorCard::CQuandrixCultivatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Quandrix Cultivator"), CardType::Creature, CREATURE_TYPE2(Turtle, Druid), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(4))
	, m_LandFilter(_T("a basic Forest or Island card"), _T("basic Forest or Island cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Forest | CardType::Island, false)))
{
	// {1}{G}{G/U}{U}
	AddAltCostSpell(this, _T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT);

	// When this creature enters, you may search your library for a basic Forest or Island card, put it onto the battlefield,
	// then shuffle.
	AddEnterTrigger(this, &CQuandrixCultivatorCard::BeforeSearch, true);
}

bool CQuandrixCultivatorCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_LandFilter, FALSE);
	return true;
}

//____________________________________________________________________________
//
CQuandrixPledgemageCard::CQuandrixPledgemageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Quandrix Pledgemage"), CardType::Creature, CREATURE_TYPE2(Merfolk, Druid), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
{
	// {1}{G/U}{G/U}
	AddHybridPermanentSpells(this, _T("1"), 2, GREEN_MANA_TEXT, BLUE_MANA_TEXT);

	// Magecraft - Whenever you cast or copy an instant or sorcery spell, put a +1/+1 counter on this creature.
	AddMagecraftTrigger(this, &CQuandrixPledgemageCard::BeforeCounter);
}

bool CQuandrixPledgemageCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CQuintoriusFieldHistorianCard::CQuintoriusFieldHistorianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Quintorius, Field Historian"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Elephant, Cleric), nID, _T("3") RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(4))
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
{
	// Spirits you control get +1/+0.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Spirit), false),
				Power(+1), Life(+0)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever one or more cards leave your graveyard, create a 3/2 red and white Spirit creature token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CQuintoriusFieldHistorianCard::SetLeaveContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CQuintoriusFieldHistorianCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CQuintoriusFieldHistorianCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode);
}

bool CQuintoriusFieldHistorianCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_U_TOKEN_NAME, SPIRIT_U_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CRadiantScrollwielderCard::CRadiantScrollwielderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Radiant Scrollwielder"), CardType::Creature, CREATURE_TYPE2(Dwarf, Cleric), nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(4))
{
	// Instant and sorcery spells you control have lifelink.
	// At the beginning of your upkeep, exile an instant or sorcery card at random from your graveyard. You may cast it this turn.
	// If a spell cast this way would be put into your graveyard, exile it instead.
	// Not implemented: spells can't have lifelink, and the engine can't cast cards from exile.
}

//____________________________________________________________________________
//
CReflectiveGolemCard::CReflectiveGolemCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reflective Golem"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("3"), Power(2), Life(3))
{
	// Whenever you cast an instant or sorcery spell that targets only this creature, you may pay {2}. If you do, copy that
	// spell. You may choose new targets for the copy. (as Cloven Casting)
	typedef
		TTriggeredAbility< CTriggeredCopyCastAbility1, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CReflectiveGolemCard::SetCopyContext));
	cpAbility->SetResolutionCost(_T("2"));
	AddAbility(cpAbility.GetPointer());
}

bool CReflectiveGolemCard::SetCopyContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard) const
{
	SetCopiedSpell(GetGame(), triggerContext, pCard);
	if (!triggerContext.m_pStackAction || !triggerContext.m_pStackAction->IsTargeting())
		return false;

	// It targets only this creature
	const CTargetActionCommon* pTargetAction = dynamic_cast<const CTargetActionCommon*>(triggerContext.m_pStackAction);
	if (!pTargetAction)
		return false;
	CCountedCardContainer cards;
	pTargetAction->GetTargetGroup().GetCardSubjects(cards);
	return cards.GetSize() == 1 && cards.GetAt(0) == this &&
		pTargetAction->GetTargetGroup().PlayerSubjectBegin() == pTargetAction->GetTargetGroup().PlayerSubjectEnd();
}

//____________________________________________________________________________
//
CRelicSlothCard::CRelicSlothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Relic Sloth"), CardType::Creature, CREATURE_TYPE2(Sloth, Beast), nID,
		_T("3") RED_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Vigilance, menace
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
}

//____________________________________________________________________________
//
CReturnedPastcallerCard::CReturnedPastcallerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Returned Pastcaller"), CardType::Creature, CREATURE_TYPE2(Spirit, Cleric), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(2))
{
	// {3}{R}{R/W}{W}
	AddAltCostSpell(this, _T("3") RED_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT);

	// When this creature enters, return target Spirit, instant, or sorcery card from your graveyard to your hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CReturnedPastcallerCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(
		new CreatureTypeComparer(CREATURE_TYPE(Spirit), false), new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CReturnedPastcallerCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CRoothaMercurialArtistCard::CRoothaMercurialArtistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rootha, Mercurial Artist"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Orc, Shaman), nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT, Power(1), Life(4))
{
	// {2}, Return Rootha to its owner's hand: Copy target instant or sorcery spell you control. You may choose new targets for
	// the copy. (as Dual Casting)
	counted_ptr<CActivatedAbility<CTargetCopyCastSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetCopyCastSpell>>(this,
			_T("2"),
			new CardTypeComparer(CardType::Instant | CardType::Sorcery, false),
			ZoneId::Stack));
	cpAbility->GetCost().AddReturnThisCardCost(this);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CShadewingLaureateCard::CShadewingLaureateCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Shadewing Laureate"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		WHITE_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
{
	// {W}{W/B}{B}
	AddAltCostSpell(this, WHITE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT);

	// Whenever another creature you control with flying dies, put a +1/+1 counter on target creature you control.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CShadewingLaureateCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShadewingLaureateCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CShadewingLaureateCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard != this && CreatureKeywordComparer(CreatureKeyword::Flying, false)(pCard);
}

bool CShadewingLaureateCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CShadrixSilverquillCard::CShadrixSilverquillCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Shadrix Silverquill"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elder, Dragon), nID,
		_T("3") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(5))
	, m_ModeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CShadrixSilverquillCard::OnModesSelected))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// At the beginning of combat on your turn, you may choose two. Each mode must target a different player.
	// * Target player creates a 2/1 white and black Inkling creature token with flying.
	// * Target player draws a card and loses 1 life.
	// * Target player puts a +1/+1 counter on each creature they control.
	// Partial: the modes and their players (you and an opponent) are chosen on resolution; they aren't targets.
	AddStepTrigger<CShadrixSilverquillCard>(this, NodeId::BeginningOfCombatStep, true, NULL, &CShadrixSilverquillCard::BeforeChoose);
}

bool CShadrixSilverquillCard::BeforeChoose(CAbilityAction* pAction)
{
	LPCTSTR modes[] = { _T("creates a 2/1 Inkling"), _T("draws a card and loses 1 life"), _T("puts a +1/+1 counter on each creature") };
	std::vector<SelectionEntry> entries;
	for (int nYou = 0; nYou < 3; ++nYou)
		for (int nOpponent = 0; nOpponent < 3; ++nOpponent)
			if (nYou != nOpponent)
			{
				SelectionEntry entry;
				entry.dwContext = (DWORD)(nYou * 4 + nOpponent);
				entry.strText.Format(_T("You %s; an opponent %s"), modes[nYou], modes[nOpponent]);
				entries.push_back(entry);
			}
	m_ModeSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CShadrixSilverquillCard::OnModesSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			ApplyMode((int)it->dwContext / 4, pSelectionPlayer);
			ApplyMode((int)it->dwContext % 4, GetFirstOpponent(GetGame(), pSelectionPlayer));
			break;
		}
}

void CShadrixSilverquillCard::ApplyMode(int nMode, CPlayer* pPlayer)
{
	if (!pPlayer)
		return;

	switch (nMode)
	{
	case 0:
		CreateTokens(GetGame(), pPlayer, INKLING_A_TOKEN_NAME, INKLING_A_TOKEN_ID, 1);
		break;
	case 1:
		DrawCards(GetGame(), pPlayer, 1);
		LoseLife(this, pPlayer, 1);
		break;
	case 2:
		{
			CCountedCardContainer creatures;
			GetCreatures(GetGame(), pPlayer, TRUE, creatures);
			for (int i = 0; i < creatures.GetSize(); ++i)
				CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures.GetAt(i));
		}
		break;
	}
}

//____________________________________________________________________________
//
CSilverquillApprenticeCard::CSilverquillApprenticeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Silverquill Apprentice"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, target creature gets +1/+0 until end of turn.
	AddMagecraftTargetTrigger(this, &CSilverquillApprenticeCard::BeforePump, Characteristic::Positive)
		->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
}

bool CSilverquillApprenticeCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 1, 0);
	return false;
}

//____________________________________________________________________________
//
CSilverquillPledgemageCard::CSilverquillPledgemageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Silverquill Pledgemage"), CardType::Creature, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(1))
	, m_KeywordSelection(pGame, CSelectionSupport::SelectionCallback(this, &CSilverquillPledgemageCard::OnKeywordSelected))
{
	// {1}{W/B}{W/B}
	AddHybridPermanentSpells(this, _T("1"), 2, WHITE_MANA_TEXT, BLACK_MANA_TEXT);

	// Magecraft - Whenever you cast or copy an instant or sorcery spell, this creature gains your choice of flying or lifelink
	// until end of turn.
	AddMagecraftTrigger(this, &CSilverquillPledgemageCard::BeforeChoose);
}

bool CSilverquillPledgemageCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Gain flying until end of turn");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Gain lifelink until end of turn");
		entries.push_back(entry);
	}
	m_KeywordSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CSilverquillPledgemageCard::OnKeywordSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return;

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 1)
				PumpCreature(this, 0, 0, CreatureKeyword::Flying);
			else
				GainCardKeyword(this, CardKeyword::Lifelink);
			break;
		}
}

//____________________________________________________________________________
//
CSilverquillSilencerCard::CSilverquillSilencerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Silverquill Silencer"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(2))
{
	// As this creature enters, choose a nonland card name.
	// Whenever an opponent casts a spell with the chosen name, they lose 3 life and you draw a card.
	// Not implemented: a card name can't be chosen.
}

//____________________________________________________________________________
//
CSpectacleMageCard::CSpectacleMageCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Spectacle Mage"), CardType::Creature, CREATURE_TYPE2(Bird, Shaman), nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
{
	// Instant and sorcery spells you cast with mana value 5 or greater cost {1} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this,
			new AndCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false),
				new ConvertedManaCostComparer<std::greater_equal<int> >(5)),
			_T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CSpitefulSquadCard::CSpitefulSquadCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spiteful Squad"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(0), Life(0))
	, m_nCounters(0)
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// This creature enters with two +1/+1 counters on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 2, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// (keeps its +1/+1 counters as they change, as Star Pupil)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSpitefulSquadCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, put its counters on target creature you control.
	// Partial: only its +1/+1 counters.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CSpitefulSquadCard::BeforeCounters, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CSpitefulSquadCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (pFromCard == this && GetZoneId() == ZoneId::Battlefield && (CString)name == _T("+1/+1"))
		m_nCounters = n_value;
	return false;
}

bool CSpitefulSquadCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nCounters = m_nCounters;
	m_nCounters = 0;
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nCounters > 0)
		CCardCounterModifier(_T("+1/+1"), nCounters).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CStoneboundMentorCard::CStoneboundMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stonebound Mentor"), CardType::Creature, CREATURE_TYPE2(Spirit, Advisor), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
{
	// Whenever one or more cards leave your graveyard, scry 1.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStoneboundMentorCard::SetLeaveContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStoneboundMentorCard::BeforeScry));
	AddAbility(cpAbility.GetPointer());
}

bool CStoneboundMentorCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode);
}

bool CStoneboundMentorCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTanazirQuandrixCard::CTanazirQuandrixCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Tanazir Quandrix"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elder, Dragon), nID,
		_T("3") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When Tanazir Quandrix enters, double the number of +1/+1 counters on target creature you control.
	AddEnterTargetTrigger(this, &CTanazirQuandrixCard::BeforeDouble, false, Characteristic::Positive)->SetIncludeControllerCardsOnly();

	// Whenever Tanazir Quandrix attacks, you may have the base power and toughness of other creatures you control become equal
	// to Tanazir Quandrix's power and toughness until end of turn.
	AddSelfAttackTrigger(this, &CTanazirQuandrixCard::BeforeBase, true);
}

bool CTanazirQuandrixCard::BeforeDouble(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DoublePlusCounters(pCard);
	return false;
}

bool CTanazirQuandrixCard::BeforeBase(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	int nPower = GET_INTEGER(GetPower());
	int nToughness = GET_INTEGER(GetToughness());
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i) != this)
			SetBasePowerToughness(creatures.GetAt(i), nPower, nToughness, TRUE);
	return true;
}

//____________________________________________________________________________
//
CVelomachusLoreholdCard::CVelomachusLoreholdCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Velomachus Lorehold"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elder, Dragon), nID,
		_T("5") RED_MANA_TEXT WHITE_MANA_TEXT, Power(5), Life(5))
{
	// Vigilance, haste
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever Velomachus Lorehold attacks, look at the top seven cards of your library. You may cast an instant or sorcery spell
	// with mana value less than or equal to Velomachus Lorehold's power from among them without paying its mana cost. Put the
	// rest on the bottom of your library in a random order.
	// Not implemented: a card can't be cast without paying its mana cost.
}

//____________________________________________________________________________
//
CVenerableWarsingerCard::CVenerableWarsingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Venerable Warsinger"), CardType::Creature, CREATURE_TYPE2(Spirit, Cleric), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Vigilance, trample
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this creature deals combat damage to a player, you may return target creature card with mana value X or less from
	// your graveyard to the battlefield, where X is the amount of damage this creature dealt to that player. (the damage in the
	// trigger context, as Gishath; the mana value is checked on resolution)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
								 CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVenerableWarsingerCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVenerableWarsingerCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CVenerableWarsingerCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)(-(int)damage.m_nLifeDelta);
	return true;
}

bool CVenerableWarsingerCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard && (int)pCard->GetConvertedManaCost() <= GetTriggerValue1(pAction))
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CWanderingArchaicCard::CWanderingArchaicCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Explore the Vastlands"), CardType::Sorcery, 3,
		pGame, _T("Wandering Archaic"), CardType::Creature, CREATURE_TYPE(Avatar), nID,
		_T("5"), Power(4), Life(4))
	, m_ExploreFilter(_T("a land, instant or sorcery card"), _T("land, instant or sorcery cards"),
		new CardTypeComparer(CardType::_Land | CardType::Instant | CardType::Sorcery, false))
{
	// Whenever an opponent casts an instant or sorcery spell, they may pay {2}. If they don't, you may copy that spell. You may
	// choose new targets for the copy. (as Cloven Casting; the payment is the denial cost of the trigger, as Smothering Tithe)
	{
		typedef
			TTriggeredAbility< CTriggeredCopyCastAbility1, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWanderingArchaicCard::SetCopyContext));
		cpAbility->SetCanBeDenied();
		cpAbility->GetDenialCost().SetManaCost(_T("2"));
		AddAbility(cpAbility.GetPointer());
	}

	// Explore the Vastlands {3} (Sorcery): Each player looks at the top five cards of their library and may reveal a land card
	// and/or an instant or sorcery card from among them. Each player puts the cards they revealed this way into their hand and the
	// rest on the bottom of their library in a random order. Each player gains 3 life.
	// Partial: each player may take up to two land, instant or sorcery cards (not exactly one of each kind).
	{
		counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("3")));
		cpSpell->SetAbilityText(_T("Casts Explore the Vastlands"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWanderingArchaicCard::BeforeExplore));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CWanderingArchaicCard::SetCopyContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (IsBackFaceUp() || GetZoneId() != ZoneId::Battlefield)
		return false;
	SetCopiedSpell(GetGame(), triggerContext, pCard);
	return true;
}

bool CWanderingArchaicCard::BeforeExplore(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		LookTopToHandRestBottom(GetGame(), pPlayer, 5, 0, 2, &m_ExploreFilter);
		GainLife(this, pPlayer, 3);
	}
	return true;
}

//____________________________________________________________________________
//
CExploreTheVastlandsCard::CExploreTheVastlandsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Explore the Vastlands"), CardType::Sorcery, nID)
{
	// The back face of Wandering Archaic (its spell is in that card)
}

//____________________________________________________________________________
//
CWitherbloomApprenticeCard::CWitherbloomApprenticeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Witherbloom Apprentice"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Magecraft - Whenever you cast or copy an instant or sorcery spell, each opponent loses 1 life and you gain 1 life.
	AddMagecraftTrigger(this, &CWitherbloomApprenticeCard::BeforeDrain);
}

bool CWitherbloomApprenticeCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

//____________________________________________________________________________
//
CWitherbloomPledgemageCard::CWitherbloomPledgemageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Witherbloom Pledgemage"), CardType::Creature, CREATURE_TYPE2(Treefolk, Warlock), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(5))
{
	// {3}{B/G}{B/G}
	AddHybridPermanentSpells(this, _T("3"), 2, BLACK_MANA_TEXT, GREEN_MANA_TEXT);

	// Magecraft - Whenever you cast or copy an instant or sorcery spell, you gain 1 life.
	AddMagecraftTrigger(this, &CWitherbloomPledgemageCard::BeforeLife);
}

bool CWitherbloomPledgemageCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CZimoneQuandrixProdigyCard::CZimoneQuandrixProdigyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zimone, Quandrix Prodigy"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(1), Life(2))
{
	// {1}, {T}: You may put a land card from your hand onto the battlefield tapped.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("You may put a land card from your hand onto the battlefield tapped. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZimoneQuandrixProdigyCard::BeforeLand));
		AddAbility(cpAbility.GetPointer());
	}

	// {4}, {T}: Draw a card. If you control eight or more lands, draw two cards instead.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Draw a card (two if you control eight or more lands). Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZimoneQuandrixProdigyCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CZimoneQuandrixProdigyCard::BeforeLand(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);

	std::set<CCard*> before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.insert(pBattlefield->GetAt(i));

	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("lands")), ZoneId::Battlefield, MoveType::Others);

	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (before.find(pBattlefield->GetAt(i)) == before.end())
			CCardOrientationModifier(TRUE).ApplyTo(pBattlefield->GetAt(i));
	return true;
}

bool CZimoneQuandrixProdigyCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nLands = CCardFilter::GetFilter(_T("lands"))->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	DrawCards(GetGame(), pController, nLands >= 8 ? 2 : 1);
	return true;
}

//____________________________________________________________________________
//
// Colorless creatures

CExcavatedWallCard::CExcavatedWallCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Excavated Wall"), CardType::_ArtifactCreature, CREATURE_TYPE(Wall), nID,
		_T("1"), Power(0), Life(4))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// {1}, {T}: Mill a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Mill a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CExcavatedWallCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());
}

bool CExcavatedWallCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
