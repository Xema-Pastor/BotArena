#include "stdafx.h"
#include "CardKaldheim.h"

// Saga chapters (CSagaSupport m_Saga of the card)
#define SAGA_CHAPTER(n, C, f)	m_Saga.AddChapter(n, CAbility::ResolutionStartedCallback(this, &C::f))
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


CAttachOnEnterEquipmentCard::CAttachOnEnterEquipmentCard(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost)
	: CInPlaySpellCard(pGame, strCardName, CardType::Artifact | CardType::Equipment, nID, strCost, AbilityType::Artifact)
{
	// When this Equipment enters, attach it to target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CAttachOnEnterEquipmentCard::BeforeAttach, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

CEquipAbility* CAttachOnEnterEquipmentCard::AddEquip(LPCTSTR strCost, int nPower, int nToughness, CreatureKeyword keywords)
{
	counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, strCost));
	AddEquipBonus(cpAbility.GetPointer(), this, nPower, nToughness, keywords);
	AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

bool CAttachOnEnterEquipmentCard::BeforeAttach(CAbilityAction* pAction)
{
	CCard* pCreature = GetTargetCreature(pAction);
	if (pCreature && GetZoneId() == ZoneId::Battlefield)
		AttachEquipment(this, pCreature);
	return false;
}


CMdfcLandBackFaceCard::CMdfcLandBackFaceCard(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana)
	: CNonbasicLandCard(pGame, strCardName, nID)
{
	AddTapManaAbility(this, strMana);
}

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CAlpineMeadowCard);
		DEFINE_CARD(CArcticTreelineCard);
		DEFINE_CARD(CGlacialFloodplainCard);
		DEFINE_CARD(CHighlandForestCard);
		DEFINE_CARD(CIceTunnelCard);
		DEFINE_CARD(CRimewoodFallsCard);
		DEFINE_CARD(CSnowfieldSinkholeCard);
		DEFINE_CARD(CSulfurousMireCard);
		DEFINE_CARD(CVolatileFjordCard);
		DEFINE_CARD(CWoodlandChasmCard);
		DEFINE_CARD(CBarkchannelPathwayCard);
		DEFINE_CARD(CTidechannelPathwayCard);
		DEFINE_CARD(CBlightstepPathwayCard);
		DEFINE_CARD(CSearstepPathwayCard);
		DEFINE_CARD(CDarkborePathwayCard);
		DEFINE_CARD(CSlitherborePathwayCard);
		DEFINE_CARD(CHengegatePathwayCard);
		DEFINE_CARD(CMistgatePathwayCard);
		DEFINE_CARD(CAxgardArmoryCard);
		DEFINE_CARD(CBretagardStrongholdCard);
		DEFINE_CARD(CFacelessHavenCard);
		DEFINE_CARD(CGatesOfIstfellCard);
		DEFINE_CARD(CGnottvoldSlumbermoundCard);
		DEFINE_CARD(CGreatHallOfStarnheimCard);
		DEFINE_CARD(CImmersturmSkullcairnCard);
		DEFINE_CARD(CLittjaraMirrorlakeCard);
		DEFINE_CARD(CPortOfKarfellCard);
		DEFINE_CARD(CShimmerdriftValeCard);
		DEFINE_CARD(CSkemfarElderhallCard);
		DEFINE_CARD(CSurtlandFrostpyreCard);
		DEFINE_CARD(CTheWorldTreeCard);
		DEFINE_CARD(CTyriteSanctumCard);
		DEFINE_CARD(CKayaTheInexorableCard);
		DEFINE_CARD(CNikoArisCard);
		DEFINE_CARD(CTyvarKellCard);
		DEFINE_CARD(CRuneOfFlightCard);
		DEFINE_CARD(CRuneOfMightCard);
		DEFINE_CARD(CRuneOfMortalityCard);
		DEFINE_CARD(CRuneOfSpeedCard);
		DEFINE_CARD(CRuneOfSustenanceCard);
		DEFINE_CARD(CArachnoformCard);
		DEFINE_CARD(CBindTheMonsterCard);
		DEFINE_CARD(CBoundInGoldCard);
		DEFINE_CARD(CGiantsGraspCard);
		DEFINE_CARD(CGlitteringFrostCard);
		DEFINE_CARD(CMistsOfLittjaraCard);
		DEFINE_CARD(CSpectralSteelCard);
		DEFINE_CARD(CValorOfTheWorthyCard);
		DEFINE_CARD(CWithercrownCard);
		DEFINE_CARD(CDoggedPursuitCard);
		DEFINE_CARD(CPathToTheWorldTreeCard);
		DEFINE_CARD(CRallyTheRanksCard);
		DEFINE_CARD(CRampageOfTheValkyriesCard);
		DEFINE_CARD(CArniSlaysTheTrollCard);
		DEFINE_CARD(CAscentOfTheWorthyCard);
		DEFINE_CARD(CBattleForBretagardCard);
		DEFINE_CARD(CBattleOfFrostAndFireCard);
		DEFINE_CARD(CBindingTheOldGodsCard);
		DEFINE_CARD(CFallOfTheImpostorCard);
		DEFINE_CARD(CFirjasRetributionCard);
		DEFINE_CARD(CForgingTheTyriteSwordCard);
		DEFINE_CARD(CHaraldUnitesTheElvesCard);
		DEFINE_CARD(CInvasionOfTheGiantsCard);
		DEFINE_CARD(CKardursViciousReturnCard);
		DEFINE_CARD(CNikoDefiesDestinyCard);
		DEFINE_CARD(CTheBearsOfLittjaraCard);
		DEFINE_CARD(CTheBloodskyMassacreCard);
		DEFINE_CARD(CTheRavensWarningCard);
		DEFINE_CARD(CTheThreeSeasonsCard);
		DEFINE_CARD(CTheTricksterGodsHeistCard);
		DEFINE_CARD(CWakingTheTrollsCard);
		DEFINE_CARD(CDraugrsHelmCard);
		DEFINE_CARD(CDwarvenHammerCard);
		DEFINE_CARD(CElvenBowCard);
		DEFINE_CARD(CGiantsAmuletCard);
		DEFINE_CARD(CValkyriesSwordCard);
		DEFINE_CARD(CBeardedAxeCard);
		DEFINE_CARD(CGoldveinPickCard);
		DEFINE_CARD(CRavenWingsCard);
		DEFINE_CARD(CRunedCrownCard);
		DEFINE_CARD(CTormentorsHelmCard);
		DEFINE_CARD(CColossalPlowCard);
		DEFINE_CARD(CEsikasChariotCard);
		DEFINE_CARD(CFuneralLongboatCard);
		DEFINE_CARD(CGildedAssaultCartCard);
		DEFINE_CARD(CRaidersKarveCard);
		DEFINE_CARD(CCosmosElixirCard);
		DEFINE_CARD(CIcebindPillarCard);
		DEFINE_CARD(CMaskwoodNexusCard);
		DEFINE_CARD(CPyreOfHeroesCard);
		DEFINE_CARD(CReplicatingRingCard);
		DEFINE_CARD(CAlrundsEpiphanyCard);
		DEFINE_CARD(CBlessingOfFrostCard);
		DEFINE_CARD(CBlizzardBrawlCard);
		DEFINE_CARD(CBloodOnTheSnowCard);
		DEFINE_CARD(CCripplingFearCard);
		DEFINE_CARD(CCrushTheWeakCard);
		DEFINE_CARD(CDivineGambitCard);
		DEFINE_CARD(CDoomskarCard);
		DEFINE_CARD(CDwarvenReinforcementsCard);
		DEFINE_CARD(CFireGiantsFuryCard);
		DEFINE_CARD(CGlimpseTheCosmosCard);
		DEFINE_CARD(CHauntingVoyageCard);
		DEFINE_CARD(CKingHaraldsRevengeCard);
		DEFINE_CARD(CRavenformCard);
		DEFINE_CARD(CRecklessCrewCard);
		DEFINE_CARD(CReturnUponTheTideCard);
		DEFINE_CARD(CRootsOfWisdomCard);
		DEFINE_CARD(CSearchForGloryCard);
		DEFINE_CARD(CSeizeTheSpoilsCard);
		DEFINE_CARD(CShacklesOfTreacheryCard);
		DEFINE_CARD(CSkullRaidCard);
		DEFINE_CARD(CStarnheimUnleashedCard);
		DEFINE_CARD(CStruggleForSkemfarCard);
		DEFINE_CARD(CTundraFumaroleCard);
		DEFINE_CARD(CWeighDownCard);
		DEFINE_CARD(CAbsorbIdentityCard);
		DEFINE_CARD(CArmedAndArmoredCard);
		DEFINE_CARD(CBeholdTheMultiverseCard);
		DEFINE_CARD(CDemonBoltCard);
		DEFINE_CARD(CDemonicGiftsCard);
		DEFINE_CARD(CDepartTheRealmCard);
		DEFINE_CARD(CElvenAmbushCard);
		DEFINE_CARD(CFeedTheSerpentCard);
		DEFINE_CARD(CFrostBiteCard);
		DEFINE_CARD(CGravenLoreCard);
		DEFINE_CARD(CIronVerdictCard);
		DEFINE_CARD(CKayasOnslaughtCard);
		DEFINE_CARD(CMammothGrowthCard);
		DEFINE_CARD(COpenTheOmenpathsCard);
		DEFINE_CARD(CPoisonTheCupCard);
		DEFINE_CARD(CProvokeTheTrollsCard);
		DEFINE_CARD(CRaiseTheDraugrCard);
		DEFINE_CARD(CRiseOfTheDreadMarnCard);
		DEFINE_CARD(CRunAshoreCard);
		DEFINE_CARD(CSawItComingCard);
		DEFINE_CARD(CSmashingSuccessCard);
		DEFINE_CARD(CSnakeskinVeilCard);
		DEFINE_CARD(CSquashCard);
		DEFINE_CARD(CTergridsShadowCard);
		DEFINE_CARD(CWarhornBlastCard);
		DEFINE_CARD(CWingsOfTheCosmosCard);
		DEFINE_CARD(CAxgardBraggartCard);
		DEFINE_CARD(CBattershieldWarriorCard);
		DEFINE_CARD(CGoldmawChampionCard);
		DEFINE_CARD(CUsherOfTheFallenCard);
		DEFINE_CARD(CBattlefieldRaptorCard);
		DEFINE_CARD(CBeskirShieldmateCard);
		DEFINE_CARD(CClarionSpiritCard);
		DEFINE_CARD(CCodespellClericCard);
		DEFINE_CARD(CDoomskarOracleCard);
		DEFINE_CARD(CGiantOxCard);
		DEFINE_CARD(CGloriousProtectorCard);
		DEFINE_CARD(CGodsHallGuardianCard);
		DEFINE_CARD(CHalvarGodOfBattleCard);
		DEFINE_CARD(CSwordOfTheRealmsCard);
		DEFINE_CARD(CMasterSkaldCard);
		DEFINE_CARD(CReidaneGodOfTheWorthyCard);
		DEFINE_CARD(CValkmiraProtectorsShieldCard);
		DEFINE_CARD(CResplendentMarshalCard);
		DEFINE_CARD(CRighteousValkyrieCard);
		DEFINE_CARD(CRuneforgeChampionCard);
		DEFINE_CARD(CShepherdOfTheCosmosCard);
		DEFINE_CARD(CSigridGodFavoredCard);
		DEFINE_CARD(CStalwartValkyrieCard);
		DEFINE_CARD(CStarnheimAspirantCard);
		DEFINE_CARD(CStarnheimCourserCard);
		DEFINE_CARD(CStorySeekerCard);
		DEFINE_CARD(CValkyrieHarbingerCard);
		DEFINE_CARD(CWarchanterSkaldCard);
		DEFINE_CARD(CYouthfulValkyrieCard);
		DEFINE_CARD(CBattleMammothCard);
		DEFINE_CARD(CBorealOutriderCard);
		DEFINE_CARD(CCanopyTacticianCard);
		DEFINE_CARD(CElderleafMentorCard);
		DEFINE_CARD(CElvishWarmasterCard);
		DEFINE_CARD(CEsikaGodOfTheTreeCard);
		DEFINE_CARD(CThePrismaticBridgeCard);
		DEFINE_CARD(CFynnTheFangbearerCard);
		DEFINE_CARD(CGladewalkerRitualistCard);
		DEFINE_CARD(CGnottvoldRecluseCard);
		DEFINE_CARD(CGrizzledOutriderCard);
		DEFINE_CARD(CGuardianGladewalkerCard);
		DEFINE_CARD(CHorizonSeekerCard);
		DEFINE_CARD(CIcehideTrollCard);
		DEFINE_CARD(CJasperaSentinelCard);
		DEFINE_CARD(CJornGodOfWinterCard);
		DEFINE_CARD(CKaldringTheRimestaffCard);
		DEFINE_CARD(CKolvoriGodOfKinshipCard);
		DEFINE_CARD(CTheRinghartCrestCard);
		DEFINE_CARD(CLittjaraGladeWardenCard);
		DEFINE_CARD(CMaskedVandalCard);
		DEFINE_CARD(COldGrowthTrollCard);
		DEFINE_CARD(CRavenousLindwurmCard);
		DEFINE_CARD(CRealmwalkerCard);
		DEFINE_CARD(CRootlessYewCard);
		DEFINE_CARD(CSarulfsPackmateCard);
		DEFINE_CARD(CSculptorOfWinterCard);
		DEFINE_CARD(CSpiritOfTheAldergardCard);
		DEFINE_CARD(CToskiBearerOfSecretsCard);
		DEFINE_CARD(CVorinclexMonstrousRaiderCard);
		DEFINE_CARD(CArniBrokenbrowCard);
		DEFINE_CARD(CAxgardCavalryCard);
		DEFINE_CARD(CBasaltRavagerCard);
		DEFINE_CARD(CBirgiGodOfStorytellingCard);
		DEFINE_CARD(CHarnfelHornOfBountyCard);
		DEFINE_CARD(CBreakneckBerserkerCard);
		DEFINE_CARD(CCalamityBearerCard);
		DEFINE_CARD(CCinderheartGiantCard);
		DEFINE_CARD(CCravenHulkCard);
		DEFINE_CARD(CDoomskarTitanCard);
		DEFINE_CARD(CDragonkinBerserkerCard);
		DEFINE_CARD(CFearlessLiberatorCard);
		DEFINE_CARD(CFearlessPupCard);
		DEFINE_CARD(CFrenziedRaiderCard);
		DEFINE_CARD(CGoldspanDragonCard);
		DEFINE_CARD(CHagiMobCard);
		DEFINE_CARD(CImmersturmRaiderCard);
		DEFINE_CARD(CMagdaBrazenOutlawCard);
		DEFINE_CARD(CQuakebringerCard);
		DEFINE_CARD(CSurtlandFlingerCard);
		DEFINE_CARD(CToralfGodOfFuryCard);
		DEFINE_CARD(CToralfsHammerCard);
		DEFINE_CARD(CVaultRobberCard);
		DEFINE_CARD(CBloodskyBerserkerCard);
		DEFINE_CARD(CBurningRuneDemonCard);
		DEFINE_CARD(CCleavingReaperCard);
		DEFINE_CARD(CDeathknellBerserkerCard);
		DEFINE_CARD(CDraugrNecromancerCard);
		DEFINE_CARD(CDraugrRecruiterCard);
		DEFINE_CARD(CDreadRiderCard);
		DEFINE_CARD(CDreamDevourerCard);
		DEFINE_CARD(CDuskwielderCard);
		DEFINE_CARD(CEgonGodOfDeathCard);
		DEFINE_CARD(CThroneOfDeathCard);
		DEFINE_CARD(CElderfangDiscipleCard);
		DEFINE_CARD(CElderfangRitualistCard);
		DEFINE_CARD(CEradicatorValkyrieCard);
		DEFINE_CARD(CGrimDraugrCard);
		DEFINE_CARD(CHailstormValkyrieCard);
		DEFINE_CARD(CInfernalPetCard);
		DEFINE_CARD(CJarlOfTheForsakenCard);
		DEFINE_CARD(CKarfellKennelMasterCard);
		DEFINE_CARD(CKomasFaithfulCard);
		DEFINE_CARD(CPriestOfTheHauntedEdgeCard);
		DEFINE_CARD(CRenegadeReaperCard);
		DEFINE_CARD(CSkemfarAvengerCard);
		DEFINE_CARD(CSkemfarShadowsageCard);
		DEFINE_CARD(CTergridGodOfFrightCard);
		DEFINE_CARD(CTergridsLanternCard);
		DEFINE_CARD(CThornmantleStrikerCard);
		DEFINE_CARD(CValkiGodOfLiesCard);
		DEFINE_CARD(CTibaltCosmicImpostorCard);
		DEFINE_CARD(CVarragothBloodskySireCard);
		DEFINE_CARD(CVengefulReaperCard);
		DEFINE_CARD(CAlrundGodOfTheCosmosCard);
		DEFINE_CARD(CHakkaWhisperingRavenCard);
		DEFINE_CARD(CAscendantSpiritCard);
		DEFINE_CARD(CAuguryRavenCard);
		DEFINE_CARD(CAvalancheCallerCard);
		DEFINE_CARD(CBergStriderCard);
		DEFINE_CARD(CBrinebarrowIntruderCard);
		DEFINE_CARD(CCosimaGodOfTheVoyageCard);
		DEFINE_CARD(CTheOmenkeelCard);
		DEFINE_CARD(CCosmosChargerCard);
		DEFINE_CARD(CCycloneSummonerCard);
		DEFINE_CARD(CDraugrThoughtThiefCard);
		DEFINE_CARD(CFrostAugurCard);
		DEFINE_CARD(CFrostpeakYetiCard);
		DEFINE_CARD(CFrostpyreArcanistCard);
		DEFINE_CARD(CIcebreakerKrakenCard);
		DEFINE_CARD(CIngaRuneEyesCard);
		DEFINE_CARD(CKarfellHarbingerCard);
		DEFINE_CARD(CLittjaraKinseekersCard);
		DEFINE_CARD(CMistwalkerCard);
		DEFINE_CARD(COrvarTheAllFormCard);
		DEFINE_CARD(CPilferingHawkCard);
		DEFINE_CARD(CSurtlandElementalistCard);
		DEFINE_CARD(CUnderseaInvaderCard);
		DEFINE_CARD(CBloodlinePretenderCard);
		DEFINE_CARD(CFirjaJudgeOfValorCard);
		DEFINE_CARD(CHaraldKingOfSkemfarCard);
		DEFINE_CARD(CImmersturmPredatorCard);
		DEFINE_CARD(CKardurDoomscourgeCard);
		DEFINE_CARD(CKollTheForgemasterCard);
		DEFINE_CARD(CKomaCosmosSerpentCard);
		DEFINE_CARD(CMajaBretagardProtectorCard);
		DEFINE_CARD(CNarfiBetrayerKingCard);
		DEFINE_CARD(CSarulfRealmEaterCard);
		DEFINE_CARD(CScornEffigyCard);
		DEFINE_CARD(CSvellaIceShaperCard);
		DEFINE_CARD(CVegaTheWatcherCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
#define SHAPESHIFTER_AB_TOKEN_NAME	_T("Shapeshifter (AB)")
#define SHAPESHIFTER_AB_TOKEN_ID	64171
#define TROLL_WARRIOR_A_TOKEN_NAME	_T("Troll Warrior (A)")
#define TROLL_WARRIOR_A_TOKEN_ID	55184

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

//____________________________________________________________________________
//
CSnowDualBase::CSnowDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strMana1, LPCTSTR strMana2)
	: CNonbasicLandCard(pGame, strCardName, nID, CardType::NonbasicLand | CardType::Snow | landTypes)
{
	// ({T}: Add {C1} or {C2}.)
	AddTapManaAbility(this, strMana1);
	AddTapManaAbility(this, strMana2);

	// This land enters tapped.
	SetIntoPlayTapped();
}

CAlpineMeadowCard::CAlpineMeadowCard(CGame* pGame, UINT nID)
	: CSnowDualBase(pGame, _T("Alpine Meadow"), nID, CardType::Mountain | CardType::Plains, RED_MANA_TEXT, WHITE_MANA_TEXT)
{
}

CArcticTreelineCard::CArcticTreelineCard(CGame* pGame, UINT nID)
	: CSnowDualBase(pGame, _T("Arctic Treeline"), nID, CardType::Forest | CardType::Plains, GREEN_MANA_TEXT, WHITE_MANA_TEXT)
{
}

CGlacialFloodplainCard::CGlacialFloodplainCard(CGame* pGame, UINT nID)
	: CSnowDualBase(pGame, _T("Glacial Floodplain"), nID, CardType::Plains | CardType::Island, WHITE_MANA_TEXT, BLUE_MANA_TEXT)
{
}

CHighlandForestCard::CHighlandForestCard(CGame* pGame, UINT nID)
	: CSnowDualBase(pGame, _T("Highland Forest"), nID, CardType::Mountain | CardType::Forest, RED_MANA_TEXT, GREEN_MANA_TEXT)
{
}

CIceTunnelCard::CIceTunnelCard(CGame* pGame, UINT nID)
	: CSnowDualBase(pGame, _T("Ice Tunnel"), nID, CardType::Island | CardType::Swamp, BLUE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

CRimewoodFallsCard::CRimewoodFallsCard(CGame* pGame, UINT nID)
	: CSnowDualBase(pGame, _T("Rimewood Falls"), nID, CardType::Forest | CardType::Island, GREEN_MANA_TEXT, BLUE_MANA_TEXT)
{
}

CSnowfieldSinkholeCard::CSnowfieldSinkholeCard(CGame* pGame, UINT nID)
	: CSnowDualBase(pGame, _T("Snowfield Sinkhole"), nID, CardType::Plains | CardType::Swamp, WHITE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

CSulfurousMireCard::CSulfurousMireCard(CGame* pGame, UINT nID)
	: CSnowDualBase(pGame, _T("Sulfurous Mire"), nID, CardType::Swamp | CardType::Mountain, BLACK_MANA_TEXT, RED_MANA_TEXT)
{
}

CVolatileFjordCard::CVolatileFjordCard(CGame* pGame, UINT nID)
	: CSnowDualBase(pGame, _T("Volatile Fjord"), nID, CardType::Island | CardType::Mountain, BLUE_MANA_TEXT, RED_MANA_TEXT)
{
}

CWoodlandChasmCard::CWoodlandChasmCard(CGame* pGame, UINT nID)
	: CSnowDualBase(pGame, _T("Woodland Chasm"), nID, CardType::Swamp | CardType::Forest, BLACK_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CBarkchannelPathwayCard::CBarkchannelPathwayCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CNonbasicLandCard>(_T("Tidechannel Pathway"), CardType::NonbasicLand, 0,
		pGame, _T("Barkchannel Pathway"), nID)
{
	// {T}: Add {G}. // Tidechannel Pathway: {T}: Add {U}.
	SetupPathway(this, this, GREEN_MANA_TEXT, BLUE_MANA_TEXT);
}

CTidechannelPathwayCard::CTidechannelPathwayCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Tidechannel Pathway"), nID)
{
	// The back face of Barkchannel Pathway (its abilities are in that card)
	AddTapManaAbility(this, BLUE_MANA_TEXT);
}

CBlightstepPathwayCard::CBlightstepPathwayCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CNonbasicLandCard>(_T("Searstep Pathway"), CardType::NonbasicLand, 0,
		pGame, _T("Blightstep Pathway"), nID)
{
	// {T}: Add {B}. // Searstep Pathway: {T}: Add {R}.
	SetupPathway(this, this, BLACK_MANA_TEXT, RED_MANA_TEXT);
}

CSearstepPathwayCard::CSearstepPathwayCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Searstep Pathway"), nID)
{
	// The back face of Blightstep Pathway (its abilities are in that card)
	AddTapManaAbility(this, RED_MANA_TEXT);
}

CDarkborePathwayCard::CDarkborePathwayCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CNonbasicLandCard>(_T("Slitherbore Pathway"), CardType::NonbasicLand, 0,
		pGame, _T("Darkbore Pathway"), nID)
{
	// {T}: Add {B}. // Slitherbore Pathway: {T}: Add {G}.
	SetupPathway(this, this, BLACK_MANA_TEXT, GREEN_MANA_TEXT);
}

CSlitherborePathwayCard::CSlitherborePathwayCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Slitherbore Pathway"), nID)
{
	// The back face of Darkbore Pathway (its abilities are in that card)
	AddTapManaAbility(this, GREEN_MANA_TEXT);
}

CHengegatePathwayCard::CHengegatePathwayCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CNonbasicLandCard>(_T("Mistgate Pathway"), CardType::NonbasicLand, 0,
		pGame, _T("Hengegate Pathway"), nID)
{
	// {T}: Add {W}. // Mistgate Pathway: {T}: Add {U}.
	SetupPathway(this, this, WHITE_MANA_TEXT, BLUE_MANA_TEXT);
}

CMistgatePathwayCard::CMistgatePathwayCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Mistgate Pathway"), nID)
{
	// The back face of Hengegate Pathway (its abilities are in that card)
	AddTapManaAbility(this, BLUE_MANA_TEXT);
}

//____________________________________________________________________________
//
CAxgardArmoryCard::CAxgardArmoryCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Axgard Armory"), nID)
	, m_AuraFilter(_T("an Aura card"), _T("Aura cards"), new CardTypeComparer(CardType::_Aura, false))
	, m_EquipmentFilter(_T("an Equipment card"), _T("Equipment cards"), new CardTypeComparer(CardType::Equipment, false))
{
	// This land enters tapped. {T}: Add {W}.
	SetIntoPlayTapped();
	AddTapManaAbility(this, WHITE_MANA_TEXT);

	// {1}{R}{R}{W}, {T}, Sacrifice this land: Search your library for an Aura card and/or an Equipment card, reveal them, put them
	// into your hand, then shuffle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") RED_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Search your library for an Aura card and/or an Equipment card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAxgardArmoryCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CAxgardArmoryCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_AuraFilter);
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_EquipmentFilter);
	return true;
}

//____________________________________________________________________________
//
CBretagardStrongholdCard::CBretagardStrongholdCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Bretagard Stronghold"), nID)
{
	// This land enters tapped. {T}: Add {G}.
	SetIntoPlayTapped();
	AddTapManaAbility(this, GREEN_MANA_TEXT);

	// {G}{W}{W}, {T}, Sacrifice this land: Put a +1/+1 counter on each of up to two target creatures you control. They gain
	// vigilance and lifelink until end of turn. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, GREEN_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetSubjectCount(0, 2);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBretagardStrongholdCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CBretagardStrongholdCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCardTargets(pAction, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCreature = creatures.GetAt(i);
		if (pCreature->GetZoneId() != ZoneId::Battlefield)
			continue;
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCreature);
		PumpCreature(pCreature, 0, 0, CreatureKeyword::Vigilance);
		GainCardKeyword(pCreature, CardKeyword::Lifelink);
	}
	return false;
}

//____________________________________________________________________________
//
CFacelessHavenCard::CFacelessHavenCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Faceless Haven"), nID, CardType::NonbasicLand | CardType::Snow)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {S}{S}{S}: This land becomes a 4/3 creature with vigilance and all creature types until end of turn. It's still a land.
	// (the creature is the token Shapeshifter (AB), as Crawling Barrens)
	// Partial: {S}{S}{S} is paid as {3} with at least three untapped snow lands.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
	cpAbility->SetAbilityText(_T("{S}{S}{S}: This land becomes a 4/3 creature with vigilance and all creature types until end of turn. Activates"));
	AddPlayableIf(this, cpAbility.GetPointer(), &CFacelessHavenCard::CanPaySnow);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFacelessHavenCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());
}

BOOL CFacelessHavenCard::CanPaySnow(BOOL bIncludeTricks)
{
	return CountUntappedSnowLands(GetController()) >= 3;
}

bool CFacelessHavenCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || GetIsAlsoA())
		return true;

	// Until end of turn (as Crawling Barrens and Reptilian Reflection)
	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(SHAPESHIFTER_AB_TOKEN_NAME, SHAPESHIFTER_AB_TOKEN_ID, pAction->GetController());
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(this);
	pRemove.ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CGatesOfIstfellCard::CGatesOfIstfellCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Gates of Istfell"), nID)
{
	// This land enters tapped. {T}: Add {W}.
	SetIntoPlayTapped();
	AddTapManaAbility(this, WHITE_MANA_TEXT);

	// {2}{W}{U}{U}, {T}, Sacrifice this land: You gain 2 life and draw two cards.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("You gain 2 life and draw two cards. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGatesOfIstfellCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CGatesOfIstfellCard::BeforeDraw(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CGnottvoldSlumbermoundCard::CGnottvoldSlumbermoundCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Gnottvold Slumbermound"), nID)
{
	// This land enters tapped. {T}: Add {R}.
	SetIntoPlayTapped();
	AddTapManaAbility(this, RED_MANA_TEXT);

	// {3}{R}{G}{G}, {T}, Sacrifice this land: Destroy target land. Create a 4/4 green Troll Warrior creature token with trample.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3") RED_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT,
			new CardTypeComparer(CardType::_Land, false), FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGnottvoldSlumbermoundCard::BeforeDestroy));
	AddAbility(cpAbility.GetPointer());
}

bool CGnottvoldSlumbermoundCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pLand = pAction->GetAssociatedCard();
	if (pLand && pLand->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pLand, pAction->GetController());
	CTokenCreationModifier(GetGame(), TROLL_WARRIOR_A_TOKEN_NAME, TROLL_WARRIOR_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CGreatHallOfStarnheimCard::CGreatHallOfStarnheimCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Great Hall of Starnheim"), nID)
{
	// This land enters tapped. {T}: Add {B}.
	SetIntoPlayTapped();
	AddTapManaAbility(this, BLACK_MANA_TEXT);

	// {W}{W}{B}, {T}, Sacrifice this land and a creature you control: Create a 4/4 white Angel Warrior creature token with flying
	// and vigilance. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, WHITE_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetAbilityText(_T("Create a 4/4 white Angel Warrior creature token with flying and vigilance. Activates"));
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGreatHallOfStarnheimCard::BeforeAngel));
	AddAbility(cpAbility.GetPointer());
}

bool CGreatHallOfStarnheimCard::BeforeAngel(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), ANGEL_WARRIOR_A_TOKEN_NAME, ANGEL_WARRIOR_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CImmersturmSkullcairnCard::CImmersturmSkullcairnCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Immersturm Skullcairn"), nID)
{
	// This land enters tapped. {T}: Add {B}.
	SetIntoPlayTapped();
	AddTapManaAbility(this, BLACK_MANA_TEXT);

	// {1}{B}{R}{R}, {T}, Sacrifice this land: It deals 3 damage to target player. That player discards a card. Activate only as a
	// sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") BLACK_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT,
			new FalseCardComparer, TRUE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CImmersturmSkullcairnCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CImmersturmSkullcairnCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	CLifeModifier(Life(-3), this, PreventableType::Preventable, DamageType::AbilityDamage | DamageType::NonCombatDamage).ApplyTo(pPlayer);
	DiscardCards(GetGame(), pPlayer, 1);
	return false;
}

//____________________________________________________________________________
//
CLittjaraMirrorlakeCard::CLittjaraMirrorlakeCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Littjara Mirrorlake"), nID)
{
	// This land enters tapped. {T}: Add {U}.
	SetIntoPlayTapped();
	AddTapManaAbility(this, BLUE_MANA_TEXT);

	// {2}{G}{G}{U}, {T}, Sacrifice this land: Create a token that's a copy of target creature you control, except it enters with an
	// additional +1/+1 counter on it. Activate only as a sorcery. (as Quasiduplicate; the counter is put after it enters)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT,
			new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLittjaraMirrorlakeCard::BeforeCopy));
	AddAbility(cpAbility.GetPointer());
}

bool CLittjaraMirrorlakeCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCreature = pAction->GetAssociatedCard();
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCountedCardContainer tokens;
	CCardCopyModifier(GetGame(), pCreature, NULL, NULL, &tokens).ApplyTo(pCreature);
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(tokens.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CPortOfKarfellCard::CPortOfKarfellCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Port of Karfell"), nID)
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// This land enters tapped. {T}: Add {U}.
	SetIntoPlayTapped();
	AddTapManaAbility(this, BLUE_MANA_TEXT);

	// {3}{U}{B}{B}, {T}, Sacrifice this land: Mill four cards, then return a creature card from your graveyard to the battlefield
	// tapped.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLUE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Mill four cards, then return a creature card from your graveyard to the battlefield tapped. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPortOfKarfellCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CPortOfKarfellCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 4);

	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	if (m_CreatureCardFilter.CountIncluded(pGraveyard->GetCardContainer()) == 0)
		return true;

	// The creature that enters is the one that wasn't on the battlefield before (to tap it)
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::set<CCard*> before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.insert(pBattlefield->GetAt(i));

	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &m_CreatureCardFilter, ZoneId::Battlefield, MoveType::Others);

	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (before.find(pBattlefield->GetAt(i)) == before.end())
			CCardOrientationModifier(TRUE).ApplyTo(pBattlefield->GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CShimmerdriftValeCard::CShimmerdriftValeCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Shimmerdrift Vale"), nID, CardType::NonbasicLand | CardType::Snow)
	, m_ColorSelection(pGame, CSelectionSupport::SelectionCallback(this, &CShimmerdriftValeCard::OnColorSelected))
	, m_nColor(-1)
{
	// This land enters tapped.
	SetIntoPlayTapped();

	// As this land enters, choose a color.
	// Partial: the color is chosen by a triggered ability right after it enters.
	AddEnterTrigger(this, &CShimmerdriftValeCard::BeforeChoose);

	// {T}: Add one mana of the chosen color. (one mana ability for each color, playable only with that color chosen)
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	BOOL (CShimmerdriftValeCard::*conditions[])(BOOL) = { &CShimmerdriftValeCard::IsWhite, &CShimmerdriftValeCard::IsBlue,
		&CShimmerdriftValeCard::IsBlack, &CShimmerdriftValeCard::IsRed, &CShimmerdriftValeCard::IsGreen };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), conditions[i]);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CShimmerdriftValeCard::BeforeChoose(CAbilityAction* pAction)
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

void CShimmerdriftValeCard::OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_nColor = (int)it->dwContext;
}

