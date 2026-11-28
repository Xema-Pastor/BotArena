#include "stdafx.h"
#include "CardZendikarRising.h"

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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CBaseCampCard);
		DEFINE_CARD(CCrawlingBarrensCard);
		DEFINE_CARD(CThroneOfMakindiCard);
		DEFINE_CARD(CBranchloftPathwayCard);
		DEFINE_CARD(CBoulderloftPathwayCard);
		DEFINE_CARD(CBrightclimbPathwayCard);
		DEFINE_CARD(CGrimclimbPathwayCard);
		DEFINE_CARD(CClearwaterPathwayCard);
		DEFINE_CARD(CMurkwaterPathwayCard);
		DEFINE_CARD(CCragcrownPathwayCard);
		DEFINE_CARD(CTimbercrownPathwayCard);
		DEFINE_CARD(CNeedlevergePathwayCard);
		DEFINE_CARD(CPillarvergePathwayCard);
		DEFINE_CARD(CRiverglidePathwayCard);
		DEFINE_CARD(CLavaglidePathwayCard);
		DEFINE_CARD(CJaceMirrorMageCard);
		DEFINE_CARD(CNahiriHeirOfTheAncientsCard);
		DEFINE_CARD(CNissaOfShadowedBoughsCard);
		DEFINE_CARD(CBubbleSnareCard);
		DEFINE_CARD(CConfoundingConundrumCard);
		DEFINE_CARD(CFelidarRetreatCard);
		DEFINE_CARD(CJourneyToOblivionCard);
		DEFINE_CARD(CNahirisBindingCard);
		DEFINE_CARD(CNissasZendikonCard);
		DEFINE_CARD(CRoilingVortexCard);
		DEFINE_CARD(CRoostOfDrakesCard);
		DEFINE_CARD(CCliffhavenKitesailCard);
		DEFINE_CARD(CForsakenMonumentCard);
		DEFINE_CARD(CMaulOfTheSkyclavesCard);
		DEFINE_CARD(CMindCarverCard);
		DEFINE_CARD(CRavagersMaceCard);
		DEFINE_CARD(CRelicAmuletCard);
		DEFINE_CARD(CRelicAxeCard);
		DEFINE_CARD(CRelicVialCard);
		DEFINE_CARD(CScavengedBladeCard);
		DEFINE_CARD(CSkyclavePickAxeCard);
		DEFINE_CARD(CSkyclaveRelicCard);
		DEFINE_CARD(CSpareSuppliesCard);
		DEFINE_CARD(CUtilityKnifeCard);
		DEFINE_CARD(CAdventureAwaitsCard);
		DEFINE_CARD(CAgadeemsAwakeningCard);
		DEFINE_CARD(CAgadeemTheUndercryptCard);
		DEFINE_CARD(CBalaGedRecoveryCard);
		DEFINE_CARD(CBalaGedSanctuaryCard);
		DEFINE_CARD(CBloodBeckoningCard);
		DEFINE_CARD(CBloodchiefsThirstCard);
		DEFINE_CARD(CBloodPriceCard);
		DEFINE_CARD(CCleansingWildfireCard);
		DEFINE_CARD(CCovetedPrizeCard);
		DEFINE_CARD(CEmeriasCallCard);
		DEFINE_CARD(CEmeriaShatteredSkyclaveCard);
		DEFINE_CARD(CFeedTheSwarmCard);
		DEFINE_CARD(CFieldResearchCard);
		DEFINE_CARD(CInscriptionOfInsightCard);
		DEFINE_CARD(CInscriptionOfRuinCard);
		DEFINE_CARD(CLullmagesDominationCard);
		DEFINE_CARD(CMaddeningCacophonyCard);
		DEFINE_CARD(CMakindiStampedeCard);
		DEFINE_CARD(CMakindiMesasCard);
		DEFINE_CARD(CMindDrainCard);
		DEFINE_CARD(CNahirisLithoformingCard);
		DEFINE_CARD(COnduInversionCard);
		DEFINE_CARD(COnduSkyruinsCard);
		DEFINE_CARD(CPelakkaPredationCard);
		DEFINE_CARD(CPelakkaCavernsCard);
		DEFINE_CARD(CReclaimTheWastesCard);
		DEFINE_CARD(CRoilEruptionCard);
		DEFINE_CARD(CScaleTheHeightsCard);
		DEFINE_CARD(CSeaGateRestorationCard);
		DEFINE_CARD(CSeaGateRebornCard);
		DEFINE_CARD(CShadowsVerdictCard);
		DEFINE_CARD(CShatterskullSmashingCard);
		DEFINE_CARD(CShatterskullTheHammerPassCard);
		DEFINE_CARD(CSkyclavePlunderCard);
		DEFINE_CARD(CSongMadTreacheryCard);
		DEFINE_CARD(CSongMadRuinsCard);
		DEFINE_CARD(CStrengthOfSolidarityCard);
		DEFINE_CARD(CThunderingRebukeCard);
		DEFINE_CARD(CThwartTheGraveCard);
		DEFINE_CARD(CTurntimberSymbiosisCard);
		DEFINE_CARD(CTurntimberSerpentineWoodCard);
		DEFINE_CARD(CVastwoodSurgeCard);
		DEFINE_CARD(CZofConsumptionCard);
		DEFINE_CARD(CZofBloodbogCard);
		DEFINE_CARD(CAlliedAssaultCard);
		DEFINE_CARD(CAnticognitionCard);
		DEFINE_CARD(CBeyeenVeilCard);
		DEFINE_CARD(CBeyeenCoastCard);
		DEFINE_CARD(CBrokenWingsCard);
		DEFINE_CARD(CChillingTrapCard);
		DEFINE_CARD(CCinderclasmCard);
		DEFINE_CARD(CConcertedDefenseCard);
		DEFINE_CARD(CDauntlessUnityCard);
		DEFINE_CARD(CDeadlyAllianceCard);
		DEFINE_CARD(CDeliberateCard);
		DEFINE_CARD(CGlacialGraspCard);
		DEFINE_CARD(CHagraMaulingCard);
		DEFINE_CARD(CHagraBroodpitCard);
		DEFINE_CARD(CInordinateRageCard);
		DEFINE_CARD(CInscriptionOfAbundanceCard);
		DEFINE_CARD(CJwariDisruptionCard);
		DEFINE_CARD(CJwariRuinsCard);
		DEFINE_CARD(CKabiraTakedownCard);
		DEFINE_CARD(CKabiraPlateauCard);
		DEFINE_CARD(CKazuulsFuryCard);
		DEFINE_CARD(CKazuulsCliffsCard);
		DEFINE_CARD(CKhalniAmbushCard);
		DEFINE_CARD(CKhalniTerritoryCard);
		DEFINE_CARD(CMalakirRebirthCard);
		DEFINE_CARD(CMalakirMireCard);
		DEFINE_CARD(CMightOfMurasaCard);
		DEFINE_CARD(CMoltenBlastCard);
		DEFINE_CARD(COblivionsHungerCard);
		DEFINE_CARD(CPracticedTacticsCard);
		DEFINE_CARD(CResoluteStrikeCard);
		DEFINE_CARD(CRoilingRegrowthCard);
		DEFINE_CARD(CSejiriShelterCard);
		DEFINE_CARD(CSejiriGlacierCard);
		DEFINE_CARD(CShellShieldCard);
		DEFINE_CARD(CSilundiVisionCard);
		DEFINE_CARD(CSilundiIsleCard);
		DEFINE_CARD(CSizzlingBarrageCard);
		DEFINE_CARD(CSoulShatterCard);
		DEFINE_CARD(CSpikefieldHazardCard);
		DEFINE_CARD(CSpikefieldCaveCard);
		DEFINE_CARD(CSpoilsOfAdventureCard);
		DEFINE_CARD(CSynchronizedSpellcraftCard);
		DEFINE_CARD(CValakutAwakeningCard);
		DEFINE_CARD(CValakutStoneforgeCard);
		DEFINE_CARD(CVastwoodFortificationCard);
		DEFINE_CARD(CVastwoodThicketCard);
		DEFINE_CARD(CAngelheartProtectorCard);
		DEFINE_CARD(CAngelOfDestinyCard);
		DEFINE_CARD(CArchonOfEmeriaCard);
		DEFINE_CARD(CArchpriestOfIonaCard);
		DEFINE_CARD(CAttendedHealerCard);
		DEFINE_CARD(CCanyonJerboaCard);
		DEFINE_CARD(CCliffhavenSellSwordCard);
		DEFINE_CARD(CEmeriaCaptainCard);
		DEFINE_CARD(CExpeditionHealerCard);
		DEFINE_CARD(CFarsightAdeptCard);
		DEFINE_CARD(CFearlessFledglingCard);
		DEFINE_CARD(CKabiraOutriderCard);
		DEFINE_CARD(CKitesailClericCard);
		DEFINE_CARD(CKorBlademasterCard);
		DEFINE_CARD(CKorCelebrantCard);
		DEFINE_CARD(CLegionAngelCard);
		DEFINE_CARD(CLuminarchAspirantCard);
		DEFINE_CARD(CMakindiOxCard);
		DEFINE_CARD(CMesaLynxCard);
		DEFINE_CARD(CPairedTacticianCard);
		DEFINE_CARD(CProwlingFelidarCard);
		DEFINE_CARD(CSeaGateBanneretCard);
		DEFINE_CARD(CShepherdOfHeroesCard);
		DEFINE_CARD(CSkyclaveApparitionCard);
		DEFINE_CARD(CSkyclaveClericCard);
		DEFINE_CARD(CSkyclaveBasilicaCard);
		DEFINE_CARD(CSquadCommanderCard);
		DEFINE_CARD(CTazeemRaptorCard);
		DEFINE_CARD(CTazriBeaconOfUnityCard);
		DEFINE_CARD(CAncientGreenwardenCard);
		DEFINE_CARD(CAshayaSoulOfTheWildCard);
		DEFINE_CARD(CCanopyBalothCard);
		DEFINE_CARD(CCragplateBalothCard);
		DEFINE_CARD(CDauntlessSurvivorCard);
		DEFINE_CARD(CGnarlidColonyCard);
		DEFINE_CARD(CIridescentHornbeetleCard);
		DEFINE_CARD(CJoragaVisionaryCard);
		DEFINE_CARD(CKazanduMammothCard);
		DEFINE_CARD(CKazanduValleyCard);
		DEFINE_CARD(CKazanduNectarpotCard);
		DEFINE_CARD(CKazanduStomperCard);
		DEFINE_CARD(CMurasaBruteCard);
		DEFINE_CARD(COranRiefOozeCard);
		DEFINE_CARD(CScuteSwarmCard);
		DEFINE_CARD(CSpringmantleClericCard);
		DEFINE_CARD(CSwarmShamblerCard);
		DEFINE_CARD(CTajuruBlightbladeCard);
		DEFINE_CARD(CTajuruParagonCard);
		DEFINE_CARD(CTajuruSnarecasterCard);
		DEFINE_CARD(CTangledFlorahedronCard);
		DEFINE_CARD(CTangledValeCard);
		DEFINE_CARD(CTauntingArbormageCard);
		DEFINE_CARD(CTerritorialScythecatCard);
		DEFINE_CARD(CTurntimberAsceticCard);
		DEFINE_CARD(CVeteranAdventurerCard);
		DEFINE_CARD(CVineGeckoCard);
		DEFINE_CARD(CAkoumHellhoundCard);
		DEFINE_CARD(CAkoumWarriorCard);
		DEFINE_CARD(CAkoumTeethCard);
		DEFINE_CARD(CArdentElectromancerCard);
		DEFINE_CARD(CExpeditionChampionCard);
		DEFINE_CARD(CFirebladeChargerCard);
		DEFINE_CARD(CFissureWizardCard);
		DEFINE_CARD(CGomaFadaVanguardCard);
		DEFINE_CARD(CGrotagBugCatcherCard);
		DEFINE_CARD(CKarganIntimidatorCard);
		DEFINE_CARD(CMagmaticChannelerCard);
		DEFINE_CARD(CPyroclasticHellionCard);
		DEFINE_CARD(CRelicRobberCard);
		DEFINE_CARD(CRockslideSorcererCard);
		DEFINE_CARD(CScorchRiderCard);
		DEFINE_CARD(CShatterskullChargerCard);
		DEFINE_CARD(CShatterskullMinotaurCard);
		DEFINE_CARD(CSkyclaveGeopedeCard);
		DEFINE_CARD(CSneakingGuideCard);
		DEFINE_CARD(CSpitfireLagacCard);
		DEFINE_CARD(CTeeterpeakAmbusherCard);
		DEFINE_CARD(CThunderingSparkmageCard);
		DEFINE_CARD(CTuktukRubblefortCard);
		DEFINE_CARD(CWaywardGuideBeastCard);
		DEFINE_CARD(CAcquisitionsExpertCard);
		DEFINE_CARD(CBlackbloomRogueCard);
		DEFINE_CARD(CBlackbloomBogCard);
		DEFINE_CARD(CDemonsDiscipleCard);
		DEFINE_CARD(CDranasSilencerCard);
		DEFINE_CARD(CDranaTheLastBloodchiefCard);
		DEFINE_CARD(CDreadwurmCard);
		DEFINE_CARD(CExpeditionSkulkerCard);
		DEFINE_CARD(CGhastlyGloomhunterCard);
		DEFINE_CARD(CGuulDrazMucklordCard);
		DEFINE_CARD(CHagraConstrictorCard);
		DEFINE_CARD(CHighbornVampireCard);
		DEFINE_CARD(CMalakirBloodPriestCard);
		DEFINE_CARD(CMaraudingBlightPriestCard);
		DEFINE_CARD(CNighthawkScavengerCard);
		DEFINE_CARD(CNimanaSkitterSneakCard);
		DEFINE_CARD(CNimanaSkydancerCard);
		DEFINE_CARD(CNullpriestOfOblivionCard);
		DEFINE_CARD(CScionOfTheSwarmCard);
		DEFINE_CARD(CShadowStingerCard);
		DEFINE_CARD(CSkyclaveShadeCard);
		DEFINE_CARD(CSkyclaveShadowcatCard);
		DEFINE_CARD(CTaboraxHopesDemiseCard);
		DEFINE_CARD(CCascadeSeerCard);
		DEFINE_CARD(CCharixTheRagingIsleCard);
		DEFINE_CARD(CClericOfChillDepthsCard);
		DEFINE_CARD(CCoralhelmChroniclerCard);
		DEFINE_CARD(CCunningGeysermageCard);
		DEFINE_CARD(CExpeditionDivinerCard);
		DEFINE_CARD(CLivingTempestCard);
		DEFINE_CARD(CMasterOfWindsCard);
		DEFINE_CARD(CMerfolkFalconerCard);
		DEFINE_CARD(CMerfolkWindrobberCard);
		DEFINE_CARD(CNimbleTrapfinderCard);
		DEFINE_CARD(CRisenRiptideCard);
		DEFINE_CARD(CRuinCrabCard);
		DEFINE_CARD(CSeafloorStalkerCard);
		DEFINE_CARD(CSkyclaveSquidCard);
		DEFINE_CARD(CSureFootedInfiltratorCard);
		DEFINE_CARD(CTazeemRoilmageCard);
		DEFINE_CARD(CThievingSkydiverCard);
		DEFINE_CARD(CUmaraWizardCard);
		DEFINE_CARD(CUmaraSkyfallsCard);
		DEFINE_CARD(CWindriderWizardCard);
		DEFINE_CARD(CZulaportDuelistCard);
		DEFINE_CARD(CAkiriFearlessVoyagerCard);
		DEFINE_CARD(CBrushfireElementalCard);
		DEFINE_CARD(CClericOfLifesBondCard);
		DEFINE_CARD(CGrakmawSkyclaveRavagerCard);
		DEFINE_CARD(CKarganWarleaderCard);
		DEFINE_CARD(CKazaRoilChaserCard);
		DEFINE_CARD(CLinvalaShieldOfSeaGateCard);
		DEFINE_CARD(CLullmagesFamiliarCard);
		DEFINE_CARD(CMossPitSkeletonCard);
		DEFINE_CARD(CMurasaRootgrazerCard);
		DEFINE_CARD(CMyriadConstructCard);
		DEFINE_CARD(COmnathLocusOfCreationCard);
		DEFINE_CARD(COrahSkyclaveHierophantCard);
		DEFINE_CARD(CPhylathWorldSculptorCard);
		DEFINE_CARD(CRelicGolemCard);
		DEFINE_CARD(CSeaGateColossusCard);
		DEFINE_CARD(CSkyclaveSentinelCard);
		DEFINE_CARD(CSoaringThoughtThiefCard);
		DEFINE_CARD(CStoneworkPackbeastCard);
		DEFINE_CARD(CUmaraMysticCard);
		DEFINE_CARD(CVerazolTheSplitCurrentCard);
		DEFINE_CARD(CYasharnImplacableEarthCard);
		DEFINE_CARD(CZagrasThiefOfHeartbeatsCard);
		DEFINE_CARD(CZarethSanTheTricksterCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
#define ELEMENTAL_BB_TOKEN_NAME	_T("Elemental (BB)")
#define ELEMENTAL_BB_TOKEN_ID	64168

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

//____________________________________________________________________________
//
CBaseCampCard::CBaseCampCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Base Camp"), nID)
{
	// This land enters tapped.
	SetIntoPlayTapped();

	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {T}: Add one mana of any color. Spend this mana only to cast a Cleric, Rogue, Warrior, or Wizard spell or to activate an
	// ability of a Cleric, Rogue, Warrior, or Wizard.
	// Partial: the mana can be spent on anything (the engine has no mana with restrictions).
	AddAnyColorManaAbility(this);
}

//____________________________________________________________________________
//
CCrawlingBarrensCard::CCrawlingBarrensCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Crawling Barrens"), nID)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {4}: Put two +1/+1 counters on this land. Then you may have it become a 0/0 Elemental creature until end of turn. It's
	// still a land. (one ability for each choice; the creature is the token Elemental (BB), as Waker of the Wilds)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
		cpAbility->SetAbilityText(_T("{4}: Put two +1/+1 counters on this land. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCrawlingBarrensCard::BeforeCounters));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
		cpAbility->SetAbilityText(_T("{4}: Put two +1/+1 counters on this land, then it becomes a 0/0 Elemental creature until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCrawlingBarrensCard::BeforeAnimate));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCrawlingBarrensCard::BeforeCounters(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(this);
	return true;
}

bool CCrawlingBarrensCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(this);
	if (GetIsAlsoA())
		return true;

	// Until end of turn (as Reptilian Reflection in Ikoria)
	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(ELEMENTAL_BB_TOKEN_NAME, ELEMENTAL_BB_TOKEN_ID, pAction->GetController());
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(this);
	pRemove.ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CThroneOfMakindiCard::CThroneOfMakindiCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Throne of Makindi"), nID)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {1}, {T}: Put a charge counter on this land.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("{1}, {T}: Put a charge counter on this land. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThroneOfMakindiCard::BeforeCharge));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}, Remove a charge counter from this land: Add two mana of any one color. Spend this mana only to cast kicked spells.
	// (one mana ability for each color)
	// Partial: the mana can be spent on anything (the engine has no mana with restrictions).
	LPCTSTR mana[] = { WHITE_MANA_TEXT WHITE_MANA_TEXT, BLUE_MANA_TEXT BLUE_MANA_TEXT, BLACK_MANA_TEXT BLACK_MANA_TEXT,
		RED_MANA_TEXT RED_MANA_TEXT, GREEN_MANA_TEXT GREEN_MANA_TEXT };
	for (int i = 0; i < _countof(mana); ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(CHARGE_COUNTER), -1);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CThroneOfMakindiCard::BeforeCharge(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(CHARGE_COUNTER, +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
// Pathways
CBranchloftPathwayCard::CBranchloftPathwayCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CNonbasicLandCard>(_T("Boulderloft Pathway"), CardType::NonbasicLand, 0,
		pGame, _T("Branchloft Pathway"), nID)
{
	// {T}: Add {G}. // Boulderloft Pathway: {T}: Add {W}.
	SetupPathway(this, this, GREEN_MANA_TEXT, WHITE_MANA_TEXT);
}

CBoulderloftPathwayCard::CBoulderloftPathwayCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Boulderloft Pathway"), nID)
{
	// The back face of Branchloft Pathway (its abilities are in that card)
	AddTapManaAbility(this, WHITE_MANA_TEXT);
}

CBrightclimbPathwayCard::CBrightclimbPathwayCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CNonbasicLandCard>(_T("Grimclimb Pathway"), CardType::NonbasicLand, 0,
		pGame, _T("Brightclimb Pathway"), nID)
{
	// {T}: Add {W}. // Grimclimb Pathway: {T}: Add {B}.
	SetupPathway(this, this, WHITE_MANA_TEXT, BLACK_MANA_TEXT);
}

CGrimclimbPathwayCard::CGrimclimbPathwayCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Grimclimb Pathway"), nID)
{
	// The back face of Brightclimb Pathway (its abilities are in that card)
	AddTapManaAbility(this, BLACK_MANA_TEXT);
}

CClearwaterPathwayCard::CClearwaterPathwayCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CNonbasicLandCard>(_T("Murkwater Pathway"), CardType::NonbasicLand, 0,
		pGame, _T("Clearwater Pathway"), nID)
{
	// {T}: Add {U}. // Murkwater Pathway: {T}: Add {B}.
	SetupPathway(this, this, BLUE_MANA_TEXT, BLACK_MANA_TEXT);
}

CMurkwaterPathwayCard::CMurkwaterPathwayCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Murkwater Pathway"), nID)
{
	// The back face of Clearwater Pathway (its abilities are in that card)
	AddTapManaAbility(this, BLACK_MANA_TEXT);
}

CCragcrownPathwayCard::CCragcrownPathwayCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CNonbasicLandCard>(_T("Timbercrown Pathway"), CardType::NonbasicLand, 0,
		pGame, _T("Cragcrown Pathway"), nID)
{
	// {T}: Add {R}. // Timbercrown Pathway: {T}: Add {G}.
	SetupPathway(this, this, RED_MANA_TEXT, GREEN_MANA_TEXT);
}

CTimbercrownPathwayCard::CTimbercrownPathwayCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Timbercrown Pathway"), nID)
{
	// The back face of Cragcrown Pathway (its abilities are in that card)
	AddTapManaAbility(this, GREEN_MANA_TEXT);
}

CNeedlevergePathwayCard::CNeedlevergePathwayCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CNonbasicLandCard>(_T("Pillarverge Pathway"), CardType::NonbasicLand, 0,
		pGame, _T("Needleverge Pathway"), nID)
{
	// {T}: Add {R}. // Pillarverge Pathway: {T}: Add {W}.
	SetupPathway(this, this, RED_MANA_TEXT, WHITE_MANA_TEXT);
}

CPillarvergePathwayCard::CPillarvergePathwayCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Pillarverge Pathway"), nID)
{
	// The back face of Needleverge Pathway (its abilities are in that card)
	AddTapManaAbility(this, WHITE_MANA_TEXT);
}

CRiverglidePathwayCard::CRiverglidePathwayCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CNonbasicLandCard>(_T("Lavaglide Pathway"), CardType::NonbasicLand, 0,
		pGame, _T("Riverglide Pathway"), nID)
{
	// {T}: Add {U}. // Lavaglide Pathway: {T}: Add {R}.
	SetupPathway(this, this, BLUE_MANA_TEXT, RED_MANA_TEXT);
}

CLavaglidePathwayCard::CLavaglidePathwayCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Lavaglide Pathway"), nID)
{
	// The back face of Riverglide Pathway (its abilities are in that card)
	AddTapManaAbility(this, RED_MANA_TEXT);
}

//____________________________________________________________________________
//
#define KOR_WARRIOR_A_TOKEN_NAME	_T("Kor Warrior (A)")
#define KOR_WARRIOR_A_TOKEN_ID		55177
#define ELEMENTAL_BC_TOKEN_NAME		_T("Elemental (BC)")
#define ELEMENTAL_BC_TOKEN_ID		64169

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

//____________________________________________________________________________
//
CJaceMirrorMageCard::CJaceMirrorMageCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Jace, Mirror Mage"), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, PlaneswalkerType::Jace, 4)
	, m_KickerCost(_T("2"))
{
	// Kicker {2} (as Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);

	// When Jace enters, if Jace was kicked, create a token that's a copy of Jace, except it's not legendary and its starting
	// loyalty is 1. (the copy is created in the token zone and enters the battlefield; then it loses legendary and three
	// loyalty counters, before the state-based actions)
	AddEnterIfTrigger(this, &CJaceMirrorMageCard::SetKickedContext, &CJaceMirrorMageCard::BeforeCopy);

	// +1: Scry 2.
	AddLoyaltyAbility(this, +1, _T("+1: Scry 2. Activates"), &CJaceMirrorMageCard::BeforeScry);

	// 0: Draw a card and reveal it. Remove a number of loyalty counters equal to that card's mana value from Jace.
	AddLoyaltyAbility(this, 0, _T("0: Draw a card and reveal it. Remove a number of loyalty counters equal to that card's mana value from Jace. Activates"),
		&CJaceMirrorMageCard::BeforeDraw);
}

bool CJaceMirrorMageCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	return GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerCost) == TRUE;
}

bool CJaceMirrorMageCard::BeforeCopy(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();

	CCountedCardContainer tokens;
	CCardCopyModifier(GetGame(), this, NULL, NULL, &tokens, ZoneId::_Tokens).ApplyTo(this);
	if (tokens.GetSize() == 0)
		return true;

	CCard* pCopy = tokens.GetAt(0);
	CMoveCardModifier pMove = CMoveCardModifier(ZoneId::_Tokens, ZoneId::Battlefield, FALSE, MoveType::Others, pController);
	pMove.SetToPlayer(pController);
	pMove.ApplyTo(pCopy);

	if (pCopy->GetZoneId() == ZoneId::Battlefield)
	{
		CCardTypeModifier(CardType::Null, FALSE, CardType::Legendary).ApplyTo(pCopy);
		CCardCounterModifier(LOYALTY_COUNTER, -3).ApplyTo(pCopy);
	}
	return true;
}

bool CJaceMirrorMageCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CJaceMirrorMageCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
	int nManaValue = (int)pCard->GetConvertedManaCost();
	DrawCards(GetGame(), pController, 1);

	CString strPlayer = pController->GetPlayerName();
	CString strCard = pCard->GetCardName(TRUE);
	GetGame()->Log(_T("%s reveals %s"), (LPCTSTR)strPlayer, (LPCTSTR)strCard);

	if (nManaValue > 0 && GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(LOYALTY_COUNTER, -nManaValue).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CNahiriHeirOfTheAncientsCard::CNahiriHeirOfTheAncientsCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Nahiri, Heir of the Ancients"), nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT, PlaneswalkerType::Nahiri, 4)
	, m_EquipmentSelection(pGame, CSelectionSupport::SelectionCallback(this, &CNahiriHeirOfTheAncientsCard::OnEquipmentSelected))
	, m_LookFilter(_T("a Warrior or Equipment card"), _T("Warrior or Equipment cards"),
		new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Warrior), false), new CardTypeComparer(CardType::Equipment, false)))
{
	// +1: Create a 1/1 white Kor Warrior creature token. You may attach an Equipment you control to it.
	AddLoyaltyAbility(this, +1, _T("+1: Create a 1/1 white Kor Warrior creature token. You may attach an Equipment you control to it. Activates"),
		&CNahiriHeirOfTheAncientsCard::BeforeToken);

	// -2: Look at the top six cards of your library. You may reveal a Warrior or Equipment card from among them and put it
	// into your hand. Put the rest on the bottom of your library in a random order.
	// Note: the rest go to the bottom in any order.
	AddLoyaltyAbility(this, -2, _T("-2: Look at the top six cards of your library. You may reveal a Warrior or Equipment card from among them and put it into your hand. Activates"),
		&CNahiriHeirOfTheAncientsCard::BeforeLook);

	// -3: Nahiri deals damage to target creature or planeswalker equal to twice the number of Equipment you control.
	AddTargetLoyaltyAbility(this, -3, NewCreatureOrPlaneswalkerComparer(), FALSE, Characteristic::Negative,
		&CNahiriHeirOfTheAncientsCard::BeforeDamage);
}