//____________________________________________________________________________
//
CSkemfarElderhallCard::CSkemfarElderhallCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Skemfar Elderhall"), nID)
{
	// This land enters tapped. {T}: Add {G}.
	SetIntoPlayTapped();
	AddTapManaAbility(this, GREEN_MANA_TEXT);

	// {2}{B}{B}{G}, {T}, Sacrifice this land: Up to one target creature you don't control gets -2/-2 until end of turn. Create two
	// 1/1 green Elf Warrior creature tokens. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetSubjectCount(0, 1);
	cpAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkemfarElderhallCard::BeforeShrink));
	AddAbility(cpAbility.GetPointer());
}

bool CSkemfarElderhallCard::BeforeShrink(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCardTargets(pAction, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(creatures.GetAt(i), -2, -2);
	CTokenCreationModifier(GetGame(), ELF_WARRIOR_D_TOKEN_NAME, ELF_WARRIOR_D_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CSurtlandFrostpyreCard::CSurtlandFrostpyreCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Surtland Frostpyre"), nID)
{
	// This land enters tapped. {T}: Add {R}.
	SetIntoPlayTapped();
	AddTapManaAbility(this, RED_MANA_TEXT);

	// {2}{U}{U}{R}, {T}, Sacrifice this land: Scry 2. This land deals 2 damage to each creature. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Scry 2. This land deals 2 damage to each creature. Activates"));
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSurtlandFrostpyreCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CSurtlandFrostpyreCard::BeforeDamage(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	DamageEachCreature(this, 2, FALSE);
	return true;
}

//____________________________________________________________________________
//
CTheWorldTreeCard::CTheWorldTreeCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("The World Tree"), nID)
	, m_GodFilter(_T("a God card"), _T("God cards"), new CreatureTypeComparer(CREATURE_TYPE(God), false))
{
	// This land enters tapped. {T}: Add {G}.
	SetIntoPlayTapped();
	AddTapManaAbility(this, GREEN_MANA_TEXT);

	// As long as you control six or more lands, lands you control have "{T}: Add one mana of any color." (as Dryad of the
	// Ilysian Grove: five mana abilities for the lands)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CardTypeComparer(CardType::_Land, false),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(6);
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CTheWorldTreeCard::CreateWhiteAbility)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CTheWorldTreeCard::CreateBlueAbility)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CTheWorldTreeCard::CreateBlackAbility)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CTheWorldTreeCard::CreateRedAbility)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CTheWorldTreeCard::CreateGreenAbility)));
		AddAbility(cpAbility.GetPointer());
	}

	// {W}{W}{U}{U}{B}{B}{R}{R}{G}{G}, {T}, Sacrifice this land: Search your library for any number of God cards, put them onto the
	// battlefield, then shuffle.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				WHITE_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT
				RED_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("Search your library for any number of God cards and put them onto the battlefield. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheWorldTreeCard::BeforeSearch));
		AddAbility(cpAbility.GetPointer());
	}
}

counted_ptr<CAbility> CTheWorldTreeCard::CreateWhiteAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, WHITE_MANA_TEXT);
}

counted_ptr<CAbility> CTheWorldTreeCard::CreateBlueAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLUE_MANA_TEXT);
}

counted_ptr<CAbility> CTheWorldTreeCard::CreateBlackAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLACK_MANA_TEXT);
}

counted_ptr<CAbility> CTheWorldTreeCard::CreateRedAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, RED_MANA_TEXT);
}

counted_ptr<CAbility> CTheWorldTreeCard::CreateGreenAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, GREEN_MANA_TEXT);
}

bool CTheWorldTreeCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 60, &m_GodFilter, FALSE);
	return true;
}

//____________________________________________________________________________
//
CTyriteSanctumCard::CTyriteSanctumCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Tyrite Sanctum"), nID)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {2}, {T}: Target legendary creature becomes a God in addition to its other types. Put a +1/+1 counter on it.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"),
				new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Legendary, false)), FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTyriteSanctumCard::BeforeGod));
		AddAbility(cpAbility.GetPointer());
	}

	// {4}, {T}, Sacrifice this land: Put an indestructible counter on target God.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("4"), new CreatureTypeComparer(CREATURE_TYPE(God), false), FALSE));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTyriteSanctumCard::BeforeIndestructible));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTyriteSanctumCard::BeforeGod(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCreatureTypeModifier(SingleCreatureType::God, TRUE).ApplyTo(pCreature);
	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCreature);
	return false;
}

bool CTyriteSanctumCard::BeforeIndestructible(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(INDESTRUCTIBLE_COUNTER, +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
#define SPIRIT_S_TOKEN_NAME			_T("Spirit (S)")
#define SPIRIT_S_TOKEN_ID			55076
#define TYVAR_KELL_EMBLEM_NAME		_T("Tyvar Kell Emblem")
#define TYVAR_KELL_EMBLEM_ID		61170

//____________________________________________________________________________
//
CKayaTheInexorableCard::CKayaTheInexorableCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Kaya the Inexorable"), nID,
		_T("3") WHITE_MANA_TEXT BLACK_MANA_TEXT, PlaneswalkerType::Kaya, 5)
{
	// +1: Put a ghostform counter on up to one target nontoken creature. It gains "When this creature dies or is put into exile,
	// return it to its owner's hand and create a 1/1 white Spirit creature token with flying."
	// Partial: the creature's ability is a trigger of Kaya (it works while Kaya is on the battlefield).
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, +1,
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CardTypeComparer(CardType::Token, false))), FALSE,
		Characteristic::Positive, &CKayaTheInexorableCard::BeforeGhostform);
	pAbility->GetTargeting()->SetSubjectCount(0, 1);

	ZoneId toZones[] = { ZoneId::Graveyard, ZoneId::Exile };
	for (int i = 0; i < 2; ++i)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, toZones[i]));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKayaTheInexorableCard::SetGhostformContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKayaTheInexorableCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}

	// -3: Exile target nonland permanent.
	AddTargetLoyaltyAbility(this, -3, new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE,
		Characteristic::Negative, &CKayaTheInexorableCard::BeforeExile);

	// -7: You get an emblem with "At the beginning of your upkeep, you may cast a legendary spell from your hand, from your
	// graveyard, or from among cards you own in exile without paying its mana cost."
	// Not implemented: the engine can't cast spells without paying their mana cost.
}

bool CKayaTheInexorableCard::BeforeGhostform(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier(_T("ghostform counter"), +1).ApplyTo(pCard);
		m_Ghostform.insert(pCard);
	}
	return false;
}

bool CKayaTheInexorableCard::SetGhostformContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	std::set<CCard*>::iterator it = m_Ghostform.find(pCard);
	if (it == m_Ghostform.end())
		return false;
	m_Ghostform.erase(it);
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CKayaTheInexorableCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)(DWORD)GetTriggerValue1(pAction);
	if (pCard && (pCard->GetZoneId() == ZoneId::Graveyard || pCard->GetZoneId() == ZoneId::Exile))
		CMoveCardModifier(pCard->GetZoneId(), ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CTokenCreationModifier(GetGame(), SPIRIT_S_TOKEN_NAME, SPIRIT_S_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CKayaTheInexorableCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CNikoArisCard::CNikoArisCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Niko Aris"), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, PlaneswalkerType::Niko, 3)
	, m_nX(0)
	, m_pUnblockable(NULL)
	, m_nUnblockableTurn(-1)
{
	// {X}{W}{U}{U}: the main spell can't be cast; a spell with {X} remembers X (as Worldsoul Colossus)
	AddPlayableIf(this, GetSpells().GetAt(0), &CNikoArisCard::Never);
	{
		counted_ptr<CGenericSpell> cpSpell(
			::CreateObject<CGenericSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), WHITE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT));
		cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNikoArisCard::BeforeResolution));
		AddSpell(cpSpell.GetPointer());
	}

	// When Niko Aris enters, create X Shard tokens. (X in nValue1)
	AddEnterIfTrigger(this, &CNikoArisCard::SetEnterContext, &CNikoArisCard::BeforeShards);

	// +1: Up to one target creature you control can't be blocked this turn. Whenever that creature deals damage this turn, return
	// it to its owner's hand.
	// Partial: the return is a trigger of Niko (it works while Niko is on the battlefield).
	{
		CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, +1, new AnyCreatureComparer, FALSE,
			Characteristic::Positive, &CNikoArisCard::BeforeUnblockable);
		pAbility->GetTargeting()->SetSubjectCount(0, 1);
		pAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNikoArisCard::SetPlayerDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNikoArisCard::BeforeBounce));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::CreatureEventCallback, &CWhenDamageDealt::SetCreatureEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNikoArisCard::SetCreatureDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNikoArisCard::BeforeBounce));
		AddAbility(cpAbility.GetPointer());
	}

	// -1: Niko Aris deals 2 damage to target tapped creature for each card you've drawn this turn.
	AddTargetLoyaltyAbility(this, -1, new AndCardComparer(new AnyCreatureComparer, new TappedComparer), FALSE,
		Characteristic::Negative, &CNikoArisCard::BeforeDamage);

	// -1: Create a Shard token.
	AddLoyaltyAbility(this, -1, _T("-1: Create a Shard token. Activates"), &CNikoArisCard::BeforeShard);
}

bool CNikoArisCard::BeforeResolution(CAbilityAction* pAction)
{
	m_nX = GetX(pAction);
	return true;
}

bool CNikoArisCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	int nX = (moveType == MoveType::Cast) ? m_nX : 0;
	const_cast<CNikoArisCard*>(this)->m_nX = 0;
	triggerContext.nValue1 = (DWORD)nX;
	return nX > 0;
}

bool CNikoArisCard::BeforeShards(CAbilityAction* pAction)
{
	int nX = GetTriggerValue1(pAction);
	if (nX > 0)
		CTokenCreationModifier(GetGame(), SHARD_TOKEN_NAME, SHARD_TOKEN_ID, nX).ApplyTo(pAction->GetController());
	return true;
}

bool CNikoArisCard::BeforeUnblockable(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(pCard, 0, 0, CreatureKeyword::Unblockable);
		m_pUnblockable = pCard;
		m_nUnblockableTurn = GetGame()->GetGameTurnNumber();
	}
	return false;
}

bool CNikoArisCard::SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	return pFromCard && pFromCard == m_pUnblockable && m_nUnblockableTurn == GetGame()->GetGameTurnNumber();
}

bool CNikoArisCard::SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	return pFromCard && pFromCard == m_pUnblockable && m_nUnblockableTurn == GetGame()->GetGameTurnNumber();
}

bool CNikoArisCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = m_pUnblockable;
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	m_pUnblockable = NULL;
	return true;
}

bool CNikoArisCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nDamage = 2 * pAction->GetController()->GetTurnDrawCount();
	if (pCard && nDamage > 0)
		DealDamageToCreature(this, pCard, nDamage);
	return false;
}

bool CNikoArisCard::BeforeShard(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), SHARD_TOKEN_NAME, SHARD_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTyvarKellCard::CTyvarKellCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Tyvar Kell"), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, PlaneswalkerType::Tyvar, 3)
{
	// Elves you control have "{T}: Add {B}." (as Dryad of the Ilysian Grove)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Elf), false),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CTyvarKellCard::CreateManaAbility)));
		AddAbility(cpAbility.GetPointer());
	}

	// +1: Put a +1/+1 counter on up to one target Elf. Untap it. It gains deathtouch until end of turn.
	{
		CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, +1, new CreatureTypeComparer(CREATURE_TYPE(Elf), false),
			FALSE, Characteristic::Positive, &CTyvarKellCard::BeforeCounter);
		pAbility->GetTargeting()->SetSubjectCount(0, 1);
	}

	// 0: Create a 1/1 green Elf Warrior creature token.
	AddLoyaltyAbility(this, 0, _T("0: Create a 1/1 green Elf Warrior creature token. Activates"), &CTyvarKellCard::BeforeToken);

	// -6: You get an emblem with "Whenever you cast an Elf spell, it gains haste until end of turn and you draw two cards."
	AddEmblemLoyaltyAbility(this, -6, TYVAR_KELL_EMBLEM_NAME, TYVAR_KELL_EMBLEM_ID,
		_T("-6: You get an emblem with \"Whenever you cast an Elf spell, you draw two cards.\" Activates"));
}

counted_ptr<CAbility> CTyvarKellCard::CreateManaAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLACK_MANA_TEXT);
}

bool CTyvarKellCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	CCardOrientationModifier(FALSE).ApplyTo(pCard);
	GainCardKeyword(pCard, CardKeyword::Deathtouch);
	return false;
}

bool CTyvarKellCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), ELF_WARRIOR_D_TOKEN_NAME, ELF_WARRIOR_D_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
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

CRuneOfFlightCard::CRuneOfFlightCard(CGame* pGame, UINT nID)
	: CRuneBase(pGame, _T("Rune of Flight"), nID, _T("1") BLUE_MANA_TEXT, 0, 0, CreatureKeyword::Flying, CardKeyword::Null)
{
}

CRuneOfMightCard::CRuneOfMightCard(CGame* pGame, UINT nID)
	: CRuneBase(pGame, _T("Rune of Might"), nID, _T("1") GREEN_MANA_TEXT, 1, 1, CreatureKeyword::Trample, CardKeyword::Null)
{
}

CRuneOfMortalityCard::CRuneOfMortalityCard(CGame* pGame, UINT nID)
	: CRuneBase(pGame, _T("Rune of Mortality"), nID, _T("1") BLACK_MANA_TEXT, 0, 0, CreatureKeyword::Null, CardKeyword::Deathtouch)
{
}

CRuneOfSpeedCard::CRuneOfSpeedCard(CGame* pGame, UINT nID)
	: CRuneBase(pGame, _T("Rune of Speed"), nID, _T("1") RED_MANA_TEXT, 1, 0, CreatureKeyword::Haste, CardKeyword::Null)
{
}

CRuneOfSustenanceCard::CRuneOfSustenanceCard(CGame* pGame, UINT nID)
	: CRuneBase(pGame, _T("Rune of Sustenance"), nID, _T("1") WHITE_MANA_TEXT, 0, 0, CreatureKeyword::Null, CardKeyword::Lifelink)
{
}

//____________________________________________________________________________
//
CArachnoformCard::CArachnoformCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Arachnoform"), nID,
		_T("1") GREEN_MANA_TEXT, Power(+2), Life(+2), CreatureKeyword::Reach)
{
	// Enchanted creature gets +2/+2, has reach, and is every creature type.
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Changeling);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
}

//____________________________________________________________________________
//
CBindTheMonsterCard::CBindTheMonsterCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Bind the Monster"), nID,
		BLUE_MANA_TEXT, Power(+0), Life(+0), CreatureKeyword::Null)
{
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// Enchanted creature doesn't untap during its controller's untap step.
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);

	// When this Aura enters, tap enchanted creature. It deals damage to you equal to its power.
	AddEnterTrigger(this, &CBindTheMonsterCard::BeforeTap);
}

bool CBindTheMonsterCard::BeforeTap(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetEnchantedOn());
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return true;

	CCardOrientationModifier(TRUE).ApplyTo(pCreature);
	int nPower = (int)pCreature->GetPower();
	if (nPower > 0)
		CLifeModifier(Life(-nPower), pCreature, PreventableType::Preventable,
			DamageType::AbilityDamage | DamageType::NonCombatDamage).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBoundInGoldCard::CBoundInGoldCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Bound in Gold"), nID,
		_T("2") WHITE_MANA_TEXT, Power(+0), Life(+0), CreatureKeyword::CantAttack | CreatureKeyword::CantBlock)
	, m_CardFilter(_T("enchanted by this"), _T("enchanted by this"), new EnchantedByComparer(this))
{
	// Enchant permanent. Enchanted permanent can't attack, block, or crew Vehicles, and its activated abilities can't be
	// activated unless they're mana abilities. (as Nahiri's Binding in Zendikar Rising)
	// Partial: it can enchant only creatures; it can crew Vehicles, and its mana abilities can't be activated either.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	CCantActivateAbilitiesModifier* pModifier = new CCantActivateAbilitiesModifier(GetGame(), &m_CardFilter);
	m_pChgPwrTghAttrEnchant->GetCreatureKeywordMod().LinkCardModifier(pModifier);
}

//____________________________________________________________________________
//
CGiantsGraspCard::CGiantsGraspCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Giant's Grasp"), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(+0), Life(+0), CreatureKeyword::Null)
	, m_pStolen(NULL)
{
	// Enchant Giant you control
	m_pChgPwrTghAttrEnchant->GetTargeting()->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Giant), false));
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetIncludeControllerCardsOnly();

	// When this Aura enters, gain control of target nonland permanent for as long as this Aura remains on the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGiantsGraspCard::BeforeSteal, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();

	// (the control goes back when the Aura leaves the battlefield)
	AddLeaveTrigger(this, &CGiantsGraspCard::BeforeReturn);
}

bool CGiantsGraspCard::BeforeSteal(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield)
		return false;
	CGainControlModifier(GetGame(), this).ApplyTo(pCard);
	m_pStolen = pCard;
	return false;
}

bool CGiantsGraspCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = m_pStolen;
	m_pStolen = NULL;
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CGainControlModifier(GetGame(), this, true).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CGlitteringFrostCard::CGlitteringFrostCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Glittering Frost"), CardType::EnchantLand | CardType::Snow, nID)
{
	// Enchant land. Whenever enchanted land is tapped for mana, its controller adds an additional one mana of any color.
	// (as Fertile Ground in Eighth Edition and Gift of Paradise in M19)
	// Partial: the enchanted land isn't snow.
	counted_ptr<CAbilityEnchant> cpSpell(
		::CreateObject<CAbilityEnchant>(this,
			_T("2") GREEN_MANA_TEXT,
			new CardTypeComparer(CardType::_Land, false),
			CAbilityEnchant::CreateAbilityCallback(this, &CGlitteringFrostCard::CreateEnchantAbility),
			CAbilityEnchant::AdditionType::ToEnchantCard));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddSpell(cpSpell.GetPointer());
}

counted_ptr<CAbility> CGlitteringFrostCard::CreateEnchantAbility(CCard* pEnchantedCard, CCard* pEnchantCard, ContextValue_& contextValue)
{
	typedef
		TTriggeredAbility< CTriggeredProdManaAbility, CWhenSelfTappedForMana > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pEnchantCard, pEnchantedCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetTriggerToPlayerOption(TriggerToPlayerOption::TriggerToParameter1);
	cpAbility->SetSkipStack(TRUE);

	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CMistsOfLittjaraCard::CMistsOfLittjaraCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Mists of Littjara"), nID,
		_T("1") BLUE_MANA_TEXT, Power(-3), Life(+0), CreatureKeyword::Null)
{
	// Flash. Enchant creature or Vehicle. Enchanted creature gets -3/-0.
	// Partial: it can enchant only creatures.
	GetCardKeyword()->AddFlash(FALSE);
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
}

//____________________________________________________________________________
//
CSpectralSteelCard::CSpectralSteelCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Spectral Steel"), nID,
		_T("1") WHITE_MANA_TEXT, Power(+2), Life(+2), CreatureKeyword::Null)
	, m_ThisCardFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	// {1}{W}, Exile this card from your graveyard: Return another target Aura or Equipment card from your graveyard to your hand.
	// (exiling itself from the graveyard as the Embalm of Amonkhet)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") WHITE_MANA_TEXT,
			new AndCardComparer(new CardTypeComparer(CardType::_Aura | CardType::Equipment, false),
				new NegateCardComparer(new SpecificCardComparer(this))), FALSE));
	cpAbility->SetGraveyardOnly();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_ThisCardFilter);
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpectralSteelCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CSpectralSteelCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CValorOfTheWorthyCard::CValorOfTheWorthyCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Valor of the Worthy"), nID,
		WHITE_MANA_TEXT, Power(+1), Life(+1), CreatureKeyword::Null)
{
	// When enchanted creature leaves the battlefield, create a 1/1 white Spirit creature token with flying. (as Infernal Scarring)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::_AllZones));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CValorOfTheWorthyCard::SetLeaveContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CValorOfTheWorthyCard::BeforeSpirit));
	AddAbility(cpAbility.GetPointer());
}

bool CValorOfTheWorthyCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard != this && pCard == GetEnchantedOn();
}

bool CValorOfTheWorthyCard::BeforeSpirit(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), SPIRIT_S_TOKEN_NAME, SPIRIT_S_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CWithercrownCard::CWithercrownCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Withercrown"), nID,
		_T("1") BLACK_MANA_TEXT, Power(+0), Life(+0), CreatureKeyword::Null)
	, m_ChoiceSelection(pGame, CSelectionSupport::SelectionCallback(this, &CWithercrownCard::OnChoiceSelected))
{
	// Enchanted creature has base power 0 and has "At the beginning of your upkeep, you lose 1 life unless you sacrifice this
	// creature." (the upkeep ability is a trigger of the Aura, in the upkeep of the creature's controller)
	// Partial: the base power isn't changed.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWithercrownCard::SetUpkeepContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWithercrownCard::BeforeChoice));
	AddAbility(cpAbility.GetPointer());
}

bool CWithercrownCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCard* pCreature = GetEnchantedOn();
	return pCreature && pCreature->GetController() == GetGame()->GetActivePlayer();
}

bool CWithercrownCard::BeforeChoice(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return true;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.cpAssociatedCard = pCreature;
		entry.strText.Format(_T("Sacrifice %s"), pCreature->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Lose 1 life");
		entries.push_back(entry);
	}
	m_ChoiceSelection.AddSelectionRequest(entries, 1, 1, NULL, pCreature->GetController(), (DWORD)pCreature);
	return true;
}

void CWithercrownCard::OnChoiceSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCreature = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1 && pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(pCreature);
		else
			LoseLife(this, pSelectionPlayer, 1);
	}
}

//____________________________________________________________________________
//
CDoggedPursuitCard::CDoggedPursuitCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dogged Pursuit"), CardType::GlobalEnchantment, nID,
		_T("3") BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of your end step, each opponent loses 1 life and you gain 1 life.
	AddStepTrigger<CDoggedPursuitCard>(this, NodeId::EndStep, false, NULL, &CDoggedPursuitCard::BeforeDrain);
}

bool CDoggedPursuitCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

//____________________________________________________________________________
//
CPathToTheWorldTreeCard::CPathToTheWorldTreeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Path to the World Tree"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, search your library for a basic land card, reveal it, put it into your hand, then shuffle.
	AddEnterTrigger(this, &CPathToTheWorldTreeCard::BeforeSearch);

	// {2}{W}{U}{B}{R}{G}, Sacrifice this enchantment: You gain 2 life and draw two cards. Target opponent loses 2 life. This
	// enchantment deals 2 damage to up to one target creature. You create a 2/2 green Bear creature token.
	// (the opponent is each opponent)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetSubjectCount(0, 1);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPathToTheWorldTreeCard::BeforeResolution));
	AddAbility(cpAbility.GetPointer());
}

bool CPathToTheWorldTreeCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

bool CPathToTheWorldTreeCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	GainLife(this, pController, 2);
	DrawCards(GetGame(), pController, 2);
	DrainOpponents(this, pController, 2, FALSE);

	CCountedCardContainer creatures;
	GetCardTargets(pAction, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreature(this, creatures.GetAt(i), 2);

	CTokenCreationModifier(GetGame(), BEAR_D_TOKEN_NAME, BEAR_D_TOKEN_ID, 1).ApplyTo(pController);
	return false;
}

//____________________________________________________________________________
//
CRallyTheRanksCard::CRallyTheRanksCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Rally the Ranks"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_TypeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CRallyTheRanksCard::OnTypeSelected))
	, m_SelectedType(SingleCreatureType::Null)
{
	// As this enchantment enters, choose a creature type. Creatures you control of the chosen type get +1/+1.
	// (the bonus is added when the type is chosen, as Icon of Ancestry in M20)
}

void CRallyTheRanksCard::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType,
	CardPlacement cardPlacement, BOOL can_dredge)
{
	bool bBattlefield = (GetZoneId() == ZoneId::Battlefield) || (GetZoneId() == ZoneId::_PhasedOut);

	if (!bBattlefield && pToZone->GetZoneId() == ZoneId::Battlefield)
	{
		m_SelectedType = SingleCreatureType::Null;

		// The computer chooses among the types of its creatures; a human, among all the types
		BOOL bComputer = m_pGame->IsThinking() || GetController()->IsComputer();
		CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
		std::vector<SelectionEntry> entries;
		for (int i = 1; i < SingleCreatureType::_SingleTypeCount; ++i)
		{
			SingleCreatureType::Enum creatureType = (SingleCreatureType::Enum)i;

			BOOL bAdd = !bComputer;
			for (int k = 0; k < pBattlefield->GetSize() && !bAdd; ++k)
			{
				CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(k));
				if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->GetCreatureType().HasType(creatureType))
					bAdd = TRUE;
			}

			if (bAdd)
			{
				SelectionEntry entry;
				entry.dwContext = creatureType;
				entry.strText.Format(_T("select %s for %s"), SingleCreatureType(creatureType).ToString(), GetCardName(TRUE));
				entries.push_back(entry);
			}
		}

		if (!entries.empty())
			m_TypeSelection.AddSelectionRequest(entries, 1, 1, NULL, GetController());
	}

	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);

	if (bBattlefield && pToZone->GetZoneId() != ZoneId::Battlefield)
	{
		for (int i = 0; i < GetAbilities().GetSize(); ++i)
		{
			CPwrTghAttrEnchantment* pEnchantment = dynamic_cast<CPwrTghAttrEnchantment*>(GetAbilities().GetAt(i).GetPointer());
			if (pEnchantment)
				pEnchantment->EndEnchantment();
		}

		CCardAbilityModifier pBonus = CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CRallyTheRanksCard::CreateBonusAbility));
		pBonus.RemoveFrom(this);
	}
}

void CRallyTheRanksCard::OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			m_SelectedType = SingleCreatureType((SingleCreatureType::Enum)it->dwContext);

			CCardAbilityModifier pBonus = CCardAbilityModifier(
				CCardAbilityModifier::CreateAbilityCallback(this, &CRallyTheRanksCard::CreateBonusAbility));
			pBonus.ApplyTo(this);

			for (int i = 0; i < GetAbilities().GetSize(); ++i)
			{
				CPwrTghAttrEnchantment* pEnchantment = dynamic_cast<CPwrTghAttrEnchantment*>(GetAbilities().GetAt(i).GetPointer());
				if (pEnchantment)
					pEnchantment->StartEnchantment();
			}
			break;
		}
}

counted_ptr<CAbility> CRallyTheRanksCard::CreateBonusAbility(CCard* pCard)
{
	// Creatures you control of the chosen type get +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AnyCreatureComparer,
			Power(+1), Life(+1)));

	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetEnchantmentCardFilter().AddComparer(new CreatureTypeComparer(m_SelectedType, false));
	cpAbility->SetAbilityName(_T("Rally the Ranks boost"));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CRampageOfTheValkyriesCard::CRampageOfTheValkyriesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Rampage of the Valkyries"), CardType::GlobalEnchantment, nID,
		_T("3") WHITE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, create a 4/4 white Angel creature token with flying and vigilance.
	AddEnterTrigger(this, &CRampageOfTheValkyriesCard::BeforeAngel);

	// Whenever an Angel you control dies, each other player sacrifices a creature of their choice.
	AddAnotherCreatureDiesTrigger(this, &CRampageOfTheValkyriesCard::SetAngelDiesContext, &CRampageOfTheValkyriesCard::BeforeSacrifice);
}

bool CRampageOfTheValkyriesCard::BeforeAngel(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), ANGEL_M_TOKEN_NAME, ANGEL_M_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CRampageOfTheValkyriesCard::SetAngelDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && CreatureTypeComparer(CREATURE_TYPE(Angel), false)(pCard);
}

bool CRampageOfTheValkyriesCard::BeforeSacrifice(CAbilityAction* pAction)
{
	EachOpponentSacrifices(GetGame(), pAction->GetController(), CCardFilter::GetFilter(_T("creatures")));
	return true;
}

//____________________________________________________________________________
//
CArniSlaysTheTrollCard::CArniSlaysTheTrollCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Arni Slays the Troll"), CardType::GlobalEnchantment, nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Target creature you control fights up to one target creature you don't control.
	// Partial: the target is the creature you don't control; your creature with the greatest power fights it.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(1, CAbility::ResolutionStartedCallback(this, &CArniSlaysTheTrollCard::BeforeChapter1),
			Characteristic::Negative);
		pTargeting->SetSubjectCount(0, 1);
		pTargeting->SetIncludeNonControllerCardsOnly();
	}

	// II - Add {R}. Put two +1/+1 counters on up to one target creature you control.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(2, CAbility::ResolutionStartedCallback(this, &CArniSlaysTheTrollCard::BeforeChapter2),
			Characteristic::Positive);
		pTargeting->SetSubjectCount(0, 1);
		pTargeting->SetIncludeControllerCardsOnly();
	}

	// III - You gain life equal to the greatest power among creatures you control.
	SAGA_CHAPTER(3, CArniSlaysTheTrollCard, BeforeChapter3);
}

bool CArniSlaysTheTrollCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	CCreatureCard* pBest = NULL;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && (!pBest || (int)pCreature->GetPower() > (int)pBest->GetPower()))
			pBest = pCreature;
	}
	if (pBest)
		Fight(pBest, pTarget);
	return false;
}

bool CArniSlaysTheTrollCard::BeforeChapter2(CAbilityAction* pAction)
{
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT)).ApplyTo(pAction->GetController());
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pCard);
	return false;
}

bool CArniSlaysTheTrollCard::BeforeChapter3(CAbilityAction* pAction)
{
	int nPower = GreatestPower(GetGame(), pAction->GetController());
	if (nPower > 0)
		GainLife(this, pAction->GetController(), nPower);
	return true;
}

//____________________________________________________________________________
//
CAscentOfTheWorthyCard::CAscentOfTheWorthyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ascent of the Worthy"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I, II - Choose a creature you control. Until your next turn, all damage that would be dealt to creatures you control is
	// dealt to that creature instead.
	// Not implemented: the engine has no damage redirection.

	// III - Return target creature card from your graveyard to the battlefield with a flying counter on it. That creature is an
	// Angel Warrior in addition to its other types.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(3, CAbility::ResolutionStartedCallback(this, &CAscentOfTheWorthyCard::BeforeChapter3),
		Characteristic::Positive);
	SetGraveyardCreatureTarget(pTargeting);
}

bool CAscentOfTheWorthyCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier(FLYING_COUNTER, +1).ApplyTo(pCreature);
		CCreatureTypeModifier(SingleCreatureType::Angel, TRUE).ApplyTo(pCreature);
		CCreatureTypeModifier(SingleCreatureType::Warrior, TRUE).ApplyTo(pCreature);
	}
	return false;
}

//____________________________________________________________________________
//
CBattleForBretagardCard::CBattleForBretagardCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Battle for Bretagard"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Create a 1/1 white Human Warrior creature token.
	SAGA_CHAPTER(1, CBattleForBretagardCard, BeforeChapter1);
	// II - Create a 1/1 green Elf Warrior creature token.
	SAGA_CHAPTER(2, CBattleForBretagardCard, BeforeChapter2);
	// III - Choose any number of artifact tokens and/or creature tokens you control with different names. For each of them,
	// create a token that's a copy of it.
	// Partial: it copies one token of each name (it doesn't choose).
	SAGA_CHAPTER(3, CBattleForBretagardCard, BeforeChapter3);
}

bool CBattleForBretagardCard::BeforeChapter1(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_WARRIOR_B_TOKEN_NAME, HUMAN_WARRIOR_B_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CBattleForBretagardCard::BeforeChapter2(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), ELF_WARRIOR_D_TOKEN_NAME, ELF_WARRIOR_D_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CBattleForBretagardCard::BeforeChapter3(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<CCard*> tokens;
	std::set<CString> names;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!CardTypeComparer(CardType::Token, false)(pCard))
			continue;
		if (!CardTypeComparer(CardType::Artifact | CardType::Creature, false)(pCard))
			continue;
		CString strName = pCard->GetPrintedCardName();
		if (names.find(strName) != names.end())
			continue;
		names.insert(strName);
		tokens.push_back(pCard);
	}
	for (size_t i = 0; i < tokens.size(); ++i)
		if (tokens[i]->GetZoneId() == ZoneId::Battlefield)
			CCardCopyModifier(GetGame(), tokens[i]).ApplyTo(tokens[i]);
	return true;
}

//____________________________________________________________________________
//
CBattleOfFrostAndFireCard::CBattleOfFrostAndFireCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Battle of Frost and Fire"), CardType::GlobalEnchantment, nID,
		_T("3") BLUE_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_nTurn(-1)
{
	// I - This Saga deals 4 damage to each non-Giant creature and each planeswalker.
	SAGA_CHAPTER(1, CBattleOfFrostAndFireCard, BeforeChapter1);
	// II - Scry 3.
	SAGA_CHAPTER(2, CBattleOfFrostAndFireCard, BeforeChapter2);
	// III - Whenever you cast a spell with mana value 5 or greater this turn, draw two cards, then discard a card.
	// (the Saga is sacrificed after this chapter: a trigger that listens from any zone and works from the graveyard during the
	// turn the chapter resolved, as the emblems of Effects)
	SAGA_CHAPTER(3, CBattleOfFrostAndFireCard, BeforeChapter3);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCastAny > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new ConvertedManaCostComparer<std::greater_equal<int>>(5));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBattleOfFrostAndFireCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBattleOfFrostAndFireCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CBattleOfFrostAndFireCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (CardTypeComparer(CardType::Planeswalker, false)(pCard) ||
				(pCard->GetCardType().IsCreature() && !CreatureTypeComparer(CREATURE_TYPE(Giant), false)(pCard)))
				targets.AddCard(pCard, CardPlacement::Top);
		}
	}
	for (int i = 0; i < targets.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, targets.GetAt(i), 4);
	return true;
}

bool CBattleOfFrostAndFireCard::BeforeChapter2(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 3, this).ApplyTo(pAction->GetController());
	return true;
}