bool CNahiriHeirOfTheAncientsCard::BeforeToken(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), KOR_WARRIOR_A_TOKEN_NAME, KOR_WARRIOR_A_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	if (tokens.GetSize() == 0 || tokens.GetAt(0)->GetZoneId() != ZoneId::Battlefield)
		return true;

	// You may attach an Equipment you control to it
	std::vector<SelectionEntry> entries;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!CardTypeComparer(CardType::Equipment, false)(pCard))
			continue;

		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Attach %s to the Kor Warrior"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
		return true;

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't attach an Equipment");
	entries.push_back(none);
	m_EquipmentSelection.AddSelectionRequest(entries, 1, 1, NULL, pController, (DWORD)tokens.GetAt(0));
	return true;
}

void CNahiriHeirOfTheAncientsCard::OnEquipmentSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext)
			AttachEquipment((CCard*)it->dwContext, (CCard*)dwContext1);
		break;
	}
}

bool CNahiriHeirOfTheAncientsCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 6, 0, 1, &m_LookFilter);
	return true;
}

bool CNahiriHeirOfTheAncientsCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nDamage = 2 * CountEquipment(pAction->GetController());
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nDamage > 0)
		DealDamageToCreatureOrPlaneswalker(this, pCard, nDamage);
	return false;
}

//____________________________________________________________________________
//
CNissaOfShadowedBoughsCard::CNissaOfShadowedBoughsCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Nissa of Shadowed Boughs"), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, PlaneswalkerType::Nissa, 4)
	, m_CreatureSelection(pGame, CSelectionSupport::SelectionCallback(this, &CNissaOfShadowedBoughsCard::OnCreatureSelected))
{
	// Landfall - Whenever a land you control enters, put a loyalty counter on Nissa.
	AddLandfallTrigger(this, &CNissaOfShadowedBoughsCard::BeforeLoyalty);

	// +1: Untap target land you control. You may have it become a 3/3 Elemental creature with haste and menace until end of
	// turn. It's still a land. (one ability for each choice; the creature is the token Elemental (BC))
	{
		CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, +1, new CardTypeComparer(CardType::_Land, false), FALSE,
			Characteristic::Positive, &CNissaOfShadowedBoughsCard::BeforeUntap);
		pAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		pAbility->SetAbilityText(_T("+1: Untap target land you control. Activates"));
	}
	{
		CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, +1, new CardTypeComparer(CardType::_Land, false), FALSE,
			Characteristic::Positive, &CNissaOfShadowedBoughsCard::BeforeUntapAnimate);
		pAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		pAbility->SetAbilityText(_T("+1: Untap target land you control. It becomes a 3/3 Elemental creature with haste and menace until end of turn. Activates"));
	}

	// -5: You may put a creature card with mana value less than or equal to the number of lands you control onto the
	// battlefield from your hand or graveyard with two +1/+1 counters on it.
	AddLoyaltyAbility(this, -5, _T("-5: You may put a creature card with mana value less than or equal to the number of lands you control onto the battlefield from your hand or graveyard with two +1/+1 counters on it. Activates"),
		&CNissaOfShadowedBoughsCard::BeforeCreature);
}

bool CNissaOfShadowedBoughsCard::BeforeLoyalty(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(LOYALTY_COUNTER, +1).ApplyTo(this);
	return true;
}

bool CNissaOfShadowedBoughsCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pLand = pAction->GetAssociatedCard();
	if (pLand && pLand->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(pLand);
	return false;
}

bool CNissaOfShadowedBoughsCard::BeforeUntapAnimate(CAbilityAction* pAction)
{
	CCard* pLand = pAction->GetAssociatedCard();
	if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCardOrientationModifier(FALSE).ApplyTo(pLand);
	if (pLand->GetIsAlsoA())
		return false;

	// Until end of turn (as Reptilian Reflection in Ikoria)
	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(ELEMENTAL_BC_TOKEN_NAME, ELEMENTAL_BC_TOKEN_ID, pAction->GetController());
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(pLand);
	pRemove.ApplyTo(pLand);
	return false;
}

bool CNissaOfShadowedBoughsCard::BeforeCreature(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nLands = CCardFilter::GetFilter(_T("lands"))->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());

	std::vector<SelectionEntry> entries;
	ZoneId zones[] = { ZoneId::Hand, ZoneId::Graveyard };
	LPCTSTR zoneNames[] = { _T("hand"), _T("graveyard") };
	for (int z = 0; z < 2; ++z)
	{
		CZone* pZone = pController->GetZoneById(zones[z]);
		for (int i = 0; i < pZone->GetSize(); ++i)
		{
			CCard* pCard = pZone->GetAt(i);
			if (!pCard->GetCardType().IsCreature() || (int)pCard->GetConvertedManaCost() > nLands)
				continue;

			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Put %s onto the battlefield from your %s"), (LPCTSTR)pCard->GetCardName(TRUE), zoneNames[z]);
			entries.push_back(entry);
		}
	}
	if (entries.empty())
		return true;

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't put a creature onto the battlefield");
	entries.push_back(none);
	m_CreatureSelection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CNissaOfShadowedBoughsCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && (pCard->GetZoneId() == ZoneId::Hand || pCard->GetZoneId() == ZoneId::Graveyard))
		{
			CMoveCardModifier(ZoneId::Hand | ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
			if (pCard->GetZoneId() == ZoneId::Battlefield)
				CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pCard);
		}
		break;
	}
}

//____________________________________________________________________________
//
#define CAT_BEAST_A_TOKEN_NAME		_T("Cat Beast (A)")
#define CAT_BEAST_A_TOKEN_ID		55178
#define ELEMENTAL_BD_TOKEN_NAME		_T("Elemental (BD)")
#define ELEMENTAL_BD_TOKEN_ID		64170
#define DRAKE_B_TOKEN_NAME			_T("Drake (B)")
#define DRAKE_B_TOKEN_ID			2960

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

//____________________________________________________________________________
//
CBubbleSnareCard::CBubbleSnareCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Bubble Snare"), nID,
		BLUE_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::Null)
	, m_KickerCost(_T("2") BLUE_MANA_TEXT)
{
	// Kicker {2}{U} (as Zendikar)
	m_pChgPwrTghAttrEnchant->GetCost().AddOptionalManaCost(m_KickerCost);

	// Enchant creature. Enchanted creature doesn't untap during its controller's untap step.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);

	// When this Aura enters, if it was kicked, tap enchanted creature.
	AddEnterIfTrigger(this, &CBubbleSnareCard::SetKickedContext, &CBubbleSnareCard::BeforeTap);
}

bool CBubbleSnareCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	return GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerCost) == TRUE;
}

bool CBubbleSnareCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CConfoundingConundrumCard::CConfoundingConundrumCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Confounding Conundrum"), CardType::GlobalEnchantment, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_nTurn(-1)
{
	// When this enchantment enters, draw a card.
	AddEnterTrigger(this, &CConfoundingConundrumCard::BeforeDraw);

	// Whenever a land an opponent controls enters, if that player had another land enter the battlefield under their
	// control this turn, they return a land they control to its owner's hand. (the player in nValue1)
	// Partial: only the lands that entered while this enchantment is on the battlefield are counted.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToOpponentsOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("lands")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CConfoundingConundrumCard::SetLandContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CConfoundingConundrumCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CConfoundingConundrumCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CConfoundingConundrumCard::SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard)
		return false;

	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_LandsEntered.clear();
	}

	CPlayer* pPlayer = pCard->GetController();
	if (++m_LandsEntered[pPlayer] < 2)
		return false;

	triggerContext.nValue1 = (DWORD)pPlayer;
	return true;
}

bool CConfoundingConundrumCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)(DWORD)GetTriggerValue1(pAction);
	if (pPlayer && CCardFilter::GetFilter(_T("lands"))->CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("lands")), ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CFelidarRetreatCard::CFelidarRetreatCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Felidar Retreat"), CardType::GlobalEnchantment, nID,
		_T("3") WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_ModeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CFelidarRetreatCard::OnModeSelected))
{
	// Landfall - Whenever a land you control enters, choose one -
	// * Create a 2/2 white Cat Beast creature token.
	// * Put a +1/+1 counter on each creature you control. Those creatures gain vigilance until end of turn.
	AddLandfallTrigger(this, &CFelidarRetreatCard::BeforeChoose);
}

bool CFelidarRetreatCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Create a 2/2 white Cat Beast creature token");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Put a +1/+1 counter on each creature you control; they gain vigilance until end of turn");
		entries.push_back(entry);
	}
	m_ModeSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CFelidarRetreatCard::OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (it->dwContext == 0)
			CTokenCreationModifier(GetGame(), CAT_BEAST_A_TOKEN_NAME, CAT_BEAST_A_TOKEN_ID, 1).ApplyTo(pSelectionPlayer);
		else
		{
			CCountedCardContainer creatures;
			GetCreatures(GetGame(), pSelectionPlayer, TRUE, creatures);
			for (int i = 0; i < creatures.GetSize(); ++i)
			{
				CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures.GetAt(i));
				PumpCreature(creatures.GetAt(i), 0, 0, CreatureKeyword::Vigilance);
			}
		}
		break;
	}
}

//____________________________________________________________________________
//
CJourneyToOblivionCard::CJourneyToOblivionCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Journey to Oblivion"), CardType::GlobalEnchantment, nID,
		_T("4") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// This spell costs {1} less to cast for each creature in your party. (as the affinity of Throne of Eldraine, with
	// CCountReduction)
	AddCountReductionSpells(this, m_Reductions, 4, WHITE_MANA_TEXT, 1, &CountYourParty);

	// When this enchantment enters, exile target nonland permanent an opponent controls until this enchantment leaves the
	// battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CJourneyToOblivionCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();

	AddLeaveTrigger(this, &CJourneyToOblivionCard::BeforeReturn);
}

bool CJourneyToOblivionCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CJourneyToOblivionCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CNahirisBindingCard::CNahirisBindingCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Nahiri's Binding"), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::CantAttack | CreatureKeyword::CantBlock)
	, m_CardFilter(_T("enchanted by this"), _T("enchanted by this"), new EnchantedByComparer(this))
{
	// Enchant creature or planeswalker. Enchanted permanent can't attack or block, and its activated abilities can't be
	// activated. (as Demotion in Guilds of Ravnica)
	// Partial: it can enchant only creatures.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	CCantActivateAbilitiesModifier* pModifier = new CCantActivateAbilitiesModifier(GetGame(), &m_CardFilter);
	m_pChgPwrTghAttrEnchant->GetCreatureKeywordMod().LinkCardModifier(pModifier);
}

//____________________________________________________________________________
//
CNissasZendikonCard::CNissasZendikonCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Nissa's Zendikon"), CardType::EnchantLand, nID)
{
	// Enchant land. Enchanted land is a 4/4 Elemental creature with reach and haste. It's still a land.
	// When enchanted land dies, return that card to its owner's hand. (as Crusher Zendikon in Worldwake)
	counted_ptr<CIsAlsoAEnchant> cpSpell(
		::CreateObject<CIsAlsoAEnchant>(this,
			_T("3") GREEN_MANA_TEXT,
			new CardTypeComparer(CardType::_Land, false),
			ELEMENTAL_BD_TOKEN_NAME, ELEMENTAL_BD_TOKEN_ID));

	cpSpell->SetMoveTargetToOnDisenchant(ZoneId::Graveyard, ZoneId::Hand, TRUE);
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CRoilingVortexCard::CRoilingVortexCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Roiling Vortex"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of each player's upkeep, this enchantment deals 1 damage to them.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRoilingVortexCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a player casts a spell, if no mana was spent to cast that spell, this enchantment deals 5 damage to that player.
	// Not implemented: the engine doesn't know the mana spent when the spell is cast.

	// {R}: Your opponents can't gain life this turn. (as Tibalt, Rakish Instigator)
	{
		counted_ptr<CActivatedAbility<CPlayerEffectSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CPlayerEffectSpell>>(this, RED_MANA_TEXT, PlayerEffectType::CantGainLife, TRUE));
		cpAbility->SetAffectOpponentsOnly();
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRoilingVortexCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToPlayer(this, GetGame()->GetActivePlayer(), 1);
	return true;
}

//____________________________________________________________________________
//
CRoostOfDrakesCard::CRoostOfDrakesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Roost of Drakes"), CardType::GlobalEnchantment, nID,
		BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_KickerCost(_T("2") BLUE_MANA_TEXT)
{
	// Kicker {2}{U} (as Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);

	// When this enchantment enters, if it was kicked, create a 2/2 blue Drake creature token with flying.
	AddEnterIfTrigger(this, &CRoostOfDrakesCard::SetKickedContext, &CRoostOfDrakesCard::BeforeDrake);

	// Whenever you cast a kicked spell, create a 2/2 blue Drake creature token with flying. (as Bloodstone Goblin)
	// Note: it doesn't see the kicked spells made as a second spell ("Casts kicked").
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRoostOfDrakesCard::SetKickedSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRoostOfDrakesCard::BeforeDrake));
	AddAbility(cpAbility.GetPointer());
}

bool CRoostOfDrakesCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	return GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerCost) == TRUE;
}

bool CRoostOfDrakesCard::SetKickedSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return pCard && !pCard->GetLastCastingCostConfigEntry().GetOptionalManaCosts().empty();
}

bool CRoostOfDrakesCard::BeforeDrake(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), DRAKE_B_TOKEN_NAME, DRAKE_B_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
CCliffhavenKitesailCard::CCliffhavenKitesailCard(CGame* pGame, UINT nID)
	: CAttachOnEnterEquipmentCard(pGame, _T("Cliffhaven Kitesail"), nID, _T("1"))
{
	// Equipped creature has flying. Equip {2}
	AddEquip(_T("2"), 0, 0, CreatureKeyword::Flying);
}

//____________________________________________________________________________
//
CForsakenMonumentCard::CForsakenMonumentCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Forsaken Monument"), CardType::_LegendaryArtifact, nID,
		_T("5"), AbilityType::Artifact)
{
	// Colorless creatures you control get +2/+2.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new ColorlessComparer),
				Power(+2), Life(+2)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you tap a permanent for {C}, add an additional {C}.
	// Not implemented: the engine can't tell which mana a permanent was tapped for.

	// Whenever you cast a colorless spell, you gain 2 life.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new ColorlessComparer);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CForsakenMonumentCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CForsakenMonumentCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CMaulOfTheSkyclavesCard::CMaulOfTheSkyclavesCard(CGame* pGame, UINT nID)
	: CAttachOnEnterEquipmentCard(pGame, _T("Maul of the Skyclaves"), nID, _T("2") WHITE_MANA_TEXT)
{
	// Equipped creature gets +2/+2 and has flying and first strike. Equip {2}{W}{W}
	AddEquip(_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, 2, 2, CreatureKeyword::Flying | CreatureKeyword::FirstStrike);
}

//____________________________________________________________________________
//
CMindCarverCard::CMindCarverCard(CGame* pGame, UINT nID)
	: CAttachOnEnterEquipmentCard(pGame, _T("Mind Carver"), nID, BLACK_MANA_TEXT)
{
	// Equipped creature gets +1/+0. It gets +3/+1 instead as long as an opponent has eight or more cards in their graveyard.
	// Equip {2}{B} (the +1/+0 of the equip ability, and +2/+1 more with the condition)
	AddEquip(_T("2") BLACK_MANA_TEXT, 1, 0, CreatureKeyword::Null);
	AddConditionalEquipBonus(this, new OpponentEightInGraveyardComparer, 2, 1);
}

//____________________________________________________________________________
//
CRavagersMaceCard::CRavagersMaceCard(CGame* pGame, UINT nID)
	: CAttachOnEnterEquipmentCard(pGame, _T("Ravager's Mace"), nID, _T("1") BLACK_MANA_TEXT RED_MANA_TEXT)
{
	// Equipped creature gets +1/+0 for each creature in your party and has menace. Equip {2}{B}{R}
	// (menace on the equip ability, and +1/+0 for each party size from 1 to 4)
	AddEquip(_T("2") BLACK_MANA_TEXT RED_MANA_TEXT, 0, 0, CreatureKeyword::CantBeBlockedBy1);
	for (int n = 1; n <= 4; ++n)
		AddConditionalEquipBonus(this, new PartyAtLeastComparer(n), 1, 0);
}

//____________________________________________________________________________
//
CRelicAmuletCard::CRelicAmuletCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Relic Amulet"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// Whenever you cast an instant, sorcery, or Wizard spell, put a charge counter on this artifact.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new OrCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false),
				new CreatureTypeComparer(CREATURE_TYPE(Wizard), false)));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRelicAmuletCard::BeforeCharge));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, {T}, Remove all charge counters from this artifact: It deals that much damage to target creature.
	// Note: the counters are removed as it resolves.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new AnyCreatureComparer, FALSE));

		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRelicAmuletCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRelicAmuletCard::BeforeCharge(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(CHARGE_COUNTER, +1).ApplyTo(this);
	return true;
}

bool CRelicAmuletCard::BeforeDamage(CAbilityAction* pAction)
{
	int nCounters = GetCounterContainer()->GetCounter(CHARGE_COUNTER)->GetCount();
	if (nCounters <= 0)
		return false;

	CCardCounterModifier(CHARGE_COUNTER, -nCounters).ApplyTo(this);
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		DealDamageToCreature(this, pCard, nCounters);
	return false;
}

//____________________________________________________________________________
//
CRelicAxeCard::CRelicAxeCard(CGame* pGame, UINT nID)
	: CAttachOnEnterEquipmentCard(pGame, _T("Relic Axe"), nID, _T("2"))
{
	// Equipped creature gets +1/+1. If it's a Warrior, it gets +2/+1 instead. Equip {2}
	// (the +1/+1 of the equip ability, and +1/+0 more for a Warrior)
	AddEquip(_T("2"), 1, 1, CreatureKeyword::Null);
	AddConditionalEquipBonus(this, new CreatureTypeComparer(CREATURE_TYPE(Warrior), false), 1, 0);
}

//____________________________________________________________________________
//
CRelicVialCard::CRelicVialCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Relic Vial"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// {2}, {T}, Sacrifice a creature: Draw a card.
	{
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("2"), 1));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
		AddAbility(cpAbility.GetPointer());
	}

	// As long as you control a Cleric, this artifact has "Whenever a creature you control dies, each opponent loses 1 life and
	// you gain 1 life." (the condition in the context function)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRelicVialCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRelicVialCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRelicVialCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCardFilter clerics(_T("a Cleric"), _T("Clerics"), new CreatureTypeComparer(CREATURE_TYPE(Cleric), false));
	return clerics.CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0;
}

bool CRelicVialCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

//____________________________________________________________________________
//
CScavengedBladeCard::CScavengedBladeCard(CGame* pGame, UINT nID)
	: CAttachOnEnterEquipmentCard(pGame, _T("Scavenged Blade"), nID, _T("1") RED_MANA_TEXT)
{
	// Equipped creature gets +2/+0. Equip {2}{R}
	AddEquip(_T("2") RED_MANA_TEXT, 2, 0, CreatureKeyword::Null);
}

//____________________________________________________________________________
//
CSkyclavePickAxeCard::CSkyclavePickAxeCard(CGame* pGame, UINT nID)
	: CAttachOnEnterEquipmentCard(pGame, _T("Skyclave Pick-Axe"), nID, GREEN_MANA_TEXT)
{
	// Landfall - Whenever a land you control enters, equipped creature gets +2/+2 until end of turn.
	AddLandfallTrigger(this, &CSkyclavePickAxeCard::BeforePump);

	// Equip {2}{G}
	AddEquip(_T("2") GREEN_MANA_TEXT, 0, 0, CreatureKeyword::Null);
}

bool CSkyclavePickAxeCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCreature = GetEquippedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCreature, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CSkyclaveRelicCard::CSkyclaveRelicCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Skyclave Relic"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_KickerCost(_T("3"))
{
	// Kicker {3} (as Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);

	// Indestructible
	GetCardKeyword()->AddIndestructible(FALSE);

	// When this artifact enters, if it was kicked, create two tapped tokens that are copies of this artifact.
	AddEnterIfTrigger(this, &CSkyclaveRelicCard::SetKickedContext, &CSkyclaveRelicCard::BeforeCopies);

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);
}

bool CSkyclaveRelicCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	return GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerCost) == TRUE;
}

bool CSkyclaveRelicCard::BeforeCopies(CAbilityAction* pAction)
{
	// (as Mishra's Self-Replicator: CCardCopyModifier of this card)
	for (int i = 0; i < 2; ++i)
	{
		CCountedCardContainer tokens;
		CCardCopyModifier(GetGame(), this, NULL, NULL, &tokens).ApplyTo(this);
		for (int t = 0; t < tokens.GetSize(); ++t)
			if (tokens.GetAt(t)->GetZoneId() == ZoneId::Battlefield)
				CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(t));
	}
	return true;
}

//____________________________________________________________________________
//
CSpareSuppliesCard::CSpareSuppliesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Spare Supplies"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// This artifact enters tapped.
	SetIntoPlayTapped();

	// When this artifact enters, draw a card.
	AddEnterTrigger(this, &CSpareSuppliesCard::BeforeDraw);

	// {2}, {T}, Sacrifice this artifact: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("2"), 1));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	AddAbility(cpAbility.GetPointer());
}

bool CSpareSuppliesCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CUtilityKnifeCard::CUtilityKnifeCard(CGame* pGame, UINT nID)
	: CAttachOnEnterEquipmentCard(pGame, _T("Utility Knife"), nID, _T("1"))
{
	// Equipped creature gets +1/+1. Equip {3}
	AddEquip(_T("3"), 1, 1, CreatureKeyword::Null);
}

//____________________________________________________________________________
//
#define ANGEL_WARRIOR_A_TOKEN_NAME	_T("Angel Warrior (A)")
#define ANGEL_WARRIOR_A_TOKEN_ID	55179
#define ILLUSION_E_TOKEN_NAME		_T("Illusion (E)")
#define ILLUSION_E_TOKEN_ID			55180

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

//____________________________________________________________________________
//
CMdfcLandBackFaceCard::CMdfcLandBackFaceCard(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana)
	: CNonbasicLandCard(pGame, strCardName, nID)
{
	AddTapManaAbility(this, strMana);
}

//____________________________________________________________________________
//
CAdventureAwaitsCard::CAdventureAwaitsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Adventure Awaits"), CardType::Sorcery, nID)
	, m_CreatureFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// Look at the top five cards of your library. You may reveal a creature card from among them and put it into your hand.
	// Put the rest on the bottom of your library in a random order. If you didn't put a card into your hand this way, draw a
	// card.
	AddSorcery(this, _T("1") GREEN_MANA_TEXT, &CAdventureAwaitsCard::BeforeResolution);
}

bool CAdventureAwaitsCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	LookTopToHandRestBottom(GetGame(), pController, 5, 0, 1, &m_CreatureFilter);
	if (pHand->GetSize() <= nBefore)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CAgadeemsAwakeningCard::CAgadeemsAwakeningCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Agadeem, the Undercrypt"), CardType::NonbasicLand, 0,
		pGame, _T("Agadeem's Awakening"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAgadeemsAwakeningCard::OnCreaturesSelected))
{
	// Return from your graveyard to the battlefield any number of target creature cards that each have a different mana value
	// X or less.
	// Partial: the cards are chosen as it resolves (they aren't targets).
	CGenericSpell* pSpell = AddSorcery(this, BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, &CAgadeemsAwakeningCard::BeforeResolution);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// Agadeem, the Undercrypt: As this land enters, you may pay 3 life. If you don't, it enters tapped. {T}: Add {B}.
	SetupLandBackFace(this, BLACK_MANA_TEXT, TRUE);
}

bool CAgadeemsAwakeningCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = GetX(pAction);

	std::vector<SelectionEntry> entries;
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (!pCard->GetCardType().IsCreature() || (int)pCard->GetConvertedManaCost() > nX)
			continue;

		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s (mana value %d)"), (LPCTSTR)pCard->GetCardName(TRUE), (int)pCard->GetConvertedManaCost());
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), NULL, pController);
	return true;
}

void CAgadeemsAwakeningCard::OnCreaturesSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	// Each with a different mana value (the first chosen of each mana value)
	std::set<int> manaValues;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		CCard* pCard = (CCard*)it->dwContext;
		int nManaValue = (int)pCard->GetConvertedManaCost();
		if (pCard->GetZoneId() != ZoneId::Graveyard || manaValues.count(nManaValue))
			continue;

		manaValues.insert(nManaValue);
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

CAgadeemTheUndercryptCard::CAgadeemTheUndercryptCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Agadeem, the Undercrypt"), nID, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CBalaGedRecoveryCard::CBalaGedRecoveryCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Bala Ged Sanctuary"), CardType::NonbasicLand, 0,
		pGame, _T("Bala Ged Recovery"), CardType::Sorcery, nID)
{
	// Return target card from your graveyard to your hand.
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			_T("2") GREEN_MANA_TEXT,
			new TrueCardComparer,
			ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others));
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddSpell(cpSpell.GetPointer());

	// Bala Ged Sanctuary: This land enters tapped. {T}: Add {G}.
	SetupLandBackFace(this, GREEN_MANA_TEXT, FALSE);
}

CBalaGedSanctuaryCard::CBalaGedSanctuaryCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Bala Ged Sanctuary"), nID, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CBloodBeckoningCard::CBloodBeckoningCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Blood Beckoning"), CardType::Sorcery, nID)
{
	// Kicker {3}. Return target creature card from your graveyard to your hand. If this spell was kicked, instead return two
	// target creature cards from your graveyard to your hand. (the kicked spell is a second spell, as Zendikar)
	{
		counted_ptr<CTargetMoveCardSpell> cpSpell(
			::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
				BLACK_MANA_TEXT,
				new AnyCreatureComparer,
				ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others));
		cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CTargetMoveCardSpell> cpSpell(
			::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
				_T("3") BLACK_MANA_TEXT,
				new AnyCreatureComparer,
				ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others));
		cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting()->SetSubjectCount(2, 2);
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetAbilityText(_T("Casts kicked"));
		cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CBloodchiefsThirstCard::CBloodchiefsThirstCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bloodchief's Thirst"), CardType::Sorcery, nID)
{
	// Kicker {2}{B}. Destroy target creature or planeswalker with mana value 2 or less. If this spell was kicked, instead
	// destroy target creature or planeswalker. (the kicked spell is a second spell, as Zendikar)
	AddMoveSorcery(this, BLACK_MANA_TEXT,
		new AndCardComparer(NewCreatureOrPlaneswalkerComparer(), new ConvertedManaCostComparer<std::less_equal<int>>(2)),
		ZoneId::Graveyard, MoveType::Destroy);

	CTargetMoveCardSpell* pKicked = AddMoveSorcery(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT,
		NewCreatureOrPlaneswalkerComparer(), ZoneId::Graveyard, MoveType::Destroy);
	pKicked->SetAbilityText(_T("Casts kicked"));
	pKicked->SetMainSpell(FALSE);
}

//____________________________________________________________________________
//
CBloodPriceCard::CBloodPriceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Blood Price"), CardType::Sorcery, nID)
{
	// Look at the top four cards of your library. Put two of them into your hand and the rest on the bottom of your library
	// in any order. You lose 2 life.
	AddSorcery(this, _T("3") BLACK_MANA_TEXT, &CBloodPriceCard::BeforeResolution);
}

bool CBloodPriceCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = pController->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > 0)
		LookTopToHandRestBottom(GetGame(), pController, 4, nCount < 2 ? nCount : 2, 2, CCardFilter::GetFilter(_T("cards")));
	LoseLife(this, pController, 2);
	return true;
}

//____________________________________________________________________________
//
CCleansingWildfireCard::CCleansingWildfireCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cleansing Wildfire"), CardType::Sorcery, nID)
{
	// Destroy target land. Its controller may search their library for a basic land card, put it onto the battlefield tapped,
	// then shuffle. Draw a card.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("1") RED_MANA_TEXT,
			new CardTypeComparer(CardType::_Land, false), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCleansingWildfireCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CCleansingWildfireCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pLand = pAction->GetAssociatedCard();
	if (pLand && pLand->GetZoneId() == ZoneId::Battlefield)
	{
		CPlayer* pPlayer = pLand->GetController();
		DestroyPermanent(pLand, pAction->GetController());
		SearchToBattlefield(GetGame(), pPlayer, 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	}
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CCovetedPrizeCard::CCovetedPrizeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Coveted Prize"), CardType::Sorcery, nID)
{
	// This spell costs {1} less to cast for each creature in your party.
	// Search your library for a card, put it into your hand, then shuffle. If you have a full party, you may cast a spell with
	// mana value 4 or less from your hand without paying its mana cost.
	// Partial: the spell can't be cast without paying its mana cost.
	AddPartyReductionSpells(this, m_Reductions, 4, BLACK_MANA_TEXT, &CCovetedPrizeCard::CreateSpell);
}

CSpell* CCovetedPrizeCard::CreateSpell(LPCTSTR strCost)
{
	return AddSorcery(this, strCost, &CCovetedPrizeCard::BeforeResolution);
}

bool CCovetedPrizeCard::BeforeResolution(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CEmeriasCallCard::CEmeriasCallCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Emeria, Shattered Skyclave"), CardType::NonbasicLand, 0,
		pGame, _T("Emeria's Call"), CardType::Sorcery, nID)
{
	// Create two 4/4 white Angel Warrior creature tokens with flying. Non-Angel creatures you control gain indestructible until
	// your next turn.
	AddSorcery(this, _T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, &CEmeriasCallCard::BeforeResolution);

	// Emeria, Shattered Skyclave: As this land enters, you may pay 3 life. If you don't, it enters tapped. {T}: Add {W}.
	SetupLandBackFace(this, WHITE_MANA_TEXT, TRUE);
}

bool CEmeriasCallCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CTokenCreationModifier(GetGame(), ANGEL_WARRIOR_A_TOKEN_NAME, ANGEL_WARRIOR_A_TOKEN_ID, 2).ApplyTo(pController);

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCreature = creatures.GetAt(i);
		if (!CreatureTypeComparer(CREATURE_TYPE(Angel), false)(pCreature))
			ApplyUntilYourNextTurn(pCreature, new CCardKeywordModifier(CardKeyword::Indestructible, FALSE), pController);
	}
	return true;
}

CEmeriaShatteredSkyclaveCard::CEmeriaShatteredSkyclaveCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Emeria, Shattered Skyclave"), nID, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CFeedTheSwarmCard::CFeedTheSwarmCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Feed the Swarm"), CardType::Sorcery, nID)
{
	// Destroy target creature or enchantment an opponent controls. You lose life equal to that permanent's mana value.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("1") BLACK_MANA_TEXT,
			new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Enchantment, false)), FALSE));
	cpSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFeedTheSwarmCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CFeedTheSwarmCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	int nManaValue = (int)pCard->GetConvertedManaCost();
	DestroyPermanent(pCard, pAction->GetController());
	LoseLife(this, pAction->GetController(), nManaValue);
	return false;
}

//____________________________________________________________________________
//
CFieldResearchCard::CFieldResearchCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Field Research"), CardType::Sorcery, nID)
	, m_KickerCost(_T("2") BLUE_MANA_TEXT)
{
	// Kicker {2}{U}. Draw two cards. If this spell was kicked, draw three cards instead.
	CGenericSpell* pSpell = AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CFieldResearchCard::BeforeResolution);
	pSpell->GetCost().AddOptionalManaCost(m_KickerCost);
}

bool CFieldResearchCard::BeforeResolution(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), pAction->GetCostConfigEntry().HasOptionalManaCost(m_KickerCost) ? 3 : 2);
	return true;
}

//____________________________________________________________________________
//
CInscriptionOfInsightCard::CInscriptionOfInsightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Inscription of Insight"), CardType::Sorcery, nID)
{
	// Kicker {2}{U}{U}. Choose one. If this spell was kicked, choose any number instead.
	// Partial: the kicked spell chooses the three modes (not any number of them).
	// * Return up to two target creatures to their owners' hands.
	{
		CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, _T("3") BLUE_MANA_TEXT, new AnyCreatureComparer, ZoneId::Hand, MoveType::Others);
		pSpell->GetTargeting()->SetSubjectCount(0, 2);
		pSpell->SetAbilityText(_T("Return up to two target creatures to their owners' hands. Casts"));
	}
	// * Scry 2, then draw two cards.
	{
		CGenericSpell* pSpell = AddSorcery(this, _T("3") BLUE_MANA_TEXT, &CInscriptionOfInsightCard::BeforeDraw);
		pSpell->SetAbilityText(_T("Scry 2, then draw two cards. Casts"));
	}
	// * Target player creates an X/X blue Illusion creature token, where X is the number of cards in their hand. (a 0/0 token
	//   with X +1/+1 counters)
	{
		CTargetSpell* pSpell = AddPlayerSorcery(this, _T("3") BLUE_MANA_TEXT, &CInscriptionOfInsightCard::BeforeIllusion);
		pSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		pSpell->SetAbilityText(_T("Target player creates an X/X blue Illusion creature token. Casts"));
	}
	// Kicked: the three modes
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
				_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT,
				new AnyCreatureComparer, FALSE,
				FALSE_CARD_COMPARER, TRUE, _T("")));
		cpSpell->GetTargeting1()->SetSubjectCount(0, 2);
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetAbilityText(_T("Casts kicked (all three modes)"));
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInscriptionOfInsightCard::BeforeAll));
		AddSpell(cpSpell.GetPointer());
	}
}

void CInscriptionOfInsightCard::CreateIllusion(CPlayer* pPlayer)
{
	int nX = pPlayer->GetZoneById(ZoneId::Hand)->GetSize();
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), ILLUSION_E_TOKEN_NAME, ILLUSION_E_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pPlayer);
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield && nX > 0)
			CCardCounterModifier(_T("+1/+1"), nX).ApplyTo(tokens.GetAt(i));
}

bool CInscriptionOfInsightCard::BeforeDraw(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

bool CInscriptionOfInsightCard::BeforeIllusion(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		CreateIllusion(pPlayer);
	return false;
}

bool CInscriptionOfInsightCard::BeforeAll(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CCountedCardContainer creatures;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(creatures.GetAt(i));

	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 2);

	CPlayer* pPlayer = (CPlayer*)pDoubleAction->GetTargetGroup2().GetFirstPlayerSubject();
	if (pPlayer)
		CreateIllusion(pPlayer);
	return false;
}

//____________________________________________________________________________
//
CInscriptionOfRuinCard::CInscriptionOfRuinCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Inscription of Ruin"), CardType::Sorcery, nID)
	, m_ReturnFilter(_T("a creature card with mana value 2 or less"), _T("creature cards with mana value 2 or less"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new ConvertedManaCostComparer<std::less_equal<int>>(2)))
{
	// Kicker {2}{B}{B}. Choose one. If this spell was kicked, choose any number instead.
	// Partial: the kicked spell chooses the three modes (not any number of them), and its creature card to return is chosen
	// as it resolves (it isn't a target).
	// * Target opponent discards two cards.
	{
		counted_ptr<CTargetPlayerDiscardCardSpell> cpSpell(
			::CreateObject<CTargetPlayerDiscardCardSpell>(this, AbilityType::Sorcery,
				_T("2") BLACK_MANA_TEXT,
				2, MoveType::Discard, ZoneId::Graveyard, TRUE, TRUE, CCardFilter::GetFilter(_T("cards"))));
		cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
		cpSpell->SetAbilityText(_T("Target opponent discards two cards. Casts"));
		AddSpell(cpSpell.GetPointer());
	}
	// * Return target creature card with mana value 2 or less from your graveyard to the battlefield.
	{
		counted_ptr<CTargetMoveCardSpell> cpSpell(
			::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
				_T("2") BLACK_MANA_TEXT,
				new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(2)),
				ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));
		cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetAbilityText(_T("Return target creature card with mana value 2 or less from your graveyard to the battlefield. Casts"));
		AddSpell(cpSpell.GetPointer());
	}
	// * Destroy target creature with mana value 3 or less.
	{
		CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, _T("2") BLACK_MANA_TEXT,
			new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(3)),
			ZoneId::Graveyard, MoveType::Destroy);
		pSpell->SetAbilityText(_T("Destroy target creature with mana value 3 or less. Casts"));
	}
	// Kicked: the three modes
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
				_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT,
				FALSE_CARD_COMPARER, TRUE,
				new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(3)), FALSE, _T("")));
		cpSpell->GetTargeting1()->SetIncludeOpponentPlayersOnly();
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Casts kicked (all three modes)"));
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInscriptionOfRuinCard::BeforeAll));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CInscriptionOfRuinCard::BeforeAll(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CPlayer* pController = pAction->GetController();
	CPlayer* pOpponent = (CPlayer*)pDoubleAction->GetTargetGroup1().GetFirstPlayerSubject();
	if (pOpponent)
		DiscardCards(GetGame(), pOpponent, 2);

	CCountedCardContainer creatures;
	pDoubleAction->GetTargetGroup2().GetCardSubjects(creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		DestroyPermanent(creatures.GetAt(i), pController);

	if (m_ReturnFilter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_ReturnFilter, ZoneId::Battlefield, MoveType::Others);
	return false;
}

//____________________________________________________________________________
//
CLullmagesDominationCard::CLullmagesDominationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lullmage's Domination"), CardType::Sorcery, nID)
{
	// Gain control of target creature with mana value X.
	// Note: the mana value of the target is checked as it resolves.
	{
		CTargetSpell* pSpell = AddCreatureSorcery(this, BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, Characteristic::Negative,
			&CLullmagesDominationCard::BeforeResolution);
		pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		pSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
	}

	// This spell costs {3} less to cast if it targets a creature whose controller has eight or more cards in their graveyard.
	// (a second spell for those targets: X is the extra mana paid plus 3)
	{
		CTargetSpell* pSpell = AddCreatureSorcery(this, BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, Characteristic::Negative,
			&CLullmagesDominationCard::BeforeCheaper);
		pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		pSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
		pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new ControllerEightInGraveyardComparer);
		pSpell->SetAbilityText(_T("Casts for {3} less (the target's controller has eight or more cards in their graveyard)"));
		pSpell->SetMainSpell(FALSE);
	}
}

void CLullmagesDominationCard::GainControl(CAbilityAction* pAction, int nX)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard && (int)pCard->GetConvertedManaCost() == nX)
		CGainControlModifier(GetGame(), this).ApplyTo(pCard);
}

bool CLullmagesDominationCard::BeforeResolution(CAbilityAction* pAction)
{
	GainControl(pAction, GetX(pAction));
	return false;
}

bool CLullmagesDominationCard::BeforeCheaper(CAbilityAction* pAction)
{
	GainControl(pAction, GetX(pAction) + 3);
	return false;
}

//____________________________________________________________________________
//
CMaddeningCacophonyCard::CMaddeningCacophonyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Maddening Cacophony"), CardType::Sorcery, nID)
	, m_KickerCost(_T("3") BLUE_MANA_TEXT)
{
	// Kicker {3}{U}. Each opponent mills eight cards. If this spell was kicked, instead each opponent mills half their library,
	// rounded up.
	CGenericSpell* pSpell = AddSorcery(this, _T("1") BLUE_MANA_TEXT, &CMaddeningCacophonyCard::BeforeResolution);
	pSpell->GetCost().AddOptionalManaCost(m_KickerCost);
}

bool CMaddeningCacophonyCard::BeforeResolution(CAbilityAction* pAction)
{
	BOOL bKicked = pAction->GetCostConfigEntry().HasOptionalManaCost(m_KickerCost);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pAction->GetController())
			continue;
		int nCount = bKicked ? (pPlayer->GetZoneById(ZoneId::Library)->GetSize() + 1) / 2 : 8;
		Mill(pPlayer, nCount);
	}
	return true;
}

//____________________________________________________________________________
//
CMakindiStampedeCard::CMakindiStampedeCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Makindi Mesas"), CardType::NonbasicLand, 0,
		pGame, _T("Makindi Stampede"), CardType::Sorcery, nID)
{
	// Creatures you control get +2/+2 until end of turn.
	AddSorcery(this, _T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CMakindiStampedeCard::BeforeResolution);

	// Makindi Mesas: This land enters tapped. {T}: Add {W}.
	SetupLandBackFace(this, WHITE_MANA_TEXT, FALSE);
}

bool CMakindiStampedeCard::BeforeResolution(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 2, 2);
	return true;
}

CMakindiMesasCard::CMakindiMesasCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Makindi Mesas"), nID, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CMindDrainCard::CMindDrainCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mind Drain"), CardType::Sorcery, nID)
{
	// Target opponent discards two cards, mills a card, and loses 1 life. You gain 1 life.
	CTargetSpell* pSpell = AddPlayerSorcery(this, _T("2") BLACK_MANA_TEXT, &CMindDrainCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CMindDrainCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
	{
		DiscardCards(GetGame(), pPlayer, 2);
		Mill(pPlayer, 1);
		LoseLife(this, pPlayer, 1);
	}
	GainLife(this, pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CNahirisLithoformingCard::CNahirisLithoformingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Nahiri's Lithoforming"), CardType::Sorcery, nID)
{
	// Sacrifice X lands. For each land sacrificed this way, draw a card. You may play X additional lands this turn. Lands you
	// control enter tapped this turn.
	// Partial: the lands don't enter tapped.
	CGenericSpell* pSpell = AddSorcery(this, RED_MANA_TEXT RED_MANA_TEXT, &CNahirisLithoformingCard::BeforeResolution);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

bool CNahirisLithoformingCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = GetX(pAction);
	const CCardFilter* pLands = CCardFilter::GetFilter(_T("lands"));
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);

	int nBefore = pLands->CountIncluded(pBattlefield->GetCardContainer());
	int nSacrifice = nX < nBefore ? nX : nBefore;
	if (nSacrifice > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, nSacrifice, nSacrifice, pLands, ZoneId::Graveyard, MoveType::Sacrifice);

	int nSacrificed = nBefore - pLands->CountIncluded(pBattlefield->GetCardContainer());
	if (nSacrificed > 0)
		DrawCards(GetGame(), pController, nSacrificed);
	PlayExtraLandsThisTurn(pController, nX);
	return true;
}

//____________________________________________________________________________
//
COnduInversionCard::COnduInversionCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Ondu Skyruins"), CardType::NonbasicLand, 0,
		pGame, _T("Ondu Inversion"), CardType::Sorcery, nID)
{
	// Destroy all nonland permanents.
	AddSorcery(this, _T("6") WHITE_MANA_TEXT WHITE_MANA_TEXT, &COnduInversionCard::BeforeResolution);

	// Ondu Skyruins: This land enters tapped. {T}: Add {W}.
	SetupLandBackFace(this, WHITE_MANA_TEXT, FALSE);
}

bool COnduInversionCard::BeforeResolution(CAbilityAction* pAction)
{
	DestroyAll(GetGame(), NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	return true;
}

COnduSkyruinsCard::COnduSkyruinsCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Ondu Skyruins"), nID, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CPelakkaPredationCard::CPelakkaPredationCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Pelakka Caverns"), CardType::NonbasicLand, 0,
		pGame, _T("Pelakka Predation"), CardType::Sorcery, nID)
	, m_DiscardFilter(_T("a card with mana value 3 or greater"), _T("cards with mana value 3 or greater"),
		new ConvertedManaCostComparer<std::greater_equal<int>>(3))
{
	// Target opponent reveals their hand. You choose a card from it with mana value 3 or greater. That player discards that
	// card. (as Dark Inquiry)
	counted_ptr<CTargetPlayerDiscardCardSpell> cpSpell(
		::CreateObject<CTargetPlayerDiscardCardSpell>(this, AbilityType::Sorcery,
			_T("2") BLACK_MANA_TEXT,
			1, MoveType::Discard, ZoneId::Graveyard, TRUE, FALSE, &m_DiscardFilter));
	cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	AddSpell(cpSpell.GetPointer());

	// Pelakka Caverns: This land enters tapped. {T}: Add {B}.
	SetupLandBackFace(this, BLACK_MANA_TEXT, FALSE);
}

CPelakkaCavernsCard::CPelakkaCavernsCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Pelakka Caverns"), nID, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CReclaimTheWastesCard::CReclaimTheWastesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Reclaim the Wastes"), CardType::Sorcery, nID)
	, m_KickerCost(_T("3"))
{
	// Kicker {3}. Search your library for a basic land card, reveal it, put it into your hand, then shuffle. If this spell was
	// kicked, search your library for two basic land cards instead of one.
	CGenericSpell* pSpell = AddSorcery(this, GREEN_MANA_TEXT, &CReclaimTheWastesCard::BeforeResolution);
	pSpell->GetCost().AddOptionalManaCost(m_KickerCost);
}

bool CReclaimTheWastesCard::BeforeResolution(CAbilityAction* pAction)
{
	int nCount = pAction->GetCostConfigEntry().HasOptionalManaCost(m_KickerCost) ? 2 : 1;
	SearchToHand(GetGame(), pAction->GetController(), nCount, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

//____________________________________________________________________________
//
CRoilEruptionCard::CRoilEruptionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Roil Eruption"), CardType::Sorcery, nID)
	, m_KickerCost(_T("5"))
{
	// Kicker {5}. Roil Eruption deals 3 damage to any target. If this spell was kicked, it deals 5 damage instead.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("1") RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpSpell->GetCost().AddOptionalManaCost(m_KickerCost);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRoilEruptionCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CRoilEruptionCard::BeforeResolution(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, pAction->GetCostConfigEntry().HasOptionalManaCost(m_KickerCost) ? 5 : 3);
	return false;
}

//____________________________________________________________________________
//
CScaleTheHeightsCard::CScaleTheHeightsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Scale the Heights"), CardType::Sorcery, nID)
{
	// Put a +1/+1 counter on up to one target creature. You gain 2 life. You may play an additional land this turn. Draw a
	// card.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("2") GREEN_MANA_TEXT, Characteristic::Positive, &CScaleTheHeightsCard::BeforeResolution);
	pSpell->GetTargeting()->SetSubjectCount(0, 1);
}

bool CScaleTheHeightsCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(cards.GetAt(i));
	GainLife(this, pController, 2);
	PlayExtraLandsThisTurn(pController, 1);
	DrawCards(GetGame(), pController, 1);
	return false;
}

//____________________________________________________________________________
//
CSeaGateRestorationCard::CSeaGateRestorationCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Sea Gate, Reborn"), CardType::NonbasicLand, 0,
		pGame, _T("Sea Gate Restoration"), CardType::Sorcery, nID)
{
	// Draw cards equal to the number of cards in your hand plus one. You have no maximum hand size for the rest of the game.
	AddSorcery(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, &CSeaGateRestorationCard::BeforeResolution);

	// Sea Gate, Reborn: As this land enters, you may pay 3 life. If you don't, it enters tapped. {T}: Add {U}.
	SetupLandBackFace(this, BLUE_MANA_TEXT, TRUE);
}

bool CSeaGateRestorationCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, pController->GetZoneById(ZoneId::Hand)->GetSize() + 1);
	CPlayerEffectModifier(PlayerEffectType::NoMaximumHandSize).ApplyTo(pController);
	return true;
}

CSeaGateRebornCard::CSeaGateRebornCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Sea Gate, Reborn"), nID, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CShadowsVerdictCard::CShadowsVerdictCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shadows' Verdict"), CardType::Sorcery, nID)
{
	// Exile all creatures and planeswalkers with mana value 3 or less from the battlefield and all creature and planeswalker
	// cards with mana value 3 or less from all graveyards.
	AddSorcery(this, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CShadowsVerdictCard::BeforeResolution);
}

bool CShadowsVerdictCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	ZoneId zones[] = { ZoneId::Battlefield, ZoneId::Graveyard };
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		for (int z = 0; z < 2; ++z)
		{
			CZone* pZone = GetGame()->GetPlayer(ip)->GetZoneById(zones[z]);
			for (int i = 0; i < pZone->GetSize(); ++i)
			{
				CCard* pCard = pZone->GetAt(i);
				if ((pCard->GetCardType().IsCreature() || pCard->GetCardType().IsPlaneswalker()) && (int)pCard->GetConvertedManaCost() <= 3)
					cards.AddCard(pCard, CardPlacement::Top);
			}
		}

	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield | ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController());
	for (int i = 0; i < cards.GetSize(); ++i)
		pModifier.ApplyTo(cards.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CShatterskullSmashingCard::CShatterskullSmashingCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Shatterskull, the Hammer Pass"), CardType::NonbasicLand, 0,
		pGame, _T("Shatterskull Smashing"), CardType::Sorcery, nID)
{
	// Shatterskull Smashing deals X damage divided as you choose among up to two target creatures and/or planeswalkers. If X is
	// 6 or more, Shatterskull Smashing deals twice X damage divided as you choose among them instead.
	// Partial: with two targets the damage is divided in halves (the first one gets the odd point).
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			RED_MANA_TEXT RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpSpell->GetTargeting()->SetSubjectCount(0, 2);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShatterskullSmashingCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());

	// Shatterskull, the Hammer Pass: As this land enters, you may pay 3 life. If you don't, it enters tapped. {T}: Add {R}.
	SetupLandBackFace(this, RED_MANA_TEXT, TRUE);
}

bool CShatterskullSmashingCard::BeforeResolution(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	int nTotal = nX >= 6 ? 2 * nX : nX;

	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	if (cards.GetSize() == 1)
		DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(0), nTotal);
	else if (cards.GetSize() >= 2)
	{
		DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(0), (nTotal + 1) / 2);
		DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(1), nTotal / 2);
	}
	return false;
}

CShatterskullTheHammerPassCard::CShatterskullTheHammerPassCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Shatterskull, the Hammer Pass"), nID, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CSkyclavePlunderCard::CSkyclavePlunderCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Skyclave Plunder"), CardType::Sorcery, nID)
{
	// Look at the top X cards of your library, where X is three plus the number of creatures in your party. Put three of those
	// cards into your hand and the rest on the bottom of your library in a random order.
	// Note: the rest go to the bottom in any order.
	AddSorcery(this, _T("4") BLUE_MANA_TEXT, &CSkyclavePlunderCard::BeforeResolution);
}

bool CSkyclavePlunderCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = 3 + CountParty(pController);
	int nLibrary = pController->GetZoneById(ZoneId::Library)->GetSize();
	int nTake = nLibrary < 3 ? nLibrary : 3;
	if (nTake > 0)
		LookTopToHandRestBottom(GetGame(), pController, nX, nTake, 3, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CSongMadTreacheryCard::CSongMadTreacheryCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Song-Mad Ruins"), CardType::NonbasicLand, 0,
		pGame, _T("Song-Mad Treachery"), CardType::Sorcery, nID)
{
	// Gain control of target creature until end of turn. Untap that creature. It gains haste until end of turn. (as Act of
	// Treason)
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			_T("3") RED_MANA_TEXT RED_MANA_TEXT,
			new AnyCreatureComparer,
			ZoneId::Battlefield, ZoneId::Battlefield, FALSE, MoveType::Others));

	cpSpell->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(FALSE));

	CCreatureKeywordModifier* pModifier = new CCreatureKeywordModifier;
	pModifier->GetModifier().SetToAdd(CreatureKeyword::Haste);
	pModifier->GetModifier().SetOneTurnOnly(TRUE);
	cpSpell->GetTargetModifier().CCreatureModifiers::push_back(pModifier);

	cpSpell->SetReturnToPreviousControllerAtNext(NodeId::CleanupStep2);
	AddSpell(cpSpell.GetPointer());

	// Song-Mad Ruins: This land enters tapped. {T}: Add {R}.
	SetupLandBackFace(this, RED_MANA_TEXT, FALSE);
}

CSongMadRuinsCard::CSongMadRuinsCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Song-Mad Ruins"), nID, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CStrengthOfSolidarityCard::CStrengthOfSolidarityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Strength of Solidarity"), CardType::Sorcery, nID)
{
	// Choose target creature you control. Put a +1/+1 counter on it for each creature in your party.
	CTargetSpell* pSpell = AddCreatureSorcery(this, GREEN_MANA_TEXT, Characteristic::Positive, &CStrengthOfSolidarityCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CStrengthOfSolidarityCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	int nParty = CountParty(pAction->GetController());
	if (pCard && nParty > 0)
		CCardCounterModifier(_T("+1/+1"), nParty).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CThunderingRebukeCard::CThunderingRebukeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Thundering Rebuke"), CardType::Sorcery, nID)
{
	// Thundering Rebuke deals 4 damage to target creature or planeswalker.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("1") RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThunderingRebukeCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CThunderingRebukeCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreatureOrPlaneswalker(this, pCard, 4);
	return false;
}

//____________________________________________________________________________
//
CThwartTheGraveCard::CThwartTheGraveCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Thwart the Grave"), CardType::Sorcery, nID)
{
	// This spell costs {1} less to cast for each creature in your party.
	// Return target creature card and up to one target Cleric, Rogue, Warrior, or Wizard creature card from your graveyard to
	// the battlefield.
	AddPartyReductionSpells(this, m_Reductions, 4, BLACK_MANA_TEXT BLACK_MANA_TEXT, &CThwartTheGraveCard::CreateSpell);
}

CSpell* CThwartTheGraveCard::CreateSpell(LPCTSTR strCost)
{
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			strCost,
			new AnyCreatureComparer, FALSE,
			new AndCardComparer(new AnyCreatureComparer, NewPartyTypeComparer()), FALSE, _T("")));
	cpSpell->GetTargeting1()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting2()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThwartTheGraveCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

bool CThwartTheGraveCard::BeforeResolution(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CCountedCardContainer cards;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(cards);
	pDoubleAction->GetTargetGroup2().GetCardSubjects(cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CTurntimberSymbiosisCard::CTurntimberSymbiosisCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Turntimber, Serpentine Wood"), CardType::NonbasicLand, 0,
		pGame, _T("Turntimber Symbiosis"), CardType::Sorcery, nID)
	, m_CreatureFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// Look at the top seven cards of your library. You may put a creature card from among them onto the battlefield. If that
	// card has mana value 3 or less, it enters with three additional +1/+1 counters on it. Put the rest on the bottom of your
	// library in a random order.
	// Note: the rest go to the bottom in any order; the counters are put right after it enters.
	AddSorcery(this, _T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, &CTurntimberSymbiosisCard::BeforeResolution);

	// Turntimber, Serpentine Wood: As this land enters, you may pay 3 life. If you don't, it enters tapped. {T}: Add {G}.
	SetupLandBackFace(this, GREEN_MANA_TEXT, TRUE);
}

bool CTurntimberSymbiosisCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer moved;
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 7,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer, &moved);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, &m_CreatureFilter,
		ZoneId::Battlefield, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);

	for (int i = 0; i < moved.GetSize(); ++i)
	{
		CCard* pCard = moved.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Battlefield && (int)pCard->GetConvertedManaCost() <= 3)
			CCardCounterModifier(_T("+1/+1"), +3).ApplyTo(pCard);
	}
	return true;
}