bool CBattleOfFrostAndFireCard::BeforeChapter3(CAbilityAction* pAction)
{
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CBattleOfFrostAndFireCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetZoneId() == ZoneId::Graveyard && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CBattleOfFrostAndFireCard::BeforeLoot(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBindingTheOldGodsCard::CBindingTheOldGodsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Binding the Old Gods"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_ForestFilter(_T("a Forest card"), _T("Forest cards"), new CardTypeComparer(CardType::Forest, false))
{
	// I - Destroy target nonland permanent an opponent controls.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(1, CAbility::ResolutionStartedCallback(this, &CBindingTheOldGodsCard::BeforeChapter1),
			Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
		pTargeting->SetIncludeNonControllerCardsOnly();
	}
	// II - Search your library for a Forest card, put it onto the battlefield tapped, then shuffle.
	SAGA_CHAPTER(2, CBindingTheOldGodsCard, BeforeChapter2);
	// III - Creatures you control gain deathtouch until end of turn.
	SAGA_CHAPTER(3, CBindingTheOldGodsCard, BeforeChapter3);
}

bool CBindingTheOldGodsCard::BeforeChapter1(CAbilityAction* pAction)
{
	DestroyPermanent(pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CBindingTheOldGodsCard::BeforeChapter2(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_ForestFilter, TRUE);
	return true;
}

bool CBindingTheOldGodsCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		GainCardKeyword(creatures.GetAt(i), CardKeyword::Deathtouch);
	return true;
}

//____________________________________________________________________________
//
CFallOfTheImpostorCard::CFallOfTheImpostorCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Fall of the Impostor"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I, II - Put a +1/+1 counter on up to one target creature.
	for (int n = 1; n <= 2; ++n)
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(n, CAbility::ResolutionStartedCallback(this, &CFallOfTheImpostorCard::BeforeCounter),
			Characteristic::Positive);
		pTargeting->SetSubjectCount(0, 1);
	}

	// III - Exile a creature with the greatest power among creatures target opponent controls.
	// Partial: with a tie, the first of those creatures is exiled.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(3, CAbility::ResolutionStartedCallback(this, &CFallOfTheImpostorCard::BeforeChapter3),
		Characteristic::Negative);
	SetPlayerTarget(pTargeting, TRUE);
}

bool CFallOfTheImpostorCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

bool CFallOfTheImpostorCard::BeforeChapter3(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pOpponent, TRUE, creatures);
	CCreatureCard* pBest = NULL;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && (!pBest || (int)pCreature->GetPower() > (int)pBest->GetPower()))
			pBest = pCreature;
	}
	if (pBest)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pBest);
	return false;
}

//____________________________________________________________________________
//
CFirjasRetributionCard::CFirjasRetributionCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Firja's Retribution"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Create a 4/4 white Angel Warrior creature token with flying and vigilance.
	SAGA_CHAPTER(1, CFirjasRetributionCard, BeforeChapter1);
	// II - Until end of turn, Angels you control gain "{T}: Destroy target creature with power less than this creature's power."
	// Not implemented: the engine can't give an activated ability until end of turn.
	// III - Angels you control gain double strike until end of turn.
	SAGA_CHAPTER(3, CFirjasRetributionCard, BeforeChapter3);
}

bool CFirjasRetributionCard::BeforeChapter1(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), ANGEL_WARRIOR_A_TOKEN_NAME, ANGEL_WARRIOR_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CFirjasRetributionCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCountedCardContainer angels;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Angel), angels);
	for (int i = 0; i < angels.GetSize(); ++i)
		PumpCreature(angels.GetAt(i), 0, 0, CreatureKeyword::DoubleStrike);
	return true;
}

//____________________________________________________________________________
//
CForgingTheTyriteSwordCard::CForgingTheTyriteSwordCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Forging the Tyrite Sword"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_SearchFilter(_T("a card named Halvar, God of Battle or an Equipment card"), _T("Halvar, God of Battle or Equipment cards"),
		new OrCardComparer(new CardNameComparer(_T("Halvar, God of Battle")), new CardTypeComparer(CardType::Equipment, false)))
{
	// I, II - Create a Treasure token.
	m_Saga.AddChapter(1, CAbility::ResolutionStartedCallback(this, &CForgingTheTyriteSwordCard::BeforeTreasure));
	m_Saga.AddChapter(2, CAbility::ResolutionStartedCallback(this, &CForgingTheTyriteSwordCard::BeforeTreasure));
	// III - Search your library for a card named Halvar, God of Battle or an Equipment card, reveal it, put it into your hand, then
	// shuffle.
	SAGA_CHAPTER(3, CForgingTheTyriteSwordCard, BeforeChapter3);
}

bool CForgingTheTyriteSwordCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CForgingTheTyriteSwordCard::BeforeChapter3(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_SearchFilter);
	return true;
}

//____________________________________________________________________________
//
CHaraldUnitesTheElvesCard::CHaraldUnitesTheElvesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Harald Unites the Elves"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_ElfFilter(_T("an Elf or Tyvar card"), _T("Elf or Tyvar cards"),
		new OrCardComparer(new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new CreatureTypeComparer(CREATURE_TYPE(Elf), false)),
			new PlaneswalkerTypeComparer(PlaneswalkerType::Tyvar)))
	, m_nTurn(-1)
{
	// I - Mill three cards. You may put an Elf or Tyvar card from your graveyard onto the battlefield.
	SAGA_CHAPTER(1, CHaraldUnitesTheElvesCard, BeforeChapter1);
	// II - Put a +1/+1 counter on each Elf you control.
	SAGA_CHAPTER(2, CHaraldUnitesTheElvesCard, BeforeChapter2);
	// III - Whenever an Elf you control attacks this turn, target creature an opponent controls gets -1/-1 until end of turn.
	// (the Saga is sacrificed after this chapter: a trigger that listens from any zone and works from the graveyard during the
	// turn the chapter resolved, as the emblems of Effects)
	SAGA_CHAPTER(3, CHaraldUnitesTheElvesCard, BeforeChapter3);

	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenAttackedBlockedAny,
								 CWhenAttackedBlockedAny::PlayerEventCallback, &CWhenAttackedBlockedAny::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHaraldUnitesTheElvesCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHaraldUnitesTheElvesCard::BeforeShrink));
	AddAbility(cpAbility.GetPointer());
}

bool CHaraldUnitesTheElvesCard::BeforeChapter1(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 3);
	if (m_ElfFilter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_ElfFilter, ZoneId::Battlefield, MoveType::Others);
	return true;
}

bool CHaraldUnitesTheElvesCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCountedCardContainer elves;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Elf), elves);
	for (int i = 0; i < elves.GetSize(); ++i)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(elves.GetAt(i));
	return true;
}

bool CHaraldUnitesTheElvesCard::BeforeChapter3(CAbilityAction* pAction)
{
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CHaraldUnitesTheElvesCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return GetZoneId() == ZoneId::Graveyard && GetGame()->GetGameTurnNumber() == m_nTurn &&
		pCreature && CreatureTypeComparer(CREATURE_TYPE(Elf), false)(pCreature);
}

bool CHaraldUnitesTheElvesCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -1, -1);
	return false;
}

//____________________________________________________________________________
//
CInvasionOfTheGiantsCard::CInvasionOfTheGiantsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Invasion of the Giants"), CardType::GlobalEnchantment, nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Scry 2.
	SAGA_CHAPTER(1, CInvasionOfTheGiantsCard, BeforeChapter1);
	// II - Draw a card. Then you may reveal a Giant card from your hand. When you do, this Saga deals 2 damage to target opponent
	// or planeswalker.
	// Partial: with a Giant card in your hand, the damage is dealt to the next opponent.
	SAGA_CHAPTER(2, CInvasionOfTheGiantsCard, BeforeChapter2);
	// III - The next Giant spell you cast this turn costs {2} less to cast.
	// Not implemented: the engine can't reduce the cost of only the next spell.
	SAGA_CHAPTER(3, CInvasionOfTheGiantsCard, BeforeChapter3);
}

bool CInvasionOfTheGiantsCard::BeforeChapter1(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CInvasionOfTheGiantsCard::BeforeChapter2(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);

	CCardFilter giants(_T("a Giant card"), _T("Giant cards"), new CreatureTypeComparer(CREATURE_TYPE(Giant), false));
	if (giants.CountIncluded(pController->GetZoneById(ZoneId::Hand)->GetCardContainer()) > 0)
		DealDamageToPlayer(this, GetGame()->GetNextPlayer(pController), 2);
	return true;
}

bool CInvasionOfTheGiantsCard::BeforeChapter3(CAbilityAction* pAction)
{
	return true;
}

//____________________________________________________________________________
//
CKardursViciousReturnCard::CKardursViciousReturnCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Kardur's Vicious Return"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - You may sacrifice a creature. When you do, this Saga deals 3 damage to any target.
	// Partial: the target is chosen when the chapter triggers.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(1, CAbility::ResolutionStartedCallback(this, &CKardursViciousReturnCard::BeforeChapter1),
			Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
		pTargeting->SetIncludePlayers(TRUE);
	}
	// II - Each player discards a card.
	SAGA_CHAPTER(2, CKardursViciousReturnCard, BeforeChapter2);
	// III - Return target creature card from your graveyard to the battlefield. Put a +1/+1 counter on it. It gains haste until
	// your next turn.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(3, CAbility::ResolutionStartedCallback(this, &CKardursViciousReturnCard::BeforeChapter3),
			Characteristic::Positive);
		SetGraveyardCreatureTarget(pTargeting);
	}
}

bool CKardursViciousReturnCard::BeforeChapter1(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pCreatures = CCardFilter::GetFilter(_T("creatures"));
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = pCreatures->CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return false;

	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 1, pCreatures, ZoneId::Graveyard, MoveType::Sacrifice);
	if (pCreatures->CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
		DealDamageToAnyTarget(this, pAction, 3);
	return false;
}

bool CKardursViciousReturnCard::BeforeChapter2(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	return true;
}

bool CKardursViciousReturnCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
		CreatureKeywordUntilYourNextTurn(pCard, CreatureKeyword::Haste, pAction->GetController());
	}
	return false;
}

//____________________________________________________________________________
//
CNikoDefiesDestinyCard::CNikoDefiesDestinyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Niko Defies Destiny"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - You gain 2 life for each foretold card you own in exile.
	SAGA_CHAPTER(1, CNikoDefiesDestinyCard, BeforeChapter1);
	// II - Add {W}{U}. Spend this mana only to foretell cards or cast spells that have foretell.
	// Partial: the mana can be spent on anything (the engine has no mana with restrictions).
	SAGA_CHAPTER(2, CNikoDefiesDestinyCard, BeforeChapter2);
	// III - Return target card with foretell from your graveyard to your hand.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(3, CAbility::ResolutionStartedCallback(this, &CNikoDefiesDestinyCard::BeforeChapter3),
		Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new HasForetellComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CNikoDefiesDestinyCard::BeforeChapter1(CAbilityAction* pAction)
{
	int nForetold = CForetellSupport::CountForetold(pAction->GetController());
	if (nForetold > 0)
		GainLife(this, pAction->GetController(), 2 * nForetold);
	return true;
}

bool CNikoDefiesDestinyCard::BeforeChapter2(CAbilityAction* pAction)
{
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(WHITE_MANA_TEXT BLUE_MANA_TEXT)).ApplyTo(pAction->GetController());
	return true;
}

bool CNikoDefiesDestinyCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CTheBearsOfLittjaraCard::CTheBearsOfLittjaraCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Bears of Littjara"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Create a 2/2 blue Shapeshifter creature token with changeling.
	SAGA_CHAPTER(1, CTheBearsOfLittjaraCard, BeforeChapter1);
	// II - Any number of target Shapeshifter creatures you control have base power and toughness 4/4.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(2, CAbility::ResolutionStartedCallback(this, &CTheBearsOfLittjaraCard::BeforeChapter2),
			Characteristic::Positive);
		pTargeting->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Shapeshifter), false));
		pTargeting->SetSubjectCount(0, 30);
		pTargeting->SetIncludeControllerCardsOnly();
	}
	// III - Choose up to one target creature or planeswalker. Each creature with power 4 or greater you control deals damage
	// equal to its power to that permanent.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(3, CAbility::ResolutionStartedCallback(this, &CTheBearsOfLittjaraCard::BeforeChapter3),
			Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
		pTargeting->SetSubjectCount(0, 1);
	}
}

bool CTheBearsOfLittjaraCard::BeforeChapter1(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), SHAPESHIFTER_B_TOKEN_NAME, SHAPESHIFTER_B_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CTheBearsOfLittjaraCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetAnyCardTargets(pAction, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			SetBasePowerToughness(creatures.GetAt(i), 4, 4, FALSE);
	return false;
}

bool CTheBearsOfLittjaraCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && (int)pCreature->GetPower() >= 4 && pTarget->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreatureOrPlaneswalker(pCreature, pTarget, (int)pCreature->GetPower());
	}
	return false;
}

//____________________________________________________________________________
//
CTheBloodskyMassacreCard::CTheBloodskyMassacreCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Bloodsky Massacre"), CardType::GlobalEnchantment, nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_nChapter2Turn(-1)
{
	// I - Create a 2/3 red Demon Berserker creature token with menace.
	SAGA_CHAPTER(1, CTheBloodskyMassacreCard, BeforeChapter1);
	// II - Whenever a Berserker attacks this turn, you draw a card and you lose 1 life.
	// (a trigger of the Saga, active the turn of this chapter)
	SAGA_CHAPTER(2, CTheBloodskyMassacreCard, BeforeChapter2);
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							   CWhenAttackedBlocked::PlayerEventCallback,
							   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTheBloodskyMassacreCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheBloodskyMassacreCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
	// III - Add {R} for each Berserker you control. Until end of turn, you don't lose this mana as steps and phases end.
	// Partial: the mana is lost as steps and phases end.
	SAGA_CHAPTER(3, CTheBloodskyMassacreCard, BeforeChapter3);
}

bool CTheBloodskyMassacreCard::BeforeChapter1(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), DEMON_BERSERKER_A_TOKEN_NAME, DEMON_BERSERKER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CTheBloodskyMassacreCard::BeforeChapter2(CAbilityAction* pAction)
{
	m_nChapter2Turn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CTheBloodskyMassacreCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	return pCreature && m_nChapter2Turn == GetGame()->GetGameTurnNumber() &&
		CreatureTypeComparer(CREATURE_TYPE(Berserker), false)(pCreature);
}

bool CTheBloodskyMassacreCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

bool CTheBloodskyMassacreCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCountedCardContainer berserkers;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Berserker), berserkers);
	if (berserkers.GetSize() > 0)
	{
		CString strMana;
		for (int i = 0; i < berserkers.GetSize(); ++i)
			strMana += RED_MANA_TEXT;
		CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool((LPCTSTR)strMana)).ApplyTo(pAction->GetController());
	}
	return true;
}

//____________________________________________________________________________
//
CTheRavensWarningCard::CTheRavensWarningCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Raven's Warning"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_nChapter2Turn(-1)
	, m_nDrawTurn(-1)
{
	// I - Create a 1/1 blue Bird creature token with flying. You gain 2 life.
	SAGA_CHAPTER(1, CTheRavensWarningCard, BeforeChapter1);
	// II - Whenever one or more creatures you control with flying deal combat damage to a player this turn, look at that player's
	// hand and draw a card. (a trigger of the Saga, active the turn of this chapter; once each turn)
	// Partial: you don't look at the player's hand.
	SAGA_CHAPTER(2, CTheRavensWarningCard, BeforeChapter2);
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback,
							   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTheRavensWarningCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheRavensWarningCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
	// III - You may put a card you own from outside the game on top of your library.
	// Not implemented: the engine has no cards outside the game.
	SAGA_CHAPTER(3, CTheRavensWarningCard, BeforeChapter3);
}

bool CTheRavensWarningCard::BeforeChapter1(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), BIRD_M_TOKEN_NAME, BIRD_M_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	GainLife(this, pAction->GetController(), 2);
	return true;
}

bool CTheRavensWarningCard::BeforeChapter2(CAbilityAction* pAction)
{
	m_nChapter2Turn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CTheRavensWarningCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (!pFromCard || !pToPlayer || m_nChapter2Turn != nTurn || m_nDrawTurn == nTurn)
		return false;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pFromCard);
	if (!pCreature || !pCreature->GetCreatureKeyword()->Flying())
		return false;
	m_nDrawTurn = nTurn;
	return true;
}

bool CTheRavensWarningCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CTheRavensWarningCard::BeforeChapter3(CAbilityAction* pAction)
{
	return true;
}

//____________________________________________________________________________
//
CTheThreeSeasonsCard::CTheThreeSeasonsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Three Seasons"), CardType::GlobalEnchantment, nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Mill three cards.
	SAGA_CHAPTER(1, CTheThreeSeasonsCard, BeforeChapter1);
	// II - Return up to two target snow permanent cards from your graveyard to your hand.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(2, CAbility::ResolutionStartedCallback(this, &CTheThreeSeasonsCard::BeforeChapter2),
			Characteristic::Positive);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(
			new AndCardComparer(new CardTypeComparer(CardType::Snow, false),
				new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false))));
		pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
		pTargeting->SetIncludeControllerCardsOnly();
		pTargeting->SetSubjectCount(0, 2);
	}
	// III - Choose three cards in each graveyard. Their owners shuffle those cards into their libraries.
	// Partial: each player chooses the cards of their own graveyard.
	SAGA_CHAPTER(3, CTheThreeSeasonsCard, BeforeChapter3);
}

bool CTheThreeSeasonsCard::BeforeChapter1(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	return true;
}

bool CTheThreeSeasonsCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetAnyCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	return false;
}

bool CTheThreeSeasonsCard::BeforeChapter3(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
		int nCount = pGraveyard->GetSize() < 3 ? pGraveyard->GetSize() : 3;
		if (nCount > 0)
		{
			ChooseAndMove(GetGame(), pPlayer, ZoneId::Graveyard, nCount, nCount, CCardFilter::GetFilter(_T("cards")), ZoneId::Library, MoveType::Others);
			pPlayer->GetZoneById(ZoneId::Library)->Shuffle();
		}
	}
	return true;
}

//____________________________________________________________________________
//
CTheTricksterGodsHeistCard::CTheTricksterGodsHeistCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Trickster-God's Heist"), CardType::GlobalEnchantment, nID,
		_T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - You may exchange control of two target creatures.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(1, CAbility::ResolutionStartedCallback(this, &CTheTricksterGodsHeistCard::BeforeExchange),
			Characteristic::Negative);
		pTargeting->SetSubjectCount(0, 2);
	}
	// II - You may exchange control of two target nonbasic, noncreature permanents that share a card type.
	// (the shared card type is checked as it resolves)
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(2, CAbility::ResolutionStartedCallback(this, &CTheTricksterGodsHeistCard::BeforeExchange),
			Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(
			new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::BasicLand, false)),
				new NegateCardComparer(new CardTypeComparer(CardType::Creature, false))));
		pTargeting->SetSubjectCount(0, 2);
	}
	// III - Target player loses 3 life and you gain 3 life.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(3, CAbility::ResolutionStartedCallback(this, &CTheTricksterGodsHeistCard::BeforeChapter3),
			Characteristic::Negative);
		SetPlayerTarget(pTargeting, FALSE);
	}
}

bool CTheTricksterGodsHeistCard::BeforeExchange(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetAnyCardTargets(pAction, cards);
	if (cards.GetSize() != 2)
		return false;

	CCard* pCard1 = cards.GetAt(0);
	CCard* pCard2 = cards.GetAt(1);
	// Noncreature permanents must share a card type
	if (!pCard1->GetCardType().IsCreature())
	{
		CardType shared = CardType::Artifact | CardType::_Enchantment | CardType::_Land | CardType::Planeswalker;
		if (!(pCard1->GetCardType() & pCard2->GetCardType() & shared).Any())
			return false;
	}
	ExchangeControl(GetGame(), pCard1, pCard2);
	return false;
}

bool CTheTricksterGodsHeistCard::BeforeChapter3(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		LoseLife(this, pPlayer, 3);
	GainLife(this, pAction->GetController(), 3);
	return false;
}

//____________________________________________________________________________
//
CWakingTheTrollsCard::CWakingTheTrollsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Waking the Trolls"), CardType::GlobalEnchantment, nID,
		_T("4") RED_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Destroy target land.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(1, CAbility::ResolutionStartedCallback(this, &CWakingTheTrollsCard::BeforeChapter1),
			Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	}
	// II - Put target land card from a graveyard onto the battlefield under your control.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(2, CAbility::ResolutionStartedCallback(this, &CWakingTheTrollsCard::BeforeChapter2),
			Characteristic::Positive);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
		pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	}
	// III - Choose target opponent. If they control fewer lands than you, create a number of 4/4 green Troll Warrior creature
	// tokens with trample equal to the difference.
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(3, CAbility::ResolutionStartedCallback(this, &CWakingTheTrollsCard::BeforeChapter3),
			Characteristic::Negative);
		SetPlayerTarget(pTargeting, TRUE);
	}
}

bool CWakingTheTrollsCard::BeforeChapter1(CAbilityAction* pAction)
{
	DestroyPermanent(pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CWakingTheTrollsCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController());
	pModifier.SetToPlayer(pAction->GetController());
	pModifier.ApplyTo(pCard);
	return false;
}

bool CWakingTheTrollsCard::BeforeChapter3(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;
	const CCardFilter* pLands = CCardFilter::GetFilter(_T("lands"));
	int nMine = pLands->CountIncluded(pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	int nTheirs = pLands->CountIncluded(pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nTheirs < nMine)
		CTokenCreationModifier(GetGame(), TROLL_WARRIOR_A_TOKEN_NAME, TROLL_WARRIOR_A_TOKEN_ID, nMine - nTheirs).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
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

// An Equipment with its equip ability and bonus (CInPlaySpellCard with CardType::Equipment)
static CEquipAbility* AddSimpleEquip(CCard* pEquipment, LPCTSTR strCost, int nPower, int nToughness, CreatureKeyword keywords)
{
	counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(pEquipment, strCost));
	AddEquipBonus(cpAbility.GetPointer(), pEquipment, nPower, nToughness, keywords);
	pEquipment->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

//____________________________________________________________________________
//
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

CDraugrsHelmCard::CDraugrsHelmCard(CGame* pGame, UINT nID)
	: CTokenEquipmentBase(pGame, _T("Draugr's Helm"), nID, _T("1") BLACK_MANA_TEXT, _T("2") BLACK_MANA_TEXT,
		ZOMBIE_BERSERKER_A_TOKEN_NAME, ZOMBIE_BERSERKER_A_TOKEN_ID, _T("4"), 2, 2, CreatureKeyword::CantBeBlockedBy1)
{
}

CDwarvenHammerCard::CDwarvenHammerCard(CGame* pGame, UINT nID)
	: CTokenEquipmentBase(pGame, _T("Dwarven Hammer"), nID, _T("2") RED_MANA_TEXT, _T("2"),
		DWARF_BERSERKER_A_TOKEN_NAME, DWARF_BERSERKER_A_TOKEN_ID, _T("3"), 3, 0, CreatureKeyword::Trample)
{
}

CElvenBowCard::CElvenBowCard(CGame* pGame, UINT nID)
	: CTokenEquipmentBase(pGame, _T("Elven Bow"), nID, GREEN_MANA_TEXT, _T("2"),
		ELF_WARRIOR_D_TOKEN_NAME, ELF_WARRIOR_D_TOKEN_ID, _T("3"), 1, 2, CreatureKeyword::Reach)
{
}

CGiantsAmuletCard::CGiantsAmuletCard(CGame* pGame, UINT nID)
	: CTokenEquipmentBase(pGame, _T("Giant's Amulet"), nID, BLUE_MANA_TEXT, _T("3") BLUE_MANA_TEXT,
		GIANT_WIZARD_A_TOKEN_NAME, GIANT_WIZARD_A_TOKEN_ID, _T("2"), 0, 1, CreatureKeyword::Null)
{
	// Equipped creature has "This creature has hexproof as long as it's untapped."
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new EquippedByComparer(this), new NegateCardComparer(new TappedComparer)),
			Power(+0), Life(+0)));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
	AddAbility(cpAbility.GetPointer());
}

CValkyriesSwordCard::CValkyriesSwordCard(CGame* pGame, UINT nID)
	: CTokenEquipmentBase(pGame, _T("Valkyrie's Sword"), nID, _T("1") WHITE_MANA_TEXT, _T("4") WHITE_MANA_TEXT,
		ANGEL_WARRIOR_A_TOKEN_NAME, ANGEL_WARRIOR_A_TOKEN_ID, _T("3"), 2, 1, CreatureKeyword::Null)
{
}

//____________________________________________________________________________
//
CBeardedAxeCard::CBeardedAxeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bearded Axe"), CardType::Artifact | CardType::Equipment, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +1/+1 for each Dwarf, Equipment, and/or Vehicle you control. Equip {2}
	// (the Equipment gives the creature an ability that counts them, as Blackblade Reforged in Dominaria)
	counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("2")));
	cpAbility->AddCardModifier(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CBeardedAxeCard::CreateEquipmentAbility)));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBeardedAxeCard::BeforeEquip));
	AddAbility(cpAbility.GetPointer());
}

bool CBeardedAxeCard::BeforeEquip(CAbilityAction* pAction)
{
	UnequipAll(this);
	return true;
}

counted_ptr<CAbility> CBeardedAxeCard::CreateEquipmentAbility(CCard* pCard)
{
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(pCard,
			ZoneId::Battlefield,
			new OrCardComparer(
				new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Dwarf), false), new CardTypeComparer(CardType::Equipment, false)),
				new VehicleComparer)));

	cpAbility->StartListening(GetController());
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGoldveinPickCard::CGoldveinPickCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Goldvein Pick"), CardType::Artifact | CardType::Equipment, nID,
		_T("2"), AbilityType::Artifact)
{
	// Equipped creature gets +1/+1. Equip {1}
	AddSimpleEquip(this, _T("1"), 1, 1, CreatureKeyword::Null);

	// Whenever equipped creature deals combat damage to a player, create a Treasure token. (as Sixth Sense, with the Equipment)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EquippedByComparer(this));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoldveinPickCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());
}

bool CGoldveinPickCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRavenWingsCard::CRavenWingsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Raven Wings"), CardType::Artifact | CardType::Equipment, nID,
		_T("2"), AbilityType::Artifact)
{
	// Equipped creature gets +1/+0, has flying, and is a Bird in addition to its other types. Equip {2}
	CEquipAbility* pAbility = AddSimpleEquip(this, _T("2"), 1, 0, CreatureKeyword::Flying);
	pAbility->AddCreatureModifier(new CCreatureTypeModifier(SingleCreatureType::Bird));
}

//____________________________________________________________________________
//
CRunedCrownCard::CRunedCrownCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Runed Crown"), CardType::Artifact | CardType::Equipment, nID,
		_T("3"), AbilityType::Artifact)
	, m_RuneFilter(_T("a Rune card"), _T("Rune cards"), new RuneCardComparer)
{
	// When this Equipment enters, you may search your library, hand, and/or graveyard for a Rune card and put it onto the
	// battlefield attached to this Equipment. If you search your library this way, shuffle.
	// Partial: it searches only the library and the Rune is put into your hand (an Aura can't be attached without casting it).
	AddEnterTrigger(this, &CRunedCrownCard::BeforeSearch, true);

	// Equipped creature gets +1/+1. Equip {2}
	AddSimpleEquip(this, _T("2"), 1, 1, CreatureKeyword::Null);
}

bool CRunedCrownCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_RuneFilter);
	return true;
}

//____________________________________________________________________________
//
CTormentorsHelmCard::CTormentorsHelmCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Tormentor's Helm"), CardType::Artifact | CardType::Equipment, nID,
		RED_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +1/+1. Equip {1}
	AddSimpleEquip(this, _T("1"), 1, 1, CreatureKeyword::Null);

	// Whenever equipped creature becomes blocked, it deals 1 damage to defending player. (the defending player is the next
	// player of the creature's controller)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::EventCallback,
						   &CWhenAttackedBlocked::SetBlockedEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTormentorsHelmCard::SetBlockedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTormentorsHelmCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CTormentorsHelmCard::SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature) const
{
	if (!pCreature || !EquippedByComparer(const_cast<CTormentorsHelmCard*>(this))(pCreature))
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CTormentorsHelmCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCreature = (CCard*)(DWORD)GetTriggerValue1(pAction);
	if (!pCreature || !pCreature->GetController())
		return true;
	CPlayer* pDefender = GetGame()->GetNextPlayer(pCreature->GetController());
	CLifeModifier(Life(-1), pCreature, PreventableType::Preventable, DamageType::AbilityDamage | DamageType::NonCombatDamage).ApplyTo(pDefender);
	return true;
}

//____________________________________________________________________________
//
CColossalPlowCard::CColossalPlowCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Colossal Plow"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
	, m_Crew(this)
{
	// Whenever this Vehicle attacks, add {W}{W}{W} and you gain 3 life. (in the crewed creature) Crew 6
	m_Crew.AddCrewAbility(6, COLOSSAL_PLOW_VEHICLE_NAME, COLOSSAL_PLOW_VEHICLE_ID);
}

CEsikasChariotCard::CEsikasChariotCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Esika's Chariot"), CardType::Artifact | CardType::Legendary, nID,
		_T("3") GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// When Esika's Chariot enters, create two 2/2 green Cat creature tokens.
	AddEnterTrigger(this, &CEsikasChariotCard::BeforeCats);

	// Whenever Esika's Chariot attacks, create a token that's a copy of target token you control. (in the crewed creature) Crew 4
	m_Crew.AddCrewAbility(4, ESIKAS_CHARIOT_VEHICLE_NAME, ESIKAS_CHARIOT_VEHICLE_ID);
}

bool CEsikasChariotCard::BeforeCats(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), CAT_H_TOKEN_NAME, CAT_H_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return true;
}

CFuneralLongboatCard::CFuneralLongboatCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Funeral Longboat"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
	, m_Crew(this)
{
	// Vigilance (in the crewed creature). Crew 1
	m_Crew.AddCrewAbility(1, FUNERAL_LONGBOAT_VEHICLE_NAME, FUNERAL_LONGBOAT_VEHICLE_ID);
}

CGildedAssaultCartCard::CGildedAssaultCartCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Gilded Assault Cart"), CardType::Artifact, nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// Trample (in the crewed creature). Crew 2
	m_Crew.AddCrewAbility(2, GILDED_ASSAULT_CART_VEHICLE_NAME, GILDED_ASSAULT_CART_VEHICLE_ID);

	// Sacrifice two Treasures: Return this card from your graveyard to your hand. (as Jungle Creeper)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetCost().AddSacrificeCardCost(2, CCardFilter::GetFilter(_T("Treasures")));
	cpAbility->SetAbilityText(_T("Sacrifice two Treasures: Return this card from your graveyard to your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGildedAssaultCartCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CGildedAssaultCartCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

CRaidersKarveCard::CRaidersKarveCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Raiders' Karve"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_Crew(this)
{
	// Whenever this Vehicle attacks, look at the top card of your library. If it's a land card, you may put it onto the battlefield
	// tapped. (in the crewed creature) Crew 3
	m_Crew.AddCrewAbility(3, RAIDERS_KARVE_VEHICLE_NAME, RAIDERS_KARVE_VEHICLE_ID);
}

//____________________________________________________________________________
//
CCosmosElixirCard::CCosmosElixirCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Cosmos Elixir"), CardType::Artifact, nID,
		_T("4"), AbilityType::Artifact)
{
	// At the beginning of your end step, draw a card if your life total is greater than your starting life total. Otherwise,
	// you gain 2 life.
	AddStepTrigger<CCosmosElixirCard>(this, NodeId::EndStep, false, NULL, &CCosmosElixirCard::BeforeEndStep);
}

bool CCosmosElixirCard::BeforeEndStep(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (pController->GetLife() > pController->GetStartingLife())
		DrawCards(GetGame(), pController, 1);
	else
		GainLife(this, pController, 2);
	return true;
}

//____________________________________________________________________________
//
CIcebindPillarCard::CIcebindPillarCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Icebind Pillar"), CardType::Artifact | CardType::Snow, nID,
		_T("2") BLUE_MANA_TEXT, AbilityType::Artifact)
{
	// {S}, {T}: Tap target artifact or creature.
	// Partial: {S} is paid as {1} with at least one untapped snow land.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"),
			new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddPlayableIf(this, cpAbility.GetPointer(), &CIcebindPillarCard::CanPaySnow);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIcebindPillarCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

BOOL CIcebindPillarCard::CanPaySnow(BOOL bIncludeTricks)
{
	return CountUntappedSnowLands(GetController()) >= 1;
}

bool CIcebindPillarCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CMaskwoodNexusCard::CMaskwoodNexusCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Maskwood Nexus"), CardType::Artifact, nID,
		_T("4"), AbilityType::Artifact)
{
	// Creatures you control are every creature type. The same is true for creature spells you control and creature cards you own
	// that aren't on the battlefield.
	// Partial: only the creatures on the battlefield.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+0), Life(+0)));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Changeling);
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// {3}, {T}: Create a 2/2 blue Shapeshifter creature token with changeling.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Create a 2/2 blue Shapeshifter creature token with changeling. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMaskwoodNexusCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMaskwoodNexusCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), SHAPESHIFTER_B_TOKEN_NAME, SHAPESHIFTER_B_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPyreOfHeroesCard::CPyreOfHeroesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Pyre of Heroes"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// {2}, {T}, Sacrifice a creature: Search your library for a creature card that shares a creature type with the sacrificed
	// creature and has mana value equal to 1 plus that creature's mana value. Put that card onto the battlefield, then shuffle.
	// Activate only as a sorcery. (the sacrificed creature from the cost, as Severed Strands)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Search your library for a creature card with mana value 1 greater that shares a creature type. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPyreOfHeroesCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CPyreOfHeroesCard::BeforeSearch(CAbilityAction* pAction)
{
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	if (!pSacrificed || pSacrificed->GetSize() == 0)
		return true;

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(const_cast<CCard*>((const CCard*)pSacrificed->GetAt(0)));
	if (!pCreature)
		return true;

	int nManaValue = (int)pCreature->GetConvertedManaCost() + 1;
	CCardFilter filter(_T("a creature card"), _T("creature cards"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new ConvertedManaCostComparer<std::equal_to<int>>(nManaValue)));
	// A changeling shares a creature type with any creature card that has one
	if (!pCreature->GetCardKeyword()->HasChangeling())
		filter.AddComparer(new CreatureTypeComparer(pCreature->GetCreatureType(), false));

	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &filter, FALSE);
	return true;
}