CTurntimberSerpentineWoodCard::CTurntimberSerpentineWoodCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Turntimber, Serpentine Wood"), nID, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CVastwoodSurgeCard::CVastwoodSurgeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Vastwood Surge"), CardType::Sorcery, nID)
	, m_KickerCost(_T("4"))
{
	// Kicker {4}. Search your library for up to two basic land cards, put them onto the battlefield tapped, then shuffle. If
	// this spell was kicked, put two +1/+1 counters on each creature you control.
	CGenericSpell* pSpell = AddSorcery(this, _T("3") GREEN_MANA_TEXT, &CVastwoodSurgeCard::BeforeResolution);
	pSpell->GetCost().AddOptionalManaCost(m_KickerCost);
}

bool CVastwoodSurgeCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	SearchToBattlefield(GetGame(), pController, 2, CCardFilter::GetFilter(_T("basic lands")), TRUE);

	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_KickerCost))
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pController, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(creatures.GetAt(i));
	}
	return true;
}

//____________________________________________________________________________
//
CZofConsumptionCard::CZofConsumptionCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Zof Bloodbog"), CardType::NonbasicLand, 0,
		pGame, _T("Zof Consumption"), CardType::Sorcery, nID)
{
	// Each opponent loses 4 life and you gain 4 life.
	AddSorcery(this, _T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CZofConsumptionCard::BeforeResolution);

	// Zof Bloodbog: This land enters tapped. {T}: Add {B}.
	SetupLandBackFace(this, BLACK_MANA_TEXT, FALSE);
}

bool CZofConsumptionCard::BeforeResolution(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 4, TRUE);
	return true;
}

CZofBloodbogCard::CZofBloodbogCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Zof Bloodbog"), nID, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAlliedAssaultCard::CAlliedAssaultCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Allied Assault"), CardType::Instant, nID)
{
	// Up to two target creatures each get +X/+X until end of turn, where X is the number of creatures in your party.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("2") WHITE_MANA_TEXT, Characteristic::Positive, &CAlliedAssaultCard::BeforeResolution);
	pSpell->GetTargeting()->SetSubjectCount(0, 2);
}

bool CAlliedAssaultCard::BeforeResolution(CAbilityAction* pAction)
{
	int nX = CountParty(pAction->GetController());
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize() && nX > 0; ++i)
		PumpCreature(cards.GetAt(i), nX, nX);
	return false;
}

//____________________________________________________________________________
//
CAnticognitionCard::CAnticognitionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Anticognition"), CardType::Instant, nID)
{
	// Counter target creature or planeswalker spell unless its controller pays {2}. (as Mana Leak)
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT,
				new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false)));
		cpSpell->SetCanBeDenied();
		cpSpell->GetDenialCost().SetManaCost(_T("2"));
		AddPlayableIf(this, cpSpell.GetPointer(), &CAnticognitionCard::NoOpponentWithEight);
		AddSpell(cpSpell.GetPointer());
	}

	// If an opponent has eight or more cards in their graveyard, instead counter that spell, then scry 2.
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT,
				new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false)));
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAnticognitionCard::BeforeScry));
		AddPlayableIf(this, cpSpell.GetPointer(), &CAnticognitionCard::OpponentWithEight);
		AddSpell(cpSpell.GetPointer());
	}
}

BOOL CAnticognitionCard::NoOpponentWithEight(BOOL bIncludeTricks)
{
	return !OpponentEightInGraveyardComparer()(this);
}

BOOL CAnticognitionCard::OpponentWithEight(BOOL bIncludeTricks)
{
	return OpponentEightInGraveyardComparer()(this);
}

bool CAnticognitionCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBeyeenVeilCard::CBeyeenVeilCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Beyeen Coast"), CardType::NonbasicLand, 0,
		pGame, _T("Beyeen Veil"), CardType::Instant, nID)
{
	// Creatures your opponents control get -2/-0 until end of turn.
	AddInstant(this, _T("1") BLUE_MANA_TEXT, &CBeyeenVeilCard::BeforeResolution);

	// Beyeen Coast: This land enters tapped. {T}: Add {U}.
	SetupLandBackFace(this, BLUE_MANA_TEXT, FALSE);
}

bool CBeyeenVeilCard::BeforeResolution(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			PumpCreatures(GetGame(), GetGame()->GetPlayer(ip), -2, 0);
	return true;
}

CBeyeenCoastCard::CBeyeenCoastCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Beyeen Coast"), nID, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CBrokenWingsCard::CBrokenWingsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Broken Wings"), CardType::Instant, nID)
{
	// Destroy target artifact, enchantment, or creature with flying.
	AddMoveInstant(this, _T("2") GREEN_MANA_TEXT,
		new OrCardComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false),
			new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false))),
		ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CChillingTrapCard::CChillingTrapCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Chilling Trap"), CardType::Instant, nID)
{
	// Target creature gets -4/-0 until end of turn. If you control a Wizard, draw a card.
	AddCreatureInstant(this, BLUE_MANA_TEXT, Characteristic::Negative, &CChillingTrapCard::BeforeResolution);
}

bool CChillingTrapCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		PumpCreature(pCard, -4, 0);

	CCountedCardContainer wizards;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Wizard), wizards);
	if (wizards.GetSize() > 0)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CCinderclasmCard::CCinderclasmCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cinderclasm"), CardType::Instant, nID)
	, m_KickerCost(RED_MANA_TEXT)
{
	// Kicker {R}. Cinderclasm deals 1 damage to each creature. If it was kicked, it deals 2 damage to each creature instead.
	CGenericSpell* pSpell = AddInstant(this, _T("1") RED_MANA_TEXT, &CCinderclasmCard::BeforeResolution);
	pSpell->GetCost().AddOptionalManaCost(m_KickerCost);
}

bool CCinderclasmCard::BeforeResolution(CAbilityAction* pAction)
{
	int nDamage = pAction->GetCostConfigEntry().HasOptionalManaCost(m_KickerCost) ? 2 : 1;
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		DealDamageToCreature(this, creatures.GetAt(i), nDamage);
	return true;
}

//____________________________________________________________________________
//
CConcertedDefenseCard::CConcertedDefenseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Concerted Defense"), CardType::Instant, nID)
{
	// Counter target noncreature spell unless its controller pays {1} plus an additional {1} for each creature in your party.
	// (one version for each party size, as Mana Leak; only the one of the current party size can be cast)
	for (int k = 0; k <= 4; ++k)
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, BLUE_MANA_TEXT,
				new NegateCardComparer(new CardTypeComparer(CardType::Creature, false))));
		CString strDenial;
		strDenial.Format(_T("%d"), k + 1);
		cpSpell->SetCanBeDenied();
		cpSpell->GetDenialCost().SetManaCost((LPCTSTR)strDenial);
		if (k > 0)
			cpSpell->SetMainSpell(FALSE);

		m_Conditions.push_back(CCountReduction(this, &CountYourParty, k, k == 4));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(cpSpell.GetPointer(),
				CPlayableIfTrait::PlayableCallback(&m_Conditions.back(), &CCountReduction::IsPlayable)));
		cpSpell->Add(cpTrait.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CDauntlessUnityCard::CDauntlessUnityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dauntless Unity"), CardType::Instant, nID)
	, m_KickerCost(_T("1") WHITE_MANA_TEXT)
{
	// Kicker {1}{W}. Creatures you control get +1/+1 until end of turn. If this spell was kicked, those creatures get +2/+1
	// until end of turn instead.
	CGenericSpell* pSpell = AddInstant(this, _T("1") WHITE_MANA_TEXT, &CDauntlessUnityCard::BeforeResolution);
	pSpell->GetCost().AddOptionalManaCost(m_KickerCost);
}

bool CDauntlessUnityCard::BeforeResolution(CAbilityAction* pAction)
{
	BOOL bKicked = pAction->GetCostConfigEntry().HasOptionalManaCost(m_KickerCost);
	PumpCreatures(GetGame(), pAction->GetController(), bKicked ? 2 : 1, 1);
	return true;
}

//____________________________________________________________________________
//
CDeadlyAllianceCard::CDeadlyAllianceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deadly Alliance"), CardType::Instant, nID)
{
	// This spell costs {1} less to cast for each creature in your party. Destroy target creature or planeswalker.
	AddPartyReductionSpells(this, m_Reductions, 4, BLACK_MANA_TEXT, &CDeadlyAllianceCard::CreateSpell);
}

CSpell* CDeadlyAllianceCard::CreateSpell(LPCTSTR strCost)
{
	return AddMoveInstant(this, strCost, NewCreatureOrPlaneswalkerComparer(), ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CDeliberateCard::CDeliberateCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deliberate"), CardType::Instant, nID)
{
	// Scry 2, then draw a card.
	AddInstant(this, _T("1") BLUE_MANA_TEXT, &CDeliberateCard::BeforeResolution);
}

bool CDeliberateCard::BeforeResolution(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGlacialGraspCard::CGlacialGraspCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Glacial Grasp"), CardType::Instant, nID)
{
	// Tap target creature. Its controller mills two cards. That creature doesn't untap during its controller's next untap
	// step. Draw a card.
	AddCreatureInstant(this, _T("2") BLUE_MANA_TEXT, Characteristic::Negative, &CGlacialGraspCard::BeforeResolution);
}

bool CGlacialGraspCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
	{
		TapAndSkipUntap(pCard);
		Mill(pCard->GetController(), 2);
	}
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CHagraMaulingCard::CHagraMaulingCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Hagra Broodpit"), CardType::NonbasicLand, 0,
		pGame, _T("Hagra Mauling"), CardType::Instant, nID)
{
	// Destroy target creature.
	AddMoveInstant(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, new AnyCreatureComparer, ZoneId::Graveyard, MoveType::Destroy);

	// This spell costs {1} less to cast if an opponent controls no basic lands. (a second, cheaper spell)
	CTargetMoveCardSpell* pCheaper = AddMoveInstant(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, new AnyCreatureComparer,
		ZoneId::Graveyard, MoveType::Destroy);
	pCheaper->SetMainSpell(FALSE);
	AddPlayableIf(this, pCheaper, &CHagraMaulingCard::OpponentWithoutBasicLands);

	// Hagra Broodpit: This land enters tapped. {T}: Add {B}.
	SetupLandBackFace(this, BLACK_MANA_TEXT, FALSE);
}

BOOL CHagraMaulingCard::OpponentWithoutBasicLands(BOOL bIncludeTricks)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != GetController() &&
			CCardFilter::GetFilter(_T("basic lands"))->CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) == 0)
			return TRUE;
	}
	return FALSE;
}

CHagraBroodpitCard::CHagraBroodpitCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Hagra Broodpit"), nID, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CInordinateRageCard::CInordinateRageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Inordinate Rage"), CardType::Instant, nID)
{
	// Target creature gets +3/+2 until end of turn. Scry 1.
	AddCreatureInstant(this, _T("1") RED_MANA_TEXT, Characteristic::Positive, &CInordinateRageCard::BeforeResolution);
}

bool CInordinateRageCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		PumpCreature(pCard, 3, 2);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CInscriptionOfAbundanceCard::CInscriptionOfAbundanceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Inscription of Abundance"), CardType::Instant, nID)
{
	// Kicker {2}{G}. Choose one. If this spell was kicked, choose any number instead.
	// Partial: the kicked spell chooses the three modes (not any number of them), with the same creature you control for the
	// counters and the fight, and you as the player who gains life.
	// * Put two +1/+1 counters on target creature.
	{
		CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") GREEN_MANA_TEXT, Characteristic::Positive, &CInscriptionOfAbundanceCard::BeforeCounters);
		pSpell->SetAbilityText(_T("Put two +1/+1 counters on target creature. Casts"));
	}
	// * Target player gains X life, where X is the greatest power among creatures they control.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") GREEN_MANA_TEXT, FALSE_CARD_COMPARER, TRUE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetAbilityText(_T("Target player gains X life, where X is the greatest power among creatures they control. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInscriptionOfAbundanceCard::BeforeLife));
		AddSpell(cpSpell.GetPointer());
	}
	// * Target creature you control fights target creature you don't control.
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, _T("1") GREEN_MANA_TEXT,
				new AnyCreatureComparer, FALSE, new AnyCreatureComparer, FALSE, _T("")));
		cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Target creature you control fights target creature you don't control. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInscriptionOfAbundanceCard::BeforeFight));
		AddSpell(cpSpell.GetPointer());
	}
	// Kicked: the three modes
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT,
				new AnyCreatureComparer, FALSE, new AnyCreatureComparer, FALSE, _T("")));
		cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Casts kicked (all three modes)"));
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInscriptionOfAbundanceCard::BeforeAll));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CInscriptionOfAbundanceCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pCard);
	return false;
}

bool CInscriptionOfAbundanceCard::BeforeLife(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
	{
		int nLife = GreatestPower(GetGame(), pPlayer);
		if (nLife > 0)
			GainLife(this, pPlayer, nLife);
	}
	return false;
}

bool CInscriptionOfAbundanceCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pMine;
	CCard* pOther;
	GetDoubleTargets(pAction, pMine, pOther);
	if (pMine && pOther)
		Fight(pMine, pOther);
	return false;
}

bool CInscriptionOfAbundanceCard::BeforeAll(CAbilityAction* pAction)
{
	CCard* pMine;
	CCard* pOther;
	GetDoubleTargets(pAction, pMine, pOther);
	if (pMine)
		CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pMine);

	int nLife = GreatestPower(GetGame(), pAction->GetController());
	if (nLife > 0)
		GainLife(this, pAction->GetController(), nLife);

	if (pMine && pOther)
		Fight(pMine, pOther);
	return false;
}

//____________________________________________________________________________
//
CJwariDisruptionCard::CJwariDisruptionCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Jwari Ruins"), CardType::NonbasicLand, 0,
		pGame, _T("Jwari Disruption"), CardType::Instant, nID)
{
	// Counter target spell unless its controller pays {1}. (as Mana Leak)
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT, new TrueCardComparer));
	cpSpell->SetCanBeDenied();
	cpSpell->GetDenialCost().SetManaCost(_T("1"));
	AddSpell(cpSpell.GetPointer());

	// Jwari Ruins: This land enters tapped. {T}: Add {U}.
	SetupLandBackFace(this, BLUE_MANA_TEXT, FALSE);
}

CJwariRuinsCard::CJwariRuinsCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Jwari Ruins"), nID, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CKabiraTakedownCard::CKabiraTakedownCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Kabira Plateau"), CardType::NonbasicLand, 0,
		pGame, _T("Kabira Takedown"), CardType::Instant, nID)
{
	// Kabira Takedown deals damage equal to the number of creatures you control to target creature or planeswalker.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") WHITE_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKabiraTakedownCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());

	// Kabira Plateau: This land enters tapped. {T}: Add {W}.
	SetupLandBackFace(this, WHITE_MANA_TEXT, FALSE);
}

bool CKabiraTakedownCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nDamage = CountCreatures(GetGame(), pAction->GetController());
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nDamage > 0)
		DealDamageToCreatureOrPlaneswalker(this, pCard, nDamage);
	return false;
}

CKabiraPlateauCard::CKabiraPlateauCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Kabira Plateau"), nID, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CKazuulsFuryCard::CKazuulsFuryCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Kazuul's Cliffs"), CardType::NonbasicLand, 0,
		pGame, _T("Kazuul's Fury"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, sacrifice a creature. Kazuul's Fury deals damage equal to the sacrificed
	// creature's power to any target. (the sacrificed creature from the cost, as Severed Strands)
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKazuulsFuryCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());

	// Kazuul's Cliffs: This land enters tapped. {T}: Add {R}.
	SetupLandBackFace(this, RED_MANA_TEXT, FALSE);
}

bool CKazuulsFuryCard::BeforeResolution(CAbilityAction* pAction)
{
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	if (pSacrificed && pSacrificed->GetSize() > 0)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pSacrificed->GetAt(0));
		int nPower = pCreature ? GET_INTEGER(pCreature->GetLastKnownPower()) : 0;
		if (nPower > 0)
			DealDamageToAnyTarget(this, pAction, nPower);
	}
	return false;
}

CKazuulsCliffsCard::CKazuulsCliffsCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Kazuul's Cliffs"), nID, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CKhalniAmbushCard::CKhalniAmbushCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Khalni Territory"), CardType::NonbasicLand, 0,
		pGame, _T("Khalni Ambush"), CardType::Instant, nID)
{
	// Target creature you control fights target creature you don't control.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, _T("2") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE, new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKhalniAmbushCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());

	// Khalni Territory: This land enters tapped. {T}: Add {G}.
	SetupLandBackFace(this, GREEN_MANA_TEXT, FALSE);
}

bool CKhalniAmbushCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pMine;
	CCard* pOther;
	GetDoubleTargets(pAction, pMine, pOther);
	if (pMine && pOther)
		Fight(pMine, pOther);
	return false;
}

CKhalniTerritoryCard::CKhalniTerritoryCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Khalni Territory"), nID, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CMalakirRebirthCard::CMalakirRebirthCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Malakir Mire"), CardType::NonbasicLand, 0,
		pGame, _T("Malakir Rebirth"), CardType::Instant, nID)
	, m_pTarget(NULL)
	, m_nTurn(-1)
{
	// Choose target creature. You lose 2 life. Until end of turn, that creature gains "When this creature dies, return it to
	// the battlefield tapped under its owner's control." (as Abnormal Endurance in M19)
	AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Positive, &CMalakirRebirthCard::BeforeResolution);

	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMalakirRebirthCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMalakirRebirthCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}

	// Malakir Mire: This land enters tapped. {T}: Add {B}.
	SetupLandBackFace(this, BLACK_MANA_TEXT, FALSE);
}

bool CMalakirRebirthCard::BeforeResolution(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetController(), 2);

	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
	{
		m_pTarget = pCard;
		m_nTurn = GetGame()->GetGameTurnNumber();
	}
	return false;
}

bool CMalakirRebirthCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pTarget && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CMalakirRebirthCard::BeforeReturn(CAbilityAction* pAction)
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

CMalakirMireCard::CMalakirMireCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Malakir Mire"), nID, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CMightOfMurasaCard::CMightOfMurasaCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Might of Murasa"), CardType::Instant, nID)
	, m_KickerCost(_T("2") GREEN_MANA_TEXT)
{
	// Kicker {2}{G}. Target creature gets +3/+3 until end of turn. If this spell was kicked, that creature gets +5/+5 until end
	// of turn instead.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") GREEN_MANA_TEXT, Characteristic::Positive, &CMightOfMurasaCard::BeforeResolution);
	pSpell->GetCost().AddOptionalManaCost(m_KickerCost);
}

bool CMightOfMurasaCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	int nBonus = pAction->GetCostConfigEntry().HasOptionalManaCost(m_KickerCost) ? 5 : 3;
	if (pCard)
		PumpCreature(pCard, nBonus, nBonus);
	return false;
}

//____________________________________________________________________________
//
CMoltenBlastCard::CMoltenBlastCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Molten Blast"), CardType::Instant, nID)
{
	// Choose one -
	// * Molten Blast deals 2 damage to target creature or planeswalker.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Molten Blast deals 2 damage to target creature or planeswalker. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMoltenBlastCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}
	// * Destroy target artifact.
	{
		CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("2") RED_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false),
			ZoneId::Graveyard, MoveType::Destroy);
		pSpell->SetAbilityText(_T("Destroy target artifact. Casts"));
	}
}

bool CMoltenBlastCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreatureOrPlaneswalker(this, pCard, 2);
	return false;
}

//____________________________________________________________________________
//
COblivionsHungerCard::COblivionsHungerCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Oblivion's Hunger"), CardType::Instant, nID)
{
	// Target creature you control gains indestructible until end of turn. Draw a card if that creature has a +1/+1 counter on
	// it.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Positive, &COblivionsHungerCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool COblivionsHungerCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (!pCard)
		return false;

	GainCardKeyword(pCard, CardKeyword::Indestructible);
	if (pCard->GetCounterContainer()->GetCounter(_T("+1/+1"))->GetCount() > 0)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CPracticedTacticsCard::CPracticedTacticsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Practiced Tactics"), CardType::Instant, nID)
{
	// Choose target attacking or blocking creature. Practiced Tactics deals damage to that creature equal to twice the number
	// of creatures in your party.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, WHITE_MANA_TEXT, new AttackingBlockingCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPracticedTacticsCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CPracticedTacticsCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	int nDamage = 2 * CountParty(pAction->GetController());
	if (pCard && nDamage > 0)
		DealDamageToCreature(this, pCard, nDamage);
	return false;
}

//____________________________________________________________________________
//
CResoluteStrikeCard::CResoluteStrikeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Resolute Strike"), CardType::Instant, nID)
	, m_EquipmentSelection(pGame, CSelectionSupport::SelectionCallback(this, &CResoluteStrikeCard::OnEquipmentSelected))
{
	// Target creature gets +2/+2 until end of turn. If it's a Warrior, you may attach an Equipment you control to it.
	AddCreatureInstant(this, WHITE_MANA_TEXT, Characteristic::Positive, &CResoluteStrikeCard::BeforeResolution);
}

bool CResoluteStrikeCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (!pCard)
		return false;

	PumpCreature(pCard, 2, 2);
	if (!CreatureTypeComparer(CREATURE_TYPE(Warrior), false)(pCard))
		return false;

	std::vector<SelectionEntry> entries;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pEquipment = pBattlefield->GetAt(i);
		if (!CardTypeComparer(CardType::Equipment, false)(pEquipment))
			continue;

		SelectionEntry entry;
		entry.dwContext = (DWORD)pEquipment;
		entry.cpAssociatedCard = pEquipment;
		entry.strText.Format(_T("Attach %s"), (LPCTSTR)pEquipment->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
		return false;

	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't attach an Equipment");
	entries.push_back(none);
	m_EquipmentSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), (DWORD)pCard);
	return false;
}

void CResoluteStrikeCard::OnEquipmentSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext)
			AttachEquipment((CCard*)it->dwContext, (CCard*)dwContext1);
		break;
	}
}

//____________________________________________________________________________
//
CRoilingRegrowthCard::CRoilingRegrowthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Roiling Regrowth"), CardType::Instant, nID)
{
	// Sacrifice a land. Search your library for up to two basic land cards, put them onto the battlefield tapped, then shuffle.
	AddInstant(this, _T("2") GREEN_MANA_TEXT, &CRoilingRegrowthCard::BeforeResolution);
}

bool CRoilingRegrowthCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pLands = CCardFilter::GetFilter(_T("lands"));
	if (pLands->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, pLands, ZoneId::Graveyard, MoveType::Sacrifice);
	SearchToBattlefield(GetGame(), pController, 2, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

//____________________________________________________________________________
//
CSejiriShelterCard::CSejiriShelterCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Sejiri Glacier"), CardType::NonbasicLand, 0,
		pGame, _T("Sejiri Shelter"), CardType::Instant, nID)
	, m_ColorSelection(pGame, CSelectionSupport::SelectionCallback(this, &CSejiriShelterCard::OnColorSelected))
{
	// Target creature you control gains protection from the color of your choice until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CSejiriShelterCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();

	// Sejiri Glacier: This land enters tapped. {T}: Add {W}.
	SetupLandBackFace(this, WHITE_MANA_TEXT, FALSE);
}

bool CSejiriShelterCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (!pCard)
		return false;

	LPCTSTR names[] = { _T("white"), _T("blue"), _T("black"), _T("red"), _T("green") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 5; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText.Format(_T("Protection from %s"), names[i]);
		entries.push_back(entry);
	}
	m_ColorSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), (DWORD)pCard);
	return false;
}

void CSejiriShelterCard::OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CardKeyword protections[] = { CardKeyword::ProtectionFromWhite, CardKeyword::ProtectionFromBlue, CardKeyword::ProtectionFromBlack,
		CardKeyword::ProtectionFromRed, CardKeyword::ProtectionFromGreen };

	CCard* pCard = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
			pCard->GetCardKeyword()->AddProtection(protections[(int)it->dwContext], TRUE);
		break;
	}
}

CSejiriGlacierCard::CSejiriGlacierCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Sejiri Glacier"), nID, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CShellShieldCard::CShellShieldCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shell Shield"), CardType::Instant, nID)
	, m_KickerCost(_T("1"))
{
	// Kicker {1}. Target creature you control gets +0/+3 until end of turn. If this spell was kicked, that creature also gains
	// hexproof until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, BLUE_MANA_TEXT, Characteristic::Positive, &CShellShieldCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	pSpell->GetCost().AddOptionalManaCost(m_KickerCost);
}

bool CShellShieldCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (!pCard)
		return false;

	PumpCreature(pCard, 0, 3);
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_KickerCost))
		GainCardKeyword(pCard, CardKeyword::Hexproof);
	return false;
}

//____________________________________________________________________________
//
CSilundiVisionCard::CSilundiVisionCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Silundi Isle"), CardType::NonbasicLand, 0,
		pGame, _T("Silundi Vision"), CardType::Instant, nID)
{
	// Look at the top six cards of your library. You may reveal an instant or sorcery card from among them and put it into your
	// hand. Put the rest on the bottom of your library in a random order.
	// Note: the rest go to the bottom in any order.
	AddInstant(this, _T("2") BLUE_MANA_TEXT, &CSilundiVisionCard::BeforeResolution);

	// Silundi Isle: This land enters tapped. {T}: Add {U}.
	SetupLandBackFace(this, BLUE_MANA_TEXT, FALSE);
}

bool CSilundiVisionCard::BeforeResolution(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 6, 0, 1, CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	return true;
}

CSilundiIsleCard::CSilundiIsleCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Silundi Isle"), nID, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CSizzlingBarrageCard::CSizzlingBarrageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sizzling Barrage"), CardType::Instant, nID)
{
	// Sizzling Barrage deals 4 damage to target creature that blocked this turn.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") RED_MANA_TEXT, new BlockedThisTurnComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSizzlingBarrageCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CSizzlingBarrageCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		DealDamageToCreature(this, pCard, 4);
	return false;
}

//____________________________________________________________________________
//
CSoulShatterCard::CSoulShatterCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Soul Shatter"), CardType::Instant, nID)
{
	// Each opponent sacrifices a creature or planeswalker with the greatest mana value among creatures and planeswalkers they
	// control.
	AddInstant(this, _T("2") BLACK_MANA_TEXT, &CSoulShatterCard::BeforeResolution);
}

bool CSoulShatterCard::BeforeResolution(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pAction->GetController())
			continue;

		int nGreatest = -1;
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if ((pCard->GetCardType().IsCreature() || pCard->GetCardType().IsPlaneswalker()) && (int)pCard->GetConvertedManaCost() > nGreatest)
				nGreatest = (int)pCard->GetConvertedManaCost();
		}
		if (nGreatest < 0)
			continue;

		CCardFilter filter(_T("a creature or planeswalker with the greatest mana value"), _T("creatures or planeswalkers with the greatest mana value"),
			new AndCardComparer(NewCreatureOrPlaneswalkerComparer(), new ConvertedManaCostComparer<std::equal_to<int>>(nGreatest)));
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &filter, ZoneId::Graveyard, MoveType::Sacrifice);
	}
	return true;
}

//____________________________________________________________________________
//
CSpikefieldHazardCard::CSpikefieldHazardCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Spikefield Cave"), CardType::NonbasicLand, 0,
		pGame, _T("Spikefield Hazard"), CardType::Instant, nID)
{
	// Spikefield Hazard deals 1 damage to any target. If a permanent dealt damage this way would die this turn, exile it
	// instead. (as Lava Coil)
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpikefieldHazardCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());

	// Spikefield Cave: This land enters tapped. {T}: Add {R}.
	SetupLandBackFace(this, RED_MANA_TEXT, FALSE);
}