//____________________________________________________________________________
//
CReplicatingRingCard::CReplicatingRingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Replicating Ring"), CardType::Artifact | CardType::Snow, nID,
		_T("3"), AbilityType::Artifact)
{
	// {T}: Add one mana of any color.
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
		AddTapManaAbility(this, mana[i]);

	// At the beginning of your upkeep, put a night counter on this artifact. Then if it has eight or more night counters on it,
	// remove all of them and create eight colorless snow artifact tokens named Replicated Ring with "{T}: Add one mana of any
	// color."
	AddStepTrigger<CReplicatingRingCard>(this, NodeId::UpkeepStep, false, NULL, &CReplicatingRingCard::BeforeCounter);
}

bool CReplicatingRingCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CCardCounterModifier(_T("night counter"), +1).ApplyTo(this);
	int nCounters = CountCounters(this, _T("night counter"));
	if (nCounters >= 8)
	{
		CCardCounterModifier(_T("night counter"), -nCounters).ApplyTo(this);
		CTokenCreationModifier(GetGame(), REPLICATED_RING_TOKEN_NAME, REPLICATED_RING_TOKEN_ID, 8).ApplyTo(pAction->GetController());
	}
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAlrundsEpiphanyCard::CAlrundsEpiphanyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Alrund's Epiphany"), CardType::Sorcery, nID)
	, m_Foretell(this)
{
	// Create two 1/1 blue Bird creature tokens with flying. Take an extra turn after this one. Exile Alrund's Epiphany.
	CGenericSpell* pSpell = AddSorcery(this, _T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CAlrundsEpiphanyCard::BeforeResolution);
	pSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);

	// Foretell {4}{U}{U}
	CGenericSpell* pForetold = AddSorcery(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CAlrundsEpiphanyCard::BeforeResolution);
	pForetold->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
	m_Foretell.SetForetoldSpell(pForetold);
}

bool CAlrundsEpiphanyCard::BeforeResolution(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), BIRD_M_TOKEN_NAME, BIRD_M_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	CPlayerEffectModifier(PlayerEffectType::TimeWalk, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBlessingOfFrostCard::CBlessingOfFrostCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Blessing of Frost"), CardType::Sorcery | CardType::Snow, nID)
{
	// Distribute X +1/+1 counters among any number of creatures you control, where X is the amount of {S} spent to cast this
	// spell. Then draw a card for each creature you control with power 4 or greater.
	// Partial: X is the number of snow lands you control (up to 4), and the counters are put on one target creature you control.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("3") GREEN_MANA_TEXT, Characteristic::Positive, &CBlessingOfFrostCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CBlessingOfFrostCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = pAction->GetAssociatedCard();
	int nX = CountSnowLands(pController, 4);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		CCardCounterModifier(_T("+1/+1"), nX).ApplyTo(pCard);

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	int nDraw = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && (int)pCreature->GetPower() >= 4)
			++nDraw;
	}
	if (nDraw > 0)
		DrawCards(GetGame(), pController, nDraw);
	return false;
}

//____________________________________________________________________________
//
CBlizzardBrawlCard::CBlizzardBrawlCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Blizzard Brawl"), CardType::Sorcery | CardType::Snow, nID)
{
	// Choose target creature you control and target creature you don't control. If you control three or more snow permanents,
	// the creature you control gets +1/+0 and gains indestructible until end of turn. Then those creatures fight each other.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlizzardBrawlCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CBlizzardBrawlCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pMine;
	CCard* pTheirs;
	GetDoubleTargets(pAction, pMine, pTheirs);
	if (pMine && CountSnowPermanents(pAction->GetController()) >= 3)
	{
		PumpCreature(pMine, 1, 0);
		GainCardKeyword(pMine, CardKeyword::Indestructible);
	}
	if (pMine && pTheirs)
		Fight(pMine, pTheirs);
	return false;
}

//____________________________________________________________________________
//
CBloodOnTheSnowCard::CBloodOnTheSnowCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Blood on the Snow"), CardType::Sorcery | CardType::Snow, nID)
{
	// Choose one - Destroy all creatures; or destroy all planeswalkers. Then return a creature or planeswalker card with mana value
	// X or less from your graveyard to the battlefield, where X is the amount of {S} spent to cast this spell.
	// Partial: X is the number of snow lands you control (up to 6).
	CGenericSpell* pSpell = AddSorcery(this, _T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CBloodOnTheSnowCard::BeforeCreatures);
	pSpell->SetAbilityText(_T("Destroy all creatures. Casts"));
	pSpell = AddSorcery(this, _T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CBloodOnTheSnowCard::BeforePlaneswalkers);
	pSpell->SetAbilityText(_T("Destroy all planeswalkers. Casts"));
}

bool CBloodOnTheSnowCard::BeforeCreatures(CAbilityAction* pAction)
{
	DestroyAll(GetGame(), AnyCreatureComparer());
	ReturnFromGraveyard(pAction->GetController());
	return true;
}

bool CBloodOnTheSnowCard::BeforePlaneswalkers(CAbilityAction* pAction)
{
	DestroyAll(GetGame(), CardTypeComparer(CardType::Planeswalker, false));
	ReturnFromGraveyard(pAction->GetController());
	return true;
}

void CBloodOnTheSnowCard::ReturnFromGraveyard(CPlayer* pController)
{
	int nX = CountSnowLands(pController, 6);
	CCardFilter filter(_T("a creature or planeswalker card"), _T("creature or planeswalker cards"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false),
			new ConvertedManaCostComparer<std::less_equal<int>>(nX)));
	if (filter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &filter, ZoneId::Battlefield, MoveType::Others);
}

//____________________________________________________________________________
//
CCripplingFearCard::CCripplingFearCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Crippling Fear"), CardType::Sorcery, nID)
	, m_TypeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CCripplingFearCard::OnTypeSelected))
{
	// Choose a creature type. Creatures that aren't of the chosen type get -3/-3 until end of turn.
	AddSorcery(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CCripplingFearCard::BeforeResolution);
}

bool CCripplingFearCard::BeforeResolution(CAbilityAction* pAction)
{
	AddCreatureTypeSelection(this, m_TypeSelection, pAction->GetController(), 0);
	return true;
}

void CCripplingFearCard::OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		SingleCreatureType chosen((SingleCreatureType::Enum)it->dwContext);
		CreatureTypeComparer ofType(chosen, false);
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		{
			CCountedCardContainer creatures;
			GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
			for (int i = 0; i < creatures.GetSize(); ++i)
				if (!ofType(creatures.GetAt(i)))
					PumpCreature(creatures.GetAt(i), -3, -3);
		}
	}
}

//____________________________________________________________________________
//
CCrushTheWeakCard::CCrushTheWeakCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Crush the Weak"), CardType::Sorcery, nID)
	, m_Foretell(this)
{
	// Crush the Weak deals 2 damage to each creature. If a creature dealt damage this way would die this turn, exile it instead.
	AddSorcery(this, _T("2") RED_MANA_TEXT, &CCrushTheWeakCard::BeforeResolution);

	// Foretell {R}
	m_Foretell.SetForetoldSpell(AddSorcery(this, RED_MANA_TEXT, &CCrushTheWeakCard::BeforeResolution));
}

bool CCrushTheWeakCard::BeforeResolution(CAbilityAction* pAction)
{
	// "If it would die this turn, exile it instead" (as Lava Coil and Necrotic Wound in Guilds of Ravnica)
	CReplacementKeywordModifier pModifier;
	pModifier.GetModifier().SetOneTurnOnly(TRUE);
	pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			pModifier.ApplyTo(creatures.GetAt(i));
	}
	DamageEachCreature(this, 2, FALSE);
	return true;
}

//____________________________________________________________________________
//
CDivineGambitCard::CDivineGambitCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Divine Gambit"), CardType::Sorcery, nID)
	, m_PermanentFilter(_T("a permanent card"), _T("permanent cards"),
		new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)))
{
	// Exile target artifact, creature, or enchantment an opponent controls. That player may put a permanent card from their hand
	// onto the battlefield.
	CTargetSpell* pSpell = AddCreatureSorcery(this, WHITE_MANA_TEXT WHITE_MANA_TEXT, Characteristic::Negative, &CDivineGambitCard::BeforeResolution);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(
		new CardTypeComparer(CardType::Artifact | CardType::Creature | CardType::_Enchantment, false));
	pSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
}

bool CDivineGambitCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pOpponent = pCard->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (m_PermanentFilter.CountIncluded(pOpponent->GetZoneById(ZoneId::Hand)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pOpponent, ZoneId::Hand, 0, 1, &m_PermanentFilter, ZoneId::Battlefield, MoveType::Others);
	return false;
}

//____________________________________________________________________________
//
CDoomskarCard::CDoomskarCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Doomskar"), CardType::Sorcery, nID)
	, m_Foretell(this)
{
	// Destroy all creatures.
	AddSorcery(this, _T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CDoomskarCard::BeforeResolution);

	// Foretell {1}{W}{W}
	m_Foretell.SetForetoldSpell(AddSorcery(this, _T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CDoomskarCard::BeforeResolution));
}

bool CDoomskarCard::BeforeResolution(CAbilityAction* pAction)
{
	DestroyAll(GetGame(), AnyCreatureComparer());
	return true;
}

//____________________________________________________________________________
//
CDwarvenReinforcementsCard::CDwarvenReinforcementsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dwarven Reinforcements"), CardType::Sorcery, nID)
	, m_Foretell(this)
{
	// Create two 2/1 red Dwarf Berserker creature tokens.
	AddSorcery(this, _T("3") RED_MANA_TEXT, &CDwarvenReinforcementsCard::BeforeResolution);

	// Foretell {1}{R}
	m_Foretell.SetForetoldSpell(AddSorcery(this, _T("1") RED_MANA_TEXT, &CDwarvenReinforcementsCard::BeforeResolution));
}

bool CDwarvenReinforcementsCard::BeforeResolution(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), DWARF_BERSERKER_A_TOKEN_NAME, DWARF_BERSERKER_A_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFireGiantsFuryCard::CFireGiantsFuryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fire Giant's Fury"), CardType::Sorcery, nID)
{
	// Target Giant you control gets +2/+2 and gains trample until end of turn. Whenever it deals combat damage to a player this
	// turn, exile that many cards from the top of your library. Until the end of your next turn, you may play those cards.
	// Partial: the cards can't be played from exile (only the +2/+2 and trample).
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("1") RED_MANA_TEXT, Characteristic::Positive, &CFireGiantsFuryCard::BeforeResolution);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Giant), false));
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CFireGiantsFuryCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 2, 2, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CGlimpseTheCosmosCard::CGlimpseTheCosmosCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Glimpse the Cosmos"), CardType::Sorcery, nID)
{
	// Look at the top three cards of your library. Put one of them into your hand and the rest on the bottom of your library in
	// any order.
	AddSorcery(this, _T("1") BLUE_MANA_TEXT, &CGlimpseTheCosmosCard::BeforeResolution);

	// As long as you control a Giant, you may cast this card from your graveyard by paying {U} rather than paying its mana cost.
	// If you cast this card this way and it would be put into your graveyard, exile it instead. (as Oathsworn Vampire, exiled as
	// Flashback)
	CGenericSpell* pSpell = AddSorcery(this, BLUE_MANA_TEXT, &CGlimpseTheCosmosCard::BeforeResolution);
	pSpell->SetGraveyardOnly();
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityName(_T("Flashback"));
	pSpell->SetAbilityText(_T("Casts from your graveyard (you control a Giant)"));
	AddPlayableIf(this, pSpell, &CGlimpseTheCosmosCard::ControlsGiant);
}

bool CGlimpseTheCosmosCard::BeforeResolution(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 3, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

BOOL CGlimpseTheCosmosCard::ControlsGiant(BOOL bIncludeTricks)
{
	CCountedCardContainer giants;
	GetCreaturesOfType(GetGame(), GetController(), CREATURE_TYPE(Giant), giants);
	return giants.GetSize() > 0;
}

//____________________________________________________________________________
//
CHauntingVoyageCard::CHauntingVoyageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Haunting Voyage"), CardType::Sorcery, nID)
	, m_Foretell(this)
	, m_TypeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CHauntingVoyageCard::OnTypeSelected))
{
	// Choose a creature type. Return up to two creature cards of that type from your graveyard to the battlefield. If this spell
	// was foretold, return all creature cards of that type from your graveyard to the battlefield instead.
	AddSorcery(this, _T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CHauntingVoyageCard::BeforeResolution);

	// Foretell {5}{B}{B}
	m_Foretell.SetForetoldSpell(AddSorcery(this, _T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CHauntingVoyageCard::BeforeResolution));
}

bool CHauntingVoyageCard::BeforeResolution(CAbilityAction* pAction)
{
	// (whether it was foretold goes in the context of the selection)
	AddCreatureTypeSelection(this, m_TypeSelection, pAction->GetController(), m_Foretell.IsForetold() ? 1 : 0);
	return true;
}

void CHauntingVoyageCard::OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		SingleCreatureType chosen((SingleCreatureType::Enum)it->dwContext);
		CCardFilter filter(_T("a creature card of the chosen type"), _T("creature cards of the chosen type"),
			new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new CreatureTypeComparer(chosen, false)));
		CZone* pGraveyard = pSelectionPlayer->GetZoneById(ZoneId::Graveyard);
		int nCount = filter.CountIncluded(pGraveyard->GetCardContainer());
		if (nCount == 0)
			continue;
		if (dwContext1 == 1)
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Graveyard, nCount, nCount, &filter, ZoneId::Battlefield, MoveType::Others);
		else
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Graveyard, 0, 2, &filter, ZoneId::Battlefield, MoveType::Others);
	}
}

//____________________________________________________________________________
//
CKingHaraldsRevengeCard::CKingHaraldsRevengeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("King Harald's Revenge"), CardType::Sorcery, nID)
{
	// Until end of turn, target creature gets +1/+1 for each creature you control and gains trample. It must be blocked this turn if
	// able.
	// Partial: it doesn't have to be blocked (the engine has no "must be blocked").
	AddCreatureSorcery(this, _T("2") GREEN_MANA_TEXT, Characteristic::Positive, &CKingHaraldsRevengeCard::BeforeResolution);
}

bool CKingHaraldsRevengeCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	int nX = creatures.GetSize();
	PumpCreature(pCard, nX, nX, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CRavenformCard::CRavenformCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ravenform"), CardType::Sorcery, nID)
	, m_Foretell(this)
{
	// Exile target artifact or creature. Its controller creates a 1/1 blue Bird creature token with flying.
	// Foretell {U}
	for (int i = 0; i < 2; ++i)
	{
		CTargetSpell* pSpell = AddCreatureSorcery(this, i == 0 ? _T("2") BLUE_MANA_TEXT : BLUE_MANA_TEXT, Characteristic::Negative,
			&CRavenformCard::BeforeResolution);
		pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
		pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
		if (i == 1)
			m_Foretell.SetForetoldSpell(pSpell);
	}
}

bool CRavenformCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CPlayer* pController = pCard->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CTokenCreationModifier(GetGame(), BIRD_M_TOKEN_NAME, BIRD_M_TOKEN_ID, 1).ApplyTo(pController);
	return false;
}

//____________________________________________________________________________
//
CRecklessCrewCard::CRecklessCrewCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Reckless Crew"), CardType::Sorcery, nID)
{
	// Create X 2/1 red Dwarf Berserker creature tokens, where X is the number of Vehicles you control plus the number of Equipment
	// you control. For each of those tokens, you may attach an Equipment you control to it.
	// Partial: each unattached Equipment is attached to one of the tokens (without choosing).
	AddSorcery(this, _T("3") RED_MANA_TEXT, &CRecklessCrewCard::BeforeResolution);
}

bool CRecklessCrewCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	CCardFilter vehicles(_T("a Vehicle"), _T("Vehicles"), new VehicleComparer);
	int nX = CountEquipment(pController) + vehicles.CountIncluded(pBattlefield->GetCardContainer());
	if (nX <= 0)
		return true;

	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), DWARF_BERSERKER_A_TOKEN_NAME, DWARF_BERSERKER_A_TOKEN_ID, nX, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);

	int nToken = 0;
	for (int i = 0; i < pBattlefield->GetSize() && nToken < tokens.GetSize(); ++i)
	{
		CCard* pEquipment = pBattlefield->GetAt(i);
		if (CardTypeComparer(CardType::Equipment, false)(pEquipment) && !pEquipment->GetEquippedOn())
			AttachEquipment(pEquipment, tokens.GetAt(nToken++));
	}
	return true;
}

//____________________________________________________________________________
//
CReturnUponTheTideCard::CReturnUponTheTideCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Return Upon the Tide"), CardType::Sorcery, nID)
	, m_Foretell(this)
{
	// Return target creature card from your graveyard to the battlefield. If it's an Elf, create two 1/1 green Elf Warrior creature
	// tokens. Foretell {3}{B}
	for (int i = 0; i < 2; ++i)
	{
		CTargetSpell* pSpell = AddCreatureSorcery(this, i == 0 ? _T("4") BLACK_MANA_TEXT : _T("3") BLACK_MANA_TEXT, Characteristic::Positive,
			&CReturnUponTheTideCard::BeforeResolution);
		pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
		pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
		pSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
		pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		if (i == 1)
			m_Foretell.SetForetoldSpell(pSpell);
	}
}

bool CReturnUponTheTideCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (CreatureTypeComparer(CREATURE_TYPE(Elf), false)(pCard))
		CTokenCreationModifier(GetGame(), ELF_WARRIOR_D_TOKEN_NAME, ELF_WARRIOR_D_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CRootsOfWisdomCard::CRootsOfWisdomCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Roots of Wisdom"), CardType::Sorcery, nID)
	, m_ReturnFilter(_T("a land card or Elf card"), _T("land cards or Elf cards"),
		new OrCardComparer(new CardTypeComparer(CardType::_Land, false), new CreatureTypeComparer(CREATURE_TYPE(Elf), false)))
{
	// Mill three cards, then return a land card or Elf card from your graveyard to your hand. If you can't, draw a card.
	AddSorcery(this, _T("1") GREEN_MANA_TEXT, &CRootsOfWisdomCard::BeforeResolution);
}

bool CRootsOfWisdomCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 3);
	if (m_ReturnFilter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &m_ReturnFilter, ZoneId::Hand, MoveType::Others);
	else
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CSearchForGloryCard::CSearchForGloryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Search for Glory"), CardType::Sorcery | CardType::Snow, nID)
	, m_SearchFilter(_T("a snow permanent card, a legendary card, or a Saga card"), _T("snow permanent, legendary or Saga cards"),
		new OrCardComparer(
			new OrCardComparer(
				new AndCardComparer(new CardTypeComparer(CardType::Snow, false),
					new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false))),
				new CardTypeComparer(CardType::Legendary, false)),
			new SagaComparer))
{
	// Search your library for a snow permanent card, a legendary card, or a Saga card, reveal it, put it into your hand, then
	// shuffle. You gain 1 life for each {S} spent to cast this spell.
	// Partial: the life is the number of snow lands you control (up to 3).
	AddSorcery(this, _T("2") WHITE_MANA_TEXT, &CSearchForGloryCard::BeforeResolution);
}

bool CSearchForGloryCard::BeforeResolution(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_SearchFilter);
	int nLife = CountSnowLands(pAction->GetController(), 3);
	if (nLife > 0)
		GainLife(this, pAction->GetController(), nLife);
	return true;
}

//____________________________________________________________________________
//
CSeizeTheSpoilsCard::CSeizeTheSpoilsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Seize the Spoils"), CardType::Sorcery, nID)
{
	// As an additional cost to cast this spell, discard a card. Draw two cards and create a Treasure token.
	CGenericSpell* pSpell = AddSorcery(this, _T("2") RED_MANA_TEXT, &CSeizeTheSpoilsCard::BeforeResolution);
	pSpell->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
}

bool CSeizeTheSpoilsCard::BeforeResolution(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CShacklesOfTreacheryCard::CShacklesOfTreacheryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shackles of Treachery"), CardType::Sorcery, nID)
{
	// Gain control of target creature until end of turn. Untap that creature. Until end of turn, it gains haste and "Whenever this
	// creature deals damage, destroy target Equipment attached to it."
	// Partial: without the ability that destroys the Equipment.
	AddCreatureSorcery(this, _T("2") RED_MANA_TEXT, Characteristic::Negative, &CShacklesOfTreacheryCard::BeforeResolution);
}

bool CShacklesOfTreacheryCard::BeforeResolution(CAbilityAction* pAction)
{
	GainControlUntilEndOfTurn(this, pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CSkullRaidCard::CSkullRaidCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Skull Raid"), CardType::Sorcery, nID)
	, m_Foretell(this)
{
	// Target opponent discards two cards. If fewer than two cards were discarded this way, you draw cards equal to the difference.
	// Foretell {1}{B}
	for (int i = 0; i < 2; ++i)
	{
		CTargetSpell* pSpell = AddPlayerSorcery(this, i == 0 ? _T("3") BLACK_MANA_TEXT : _T("1") BLACK_MANA_TEXT, &CSkullRaidCard::BeforeResolution);
		pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
		if (i == 1)
			m_Foretell.SetForetoldSpell(pSpell);
	}
}

bool CSkullRaidCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;
	CZone* pHand = pOpponent->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	DiscardCards(GetGame(), pOpponent, 2);
	int nDiscarded = nBefore - pHand->GetSize();
	if (nDiscarded < 2)
		DrawCards(GetGame(), pAction->GetController(), 2 - nDiscarded);
	return false;
}

//____________________________________________________________________________
//
CStarnheimUnleashedCard::CStarnheimUnleashedCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Starnheim Unleashed"), CardType::Sorcery, nID)
	, m_Foretell(this)
{
	// Create a 4/4 white Angel Warrior creature token with flying and vigilance.
	AddSorcery(this, _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CStarnheimUnleashedCard::BeforeResolution);

	// Foretell {X}{X}{W}: if this spell was foretold, create X of those tokens instead.
	counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, WHITE_MANA_TEXT));
	cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, TRUE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStarnheimUnleashedCard::BeforeForetold));
	m_Foretell.SetForetoldSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

bool CStarnheimUnleashedCard::BeforeResolution(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), ANGEL_WARRIOR_A_TOKEN_NAME, ANGEL_WARRIOR_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CStarnheimUnleashedCard::BeforeForetold(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
		CTokenCreationModifier(GetGame(), ANGEL_WARRIOR_A_TOKEN_NAME, ANGEL_WARRIOR_A_TOKEN_ID, nX).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CStruggleForSkemfarCard::CStruggleForSkemfarCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Struggle for Skemfar"), CardType::Sorcery, nID)
	, m_Foretell(this)
{
	// Put a +1/+1 counter on target creature you control. Then that creature fights up to one target creature you don't control.
	AddFightSpell(_T("3") GREEN_MANA_TEXT, FALSE);
	// Foretell {G}
	AddFightSpell(GREEN_MANA_TEXT, TRUE);
}

void CStruggleForSkemfarCard::AddFightSpell(LPCTSTR strCost, BOOL bForetold)
{
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, strCost,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStruggleForSkemfarCard::BeforeResolution));
	if (bForetold)
		m_Foretell.SetForetoldSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

bool CStruggleForSkemfarCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pMine;
	CCard* pTheirs;
	GetDoubleTargets(pAction, pMine, pTheirs);
	if (!pMine)
		return false;
	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pMine);
	if (pTheirs)
		Fight(pMine, pTheirs);
	return false;
}

//____________________________________________________________________________
//
CTundraFumaroleCard::CTundraFumaroleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tundra Fumarole"), CardType::Sorcery | CardType::Snow, nID)
{
	// Tundra Fumarole deals 4 damage to target creature or planeswalker. Add {C} for each {S} spent to cast this spell. Until end
	// of turn, you don't lose this mana as steps and phases end.
	// Partial: the {C} is the number of snow lands you control (up to 3), and it's lost as steps and phases end.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("1") RED_MANA_TEXT RED_MANA_TEXT, Characteristic::Negative, &CTundraFumaroleCard::BeforeResolution);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
}

bool CTundraFumaroleCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard)
		DealDamageToCreatureOrPlaneswalker(this, pCard, 4);

	int nMana = CountSnowLands(pAction->GetController(), 3);
	if (nMana > 0)
	{
		CString strMana;
		for (int i = 0; i < nMana; ++i)
			strMana += _T("1");
		CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool((LPCTSTR)strMana)).ApplyTo(pAction->GetController());
	}
	return false;
}

//____________________________________________________________________________
//
CWeighDownCard::CWeighDownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Weigh Down"), CardType::Sorcery, nID)
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// As an additional cost to cast this spell, exile a creature card from your graveyard. Target creature gets -3/-3 until end of
	// turn.
	CTargetSpell* pSpell = AddCreatureSorcery(this, BLACK_MANA_TEXT, Characteristic::Negative, &CWeighDownCard::BeforeResolution);
	pSpell->GetCost().AddExileGraveyardCardCost(1, &m_CreatureCardFilter);
}

bool CWeighDownCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -3, -3);
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAbsorbIdentityCard::CAbsorbIdentityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Absorb Identity"), CardType::Instant, nID)
{
	// Return target creature to its owner's hand. You may have Shapeshifters you control become copies of that creature until end
	// of turn.
	// Partial: the Shapeshifters don't become copies.
	AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT, Characteristic::Negative, &CAbsorbIdentityCard::BeforeResolution);
}

bool CAbsorbIdentityCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CArmedAndArmoredCard::CArmedAndArmoredCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Armed and Armored"), CardType::Instant, nID)
	, m_DwarfSelection(pGame, CSelectionSupport::SelectionCallback(this, &CArmedAndArmoredCard::OnDwarfSelected))
{
	// Vehicles you control become artifact creatures until end of turn. Choose a Dwarf you control. Attach any number of Equipment
	// you control to it.
	// Partial: every Equipment you control is attached to the chosen Dwarf.
	AddInstant(this, _T("1") WHITE_MANA_TEXT, &CArmedAndArmoredCard::BeforeResolution);
}

bool CArmedAndArmoredCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);

	// Vehicles you control become artifact creatures until end of turn (as if they were crewed)
	CCountedCardContainer vehicles;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (CCrewSupport::Find(pBattlefield->GetAt(i)) && !pBattlefield->GetAt(i)->GetCardType().IsCreature())
			vehicles.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < vehicles.GetSize(); ++i)
		CCrewSupport::Find(vehicles.GetAt(i))->Animate(pController);

	CCountedCardContainer dwarves;
	GetCreaturesOfType(GetGame(), pController, CREATURE_TYPE(Dwarf), dwarves);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < dwarves.GetSize(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)dwarves.GetAt(i);
		entry.cpAssociatedCard = dwarves.GetAt(i);
		entry.strText.Format(_T("Attach your Equipment to %s"), dwarves.GetAt(i)->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_DwarfSelection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CArmedAndArmoredCard::OnDwarfSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pDwarf = (CCard*)it->dwContext;
		CZone* pBattlefield = pSelectionPlayer->GetZoneById(ZoneId::Battlefield);
		CCountedCardContainer equipment;
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (CardTypeComparer(CardType::Equipment, false)(pBattlefield->GetAt(i)))
				equipment.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
		for (int i = 0; i < equipment.GetSize(); ++i)
			AttachEquipment(equipment.GetAt(i), pDwarf);
	}
}

//____________________________________________________________________________
//
CBeholdTheMultiverseCard::CBeholdTheMultiverseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Behold the Multiverse"), CardType::Instant, nID)
	, m_Foretell(this)
{
	// Scry 2, then draw two cards. Foretell {1}{U}
	AddInstant(this, _T("3") BLUE_MANA_TEXT, &CBeholdTheMultiverseCard::BeforeResolution);
	m_Foretell.SetForetoldSpell(AddInstant(this, _T("1") BLUE_MANA_TEXT, &CBeholdTheMultiverseCard::BeforeResolution));
}

bool CBeholdTheMultiverseCard::BeforeResolution(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CDemonBoltCard::CDemonBoltCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Demon Bolt"), CardType::Instant, nID)
	, m_Foretell(this)
{
	// Demon Bolt deals 4 damage to target creature or planeswalker. Foretell {R}
	AddCreatureOrPlaneswalkerInstant(this, _T("2") RED_MANA_TEXT, &CDemonBoltCard::BeforeResolution);
	m_Foretell.SetForetoldSpell(AddCreatureOrPlaneswalkerInstant(this, RED_MANA_TEXT, &CDemonBoltCard::BeforeResolution));
}

bool CDemonBoltCard::BeforeResolution(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 4);
	return false;
}

//____________________________________________________________________________
//
CDemonicGiftsCard::CDemonicGiftsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Demonic Gifts"), CardType::Instant, nID)
	, m_pTarget(NULL)
	, m_nTurn(-1)
{
	// Until end of turn, target creature gets +2/+0 and gains "When this creature dies, return it to the battlefield under its
	// owner's control."
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Positive, &CDemonicGiftsCard::BeforePump);

	// The granted ability: a trigger of this card in the graveyard that remembers the creature until end of turn (as Abnormal
	// Endurance in M19)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDemonicGiftsCard::SetTriggerContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDemonicGiftsCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CDemonicGiftsCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	PumpCreature(pCard, +2, +0);
	m_pTarget = pCard;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CDemonicGiftsCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pTarget && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CDemonicGiftsCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = m_pTarget;
	m_pTarget = NULL;
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CDepartTheRealmCard::CDepartTheRealmCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Depart the Realm"), CardType::Instant, nID)
	, m_Foretell(this)
{
	// Return target nonland permanent to its owner's hand. Foretell {U}
	AddMoveInstant(this, _T("1") BLUE_MANA_TEXT, new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
		ZoneId::Hand, MoveType::Others);
	m_Foretell.SetForetoldSpell(AddMoveInstant(this, BLUE_MANA_TEXT, new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
		ZoneId::Hand, MoveType::Others));
}

//____________________________________________________________________________
//
CElvenAmbushCard::CElvenAmbushCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Elven Ambush"), CardType::Instant, nID)
{
	// Create a 1/1 green Elf Warrior creature token for each Elf you control.
	AddInstant(this, _T("3") GREEN_MANA_TEXT, &CElvenAmbushCard::BeforeResolution);
}

bool CElvenAmbushCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer elves;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Elf), elves);
	if (elves.GetSize() > 0)
		CTokenCreationModifier(GetGame(), ELF_WARRIOR_D_TOKEN_NAME, ELF_WARRIOR_D_TOKEN_ID, elves.GetSize()).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFeedTheSerpentCard::CFeedTheSerpentCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Feed the Serpent"), CardType::Instant, nID)
{
	// Exile target creature or planeswalker.
	AddCreatureOrPlaneswalkerInstant(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CFeedTheSerpentCard::BeforeResolution);
}

bool CFeedTheSerpentCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CFrostBiteCard::CFrostBiteCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Frost Bite"), CardType::Instant | CardType::Snow, nID)
{
	// Frost Bite deals 2 damage to target creature or planeswalker. If you control three or more snow permanents, it deals 3 damage
	// instead.
	AddCreatureOrPlaneswalkerInstant(this, RED_MANA_TEXT, &CFrostBiteCard::BeforeResolution);
}

bool CFrostBiteCard::BeforeResolution(CAbilityAction* pAction)
{
	int nDamage = CountSnowPermanents(pAction->GetController()) >= 3 ? 3 : 2;
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), nDamage);
	return false;
}

//____________________________________________________________________________
//
CGravenLoreCard::CGravenLoreCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Graven Lore"), CardType::Instant | CardType::Snow, nID)
{
	// Scry X, where X is the amount of {S} spent to cast this spell, then draw three cards.
	// Partial: X is the number of snow lands you control (up to 5).
	AddInstant(this, _T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CGravenLoreCard::BeforeResolution);
}

bool CGravenLoreCard::BeforeResolution(CAbilityAction* pAction)
{
	int nX = CountSnowLands(pAction->GetController(), 5);
	if (nX > 0)
		CScryModifier(GetGame(), nX, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CIronVerdictCard::CIronVerdictCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Iron Verdict"), CardType::Instant, nID)
	, m_Foretell(this)
{
	// Iron Verdict deals 5 damage to target tapped creature. Foretell {W}
	for (int i = 0; i < 2; ++i)
	{
		CTargetSpell* pSpell = AddCreatureInstant(this, i == 0 ? _T("2") WHITE_MANA_TEXT : WHITE_MANA_TEXT, Characteristic::Negative,
			&CIronVerdictCard::BeforeResolution);
		pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new TappedComparer);
		if (i == 1)
			m_Foretell.SetForetoldSpell(pSpell);
	}
}

bool CIronVerdictCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard)
		DealDamageToCreature(this, pCard, 5);
	return false;
}

//____________________________________________________________________________
//
CKayasOnslaughtCard::CKayasOnslaughtCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Kaya's Onslaught"), CardType::Instant, nID)
	, m_Foretell(this)
{
	// Target creature gets +1/+1 and gains double strike until end of turn. Foretell {W}
	AddPumpInstant(this, _T("2") WHITE_MANA_TEXT, 1, 1, CreatureKeyword::DoubleStrike);
	m_Foretell.SetForetoldSpell(AddPumpInstant(this, WHITE_MANA_TEXT, 1, 1, CreatureKeyword::DoubleStrike));
}

//____________________________________________________________________________
//
CMammothGrowthCard::CMammothGrowthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mammoth Growth"), CardType::Instant, nID)
	, m_Foretell(this)
{
	// Target creature gets +4/+4 until end of turn. Foretell {G}
	AddPumpInstant(this, _T("2") GREEN_MANA_TEXT, 4, 4);
	m_Foretell.SetForetoldSpell(AddPumpInstant(this, GREEN_MANA_TEXT, 4, 4));
}

//____________________________________________________________________________
//
COpenTheOmenpathsCard::COpenTheOmenpathsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Open the Omenpaths"), CardType::Instant, nID)
{
	// Choose one -
	// - Add two mana of any one color and two mana of any other color. Spend this mana only to cast creature or enchantment spells.
	//   (one version for each pair of colors; partial: the mana can be spent on anything)
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
		for (int j = i + 1; j < 5; ++j)
		{
			CString strMana;
			strMana += colors[i];
			strMana += colors[i];
			strMana += colors[j];
			strMana += colors[j];

			CGenericSpell* pSpell = AddInstant(this, _T("2") RED_MANA_TEXT, &COpenTheOmenpathsCard::BeforeMana);
			CString strText;
			strText.Format(_T("Add %s. Casts"), (LPCTSTR)strMana);
			pSpell->SetAbilityText(strText);
			if (!m_ManaSpells.empty())
				pSpell->SetMainSpell(FALSE);
			m_ManaSpells.push_back(pSpell);
			m_Mana.push_back(strMana);
		}

	// - Creatures you control get +1/+0 until end of turn.
	CGenericSpell* pSpell = AddInstant(this, _T("2") RED_MANA_TEXT, &COpenTheOmenpathsCard::BeforePump);
	pSpell->SetAbilityText(_T("Creatures you control get +1/+0 until end of turn. Casts"));
	pSpell->SetMainSpell(FALSE);
}