bool CSpikefieldHazardCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CReplacementKeywordModifier pModifier;
		pModifier.GetModifier().SetOneTurnOnly(TRUE);
		pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
		pModifier.ApplyTo(pCard);
	}
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

CSpikefieldCaveCard::CSpikefieldCaveCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Spikefield Cave"), nID, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CSpoilsOfAdventureCard::CSpoilsOfAdventureCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Spoils of Adventure"), CardType::Instant, nID)
{
	// This spell costs {1} less to cast for each creature in your party. You gain 3 life and draw three cards.
	AddPartyReductionSpells(this, m_Reductions, 4, WHITE_MANA_TEXT BLUE_MANA_TEXT, &CSpoilsOfAdventureCard::CreateSpell);
}

CSpell* CSpoilsOfAdventureCard::CreateSpell(LPCTSTR strCost)
{
	return AddInstant(this, strCost, &CSpoilsOfAdventureCard::BeforeResolution);
}

bool CSpoilsOfAdventureCard::BeforeResolution(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CSynchronizedSpellcraftCard::CSynchronizedSpellcraftCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Synchronized Spellcraft"), CardType::Instant, nID)
{
	// Synchronized Spellcraft deals 4 damage to target creature and X damage to that creature's controller, where X is the
	// number of creatures in your party.
	AddCreatureInstant(this, _T("4") RED_MANA_TEXT, Characteristic::Negative, &CSynchronizedSpellcraftCard::BeforeResolution);
}

bool CSynchronizedSpellcraftCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (!pCard)
		return false;

	CPlayer* pPlayer = pCard->GetController();
	DealDamageToCreature(this, pCard, 4);
	DealDamageToPlayer(this, pPlayer, CountParty(pAction->GetController()));
	return false;
}

//____________________________________________________________________________
//
CValakutAwakeningCard::CValakutAwakeningCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Valakut Stoneforge"), CardType::NonbasicLand, 0,
		pGame, _T("Valakut Awakening"), CardType::Instant, nID)
{
	// Put any number of cards from your hand on the bottom of your library, then draw that many cards plus one.
	AddInstant(this, _T("2") RED_MANA_TEXT, &CValakutAwakeningCard::BeforeResolution);

	// Valakut Stoneforge: This land enters tapped. {T}: Add {R}.
	SetupLandBackFace(this, RED_MANA_TEXT, FALSE);
}

bool CValakutAwakeningCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	if (nBefore > 0)
	{
		CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Hand, SpecialNumber::All,
			CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
		pModifier.AddSelection(MinimumValue(0), MaximumValue(nBefore),
			CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("cards")),
			ZoneId::Library, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, MoveType::Others,
			CZoneModifier::RoleType::PrimaryPlayer);
		pModifier.ApplyTo(pController);
	}

	int nPut = nBefore - pHand->GetSize();
	DrawCards(GetGame(), pController, (nPut > 0 ? nPut : 0) + 1);
	return true;
}

CValakutStoneforgeCard::CValakutStoneforgeCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Valakut Stoneforge"), nID, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CVastwoodFortificationCard::CVastwoodFortificationCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCard>(_T("Vastwood Thicket"), CardType::NonbasicLand, 0,
		pGame, _T("Vastwood Fortification"), CardType::Instant, nID)
{
	// Put a +1/+1 counter on target creature.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
	AddSpell(cpSpell.GetPointer());

	// Vastwood Thicket: This land enters tapped. {T}: Add {G}.
	SetupLandBackFace(this, GREEN_MANA_TEXT, FALSE);
}

CVastwoodThicketCard::CVastwoodThicketCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Vastwood Thicket"), nID, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
#define CAT_I_TOKEN_NAME	_T("Cat (I)")
#define CAT_I_TOKEN_ID		55181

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

//____________________________________________________________________________
//
CAngelheartProtectorCard::CAngelheartProtectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Angelheart Protector"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, target creature you control gains indestructible until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CAngelheartProtectorCard::BeforeIndestructible, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CAngelheartProtectorCard::BeforeIndestructible(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		GainCardKeyword(pCard, CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CAngelOfDestinyCard::CAngelOfDestinyCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Angel of Destiny"), CardType::Creature, CREATURE_TYPE2(Angel, Cleric), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(6))
	, m_nAttackTurn(-1)
{
	// Flying, double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Whenever a creature you control deals combat damage to a player, you and that player each gain that much life.
	// (the damage in nValue1, the player in nValue2)
	{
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
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAngelOfDestinyCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAngelOfDestinyCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// (remembers the players this creature attacked this turn; it never triggers)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::AttackEventCallback,
							   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAngelOfDestinyCard::SetAttackContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, if you have at least 15 life more than your starting life total, each player this
	// creature attacked this turn loses the game.
	AddStepTrigger(this, NodeId::EndStep, false, &CAngelOfDestinyCard::SetEndStepContext, &CAngelOfDestinyCard::BeforeLose);
}

bool CAngelOfDestinyCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (!pToPlayer || damage.m_nLifeDelta >= Life(0))
		return false;
	triggerContext.nValue1 = (DWORD)(-(int)damage.m_nLifeDelta);
	triggerContext.nValue2 = (DWORD)pToPlayer;
	return true;
}

bool CAngelOfDestinyCard::BeforeGainLife(CAbilityAction* pAction)
{
	int nLife = GetTriggerValue1(pAction);
	CPlayer* pPlayer = (CPlayer*)(DWORD)GetTriggerValue2(pAction);
	if (nLife <= 0)
		return true;

	GainLife(this, pAction->GetController(), nLife);
	if (pPlayer)
		GainLife(this, pPlayer, nLife);
	return true;
}

bool CAngelOfDestinyCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	if (GetGame()->GetGameTurnNumber() != m_nAttackTurn)
	{
		m_nAttackTurn = GetGame()->GetGameTurnNumber();
		m_AttackedPlayers.clear();
	}
	if (attacked.pPlayer)
		m_AttackedPlayers.insert(attacked.pPlayer);
	return false;
}

bool CAngelOfDestinyCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (m_nAttackTurn != GetGame()->GetGameTurnNumber() || m_AttackedPlayers.empty())
		return false;
	return GetController()->GetLife() >= GetController()->GetStartingLife() + Life(15);
}

bool CAngelOfDestinyCard::BeforeLose(CAbilityAction* pAction)
{
	if (m_nAttackTurn != GetGame()->GetGameTurnNumber())
		return true;
	for (std::set<CPlayer*>::const_iterator it = m_AttackedPlayers.begin(); it != m_AttackedPlayers.end(); ++it)
		(*it)->SetLostByOtherReasons();
	return true;
}

//____________________________________________________________________________
//
CArchonOfEmeriaCard::CArchonOfEmeriaCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Archon of Emeria"), CardType::Creature, CREATURE_TYPE(Archon), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_NonbasicFilter(_T("a nonbasic land"), _T("nonbasic lands"), new CardTypeComparer(CardType::NonbasicLand, false))
{
	// Each player can't cast more than one spell each turn. (as Rule of Law)
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::SpellCastLimit, 1));
		AddAbility(cpAbility.GetPointer());
	}

	// Nonbasic lands your opponents control enter tapped. (as Kismet)
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::InPlayTapped, (int)&m_NonbasicFilter));
		cpAbility->SetAffectOpponentsOnly();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CArchpriestOfIonaCard::CArchpriestOfIonaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Archpriest of Iona"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		WHITE_MANA_TEXT, Power(0), Life(2))
	, m_nBonus(0)
{
	// Archpriest of Iona's power is equal to the number of creatures in your party.
	// (a permanent power modifier updated without the stack each time a creature enters or leaves the battlefield, as
	// Carrion Grub in M21; the context functions never trigger)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CArchpriestOfIonaCard::SetMovedContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::_AllZones));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CArchpriestOfIonaCard::SetMovedContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of combat on your turn, if you have a full party, target creature gets +1/+1 and gains flying until end
	// of turn.
	AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CArchpriestOfIonaCard::SetCombatContext,
		&CArchpriestOfIonaCard::BeforePump, Characteristic::Positive);
}

bool CArchpriestOfIonaCard::SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	// It entered with its printed power: the bonus starts again
	if (pCard == this)
		const_cast<CArchpriestOfIonaCard*>(this)->m_nBonus = 0;
	const_cast<CArchpriestOfIonaCard*>(this)->UpdatePower();
	return false;
}

void CArchpriestOfIonaCard::UpdatePower()
{
	if (GetZoneId() != ZoneId::Battlefield)
	{
		m_nBonus = 0;
		return;
	}

	int nParty = CountParty(GetController());
	if (nParty != m_nBonus)
	{
		CPowerModifier(Power(nParty - m_nBonus), FALSE).ApplyTo(this);
		m_nBonus = nParty;
	}
}

bool CArchpriestOfIonaCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return HasFullParty(GetController()) == TRUE;
}

bool CArchpriestOfIonaCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		PumpCreature(pCard, 1, 1, CreatureKeyword::Flying);
	return false;
}

//____________________________________________________________________________
//
CAttendedHealerCard::CAttendedHealerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Attended Healer"), CardType::Creature, CREATURE_TYPE2(Kor, Cleric), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_nTurn(-1)
{
	// Whenever you gain life for the first time each turn, create a 1/1 white Cat creature token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAttendedHealerCard::SetLifeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAttendedHealerCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{W}: Another target Cleric gains lifelink until end of turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") WHITE_MANA_TEXT,
				new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Cleric), false), new NegateCardComparer(new SpecificCardComparer(this))), FALSE));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAttendedHealerCard::BeforeLifelink));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAttendedHealerCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	if (nToLife <= nFromLife || GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CAttendedHealerCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), CAT_I_TOKEN_NAME, CAT_I_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CAttendedHealerCard::BeforeLifelink(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		GainCardKeyword(pCard, CardKeyword::Lifelink);
	return false;
}

//____________________________________________________________________________
//
CCanyonJerboaCard::CCanyonJerboaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Canyon Jerboa"), CardType::Creature, CREATURE_TYPE(Mouse), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(2))
{
	// Landfall - Whenever a land you control enters, creatures you control get +1/+1 until end of turn.
	AddLandfallTrigger(this, &CCanyonJerboaCard::BeforePump);
}

bool CCanyonJerboaCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1);
	return true;
}

//____________________________________________________________________________
//
CCliffhavenSellSwordCard::CCliffhavenSellSwordCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cliffhaven Sell-Sword"), CardType::Creature, CREATURE_TYPE2(Kor, Warrior), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
{
}

//____________________________________________________________________________
//
CEmeriaCaptainCard::CEmeriaCaptainCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Emeria Captain"), CardType::Creature, CREATURE_TYPE2(Angel, Warrior), nID,
		_T("3") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, put a +1/+1 counter on it for each creature in your party.
	AddEnterTrigger(this, &CEmeriaCaptainCard::BeforeCounters);
}

bool CEmeriaCaptainCard::BeforeCounters(CAbilityAction* pAction)
{
	int nParty = CountParty(pAction->GetController());
	if (nParty > 0 && GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), nParty).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CExpeditionHealerCard::CExpeditionHealerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Expedition Healer"), CardType::Creature, CREATURE_TYPE2(Kor, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// This creature has lifelink as long as you control another Cleric.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+0), Life(+0)));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(
		new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Cleric), false), new NegateCardComparer(new SpecificCardComparer(this))));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(1);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CFarsightAdeptCard::CFarsightAdeptCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Farsight Adept"), CardType::Creature, CREATURE_TYPE2(Kor, Wizard), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, you and target opponent each draw a card.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CFarsightAdeptCard::BeforeDraw, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
	pTargeting->SetIncludeOpponentPlayersOnly();
}

bool CFarsightAdeptCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		DrawCards(GetGame(), pOpponent, 1);
	return false;
}

//____________________________________________________________________________
//
CFearlessFledglingCard::CFearlessFledglingCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fearless Fledgling"), CardType::Creature, CREATURE_TYPE(Griffin), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Landfall - Whenever a land you control enters, put a +1/+1 counter on this creature. It gains flying until end of turn.
	AddLandfallTrigger(this, &CFearlessFledglingCard::BeforeCounter);
}

bool CFearlessFledglingCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	PumpCreature(this, 0, 0, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CKabiraOutriderCard::CKabiraOutriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kabira Outrider"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, target creature gets +1/+1 until end of turn for each creature in your party.
	AddEnterTargetTrigger(this, &CKabiraOutriderCard::BeforePump, false, Characteristic::Positive);
}

bool CKabiraOutriderCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	int nParty = CountParty(pAction->GetController());
	if (pCard && nParty > 0)
		PumpCreature(pCard, nParty, nParty);
	return false;
}

//____________________________________________________________________________
//
CKitesailClericCard::CKitesailClericCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Kitesail Cleric"), CardType::Creature, CREATURE_TYPE2(Kor, Cleric), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
	, m_KickerCost(_T("2") WHITE_MANA_TEXT)
{
	// Kicker {2}{W} (as Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);

	// When this creature enters, if it was kicked, tap up to two target creatures. (as Niblis of the Mist, the condition in
	// the context function as Gatekeeper of Malakir)
	typedef
		TTriggeredTargetAbility< CTriggeredModifyCardAbility, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetCardModifiers().Add(new CCardOrientationModifier(TRUE));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetSubjectCount(0, 2);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKitesailClericCard::SetKickedContext));
	AddAbility(cpAbility.GetPointer());
}

bool CKitesailClericCard::SetKickedContext(CTriggeredModifyCardAbility::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	return GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerCost) == TRUE;
}

//____________________________________________________________________________
//
CKorBlademasterCard::CKorBlademasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kor Blademaster"), CardType::Creature, CREATURE_TYPE2(Kor, Warrior), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Equipped Warriors you control have double strike.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Warrior), false), new EquippedCreatureComparer),
			Power(+0), Life(+0), CreatureKeyword::DoubleStrike));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CKorCelebrantCard::CKorCelebrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kor Celebrant"), CardType::Creature, CREATURE_TYPE2(Kor, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(4))
{
	// Whenever this creature or another creature you control enters, you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKorCelebrantCard::BeforeGainLife));
	AddAbility(cpAbility.GetPointer());
}

bool CKorCelebrantCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLegionAngelCard::CLegionAngelCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Legion Angel"), CardType::Creature, CREATURE_TYPE2(Angel, Warrior), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(3))
{
	// When this creature enters, you may reveal a card you own named Legion Angel from outside the game and put it into your
	// hand.
	// Not implemented: the engine has no cards outside the game.
}

//____________________________________________________________________________
//
CLuminarchAspirantCard::CLuminarchAspirantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Luminarch Aspirant"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// At the beginning of combat on your turn, put a +1/+1 counter on target creature you control.
	CTargeting* pTargeting = AddStepTargetTrigger<CLuminarchAspirantCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CLuminarchAspirantCard::BeforeCounter, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CLuminarchAspirantCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CMakindiOxCard::CMakindiOxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Makindi Ox"), CardType::Creature, CREATURE_TYPE(Ox), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Landfall - Whenever a land you control enters, tap target creature an opponent controls.
	CTargeting* pTargeting = AddLandfallTargetTrigger(this, &CMakindiOxCard::BeforeTap, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CMakindiOxCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CMesaLynxCard::CMesaLynxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mesa Lynx"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_DuringYourTurn(this)
{
	// During turns other than yours, this creature gets +0/+2.
	// (printed 2/3 here, with -0/-2 during your turn: CDuringYourTurnSupport only works for your turn)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+0), Life(-2)));
	AddAbility(cpAbility.GetPointer());
	m_DuringYourTurn.Add(cpAbility.GetPointer());
	m_DuringYourTurn.AddTurnTriggers();
}

//____________________________________________________________________________
//
CPairedTacticianCard::CPairedTacticianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Paired Tactician"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// Whenever this creature and at least one other Warrior attack, put a +1/+1 counter on this creature.
	// Note: the other attacking Warrior is checked as it resolves.
	AddSelfAttackTrigger(this, &CPairedTacticianCard::BeforeCounter);
}

bool CPairedTacticianCard::BeforeCounter(CAbilityAction* pAction)
{
	CCountedCardContainer warriors;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Warrior), warriors);
	for (int i = 0; i < warriors.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(warriors.GetAt(i));
		if (pCreature && pCreature != this && pCreature->IsAttacking())
		{
			if (GetZoneId() == ZoneId::Battlefield)
				CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
			break;
		}
	}
	return true;
}

//____________________________________________________________________________
//
CProwlingFelidarCard::CProwlingFelidarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Prowling Felidar"), CardType::Creature, CREATURE_TYPE2(Cat, Beast), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Landfall - Whenever a land you control enters, put a +1/+1 counter on this creature.
	AddLandfallTrigger(this, &CProwlingFelidarCard::BeforeCounter);
}

bool CProwlingFelidarCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CSeaGateBanneretCard::CSeaGateBanneretCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sea Gate Banneret"), CardType::Creature, CREATURE_TYPE2(Kor, Warrior), nID,
		WHITE_MANA_TEXT, Power(1), Life(2))
{
	// {4}{W}: Creatures you control get +1/+1 until end of turn.
	AddPumpAbility(this, _T("4") WHITE_MANA_TEXT, _T("{4}{W}: Creatures you control get +1/+1 until end of turn. Activates"),
		&CSeaGateBanneretCard::BeforePump);
}

bool CSeaGateBanneretCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1);
	return true;
}

//____________________________________________________________________________
//
CShepherdOfHeroesCard::CShepherdOfHeroesCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Shepherd of Heroes"), CardType::Creature, CREATURE_TYPE2(Angel, Cleric), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, you gain 2 life for each creature in your party.
	AddEnterTrigger(this, &CShepherdOfHeroesCard::BeforeGainLife);
}

bool CShepherdOfHeroesCard::BeforeGainLife(CAbilityAction* pAction)
{
	int nParty = CountParty(pAction->GetController());
	if (nParty > 0)
		GainLife(this, pAction->GetController(), 2 * nParty);
	return true;
}

//____________________________________________________________________________
//
CSkyclaveApparitionCard::CSkyclaveApparitionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skyclave Apparition"), CardType::Creature, CREATURE_TYPE2(Kor, Spirit), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
	, m_pExiled(NULL)
{
	// When this creature enters, exile up to one target nonland, nontoken permanent you don't control with mana value 4 or less.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSkyclaveApparitionCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(
		new AndCardComparer(
			new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
				new NegateCardComparer(new CardTypeComparer(CardType::Token, false))),
			new ConvertedManaCostComparer<std::less_equal<int>>(4)));
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);

	// When this creature leaves the battlefield, the exiled card's owner creates an X/X blue Illusion creature token, where X
	// is the mana value of the exiled card. (a 0/0 Illusion with X +1/+1 counters)
	AddLeaveTrigger(this, &CSkyclaveApparitionCard::BeforeIllusion);
}

bool CSkyclaveApparitionCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Exile)
		m_pExiled = pCard;
	return false;
}

bool CSkyclaveApparitionCard::BeforeIllusion(CAbilityAction* pAction)
{
	CCard* pExiled = m_pExiled;
	m_pExiled = NULL;
	if (!pExiled)
		return true;

	int nX = (int)pExiled->GetConvertedManaCost();
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), ILLUSION_E_TOKEN_NAME, ILLUSION_E_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pExiled->GetOwner());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield && nX > 0)
			CCardCounterModifier(_T("+1/+1"), nX).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CSkyclaveClericCard::CSkyclaveClericCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Skyclave Basilica"), CardType::NonbasicLand, 0,
		pGame, _T("Skyclave Cleric"), CardType::Creature, CREATURE_TYPE2(Kor, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(3))
{
	// When this creature enters, you gain 2 life. (not when the back face is played as a land)
	AddEnterIfTrigger(this, &CSkyclaveClericCard::SetEnterContext, &CSkyclaveClericCard::BeforeGainLife);

	// Skyclave Basilica: This land enters tapped. {T}: Add {W}.
	SetupLandBackFace(this, WHITE_MANA_TEXT, FALSE);
}

bool CSkyclaveClericCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !IsBackFaceUp();
}

bool CSkyclaveClericCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

CSkyclaveBasilicaCard::CSkyclaveBasilicaCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Skyclave Basilica"), nID, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CSquadCommanderCard::CSquadCommanderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Squad Commander"), CardType::Creature, CREATURE_TYPE2(Kor, Warrior), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, create a 1/1 white Kor Warrior creature token for each creature in your party.
	AddEnterTrigger(this, &CSquadCommanderCard::BeforeTokens);

	// At the beginning of combat on your turn, if you have a full party, creatures you control get +1/+0 and gain
	// indestructible until end of turn.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CSquadCommanderCard::SetCombatContext, &CSquadCommanderCard::BeforePump);
}

bool CSquadCommanderCard::BeforeTokens(CAbilityAction* pAction)
{
	int nParty = CountParty(pAction->GetController());
	if (nParty > 0)
		CTokenCreationModifier(GetGame(), KOR_WARRIOR_A_TOKEN_NAME, KOR_WARRIOR_A_TOKEN_ID, nParty).ApplyTo(pAction->GetController());
	return true;
}

bool CSquadCommanderCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return HasFullParty(GetController()) == TRUE;
}

bool CSquadCommanderCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		PumpCreature(creatures.GetAt(i), 1, 0);
		GainCardKeyword(creatures.GetAt(i), CardKeyword::Indestructible);
	}
	return true;
}

//____________________________________________________________________________
//
CTazeemRaptorCard::CTazeemRaptorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Tazeem Raptor"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, you may return a land you control to its owner's hand.
	AddEnterTrigger(this, &CTazeemRaptorCard::BeforeReturn, true);
}

bool CTazeemRaptorCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pLands = CCardFilter::GetFilter(_T("lands"));
	if (pLands->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, pLands, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CTazriBeaconOfUnityCard::CTazriBeaconOfUnityCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tazri, Beacon of Unity"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warrior), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(6))
	, m_LookFilter(_T("a Cleric, Rogue, Warrior, Wizard or Ally card"), _T("Cleric, Rogue, Warrior, Wizard and/or Ally cards"),
		new OrCardComparer(NewPartyTypeComparer(), new CreatureTypeComparer(CREATURE_TYPE(Ally), false)))
{
	// This spell costs {1} less to cast for each creature in your party. (as the affinity of Throne of Eldraine)
	AddCountReductionSpells(this, m_Reductions, 4, WHITE_MANA_TEXT, 1, &CountYourParty);

	// {2/U}{2/B}{2/R}{2/G}: Look at the top six cards of your library. You may reveal up to two Cleric, Rogue, Warrior, Wizard,
	// and/or Ally cards from among them and put them into your hand. Put the rest on the bottom of your library in a random
	// order. (one ability for each combination of the monocolored hybrid mana; the rest go to the bottom in any order)
	LPCTSTR colors[] = { BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int nMask = 0; nMask < 16; ++nMask)
	{
		int nGeneric = 0;
		CString strColored;
		for (int c = 0; c < 4; ++c)
		{
			if (nMask & (1 << c))
				strColored += colors[c];
			else
				nGeneric += 2;
		}
		CString strCost = MakeCost(nGeneric, strColored);

		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, (LPCTSTR)strCost));
		cpAbility->SetAbilityText(_T("Look at the top six cards of your library; put up to two Cleric, Rogue, Warrior, Wizard, and/or Ally cards into your hand. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTazriBeaconOfUnityCard::BeforeLook));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTazriBeaconOfUnityCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 6, 0, 2, &m_LookFilter);
	return true;
}

//____________________________________________________________________________
//
#define INSECT_J_TOKEN_NAME		_T("Insect (J)")
#define INSECT_J_TOKEN_ID		55080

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

//____________________________________________________________________________
//
CAncientGreenwardenCard::CAncientGreenwardenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ancient Greenwarden"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(7))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// You may play lands from your graveyard. (as Crucible of Worlds, Ramunap Excavator)
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this,
			PlayerEffectType::PlayCardsFromGraveyard,
			(int)CCardFilter::GetFilter(_T("lands"))));
	cpAbility->SetAffectControllerOnly();
	AddAbility(cpAbility.GetPointer());

	// If a land entering causes a triggered ability of a permanent you control to trigger, that ability triggers an
	// additional time.
	// Not implemented: the engine can't make abilities trigger an additional time.
}

//____________________________________________________________________________
//
CAshayaSoulOfTheWildCard::CAshayaSoulOfTheWildCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ashaya, Soul of the Wild"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Elemental), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(0), Life(0))
{
	// Ashaya's power and toughness are each equal to the number of lands you control. (as Silverwing Squadron)
	{
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield, new CardTypeComparer(CardType::_Land, false)));
		AddAbility(cpAbility.GetPointer());
	}

	// Nontoken creatures you control are Forest lands in addition to their other types. (as Dryad of the Ilysian Grove:
	// the land types and the {T}: Add {G} of a Forest)
	// Note: the power and toughness are counted again when a card enters or leaves the battlefield.
	{
		counted_ptr<CCardTypeEnchantment> cpAbility(
			::CreateObject<CCardTypeEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CardTypeComparer(CardType::Token, false))),
				CardType::NonbasicLand | CardType::Forest, CardType::Null));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CardTypeComparer(CardType::Token, false))),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CAshayaSoulOfTheWildCard::CreateManaAbility)));
		AddAbility(cpAbility.GetPointer());
	}
}

counted_ptr<CAbility> CAshayaSoulOfTheWildCard::CreateManaAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, GREEN_MANA_TEXT);
}

//____________________________________________________________________________
//
CCanopyBalothCard::CCanopyBalothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Canopy Baloth"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(3))
{
	// Landfall - Whenever a land you control enters, this creature gets +2/+2 until end of turn.
	AddLandfallTrigger(this, &CCanopyBalothCard::BeforePump);
}

bool CCanopyBalothCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CCragplateBalothCard::CCragplateBalothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cragplate Baloth"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
	, m_KickerCost(_T("2") GREEN_MANA_TEXT)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CCragplateBalothCard::OnZoneChanged))
{
	// Kicker {2}{G}. If this creature was kicked, it enters with four +1/+1 counters on it. (as AEther Figment in Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Hexproof, haste
	GetCardKeyword()->AddHexproof(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
}

void CCragplateBalothCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this)
		PutKickerCounters(this, pFromZone, pToZone, moveType, m_KickerCost, 4);
}

//____________________________________________________________________________
//
CDauntlessSurvivorCard::CDauntlessSurvivorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dauntless Survivor"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, put a +1/+1 counter on target creature.
	AddEnterTargetTrigger(this, &CDauntlessSurvivorCard::BeforeCounter, false, Characteristic::Positive);
}

bool CDauntlessSurvivorCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CGnarlidColonyCard::CGnarlidColonyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gnarlid Colony"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_KickerCost(_T("2") GREEN_MANA_TEXT)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CGnarlidColonyCard::OnZoneChanged))
{
	// Kicker {2}{G}. If this creature was kicked, it enters with two +1/+1 counters on it. (as AEther Figment in Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Each creature you control with a +1/+1 counter on it has trample.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 1),
			Power(+0), Life(+0), CreatureKeyword::Trample));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

void CGnarlidColonyCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this)
		PutKickerCounters(this, pFromZone, pToZone, moveType, m_KickerCost, 2);
}

//____________________________________________________________________________
//
CIridescentHornbeetleCard::CIridescentHornbeetleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Iridescent Hornbeetle"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("4") GREEN_MANA_TEXT, Power(3), Life(4))
	, m_nTurn(-1)
	, m_nCounters(0)
{
	// (counts the +1/+1 counters put on creatures you control this turn; it never triggers, as Fathom Mage)
	// Note: it counts every +1/+1 counter put on your creatures while it's on the battlefield, not only the ones you put.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CIridescentHornbeetleCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, create a 1/1 green Insect creature token for each +1/+1 counter you've put on
	// creatures under your control this turn.
	AddStepTrigger(this, NodeId::EndStep, false, &CIridescentHornbeetleCard::SetEndStepContext, &CIridescentHornbeetleCard::BeforeInsects);
}