bool COpenTheOmenpathsCard::BeforeMana(CAbilityAction* pAction)
{
	for (size_t i = 0; i < m_ManaSpells.size(); ++i)
		if (m_ManaSpells[i] == pAction->GetAbility())
		{
			CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool((LPCTSTR)m_Mana[i])).ApplyTo(pAction->GetController());
			break;
		}
	return true;
}

bool COpenTheOmenpathsCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 0);
	return true;
}

//____________________________________________________________________________
//
CPoisonTheCupCard::CPoisonTheCupCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Poison the Cup"), CardType::Instant, nID)
	, m_Foretell(this)
{
	// Destroy target creature. If this spell was foretold, scry 2. Foretell {1}{B}
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Characteristic::Negative, &CPoisonTheCupCard::BeforeResolution);
	m_Foretell.SetForetoldSpell(
		AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &CPoisonTheCupCard::BeforeResolution));
}

bool CPoisonTheCupCard::BeforeResolution(CAbilityAction* pAction)
{
	DestroyPermanent(pAction->GetAssociatedCard(), pAction->GetController());
	if (m_Foretell.IsForetold())
		CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CProvokeTheTrollsCard::CProvokeTheTrollsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Provoke the Trolls"), CardType::Instant, nID)
{
	// Provoke the Trolls deals 3 damage to any target. If a creature is dealt damage this way, it gets +5/+0 until end of turn.
	CTargetSpell* pSpell = AddCreatureOrPlaneswalkerInstant(this, _T("3") RED_MANA_TEXT, &CProvokeTheTrollsCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludePlayers(TRUE);
}

bool CProvokeTheTrollsCard::BeforeResolution(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 3);
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetCardType().IsCreature())
		PumpCreature(pCard, 5, 0);
	return false;
}

//____________________________________________________________________________
//
CRaiseTheDraugrCard::CRaiseTheDraugrCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Raise the Draugr"), CardType::Instant, nID)
{
	// Choose one -
	// - Return target creature card from your graveyard to your hand.
	// - Return two target creature cards that share a creature type from your graveyard to your hand. (the shared creature type
	//   is checked as it resolves)
	for (int i = 0; i < 2; ++i)
	{
		CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Positive,
			i == 0 ? &CRaiseTheDraugrCard::BeforeOne : &CRaiseTheDraugrCard::BeforeTwo);
		pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
		pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
		pSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
		pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		if (i == 1)
		{
			pSpell->GetTargeting()->SetSubjectCount(2, 2);
			pSpell->SetAbilityText(_T("Return two target creature cards that share a creature type. Casts"));
			pSpell->SetMainSpell(FALSE);
		}
		else
			pSpell->SetAbilityText(_T("Return target creature card. Casts"));
	}
}

bool CRaiseTheDraugrCard::BeforeOne(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

bool CRaiseTheDraugrCard::BeforeTwo(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	if (cards.GetSize() != 2)
		return false;

	CCreatureCard* pCard1 = dynamic_cast<CCreatureCard*>(cards.GetAt(0));
	CCreatureCard* pCard2 = dynamic_cast<CCreatureCard*>(cards.GetAt(1));
	if (!pCard1 || !pCard2)
		return false;
	BOOL bShare = pCard1->GetCardKeyword()->HasChangeling() || pCard2->GetCardKeyword()->HasChangeling() ||
		(pCard1->GetCreatureType() & pCard2->GetCreatureType()).GetSize() > 0;
	if (!bShare)
		return false;

	for (int i = 0; i < 2; ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CRiseOfTheDreadMarnCard::CRiseOfTheDreadMarnCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rise of the Dread Marn"), CardType::Instant, nID)
	, m_Foretell(this)
	, m_nTurn(-1)
	, m_nDied(0)
{
	// Create X 2/2 black Zombie Berserker creature tokens, where X is the number of nontoken creatures that died this turn.
	// Foretell {B}
	AddInstant(this, _T("2") BLACK_MANA_TEXT, &CRiseOfTheDreadMarnCard::BeforeResolution);
	m_Foretell.SetForetoldSpell(AddInstant(this, BLACK_MANA_TEXT, &CRiseOfTheDreadMarnCard::BeforeResolution));

	// (counts the nontoken creatures that die this turn, in any zone, without triggering, as Brought Back in M20)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRiseOfTheDreadMarnCard::SetDiesContext));
	AddAbility(cpAbility.GetPointer());
}

bool CRiseOfTheDreadMarnCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || CardTypeComparer(CardType::Token, false)(pCard))
		return false;
	if (m_nTurn != GetGame()->GetGameTurnNumber())
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nDied = 0;
	}
	++m_nDied;
	return false;
}

bool CRiseOfTheDreadMarnCard::BeforeResolution(CAbilityAction* pAction)
{
	int nX = (m_nTurn == GetGame()->GetGameTurnNumber()) ? m_nDied : 0;
	if (nX > 0)
		CTokenCreationModifier(GetGame(), ZOMBIE_BERSERKER_A_TOKEN_NAME, ZOMBIE_BERSERKER_A_TOKEN_ID, nX).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRunAshoreCard::CRunAshoreCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Run Ashore"), CardType::Instant, nID)
	, m_PlaceSelection(pGame, CSelectionSupport::SelectionCallback(this, &CRunAshoreCard::OnPlaceSelected))
{
	// Choose one or both -
	// - The owner of target nonland permanent puts it on their choice of the top or bottom of their library.
	// - Return target nonland permanent to its owner's hand.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Characteristic::Negative, &CRunAshoreCard::BeforeLibrary);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pSpell->SetAbilityText(_T("Put target nonland permanent on the top or bottom of its owner's library. Casts"));

	pSpell = AddCreatureInstant(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Characteristic::Negative, &CRunAshoreCard::BeforeBounce);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pSpell->SetAbilityText(_T("Return target nonland permanent to its owner's hand. Casts"));
	pSpell->SetMainSpell(FALSE);

	counted_ptr<CDoubleTargetSpell> cpBoth(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE, _T("")));
	cpBoth->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
	cpBoth->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpBoth->SetAbilityText(_T("Both modes (library, then hand). Casts"));
	cpBoth->SetMainSpell(FALSE);
	cpBoth->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRunAshoreCard::BeforeBoth));
	AddSpell(cpBoth.GetPointer());
}

void CRunAshoreCard::AskTopOrBottom(CCard* pCard)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;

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
		entry.dwContext = 2;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s on the bottom of your library"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_PlaceSelection.AddSelectionRequest(entries, 1, 1, NULL, pCard->GetOwner(), (DWORD)pCard);
}

void CRunAshoreCard::OnPlaceSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || !pCard || pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer);
		if (it->dwContext == 2)
			pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
	}
}

bool CRunAshoreCard::BeforeLibrary(CAbilityAction* pAction)
{
	AskTopOrBottom(pAction->GetAssociatedCard());
	return false;
}

bool CRunAshoreCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

bool CRunAshoreCard::BeforeBoth(CAbilityAction* pAction)
{
	CCard* pLibrary;
	CCard* pHand;
	GetDoubleTargets(pAction, pLibrary, pHand);
	if (pHand && pHand != pLibrary)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pHand);
	AskTopOrBottom(pLibrary);
	return false;
}

//____________________________________________________________________________
//
CSawItComingCard::CSawItComingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Saw It Coming"), CardType::Instant, nID)
	, m_Foretell(this)
{
	// Counter target spell. Foretell {1}{U}
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant,
				i == 0 ? _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT : _T("1") BLUE_MANA_TEXT, new TrueCardComparer));
		if (i == 1)
			m_Foretell.SetForetoldSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CSmashingSuccessCard::CSmashingSuccessCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Smashing Success"), CardType::Instant, nID)
{
	// Destroy target artifact or land. If an artifact is destroyed this way, create a Treasure token.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("3") RED_MANA_TEXT, Characteristic::Negative, &CSmashingSuccessCard::BeforeResolution);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Land, false));
}

bool CSmashingSuccessCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	BOOL bArtifact = CardTypeComparer(CardType::Artifact, false)(pCard);
	DestroyPermanent(pCard, pAction->GetController());
	if (bArtifact && pCard->GetZoneId() != ZoneId::Battlefield)
		CreateTreasure(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CSnakeskinVeilCard::CSnakeskinVeilCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Snakeskin Veil"), CardType::Instant, nID)
{
	// Put a +1/+1 counter on target creature you control. It gains hexproof until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CSnakeskinVeilCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CSnakeskinVeilCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	GainCardKeyword(pCard, CardKeyword::Hexproof);
	return false;
}

//____________________________________________________________________________
//
CSquashCard::CSquashCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Squash"), CardType::Instant, nID)
{
	// This spell costs {3} less to cast if you control a Giant. (two versions, as Academy Journeymage)
	// Squash deals 6 damage to target creature or planeswalker.
	CTargetSpell* pSpell = AddCreatureOrPlaneswalkerInstant(this, _T("4") RED_MANA_TEXT, &CSquashCard::BeforeResolution);
	AddPlayableIf(this, pSpell, &CSquashCard::NoGiant);

	pSpell = AddCreatureOrPlaneswalkerInstant(this, _T("1") RED_MANA_TEXT, &CSquashCard::BeforeResolution);
	pSpell->SetMainSpell(FALSE);
	AddPlayableIf(this, pSpell, &CSquashCard::ControlsGiant);
}

bool CSquashCard::BeforeResolution(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 6);
	return false;
}

BOOL CSquashCard::ControlsGiant(BOOL bIncludeTricks)
{
	CCountedCardContainer giants;
	GetCreaturesOfType(GetGame(), GetController(), CREATURE_TYPE(Giant), giants);
	return giants.GetSize() > 0;
}

BOOL CSquashCard::NoGiant(BOOL bIncludeTricks)
{
	return !ControlsGiant(bIncludeTricks);
}

//____________________________________________________________________________
//
CTergridsShadowCard::CTergridsShadowCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tergrid's Shadow"), CardType::Instant, nID)
	, m_Foretell(this)
{
	// Each player sacrifices two creatures. Foretell {2}{B}{B}
	AddInstant(this, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CTergridsShadowCard::BeforeResolution);
	m_Foretell.SetForetoldSpell(AddInstant(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CTergridsShadowCard::BeforeResolution));
}

bool CTergridsShadowCard::BeforeResolution(CAbilityAction* pAction)
{
	const CCardFilter* pCreatures = CCardFilter::GetFilter(_T("creatures"));
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		int nCount = pCreatures->CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
		if (nCount > 2)
			nCount = 2;
		if (nCount > 0)
			ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, nCount, nCount, pCreatures, ZoneId::Graveyard, MoveType::Sacrifice);
	}
	return true;
}

//____________________________________________________________________________
//
CWarhornBlastCard::CWarhornBlastCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Warhorn Blast"), CardType::Instant, nID)
	, m_Foretell(this)
{
	// Creatures you control get +2/+1 until end of turn. Foretell {2}{W}
	AddInstant(this, _T("4") WHITE_MANA_TEXT, &CWarhornBlastCard::BeforeResolution);
	m_Foretell.SetForetoldSpell(AddInstant(this, _T("2") WHITE_MANA_TEXT, &CWarhornBlastCard::BeforeResolution));
}

bool CWarhornBlastCard::BeforeResolution(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 2, 1);
	return true;
}

//____________________________________________________________________________
//
CWingsOfTheCosmosCard::CWingsOfTheCosmosCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wings of the Cosmos"), CardType::Instant, nID)
{
	// Target creature gets +1/+3 and gains flying until end of turn. Untap it.
	AddCreatureInstant(this, WHITE_MANA_TEXT, Characteristic::Positive, &CWingsOfTheCosmosCard::BeforeResolution);
}

bool CWingsOfTheCosmosCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pCard, 1, 3, CreatureKeyword::Flying);
	CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAxgardBraggartCard::CAxgardBraggartCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Axgard Braggart"), CardType::Creature, CREATURE_TYPE2(Dwarf, Warrior), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
	, m_Boast(this)
{
	// Boast - {1}{W}: Untap this creature. Put a +1/+1 counter on it.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") WHITE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Boast - Untap this creature. Put a +1/+1 counter on it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAxgardBraggartCard::BeforeBoast));
	m_Boast.SetBoastAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CAxgardBraggartCard::BeforeBoast(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CCardOrientationModifier(FALSE).ApplyTo(this);
	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

CBattershieldWarriorCard::CBattershieldWarriorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Battershield Warrior"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Boast(this)
{
	// Boast - {1}{W}: Creatures you control get +1/+1 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") WHITE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Boast - Creatures you control get +1/+1 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBattershieldWarriorCard::BeforeBoast));
	m_Boast.SetBoastAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CBattershieldWarriorCard::BeforeBoast(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1);
	return true;
}

CGoldmawChampionCard::CGoldmawChampionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goldmaw Champion"), CardType::Creature, CREATURE_TYPE2(Dwarf, Warrior), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_Boast(this)
{
	// Boast - {1}{W}: Tap target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoldmawChampionCard::BeforeBoast));
	m_Boast.SetBoastAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CGoldmawChampionCard::BeforeBoast(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

CUsherOfTheFallenCard::CUsherOfTheFallenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Usher of the Fallen"), CardType::Creature, CREATURE_TYPE2(Spirit, Warrior), nID,
		WHITE_MANA_TEXT, Power(2), Life(1))
	, m_Boast(this)
{
	// Boast - {1}{W}: Create a 1/1 white Human Warrior creature token.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") WHITE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Boast - Create a 1/1 white Human Warrior creature token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUsherOfTheFallenCard::BeforeBoast));
	m_Boast.SetBoastAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CUsherOfTheFallenCard::BeforeBoast(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_WARRIOR_B_TOKEN_NAME, HUMAN_WARRIOR_B_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBattlefieldRaptorCard::CBattlefieldRaptorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Battlefield Raptor"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		WHITE_MANA_TEXT, Power(1), Life(2))
{
	// Flying, first strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);
}

CBeskirShieldmateCard::CBeskirShieldmateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Beskir Shieldmate"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// When this creature dies, create a 1/1 white Human Warrior creature token.
	AddDiesTrigger(this, &CBeskirShieldmateCard::BeforeToken);
}

bool CBeskirShieldmateCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_WARRIOR_B_TOKEN_NAME, HUMAN_WARRIOR_B_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

CClarionSpiritCard::CClarionSpiritCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Clarion Spirit"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you cast your second spell each turn, create a 1/1 white Spirit creature token with flying.
	AddSecondSpellTrigger(this, &CClarionSpiritCard::SetSecondSpellContext, &CClarionSpiritCard::BeforeToken);
}

bool CClarionSpiritCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CClarionSpiritCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), SPIRIT_S_TOKEN_NAME, SPIRIT_S_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

CCodespellClericCard::CCodespellClericCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Codespell Cleric"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
	, m_bSecondSpell(FALSE)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CCodespellClericCard::OnZoneChanged))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, if it was the second spell you cast this turn, put a +1/+1 counter on target creature.
	// (whether it was the second spell is remembered as it's cast: the card is put onto the stack before the count of spells
	// cast this turn is increased)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCodespellClericCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCodespellClericCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

void CCodespellClericCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this && pToZone && pToZone->GetZoneId() == ZoneId::Stack && moveType == MoveType::Cast)
		m_bSecondSpell = GetController() && GetController()->GetTurnCastedSpellCount() == 1;
}

bool CCodespellClericCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && m_bSecondSpell;
}

bool CCodespellClericCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

CDoomskarOracleCard::CDoomskarOracleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Doomskar Oracle"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
	, m_Foretell(this)
{
	// Whenever you cast your second spell each turn, you gain 2 life.
	AddSecondSpellTrigger(this, &CDoomskarOracleCard::SetSecondSpellContext, &CDoomskarOracleCard::BeforeGainLife);

	// Foretell {W}
	m_Foretell.AddForetoldSpell(WHITE_MANA_TEXT);
}

bool CDoomskarOracleCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CDoomskarOracleCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

CGiantOxCard::CGiantOxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Giant Ox"), CardType::Creature, CREATURE_TYPE(Ox), nID,
		_T("1") WHITE_MANA_TEXT, Power(0), Life(6))
{
	// This creature crews Vehicles using its toughness rather than its power.
	// Not implemented: the crew ability uses the power of the creatures.
}

CGloriousProtectorCard::CGloriousProtectorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Glorious Protector"), CardType::Creature, CREATURE_TYPE2(Angel, Cleric), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(4))
	, m_Foretell(this)
	, m_CreatureSelection(pGame, CSelectionSupport::SelectionCallback(this, &CGloriousProtectorCard::OnCreaturesSelected))
{
	// Flash, flying
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, you may exile any number of non-Angel creatures you control until this creature leaves the
	// battlefield.
	AddEnterTrigger(this, &CGloriousProtectorCard::BeforeExile, true);
	AddLeaveTrigger(this, &CGloriousProtectorCard::BeforeReturn);

	// Foretell {2}{W}
	m_Foretell.AddForetoldSpell(_T("2") WHITE_MANA_TEXT);
}

bool CGloriousProtectorCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		if (pCard == this || CreatureTypeComparer(CREATURE_TYPE(Angel), false)(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_CreatureSelection.AddSelectionRequest(entries, 0, (int)entries.size(), NULL, pAction->GetController());
	return true;
}

void CGloriousProtectorCard::OnCreaturesSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			ExileUntilLeaves(m_Exiled, (CCard*)it->dwContext, pSelectionPlayer);
}

bool CGloriousProtectorCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

CGodsHallGuardianCard::CGodsHallGuardianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gods' Hall Guardian"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("5") WHITE_MANA_TEXT, Power(3), Life(6))
	, m_Foretell(this)
{
	// Vigilance. Foretell {3}{W}
	GetCreatureKeyword()->AddVigilance(FALSE);
	m_Foretell.AddForetoldSpell(_T("3") WHITE_MANA_TEXT);
}

//____________________________________________________________________________
//
CHalvarGodOfBattleCard::CHalvarGodOfBattleCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Sword of the Realms"), CardType::Artifact | CardType::Equipment | CardType::Legendary | CardType::White, 2,
		pGame, _T("Halvar, God of Battle"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
	, m_pDoubleStrike(NULL)
{
	// Creatures you control that are enchanted or equipped have double strike. (only the front face, see UpdateFaceStatics)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new EnchantedOrEquippedCreatureComparer,
				Power(+0), Life(+0), CreatureKeyword::DoubleStrike));
		cpAbility->SetAffectControllerCardsOnly();
		m_pDoubleStrike = cpAbility.GetPointer();
		AddAbility(cpAbility.GetPointer());
	}
	AddFaceStaticsTrigger(this, &CHalvarGodOfBattleCard::SetFaceContext);

	// At the beginning of each combat, you may attach target Aura or Equipment attached to a creature you control to target
	// creature you control.
	// Not implemented: the engine can't move an Aura from one creature to another.

	// Sword of the Realms {1}{W} (Legendary Artifact - Equipment): Equipped creature gets +2/+0 and has vigilance. Whenever
	// equipped creature dies, return it to its owner's hand. Equip {1}{W}
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Artifact, _T("1") WHITE_MANA_TEXT, TRUE));
		cpSpell->SetAbilityText(_T("Casts Sword of the Realms"));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("1") WHITE_MANA_TEXT));
		AddEquipBonus(cpAbility.GetPointer(), this, 2, 0, CreatureKeyword::Vigilance);
		SetFace(cpAbility.GetPointer(), FALSE);
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHalvarGodOfBattleCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHalvarGodOfBattleCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHalvarGodOfBattleCard::SetFaceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	std::vector<CEnchantment*> front(1, m_pDoubleStrike), back;
	UpdateFaceStatics(IsBackFaceUp(), front, back);
	return false;
}

bool CHalvarGodOfBattleCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!IsBackFaceUp() || !pCard || pCard != GetEquippedOn())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CHalvarGodOfBattleCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)(DWORD)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return true;
}

CSwordOfTheRealmsCard::CSwordOfTheRealmsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sword of the Realms"), CardType::Artifact | CardType::Equipment | CardType::Legendary, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// The back face of Halvar, God of Battle (its abilities are in that card)
}

//____________________________________________________________________________
//
CMasterSkaldCard::CMasterSkaldCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Master Skald"), CardType::Creature, CREATURE_TYPE2(Dwarf, Warrior), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(4))
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// When this creature enters, you may exile a creature card from your graveyard. If you do, return target artifact or
	// enchantment card from your graveyard to your hand. (the target is chosen as it triggers)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMasterSkaldCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CMasterSkaldCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nBefore = m_CreatureCardFilter.CountIncluded(pGraveyard->GetCardContainer());
	if (!pCard || nBefore == 0)
		return false;

	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_CreatureCardFilter, ZoneId::Exile, MoveType::Others);
	if (m_CreatureCardFilter.CountIncluded(pGraveyard->GetCardContainer()) < nBefore && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CReidaneGodOfTheWorthyCard::CReidaneGodOfTheWorthyCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CFlyingCreatureCard>(_T("Valkmira, Protector's Shield"), CardType::Artifact | CardType::Legendary | CardType::White, 4,
		pGame, _T("Reidane, God of the Worthy"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_SnowLandFilter(_T("a snow land"), _T("snow lands"),
		new AndCardComparer(new CardTypeComparer(CardType::Snow, false), new CardTypeComparer(CardType::_Land, false)))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Snow lands your opponents control enter tapped. (as Kismet; only the front face, see UpdateFaceStatics)
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::InPlayTapped, (int)&m_SnowLandFilter));
		cpAbility->SetAffectOpponentsOnly();
		m_FrontStatics.push_back(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
	// Noncreature spells your opponents cast with mana value 4 or greater cost {2} more to cast. (as Thalia)
	{
		counted_ptr<CConsExtraManaEnchantment> cpAbility(
			::CreateObject<CConsExtraManaEnchantment>(this,
				new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)),
					new ConvertedManaCostComparer<std::greater_equal<int>>(4)),
				_T("2")));
		cpAbility->SetAffectOpponentCardsOnly();
		m_FrontStatics.push_back(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
	AddFaceStaticsTrigger(this, &CReidaneGodOfTheWorthyCard::SetFaceContext);

	// Valkmira, Protector's Shield {3}{W} (Legendary Artifact): If a source an opponent controls would deal damage to you or a
	// permanent you control, prevent 1 of that damage. Whenever you or another permanent you control becomes the target of a
	// spell or ability an opponent controls, counter that spell or ability unless its controller pays {1}.
	// Not implemented: the engine has no damage prevention of this kind nor counters abilities (the back face has no abilities).
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Artifact, _T("3") WHITE_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts Valkmira, Protector's Shield"));
	SetBackFaceSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

bool CReidaneGodOfTheWorthyCard::SetFaceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	std::vector<CEnchantment*> back;
	UpdateFaceStatics(IsBackFaceUp(), m_FrontStatics, back);
	return false;
}

CValkmiraProtectorsShieldCard::CValkmiraProtectorsShieldCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Valkmira, Protector's Shield"), CardType::Artifact | CardType::Legendary, nID,
		_T("3") WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// The back face of Reidane, God of the Worthy (its abilities are in that card)
}

//____________________________________________________________________________
//
CResplendentMarshalCard::CResplendentMarshalCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Resplendent Marshal"), CardType::Creature, CREATURE_TYPE2(Angel, Warrior), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CResplendentMarshalCard::OnCardSelected))
{
	// When this creature enters or dies, you may exile another creature card from your graveyard. When you do, put a +1/+1
	// counter on each creature you control other than this creature that shares a creature type with the exiled card.
	AddEnterTrigger(this, &CResplendentMarshalCard::BeforeExile, true);
	AddDiesTrigger(this, &CResplendentMarshalCard::BeforeExile);
}

bool CResplendentMarshalCard::BeforeExile(CAbilityAction* pAction)
{
	CZone* pGraveyard = pAction->GetController()->GetZoneById(ZoneId::Graveyard);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (pCard == this || !CardTypeComparer(CardType::Creature, false)(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_CardSelection.AddSelectionRequest(entries, 0, 1, NULL, pAction->GetController());
	return true;
}

void CResplendentMarshalCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCreatureCard* pExiled = dynamic_cast<CCreatureCard*>((CCard*)it->dwContext);
		if (!pExiled || pExiled->GetZoneId() != ZoneId::Graveyard)
			continue;
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pExiled);

		BOOL bAll = pExiled->GetCardKeyword()->HasChangeling();
		CreatureTypeComparer shares(pExiled->GetCreatureType(), false);
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pSelectionPlayer, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			if (creatures.GetAt(i) != this && (bAll || shares(creatures.GetAt(i))))
				CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures.GetAt(i));
	}
}

CRighteousValkyrieCard::CRighteousValkyrieCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Righteous Valkyrie"), CardType::Creature, CREATURE_TYPE2(Angel, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(4))
{
	// Whenever another Angel or Cleric you control enters, you gain life equal to that creature's toughness. (in nValue1)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new CreatureTypeComparer(CREATURE_TYPE(Angel) | CREATURE_TYPE(Cleric), false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRighteousValkyrieCard::SetEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRighteousValkyrieCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}

	// As long as you have at least 7 life more than your starting life total, creatures you control get +2/+2.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new LifeAboveStartingComparer(7)),
				Power(+2), Life(+2)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRighteousValkyrieCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || pCard == this || !pCreature->GetCardType().IsCreature())
		return false;
	triggerContext.nValue1 = (DWORD)(int)pCreature->GetToughness();
	return true;
}

bool CRighteousValkyrieCard::BeforeGainLife(CAbilityAction* pAction)
{
	int nLife = GetTriggerValue1(pAction);
	if (nLife > 0)
		GainLife(this, pAction->GetController(), nLife);
	return true;
}

CRuneforgeChampionCard::CRuneforgeChampionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Runeforge Champion"), CardType::Creature, CREATURE_TYPE2(Dwarf, Warrior), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_RuneFilter(_T("a Rune card"), _T("Rune cards"), new RuneCardComparer)
{
	// When this creature enters, you may search your library and/or graveyard for a Rune card, reveal it, and put it into your
	// hand. If you search your library this way, shuffle. (the graveyard first; the library if no Rune was taken from there)
	AddEnterTrigger(this, &CRuneforgeChampionCard::BeforeSearch, true);

	// You may pay {1} rather than pay the mana cost for Rune spells you cast.
	// Not implemented: the engine can't give alternative costs to other cards.
}

bool CRuneforgeChampionCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nBefore = m_RuneFilter.CountIncluded(pGraveyard->GetCardContainer());
	if (nBefore > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_RuneFilter, ZoneId::Hand, MoveType::Others);
	if (m_RuneFilter.CountIncluded(pGraveyard->GetCardContainer()) == nBefore)
		SearchToHand(GetGame(), pController, 1, &m_RuneFilter);
	return true;
}

CShepherdOfTheCosmosCard::CShepherdOfTheCosmosCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Shepherd of the Cosmos"), CardType::Creature, CREATURE_TYPE2(Angel, Warrior), nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
	, m_Foretell(this)
{
	// When this creature enters, return target permanent card with mana value 2 or less from your graveyard to the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CShepherdOfTheCosmosCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(
		new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)),
			new ConvertedManaCostComparer<std::less_equal<int>>(2)));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();

	// Foretell {3}{W}
	m_Foretell.AddForetoldSpell(_T("3") WHITE_MANA_TEXT);
}

bool CShepherdOfTheCosmosCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

CSigridGodFavoredCard::CSigridGodFavoredCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sigrid, God-Favored"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Flash. First strike, protection from God creatures
	// Partial: without the protection from God creatures (the engine has protection from colors only).
	GetCardKeyword()->AddFlash(FALSE);
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// When Sigrid enters, exile up to one target attacking or blocking creature until Sigrid leaves the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSigridGodFavoredCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingBlockingCreatureComparer);
	pTargeting->SetSubjectCount(0, 1);
	AddLeaveTrigger(this, &CSigridGodFavoredCard::BeforeReturn);
}

bool CSigridGodFavoredCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CSigridGodFavoredCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

CStalwartValkyrieCard::CStalwartValkyrieCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Stalwart Valkyrie"), CardType::Creature, CREATURE_TYPE2(Angel, Warrior), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(2))
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// You may pay {1}{W} and exile a creature card from your graveyard rather than pay this spell's mana cost. (an alternative
	// spell, as Zahid in Dominaria)
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("1") WHITE_MANA_TEXT, TRUE));
	cpSpell->GetCost().AddExileGraveyardCardCost(1, &m_CreatureCardFilter);
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetAbilityText(_T("Casts paying {1}{W} and exiling a creature card from your graveyard"));
	AddSpell(cpSpell.GetPointer());
}

CStarnheimAspirantCard::CStarnheimAspirantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Starnheim Aspirant"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Angel spells you cast cost {2} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this, new CreatureTypeComparer(CREATURE_TYPE(Angel), false), _T("2")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

CStarnheimCourserCard::CStarnheimCourserCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Starnheim Courser"), CardType::Creature, CREATURE_TYPE(Pegasus), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Artifact and enchantment spells you cast cost {1} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this, new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), _T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

CStorySeekerCard::CStorySeekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Story Seeker"), CardType::Creature, CREATURE_TYPE2(Dwarf, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);
}

CValkyrieHarbingerCard::CValkyrieHarbingerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Valkyrie Harbinger"), CardType::Creature, CREATURE_TYPE2(Angel, Cleric), nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(5))
{
	// Flying, lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// At the beginning of each end step, if you gained 4 or more life this turn, create a 4/4 white Angel creature token with flying
	// and vigilance.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CValkyrieHarbingerCard::SetEndStepContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CValkyrieHarbingerCard::BeforeAngel));
	AddAbility(cpAbility.GetPointer());
}

bool CValkyrieHarbingerCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->GetLifeGainThisTurn() >= Life(4);
}

bool CValkyrieHarbingerCard::BeforeAngel(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), ANGEL_M_TOKEN_NAME, ANGEL_M_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

CWarchanterSkaldCard::CWarchanterSkaldCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Warchanter Skald"), CardType::Creature, CREATURE_TYPE2(Dwarf, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Whenever this creature becomes tapped, if it's enchanted or equipped, create a 2/1 red Dwarf Berserker creature token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
						   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWarchanterSkaldCard::SetTapContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWarchanterSkaldCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CWarchanterSkaldCard::SetTapContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return EnchantedOrEquippedCreatureComparer()(this);
}

bool CWarchanterSkaldCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), DWARF_BERSERKER_A_TOKEN_NAME, DWARF_BERSERKER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

CYouthfulValkyrieCard::CYouthfulValkyrieCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Youthful Valkyrie"), CardType::Creature, CREATURE_TYPE(Angel), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(3))
{
	// Whenever another Angel you control enters, put a +1/+1 counter on this creature.
	AddAnotherTypeEntersTrigger(this, CREATURE_TYPE(Angel), FALSE, &CYouthfulValkyrieCard::BeforeCounter);
}

bool CYouthfulValkyrieCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBattleMammothCard::CBattleMammothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Battle Mammoth"), CardType::Creature, CREATURE_TYPE(Elephant), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(5))
	, m_Foretell(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever a permanent you control becomes the target of a spell or ability an opponent controls, you may draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, TRUE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBattleMammothCard::SetTargetedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBattleMammothCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());

	// Foretell {2}{G}{G}
	m_Foretell.AddForetoldSpell(_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT);
}

bool CBattleMammothCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	return pCard && pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetController() == GetController() &&
		pPlayer && pPlayer != GetController();
}

bool CBattleMammothCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBorealOutriderCard::CBorealOutriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Boreal Outrider"), CardType::Creature | CardType::Snow, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
{
	// Whenever you cast a creature spell, if {S} of any of that spell's colors was spent to cast it, that creature enters with an
	// additional +1/+1 counter on it.
	// Partial: the snow mana is approximated with controlling an untapped snow land as the spell is cast; the counter is put
	// right after it enters (both without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBorealOutriderCard::SetCastContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Stack, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBorealOutriderCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBorealOutriderCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (pCard && CountUntappedSnowLands(GetController()) > 0)
		m_Pending.insert(pCard);
	return false;
}

bool CBorealOutriderCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	std::set<CCard*>::iterator it = m_Pending.find(pCard);
	if (it == m_Pending.end())
		return false;
	m_Pending.erase(it);
	if (pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CCanopyTacticianCard::CCanopyTacticianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Canopy Tactician"), CardType::Creature, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Other Elves you control get +1/+1.
	AddOtherTypeLord(this, CREATURE_TYPE(Elf), 1, CreatureKeyword::Null);

	// {T}: Add {G}{G}{G}.
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());
}

CElderleafMentorCard::CElderleafMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elderleaf Mentor"), CardType::Creature, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, create a 1/1 green Elf Warrior creature token.
	AddEnterTrigger(this, &CElderleafMentorCard::BeforeToken);
}

bool CElderleafMentorCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), ELF_WARRIOR_D_TOKEN_NAME, ELF_WARRIOR_D_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

CElvishWarmasterCard::CElvishWarmasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elvish Warmaster"), CardType::Creature, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_nTurn(-1)
{
	// Whenever one or more other Elves you control enter, create a 1/1 green Elf Warrior creature token. This ability triggers only
	// once each turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Elf), false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CElvishWarmasterCard::SetElfContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElvishWarmasterCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}

	// {5}{G}{G}: Elves you control get +2/+2 and gain deathtouch until end of turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT));
		cpAbility->SetAbilityText(_T("Elves you control get +2/+2 and gain deathtouch until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElvishWarmasterCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CElvishWarmasterCard::SetElfContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this || !pCard->GetCardType().IsCreature())
		return false;
	if (m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CElvishWarmasterCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), ELF_WARRIOR_D_TOKEN_NAME, ELF_WARRIOR_D_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CElvishWarmasterCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer elves;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Elf), elves);
	for (int i = 0; i < elves.GetSize(); ++i)
	{
		PumpCreature(elves.GetAt(i), 2, 2);
		GainCardKeyword(elves.GetAt(i), CardKeyword::Deathtouch);
	}
	return true;
}

//____________________________________________________________________________
//
CEsikaGodOfTheTreeCard::CEsikaGodOfTheTreeCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("The Prismatic Bridge"),
		CardType::GlobalEnchantment | CardType::Legendary | CardType::White | CardType::Blue | CardType::Black | CardType::Red | CardType::Green, 5,
		pGame, _T("Esika, God of the Tree"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(1), Life(4))
{
	// Vigilance. {T}: Add one mana of any color. (the creature face)
	GetCreatureKeyword()->AddVigilance(FALSE);
	AddAnyColorTapAbilities(this, this);

	// Other legendary creatures you control have vigilance and "{T}: Add one mana of any color." (as Dryad of the Ilysian Grove;
	// only the front face, see UpdateFaceStatics)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new CardTypeComparer(CardType::Legendary, false), new NegateCardComparer(new SpecificCardComparer(this))),
				Power(+0), Life(+0), CreatureKeyword::Vigilance));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CEsikaGodOfTheTreeCard::CreateWhiteAbility)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CEsikaGodOfTheTreeCard::CreateBlueAbility)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CEsikaGodOfTheTreeCard::CreateBlackAbility)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CEsikaGodOfTheTreeCard::CreateRedAbility)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CEsikaGodOfTheTreeCard::CreateGreenAbility)));
		m_FrontStatics.push_back(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
	AddFaceStaticsTrigger(this, &CEsikaGodOfTheTreeCard::SetFaceContext);

	// The Prismatic Bridge {W}{U}{B}{R}{G} (Legendary Enchantment): At the beginning of your upkeep, reveal cards from the top of
	// your library until you reveal a creature or planeswalker card. Put that card onto the battlefield and the rest on the bottom
	// of your library in a random order.
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Enchantment,
			WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, TRUE));
		cpSpell->SetAbilityText(_T("Casts The Prismatic Bridge"));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CEsikaGodOfTheTreeCard::SetUpkeepContext, &CEsikaGodOfTheTreeCard::BeforeReveal);
}

counted_ptr<CAbility> CEsikaGodOfTheTreeCard::CreateWhiteAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, WHITE_MANA_TEXT);
}

counted_ptr<CAbility> CEsikaGodOfTheTreeCard::CreateBlueAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLUE_MANA_TEXT);
}

counted_ptr<CAbility> CEsikaGodOfTheTreeCard::CreateBlackAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLACK_MANA_TEXT);
}

counted_ptr<CAbility> CEsikaGodOfTheTreeCard::CreateRedAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, RED_MANA_TEXT);
}

counted_ptr<CAbility> CEsikaGodOfTheTreeCard::CreateGreenAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, GREEN_MANA_TEXT);
}

bool CEsikaGodOfTheTreeCard::SetFaceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	std::vector<CEnchantment*> back;
	UpdateFaceStatics(IsBackFaceUp(), m_FrontStatics, back);
	return false;
}

bool CEsikaGodOfTheTreeCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsBackFaceUp() == TRUE;
}

bool CEsikaGodOfTheTreeCard::BeforeReveal(CAbilityAction* pAction)
{
	// (as RevealUntilToHand, onto the battlefield)
	CPlayer* pPlayer = pAction->GetController();
	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
	CardTypeComparer found(CardType::Creature | CardType::Planeswalker, false);

	std::vector<CCard*> rest;
	CCard* pFound = NULL;
	for (int i = pLibrary->GetSize() - 1; i >= 0; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (found(pCard))
		{
			pFound = pCard;
			break;
		}
		rest.push_back(pCard);
	}

	if (pFound)
		CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pPlayer).ApplyTo(pFound);

	while (!rest.empty())
	{
		int n = pPlayer->GetRand() % (int)rest.size();
		CCard* pCard = rest[n];
		rest.erase(rest.begin() + n);
		if (pCard->GetZoneId() == ZoneId::Library)
			pCard->Move(pLibrary, pPlayer, MoveType::Others, CardPlacement::Bottom);
	}
	return true;
}

CThePrismaticBridgeCard::CThePrismaticBridgeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Prismatic Bridge"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// The back face of Esika, God of the Tree (its abilities are in that card)
}

//____________________________________________________________________________
//
CFynnTheFangbearerCard::CFynnTheFangbearerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fynn, the Fangbearer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever a creature you control with deathtouch deals combat damage to a player, that player gets two poison counters.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFynnTheFangbearerCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFynnTheFangbearerCard::BeforePoison));
	AddAbility(cpAbility.GetPointer());
}

bool CFynnTheFangbearerCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (!pFromCard || !pToPlayer || !pFromCard->GetCardType().IsCreature() || !pFromCard->GetCardKeyword()->HasDeathtouch())
		return false;
	triggerContext.nValue1 = (DWORD)pToPlayer;
	return true;
}

bool CFynnTheFangbearerCard::BeforePoison(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)(DWORD)GetTriggerValue1(pAction);
	if (pPlayer)
		CPoisonModifier(GetGame(), 2).ApplyTo(pPlayer);
	return true;
}

CGladewalkerRitualistCard::CGladewalkerRitualistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gladewalker Ritualist"), CardType::Creature, CREATURE_TYPE(Shapeshifter), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Changeling
	GetCardKeyword()->AddChangeling(FALSE);

	// Whenever another creature you control named Gladewalker Ritualist enters, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardNameComparer(_T("Gladewalker Ritualist")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGladewalkerRitualistCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CGladewalkerRitualistCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

CGnottvoldRecluseCard::CGnottvoldRecluseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gnottvold Recluse"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(2))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);
}

CGrizzledOutriderCard::CGrizzledOutriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grizzled Outrider"), CardType::Creature, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("4") GREEN_MANA_TEXT, Power(5), Life(5))
{
}

CGuardianGladewalkerCard::CGuardianGladewalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Guardian Gladewalker"), CardType::Creature, CREATURE_TYPE(Shapeshifter), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Changeling
	GetCardKeyword()->AddChangeling(FALSE);

	// When this creature enters, put a +1/+1 counter on target creature.
	AddEnterTargetTrigger(this, &CGuardianGladewalkerCard::BeforeCounter, false, Characteristic::Positive);
}

bool CGuardianGladewalkerCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

CHorizonSeekerCard::CHorizonSeekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Horizon Seeker"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
	, m_Boast(this)
{
	// Boast - {1}{G}: Search your library for a basic land card, reveal it, put it into your hand, then shuffle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Boast - Search your library for a basic land card and put it into your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHorizonSeekerCard::BeforeBoast));
	m_Boast.SetBoastAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CHorizonSeekerCard::BeforeBoast(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

CIcehideTrollCard::CIcehideTrollCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Icehide Troll"), CardType::Creature | CardType::Snow, CREATURE_TYPE2(Troll, Warrior), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// {S}{S}: This creature gets +2/+0 and gains indestructible until end of turn. Tap it.
	// Partial: {S}{S} is paid as {2} with at least two untapped snow lands.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->SetAbilityText(_T("{S}{S}: This creature gets +2/+0 and gains indestructible until end of turn. Tap it. Activates"));
	AddPlayableIf(this, cpAbility.GetPointer(), &CIcehideTrollCard::CanPaySnow);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIcehideTrollCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

BOOL CIcehideTrollCard::CanPaySnow(BOOL bIncludeTricks)
{
	return CountUntappedSnowLands(GetController()) >= 2;
}

bool CIcehideTrollCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	PumpCreature(this, 2, 0);
	GainCardKeyword(this, CardKeyword::Indestructible);
	CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

CJasperaSentinelCard::CJasperaSentinelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jaspera Sentinel"), CardType::Creature, CREATURE_TYPE2(Elf, Rogue), nID,
		GREEN_MANA_TEXT, Power(1), Life(2))
	, m_OtherCreatureFilter(_T("another untapped creature you control"), _T("other untapped creatures you control"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {T}, Tap an untapped creature you control: Add one mana of any color.
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddTapCardCost(1, &m_OtherCreatureFilter);
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CJornGodOfWinterCard::CJornGodOfWinterCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Kaldring, the Rimestaff"),
		CardType::Artifact | CardType::Legendary | CardType::Snow | CardType::Blue | CardType::Black, 3,
		pGame, _T("Jorn, God of Winter"), CardType::Creature | CardType::Legendary | CardType::Snow, CREATURE_TYPE(God), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Whenever Jorn attacks, untap each snow permanent you control. (only the creature face)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CJornGodOfWinterCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJornGodOfWinterCard::BeforeUntap));
	AddAbility(cpAbility.GetPointer());

	// Kaldring, the Rimestaff {1}{U}{B} (Legendary Snow Artifact): {T}: You may play target snow permanent card from your graveyard
	// this turn. If you do, it enters tapped.
	// Not implemented: the engine can't play a card from the graveyard this turn (the back face has no abilities).
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Artifact, _T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts Kaldring, the Rimestaff"));
	SetBackFaceSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

bool CJornGodOfWinterCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return !IsBackFaceUp();
}

bool CJornGodOfWinterCard::BeforeUntap(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer snow;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (CardTypeComparer(CardType::Snow, false)(pBattlefield->GetAt(i)))
			snow.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < snow.GetSize(); ++i)
		CCardOrientationModifier(FALSE).ApplyTo(snow.GetAt(i));
	return true;
}

CKaldringTheRimestaffCard::CKaldringTheRimestaffCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Kaldring, the Rimestaff"), CardType::Artifact | CardType::Legendary | CardType::Snow, nID,
		_T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// The back face of Jorn, God of Winter
}

CKolvoriGodOfKinshipCard::CKolvoriGodOfKinshipCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("The Ringhart Crest"), CardType::Artifact | CardType::Legendary | CardType::Green, 2,
		pGame, _T("Kolvori, God of Kinship"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(4))
	, m_LegendaryFilter(_T("a legendary creature card"), _T("legendary creature cards"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new CardTypeComparer(CardType::Legendary, false)))
{
	// As long as you control three or more legendary creatures, Kolvori gets +4/+2 and has vigilance. (only the front face)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+4), Life(+2), CreatureKeyword::Vigilance));
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(
			new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Legendary, false)));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(3);
		m_FrontStatics.push_back(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
	AddFaceStaticsTrigger(this, &CKolvoriGodOfKinshipCard::SetFaceContext);

	// {1}{G}, {T}: Look at the top six cards of your library. You may reveal a legendary creature card from among them and put it
	// into your hand. Put the rest on the bottom of your library in a random order. (the rest in any order)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") GREEN_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Look at the top six cards of your library; put a legendary creature card into your hand. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKolvoriGodOfKinshipCard::BeforeLook));
		SetFace(cpAbility.GetPointer(), TRUE);
		AddAbility(cpAbility.GetPointer());
	}

	// The Ringhart Crest {1}{G} (Legendary Artifact): As The Ringhart Crest enters, choose a creature type. {T}: Add {G}. Spend this
	// mana only to cast a creature spell of the chosen type or a legendary creature spell.
	// Partial: the mana can be spent on anything (no creature type is chosen).
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Artifact, _T("1") GREEN_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts The Ringhart Crest"));
	SetBackFaceSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
	AddBackFaceManaAbility(GREEN_MANA_TEXT);
}

bool CKolvoriGodOfKinshipCard::SetFaceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	std::vector<CEnchantment*> back;
	UpdateFaceStatics(IsBackFaceUp(), m_FrontStatics, back);
	return false;
}

bool CKolvoriGodOfKinshipCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 6, 0, 1, &m_LegendaryFilter);
	return true;
}

CTheRinghartCrestCard::CTheRinghartCrestCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Ringhart Crest"), CardType::Artifact | CardType::Legendary, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Artifact)
{
	// The back face of Kolvori, God of Kinship (its abilities are in that card)
}

//____________________________________________________________________________
//
CLittjaraGladeWardenCard::CLittjaraGladeWardenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Littjara Glade-Warden"), CardType::Creature, CREATURE_TYPE(Shapeshifter), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(3))
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// Changeling
	GetCardKeyword()->AddChangeling(FALSE);

	// {2}{G}, {T}, Exile a creature card from your graveyard: Put two +1/+1 counters on target creature. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_CreatureCardFilter);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLittjaraGladeWardenCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CLittjaraGladeWardenCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pCard);
	return false;
}

CMaskedVandalCard::CMaskedVandalCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Masked Vandal"), CardType::Creature, CREATURE_TYPE(Shapeshifter), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// Changeling
	GetCardKeyword()->AddChangeling(FALSE);

	// When this creature enters, you may exile a creature card from your graveyard. If you do, exile target artifact or enchantment
	// an opponent controls. (the target is chosen as it triggers)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMaskedVandalCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CMaskedVandalCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nBefore = m_CreatureCardFilter.CountIncluded(pGraveyard->GetCardContainer());
	if (!pCard || nBefore == 0)
		return false;

	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_CreatureCardFilter, ZoneId::Exile, MoveType::Others);
	if (m_CreatureCardFilter.CountIncluded(pGraveyard->GetCardContainer()) < nBefore && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	return false;
}

COldGrowthTrollCard::COldGrowthTrollCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Old-Growth Troll"), CardType::Creature, CREATURE_TYPE2(Troll, Warrior), nID,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When Old-Growth Troll dies, if it was a creature, return it to the battlefield. It's an Aura enchantment with enchant Forest
	// you control and "Enchanted Forest has '{T}: Add {G}{G}' and '{1}, {T}, Sacrifice this land: Create a tapped 4/4 green Troll
	// Warrior creature token with trample.'"
	// Not implemented: a creature card can't return as an Aura.
}

CRavenousLindwurmCard::CRavenousLindwurmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ravenous Lindwurm"), CardType::Creature, CREATURE_TYPE(Wurm), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
{
	// When this creature enters, you gain 4 life.
	AddEnterTrigger(this, &CRavenousLindwurmCard::BeforeGainLife);
}

bool CRavenousLindwurmCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 4);
	return true;
}

CRealmwalkerCard::CRealmwalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Realmwalker"), CardType::Creature, CREATURE_TYPE(Shapeshifter), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Changeling
	GetCardKeyword()->AddChangeling(FALSE);

	// As this creature enters, choose a creature type. You may look at the top card of your library any time. You may cast creature
	// spells of the chosen type from the top of your library.
	// Not implemented: the engine can't cast spells from the library.
}

CRootlessYewCard::CRootlessYewCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rootless Yew"), CardType::Creature, CREATURE_TYPE(Treefolk), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(4))
	, m_BigCreatureFilter(_T("a creature card with power or toughness 6 or greater"), _T("creature cards with power or toughness 6 or greater"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false),
			new OrCardComparer(new CreaturePowerComparer<std::greater_equal<int>>(6), new CreatureToughnessComparer<std::greater_equal<int>>(6))))
{
	// When this creature dies, search your library for a creature card with power or toughness 6 or greater, reveal it, put it into
	// your hand, then shuffle.
	AddDiesTrigger(this, &CRootlessYewCard::BeforeSearch);
}

bool CRootlessYewCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_BigCreatureFilter);
	return true;
}

CSarulfsPackmateCard::CSarulfsPackmateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sarulf's Packmate"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Foretell(this)
{
	// When this creature enters, draw a card. Foretell {1}{G}
	AddEnterTrigger(this, &CSarulfsPackmateCard::BeforeDraw);
	m_Foretell.AddForetoldSpell(_T("1") GREEN_MANA_TEXT);
}

bool CSarulfsPackmateCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

CSculptorOfWinterCard::CSculptorOfWinterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sculptor of Winter"), CardType::Creature | CardType::Snow, CREATURE_TYPE2(Elf, Rogue), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// {T}: Untap target snow land.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			new AndCardComparer(new CardTypeComparer(CardType::Snow, false), new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSculptorOfWinterCard::BeforeUntap));
	AddAbility(cpAbility.GetPointer());
}

bool CSculptorOfWinterCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

CSpiritOfTheAldergardCard::CSpiritOfTheAldergardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spirit of the Aldergard"), CardType::Creature | CardType::Snow, CREATURE_TYPE2(Bear, Spirit), nID,
		_T("3") GREEN_MANA_TEXT, Power(0), Life(4))
	, m_SnowLandFilter(_T("a snow land card"), _T("snow land cards"),
		new AndCardComparer(new CardTypeComparer(CardType::Snow, false), new CardTypeComparer(CardType::_Land, false)))
{
	// When this creature enters, search your library for a snow land card, reveal it, put it into your hand, then shuffle.
	AddEnterTrigger(this, &CSpiritOfTheAldergardCard::BeforeSearch);

	// This creature gets +1/+0 for each other snow permanent you control. (as Nim Grotesque)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield,
			new AndCardComparer(new CardTypeComparer(CardType::Snow, false), new NegateCardComparer(new SpecificCardComparer(this)))));
	cpAbility->SetChangePowerOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CSpiritOfTheAldergardCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_SnowLandFilter);
	return true;
}

CToskiBearerOfSecretsCard::CToskiBearerOfSecretsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Toski, Bearer of Secrets"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Squirrel), nID,
		_T("3") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// This spell can't be countered. Indestructible. Toski attacks each combat if able.
	GetCardKeyword()->AddCantBeCountered(FALSE);
	GetCardKeyword()->AddIndestructible(FALSE);
	GetCreatureKeyword()->AddMustAttackEachCombat(FALSE);

	// Whenever a creature you control deals combat damage to a player, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CToskiBearerOfSecretsCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CToskiBearerOfSecretsCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

CVorinclexMonstrousRaiderCard::CVorinclexMonstrousRaiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vorinclex, Monstrous Raider"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Praetor), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
{
	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// If you would put one or more counters on a permanent or player, put twice that many of each of those kinds of counters on
	// that permanent or player instead. If an opponent would put one or more counters on a permanent or player, they put half that
	// many of each of those kinds of counters on that permanent or player instead, rounded down.
	// Not implemented: the engine has no replacement effects on counters.
}

//____________________________________________________________________________
//
#define DRAGON_J_TOKEN_NAME		_T("Dragon (J)")
#define DRAGON_J_TOKEN_ID		55062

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

//____________________________________________________________________________
//
CArniBrokenbrowCard::CArniBrokenbrowCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Arni Brokenbrow"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Berserker), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(3))
	, m_Boast(this)
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Boast - {1}: You may have Arni's base power become 1 plus the greatest power among other creatures you control until end of
	// turn. (the difference is added to its power until end of turn)
	AddBoast(this, m_Boast, _T("1"), _T("Boast - Arni's power becomes 1 plus the greatest power among your other creatures. Activates"),
		&CArniBrokenbrowCard::BeforeBoast);
}

bool CArniBrokenbrowCard::BeforeBoast(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	int nGreatest = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature != this && (int)pCreature->GetPower() > nGreatest)
			nGreatest = (int)pCreature->GetPower();
	}
	int nDelta = 1 + nGreatest - (int)GetPower();
	if (nDelta > 0)
		PumpCreature(this, nDelta, 0);
	return true;
}

CAxgardCavalryCard::CAxgardCavalryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Axgard Cavalry"), CardType::Creature, CREATURE_TYPE2(Dwarf, Berserker), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// {T}: Target creature gains haste until end of turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAxgardCavalryCard::BeforeHaste));
	AddAbility(cpAbility.GetPointer());
}

bool CAxgardCavalryCard::BeforeHaste(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);
	return false;
}

CBasaltRavagerCard::CBasaltRavagerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Basalt Ravager"), CardType::Creature, CREATURE_TYPE2(Giant, Wizard), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(2))
{
	// When this creature enters, it deals X damage to any target, where X is the greatest number of creatures you control that have
	// a creature type in common.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBasaltRavagerCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludePlayers(TRUE);
}

bool CBasaltRavagerCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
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
	if (nGreatest > 0)
		DealDamageToAnyTarget(this, pAction, nGreatest);
	return false;
}

//____________________________________________________________________________
//
CBirgiGodOfStorytellingCard::CBirgiGodOfStorytellingCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Harnfel, Horn of Bounty"), CardType::Artifact | CardType::Legendary | CardType::Red, 5,
		pGame, _T("Birgi, God of Storytelling"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(3))
{
	// Whenever you cast a spell, add {R}. Until end of turn, you don't lose this mana as steps and phases end.
	// Partial: the mana is lost as steps and phases end.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBirgiGodOfStorytellingCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBirgiGodOfStorytellingCard::BeforeMana));
	AddAbility(cpAbility.GetPointer());

	// Creatures you control can boast twice during each of your turns rather than once. (CBoastSupport checks Birgi by name, so
	// only the front face counts)

	// Harnfel, Horn of Bounty {4}{R} (Legendary Artifact): Discard a card: Exile the top two cards of your library. You may play those
	// cards this turn.
	// Not implemented: the engine can't play cards from exile (the back face has no abilities).
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Artifact, _T("4") RED_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts Harnfel, Horn of Bounty"));
	SetBackFaceSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

bool CBirgiGodOfStorytellingCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return !IsBackFaceUp();
}

bool CBirgiGodOfStorytellingCard::BeforeMana(CAbilityAction* pAction)
{
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT)).ApplyTo(pAction->GetController());
	return true;
}

CHarnfelHornOfBountyCard::CHarnfelHornOfBountyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Harnfel, Horn of Bounty"), CardType::Artifact | CardType::Legendary, nID,
		_T("4") RED_MANA_TEXT, AbilityType::Artifact)
{
	// The back face of Birgi, God of Storytelling
}

//____________________________________________________________________________
//
CBreakneckBerserkerCard::CBreakneckBerserkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Breakneck Berserker"), CardType::Creature, CREATURE_TYPE2(Dwarf, Berserker), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);
}

CCalamityBearerCard::CCalamityBearerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Calamity Bearer"), CardType::Creature, CREATURE_TYPE2(Giant, Berserker), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(4))
{
	// If a Giant source you control would deal damage to a permanent or player, it deals double that damage to that permanent or
	// player instead.
	// Not implemented: the engine can't double the damage of some sources only.
}

CCinderheartGiantCard::CCinderheartGiantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cinderheart Giant"), CardType::Creature, CREATURE_TYPE2(Giant, Berserker), nID,
		_T("5") RED_MANA_TEXT RED_MANA_TEXT, Power(7), Life(6))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature dies, it deals 7 damage to a creature an opponent controls chosen at random.
	AddDiesTrigger(this, &CCinderheartGiantCard::BeforeDamage);
}

bool CCinderheartGiantCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
	if (creatures.GetSize() > 0)
		DealDamageToCreature(this, creatures.GetAt(pAction->GetController()->GetRand() % creatures.GetSize()), 7);
	return true;
}

CCravenHulkCard::CCravenHulkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Craven Hulk"), CardType::Creature, CREATURE_TYPE2(Giant, Coward), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(4))
{
	// This creature can't block alone.
	// Not implemented: the engine has no "can't block alone".
}

CDoomskarTitanCard::CDoomskarTitanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Doomskar Titan"), CardType::Creature, CREATURE_TYPE2(Giant, Berserker), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
	, m_Foretell(this)
{
	// When this creature enters, creatures you control get +1/+0 and gain haste until end of turn.
	AddEnterTrigger(this, &CDoomskarTitanCard::BeforePump);

	// Foretell {4}{R}
	m_Foretell.AddForetoldSpell(_T("4") RED_MANA_TEXT);
}

bool CDoomskarTitanCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 0, CreatureKeyword::Haste);
	return true;
}

CDragonkinBerserkerCard::CDragonkinBerserkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dragonkin Berserker"), CardType::Creature, CREATURE_TYPE2(Human, Berserker), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_Boast(this)
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// Boast abilities you activate cost {1} less to activate for each Dragon you control.
	// Boast - {4}{R}: Create a 5/5 red Dragon creature token with flying.
	// (one version of the boast ability for each reduction, as Seafloor Stalker; partial: only its own boast ability is reduced)
	for (int k = 0; k <= 4; ++k)
	{
		CString strCost = MakeCost(4 - k, RED_MANA_TEXT);
		CAbility* pAbility = AddBoast(this, m_Boast, (LPCTSTR)strCost,
			_T("Boast - Create a 5/5 red Dragon creature token with flying. Activates"), &CDragonkinBerserkerCard::BeforeBoast);

		m_Reductions.push_back(CCountReduction(this, &CountYourDragons, k, k == 4));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(pAbility,
				CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		pAbility->Add(cpTrait.GetPointer());
	}
}

bool CDragonkinBerserkerCard::BeforeBoast(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), DRAGON_J_TOKEN_NAME, DRAGON_J_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

CFearlessLiberatorCard::CFearlessLiberatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fearless Liberator"), CardType::Creature, CREATURE_TYPE2(Dwarf, Berserker), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
	, m_Boast(this)
{
	// Boast - {2}{R}: Create a 2/1 red Dwarf Berserker creature token.
	AddBoast(this, m_Boast, _T("2") RED_MANA_TEXT, _T("Boast - Create a 2/1 red Dwarf Berserker creature token. Activates"),
		&CFearlessLiberatorCard::BeforeBoast);
}

bool CFearlessLiberatorCard::BeforeBoast(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), DWARF_BERSERKER_A_TOKEN_NAME, DWARF_BERSERKER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

CFearlessPupCard::CFearlessPupCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fearless Pup"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		RED_MANA_TEXT, Power(1), Life(1))
	, m_Boast(this)
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// Boast - {2}{R}: This creature gets +2/+0 until end of turn.
	AddBoast(this, m_Boast, _T("2") RED_MANA_TEXT, _T("Boast - This creature gets +2/+0 until end of turn. Activates"),
		&CFearlessPupCard::BeforeBoast);
}

bool CFearlessPupCard::BeforeBoast(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 0);
	return true;
}

CFrenziedRaiderCard::CFrenziedRaiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frenzied Raider"), CardType::Creature, CREATURE_TYPE2(Demon, Berserker), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you activate a boast ability, put a +1/+1 counter on this creature.
	AddWheneverYouBoastTrigger(this, &CFrenziedRaiderCard::BeforeCounter);
}

bool CFrenziedRaiderCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

CGoldspanDragonCard::CGoldspanDragonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Goldspan Dragon"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// Flying, haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature attacks or becomes the target of a spell, create a Treasure token.
	AddSelfAttackTrigger(this, &CGoldspanDragonCard::BeforeTreasure);
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
							   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, FALSE));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGoldspanDragonCard::SetTargetedContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoldspanDragonCard::BeforeTreasure));
		AddAbility(cpAbility.GetPointer());
	}

	// Treasures you control have "{T}, Sacrifice this artifact: Add two mana of any one color."
	// Not implemented: the engine can't change the mana ability of the Treasures.
}

bool CGoldspanDragonCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	const CStackAbilityAction* pTop = GetGame()->GetStack().GetTopAction();
	return pTop && pTop->IsSpell();
}

bool CGoldspanDragonCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

CHagiMobCard::CHagiMobCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hagi Mob"), CardType::Creature, CREATURE_TYPE2(Troll, Berserker), nID,
		_T("4") RED_MANA_TEXT, Power(5), Life(4))
	, m_Boast(this)
{
	// Boast - {1}{R}: This creature deals 1 damage to any target.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHagiMobCard::BeforeBoast));
	m_Boast.SetBoastAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CHagiMobCard::BeforeBoast(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

CImmersturmRaiderCard::CImmersturmRaiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Immersturm Raider"), CardType::Creature, CREATURE_TYPE2(Demon, Berserker), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, you may discard a card. If you do, draw a card.
	AddEnterTrigger(this, &CImmersturmRaiderCard::BeforeRummage);
}

bool CImmersturmRaiderCard::BeforeRummage(CAbilityAction* pAction)
{
	Rummage(GetGame(), pAction->GetController());
	return true;
}

CMagdaBrazenOutlawCard::CMagdaBrazenOutlawCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Magda, Brazen Outlaw"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dwarf, Berserker), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
	, m_SearchFilter(_T("an artifact or Dragon card"), _T("artifact or Dragon cards"),
		new OrCardComparer(new CardTypeComparer(CardType::Artifact, false), new CreatureTypeComparer(CREATURE_TYPE(Dragon), false)))
{
	// Other Dwarves you control get +1/+0.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Dwarf), false), new NegateCardComparer(new SpecificCardComparer(this))),
				Power(+1), Life(+0)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a Dwarf you control becomes tapped, create a Treasure token. (as Ethereal Absolution's tapping triggers in RNA)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenOrientationChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetFromOrientation(Orientation::Untap);
		cpAbility->GetTrigger().SetToOrientation(Orientation::Tap);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Dwarf), false)));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMagdaBrazenOutlawCard::BeforeTreasure));
		AddAbility(cpAbility.GetPointer());
	}

	// Sacrifice five Treasures: Search your library for an artifact or Dragon card, put that card onto the battlefield, then shuffle.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddSacrificeCardCost(5, CCardFilter::GetFilter(_T("Treasures")));
		cpAbility->SetAbilityText(_T("Sacrifice five Treasures: Search your library for an artifact or Dragon card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMagdaBrazenOutlawCard::BeforeSearch));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMagdaBrazenOutlawCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CMagdaBrazenOutlawCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_SearchFilter, FALSE);
	return true;
}

CQuakebringerCard::CQuakebringerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Quakebringer"), CardType::Creature, CREATURE_TYPE2(Giant, Berserker), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(5), Life(4))
	, m_Foretell(this)
{
	// Your opponents can't gain life.
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::CantGainLife));
		cpAbility->SetAffectOpponentsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your upkeep, Quakebringer deals 2 damage to each opponent. This ability triggers only if Quakebringer is on
	// the battlefield or if Quakebringer is in your graveyard and you control a Giant.
	// Partial: only from the battlefield.
	AddStepTrigger<CQuakebringerCard>(this, NodeId::UpkeepStep, false, NULL, &CQuakebringerCard::BeforeDamage);

	// Foretell {2}{R}{R}
	m_Foretell.AddForetoldSpell(_T("2") RED_MANA_TEXT RED_MANA_TEXT);
}

bool CQuakebringerCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 2);
	return true;
}

CSurtlandFlingerCard::CSurtlandFlingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Surtland Flinger"), CardType::Creature, CREATURE_TYPE2(Giant, Berserker), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(6))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Whenever this creature attacks, you may sacrifice another creature. When you do, this creature deals damage equal to the
	// sacrificed creature's power to any target. If the sacrificed creature was a Giant, this creature deals twice that much damage
	// instead. (the target is chosen as it triggers)
	AddSelfAttackAnyTargetTrigger(this, &CSurtlandFlingerCard::BeforeFling);
}

bool CSurtlandFlingerCard::BeforeFling(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	if (m_OtherCreatureFilter.CountIncluded(pBattlefield->GetCardContainer()) == 0)
		return false;

	std::set<CCard*> before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.insert(pBattlefield->GetAt(i));
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 1, &m_OtherCreatureFilter, ZoneId::Graveyard, MoveType::Sacrifice);

	for (std::set<CCard*>::const_iterator it = before.begin(); it != before.end(); ++it)
	{
		CCreatureCard* pSacrificed = dynamic_cast<CCreatureCard*>(*it);
		if (!pSacrificed || pSacrificed->GetZoneId() == ZoneId::Battlefield)
			continue;
		int nDamage = (int)pSacrificed->GetLastKnownPower();
		if (CreatureTypeComparer(CREATURE_TYPE(Giant), false)(pSacrificed))
			nDamage *= 2;
		if (nDamage > 0)
			DealDamageToAnyTarget(this, pAction, nDamage);
		break;
	}
	return false;
}

//____________________________________________________________________________
//
CToralfGodOfFuryCard::CToralfGodOfFuryCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Toralf's Hammer"), CardType::Artifact | CardType::Equipment | CardType::Legendary | CardType::Red, 2,
		pGame, _T("Toralf, God of Fury"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(5), Life(4))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever a creature or planeswalker an opponent controls is dealt excess noncombat damage, Toralf deals damage equal to the
	// excess to any target other than that permanent.
	// Not implemented: the engine doesn't know the excess damage.

	// Toralf's Hammer {1}{R} (Legendary Artifact - Equipment): Equipped creature has "{1}{R}, {T}, Unattach Toralf's Hammer: It deals 3
	// damage to any target. Return Toralf's Hammer to its owner's hand." Equipped creature gets +3/+0 as long as it's legendary.
	// Equip {1}{R} (the ability is given as Blackblade Reforged gives its ability; the Hammer is unattached as it resolves)
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Artifact, _T("1") RED_MANA_TEXT, TRUE));
		cpSpell->SetAbilityText(_T("Casts Toralf's Hammer"));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("1") RED_MANA_TEXT));
		cpAbility->AddCardModifier(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CToralfGodOfFuryCard::CreateHammerAbility)));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CToralfGodOfFuryCard::BeforeEquip));
		SetFace(cpAbility.GetPointer(), FALSE);
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new EquippedByComparer(this), new CardTypeComparer(CardType::Legendary, false)),
				Power(+3), Life(+0)));
		m_BackStatics.push_back(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
	AddFaceStaticsTrigger(this, &CToralfGodOfFuryCard::SetFaceContext);
}

bool CToralfGodOfFuryCard::SetFaceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	std::vector<CEnchantment*> front;
	UpdateFaceStatics(IsBackFaceUp(), front, m_BackStatics);
	return false;
}

bool CToralfGodOfFuryCard::BeforeEquip(CAbilityAction* pAction)
{
	UnequipAll(this);
	return true;
}

counted_ptr<CAbility> CToralfGodOfFuryCard::CreateHammerAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(pCard, _T("1") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Toralf's Hammer deals 3 damage to any target; return it to its owner's hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CToralfGodOfFuryCard::BeforeHammer));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CToralfGodOfFuryCard::BeforeHammer(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 3);
	if (GetZoneId() == ZoneId::Battlefield)
	{
		UnequipAll(this);
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	}
	return false;
}

CToralfsHammerCard::CToralfsHammerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Toralf's Hammer"), CardType::Artifact | CardType::Equipment | CardType::Legendary, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Artifact)
{
	// The back face of Toralf, God of Fury (its abilities are in that card)
}