bool CIridescentHornbeetleCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (!pFromCard || (CString)name != _T("+1/+1") || n_value <= old || !AnyCreatureComparer()(pFromCard))
		return false;
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nCounters = 0;
	}
	m_nCounters += n_value - old;
	return false;
}

bool CIridescentHornbeetleCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nTurn == GetGame()->GetGameTurnNumber() && m_nCounters > 0;
}

bool CIridescentHornbeetleCard::BeforeInsects(CAbilityAction* pAction)
{
	if (m_nTurn == GetGame()->GetGameTurnNumber() && m_nCounters > 0)
		CTokenCreationModifier(GetGame(), INSECT_J_TOKEN_NAME, INSECT_J_TOKEN_ID, m_nCounters).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CJoragaVisionaryCard::CJoragaVisionaryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Joraga Visionary"), CardType::Creature, CREATURE_TYPE2(Elf, Wizard), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, draw a card.
	AddEnterTrigger(this, &CJoragaVisionaryCard::BeforeDraw);
}

bool CJoragaVisionaryCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKazanduMammothCard::CKazanduMammothCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Kazandu Valley"), CardType::NonbasicLand, 0,
		pGame, _T("Kazandu Mammoth"), CardType::Creature, CREATURE_TYPE(Elephant), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Landfall - Whenever a land you control enters, this creature gets +2/+2 until end of turn. (only the creature face)
	AddLandfallIfTrigger(this, &CKazanduMammothCard::SetLandfallContext, &CKazanduMammothCard::BeforePump);

	// Kazandu Valley: This land enters tapped. {T}: Add {G}.
	SetupLandBackFace(this, GREEN_MANA_TEXT, FALSE);
}

bool CKazanduMammothCard::SetLandfallContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !IsBackFaceUp();
}

bool CKazanduMammothCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !IsBackFaceUp())
		PumpCreature(this, 2, 2);
	return true;
}

CKazanduValleyCard::CKazanduValleyCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Kazandu Valley"), nID, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CKazanduNectarpotCard::CKazanduNectarpotCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kazandu Nectarpot"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
{
	// Landfall - Whenever a land you control enters, you gain 1 life.
	AddLandfallTrigger(this, &CKazanduNectarpotCard::BeforeGainLife);
}

bool CKazanduNectarpotCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKazanduStomperCard::CKazanduStomperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kazandu Stomper"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("5") GREEN_MANA_TEXT, Power(6), Life(5))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, return up to two lands you control to their owner's hand.
	AddEnterTrigger(this, &CKazanduStomperCard::BeforeReturn);
}

bool CKazanduStomperCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pLands = CCardFilter::GetFilter(_T("lands"));
	if (pLands->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 2, pLands, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CMurasaBruteCard::CMurasaBruteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Murasa Brute"), CardType::Creature, CREATURE_TYPE2(Troll, Warrior), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
{
}

//____________________________________________________________________________
//
COranRiefOozeCard::COranRiefOozeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Oran-Rief Ooze"), CardType::Creature, CREATURE_TYPE(Ooze), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, put a +1/+1 counter on target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &COranRiefOozeCard::BeforeCounter, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Whenever this creature attacks, put a +1/+1 counter on each attacking creature with a +1/+1 counter on it.
	AddSelfAttackTrigger(this, &COranRiefOozeCard::BeforeAttackCounters);
}

bool COranRiefOozeCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

bool COranRiefOozeCard::BeforeAttackCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature->IsAttacking() && CountCounters(pCreature, _T("+1/+1")) > 0)
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCreature);
	}
	return true;
}

//____________________________________________________________________________
//
CScuteSwarmCard::CScuteSwarmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scute Swarm"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Landfall - Whenever a land you control enters, create a 1/1 green Insect creature token. If you control six or more
	// lands, create a token that's a copy of this creature instead. (as Mishra's Self-Replicator)
	AddLandfallTrigger(this, &CScuteSwarmCard::BeforeToken);
}

bool CScuteSwarmCard::BeforeToken(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nLands = CCardFilter::GetFilter(_T("lands"))->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nLands >= 6 && GetZoneId() == ZoneId::Battlefield)
		CCardCopyModifier(GetGame(), this).ApplyTo(this);
	else
		CTokenCreationModifier(GetGame(), INSECT_J_TOKEN_NAME, INSECT_J_TOKEN_ID, 1).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CSpringmantleClericCard::CSpringmantleClericCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Springmantle Cleric"), CardType::Creature, CREATURE_TYPE2(Elf, Cleric), nID,
		_T("4") GREEN_MANA_TEXT, Power(2), Life(3))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CSpringmantleClericCard::OnZoneChanged))
{
	// This creature enters with a +1/+1 counter on it for each color of mana spent to cast it. (as Sunburst in Fifth Dawn:
	// the mana of the last cast)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

void CSpringmantleClericCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone || moveType != MoveType::Cast)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	const CManaPool::Color colors[] = { CManaPool::Color::White, CManaPool::Color::Blue, CManaPool::Color::Black,
		CManaPool::Color::Red, CManaPool::Color::Green };
	int nColors = 0;
	for (int i = 0; i < 5; ++i)
		if (GetLastCastingManaCost().GetMana(colors[i]) > 0)
			++nColors;
	if (nColors > 0)
		CCardCounterModifier(_T("+1/+1"), nColors).ApplyTo(this);
}

//____________________________________________________________________________
//
CSwarmShamblerCard::CSwarmShamblerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Swarm Shambler"), CardType::Creature, CREATURE_TYPE2(Fungus, Beast), nID,
		GREEN_MANA_TEXT, Power(0), Life(0))
{
	// This creature enters with a +1/+1 counter on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Whenever a creature you control with a +1/+1 counter on it becomes the target of a spell an opponent controls, create a
	// 1/1 green Insect creature token. (as the heroic of Theros Beyond Death: the spell on top of the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
							   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, FALSE));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new AndCardComparer(new AnyCreatureComparer, new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 1)));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSwarmShamblerCard::SetTargetedContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSwarmShamblerCard::BeforeInsect));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}, {T}: Put a +1/+1 counter on this creature.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("{1}, {T}: Put a +1/+1 counter on this creature. Activates"));
		cpAbility->GetResolutionModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSwarmShamblerCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	if (!pCard || pCard->GetController() != GetController() || pPlayer == GetController())
		return false;
	const CStackAbilityAction* pTop = GetGame()->GetStack().GetTopAction();
	return pTop && pTop->IsSpell();
}

bool CSwarmShamblerCard::BeforeInsect(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), INSECT_J_TOKEN_NAME, INSECT_J_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTajuruBlightbladeCard::CTajuruBlightbladeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tajuru Blightblade"), CardType::Creature, CREATURE_TYPE2(Elf, Rogue), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);
}

//____________________________________________________________________________
//
CTajuruParagonCard::CTajuruParagonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tajuru Paragon"), CardType::Creature,
		CREATURE_TYPE4(Elf, Cleric, Rogue, Warrior) | CREATURE_TYPE(Wizard), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(2))
	, m_KickerCost(_T("3"))
	, m_SharedTypeFilter(_T("a card that shares a creature type with Tajuru Paragon"), _T("cards that share a creature type with Tajuru Paragon"),
		new CreatureTypeComparer(CREATURE_TYPE4(Elf, Cleric, Rogue, Warrior) | CREATURE_TYPE(Wizard), false))
{
	// Tajuru Paragon is also a Cleric, Rogue, Warrior, and Wizard. (its printed creature types)

	// Kicker {3} (as Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);

	// When this creature enters, if it was kicked, reveal the top six cards of your library. You may put a card that shares
	// a creature type with it from among them into your hand. Put the rest on the bottom of your library in a random order.
	// (the rest go to the bottom in any order)
	AddEnterIfTrigger(this, &CTajuruParagonCard::SetKickedContext, &CTajuruParagonCard::BeforeReveal);
}

bool CTajuruParagonCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	return GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerCost) == TRUE;
}

bool CTajuruParagonCard::BeforeReveal(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 6, 0, 1, &m_SharedTypeFilter);
	return true;
}

//____________________________________________________________________________
//
CTajuruSnarecasterCard::CTajuruSnarecasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tajuru Snarecaster"), CardType::Creature, CREATURE_TYPE2(Elf, Rogue), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(4))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);
}

//____________________________________________________________________________
//
CTangledFlorahedronCard::CTangledFlorahedronCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Tangled Vale"), CardType::NonbasicLand, 0,
		pGame, _T("Tangled Florahedron"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// {T}: Add {G}. (only the creature face)
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	SetFace(cpAbility.GetPointer(), TRUE);
	AddAbility(cpAbility.GetPointer());

	// Tangled Vale: This land enters tapped. {T}: Add {G}.
	SetupLandBackFace(this, GREEN_MANA_TEXT, FALSE);
}

CTangledValeCard::CTangledValeCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Tangled Vale"), nID, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CTauntingArbormageCard::CTauntingArbormageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Taunting Arbormage"), CardType::Creature, CREATURE_TYPE2(Elf, Wizard), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
	, m_KickerCost(_T("3"))
{
	// Kicker {3} (as Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);

	// When this creature enters, if it was kicked, all creatures able to block target creature this turn do so.
	// (Lure until end of turn, as Declare Dominance)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTauntingArbormageCard::SetKickedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTauntingArbormageCard::BeforeLure));
	AddAbility(cpAbility.GetPointer());
}

bool CTauntingArbormageCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	return GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerCost) == TRUE;
}

bool CTauntingArbormageCard::BeforeLure(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Lure);
	return false;
}

//____________________________________________________________________________
//
CTerritorialScythecatCard::CTerritorialScythecatCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Territorial Scythecat"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(1))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Landfall - Whenever a land you control enters, put a +1/+1 counter on this creature.
	AddLandfallTrigger(this, &CTerritorialScythecatCard::BeforeCounter);
}

bool CTerritorialScythecatCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CTurntimberAsceticCard::CTurntimberAsceticCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Turntimber Ascetic"), CardType::Creature, CREATURE_TYPE2(Giant, Cleric), nID,
		_T("4") GREEN_MANA_TEXT, Power(5), Life(4))
{
	// When this creature enters, you gain 3 life.
	AddEnterTrigger(this, &CTurntimberAsceticCard::BeforeGainLife);
}

bool CTurntimberAsceticCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CVeteranAdventurerCard::CVeteranAdventurerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Veteran Adventurer"), CardType::Creature,
		CREATURE_TYPE4(Human, Cleric, Rogue, Warrior) | CREATURE_TYPE(Wizard), nID,
		_T("5") GREEN_MANA_TEXT, Power(5), Life(5))
{
	// Veteran Adventurer is also a Cleric, Rogue, Warrior, and Wizard. (its printed creature types)

	// This spell costs {1} less to cast for each creature in your party. (as Tazri, Beacon of Unity)
	AddCountReductionSpells(this, m_Reductions, 5, GREEN_MANA_TEXT, 1, &CountYourParty);

	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);
}

//____________________________________________________________________________
//
CVineGeckoCard::CVineGeckoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vine Gecko"), CardType::Creature, CREATURE_TYPE2(Elemental, Lizard), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// The first kicked spell you cast each turn costs {1} less to cast.
	// Not implemented: the engine can't reduce only the kicked version of a spell.

	// Whenever you cast a kicked spell, put a +1/+1 counter on this creature. (as Bloodstone Goblin, Roost of Drakes)
	// Note: it doesn't see the kicked spells made as a second spell ("Casts kicked").
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVineGeckoCard::SetKickedSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVineGeckoCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CVineGeckoCard::SetKickedSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return pCard && !pCard->GetLastCastingCostConfigEntry().GetOptionalManaCosts().empty();
}

bool CVineGeckoCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
#define GOBLIN_CONSTRUCT_A_TOKEN_NAME	_T("Goblin Construct (A)")
#define GOBLIN_CONSTRUCT_A_TOKEN_ID		55182

//____________________________________________________________________________
//
CAkoumHellhoundCard::CAkoumHellhoundCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Akoum Hellhound"), CardType::Creature, CREATURE_TYPE2(Elemental, Dog), nID,
		RED_MANA_TEXT, Power(0), Life(1))
{
	// Landfall - Whenever a land you control enters, this creature gets +2/+2 until end of turn.
	AddLandfallTrigger(this, &CAkoumHellhoundCard::BeforePump);
}

bool CAkoumHellhoundCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CAkoumWarriorCard::CAkoumWarriorCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Akoum Teeth"), CardType::NonbasicLand, 0,
		pGame, _T("Akoum Warrior"), CardType::Creature, CREATURE_TYPE2(Minotaur, Warrior), nID,
		_T("5") RED_MANA_TEXT, Power(4), Life(5))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Akoum Teeth: This land enters tapped. {T}: Add {R}.
	SetupLandBackFace(this, RED_MANA_TEXT, FALSE);
}

CAkoumTeethCard::CAkoumTeethCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Akoum Teeth"), nID, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CArdentElectromancerCard::CArdentElectromancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ardent Electromancer"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, add {R} for each creature in your party.
	AddEnterTrigger(this, &CArdentElectromancerCard::BeforeMana);
}

bool CArdentElectromancerCard::BeforeMana(CAbilityAction* pAction)
{
	int nParty = CountParty(pAction->GetController());
	if (nParty <= 0)
		return true;

	CString strMana;
	for (int i = 0; i < nParty; ++i)
		strMana += RED_MANA_TEXT;
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool((LPCTSTR)strMana)).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CExpeditionChampionCard::CExpeditionChampionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Expedition Champion"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
{
	// This creature gets +2/+0 as long as you control another Warrior.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+2), Life(+0)));
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(
		new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Warrior), false), new NegateCardComparer(new SpecificCardComparer(this))));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(1);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CFirebladeChargerCard::CFirebladeChargerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fireblade Charger"), CardType::Creature, CREATURE_TYPE2(Goblin, Warrior), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// As long as this creature is equipped, it has haste.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new EquippedCreatureComparer),
				Power(+0), Life(+0), CreatureKeyword::Haste));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, it deals damage equal to its power to any target.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CFirebladeChargerCard::BeforeDamage, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludePlayers(TRUE);
}

bool CFirebladeChargerCard::BeforeDamage(CAbilityAction* pAction)
{
	int nPower = (int)GetLastKnownPower();
	if (nPower > 0)
		DealDamageToAnyTarget(this, pAction, nPower);
	return false;
}

//____________________________________________________________________________
//
CFissureWizardCard::CFissureWizardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fissure Wizard"), CardType::Creature, CREATURE_TYPE2(Goblin, Wizard), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, you may discard a card. If you do, draw a card.
	AddEnterTrigger(this, &CFissureWizardCard::BeforeRummage);
}

bool CFissureWizardCard::BeforeRummage(CAbilityAction* pAction)
{
	Rummage(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGomaFadaVanguardCard::CGomaFadaVanguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goma Fada Vanguard"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature attacks, target creature an opponent controls with power less than or equal to the number of
	// Warriors you control can't block this turn.
	// Note: the power is checked as the ability resolves.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CGomaFadaVanguardCard::BeforeCantBlock, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CGomaFadaVanguardCard::BeforeCantBlock(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetTargetCreature(pAction));
	if (!pCreature)
		return false;

	CCountedCardContainer warriors;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Warrior), warriors);
	if ((int)pCreature->GetPower() <= warriors.GetSize())
		PumpCreature(pCreature, 0, 0, CreatureKeyword::CantBlock);
	return false;
}

//____________________________________________________________________________
//
CGrotagBugCatcherCard::CGrotagBugCatcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grotag Bug-Catcher"), CardType::Creature, CREATURE_TYPE2(Goblin, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(2))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this creature attacks, it gets +1/+0 until end of turn for each creature in your party.
	AddSelfAttackTrigger(this, &CGrotagBugCatcherCard::BeforePump);
}

bool CGrotagBugCatcherCard::BeforePump(CAbilityAction* pAction)
{
	int nParty = CountParty(pAction->GetController());
	if (nParty > 0 && GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, nParty, 0);
	return true;
}

//____________________________________________________________________________
//
CKarganIntimidatorCard::CKarganIntimidatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kargan Intimidator"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(3), Life(1))
	, m_NonWarriorFilter(_T("a non-Warrior creature"), _T("non-Warrior creatures"),
		new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Warrior), false)))
{
	// Cowards can't block Warriors.
	// {1}: Choose one that hasn't been chosen this turn -
	// (one ability for each mode, each once each turn; "becomes a Coward" is "can't block Warriors this turn")
	// Partial: the creatures that are Cowards don't get "can't block Warriors" from this creature.

	// - This creature gets +1/+1 until end of turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->SetAbilityText(_T("{1}: This creature gets +1/+1 until end of turn. Activates"));
		cpAbility->SetMaxTurnUsageCount(1);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKarganIntimidatorCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}

	// - Target creature becomes a Coward until end of turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), new AnyCreatureComparer, FALSE));
		cpAbility->SetAbilityText(_T("{1}: Target creature becomes a Coward until end of turn (it can't block Warriors). Activates"));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetMaxTurnUsageCount(1);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKarganIntimidatorCard::BeforeCoward));
		AddAbility(cpAbility.GetPointer());
	}

	// - Target Warrior gains trample until end of turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), new CreatureTypeComparer(CREATURE_TYPE(Warrior), false), FALSE));
		cpAbility->SetAbilityText(_T("{1}: Target Warrior gains trample until end of turn. Activates"));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetMaxTurnUsageCount(1);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKarganIntimidatorCard::BeforeTrample));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKarganIntimidatorCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 1);
	return true;
}

bool CKarganIntimidatorCard::BeforeCoward(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetTargetCreature(pAction));
	if (pCreature)
		pCreature->GetCreatureKeyword()->AddCantBlock(TRUE, &m_NonWarriorFilter);
	return false;
}

bool CKarganIntimidatorCard::BeforeTrample(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CMagmaticChannelerCard::CMagmaticChannelerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Magmatic Channeler"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// As long as there are four or more instant and/or sorcery cards in your graveyard, this creature gets +3/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new ControllerFourInstantSorceryComparer),
			Power(+3), Life(+1)));
	AddAbility(cpAbility.GetPointer());

	// {T}, Discard a card: Exile the top two cards of your library, then choose one of them. You may play that card this turn.
	// Not implemented: the engine can't play cards from exile.
}

//____________________________________________________________________________
//
CPyroclasticHellionCard::CPyroclasticHellionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pyroclastic Hellion"), CardType::Creature, CREATURE_TYPE(Hellion), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(5))
{
	// When this creature enters, you may return a land you control to its owner's hand. When you do, this creature deals 2
	// damage to each opponent.
	AddEnterTrigger(this, &CPyroclasticHellionCard::BeforeReturn, true);
}

bool CPyroclasticHellionCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pLands = CCardFilter::GetFilter(_T("lands"));
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = pLands->CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return true;

	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, pLands, ZoneId::Hand, MoveType::Others);
	if (pLands->CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
		DamageEachOpponent(this, pController, 2);
	return true;
}

//____________________________________________________________________________
//
CRelicRobberCard::CRelicRobberCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Relic Robber"), CardType::Creature, CREATURE_TYPE2(Goblin, Rogue), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature deals combat damage to a player, that player creates a 0/1 colorless Goblin Construct artifact
	// creature token with "This token can't block" and "At the beginning of your upkeep, this token deals 1 damage to you."
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback,
						   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRelicRobberCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRelicRobberCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CRelicRobberCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)pPlayer;
	return pPlayer != NULL;
}

bool CRelicRobberCard::BeforeToken(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)(DWORD)GetTriggerValue1(pAction);
	if (pPlayer)
		CTokenCreationModifier(GetGame(), GOBLIN_CONSTRUCT_A_TOKEN_NAME, GOBLIN_CONSTRUCT_A_TOKEN_ID, 1).ApplyTo(pPlayer);
	return true;
}

//____________________________________________________________________________
//
CRockslideSorcererCard::CRockslideSorcererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rockslide Sorcerer"), CardType::Creature, CREATURE_TYPE3(Human, Wizard, Sorcerer), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(3))
{
	// Whenever you cast an instant, sorcery, or Wizard spell, this creature deals 1 damage to any target.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new OrCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false),
			new CreatureTypeComparer(CREATURE_TYPE(Wizard), false)));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRockslideSorcererCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CRockslideSorcererCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CScorchRiderCard::CScorchRiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scorch Rider"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
	, m_KickerCost(_T("1") RED_MANA_TEXT)
{
	// Kicker {1}{R} (as Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);

	// When this creature enters, if it was kicked, it gains haste until end of turn.
	AddEnterIfTrigger(this, &CScorchRiderCard::SetKickedContext, &CScorchRiderCard::BeforeHaste);
}

bool CScorchRiderCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	return GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerCost) == TRUE;
}

bool CScorchRiderCard::BeforeHaste(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CShatterskullChargerCard::CShatterskullChargerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shatterskull Charger"), CardType::Creature, CREATURE_TYPE2(Giant, Warrior), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(3))
	, m_KickerCost(_T("2"))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CShatterskullChargerCard::OnZoneChanged))
{
	// Kicker {2}. If this creature was kicked, it enters with a +1/+1 counter on it. (as AEther Figment in Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// At the beginning of your end step, if this creature doesn't have a +1/+1 counter on it, return it to its owner's hand.
	AddStepTrigger(this, NodeId::EndStep, false, &CShatterskullChargerCard::SetEndStepContext, &CShatterskullChargerCard::BeforeReturn);
}

void CShatterskullChargerCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this)
		PutKickerCounters(this, pFromZone, pToZone, moveType, m_KickerCost, 1);
}

bool CShatterskullChargerCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return CountCounters(this, _T("+1/+1")) == 0;
}

bool CShatterskullChargerCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && CountCounters(this, _T("+1/+1")) == 0)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CShatterskullMinotaurCard::CShatterskullMinotaurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shatterskull Minotaur"), CardType::Creature, CREATURE_TYPE2(Minotaur, Warrior), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(5), Life(4))
{
	// This spell costs {1} less to cast for each creature in your party. (as Tazri, Beacon of Unity)
	AddCountReductionSpells(this, m_Reductions, 4, RED_MANA_TEXT RED_MANA_TEXT, 1, &CountYourParty);

	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);
}

//____________________________________________________________________________
//
CSkyclaveGeopedeCard::CSkyclaveGeopedeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skyclave Geopede"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(1))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Landfall - Whenever a land you control enters, this creature gets +2/+2 until end of turn.
	AddLandfallTrigger(this, &CSkyclaveGeopedeCard::BeforePump);
}

bool CSkyclaveGeopedeCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CSneakingGuideCard::CSneakingGuideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sneaking Guide"), CardType::Creature, CREATURE_TYPE2(Goblin, Rogue), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// {2}, {T}: Target creature with power 2 or less can't be blocked this turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"),
			new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::less_equal<int>>(2)), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSneakingGuideCard::BeforeUnblockable));
	AddAbility(cpAbility.GetPointer());
}

bool CSneakingGuideCard::BeforeUnblockable(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Unblockable);
	return false;
}

//____________________________________________________________________________
//
CSpitfireLagacCard::CSpitfireLagacCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spitfire Lagac"), CardType::Creature, CREATURE_TYPE(Lizard), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(4))
{
	// Landfall - Whenever a land you control enters, this creature deals 1 damage to each opponent.
	AddLandfallTrigger(this, &CSpitfireLagacCard::BeforeDamage);
}

bool CSpitfireLagacCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTeeterpeakAmbusherCard::CTeeterpeakAmbusherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Teeterpeak Ambusher"), CardType::Creature, CREATURE_TYPE2(Goblin, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// {2}{R}: This creature gets +2/+0 until end of turn.
	AddPumpAbility(this, _T("2") RED_MANA_TEXT, _T("{2}{R}: This creature gets +2/+0 until end of turn. Activates"),
		&CTeeterpeakAmbusherCard::BeforePump);
}

bool CTeeterpeakAmbusherCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
//
CThunderingSparkmageCard::CThunderingSparkmageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thundering Sparkmage"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, it deals X damage to target creature or planeswalker, where X is the number of creatures in
	// your party.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CThunderingSparkmageCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
}

bool CThunderingSparkmageCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nParty = CountParty(pAction->GetController());
	if (pCard && nParty > 0)
		DealDamageToCreatureOrPlaneswalker(this, pCard, nParty);
	return false;
}

//____________________________________________________________________________
//
CTuktukRubblefortCard::CTuktukRubblefortCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tuktuk Rubblefort"), CardType::Creature, CREATURE_TYPE(Wall), nID,
		_T("2") RED_MANA_TEXT, Power(0), Life(3))
{
	// Defender, reach
	GetCreatureKeyword()->AddDefender(FALSE);
	GetCreatureKeyword()->AddReach(FALSE);

	// Creatures you control have haste.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AnyCreatureComparer,
			Power(+0), Life(+0), CreatureKeyword::Haste));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CWaywardGuideBeastCard::CWaywardGuideBeastCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wayward Guide-Beast"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		RED_MANA_TEXT, Power(2), Life(2))
{
	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature deals combat damage to a player, return a land you control to its owner's hand.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback,
						   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWaywardGuideBeastCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CWaywardGuideBeastCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pLands = CCardFilter::GetFilter(_T("lands"));
	if (pLands->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, pLands, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CAcquisitionsExpertCard::CAcquisitionsExpertCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Acquisitions Expert"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(2))
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CAcquisitionsExpertCard::OnCardSelected))
{
	// When this creature enters, target opponent reveals a number of cards from their hand equal to the number of creatures
	// in your party. You choose one of those cards. That player discards that card.
	// Partial: the revealed cards are chosen at random, not by the opponent.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CAcquisitionsExpertCard::BeforeReveal, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
	pTargeting->SetIncludeOpponentPlayersOnly();
}

bool CAcquisitionsExpertCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	int nParty = CountParty(pAction->GetController());
	if (!pOpponent || nParty <= 0)
		return false;

	CZone* pHand = pOpponent->GetZoneById(ZoneId::Hand);
	std::vector<CCard*> cards;
	for (int i = 0; i < pHand->GetSize(); ++i)
		cards.push_back(pHand->GetAt(i));
	if (cards.empty())
		return false;

	// The revealed cards: nParty cards at random (all of them if there aren't more)
	while ((int)cards.size() > nParty)
		cards.erase(cards.begin() + pOpponent->GetRand() % cards.size());

	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < cards.size(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)cards[i];
		entry.cpAssociatedCard = cards[i];
		entry.strText.Format(_T("Discard %s"), cards[i]->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_CardSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), (DWORD)pOpponent);
	return false;
}

void CAcquisitionsExpertCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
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
	}
}

//____________________________________________________________________________
//
CBlackbloomRogueCard::CBlackbloomRogueCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Blackbloom Bog"), CardType::NonbasicLand, 0,
		pGame, _T("Blackbloom Rogue"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// This creature gets +3/+0 as long as an opponent has eight or more cards in their graveyard.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new OpponentEightInGraveyardComparer),
			Power(+3), Life(+0)));
	AddAbility(cpAbility.GetPointer());

	// Blackbloom Bog: This land enters tapped. {T}: Add {B}.
	SetupLandBackFace(this, BLACK_MANA_TEXT, FALSE);
}

CBlackbloomBogCard::CBlackbloomBogCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Blackbloom Bog"), nID, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CDemonsDiscipleCard::CDemonsDiscipleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Demon's Disciple"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// When this creature enters, each player sacrifices a creature or planeswalker of their choice.
	AddEnterTrigger(this, &CDemonsDiscipleCard::BeforeSacrifice);
}

bool CDemonsDiscipleCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CCardFilter filter(_T("a creature or planeswalker"), _T("creatures or planeswalkers"), NewCreatureOrPlaneswalkerComparer());
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (filter.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
			ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &filter, ZoneId::Graveyard, MoveType::Sacrifice);
	}
	return true;
}

//____________________________________________________________________________
//
CDranasSilencerCard::CDranasSilencerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Drana's Silencer"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("5") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, target creature an opponent controls gets -X/-X until end of turn, where X is the number of
	// creatures in your party.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CDranasSilencerCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CDranasSilencerCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	int nParty = CountParty(pAction->GetController());
	if (pCard && nParty > 0)
		PumpCreature(pCard, -nParty, -nParty);
	return false;
}

//____________________________________________________________________________
//
CDranaTheLastBloodchiefCard::CDranaTheLastBloodchiefCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Drana, the Last Bloodchief"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
	, m_CardSelection(pGame, CSelectionSupport::SelectionCallback(this, &CDranaTheLastBloodchiefCard::OnCardSelected))
{
	// Whenever Drana attacks, defending player chooses a nonlegendary creature card in your graveyard. You return that card
	// to the battlefield with an additional +1/+1 counter on it. The creature is a Vampire in addition to its other types.
	// (the defending player is the next player)
	AddSelfAttackTrigger(this, &CDranaTheLastBloodchiefCard::BeforeReturn);
}

bool CDranaTheLastBloodchiefCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CPlayer* pDefender = GetGame()->GetNextPlayer(pController);
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (!CardTypeComparer(CardType::Creature, false)(pCard) || CardTypeComparer(CardType::Legendary, false)(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_CardSelection.AddSelectionRequest(entries, 1, 1, NULL, pDefender, (DWORD)pController);
	return true;
}

void CDranaTheLastBloodchiefCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pController = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;

		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Battlefield)
		{
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
			if (pCreature)
				CCreatureTypeModifier(SingleCreatureType::Vampire, TRUE).ApplyTo(pCreature);
		}
	}
}

//____________________________________________________________________________
//
CDreadwurmCard::CDreadwurmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dreadwurm"), CardType::Creature, CREATURE_TYPE2(Wurm, Horror), nID,
		_T("4") BLACK_MANA_TEXT, Power(5), Life(4))
{
	// Landfall - Whenever a land you control enters, this creature gains indestructible until end of turn.
	AddLandfallTrigger(this, &CDreadwurmCard::BeforeIndestructible);
}

bool CDreadwurmCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GainCardKeyword(this, CardKeyword::Indestructible);
	return true;
}

//____________________________________________________________________________
//
CExpeditionSkulkerCard::CExpeditionSkulkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Expedition Skulker"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// This creature has deathtouch as long as you control another Rogue. (as Expedition Healer)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+0), Life(+0)));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Deathtouch);
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(
		new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Rogue), false), new NegateCardComparer(new SpecificCardComparer(this))));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(1);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGhastlyGloomhunterCard::CGhastlyGloomhunterCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Ghastly Gloomhunter"), CardType::Creature, CREATURE_TYPE2(Zombie, Bat), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1))
	, m_KickerCost(_T("3") BLACK_MANA_TEXT)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CGhastlyGloomhunterCard::OnZoneChanged))
{
	// Kicker {3}{B}. If this creature was kicked, it enters with two +1/+1 counters on it. (as AEther Figment in Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Flying, lifelink
	GetCardKeyword()->AddLifelink(FALSE);
}

void CGhastlyGloomhunterCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this)
		PutKickerCounters(this, pFromZone, pToZone, moveType, m_KickerCost, 2);
}

//____________________________________________________________________________
//
CGuulDrazMucklordCard::CGuulDrazMucklordCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Guul Draz Mucklord"), CardType::Creature, CREATURE_TYPE(Crocodile), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// When this creature dies, put a +1/+1 counter on target creature you control.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CGuulDrazMucklordCard::BeforeCounter, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CGuulDrazMucklordCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CHagraConstrictorCard::CHagraConstrictorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hagra Constrictor"), CardType::Creature, CREATURE_TYPE(Snake), nID,
		_T("2") BLACK_MANA_TEXT, Power(0), Life(0))
{
	// This creature enters with two +1/+1 counters on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 2, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Each creature you control with a +1/+1 counter on it has menace.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 1),
			Power(+0), Life(+0), CreatureKeyword::CantBeBlockedBy1));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CHighbornVampireCard::CHighbornVampireCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Highborn Vampire"), CardType::Creature, CREATURE_TYPE2(Vampire, Warrior), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(3))
{
}

//____________________________________________________________________________
//
CMalakirBloodPriestCard::CMalakirBloodPriestCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Malakir Blood-Priest"), CardType::Creature, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, each opponent loses X life and you gain X life, where X is the number of creatures in your
	// party.
	AddEnterTrigger(this, &CMalakirBloodPriestCard::BeforeDrain);
}

bool CMalakirBloodPriestCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), CountParty(pAction->GetController()), TRUE);
	return true;
}

//____________________________________________________________________________
//
CMaraudingBlightPriestCard::CMaraudingBlightPriestCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Marauding Blight-Priest"), CardType::Creature, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// Whenever you gain life, each opponent loses 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMaraudingBlightPriestCard::SetLifeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMaraudingBlightPriestCard::BeforeLoseLife));
	AddAbility(cpAbility.GetPointer());
}

bool CMaraudingBlightPriestCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife;
}

bool CMaraudingBlightPriestCard::BeforeLoseLife(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, FALSE);
	return true;
}

//____________________________________________________________________________
//
CNighthawkScavengerCard::CNighthawkScavengerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Nighthawk Scavenger"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(3))
	, m_nBonus(0)
{
	// Flying, deathtouch, lifelink
	GetCardKeyword()->AddDeathtouch(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// Nighthawk Scavenger's power is equal to 1 plus the number of card types among cards in your opponents' graveyards.
	// (printed power 1 and a permanent power modifier updated without the stack each time a card enters or leaves a
	// graveyard or this creature enters, as Archpriest of Iona; the context functions never trigger)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNighthawkScavengerCard::SetMovedContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNighthawkScavengerCard::SetMovedContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNighthawkScavengerCard::SetMovedContext));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CNighthawkScavengerCard::SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	// It entered with its printed power: the bonus starts again
	if (pCard == this && pToZone && pToZone->GetZoneId() == ZoneId::Battlefield)
		const_cast<CNighthawkScavengerCard*>(this)->m_nBonus = 0;
	const_cast<CNighthawkScavengerCard*>(this)->UpdatePower();
	return false;
}

void CNighthawkScavengerCard::UpdatePower()
{
	if (GetZoneId() != ZoneId::Battlefield)
	{
		m_nBonus = 0;
		return;
	}

	const CardType types[] = { CardType::Artifact, CardType::Creature, CardType::_Enchantment, CardType::Instant,
		CardType::_Land, CardType::Planeswalker, CardType::Sorcery };
	BOOL bFound[7] = { FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE };
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == GetController())
			continue;
		CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			for (int t = 0; t < 7; ++t)
				if (!bFound[t] && CardTypeComparer(types[t], false)(pGraveyard->GetAt(i)))
					bFound[t] = TRUE;
	}

	int nTypes = 0;
	for (int t = 0; t < 7; ++t)
		if (bFound[t])
			++nTypes;

	if (nTypes != m_nBonus)
	{
		CPowerModifier(Power(nTypes - m_nBonus), FALSE).ApplyTo(this);
		m_nBonus = nTypes;
	}
}

//____________________________________________________________________________
//
CNimanaSkitterSneakCard::CNimanaSkitterSneakCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nimana Skitter-Sneak"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(4))
{
	// As long as an opponent has eight or more cards in their graveyard, this creature gets +1/+0 and has menace.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new OpponentEightInGraveyardComparer),
			Power(+1), Life(+0), CreatureKeyword::CantBeBlockedBy1));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CNimanaSkydancerCard::CNimanaSkydancerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Nimana Skydancer"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, target opponent mills two cards.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CNimanaSkydancerCard::BeforeMill, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
	pTargeting->SetIncludeOpponentPlayersOnly();
}

bool CNimanaSkydancerCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		Mill(pOpponent, 2);
	return false;
}

//____________________________________________________________________________
//
CNullpriestOfOblivionCard::CNullpriestOfOblivionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nullpriest of Oblivion"), CardType::Creature, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_KickerCost(_T("3") BLACK_MANA_TEXT)
{
	// Kicker {3}{B} (as Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);

	// Lifelink, menace
	GetCardKeyword()->AddLifelink(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, if it was kicked, return target creature card from your graveyard to the battlefield.
	// (the target in the graveyard as Gravedigger, the condition in the context function as Gatekeeper of Malakir)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNullpriestOfOblivionCard::SetKickedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNullpriestOfOblivionCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CNullpriestOfOblivionCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	return GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerCost) == TRUE;
}

bool CNullpriestOfOblivionCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CScionOfTheSwarmCard::CScionOfTheSwarmCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Scion of the Swarm"), CardType::Creature, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Whenever you gain life, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CScionOfTheSwarmCard::SetLifeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CScionOfTheSwarmCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CScionOfTheSwarmCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife;
}

bool CScionOfTheSwarmCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CShadowStingerCard::CShadowStingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shadow Stinger"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(4))
	, m_RogueFilter(_T("another untapped Rogue you control"), _T("other untapped Rogues you control"),
		new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Rogue), false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Tap another untapped Rogue you control: This creature gains deathtouch until end of turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddTapCardCost(1, &m_RogueFilter);
		cpAbility->SetAbilityText(_T("Tap another untapped Rogue you control: This creature gains deathtouch until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShadowStingerCard::BeforeDeathtouch));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever this creature deals combat damage to a player, that player mills three cards.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback,
							   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CShadowStingerCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShadowStingerCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CShadowStingerCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GainCardKeyword(this, CardKeyword::Deathtouch);
	return true;
}

bool CShadowStingerCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)pPlayer;
	return pPlayer != NULL;
}

bool CShadowStingerCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)(DWORD)GetTriggerValue1(pAction);
	if (pPlayer)
		Mill(pPlayer, 3);
	return true;
}

//____________________________________________________________________________
//
CSkyclaveShadeCard::CSkyclaveShadeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skyclave Shade"), CardType::Creature, CREATURE_TYPE(Shade), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(1))
	, m_KickerCost(_T("2") BLACK_MANA_TEXT)
	, m_nLandfallTurn(-1)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CSkyclaveShadeCard::OnZoneChanged))
{
	// Kicker {2}{B}. If this creature was kicked, it enters with two +1/+1 counters on it. (as AEther Figment in Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// This creature can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// Landfall - Whenever a land you control enters, if this card is in your graveyard and it's your turn, you may cast it
	// from your graveyard this turn.
	// (the landfall is remembered without triggering, as Lingering Phantom; the card has a second spell that can only be cast
	// from the graveyard on that turn, as Oathsworn Vampire)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSkyclaveShadeCard::SetLandfallContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("1") BLACK_MANA_TEXT, TRUE));
		cpSpell->GetCost().AddOptionalManaCost(m_KickerCost);
		cpSpell->SetGraveyardOnly();
		cpSpell->SetMainSpell(FALSE);
		AddPlayableIf(this, cpSpell.GetPointer(), &CSkyclaveShadeCard::CanCastFromGraveyard);
		AddSpell(cpSpell.GetPointer());
	}
}

void CSkyclaveShadeCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this)
		PutKickerCounters(this, pFromZone, pToZone, moveType, m_KickerCost, 2);
}

bool CSkyclaveShadeCard::SetLandfallContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetZoneId() == ZoneId::Graveyard && GetGame()->GetActivePlayer() == GetController())
		m_nLandfallTurn = GetGame()->GetGameTurnNumber();
	return false;
}

BOOL CSkyclaveShadeCard::CanCastFromGraveyard(BOOL bIncludeTricks)
{
	return m_nLandfallTurn == GetGame()->GetGameTurnNumber() && GetGame()->GetActivePlayer() == GetController();
}

//____________________________________________________________________________
//
CSkyclaveShadowcatCard::CSkyclaveShadowcatCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skyclave Shadowcat"), CardType::Creature, CREATURE_TYPE2(Cat, Horror), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {1}{B}, Sacrifice another creature: Put a +1/+1 counter on this creature.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
		cpAbility->SetAbilityText(_T("{1}{B}, Sacrifice another creature: Put a +1/+1 counter on this creature. Activates"));
		cpAbility->GetResolutionModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
		AddAbility(cpAbility.GetPointer());
	}

	// (keeps the +1/+1 counters of your creatures as they change, as The Ozolith: the engine removes the counters before
	// the moved event)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSkyclaveShadowcatCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a creature you control with a +1/+1 counter on it dies, draw a card.
	AddAnotherCreatureDiesTrigger(this, &CSkyclaveShadowcatCard::SetDiesContext, &CSkyclaveShadowcatCard::BeforeDraw);
}

bool CSkyclaveShadowcatCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (pFromCard && pFromCard->GetZoneId() == ZoneId::Battlefield && (CString)name == _T("+1/+1"))
		m_Counters[pFromCard] = n_value;
	return false;
}

bool CSkyclaveShadowcatCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	std::map<CCard*, int>::iterator it = m_Counters.find(pCard);
	if (it == m_Counters.end())
		return false;
	int nCounters = it->second;
	m_Counters.erase(it);
	return nCounters > 0;
}

bool CSkyclaveShadowcatCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTaboraxHopesDemiseCard::CTaboraxHopesDemiseCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Taborax, Hope's Demise"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Demon, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Taborax has lifelink as long as it has five or more +1/+1 counters on it.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 5)),
				Power(+0), Life(+0)));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever another nontoken creature you control dies, put a +1/+1 counter on Taborax. If that creature was a Cleric, you
	// may draw a card. If you do, you lose 1 life. (whether it was a Cleric in nValue1)
	// Partial: with a Cleric it always draws.
	AddAnotherCreatureDiesTrigger(this, &CTaboraxHopesDemiseCard::SetDiesContext, &CTaboraxHopesDemiseCard::BeforeCounter);
}

bool CTaboraxHopesDemiseCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this || CardTypeComparer(CardType::Token, false)(pCard))
		return false;
	triggerContext.nValue1 = CreatureTypeComparer(CREATURE_TYPE(Cleric), false)(pCard) ? 1 : 0;
	return true;
}

bool CTaboraxHopesDemiseCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	if (GetTriggerValue1(pAction) == 1)
	{
		DrawCards(GetGame(), pAction->GetController(), 1);
		LoseLife(this, pAction->GetController(), 1);
	}
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CCascadeSeerCard::CCascadeSeerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cascade Seer"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, scry X, where X is the number of creatures in your party.
	AddEnterTrigger(this, &CCascadeSeerCard::BeforeScry);
}

bool CCascadeSeerCard::BeforeScry(CAbilityAction* pAction)
{
	int nParty = CountParty(pAction->GetController());
	if (nParty > 0)
		CScryModifier(GetGame(), nParty, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCharixTheRagingIsleCard::CCharixTheRagingIsleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Charix, the Raging Isle"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Leviathan, Crab), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(0), Life(17))
{
	// Spells your opponents cast that target Charix cost {2} more to cast.
	// Not implemented: the engine can't make a spell cost more according to its targets.

	// {3}: Charix gets +X/-X until end of turn, where X is the number of Islands you control.
	AddPumpAbility(this, _T("3"), _T("{3}: Charix gets +X/-X until end of turn, where X is the number of Islands you control. Activates"),
		&CCharixTheRagingIsleCard::BeforePump);
}

bool CCharixTheRagingIsleCard::BeforePump(CAbilityAction* pAction)
{
	int nIslands = CCardFilter::GetFilter(_T("Islands"))->CountIncluded(
		pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nIslands > 0 && GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, nIslands, -nIslands);
	return true;
}

//____________________________________________________________________________
//
CClericOfChillDepthsCard::CClericOfChillDepthsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cleric of Chill Depths"), CardType::Creature, CREATURE_TYPE2(Merfolk, Cleric), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// Whenever this creature blocks a creature, that creature doesn't untap during its controller's next untap step.
	// (as the Illusion token of Mesmerizing Benthid)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CClericOfChillDepthsCard::SetBlockContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CClericOfChillDepthsCard::BeforeSkipUntap));
	AddAbility(cpAbility.GetPointer());
}

bool CClericOfChillDepthsCard::SetBlockContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature1, CCreatureCard* pCreature2, int n1, int n2) const
{
	// The blocked creature is the one that isn't this creature
	CCreatureCard* pBlocked = (pCreature1 != this) ? pCreature1 : pCreature2;
	if (!pBlocked || pBlocked == this)
		return false;
	triggerContext.nValue1 = (DWORD)pBlocked;
	return true;
}

bool CClericOfChillDepthsCard::BeforeSkipUntap(TriggeredAbility::TriggeredActionType* pAction)
{
	CCard* pCard = (CCard*)pAction->GetTriggerContext().nValue1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return true;

	// (as Watertrap Weaver, without tapping it)
	CScheduledCardModifier pSkip = CScheduledCardModifier(GetGame(),
		new CCardKeywordModifier(CardKeyword::NoUntapInUntapPhase, TRUE, FALSE),
		TurnNumberDelta(-1), NodeId::UpkeepStep, true, CScheduledCardModifier::Operation::ApplyToNowRemoveLater,
		CScheduledCardModifier::DeltaOption::CustomPlayerTurn, pCard->GetController());
	pSkip.ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CCoralhelmChroniclerCard::CCoralhelmChroniclerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Coralhelm Chronicler"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you cast a kicked spell, draw a card, then discard a card.
	AddKickedSpellCastTrigger(this, &CCoralhelmChroniclerCard::BeforeLoot);

	// When this creature enters, look at the top five cards of your library. You may reveal a card with a kicker ability
	// from among them and put it into your hand. Put the rest on the bottom of your library in a random order.
	// Not implemented: the engine can't tell whether a card has a kicker ability.
}

bool CCoralhelmChroniclerCard::SetKickedSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return IsKickedSpell(pCard);
}

bool CCoralhelmChroniclerCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCunningGeysermageCard::CCunningGeysermageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cunning Geysermage"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
	, m_KickerCost(_T("2") BLUE_MANA_TEXT)
{
	// Kicker {2}{U} (as Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);

	// When this creature enters, if it was kicked, return up to one other target creature to its owner's hand.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))));
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCunningGeysermageCard::SetKickedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCunningGeysermageCard::BeforeBounce));
	AddAbility(cpAbility.GetPointer());
}

bool CCunningGeysermageCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	return GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerCost) == TRUE;
}

bool CCunningGeysermageCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CExpeditionDivinerCard::CExpeditionDivinerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Expedition Diviner"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// As long as you control another Wizard, this creature has "When this creature dies, draw a card."
	// (the other Wizard is checked as it dies, in the context function)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CExpeditionDivinerCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CExpeditionDivinerCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CExpeditionDivinerCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCardFilter wizards(_T("a Wizard"), _T("Wizards"), new CreatureTypeComparer(CREATURE_TYPE(Wizard), false));
	wizards.AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	return wizards.CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0;
}

bool CExpeditionDivinerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLivingTempestCard::CLivingTempestCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Living Tempest"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Flash, flying
	GetCardKeyword()->AddFlash(FALSE);
}

//____________________________________________________________________________
//
CMasterOfWindsCard::CMasterOfWindsCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Master of Winds"), CardType::Creature, CREATURE_TYPE2(Sphinx, Wizard), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(1), Life(4))
	, m_ModeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CMasterOfWindsCard::OnModeSelected))
{
	// When this creature enters, draw two cards, then discard a card.
	AddEnterTrigger(this, &CMasterOfWindsCard::BeforeDrawDiscard);

	// Whenever you cast an instant, sorcery, or Wizard spell, you may have this creature's base power and toughness become
	// 4/1 or 1/4 until end of turn.
	AddInstantSorceryWizardCastTrigger(this, &CMasterOfWindsCard::BeforeChoose, true);
}

bool CMasterOfWindsCard::BeforeDrawDiscard(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CMasterOfWindsCard::BeforeChoose(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Base power and toughness 4/1");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Base power and toughness 1/4");
		entries.push_back(entry);
	}
	m_ModeSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CMasterOfWindsCard::OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || GetZoneId() != ZoneId::Battlefield)
			continue;
		if (it->dwContext == 1)
			SetBasePowerToughness(this, 4, 1, TRUE);
		else
			SetBasePowerToughness(this, 1, 4, TRUE);
	}
}

//____________________________________________________________________________
//
CMerfolkFalconerCard::CMerfolkFalconerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Merfolk Falconer"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
{
	// Whenever you cast a kicked spell, scry 2.
	AddKickedSpellCastTrigger(this, &CMerfolkFalconerCard::BeforeScry);
}

bool CMerfolkFalconerCard::SetKickedSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return IsKickedSpell(pCard);
}

bool CMerfolkFalconerCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMerfolkWindrobberCard::CMerfolkWindrobberCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Merfolk Windrobber"), CardType::Creature, CREATURE_TYPE2(Merfolk, Rogue), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
{
	// Whenever this creature deals combat damage to a player, that player mills a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback,
							   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMerfolkWindrobberCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMerfolkWindrobberCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}

	// Sacrifice this creature: Draw a card. Activate only if an opponent has eight or more cards in their graveyard.
	{
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T(""), 1));
		cpAbility->AddSacrificeCost();
		AddPlayableIf(this, cpAbility.GetPointer(), &CMerfolkWindrobberCard::OpponentWithEight);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMerfolkWindrobberCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)pPlayer;
	return pPlayer != NULL;
}

bool CMerfolkWindrobberCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)(DWORD)GetTriggerValue1(pAction);
	if (pPlayer)
		Mill(pPlayer, 1);
	return true;
}

BOOL CMerfolkWindrobberCard::OpponentWithEight(BOOL bIncludeTricks)
{
	return OpponentEightInGraveyardComparer()(this) ? TRUE : FALSE;
}

//____________________________________________________________________________
//
CNimbleTrapfinderCard::CNimbleTrapfinderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nimble Trapfinder"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_nTurn(-1)
{
	// This creature can't be blocked if you had another Cleric, Rogue, Warrior, or Wizard enter the battlefield under your
	// control this turn.
	// (the turn is remembered in any zone without triggering, and the creature can't be blocked until end of turn when it
	// happens, or when it enters after that)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNimbleTrapfinderCard::SetEnterContext));
	AddAbility(cpAbility.GetPointer());

	// At the beginning of combat on your turn, if you have a full party, creatures you control gain "Whenever this creature
	// deals combat damage to a player, draw a card" until end of turn.
	// Not implemented: the engine can't give a triggered ability to other creatures until end of turn.
}

bool CNimbleTrapfinderCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CNimbleTrapfinderCard* pThis = const_cast<CNimbleTrapfinderCard*>(this);
	int nTurn = GetGame()->GetGameTurnNumber();
	if (pCard == this)
	{
		if (m_nTurn == nTurn)
			PumpCreature(pThis, 0, 0, CreatureKeyword::Unblockable);
		return false;
	}

	CardComparer* pParty = NewPartyTypeComparer();
	bool bParty = (*pParty)(pCard);
	delete pParty;
	if (!bParty)
		return false;

	m_nTurn = nTurn;
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pThis, 0, 0, CreatureKeyword::Unblockable);
	return false;
}

//____________________________________________________________________________
//
CRisenRiptideCard::CRisenRiptideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Risen Riptide"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("2") BLUE_MANA_TEXT, Power(0), Life(5))
{
	// Whenever you cast a kicked spell, this creature has base power and toughness 5/5 until end of turn.
	AddKickedSpellCastTrigger(this, &CRisenRiptideCard::BeforeBase);
}

bool CRisenRiptideCard::SetKickedSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return IsKickedSpell(pCard);
}

bool CRisenRiptideCard::BeforeBase(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		SetBasePowerToughness(this, 5, 5, TRUE);
	return true;
}

//____________________________________________________________________________
//
CRuinCrabCard::CRuinCrabCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ruin Crab"), CardType::Creature, CREATURE_TYPE(Crab), nID,
		BLUE_MANA_TEXT, Power(0), Life(3))
{
	// Landfall - Whenever a land you control enters, each opponent mills three cards.
	AddLandfallTrigger(this, &CRuinCrabCard::BeforeMill);
}

bool CRuinCrabCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			Mill(GetGame()->GetPlayer(ip), 3);
	return true;
}

//____________________________________________________________________________
//
CSeafloorStalkerCard::CSeafloorStalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Seafloor Stalker"), CardType::Creature, CREATURE_TYPE2(Merfolk, Rogue), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// {4}{U}: This creature gets +1/+0 until end of turn and can't be blocked this turn. This ability costs {1} less to
	// activate for each creature in your party. (one version of the ability for each reduction, as AddPartyReductionSpells)
	for (int k = 0; k <= 4; ++k)
	{
		CString strCost = MakeCost(4 - k, BLUE_MANA_TEXT);
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, (LPCTSTR)strCost));
		cpAbility->SetAbilityText(_T("This creature gets +1/+0 until end of turn and can't be blocked this turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSeafloorStalkerCard::BeforeUnblockable));

		m_Reductions.push_back(CCountReduction(this, &CountYourParty, k, k == 4));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(cpAbility.GetPointer(),
				CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		cpAbility->Add(cpTrait.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSeafloorStalkerCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 0, CreatureKeyword::Unblockable);
	return true;
}

//____________________________________________________________________________
//
CSkyclaveSquidCard::CSkyclaveSquidCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skyclave Squid"), CardType::Creature, CREATURE_TYPE(Squid), nID,
		_T("1") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// Landfall - Whenever a land you control enters, this creature can attack this turn as though it didn't have defender.
	AddLandfallTrigger(this, &CSkyclaveSquidCard::BeforeAttack);
}

bool CSkyclaveSquidCard::BeforeAttack(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddDefenderMayAttack(TRUE);
	return true;
}

//____________________________________________________________________________
//
CSureFootedInfiltratorCard::CSureFootedInfiltratorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sure-Footed Infiltrator"), CardType::Creature, CREATURE_TYPE2(Merfolk, Rogue), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(3))
	, m_RogueFilter(_T("another untapped Rogue you control"), _T("other untapped Rogues you control"),
		new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Rogue), false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Tap another untapped Rogue you control: This creature can't be blocked this turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddTapCardCost(1, &m_RogueFilter);
		cpAbility->SetAbilityText(_T("Tap another untapped Rogue you control: This creature can't be blocked this turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSureFootedInfiltratorCard::BeforeUnblockable));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever this creature deals combat damage to a player, draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback,
							   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSureFootedInfiltratorCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSureFootedInfiltratorCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::Unblockable);
	return true;
}

bool CSureFootedInfiltratorCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTazeemRoilmageCard::CTazeemRoilmageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tazeem Roilmage"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_KickerCost(_T("4"))
{
	// Kicker {4} (as Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);

	// When this creature enters, if it was kicked, return target instant or sorcery card from your graveyard to your hand.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTazeemRoilmageCard::SetKickedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTazeemRoilmageCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CTazeemRoilmageCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	return GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerCost) == TRUE;
}

bool CTazeemRoilmageCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CThievingSkydiverCard::CThievingSkydiverCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Thieving Skydiver"), CardType::Creature, CREATURE_TYPE2(Merfolk, Rogue), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_nX(0)
{
	// Kicker {X}. X can't be 0.
	// (a second spell with {X}, as Worldsoul Colossus: its resolution remembers X; the main spell forgets it)
	GetSpells().GetAt(0)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThievingSkydiverCard::BeforeUnkicked));
	{
		counted_ptr<CGenericSpell> cpSpell(
			::CreateObject<CGenericSpell>(this, AbilityType::Creature, _T("1") BLUE_MANA_TEXT));
		cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
		cpSpell->SetAbilityText(_T("Casts kicked"));
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThievingSkydiverCard::BeforeKicked));
		AddSpell(cpSpell.GetPointer());
	}

	// When this creature enters, if it was kicked, gain control of target artifact with mana value X or less. If that
	// artifact is an Equipment, attach it to this creature. (X in nValue1; the mana value is checked as it resolves)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CThievingSkydiverCard::SetKickedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThievingSkydiverCard::BeforeSteal));
	AddAbility(cpAbility.GetPointer());
}