//____________________________________________________________________________
//
CVaultRobberCard::CVaultRobberCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vault Robber"), CardType::Creature, CREATURE_TYPE2(Dwarf, Rogue), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// {1}, {T}, Exile a creature card from your graveyard: Create a Treasure token.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_CreatureCardFilter);
	cpAbility->SetAbilityText(_T("Create a Treasure token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVaultRobberCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());
}

bool CVaultRobberCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBloodskyBerserkerCard::CBloodskyBerserkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bloodsky Berserker"), CardType::Creature, CREATURE_TYPE2(Human, Berserker), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Whenever you cast your second spell each turn, put two +1/+1 counters on this creature. It gains menace until end of turn.
	AddSecondSpellTrigger(this, &CBloodskyBerserkerCard::SetSecondSpellContext, &CBloodskyBerserkerCard::BeforeCounters);
}

bool CBloodskyBerserkerCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CBloodskyBerserkerCard::BeforeCounters(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(this);
	PumpCreature(this, 0, 0, CreatureKeyword::CantBeBlockedBy1);
	return true;
}

CBurningRuneDemonCard::CBurningRuneDemonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Burning-Rune Demon"), CardType::Creature, CREATURE_TYPE2(Demon, Berserker), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(6))
	, m_SearchSelection(pGame, CSelectionSupport::SelectionCallback(this, &CBurningRuneDemonCard::OnCardsSelected))
	, m_ChoiceSelection(pGame, CSelectionSupport::SelectionCallback(this, &CBurningRuneDemonCard::OnCardChosen))
{
	// Flying
	// When this creature enters, you may search your library for exactly two cards not named Burning-Rune Demon that have different
	// names. If you do, reveal those cards. An opponent chooses one of them. Put the chosen card into your hand and the other into
	// your graveyard, then shuffle.
	AddEnterTrigger(this, &CBurningRuneDemonCard::BeforeSearch, true);
}

bool CBurningRuneDemonCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	std::vector<SelectionEntry> entries;
	std::set<CString> names;
	for (int i = pLibrary->GetSize() - 1; i >= 0; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		CString strName = pCard->GetCardName(FALSE);
		if (strName == _T("Burning-Rune Demon"))
			continue;
		names.insert(strName);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText = pCard->GetCardName(TRUE);
		entries.push_back(entry);
	}
	if (names.size() < 2)
	{
		pLibrary->Shuffle();
		return true;
	}
	m_SearchSelection.AddSelectionRequest(entries, 2, 2, NULL, pController);
	return true;
}

void CBurningRuneDemonCard::OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	std::vector<CCard*> cards;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		// The two cards must have different names (a second card with the same name is ignored)
		if (!cards.empty() && cards[0]->GetCardName(FALSE) == pCard->GetCardName(FALSE))
			continue;
		cards.push_back(pCard);
	}

	if (cards.size() == 1)
	{
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(cards[0]);
		pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
		return;
	}
	if (cards.size() < 2)
	{
		pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
		return;
	}

	// An opponent chooses one of them
	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < cards.size(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)cards[i];
		entry.cpAssociatedCard = cards[i];
		entry.strText.Format(_T("Put %s into its owner's hand"), cards[i]->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_ChoiceSelection.AddSelectionRequest(entries, 1, 1, NULL, GetGame()->GetNextPlayer(pSelectionPlayer),
		(DWORD)pSelectionPlayer, (DWORD)cards[0], (DWORD)cards[1]);
}

void CBurningRuneDemonCard::OnCardChosen(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pController = (CPlayer*)dwContext1;
	CCard* pChosen = NULL;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			pChosen = (CCard*)it->dwContext;
	if (!pChosen)
		pChosen = (CCard*)dwContext2;
	CCard* pOther = (pChosen == (CCard*)dwContext2) ? (CCard*)dwContext3 : (CCard*)dwContext2;

	if (pChosen->GetZoneId() == ZoneId::Library)
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pChosen);
	if (pOther->GetZoneId() == ZoneId::Library)
		CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others, pController).ApplyTo(pOther);
	pController->GetZoneById(ZoneId::Library)->Shuffle();
}

CCleavingReaperCard::CCleavingReaperCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Cleaving Reaper"), CardType::Creature, CREATURE_TYPE2(Angel, Berserker), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(3))
	, m_nEnterTurn(-1)
{
	// Flying, trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// (an Angel or Berserker entered the battlefield under your control this turn: remembered in any zone, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new CreatureTypeComparer(CREATURE_TYPE2(Angel, Berserker), false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCleavingReaperCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// Pay 3 life: Return this card from your graveyard to your hand. Activate only if you had an Angel or Berserker enter the
	// battlefield under your control this turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddPayLifeDeltaCost(Life(-3));
		cpAbility->SetPlayableFrom(ZoneId::Graveyard);
		cpAbility->SetAbilityText(_T("Pay 3 life: Return this card from your graveyard to your hand. Activates"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CCleavingReaperCard::CanReturn);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCleavingReaperCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCleavingReaperCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nEnterTurn = GetGame()->GetGameTurnNumber();
	return false;
}

BOOL CCleavingReaperCard::CanReturn(BOOL bIncludeTricks)
{
	return GetZoneId() == ZoneId::Graveyard && m_nEnterTurn == GetGame()->GetGameTurnNumber();
}

bool CCleavingReaperCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

CDeathknellBerserkerCard::CDeathknellBerserkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Deathknell Berserker"), CardType::Creature, CREATURE_TYPE2(Elf, Berserker), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// When this creature dies, if its power was 3 or greater, create a 2/2 black Zombie Berserker creature token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDeathknellBerserkerCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDeathknellBerserkerCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CDeathknellBerserkerCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return (int)GetLastKnownPower() >= 3;
}

bool CDeathknellBerserkerCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), ZOMBIE_BERSERKER_A_TOKEN_NAME, ZOMBIE_BERSERKER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

CDraugrNecromancerCard::CDraugrNecromancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Draugr Necromancer"), CardType::Creature | CardType::Snow, CREATURE_TYPE2(Zombie, Cleric), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(4))
{
	// If a nontoken creature an opponent controls would die, exile that card with an ice counter on it instead.
	// You may cast spells from among cards in exile your opponents own with ice counters on them, and you may spend mana from snow
	// sources as though it were mana of any color to cast those spells.
	// Not implemented: the engine can't replace the death of other creatures or cast cards from exile.
}

CDraugrRecruiterCard::CDraugrRecruiterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Draugr Recruiter"), CardType::Creature, CREATURE_TYPE2(Zombie, Cleric), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Boast(this)
{
	// Boast - {3}{B}: Return target creature card from your graveyard to your hand. (as Scribe of the Mindful)
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this,
			_T("3") BLACK_MANA_TEXT,
			new CardTypeComparer(CardType::Creature, false),
			ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	m_Boast.SetBoastAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

CDreadRiderCard::CDreadRiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dread Rider"), CardType::Creature, CREATURE_TYPE2(Spirit, Knight), nID,
		_T("5") BLACK_MANA_TEXT, Power(3), Life(7))
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// {1}{B}, {T}, Exile a creature card from your graveyard: Target opponent loses 3 life.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") BLACK_MANA_TEXT, new FalseCardComparer, TRUE));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_CreatureCardFilter);
	cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDreadRiderCard::BeforeLoseLife));
	AddAbility(cpAbility.GetPointer());
}

bool CDreadRiderCard::BeforeLoseLife(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetAssociatedPlayer(), 3);
	return false;
}

CDreamDevourerCard::CDreamDevourerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dream Devourer"), CardType::Creature, CREATURE_TYPE2(Demon, Cleric), nID,
		_T("1") BLACK_MANA_TEXT, Power(0), Life(3))
{
	// Each nonland card in your hand without foretell has foretell. Its foretell cost is equal to its mana cost reduced by {2}.
	// Not implemented: the engine can't give foretell to other cards.

	// Whenever you foretell a card, this creature gets +2/+0 until end of turn. (FORETELL_TRIGGER_ID, fired by CForetellSupport)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(FORETELL_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDreamDevourerCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CDreamDevourerCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 0);
	return true;
}

CDuskwielderCard::CDuskwielderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Duskwielder"), CardType::Creature, CREATURE_TYPE2(Elf, Berserker), nID,
		BLACK_MANA_TEXT, Power(1), Life(2))
	, m_Boast(this)
{
	// Boast - {1}: Target opponent loses 1 life and you gain 1 life.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), new FalseCardComparer, TRUE));
	cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDuskwielderCard::BeforeBoast));
	m_Boast.SetBoastAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CDuskwielderCard::BeforeBoast(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetAssociatedPlayer(), 1);
	GainLife(this, pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CEgonGodOfDeathCard::CEgonGodOfDeathCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Throne of Death"), CardType::Artifact | CardType::Legendary | CardType::Black, 1,
		pGame, _T("Egon, God of Death"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("2") BLACK_MANA_TEXT, Power(6), Life(6))
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// At the beginning of your upkeep, exile two cards from your graveyard. If you can't, sacrifice Egon and draw a card.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CEgonGodOfDeathCard::SetFrontUpkeepContext, &CEgonGodOfDeathCard::BeforeExile);

	// Throne of Death {B} (Legendary Artifact)
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Artifact, BLACK_MANA_TEXT, TRUE));
		cpSpell->SetAbilityText(_T("Casts Throne of Death"));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}

	// At the beginning of your upkeep, mill a card.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CEgonGodOfDeathCard::SetBackUpkeepContext, &CEgonGodOfDeathCard::BeforeMill);

	// {2}{B}, {T}, Exile a creature card from your graveyard: Draw a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_CreatureCardFilter);
		cpAbility->SetAbilityText(_T("Draw a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEgonGodOfDeathCard::BeforeDraw));
		SetFace(cpAbility.GetPointer(), FALSE);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CEgonGodOfDeathCard::SetFrontUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !IsBackFaceUp();
}

bool CEgonGodOfDeathCard::SetBackUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return IsBackFaceUp() == TRUE;
}

bool CEgonGodOfDeathCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (pController->GetZoneById(ZoneId::Graveyard)->GetSize() >= 2)
	{
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 2, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Exile, MoveType::Others);
		return true;
	}
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pController).ApplyTo(this);
	DrawCards(GetGame(), pController, 1);
	return true;
}

bool CEgonGodOfDeathCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 1);
	return true;
}

bool CEgonGodOfDeathCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

CThroneOfDeathCard::CThroneOfDeathCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Throne of Death"), CardType::Artifact | CardType::Legendary, nID,
		BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// The back face of Egon, God of Death (its abilities are in that card)
}

//____________________________________________________________________________
//
CElderfangDiscipleCard::CElderfangDiscipleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elderfang Disciple"), CardType::Creature, CREATURE_TYPE2(Elf, Cleric), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, each opponent discards a card.
	AddEnterTrigger(this, &CElderfangDiscipleCard::BeforeDiscard);
}

bool CElderfangDiscipleCard::BeforeDiscard(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	return true;
}

CElderfangRitualistCard::CElderfangRitualistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elderfang Ritualist"), CardType::Creature, CREATURE_TYPE2(Elf, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// When this creature dies, return another target Elf card from your graveyard to your hand.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CElderfangRitualistCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(
		new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Elf), false), new NegateCardComparer(new SpecificCardComparer(this))));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CElderfangRitualistCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

CEradicatorValkyrieCard::CEradicatorValkyrieCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Eradicator Valkyrie"), CardType::Creature, CREATURE_TYPE2(Angel, Berserker), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(3))
	, m_Boast(this)
	, m_HexproofFrom(this, new CardTypeComparer(CardType::Planeswalker, false))
	, m_SacrificeFilter(_T("a creature or planeswalker"), _T("creatures or planeswalkers"), NewCreatureOrPlaneswalkerComparer())
{
	// Flying, lifelink, hexproof from planeswalkers (CHexproofFromSupport with the planeswalkers as sources)
	GetCardKeyword()->AddLifelink(FALSE);

	// Boast - {1}{B}, Sacrifice a creature: Each opponent sacrifices a creature or planeswalker.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetAbilityText(_T("Boast - Each opponent sacrifices a creature or planeswalker. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEradicatorValkyrieCard::BeforeBoast));
	m_Boast.SetBoastAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CEradicatorValkyrieCard::BeforeBoast(CAbilityAction* pAction)
{
	EachOpponentSacrifices(GetGame(), pAction->GetController(), &m_SacrificeFilter);
	return true;
}

CGrimDraugrCard::CGrimDraugrCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grim Draugr"), CardType::Creature | CardType::Snow, CREATURE_TYPE2(Zombie, Berserker), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// {1}{S}: This creature gets +1/+0 and gains menace until end of turn.
	// Partial: {1}{S} is paid as {2} with at least one untapped snow land.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->SetAbilityText(_T("{1}{S}: This creature gets +1/+0 and gains menace until end of turn. Activates"));
	AddPlayableIf(this, cpAbility.GetPointer(), &CGrimDraugrCard::CanPaySnow);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrimDraugrCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

BOOL CGrimDraugrCard::CanPaySnow(BOOL bIncludeTricks)
{
	return CountUntappedSnowLands(GetController()) >= 1;
}

bool CGrimDraugrCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 0, CreatureKeyword::CantBeBlockedBy1);
	return true;
}

CHailstormValkyrieCard::CHailstormValkyrieCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Hailstorm Valkyrie"), CardType::Creature | CardType::Snow, CREATURE_TYPE2(Angel, Wizard), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Flying, trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// {S}{S}: This creature gets +2/+2 until end of turn.
	// Partial: {S}{S} is paid as {2} with at least two untapped snow lands.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->SetAbilityText(_T("{S}{S}: This creature gets +2/+2 until end of turn. Activates"));
	AddPlayableIf(this, cpAbility.GetPointer(), &CHailstormValkyrieCard::CanPaySnow);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHailstormValkyrieCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

BOOL CHailstormValkyrieCard::CanPaySnow(BOOL bIncludeTricks)
{
	return CountUntappedSnowLands(GetController()) >= 2;
}

bool CHailstormValkyrieCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 2);
	return true;
}

CInfernalPetCard::CInfernalPetCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Infernal Pet"), CardType::Creature, CREATURE_TYPE(Imp), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you cast your second spell each turn, put a +1/+1 counter on this creature and it gains flying until end of turn.
	AddSecondSpellTrigger(this, &CInfernalPetCard::SetSecondSpellContext, &CInfernalPetCard::BeforeCounter);
}

bool CInfernalPetCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CInfernalPetCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	PumpCreature(this, 0, 0, CreatureKeyword::Flying);
	return true;
}

CJarlOfTheForsakenCard::CJarlOfTheForsakenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jarl of the Forsaken"), CardType::Creature, CREATURE_TYPE2(Zombie, Cleric), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_Foretell(this)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, destroy target creature or planeswalker an opponent controls that was dealt damage this turn.
	// Partial: only creatures (the engine doesn't remember the damage dealt to planeswalkers).
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CJarlOfTheForsakenCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new DamagedThisTurnComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Foretell {1}{B}
	m_Foretell.AddForetoldSpell(_T("1") BLACK_MANA_TEXT);
}

bool CJarlOfTheForsakenCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

CKarfellKennelMasterCard::CKarfellKennelMasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Karfell Kennel-Master"), CardType::Creature, CREATURE_TYPE2(Zombie, Berserker), nID,
		_T("4") BLACK_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, up to two target creatures each get +1/+0 and gain indestructible until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CKarfellKennelMasterCard::BeforePump, false, Characteristic::Positive);
	pTargeting->SetSubjectCount(0, 2);
}

bool CKarfellKennelMasterCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetAnyCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		PumpCreature(pCard, 1, 0);
		GainCardKeyword(pCard, CardKeyword::Indestructible);
	}
	return false;
}

CKomasFaithfulCard::CKomasFaithfulCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Koma's Faithful"), CardType::Creature, CREATURE_TYPE2(Elf, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature dies, each player mills three cards.
	AddDiesTrigger(this, &CKomasFaithfulCard::BeforeMill);
}

bool CKomasFaithfulCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		Mill(GetGame()->GetPlayer(ip), 3);
	return true;
}

CPriestOfTheHauntedEdgeCard::CPriestOfTheHauntedEdgeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Priest of the Haunted Edge"), CardType::Creature | CardType::Snow, CREATURE_TYPE2(Zombie, Cleric), nID,
		_T("1") BLACK_MANA_TEXT, Power(0), Life(4))
{
	// {T}, Sacrifice this creature: Target creature gets -X/-X until end of turn, where X is the number of snow lands you control.
	// Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPriestOfTheHauntedEdgeCard::BeforeShrink));
	SetSorcerySpeed(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CPriestOfTheHauntedEdgeCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nX = CountSnowLands(pAction->GetController(), 1000);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		PumpCreature(pCard, -nX, -nX);
	return false;
}

CRenegadeReaperCard::CRenegadeReaperCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Renegade Reaper"), CardType::Creature, CREATURE_TYPE2(Angel, Berserker), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// Flying
	// When this creature enters, mill four cards. If at least one Angel card is milled this way, you gain 4 life.
	AddEnterTrigger(this, &CRenegadeReaperCard::BeforeMill);
}

bool CRenegadeReaperCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	BOOL bAngel = FALSE;
	for (int i = 0; i < 4 && i < pLibrary->GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE(Angel), false)(pLibrary->GetAt(pLibrary->GetSize() - 1 - i)))
			bAngel = TRUE;
	Mill(pController, 4);
	if (bAngel)
		GainLife(this, pController, 4);
	return true;
}

CSkemfarAvengerCard::CSkemfarAvengerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skemfar Avenger"), CardType::Creature, CREATURE_TYPE2(Elf, Berserker), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// Whenever another nontoken Elf or Berserker you control dies, you draw a card and you lose 1 life.
	AddAnotherCreatureDiesTrigger(this, &CSkemfarAvengerCard::SetDiesContext, &CSkemfarAvengerCard::BeforeDraw);
}

bool CSkemfarAvengerCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && !pCard->GetCardType().IsToken() &&
		CreatureTypeComparer(CREATURE_TYPE2(Elf, Berserker), false)(pCard);
}

bool CSkemfarAvengerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

CSkemfarShadowsageCard::CSkemfarShadowsageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skemfar Shadowsage"), CardType::Creature, CREATURE_TYPE2(Elf, Cleric), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(5))
	, m_ModeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CSkemfarShadowsageCard::OnModeSelected))
{
	// When this creature enters, choose one -
	// - Each opponent loses X life, where X is the greatest number of creatures you control that have a creature type in common.
	// - You gain X life, where X is the greatest number of creatures you control that have a creature type in common.
	// (the mode is chosen as it resolves)
	AddEnterTrigger(this, &CSkemfarShadowsageCard::BeforeChoose);
}

bool CSkemfarShadowsageCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Each opponent loses X life");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("You gain X life");
		entries.push_back(entry);
	}
	m_ModeSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CSkemfarShadowsageCard::OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nX = CountGreatestSharedCreatureType(GetGame(), pSelectionPlayer);
	if (nX <= 0)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			DrainOpponents(this, pSelectionPlayer, nX, FALSE);
		else
			GainLife(this, pSelectionPlayer, nX);
	}
}

//____________________________________________________________________________
//
CTergridGodOfFrightCard::CTergridGodOfFrightCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Tergrid's Lantern"), CardType::Artifact | CardType::Legendary | CardType::Black, 4,
		pGame, _T("Tergrid, God of Fright"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(5))
	, m_ChoiceSelection(pGame, CSelectionSupport::SelectionCallback(this, &CTergridGodOfFrightCard::OnChoiceSelected))
	, m_NonlandFilter(_T("a nonland permanent"), _T("nonland permanents"),
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever an opponent sacrifices a nontoken permanent or discards a permanent card, you may put that card from a graveyard onto
	// the battlefield under your control. (the card is remembered in the trigger context)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->GetTrigger().SetFromOpponentsOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTergridGodOfFrightCard::SetSacrificeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTergridGodOfFrightCard::BeforeSteal));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Hand, ZoneId::Graveyard));
		cpAbility->GetTrigger().SetFromOpponentsOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTergridGodOfFrightCard::SetSacrificeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTergridGodOfFrightCard::BeforeSteal));
		AddAbility(cpAbility.GetPointer());
	}

	// Tergrid's Lantern {3}{B} (Legendary Artifact)
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Artifact, _T("3") BLACK_MANA_TEXT, TRUE));
		cpSpell->SetAbilityText(_T("Casts Tergrid's Lantern"));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}

	// {T}: Target player loses 3 life unless they sacrifice a nonland permanent of their choice or discard a card.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new FalseCardComparer, TRUE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTergridGodOfFrightCard::BeforeLantern));
		SetFace(cpAbility.GetPointer(), FALSE);
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{B}: Untap Tergrid's Lantern.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLACK_MANA_TEXT));
		cpAbility->SetAbilityText(_T("Untap Tergrid's Lantern. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTergridGodOfFrightCard::BeforeUntap));
		SetFace(cpAbility.GetPointer(), FALSE);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTergridGodOfFrightCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (IsBackFaceUp() || !pCard || !pFromZone)
		return false;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield)
	{
		if (moveType != MoveType::Sacrifice || pCard->GetCardType().IsToken())
			return false;
	}
	else
	{
		if (moveType != MoveType::Discard || CardTypeComparer(CardType::Instant | CardType::Sorcery, false)(pCard))
			return false;
	}
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CTergridGodOfFrightCard::BeforeSteal(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)(DWORD)GetTriggerValue1(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return true;
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController());
	pModifier.SetToPlayer(pAction->GetController());
	pModifier.ApplyTo(pCard);
	return true;
}

bool CTergridGodOfFrightCard::BeforeLantern(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;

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
		entry.strText = _T("Lose 3 life");
		entries.push_back(entry);
	}
	m_ChoiceSelection.AddSelectionRequest(entries, 1, 1, NULL, pPlayer);
	return false;
}

void CTergridGodOfFrightCard::OnChoiceSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Battlefield, 1, 1, &m_NonlandFilter, ZoneId::Graveyard, MoveType::Sacrifice);
		else if (it->dwContext == 2)
			DiscardCards(GetGame(), pSelectionPlayer, 1);
		else
			LoseLife(this, pSelectionPlayer, 3);
	}
}

bool CTergridGodOfFrightCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

CTergridsLanternCard::CTergridsLanternCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Tergrid's Lantern"), CardType::Artifact | CardType::Legendary, nID,
		_T("3") BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// The back face of Tergrid, God of Fright (its abilities are in that card)
}

//____________________________________________________________________________
//
CThornmantleStrikerCard::CThornmantleStrikerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thornmantle Striker"), CardType::Creature, CREATURE_TYPE2(Elf, Rogue), nID,
		_T("4") BLACK_MANA_TEXT, Power(4), Life(3))
{
	// When this creature enters, choose one -
	// - Remove X counters from target permanent, where X is the number of Elves you control.
	// - Target creature an opponent controls gets -X/-X until end of turn, where X is the number of Elves you control.
	// Partial: only the second mode.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CThornmantleStrikerCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CThornmantleStrikerCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	CCountedCardContainer elves;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Elf), elves);
	int nX = elves.GetSize();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		PumpCreature(pCard, -nX, -nX);
	return false;
}

//____________________________________________________________________________
//
CValkiGodOfLiesCard::CValkiGodOfLiesCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Tibalt, Cosmic Impostor"),
		CardType::Planeswalker | CardType::Legendary | CardType::Black | CardType::Red, 7,
		pGame, _T("Valki, God of Lies"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_CreatureSelection(pGame, CSelectionSupport::SelectionCallback(this, &CValkiGodOfLiesCard::OnCreatureSelected))
{
	// When Valki enters, each opponent reveals their hand. For each opponent, exile a creature card they revealed this way until
	// Valki leaves the battlefield.
	AddEnterIfTrigger(this, &CValkiGodOfLiesCard::SetEnterContext, &CValkiGodOfLiesCard::BeforeReveal);
	AddLeaveTrigger(this, &CValkiGodOfLiesCard::BeforeReturn);

	// {X}: Choose a creature card exiled with Valki with mana value X. Valki becomes a copy of that card.
	// Not implemented: the engine can't make a permanent become a copy of a card.

	// Tibalt, Cosmic Impostor {5}{B}{R} (Legendary Planeswalker): the back face enters as another object (SetPlaneswalkerBackFace),
	// the next entry of the .rc
	SetPlaneswalkerBackFace();
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Creature, _T("5") BLACK_MANA_TEXT RED_MANA_TEXT, TRUE));
	cpSpell->SetAbilityText(_T("Casts Tibalt, Cosmic Impostor"));
	SetBackFaceSpell(cpSpell.GetPointer());
	AddSpell(cpSpell.GetPointer());
}

bool CValkiGodOfLiesCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !IsBackFaceUp();
}

bool CValkiGodOfLiesCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;
		CZone* pHand = pOpponent->GetZoneById(ZoneId::Hand);
		std::vector<SelectionEntry> entries;
		for (int i = 0; i < pHand->GetSize(); ++i)
		{
			CCard* pCard = pHand->GetAt(i);
			if (!pCard->GetCardType().IsCreature())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		if (!entries.empty())
			m_CreatureSelection.AddSelectionRequest(entries, 1, 1, NULL, pController, (DWORD)pOpponent);
	}
	return true;
}

void CValkiGodOfLiesCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Hand)
			continue;
		CMoveCardModifier(ZoneId::Hand, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			m_Exiled.AddCard(pCard, CardPlacement::Top);
	}
}

bool CValkiGodOfLiesCard::BeforeReturn(CAbilityAction* pAction)
{
	// The exiled cards return to their owners' hands
	while (m_Exiled.GetSize() > 0)
	{
		CCard* pCard = m_Exiled.GetAt(0);
		m_Exiled.RemoveCard(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			CMoveCardModifier(ZoneId::Exile, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	}
	return true;
}

CTibaltCosmicImpostorCard::CTibaltCosmicImpostorCard(CGame* pGame, UINT nID)
	: CTransformedPlaneswalkerCard(pGame, _T("Tibalt, Cosmic Impostor"), nID, PlaneswalkerType::Tibalt, 5,
		CardType::Black | CardType::Red)
{
	// As Tibalt enters, you get an emblem with "You may play cards exiled with Tibalt, Cosmic Impostor, and you may spend mana as
	// though it were mana of any color to cast those spells."
	// Not implemented: the engine can't play cards from exile.

	// +2: Exile the top card of each player's library.
	AddLoyaltyAbility(this, +2, _T("+2: Exile the top card of each player's library"), &CTibaltCosmicImpostorCard::BeforeExileTop);

	// -3: Exile target artifact or creature.
	AddTargetLoyaltyAbility(this, -3, new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)),
		FALSE, Characteristic::Negative, &CTibaltCosmicImpostorCard::BeforeExile);

	// -8: Exile all graveyards. Add {R}{R}{R}.
	AddLoyaltyAbility(this, -8, _T("-8: Exile all graveyards. Add {R}{R}{R}"), &CTibaltCosmicImpostorCard::BeforeExileGraveyards);
}

bool CTibaltCosmicImpostorCard::BeforeExileTop(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pLibrary = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Library);
		if (pLibrary->GetSize() > 0)
			CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController())
				.ApplyTo(pLibrary->GetAt(pLibrary->GetSize() - 1));
	}
	return true;
}

bool CTibaltCosmicImpostorCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

bool CTibaltCosmicImpostorCard::BeforeExileGraveyards(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		CCountedCardContainer cards;
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
		for (int i = 0; i < cards.GetSize(); ++i)
			if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	}
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT))
		.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CVarragothBloodskySireCard::CVarragothBloodskySireCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Varragoth, Bloodsky Sire"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Demon, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_Boast(this)
	, m_SearchSelection(pGame, CSelectionSupport::SelectionCallback(this, &CVarragothBloodskySireCard::OnCardSelected))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Boast - {1}{B}: Target player searches their library for a card, then shuffles and puts that card on top.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") BLACK_MANA_TEXT, new FalseCardComparer, TRUE));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVarragothBloodskySireCard::BeforeBoast));
	m_Boast.SetBoastAbility(cpAbility.GetPointer());
	AddAbility(cpAbility.GetPointer());
}

bool CVarragothBloodskySireCard::BeforeBoast(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
	std::vector<SelectionEntry> entries;
	for (int i = pLibrary->GetSize() - 1; i >= 0; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText = pCard->GetCardName(TRUE);
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_SearchSelection.AddSelectionRequest(entries, 1, 1, NULL, pPlayer);
	return false;
}

void CVarragothBloodskySireCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CZone* pLibrary = pSelectionPlayer->GetZoneById(ZoneId::Library);
	pLibrary->Shuffle();
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Library)
			continue;
		CCountedCardContainer top;
		top.AddCard(pCard, CardPlacement::Top);
		pLibrary->ReorderCards(top, CardPlacement::Top);
	}
}

CVengefulReaperCard::CVengefulReaperCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Vengeful Reaper"), CardType::Creature, CREATURE_TYPE2(Angel, Cleric), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_Foretell(this)
{
	// Flying, deathtouch, haste
	GetCardKeyword()->AddDeathtouch(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Foretell {1}{B}
	m_Foretell.AddForetoldSpell(_T("1") BLACK_MANA_TEXT);
}

//____________________________________________________________________________
//
#define THE_OMENKEEL_VEHICLE_NAME	_T("The Omenkeel (Vehicle)")
#define THE_OMENKEEL_VEHICLE_ID		64177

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

//____________________________________________________________________________
//
CAlrundGodOfTheCosmosCard::CAlrundGodOfTheCosmosCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Hakka, Whispering Raven"), CardType::Creature | CardType::Legendary | CardType::Blue, 2,
		pGame, _T("Alrund, God of the Cosmos"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(1), Life(1))
	, m_TypeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CAlrundGodOfTheCosmosCard::OnTypeSelected))
{
	// Alrund gets +1/+1 for each card in your hand and each foretold card you own in exile. (only with the front face up)
	{
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Hand, new FrontFaceUpComparer(this)));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Exile,
				new AndCardComparer(new FrontFaceUpComparer(this), new ForetoldCardComparer)));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, choose a card type, then reveal the top two cards of your library. Put all cards of the
	// chosen type revealed this way into your hand and the rest on the bottom of your library in any order.
	AddStepTrigger(this, NodeId::EndStep, false, &CAlrundGodOfTheCosmosCard::SetEndStepContext, &CAlrundGodOfTheCosmosCard::BeforeChooseType);

	// Hakka, Whispering Raven {1}{U} (Legendary Creature - Bird, 2/3): Flying. Whenever Hakka deals combat damage to a player,
	// return it to its owner's hand, then scry 2.
	// Partial: Hakka keeps the creature type God. (its power and toughness are set as it enters)
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Creature, _T("1") BLUE_MANA_TEXT, TRUE));
		cpSpell->SetAbilityText(_T("Casts Hakka, Whispering Raven"));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new SpecificCardComparer(this), Power(+0), Life(+0), CreatureKeyword::Flying));
		m_BackStatics.push_back(cpAbility.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAlrundGodOfTheCosmosCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAlrundGodOfTheCosmosCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
	AddFaceStaticsTrigger(this, &CAlrundGodOfTheCosmosCard::SetFaceContext);
}

bool CAlrundGodOfTheCosmosCard::SetFaceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	std::vector<CEnchantment*> front;
	UpdateFaceStatics(IsBackFaceUp(), front, m_BackStatics);

	// The printed power and toughness of the face that is up
	CAlrundGodOfTheCosmosCard* pThis = const_cast<CAlrundGodOfTheCosmosCard*>(this);
	pThis->SetPrintedPower(Power(IsBackFaceUp() ? 2 : 1));
	pThis->SetPrintedToughness(Life(IsBackFaceUp() ? 3 : 1));
	return false;
}

bool CAlrundGodOfTheCosmosCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !IsBackFaceUp();
}

bool CAlrundGodOfTheCosmosCard::BeforeChooseType(CAbilityAction* pAction)
{
	static LPCTSTR names[] = { _T("Artifact"), _T("Creature"), _T("Enchantment"), _T("Instant"), _T("Land"), _T("Planeswalker"),
		_T("Sorcery") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 7; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText = names[i];
		entries.push_back(entry);
	}
	m_TypeSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CAlrundGodOfTheCosmosCard::OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nIndex = 1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			nIndex = (int)it->dwContext;
	CardTypeComparer ofType(AlrundCardType(nIndex), false);

	CZone* pLibrary = pSelectionPlayer->GetZoneById(ZoneId::Library);
	CCountedCardContainer revealed;
	for (int i = 0; i < 2 && i < pLibrary->GetSize(); ++i)
		revealed.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);

	CCountedCardContainer rest;
	for (int i = 0; i < revealed.GetSize(); ++i)
	{
		CCard* pCard = revealed.GetAt(i);
		if (ofType(pCard))
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		else
			rest.AddCard(pCard, CardPlacement::Top);
	}
	if (rest.GetSize() > 0)
		pLibrary->ReorderCards(rest, CardPlacement::Bottom);
}

bool CAlrundGodOfTheCosmosCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	return IsBackFaceUp() == TRUE;
}

bool CAlrundGodOfTheCosmosCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

CHakkaWhisperingRavenCard::CHakkaWhisperingRavenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hakka, Whispering Raven"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Bird), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// The back face of Alrund, God of the Cosmos (its abilities are in that card)
}

//____________________________________________________________________________
//
CAscendantSpiritCard::CAscendantSpiritCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ascendant Spirit"), CardType::Creature | CardType::Snow, CREATURE_TYPE(Spirit), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
	, m_bDraws(FALSE)
{
	// Partial: {S} is paid as {1} with at least that many untapped snow lands.

	// {S}{S}: This creature becomes a Spirit Warrior with base power and toughness 2/3.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->SetAbilityText(_T("{S}{S}: This creature becomes a Spirit Warrior with base power and toughness 2/3. Activates"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CAscendantSpiritCard::CanPayTwoSnow);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAscendantSpiritCard::BeforeWarrior));
		AddAbility(cpAbility.GetPointer());
	}

	// {S}{S}{S}: If this creature is a Warrior, put a flying counter on it and it becomes a Spirit Warrior Angel with base power
	// and toughness 4/4.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
		cpAbility->SetAbilityText(_T("{S}{S}{S}: If it's a Warrior, it gets a flying counter and becomes a 4/4 Spirit Warrior Angel. Activates"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CAscendantSpiritCard::CanPayThreeSnow);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAscendantSpiritCard::BeforeAngel));
		AddAbility(cpAbility.GetPointer());
	}

	// {S}{S}{S}{S}: If this creature is an Angel, put two +1/+1 counters on it and it gains "Whenever this creature deals combat
	// damage to a player, draw a card." (the drawing trigger works while m_bDraws is set; it's reset when it leaves the battlefield)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
		cpAbility->SetAbilityText(_T("{S}{S}{S}{S}: If it's an Angel, put two +1/+1 counters on it; it gains a card-drawing trigger. Activates"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CAscendantSpiritCard::CanPayFourSnow);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAscendantSpiritCard::BeforeCounters));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAscendantSpiritCard::SetLeaveContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAscendantSpiritCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAscendantSpiritCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CAscendantSpiritCard::CanPayTwoSnow(BOOL bIncludeTricks)
{
	return CountUntappedSnowLands(GetController()) >= 2;
}