bool CThievingSkydiverCard::BeforeUnkicked(CAbilityAction* pAction)
{
	m_nX = 0;
	return true;
}

bool CThievingSkydiverCard::BeforeKicked(CAbilityAction* pAction)
{
	m_nX = GetX(pAction);
	return true;
}

bool CThievingSkydiverCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast || m_nX <= 0)
		return false;
	triggerContext.nValue1 = (DWORD)m_nX;
	return true;
}

bool CThievingSkydiverCard::BeforeSteal(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nX = GetTriggerValue1(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || (int)pCard->GetConvertedManaCost() > nX)
		return false;

	CGainControlModifier(GetGame(), this).ApplyTo(pCard);
	if (CardTypeComparer(CardType::Equipment, false)(pCard) && GetZoneId() == ZoneId::Battlefield)
		AttachEquipment(pCard, this);
	return false;
}

//____________________________________________________________________________
//
CUmaraWizardCard::CUmaraWizardCard(CGame* pGame, UINT nID)
	: TModalDoubleFacedCard<CCreatureCard>(_T("Umara Skyfalls"), CardType::NonbasicLand, 0,
		pGame, _T("Umara Wizard"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("4") BLUE_MANA_TEXT, Power(4), Life(3))
{
	// Whenever you cast an instant, sorcery, or Wizard spell, this creature gains flying until end of turn. (only the
	// creature face)
	AddInstantSorceryWizardCastTrigger(this, &CUmaraWizardCard::BeforeFlying, false, &CUmaraWizardCard::SetCastContext);

	// Umara Skyfalls: This land enters tapped. {T}: Add {U}.
	SetupLandBackFace(this, BLUE_MANA_TEXT, FALSE);
}

bool CUmaraWizardCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return !IsBackFaceUp();
}

bool CUmaraWizardCard::BeforeFlying(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !IsBackFaceUp())
		PumpCreature(this, 0, 0, CreatureKeyword::Flying);
	return true;
}

CUmaraSkyfallsCard::CUmaraSkyfallsCard(CGame* pGame, UINT nID)
	: CMdfcLandBackFaceCard(pGame, _T("Umara Skyfalls"), nID, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CWindriderWizardCard::CWindriderWizardCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Windrider Wizard"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you cast an instant, sorcery, or Wizard spell, you may draw a card. If you do, discard a card.
	AddInstantSorceryWizardCastTrigger(this, &CWindriderWizardCard::BeforeLoot, true);
}

bool CWindriderWizardCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CZulaportDuelistCard::CZulaportDuelistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zulaport Duelist"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, up to one target creature gets -2/-0 until end of turn. Its controller mills two cards.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CZulaportDuelistCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetSubjectCount(0, 1);
}

bool CZulaportDuelistCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pCard, -2, 0);
	Mill(pCard->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
#define HYDRA_B_TOKEN_NAME			_T("Hydra (B)")
#define HYDRA_B_TOKEN_ID			55183
#define PLANT_C_TOKEN_NAME			_T("Plant (C)")
#define PLANT_C_TOKEN_ID			55066
#define CONSTRUCT_B_TOKEN_NAME		_T("Construct (B)")
#define CONSTRUCT_B_TOKEN_ID		55091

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

//____________________________________________________________________________
//
CAkiriFearlessVoyagerCard::CAkiriFearlessVoyagerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Akiri, Fearless Voyager"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Kor, Warrior), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
	, m_nTurn(-1)
{
	// Whenever you attack a player with one or more equipped creatures, draw a card. (once each turn)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							   CWhenAttackedBlocked::PlayerEventCallback,
							   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAkiriFearlessVoyagerCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAkiriFearlessVoyagerCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// {W}: You may unattach an Equipment from a creature you control. If you do, tap that creature and it gains
	// indestructible until end of turn. (target equipped creature you control)
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, WHITE_MANA_TEXT, new EquippedCreatureComparer, FALSE));
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAkiriFearlessVoyagerCard::BeforeUnattach));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAkiriFearlessVoyagerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	if (!pCreature || !attacked.pPlayer || !EquippedCreatureComparer()(pCreature))
		return false;
	if (m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CAkiriFearlessVoyagerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CAkiriFearlessVoyagerCard::BeforeUnattach(CAbilityAction* pAction)
{
	CCard* pCreature = GetTargetCreature(pAction);
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;

	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pEquipment = pBattlefield->GetAt(i);
		if (pEquipment->GetEquippedOn() == pCreature)
		{
			UnequipAll(pEquipment);
			CCardOrientationModifier(TRUE).ApplyTo(pCreature);
			GainCardKeyword(pCreature, CardKeyword::Indestructible);
			break;
		}
	}
	return false;
}

//____________________________________________________________________________
//
CBrushfireElementalCard::CBrushfireElementalCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brushfire Elemental"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, Power(1), Life(1))
	, m_BlockerFilter(_T("a creature with power 3 or greater"), _T("creatures with power 3 or greater"),
		new CreaturePowerComparer<std::greater_equal<int>>(3))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// This creature can't be blocked by creatures with power 2 or less. (only creatures with power 3 or more can block it)
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);

	// Landfall - Whenever a land you control enters, this creature gets +2/+2 until end of turn.
	AddLandfallTrigger(this, &CBrushfireElementalCard::BeforePump);
}

bool CBrushfireElementalCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CClericOfLifesBondCard::CClericOfLifesBondCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cleric of Life's Bond"), CardType::Creature, CREATURE_TYPE2(Vampire, Cleric), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
	, m_nTurn(-1)
{
	// Whenever another Cleric you control enters, you gain 1 life.
	AddAnotherTypeEntersTrigger(this, CREATURE_TYPE(Cleric), FALSE, &CClericOfLifesBondCard::BeforeGainLife);

	// Whenever you gain life for the first time each turn, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CClericOfLifesBondCard::SetLifeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CClericOfLifesBondCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CClericOfLifesBondCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

bool CClericOfLifesBondCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	if (nToLife <= nFromLife || GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CClericOfLifesBondCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CGrakmawSkyclaveRavagerCard::CGrakmawSkyclaveRavagerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grakmaw, Skyclave Ravager"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Hydra, Horror), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(0), Life(0))
{
	// Grakmaw enters with three +1/+1 counters on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 3, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// (keeps the +1/+1 counters of your creatures, this one included, as they change, as The Ozolith: the engine removes the
	// counters before the moved event)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGrakmawSkyclaveRavagerCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever another creature you control dies, if it had a +1/+1 counter on it, put a +1/+1 counter on Grakmaw.
	AddAnotherCreatureDiesTrigger(this, &CGrakmawSkyclaveRavagerCard::SetDiesContext, &CGrakmawSkyclaveRavagerCard::BeforeCounter);

	// When Grakmaw dies, create an X/X black and green Hydra creature token, where X is the number of +1/+1 counters on
	// Grakmaw. (X in nValue1)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGrakmawSkyclaveRavagerCard::SetSelfDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrakmawSkyclaveRavagerCard::BeforeHydra));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGrakmawSkyclaveRavagerCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (pFromCard && pFromCard->GetZoneId() == ZoneId::Battlefield && (CString)name == _T("+1/+1"))
		m_Counters[pFromCard] = n_value;
	return false;
}

bool CGrakmawSkyclaveRavagerCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this)
		return false;
	std::map<CCard*, int>::iterator it = m_Counters.find(pCard);
	if (it == m_Counters.end())
		return false;
	int nCounters = it->second;
	m_Counters.erase(it);
	return nCounters > 0;
}

bool CGrakmawSkyclaveRavagerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

bool CGrakmawSkyclaveRavagerCard::SetSelfDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	int nCounters = 0;
	std::map<CCard*, int>::iterator it = m_Counters.find(const_cast<CGrakmawSkyclaveRavagerCard*>(this));
	if (it != m_Counters.end())
	{
		nCounters = it->second;
		m_Counters.erase(it);
	}
	triggerContext.nValue1 = (DWORD)nCounters;
	return true;
}

bool CGrakmawSkyclaveRavagerCard::BeforeHydra(CAbilityAction* pAction)
{
	CreateTokensWithCounters(this, pAction->GetController(), HYDRA_B_TOKEN_NAME, HYDRA_B_TOKEN_ID, 1, GetTriggerValue1(pAction));
	return true;
}

//____________________________________________________________________________
//
CKarganWarleaderCard::CKarganWarleaderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kargan Warleader"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Other Warriors you control get +1/+1.
	AddOtherTypeLord(this, CREATURE_TYPE(Warrior), 1, CreatureKeyword::Null);
}

//____________________________________________________________________________
//
CKazaRoilChaserCard::CKazaRoilChaserCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Kaza, Roil Chaser"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(1), Life(2))
{
	// Flying, haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// {T}: The next instant or sorcery spell you cast this turn costs {X} less to cast, where X is the number of Wizards you
	// control as this ability resolves.
	// Not implemented: the engine can't reduce the cost of only the next spell.
}

//____________________________________________________________________________
//
CLinvalaShieldOfSeaGateCard::CLinvalaShieldOfSeaGateCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Linvala, Shield of Sea Gate"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Angel, Wizard), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
	, m_KeywordSelection(pGame, CSelectionSupport::SelectionCallback(this, &CLinvalaShieldOfSeaGateCard::OnKeywordSelected))
{
	// At the beginning of combat on your turn, if you have a full party, choose target nonland permanent an opponent
	// controls. Until your next turn, it can't attack or block, and its activated abilities can't be activated.
	// Partial: its activated abilities can still be activated.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CLinvalaShieldOfSeaGateCard::SetCombatContext,
		&CLinvalaShieldOfSeaGateCard::BeforeLock, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Sacrifice Linvala: Choose hexproof or indestructible. Creatures you control gain that ability until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Sacrifice Linvala: Creatures you control gain hexproof or indestructible until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLinvalaShieldOfSeaGateCard::BeforeChoose));
	AddAbility(cpAbility.GetPointer());
}

bool CLinvalaShieldOfSeaGateCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return HasFullParty(GetController()) == TRUE;
}

bool CLinvalaShieldOfSeaGateCard::BeforeLock(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetCardType().IsCreature())
	{
		CreatureKeywordUntilYourNextTurn(pCard, CreatureKeyword::CantAttack, pAction->GetController());
		CreatureKeywordUntilYourNextTurn(pCard, CreatureKeyword::CantBlock, pAction->GetController());
	}
	return false;
}

bool CLinvalaShieldOfSeaGateCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Creatures you control gain hexproof until end of turn");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Creatures you control gain indestructible until end of turn");
		entries.push_back(entry);
	}
	m_KeywordSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CLinvalaShieldOfSeaGateCard::OnKeywordSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pSelectionPlayer, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			GainCardKeyword(creatures.GetAt(i), it->dwContext == 1 ? CardKeyword::Hexproof : CardKeyword::Indestructible);
	}
}

//____________________________________________________________________________
//
CLullmagesFamiliarCard::CLullmagesFamiliarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lullmage's Familiar"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(4))
{
	// {T}: Add {G} or {U}.
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, GREEN_MANA_TEXT));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, BLUE_MANA_TEXT));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you cast a kicked spell, you gain 2 life.
	AddKickedSpellCastTrigger(this, &CLullmagesFamiliarCard::BeforeGainLife);
}

bool CLullmagesFamiliarCard::SetKickedSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return IsKickedSpell(pCard);
}

bool CLullmagesFamiliarCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CMossPitSkeletonCard::CMossPitSkeletonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Moss-Pit Skeleton"), CardType::Creature, CREATURE_TYPE2(Plant, Skeleton), nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
	, m_KickerCost(_T("3"))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CMossPitSkeletonCard::OnZoneChanged))
{
	// Kicker {3}. If this creature was kicked, it enters with three +1/+1 counters on it. (as AEther Figment in Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Whenever one or more +1/+1 counters are put on a creature you control, if this card is in your graveyard, you may put
	// this card on top of your library.
	// Not implemented: the counter trigger doesn't work from the graveyard.
}

void CMossPitSkeletonCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this)
		PutKickerCounters(this, pFromZone, pToZone, moveType, m_KickerCost, 3);
}

//____________________________________________________________________________
//
CMurasaRootgrazerCard::CMurasaRootgrazerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Murasa Rootgrazer"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(3))
	, m_BasicLandFilter(_T("a basic land"), _T("basic lands"), new CardTypeComparer(CardType::BasicLand, false))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {T}: You may put a basic land card from your hand onto the battlefield.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("{T}: You may put a basic land card from your hand onto the battlefield. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMurasaRootgrazerCard::BeforePutLand));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Return target basic land you control to its owner's hand.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new CardTypeComparer(CardType::BasicLand, false), FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMurasaRootgrazerCard::BeforeReturnLand));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMurasaRootgrazerCard::BeforePutLand(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (m_BasicLandFilter.CountIncluded(pController->GetZoneById(ZoneId::Hand)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, &m_BasicLandFilter, ZoneId::Battlefield, MoveType::Others);
	return true;
}

bool CMurasaRootgrazerCard::BeforeReturnLand(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CMyriadConstructCard::CMyriadConstructCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Myriad Construct"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("4"), Power(4), Life(4))
	, m_KickerCost(_T("3"))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CMyriadConstructCard::OnZoneChanged))
{
	// Kicker {3}. If this creature was kicked, it enters with a +1/+1 counter on it for each nonbasic land your opponents
	// control. (as AEther Figment in Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// When this creature becomes the target of a spell, sacrifice it and create a number of 1/1 colorless Construct artifact
	// creature tokens equal to its power. (0/0 Constructs with a +1/+1 counter)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, FALSE));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMyriadConstructCard::SetTargetedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMyriadConstructCard::BeforeSplit));
	AddAbility(cpAbility.GetPointer());
}

void CMyriadConstructCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone || moveType != MoveType::Cast)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;
	if (!GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerCost))
		return;

	CCardFilter nonbasic(_T("a nonbasic land"), _T("nonbasic lands"), new CardTypeComparer(CardType::NonbasicLand, false));
	int nLands = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != GetController())
			nLands += nonbasic.CountIncluded(GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nLands > 0)
		CCardCounterModifier(_T("+1/+1"), nLands).ApplyTo(this);
}

bool CMyriadConstructCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	const CStackAbilityAction* pTop = GetGame()->GetStack().GetTopAction();
	return pTop && pTop->IsSpell();
}

bool CMyriadConstructCard::BeforeSplit(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	int nPower = (int)GetPower();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pAction->GetController()).ApplyTo(this);
	CreateTokensWithCounters(this, pAction->GetController(), CONSTRUCT_B_TOKEN_NAME, CONSTRUCT_B_TOKEN_ID, nPower, 1);
	return true;
}

//____________________________________________________________________________
//
COmnathLocusOfCreationCard::COmnathLocusOfCreationCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Omnath, Locus of Creation"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Elemental), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
	, m_nTurn(-1)
	, m_nResolved(0)
{
	// When Omnath enters, draw a card.
	AddEnterTrigger(this, &COmnathLocusOfCreationCard::BeforeDraw);

	// Landfall - Whenever a land you control enters, you gain 4 life if this is the first time this ability has resolved
	// this turn. If it's the second time, add {R}{G}{W}{U}. If it's the third time, Omnath deals 4 damage to each opponent
	// and each planeswalker you don't control.
	AddLandfallTrigger(this, &COmnathLocusOfCreationCard::BeforeLandfall);
}

bool COmnathLocusOfCreationCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool COmnathLocusOfCreationCard::BeforeLandfall(CAbilityAction* pAction)
{
	if (m_nTurn != GetGame()->GetGameTurnNumber())
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nResolved = 0;
	}
	++m_nResolved;

	CPlayer* pController = pAction->GetController();
	if (m_nResolved == 1)
		GainLife(this, pController, 4);
	else if (m_nResolved == 2)
		CManaPoolModifier(CManaPoolModifier::Operation::Add,
			CManaPool::CManaPool(RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT)).ApplyTo(pController);
	else if (m_nResolved == 3)
	{
		DamageEachOpponent(this, pController, 4);
		CCountedCardContainer planeswalkers;
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		{
			CPlayer* pPlayer = GetGame()->GetPlayer(ip);
			if (pPlayer == pController)
				continue;
			CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
			for (int i = 0; i < pBattlefield->GetSize(); ++i)
				if (CardTypeComparer(CardType::Planeswalker, false)(pBattlefield->GetAt(i)))
					planeswalkers.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
		}
		for (int i = 0; i < planeswalkers.GetSize(); ++i)
			DealDamageToCreatureOrPlaneswalker(this, planeswalkers.GetAt(i), 4);
	}
	return true;
}

//____________________________________________________________________________
//
COrahSkyclaveHierophantCard::COrahSkyclaveHierophantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Orah, Skyclave Hierophant"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Kor, Cleric), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Whenever Orah or another Cleric you control dies, return target Cleric card with lesser mana value from your graveyard
	// to the battlefield. (the mana value of the creature that died in nValue1 and the creature in nValue2; the lesser mana
	// value is checked as it resolves)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Cleric), false)));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new CreatureTypeComparer(CREATURE_TYPE(Cleric), false)));
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COrahSkyclaveHierophantCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COrahSkyclaveHierophantCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool COrahSkyclaveHierophantCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard)
		return false;
	triggerContext.nValue1 = (DWORD)pCard->GetConvertedManaCost();
	triggerContext.nValue2 = (DWORD)pCard;
	return true;
}

bool COrahSkyclaveHierophantCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nManaValue = GetTriggerValue1(pAction);
	CCard* pDied = (CCard*)(DWORD)GetTriggerValue2(pAction);
	if (!pCard || pCard == pDied || pCard->GetZoneId() != ZoneId::Graveyard || (int)pCard->GetConvertedManaCost() >= nManaValue)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CPhylathWorldSculptorCard::CPhylathWorldSculptorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Phylath, World Sculptor"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Elemental), nID,
		_T("4") RED_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(5))
{
	// When Phylath enters, create a 0/1 green Plant creature token for each basic land you control.
	AddEnterTrigger(this, &CPhylathWorldSculptorCard::BeforePlants);

	// Landfall - Whenever a land you control enters, put four +1/+1 counters on target Plant you control.
	CTargeting* pTargeting = AddLandfallTargetTrigger(this, &CPhylathWorldSculptorCard::BeforeCounters, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Plant), false));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CPhylathWorldSculptorCard::BeforePlants(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nBasics = CCardFilter::GetFilter(_T("basic lands"))->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nBasics > 0)
		CTokenCreationModifier(GetGame(), PLANT_C_TOKEN_NAME, PLANT_C_TOKEN_ID, nBasics).ApplyTo(pController);
	return true;
}

bool CPhylathWorldSculptorCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CCardCounterModifier(_T("+1/+1"), 4).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CRelicGolemCard::CRelicGolemCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Relic Golem"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("3"), Power(6), Life(6))
{
	// This creature can't attack or block unless an opponent has eight or more cards in their graveyard. (as Lovestruck Beast)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new NegateCardComparer(new OpponentEightInGraveyardComparer)),
				Power(+0), Life(+0), CreatureKeyword::CantAttack));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new NegateCardComparer(new OpponentEightInGraveyardComparer)),
				Power(+0), Life(+0), CreatureKeyword::CantBlock));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, {T}: Target player mills two cards.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new FalseCardComparer, TRUE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRelicGolemCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRelicGolemCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 2);
	return false;
}

//____________________________________________________________________________
//
CSeaGateColossusCard::CSeaGateColossusCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sea Gate Colossus"), CardType::_ArtifactCreature, CREATURE_TYPE2(Golem, Warrior), nID,
		_T("7"), Power(7), Life(5))
{
	// This spell costs {1} less to cast for each creature in your party. (as Tazri, Beacon of Unity)
	AddCountReductionSpells(this, m_Reductions, 7, _T(""), 1, &CountYourParty);
}

//____________________________________________________________________________
//
CSkyclaveSentinelCard::CSkyclaveSentinelCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Skyclave Sentinel"), CardType::_ArtifactCreature, CREATURE_TYPE(Gargoyle), nID,
		_T("3"), Power(2), Life(3))
	, m_KickerCost(_T("4"))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CSkyclaveSentinelCard::OnZoneChanged))
{
	// Kicker {4}. If this creature was kicked, it enters with two +1/+1 counters on it. (as AEther Figment in Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerCost);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Flying, defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// As long as this creature has a +1/+1 counter on it, it can attack as though it didn't have defender.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 1)),
			Power(+0), Life(+0), CreatureKeyword::DefenderMayAttack));
	AddAbility(cpAbility.GetPointer());
}

void CSkyclaveSentinelCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this)
		PutKickerCounters(this, pFromZone, pToZone, moveType, m_KickerCost, 2);
}

//____________________________________________________________________________
//
CSoaringThoughtThiefCard::CSoaringThoughtThiefCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Soaring Thought-Thief"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(3))
	, m_nTurn(-1)
{
	// Flash, flying
	GetCardKeyword()->AddFlash(FALSE);

	// As long as an opponent has eight or more cards in their graveyard, Rogues you control get +1/+0.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Rogue), false), new OpponentEightInGraveyardComparer),
				Power(+1), Life(+0)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever one or more Rogues you control attack, each opponent mills two cards. (once each turn)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							   CWhenAttackedBlocked::PlayerEventCallback,
							   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSoaringThoughtThiefCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSoaringThoughtThiefCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSoaringThoughtThiefCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	if (!pCreature || !CreatureTypeComparer(CREATURE_TYPE(Rogue), false)(pCreature))
		return false;
	if (m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CSoaringThoughtThiefCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			Mill(GetGame()->GetPlayer(ip), 2);
	return true;
}

//____________________________________________________________________________
//
CStoneworkPackbeastCard::CStoneworkPackbeastCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stonework Packbeast"), CardType::_ArtifactCreature,
		CREATURE_TYPE4(Beast, Cleric, Rogue, Warrior) | CREATURE_TYPE(Wizard), nID,
		_T("2"), Power(2), Life(1))
{
	// Stonework Packbeast is also a Cleric, Rogue, Warrior, and Wizard. (its printed creature types)

	// {2}: Add one mana of any color.
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T("2"), AbilityType::Activated, colors[i]));
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CUmaraMysticCard::CUmaraMysticCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Umara Mystic"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT, Power(1), Life(3))
{
	// Whenever you cast an instant, sorcery, or Wizard spell, this creature gets +2/+0 until end of turn.
	AddInstantSorceryWizardCastTrigger(this, &CUmaraMysticCard::BeforePump, false);
}

bool CUmaraMysticCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
//
CVerazolTheSplitCurrentCard::CVerazolTheSplitCurrentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Verazol, the Split Current"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Serpent), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(0), Life(0))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CVerazolTheSplitCurrentCard::OnZoneChanged))
	, m_nX(0)
{
	// {X}{G}{U}. Verazol enters with a +1/+1 counter on it for each mana spent to cast it.
	// (the main spell can't be cast; a spell with {X} as Worldsoul Colossus remembers X, and it gets X + 2 counters)
	AddPlayableIf(this, GetSpells().GetAt(0), &CVerazolTheSplitCurrentCard::Never);
	{
		counted_ptr<CGenericSpell> cpSpell(
			::CreateObject<CGenericSpell>(this, AbilityType::Creature, GREEN_MANA_TEXT BLUE_MANA_TEXT));
		cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVerazolTheSplitCurrentCard::BeforeResolution));
		AddSpell(cpSpell.GetPointer());
	}
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Whenever you cast a kicked spell, you may remove two +1/+1 counters from Verazol. If you do, copy that spell.
	// Not implemented: the engine can't copy any spell from a triggered ability.
}

bool CVerazolTheSplitCurrentCard::BeforeResolution(CAbilityAction* pAction)
{
	m_nX = GetX(pAction);
	return true;
}

void CVerazolTheSplitCurrentCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;

	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield)
	{
		if (moveType == MoveType::Cast)
			CCardCounterModifier(_T("+1/+1"), m_nX + 2).ApplyTo(this);
		m_nX = 0;
	}
}

//____________________________________________________________________________
//
CYasharnImplacableEarthCard::CYasharnImplacableEarthCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yasharn, Implacable Earth"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elemental, Boar), nID,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
	, m_ForestFilter(_T("a basic Forest card"), _T("basic Forest cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Forest, false)))
	, m_PlainsFilter(_T("a basic Plains card"), _T("basic Plains cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Plains, false)))
{
	// When Yasharn enters, search your library for a basic Forest card and a basic Plains card, reveal those cards, put them
	// into your hand, then shuffle.
	AddEnterTrigger(this, &CYasharnImplacableEarthCard::BeforeSearch);

	// Players can't pay life or sacrifice nonland permanents to cast spells or activate abilities.
	// Not implemented: the engine has no restriction on paying costs.
}

bool CYasharnImplacableEarthCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_ForestFilter);
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_PlainsFilter);
	return true;
}

//____________________________________________________________________________
//
CZagrasThiefOfHeartbeatsCard::CZagrasThiefOfHeartbeatsCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Zagras, Thief of Heartbeats"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("4") BLACK_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// This spell costs {1} less to cast for each creature in your party. (as Tazri, Beacon of Unity)
	AddCountReductionSpells(this, m_Reductions, 4, BLACK_MANA_TEXT RED_MANA_TEXT, 1, &CountYourParty);

	// Flying, deathtouch, haste
	GetCardKeyword()->AddDeathtouch(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Other creatures you control have deathtouch.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))),
				Power(+0), Life(+0)));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Deathtouch);
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a creature you control deals combat damage to a planeswalker, destroy that planeswalker. (as Hooded
	// Blightfang in M21; the planeswalker in nValue1)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlaneswalkerEventCallback,
							   &CWhenDamageDealt::SetPlaneswalkerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CZagrasThiefOfHeartbeatsCard::SetPlaneswalkerContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZagrasThiefOfHeartbeatsCard::BeforeDestroy));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CZagrasThiefOfHeartbeatsCard::SetPlaneswalkerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlaneswalkerCard* pPlaneswalker, Damage damage) const
{
	if (!pFromCard || !pPlaneswalker || !pFromCard->GetCardType().IsCreature())
		return false;
	triggerContext.nValue1 = (DWORD)pPlaneswalker;
	return true;
}

bool CZagrasThiefOfHeartbeatsCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pPlaneswalker = (CCard*)(DWORD)GetTriggerValue1(pAction);
	if (pPlaneswalker && pPlaneswalker->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pPlaneswalker, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CZarethSanTheTricksterCard::CZarethSanTheTricksterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zareth San, the Trickster"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Merfolk, Rogue), nID,
		_T("3") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// {2}{U}{B}, Return an unblocked attacking Rogue you control to its owner's hand: Put this card from your hand onto the
	// battlefield tapped and attacking.
	// Not implemented: a creature can't be put onto the battlefield attacking.

	// Whenever Zareth San deals combat damage to a player, you may put target permanent card from that player's graveyard onto
	// the battlefield under your control. (a permanent card from an opponent's graveyard)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
								 CWhenSelfDamageDealt::PlayerEventCallback,
								 &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(
		new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)));
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZarethSanTheTricksterCard::BeforeReanimate));
	AddAbility(cpAbility.GetPointer());
}

bool CZarethSanTheTricksterCard::BeforeReanimate(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController());
	pModifier.SetToPlayer(pAction->GetController());
	pModifier.ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