BOOL CAscendantSpiritCard::CanPayThreeSnow(BOOL bIncludeTricks)
{
	return CountUntappedSnowLands(GetController()) >= 3;
}

BOOL CAscendantSpiritCard::CanPayFourSnow(BOOL bIncludeTricks)
{
	return CountUntappedSnowLands(GetController()) >= 4;
}

bool CAscendantSpiritCard::BeforeWarrior(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CCreatureTypeModifier(SingleCreatureType::Warrior, TRUE).ApplyTo(this);
	SetBasePowerToughness(this, 2, 3, FALSE);
	return true;
}

bool CAscendantSpiritCard::BeforeAngel(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || !CreatureTypeComparer(CREATURE_TYPE(Warrior), false)(this))
		return true;
	CCardCounterModifier(FLYING_COUNTER, +1).ApplyTo(this);
	CCreatureTypeModifier(SingleCreatureType::Angel, TRUE).ApplyTo(this);
	SetBasePowerToughness(this, 4, 4, FALSE);
	return true;
}

bool CAscendantSpiritCard::BeforeCounters(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || !CreatureTypeComparer(CREATURE_TYPE(Angel), false)(this))
		return true;
	CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(this);
	m_bDraws = TRUE;
	return true;
}

bool CAscendantSpiritCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_bDraws = FALSE;
	return false;
}

bool CAscendantSpiritCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	return m_bDraws == TRUE;
}

bool CAscendantSpiritCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

CAuguryRavenCard::CAuguryRavenCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Augury Raven"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
	, m_Foretell(this)
{
	// Flying
	// Foretell {1}{U}
	m_Foretell.AddForetoldSpell(_T("1") BLUE_MANA_TEXT);
}

CAvalancheCallerCard::CAvalancheCallerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Avalanche Caller"), CardType::Creature | CardType::Snow, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// {2}: Target snow land you control becomes a 4/4 Elemental creature with hexproof and haste until end of turn. It's still a
	// land. (an IsAlsoA 0/0 Elemental with haste, set to 4/4 as Destiny Spinner)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"),
			new AndCardComparer(new CardTypeComparer(CardType::Snow, false), new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAvalancheCallerCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());
}

bool CAvalancheCallerCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pLand = pAction->GetAssociatedCard();
	if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield || pLand->GetIsAlsoA())
		return false;

	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(ELEMENTAL_AW_TOKEN_NAME, ELEMENTAL_AW_TOKEN_ID, pAction->GetController());
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(pLand);
	pRemove.ApplyTo(pLand);

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pLand->GetIsAlsoA());
	if (pCreature)
	{
		pCreature->SetPrintedPower(Power(4));
		pCreature->SetPrintedToughness(Life(4));
	}
	GainCardKeyword(pLand, CardKeyword::Hexproof);
	return false;
}

CBergStriderCard::CBergStriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Berg Strider"), CardType::Creature | CardType::Snow, CREATURE_TYPE2(Giant, Wizard), nID,
		_T("4") BLUE_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, tap target artifact or creature an opponent controls. If {S} was spent to cast this spell, that
	// permanent doesn't untap during its controller's next untap step.
	// Partial: {S} spent is approximated with controlling a snow land.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBergStriderCard::BeforeTap, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CBergStriderCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (CountSnowLands(pAction->GetController(), 1) >= 1)
		TapAndSkipUntap(pCard);
	else
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

CBrinebarrowIntruderCard::CBrinebarrowIntruderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brinebarrow Intruder"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		BLUE_MANA_TEXT, Power(1), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, target creature an opponent controls gets -2/-0 until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBrinebarrowIntruderCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CBrinebarrowIntruderCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -2, 0);
	return false;
}

//____________________________________________________________________________
//
CCosimaGodOfTheVoyageCard::CCosimaGodOfTheVoyageCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("The Omenkeel"), CardType::Artifact | CardType::Legendary | CardType::Blue, 2,
		pGame, _T("Cosima, God of the Voyage"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(God), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(4))
	, m_VoyageSelection(pGame, CSelectionSupport::SelectionCallback(this, &CCosimaGodOfTheVoyageCard::OnVoyageSelected))
	, m_Crew(this)
	, m_bVoyaging(FALSE)
{
	// At the beginning of your upkeep, you may exile Cosima. If you do, it gains "Whenever a land you control enters, if Cosima is
	// exiled, you may put a voyage counter on it. If you don't, return Cosima to the battlefield with X +1/+1 counters on it and draw
	// X cards, where X is the number of voyage counters on it."
	AddStepTrigger(this, NodeId::UpkeepStep, true, &CCosimaGodOfTheVoyageCard::SetUpkeepContext, &CCosimaGodOfTheVoyageCard::BeforeExile);
	{
		// (a trigger of the exiled card: it listens in any zone)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("lands")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCosimaGodOfTheVoyageCard::SetLandContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCosimaGodOfTheVoyageCard::BeforeVoyage));
		AddAbility(cpAbility.GetPointer());
	}

	// The Omenkeel {1}{U} (Legendary Artifact - Vehicle, 3/3)
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, AbilityType::Artifact, _T("1") BLUE_MANA_TEXT, TRUE));
		cpSpell->SetAbilityText(_T("Casts The Omenkeel"));
		SetBackFaceSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}

	// Whenever a Vehicle you control deals combat damage to a player, that player exiles that many cards from the top of their
	// library. You may play lands from among those cards for as long as they remain exiled.
	// Partial: the lands can't be played (the engine can't play cards from exile).
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCosimaGodOfTheVoyageCard::SetVehicleDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCosimaGodOfTheVoyageCard::BeforeExileTop));
		AddAbility(cpAbility.GetPointer());
	}

	// Crew 1
	SetFace(m_Crew.AddCrewAbility(1, THE_OMENKEEL_VEHICLE_NAME, THE_OMENKEEL_VEHICLE_ID), FALSE);
}

bool CCosimaGodOfTheVoyageCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !IsBackFaceUp();
}

bool CCosimaGodOfTheVoyageCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	m_bVoyaging = (GetZoneId() == ZoneId::Exile);
	return true;
}

bool CCosimaGodOfTheVoyageCard::SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return m_bVoyaging && GetZoneId() == ZoneId::Exile;
}

bool CCosimaGodOfTheVoyageCard::BeforeVoyage(CAbilityAction* pAction)
{
	if (!m_bVoyaging || GetZoneId() != ZoneId::Exile)
		return true;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Put a voyage counter on Cosima");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Return Cosima to the battlefield");
		entries.push_back(entry);
	}
	m_VoyageSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CCosimaGodOfTheVoyageCard::OnVoyageSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	if (!m_bVoyaging || GetZoneId() != ZoneId::Exile)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
		{
			CCardCounterModifier(_T("voyage counter"), +1).ApplyTo(this);
			continue;
		}

		int nX = GetCounterContainer()->GetCounter(_T("voyage counter"))->GetCount();
		m_bVoyaging = FALSE;
		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(this);
		if (GetZoneId() == ZoneId::Battlefield && nX > 0)
			CCardCounterModifier(_T("+1/+1"), +nX).ApplyTo(this);
		if (nX > 0)
			DrawCards(GetGame(), pSelectionPlayer, nX);
	}
}

bool CCosimaGodOfTheVoyageCard::SetVehicleDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (!IsBackFaceUp() || GetZoneId() != ZoneId::Battlefield || !pFromCard || !CCrewSupport::Find(pFromCard))
		return false;
	triggerContext.nValue1 = (DWORD)(-(int)damage.m_nLifeDelta);
	triggerContext.nValue2 = (DWORD)pToPlayer;
	return true;
}

bool CCosimaGodOfTheVoyageCard::BeforeExileTop(CAbilityAction* pAction)
{
	int nCount = GetTriggerValue1(pAction);
	CPlayer* pPlayer = (CPlayer*)(DWORD)GetTriggerValue2(pAction);
	if (!pPlayer)
		return true;
	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
	for (int i = 0; i < nCount && pLibrary->GetSize() > 0; ++i)
		CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pPlayer).ApplyTo(pLibrary->GetAt(pLibrary->GetSize() - 1));
	return true;
}

CTheOmenkeelCard::CTheOmenkeelCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Omenkeel"), CardType::Artifact | CardType::Legendary, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Artifact)
{
	// The back face of Cosima, God of the Voyage (its abilities are in that card)
}

//____________________________________________________________________________
//
CCosmosChargerCard::CCosmosChargerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Cosmos Charger"), CardType::Creature, CREATURE_TYPE2(Horse, Spirit), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
	, m_Foretell(this)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Flying
	// Foretelling cards from your hand costs {1} less and can be done on any player's turn.
	// Not implemented: the engine can't change the foretell ability of other cards.

	// Foretell {2}{U}
	m_Foretell.AddForetoldSpell(_T("2") BLUE_MANA_TEXT);
}

CCycloneSummonerCard::CCycloneSummonerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cyclone Summoner"), CardType::Creature, CREATURE_TYPE2(Giant, Wizard), nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(7), Life(7))
{
	// When this creature enters, if you cast it from your hand, return all permanents to their owners' hands except for Giants,
	// Wizards, and lands. (cast: the creature spells are cast from the hand, except the ones cast from other zones by other cards)
	AddEnterIfTrigger(this, &CCycloneSummonerCard::SetCastContext, &CCycloneSummonerCard::BeforeBounce);
}

bool CCycloneSummonerCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CCycloneSummonerCard::BeforeBounce(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (CardTypeComparer(CardType::_Land, false)(pCard) || CreatureTypeComparer(CREATURE_TYPE2(Giant, Wizard), false)(pCard))
				continue;
			cards.AddCard(pCard, CardPlacement::Top);
		}
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	return true;
}

CDraugrThoughtThiefCard::CDraugrThoughtThiefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Draugr Thought-Thief"), CardType::Creature, CREATURE_TYPE2(Zombie, Rogue), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CDraugrThoughtThiefCard::OnCardSelected))
{
	// When this creature enters, look at the top card of target player's library. You may put that card into their graveyard.
	AddEnterTargetPlayerTrigger(this, &CDraugrThoughtThiefCard::BeforeLook, Characteristic::Negative);
}

bool CDraugrThoughtThiefCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return false;
	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = (DWORD)pTop;
	entry.cpAssociatedCard = pTop;
	entry.strText.Format(_T("Put %s into its owner's graveyard"), pTop->GetCardName(TRUE));
	entries.push_back(entry);
	m_CardSelection.AddSelectionRequest(entries, 0, 1, NULL, pAction->GetController());
	return false;
}

void CDraugrThoughtThiefCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

CFrostAugurCard::CFrostAugurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frost Augur"), CardType::Creature | CardType::Snow, CREATURE_TYPE2(Human, Wizard), nID,
		BLUE_MANA_TEXT, Power(1), Life(2))
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CFrostAugurCard::OnCardSelected))
{
	// {S}, {T}: Look at the top card of your library. If it's a snow card, you may reveal it and put it into your hand.
	// Partial: {S} is paid as {1} with at least one untapped snow land.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("{S}, {T}: Look at the top card of your library; a snow card may go to your hand. Activates"));
	AddPlayableIf(this, cpAbility.GetPointer(), &CFrostAugurCard::CanPaySnow);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFrostAugurCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

BOOL CFrostAugurCard::CanPaySnow(BOOL bIncludeTricks)
{
	return CountUntappedSnowLands(GetController()) >= 1;
}

bool CFrostAugurCard::BeforeLook(CAbilityAction* pAction)
{
	CZone* pLibrary = pAction->GetController()->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if (!CardTypeComparer(CardType::Snow, false)(pTop))
		return true;

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = (DWORD)pTop;
	entry.cpAssociatedCard = pTop;
	entry.strText.Format(_T("Reveal %s and put it into your hand"), pTop->GetCardName(TRUE));
	entries.push_back(entry);
	m_CardSelection.AddSelectionRequest(entries, 0, 1, NULL, pAction->GetController());
	return true;
}

void CFrostAugurCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

CFrostpeakYetiCard::CFrostpeakYetiCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frostpeak Yeti"), CardType::Creature | CardType::Snow, CREATURE_TYPE(Yeti), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// {1}{S}: This creature can't be blocked this turn.
	// Partial: {1}{S} is paid as {2} with at least one untapped snow land.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->SetAbilityText(_T("{1}{S}: This creature can't be blocked this turn. Activates"));
	AddPlayableIf(this, cpAbility.GetPointer(), &CFrostpeakYetiCard::CanPaySnow);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFrostpeakYetiCard::BeforeUnblockable));
	AddAbility(cpAbility.GetPointer());
}

BOOL CFrostpeakYetiCard::CanPaySnow(BOOL bIncludeTricks)
{
	return CountUntappedSnowLands(GetController()) >= 1;
}

bool CFrostpeakYetiCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE);
	return true;
}

CFrostpyreArcanistCard::CFrostpyreArcanistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frostpyre Arcanist"), CardType::Creature, CREATURE_TYPE2(Giant, Wizard), nID,
		_T("4") BLUE_MANA_TEXT, Power(2), Life(5))
	, m_SearchFilter(_T("an instant or sorcery card with the same name as a card in your graveyard"),
		_T("instant or sorcery cards with the same name as a card in your graveyard"), new SameNameInGraveyardComparer(this))
{
	// This spell costs {1} less to cast if you control a Giant or a Wizard. (as Academy Journeymage)
	AddPlayableIf(this, GetSpells().GetAt(0), &CFrostpyreArcanistCard::NoGiantOrWizard);
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("3") BLUE_MANA_TEXT, TRUE));
		cpSpell->SetMainSpell(FALSE);
		AddPlayableIf(this, cpSpell.GetPointer(), &CFrostpyreArcanistCard::ControlsGiantOrWizard);
		AddSpell(cpSpell.GetPointer());
	}

	// When this creature enters, search your library for an instant or sorcery card with the same name as a card in your graveyard,
	// reveal it, put it into your hand, then shuffle.
	AddEnterTrigger(this, &CFrostpyreArcanistCard::BeforeSearch);
}

BOOL CFrostpyreArcanistCard::ControlsGiantOrWizard(BOOL bIncludeTricks)
{
	CCountedCardContainer creatures;
	GetCreaturesOfType(GetGame(), GetController(), CREATURE_TYPE2(Giant, Wizard), creatures);
	return creatures.GetSize() > 0;
}

BOOL CFrostpyreArcanistCard::NoGiantOrWizard(BOOL bIncludeTricks)
{
	return !ControlsGiantOrWizard(bIncludeTricks);
}

bool CFrostpyreArcanistCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_SearchFilter);
	return true;
}

CIcebreakerKrakenCard::CIcebreakerKrakenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Icebreaker Kraken"), CardType::Creature | CardType::Snow, CREATURE_TYPE(Kraken), nID,
		_T("10") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(8), Life(8))
	, m_SnowLandFilter(_T("a snow land"), _T("snow lands"),
		new AndCardComparer(new CardTypeComparer(CardType::Snow, false), new CardTypeComparer(CardType::_Land, false)))
{
	// Affinity for snow lands (as the affinity of Throne of Eldraine)
	AddCountReductionSpells(this, m_Reductions, 10, BLUE_MANA_TEXT BLUE_MANA_TEXT, 1, &CountYourSnowLands);

	// When this creature enters, artifacts and creatures target opponent controls don't untap during that player's next untap step.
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
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIcebreakerKrakenCard::BeforeFreeze));
		AddAbility(cpAbility.GetPointer());
	}

	// Return three snow lands you control to their owner's hand: Return this creature to its owner's hand.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddReturnFromPlayCardCost(3, &m_SnowLandFilter);
		cpAbility->SetAbilityText(_T("Return three snow lands you control to their owner's hand: Return this creature to its owner's hand. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIcebreakerKrakenCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CIcebreakerKrakenCard::BeforeFreeze(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (AnyCreatureComparer()(pCard) || CardTypeComparer(CardType::Artifact, false)(pCard))
			SkipNextUntapStep(pCard);
	}
	return false;
}

bool CIcebreakerKrakenCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

CIngaRuneEyesCard::CIngaRuneEyesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Inga Rune-Eyes"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
	, m_nTurn(-1)
	, m_nDeaths(0)
{
	// When Inga Rune-Eyes enters, scry 3.
	AddEnterTrigger(this, &CIngaRuneEyesCard::BeforeScry);

	// When Inga Rune-Eyes dies, draw three cards if three or more creatures died this turn. (the creatures that die are counted in
	// any zone, without triggering; the condition is checked as it resolves)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CIngaRuneEyesCard::SetDeathContext));
		AddAbility(cpAbility.GetPointer());
	}
	AddDiesTrigger(this, &CIngaRuneEyesCard::BeforeDraw);
}

bool CIngaRuneEyesCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 3, this).ApplyTo(pAction->GetController());
	return true;
}

bool CIngaRuneEyesCard::SetDeathContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nDeaths = 0;
	}
	++m_nDeaths;
	return false;
}

bool CIngaRuneEyesCard::BeforeDraw(CAbilityAction* pAction)
{
	if (m_nTurn == GetGame()->GetGameTurnNumber() && m_nDeaths >= 3)
		DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

CKarfellHarbingerCard::CKarfellHarbingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Karfell Harbinger"), CardType::Creature, CREATURE_TYPE2(Zombie, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// {T}: Add {U}. Spend this mana only to foretell a card from your hand or cast an instant or sorcery spell.
	// Partial: the engine has no restricted mana (the mana can be spent on anything).
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, BLUE_MANA_TEXT));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());
}

CLittjaraKinseekersCard::CLittjaraKinseekersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Littjara Kinseekers"), CardType::Creature, CREATURE_TYPE(Shapeshifter), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(4))
{
	// Changeling
	GetCardKeyword()->AddChangeling(FALSE);

	// When this creature enters, if you control three or more creatures that share a creature type, put a +1/+1 counter on this
	// creature, then scry 1.
	AddEnterIfTrigger(this, &CLittjaraKinseekersCard::SetEnterContext, &CLittjaraKinseekersCard::BeforeCounter);
}

bool CLittjaraKinseekersCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return CountGreatestSharedCreatureType(GetGame(), GetController()) >= 3;
}

bool CLittjaraKinseekersCard::BeforeCounter(CAbilityAction* pAction)
{
	if (CountGreatestSharedCreatureType(GetGame(), pAction->GetController()) < 3)
		return true;
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

CMistwalkerCard::CMistwalkerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Mistwalker"), CardType::Creature, CREATURE_TYPE(Shapeshifter), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(4))
{
	// Changeling
	GetCardKeyword()->AddChangeling(FALSE);

	// Flying
	// {1}{U}: This creature gets +1/-1 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("This creature gets +1/-1 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMistwalkerCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CMistwalkerCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, -1);
	return true;
}

COrvarTheAllFormCard::COrvarTheAllFormCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Orvar, the All-Form"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Shapeshifter), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Changeling
	GetCardKeyword()->AddChangeling(FALSE);

	// Whenever you cast an instant or sorcery spell, if it targets one or more other permanents you control, create a token that's a
	// copy of one of those permanents. (the first of those targets; the spell is on top of the stack as it's cast)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COrvarTheAllFormCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COrvarTheAllFormCard::BeforeCopy));
	AddAbility(cpAbility.GetPointer());

	// When a spell or ability an opponent controls causes you to discard this card, create a token that's a copy of target
	// permanent.
	// Not implemented: the engine doesn't say who caused a discard.
}

bool COrvarTheAllFormCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	const CStackAbilityAction* pTop = GetGame()->GetStack().GetTopAction();
	CTargetActionCommon* pTargetAction = dynamic_cast<CTargetActionCommon*>(const_cast<CStackAbilityAction*>(pTop));
	if (!pTargetAction)
		return false;
	CCountedCardContainer targets;
	pTargetAction->GetTargetGroup().GetCardSubjects(targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pTarget = targets.GetAt(i);
		if (pTarget != this && pTarget->GetZoneId() == ZoneId::Battlefield && pTarget->GetController() == GetController())
		{
			triggerContext.nValue1 = (DWORD)pTarget;
			return true;
		}
	}
	return false;
}

bool COrvarTheAllFormCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)(DWORD)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCopyModifier(GetGame(), this).ApplyTo(pCard);
	return true;
}

CPilferingHawkCard::CPilferingHawkCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Pilfering Hawk"), CardType::Creature | CardType::Snow, CREATURE_TYPE(Bird), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(2))
{
	// Flying
	// {S}, {T}: Draw a card, then discard a card.
	// Partial: {S} is paid as {1} with at least one untapped snow land.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("{S}, {T}: Draw a card, then discard a card. Activates"));
	AddPlayableIf(this, cpAbility.GetPointer(), &CPilferingHawkCard::CanPaySnow);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPilferingHawkCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

BOOL CPilferingHawkCard::CanPaySnow(BOOL bIncludeTricks)
{
	return CountUntappedSnowLands(GetController()) >= 1;
}

bool CPilferingHawkCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

CSurtlandElementalistCard::CSurtlandElementalistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Surtland Elementalist"), CardType::Creature, CREATURE_TYPE2(Giant, Wizard), nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(8), Life(8))
	, m_GiantFilter(_T("a Giant card"), _T("Giant cards"), new CreatureTypeComparer(CREATURE_TYPE(Giant), false))
{
	// As an additional cost to cast this spell, reveal a Giant card from your hand or pay {2}. (as Daring Buccaneer)
	GetSpells().GetAt(0)->GetCost().AddRevealCardCost(1, &m_GiantFilter);
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(),
			_T("7") BLUE_MANA_TEXT BLUE_MANA_TEXT, TRUE));
		cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
	}

	// Whenever this creature attacks, you may cast an instant or sorcery spell from your hand without paying its mana cost.
	// Not implemented: the engine can't cast a spell without paying its mana cost.
}

CUnderseaInvaderCard::CUnderseaInvaderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Undersea Invader"), CardType::Creature, CREATURE_TYPE2(Giant, Rogue), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(6))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// This creature enters tapped.
	SetIntoPlayTapped();
}

//____________________________________________________________________________
//
#define KOMAS_COIL_TOKEN_NAME		_T("Koma's Coil")
#define KOMAS_COIL_TOKEN_ID			55194
#define ICY_MANALITH_TOKEN_NAME		_T("Icy Manalith")
#define ICY_MANALITH_TOKEN_ID		55195

//____________________________________________________________________________
//
CBloodlinePretenderCard::CBloodlinePretenderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bloodline Pretender"), CardType::_ArtifactCreature, CREATURE_TYPE(Shapeshifter), nID,
		_T("3"), Power(2), Life(2))
	, m_TypeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CBloodlinePretenderCard::OnTypeSelected))
	, m_SelectedType(SingleCreatureType::Null)
{
	// Changeling
	GetCardKeyword()->AddChangeling(FALSE);

	// As this creature enters, choose a creature type.
	// Partial: the type is chosen by a trigger as it enters.
	AddEnterTrigger(this, &CBloodlinePretenderCard::BeforeChooseType);

	// Whenever another creature you control of the chosen type enters, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBloodlinePretenderCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodlinePretenderCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CBloodlinePretenderCard::BeforeChooseType(CAbilityAction* pAction)
{
	m_SelectedType = SingleCreatureType::Null;
	AddCreatureTypeSelection(this, m_TypeSelection, pAction->GetController(), 0);
	return true;
}

void CBloodlinePretenderCard::OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_SelectedType = SingleCreatureType((SingleCreatureType::Enum)it->dwContext);
}

bool CBloodlinePretenderCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && !(m_SelectedType == SingleCreatureType::Null) && CreatureTypeComparer(m_SelectedType, false)(pCard);
}

bool CBloodlinePretenderCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

CFirjaJudgeOfValorCard::CFirjaJudgeOfValorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Firja, Judge of Valor"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Angel, Cleric), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(4))
{
	// Flying, lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Whenever you cast your second spell each turn, look at the top three cards of your library. Put one of them into your hand
	// and the rest into your graveyard.
	AddSecondSpellTrigger(this, &CFirjaJudgeOfValorCard::SetSecondSpellContext, &CFirjaJudgeOfValorCard::BeforeLook);
}

bool CFirjaJudgeOfValorCard::SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetController()->GetTurnCastedSpellCount() == 2;
}

bool CFirjaJudgeOfValorCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = pController->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > 3)
		nCount = 3;
	if (nCount <= 0)
		return true;

	// (as Ral, Izzet Viceroy)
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
	pModifier.SetReorderInformation(
		true,
		ZoneId::Graveyard,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top);
	pModifier.ApplyTo(pController);
	return true;
}

CHaraldKingOfSkemfarCard::CHaraldKingOfSkemfarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Harald, King of Skemfar"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(2))
	, m_LookFilter(_T("an Elf, Warrior, or Tyvar card"), _T("Elf, Warrior, or Tyvar cards"),
		new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE2(Elf, Warrior), false),
			new PlaneswalkerTypeComparer(PlaneswalkerType::Tyvar)))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When Harald enters, look at the top five cards of your library. You may reveal an Elf, Warrior, or Tyvar card from among them
	// and put it into your hand. Put the rest on the bottom of your library in a random order.
	AddEnterTrigger(this, &CHaraldKingOfSkemfarCard::BeforeLook);
}

bool CHaraldKingOfSkemfarCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHand(GetGame(), pAction->GetController(), 5, &m_LookFilter);
	return true;
}

CImmersturmPredatorCard::CImmersturmPredatorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Immersturm Predator"), CardType::Creature, CREATURE_TYPE2(Vampire, Dragon), nID,
		_T("2") BLACK_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Flying
	// Whenever this creature becomes tapped, exile up to one target card from a graveyard and put a +1/+1 counter on this creature.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
									 CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new TrueCardComparer);
		cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CImmersturmPredatorCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// Sacrifice another creature: This creature gains indestructible until end of turn. Tap it.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
		cpAbility->SetAbilityText(_T("Sacrifice another creature: This creature gains indestructible until end of turn. Tap it. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CImmersturmPredatorCard::BeforeIndestructible));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CImmersturmPredatorCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return false;
}

bool CImmersturmPredatorCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	GainCardKeyword(this, CardKeyword::Indestructible);
	CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

CKardurDoomscourgeCard::CKardurDoomscourgeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kardur, Doomscourge"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Demon, Berserker), nID,
		_T("2") BLACK_MANA_TEXT RED_MANA_TEXT, Power(4), Life(3))
{
	// When Kardur enters, until your next turn, creatures your opponents control attack each combat if able and attack a player
	// other than you if able.
	// Partial: only the creatures on the battlefield as it resolves (the other player is always you in a two-player game).
	AddEnterTrigger(this, &CKardurDoomscourgeCard::BeforeAttack);

	// Whenever an attacking creature dies, each opponent loses 1 life and you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKardurDoomscourgeCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKardurDoomscourgeCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CKardurDoomscourgeCard::BeforeAttack(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), FALSE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		CreatureKeywordUntilYourNextTurn(creatures.GetAt(i), CreatureKeyword::MustAttackEachCombat, pAction->GetController());
	return true;
}

bool CKardurDoomscourgeCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	return pCreature && pCreature->IsAttacking();
}

bool CKardurDoomscourgeCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

CKollTheForgemasterCard::CKollTheForgemasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Koll, the Forgemaster"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dwarf, Warrior), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever another nontoken creature you control dies, if it was enchanted or equipped, return it to its owner's hand.
	AddAnotherCreatureDiesTrigger(this, &CKollTheForgemasterCard::SetDiesContext, &CKollTheForgemasterCard::BeforeReturn);

	// Creature tokens you control that are enchanted or equipped get +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new CardTypeComparer(CardType::Token, false), new EnchantedOrEquippedCreatureComparer),
			Power(+1), Life(+1)));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CKollTheForgemasterCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard == this || pCard->GetCardType().IsToken() || !EnchantedOrEquippedCreatureComparer()(pCard))
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CKollTheForgemasterCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)(DWORD)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return true;
}

CKomaCosmosSerpentCard::CKomaCosmosSerpentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Koma, Cosmos Serpent"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Serpent), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(6))
	, m_OtherSerpentFilter(_T("another Serpent"), _T("other Serpents"),
		new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Serpent), false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// At the beginning of each upkeep, create a 3/3 blue Serpent creature token named Koma's Coil.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKomaCosmosSerpentCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}

	// Sacrifice another Serpent: Choose one -
	// - Tap target permanent. Its activated abilities can't be activated this turn.
	//   Partial: its activated abilities can still be activated.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new TrueCardComparer, FALSE));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherSerpentFilter);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKomaCosmosSerpentCard::BeforeTap));
		AddAbility(cpAbility.GetPointer());
	}
	// - Koma gains indestructible until end of turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherSerpentFilter);
		cpAbility->SetAbilityText(_T("Sacrifice another Serpent: Koma gains indestructible until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKomaCosmosSerpentCard::BeforeIndestructible));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKomaCosmosSerpentCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), KOMAS_COIL_TOKEN_NAME, KOMAS_COIL_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CKomaCosmosSerpentCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

bool CKomaCosmosSerpentCard::BeforeIndestructible(CAbilityAction* pAction)
{
	GainCardKeyword(this, CardKeyword::Indestructible);
	return true;
}

CMajaBretagardProtectorCard::CMajaBretagardProtectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Maja, Bretagard Protector"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Other creatures you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))),
				Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Landfall - Whenever a land you control enters, create a 1/1 white Human Warrior creature token.
	AddLandfallTrigger(this, &CMajaBretagardProtectorCard::BeforeToken);
}

bool CMajaBretagardProtectorCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_WARRIOR_B_TOKEN_NAME, HUMAN_WARRIOR_B_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

CNarfiBetrayerKingCard::CNarfiBetrayerKingCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Narfi, Betrayer King"), CardType::Creature | CardType::Legendary | CardType::Snow,
		CREATURE_TYPE2(Zombie, Wizard), nID,
		_T("3") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(3))
{
	// Other snow and Zombie creatures you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(
					new OrCardComparer(new CardTypeComparer(CardType::Snow, false), new CreatureTypeComparer(CREATURE_TYPE(Zombie), false)),
					new NegateCardComparer(new SpecificCardComparer(this))),
				Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// {S}{S}{S}: Return this card from your graveyard to the battlefield tapped.
	// Partial: {S}{S}{S} is paid as {3} with at least three untapped snow lands.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
		cpAbility->SetPlayableFrom(ZoneId::Graveyard);
		cpAbility->SetAbilityText(_T("{S}{S}{S}: Return this card from your graveyard to the battlefield tapped. Activates"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CNarfiBetrayerKingCard::CanPaySnow);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNarfiBetrayerKingCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CNarfiBetrayerKingCard::CanPaySnow(BOOL bIncludeTricks)
{
	return GetZoneId() == ZoneId::Graveyard && CountUntappedSnowLands(GetController()) >= 3;
}

bool CNarfiBetrayerKingCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return true;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	if (GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

CSarulfRealmEaterCard::CSarulfRealmEaterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sarulf, Realm Eater"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Wolf), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Whenever a permanent an opponent controls is put into a graveyard from the battlefield, put a +1/+1 counter on Sarulf.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->GetTrigger().SetFromOpponentsOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSarulfRealmEaterCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your upkeep, if Sarulf has one or more +1/+1 counters on it, you may remove all of them. If you do, exile
	// each other nonland permanent with mana value less than or equal to the number of counters removed this way.
	AddStepTrigger(this, NodeId::UpkeepStep, true, &CSarulfRealmEaterCard::SetUpkeepContext, &CSarulfRealmEaterCard::BeforeExile);
}

bool CSarulfRealmEaterCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

bool CSarulfRealmEaterCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 1)(this);
}

bool CSarulfRealmEaterCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	int nCount = GetCounterContainer()->GetCounter(_T("+1/+1"))->GetCount();
	if (nCount <= 0)
		return true;
	CCardCounterModifier(_T("+1/+1"), -nCount).ApplyTo(this);

	CCountedCardContainer cards;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard != this && !CardTypeComparer(CardType::_Land, false)(pCard) && (int)pCard->GetConvertedManaCost() <= nCount)
				cards.AddCard(pCard, CardPlacement::Top);
		}
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	return true;
}

CScornEffigyCard::CScornEffigyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scorn Effigy"), CardType::_ArtifactCreature, CREATURE_TYPE(Scarecrow), nID,
		_T("3"), Power(2), Life(3))
	, m_Foretell(this)
{
	// Foretell {0}
	m_Foretell.AddForetoldSpell(_T("0"));
}

CSvellaIceShaperCard::CSvellaIceShaperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Svella, Ice Shaper"), CardType::Creature | CardType::Legendary | CardType::Snow,
		CREATURE_TYPE2(Troll, Warrior), nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(4))
{
	// {3}, {T}: Create a colorless snow artifact token named Icy Manalith with "{T}: Add one mana of any color."
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Create an Icy Manalith token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSvellaIceShaperCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());

	// {6}{R}{G}, {T}: Look at the top four cards of your library. You may cast a spell from among them without paying its mana
	// cost. Put the rest on the bottom of your library in a random order.
	// Not implemented: the engine can't cast a spell without paying its mana cost.
}

bool CSvellaIceShaperCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), ICY_MANALITH_TOKEN_NAME, ICY_MANALITH_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

CVegaTheWatcherCard::CVegaTheWatcherCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Vega, the Watcher"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Bird, Spirit), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Flying
	// Whenever you cast a spell from anywhere other than your hand, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Stack));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVegaTheWatcherCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVegaTheWatcherCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CVegaTheWatcherCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && pFromZone && pFromZone->GetZoneId() != ZoneId::Hand;
}

bool CVegaTheWatcherCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
