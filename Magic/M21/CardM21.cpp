#include "stdafx.h"
#include "CardM21.h"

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
		DEFINE_CARD(CAnimalSanctuaryCard);
		DEFINE_CARD(CRadiantFountainCard);
		DEFINE_CARD(CBasriKetCard);
		DEFINE_CARD(CBasriDevotedPaladinCard);
		DEFINE_CARD(CGarrukUnleashedCard);
		DEFINE_CARD(CGarrukSavageHeraldCard);
		DEFINE_CARD(CLilianaWakerOfTheDeadCard);
		DEFINE_CARD(CLilianaDeathMageCard);
		DEFINE_CARD(CTeferiMasterOfTimeCard);
		DEFINE_CARD(CTeferiTimelessVoyagerCard);
		DEFINE_CARD(CUginTheSpiritDragonCard);
		DEFINE_CARD(CDemonicEmbraceCard);
		DEFINE_CARD(CDoubleVisionCard);
		DEFINE_CARD(CEnthrallingHoldCard);
		DEFINE_CARD(CGarruksUprisingCard);
		DEFINE_CARD(CGriffinAerieCard);
		DEFINE_CARD(CLightOfPromiseCard);
		DEFINE_CARD(CRousingReadCard);
		DEFINE_CARD(CSanctumOfAllCard);
		DEFINE_CARD(CSanctumOfCalmWatersCard);
		DEFINE_CARD(CSanctumOfFruitfulHarvestCard);
		DEFINE_CARD(CSanctumOfShatteredHeightsCard);
		DEFINE_CARD(CSanctumOfStoneFangsCard);
		DEFINE_CARD(CSanctumOfTranquilLightCard);
		DEFINE_CARD(CTeferisTutelageCard);
		DEFINE_CARD(CBadDealCard);
		DEFINE_CARD(CBasrisAegisCard);
		DEFINE_CARD(CBasrisSolidarityCard);
		DEFINE_CARD(CExperimentalOverloadCard);
		DEFINE_CARD(CHuntersEdgeCard);
		DEFINE_CARD(CLilianasScornCard);
		DEFINE_CARD(CPeerIntoTheAbyssCard);
		DEFINE_CARD(CPestilentHazeCard);
		DEFINE_CARD(CPrimalMightCard);
		DEFINE_CARD(CReadTheTidesCard);
		DEFINE_CARD(CRiseAgainCard);
		DEFINE_CARD(CSanguineIndulgenceCard);
		DEFINE_CARD(CSecureTheSceneCard);
		DEFINE_CARD(CSeeTheTruthCard);
		DEFINE_CARD(CTrackDownCard);
		DEFINE_CARD(CTraitorousGreedCard);
		DEFINE_CARD(CTransmogrifyCard);
		DEFINE_CARD(CVolcanicSalvoCard);
		DEFINE_CARD(CAlchemistsGiftCard);
		DEFINE_CARD(CAngelicAscensionCard);
		DEFINE_CARD(CDiscontinuityCard);
		DEFINE_CARD(CEliminateCard);
		DEFINE_CARD(CFinishingBlowCard);
		DEFINE_CARD(CFranticInventoryCard);
		DEFINE_CARD(CFungalRebirthCard);
		DEFINE_CARD(CGoblinWizardryCard);
		DEFINE_CARD(CInvigoratingSurgeCard);
		DEFINE_CARD(CLoftyDenialCard);
		DEFINE_CARD(CMiscastCard);
		DEFINE_CARD(CRainOfRevelationCard);
		DEFINE_CARD(CRookieMistakeCard);
		DEFINE_CARD(CRunAfoulCard);
		DEFINE_CARD(CSoulSearCard);
		DEFINE_CARD(CSwiftResponseCard);
		DEFINE_CARD(CUnleashFuryCard);
		DEFINE_CARD(CVillageRitesCard);
		DEFINE_CARD(CAdherentOfHopeCard);
		DEFINE_CARD(CAlpineWatchdogCard);
		DEFINE_CARD(CAnointedChoristerCard);
		DEFINE_CARD(CAvenGagglemasterCard);
		DEFINE_CARD(CBasrisAcolyteCard);
		DEFINE_CARD(CBasrisLieutenantCard);
		DEFINE_CARD(CCelestialEnforcerCard);
		DEFINE_CARD(CDaybreakChargerCard);
		DEFINE_CARD(CFalconerAdeptCard);
		DEFINE_CARD(CGaleSwooperCard);
		DEFINE_CARD(CMangaraTheDiplomatCard);
		DEFINE_CARD(CPackLeaderCard);
		DEFINE_CARD(CRambunctiousMuttCard);
		DEFINE_CARD(CSeasonedHallowbladeCard);
		DEFINE_CARD(CSelflessSaviorCard);
		DEFINE_CARD(CSiegeStrikerCard);
		DEFINE_CARD(CSigiledContenderCard);
		DEFINE_CARD(CSpeakerOfTheHeavensCard);
		DEFINE_CARD(CStaunchShieldmateCard);
		DEFINE_CARD(CTemperedVeteranCard);
		DEFINE_CARD(CValorousSteedCard);
		DEFINE_CARD(CWardedBattlementsCard);
		DEFINE_CARD(CBurlfistOakCard);
		DEFINE_CARD(CCanopyStalkerCard);
		DEFINE_CARD(CDrowsingTyrannodonCard);
		DEFINE_CARD(CElderGargarothCard);
		DEFINE_CARD(CFelineSovereignCard);
		DEFINE_CARD(CGarruksGorehornCard);
		DEFINE_CARD(CGarruksHarbingerCard);
		DEFINE_CARD(CGarruksWarsteedCard);
		DEFINE_CARD(CGnarledSageCard);
		DEFINE_CARD(CJolraelMwonvuliRecluseCard);
		DEFINE_CARD(CLlanowarVisionaryCard);
		DEFINE_CARD(COrneryDilophosaurCard);
		DEFINE_CARD(CPredatoryWurmCard);
		DEFINE_CARD(CPridemalkinCard);
		DEFINE_CARD(CSabertoothMaulerCard);
		DEFINE_CARD(CSkywaySniperCard);
		DEFINE_CARD(CSporewebWeaverCard);
		DEFINE_CARD(CTrufflesnoutCard);
		DEFINE_CARD(CWardenOfTheWoodsCard);
		DEFINE_CARD(CWildwoodPatrolCard);
		DEFINE_CARD(CWildwoodScourgeCard);
		DEFINE_CARD(CBoltHoundCard);
		DEFINE_CARD(CBonePitBruteCard);
		DEFINE_CARD(CBrashTaunterCard);
		DEFINE_CARD(CChandrasFiremawCard);
		DEFINE_CARD(CChandrasIncineratorCard);
		DEFINE_CARD(CChandrasMagmuttCard);
		DEFINE_CARD(CChandrasPyrelingCard);
		DEFINE_CARD(CGadrakTheCrownScourgeCard);
		DEFINE_CARD(CHavocJesterCard);
		DEFINE_CARD(CHeartfireImmolatorCard);
		DEFINE_CARD(CHellkitePunisherCard);
		DEFINE_CARD(CHobblefiendCard);
		DEFINE_CARD(CIgneousCurCard);
		DEFINE_CARD(CKeralKeepDisciplesCard);
		DEFINE_CARD(CKineticAugurCard);
		DEFINE_CARD(CStormCallerCard);
		DEFINE_CARD(CSubiraTulzidiCaravannerCard);
		DEFINE_CARD(CTerrorOfThePeaksCard);
		DEFINE_CARD(CArchfiendsVesselCard);
		DEFINE_CARD(CBloodGluttonCard);
		DEFINE_CARD(CCagedZombieCard);
		DEFINE_CARD(CCarrionGrubCard);
		DEFINE_CARD(CCryptLurkerCard);
		DEFINE_CARD(CGloomSowerCard);
		DEFINE_CARD(CGoremandCard);
		DEFINE_CARD(CHoodedBlightfangCard);
		DEFINE_CARD(CKaervekTheSpitefulCard);
		DEFINE_CARD(CLilianasDevoteeCard);
		DEFINE_CARD(CLilianasScroungerCard);
		DEFINE_CARD(CLilianasStandardBearerCard);
		DEFINE_CARD(CLilianasStewardCard);
		DEFINE_CARD(CMaskedBlackguardCard);
		DEFINE_CARD(CSilversmoteGhoulCard);
		DEFINE_CARD(CSpiritOfMalevolenceCard);
		DEFINE_CARD(CThievesGuildEnforcerCard);
		DEFINE_CARD(CVitoThornOfTheDuskRoseCard);
		DEFINE_CARD(CBarrinTolarianArchmageCard);
		DEFINE_CARD(CGhostlyPilfererCard);
		DEFINE_CARD(CHistorianOfZhalfirCard);
		DEFINE_CARD(CKeenGlidemasterCard);
		DEFINE_CARD(CLibraryLarcenistCard);
		DEFINE_CARD(CMistralSingerCard);
		DEFINE_CARD(CMysticSkyfishCard);
		DEFINE_CARD(CPursuedWhaleCard);
		DEFINE_CARD(CRoamingGhostlightCard);
		DEFINE_CARD(CShacklegeistCard);
		DEFINE_CARD(CShipwreckDowserCard);
		DEFINE_CARD(CSpinedMegalodonCard);
		DEFINE_CARD(CStormwingEntityCard);
		DEFINE_CARD(CTeferisProtegeCard);
		DEFINE_CARD(CTeferisWavecasterCard);
		DEFINE_CARD(CTideSkimmerCard);
		DEFINE_CARD(CTolarianKrakenCard);
		DEFINE_CARD(CTomeAnimaCard);
		DEFINE_CARD(CWakerOfWavesCard);
		DEFINE_CARD(CAlpineHoundmasterCard);
		DEFINE_CARD(CChromeReplicatorCard);
		DEFINE_CARD(CConclaveMentorCard);
		DEFINE_CARD(CDireFleetWarmongerCard);
		DEFINE_CARD(CForgottenSentinelCard);
		DEFINE_CARD(CIndulgingPatricianCard);
		DEFINE_CARD(CLeafkinAvengerCard);
		DEFINE_CARD(CNiambiEsteemedSpeakerCard);
		DEFINE_CARD(CObsessiveStitcherCard);
		DEFINE_CARD(CRadhaHeartOfKeldCard);
		DEFINE_CARD(CRinAndSeriInseparableCard);
		DEFINE_CARD(CSparkhunterMasticoreCard);
		DEFINE_CARD(CTwinbladeAssassinsCard);
		DEFINE_CARD(CWatcherOfTheSpheresCard);
		DEFINE_CARD(CChromaticOrreryCard);
		DEFINE_CARD(CMaleficScytheCard);
		DEFINE_CARD(CMazemindTomeCard);
		DEFINE_CARD(CWitchsCauldronCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
CAnimalSanctuaryCard::CAnimalSanctuaryCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Animal Sanctuary"), nID)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {2}, {T}: Put a +1/+1 counter on target Bird, Cat, Dog, Goat, Ox, or Snake.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"),
			new OrCardComparer(
				new OrCardComparer(
					new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Bird), false),
						new CreatureTypeComparer(CREATURE_TYPE(Cat), false)),
					new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Dog), false),
						new CreatureTypeComparer(CREATURE_TYPE(Goat), false))),
				new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Ox), false),
					new CreatureTypeComparer(CREATURE_TYPE(Snake), false))),
			FALSE));

	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CRadiantFountainCard::CRadiantFountainCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Radiant Fountain"), nID)
{
	// When this land enters, you gain 2 life.
	AddEnterTrigger(this, &CRadiantFountainCard::BeforeGainLife);

	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));
}

bool CRadiantFountainCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBasriKetCard::CBasriKetCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Basri Ket"), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, PlaneswalkerType::Basri, 3)
{
	// +1: Put a +1/+1 counter on up to one target creature. It gains indestructible until end of turn.
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, +1, new AnyCreatureComparer, FALSE,
		Characteristic::Positive, &CBasriKetCard::BeforeCounter);
	pAbility->GetTargeting()->SetSubjectCount(0, 1);

	// -2: Whenever one or more nontoken creatures attack this turn, create that many 1/1 white Soldier creature tokens
	// that are tapped and attacking.
	// Partial: the tokens are tapped but not attacking (a token can't enter the battlefield attacking).
	AddLoyaltyAbility(this, -2, _T("-2: Whenever one or more nontoken creatures attack this turn, create that many 1/1 white Soldier creature tokens that are tapped and attacking. Activates"),
		&CBasriKetCard::BeforeEffect);

	// -6: You get an emblem with "At the beginning of combat on your turn, create a 1/1 white Soldier creature token,
	// then put a +1/+1 counter on each creature you control."
	AddEmblemLoyaltyAbility(this, -6, _T("Basri Ket Emblem"), 61165,
		_T("-6: You get an emblem with \"At the beginning of combat on your turn, create a 1/1 white Soldier creature token, then put a +1/+1 counter on each creature you control.\" Activates"));
}

bool CBasriKetCard::BeforeCounter(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(cards.GetAt(i));
		GainCardKeyword(cards.GetAt(i), CardKeyword::Indestructible);
	}
	return false;
}

bool CBasriKetCard::BeforeEffect(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Basri Ket Effect"), 61166, 1, FALSE, ZoneId::_Effects).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBasriDevotedPaladinCard::CBasriDevotedPaladinCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Basri, Devoted Paladin"), nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, PlaneswalkerType::Basri, 4)
{
	// +1: Put a +1/+1 counter on up to one target creature. It gains vigilance until end of turn.
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, +1, new AnyCreatureComparer, FALSE,
		Characteristic::Positive, &CBasriDevotedPaladinCard::BeforeCounter);
	pAbility->GetTargeting()->SetSubjectCount(0, 1);

	// -1: Whenever a creature attacks this turn, put a +1/+1 counter on it.
	AddLoyaltyAbility(this, -1, _T("-1: Whenever a creature attacks this turn, put a +1/+1 counter on it. Activates"),
		&CBasriDevotedPaladinCard::BeforeEffect);

	// -6: Creatures you control get +2/+2 and gain flying until end of turn.
	AddLoyaltyAbility(this, -6, _T("-6: Creatures you control get +2/+2 and gain flying until end of turn. Activates"),
		&CBasriDevotedPaladinCard::BeforePump);
}

bool CBasriDevotedPaladinCard::BeforeCounter(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(cards.GetAt(i));
		PumpCreature(cards.GetAt(i), 0, 0, CreatureKeyword::Vigilance);
	}
	return false;
}

bool CBasriDevotedPaladinCard::BeforeEffect(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Basri, Devoted Paladin Effect"), 61167, 1, FALSE, ZoneId::_Effects).ApplyTo(pAction->GetController());
	return true;
}

bool CBasriDevotedPaladinCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 2, 2, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CGarrukUnleashedCard::CGarrukUnleashedCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Garruk, Unleashed"), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, PlaneswalkerType::Garruk, 4)
{
	// +1: Up to one target creature gets +3/+3 and gains trample until end of turn.
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, +1, new AnyCreatureComparer, FALSE,
		Characteristic::Positive, &CGarrukUnleashedCard::BeforePump);
	pAbility->GetTargeting()->SetSubjectCount(0, 1);

	// -2: Create a 3/3 green Beast creature token. Then if an opponent controls more creatures than you, put a loyalty
	// counter on Garruk.
	AddLoyaltyAbility(this, -2, _T("-2: Create a 3/3 green Beast creature token. Then if an opponent controls more creatures than you, put a loyalty counter on Garruk. Activates"),
		&CGarrukUnleashedCard::BeforeBeast);

	// -7: You get an emblem with "At the beginning of your end step, you may search your library for a creature card,
	// put it onto the battlefield, then shuffle."
	AddEmblemLoyaltyAbility(this, -7, _T("Garruk, Unleashed Emblem"), 61168,
		_T("-7: You get an emblem with \"At the beginning of your end step, you may search your library for a creature card, put it onto the battlefield, then shuffle.\" Activates"));
}

bool CGarrukUnleashedCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		PumpCreature(cards.GetAt(i), 3, 3, CreatureKeyword::Trample);
	return false;
}

bool CGarrukUnleashedCard::BeforeBeast(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CTokenCreationModifier(GetGame(), BEAST_O_TOKEN_NAME, BEAST_O_TOKEN_ID, 1).ApplyTo(pController);

	int nMine = CountCreatures(GetGame(), pController);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pController && CountCreatures(GetGame(), pPlayer) > nMine)
		{
			if (GetZoneId() == ZoneId::Battlefield)
				CCardCounterModifier(LOYALTY_COUNTER, +1).ApplyTo(this);
			break;
		}
	}
	return true;
}

//____________________________________________________________________________
//
CGarrukSavageHeraldCard::CGarrukSavageHeraldCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Garruk, Savage Herald"), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, PlaneswalkerType::Garruk, 5)
{
	// +1: Reveal the top card of your library. If it's a creature card, put it into your hand. Otherwise, put it on the
	// bottom of your library.
	AddLoyaltyAbility(this, +1, _T("+1: Reveal the top card of your library. If it's a creature card, put it into your hand. Otherwise, put it on the bottom of your library. Activates"),
		&CGarrukSavageHeraldCard::BeforeReveal);

	// -2: Target creature you control deals damage equal to its power to another target creature.
	{
		counted_ptr<CActivatedAbility<CDoubleTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDoubleTargetSpell>>(this,
				_T(""),
				new AnyCreatureComparer, false,
				new AnyCreatureComparer, false, _T(""), TRUE));

		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -2);
		cpAbility->GetTargeting1()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGarrukSavageHeraldCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}

	// -7: Until end of turn, creatures you control gain "You may have this creature assign its combat damage as though it
	// weren't blocked." (as Thorn Elemental)
	AddLoyaltyAbility(this, -7, _T("-7: Until end of turn, creatures you control gain \"You may have this creature assign its combat damage as though it weren't blocked.\" Activates"),
		&CGarrukSavageHeraldCard::BeforeUnblocked);
}

bool CGarrukSavageHeraldCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
	CString strPlayer = pController->GetPlayerName();
	CString strCard = pCard->GetCardName(TRUE);
	GetGame()->Log(_T("%s reveals %s"), (LPCTSTR)strPlayer, (LPCTSTR)strCard);
	if (pCard->GetCardType().IsCreature())
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	else
	{
		CCountedCardContainer cards;
		cards.AddCard(pCard, CardPlacement::Top);
		pLibrary->ReorderCards(cards, CardPlacement::Bottom);
	}
	return true;
}

bool CGarrukSavageHeraldCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pSource;
	CCard* pTarget;
	GetDoubleTargets(pAction, pSource, pTarget);

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pSource);
	if (pCreature && pTarget && pSource != pTarget)
		DealDamageToCreature(pSource, pTarget, pCreature->GetPower());
	return false;
}

bool CGarrukSavageHeraldCard::BeforeUnblocked(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature)
			pCreature->GetCreatureKeyword()->AddCanAssignDamageToPlayer(TRUE);
	}
	return true;
}

//____________________________________________________________________________
//
CLilianaWakerOfTheDeadCard::CLilianaWakerOfTheDeadCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Liliana, Waker of the Dead"), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, PlaneswalkerType::Liliana, 4)
{
	// +1: Each player discards a card. Each opponent who can't loses 3 life.
	AddLoyaltyAbility(this, +1, _T("+1: Each player discards a card. Each opponent who can't loses 3 life. Activates"),
		&CLilianaWakerOfTheDeadCard::BeforeDiscard);

	// -3: Target creature gets -X/-X until end of turn, where X is the number of cards in your graveyard.
	AddTargetLoyaltyAbility(this, -3, new AnyCreatureComparer, FALSE, Characteristic::Negative,
		&CLilianaWakerOfTheDeadCard::BeforeShrink);

	// -7: You get an emblem with "At the beginning of combat on your turn, put target creature card from a graveyard onto
	// the battlefield under your control. It gains haste."
	AddEmblemLoyaltyAbility(this, -7, _T("Liliana, Waker of the Dead Emblem"), 61169,
		_T("-7: You get an emblem with \"At the beginning of combat on your turn, put target creature card from a graveyard onto the battlefield under your control. It gains haste.\" Activates"));
}

bool CLilianaWakerOfTheDeadCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer->GetZoneById(ZoneId::Hand)->GetSize() > 0)
			DiscardCards(GetGame(), pPlayer, 1);
		else if (pPlayer != pController)
			LoseLife(this, pPlayer, 3);
	}
	return true;
}

bool CLilianaWakerOfTheDeadCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	int nX = pAction->GetController()->GetZoneById(ZoneId::Graveyard)->GetSize();
	if (pCard && nX > 0)
		PumpCreature(pCard, -nX, -nX);
	return false;
}

//____________________________________________________________________________
//
CLilianaDeathMageCard::CLilianaDeathMageCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Liliana, Death Mage"), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, PlaneswalkerType::Liliana, 4)
{
	// +1: Return up to one target creature card from your graveyard to your hand.
	{
		counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this,
				_T(""),
				new AnyCreatureComparer,
				ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others));

		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), +1);
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetSubjectCount(0, 1);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		AddAbility(cpAbility.GetPointer());
	}

	// -3: Destroy target creature. Its controller loses 2 life.
	AddTargetLoyaltyAbility(this, -3, new AnyCreatureComparer, FALSE, Characteristic::Negative,
		&CLilianaDeathMageCard::BeforeDestroy);

	// -7: Target opponent loses 2 life for each creature card in their graveyard.
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, -7, FALSE_CARD_COMPARER, TRUE,
		Characteristic::Negative, &CLilianaDeathMageCard::BeforeLoseLife);
	pAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CLilianaDeathMageCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
	{
		CPlayer* pPlayer = pCard->GetController();
		DestroyPermanent(pCard, pAction->GetController());
		LoseLife(this, pPlayer, 2);
	}
	return false;
}

bool CLilianaDeathMageCard::BeforeLoseLife(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		LoseLife(this, pPlayer, 2 * CountCreatureCardsInGraveyard(pPlayer));
	return false;
}

//____________________________________________________________________________
//
CTeferiMasterOfTimeCard::CTeferiMasterOfTimeCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Teferi, Master of Time"), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, PlaneswalkerType::Teferi, 3)
{
	// +1: Draw a card, then discard a card.
	AddLoyaltyAbility(this, +1, _T("+1: Draw a card, then discard a card. Activates"),
		&CTeferiMasterOfTimeCard::BeforeLoot);

	// -3: Target creature you don't control phases out. (Treat it and anything attached to it as though they don't exist
	// until its controller's next turn.)
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, -3, new AnyCreatureComparer, FALSE,
		Characteristic::Negative, &CTeferiMasterOfTimeCard::BeforePhaseOut);
	pAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();

	// -10: Take two extra turns after this one.
	// Note: if activated during an opponent's turn, the extra turns come after your next turn.
	AddLoyaltyAbility(this, -10, _T("-10: Take two extra turns after this one. Activates"),
		&CTeferiMasterOfTimeCard::BeforeExtraTurns);

	// You may activate loyalty abilities of Teferi on any player's turn any time you could cast an instant.
	// CPlaneswalkerCard::AddAbility makes every ability sorcery-speed: they become normal activated abilities again (the
	// "once each turn" limit of CPlaneswalkerTrait is kept, and it's reset at every cleanup step).
	for (int i = 0; i < GetAbilityCount(); ++i)
		GetAbility(i)->SetAbilityType(AbilityType::Activated);
}

bool CTeferiMasterOfTimeCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

bool CTeferiMasterOfTimeCard::BeforePhaseOut(CAbilityAction* pAction)
{
	PhaseOut(GetTargetCreature(pAction), TRUE);
	return false;
}

bool CTeferiMasterOfTimeCard::BeforeExtraTurns(CAbilityAction* pAction)
{
	CPlayerEffectModifier(PlayerEffectType::TimeWalk, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTeferiTimelessVoyagerCard::CTeferiTimelessVoyagerCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Teferi, Timeless Voyager"), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, PlaneswalkerType::Teferi, 4)
{
	// +1: Draw a card.
	AddLoyaltyAbility(this, +1, _T("+1: Draw a card. Activates"), &CTeferiTimelessVoyagerCard::BeforeDraw);

	// -3: Put target creature on top of its owner's library.
	AddTargetLoyaltyAbility(this, -3, new AnyCreatureComparer, FALSE, Characteristic::Negative,
		&CTeferiTimelessVoyagerCard::BeforeTuck);

	// -8: Each creature target opponent controls phases out. Until the end of your next turn, they can't phase in.
	// The creatures phase out without the phase flag, which is added at the beginning of your next upkeep: they skip the
	// opponent's next untap step and phase in during the following one.
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, -8, FALSE_CARD_COMPARER, TRUE,
		Characteristic::Negative, &CTeferiTimelessVoyagerCard::BeforePhaseOut);
	pAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CTeferiTimelessVoyagerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CTeferiTimelessVoyagerCard::BeforeTuck(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

bool CTeferiTimelessVoyagerCard::BeforePhaseOut(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pOpponent, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		PhaseOut(pCard, FALSE);
		if (pCard->GetZoneId() != ZoneId::_PhasedOut)
			continue;

		CCardFlagModifier* pFlagModifier = new CCardFlagModifier();
		pFlagModifier->GetModifier().SetToAdd(CardFlag::PhaseFlag);
		pFlagModifier->GetModifier().SetOneTurnOnly(FALSE);
		pFlagModifier->GetModifier().SetAdditionData(pCard->GetInstanceID());

		CScheduledCardModifier pSchedule = CScheduledCardModifier(GetGame(), pFlagModifier,
			TurnNumberDelta(-1), NodeId::UpkeepStep, false, CScheduledCardModifier::Operation::ApplyToLater,
			CScheduledCardModifier::DeltaOption::CustomPlayerTurn, pAction->GetController());
		pSchedule.ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CUginTheSpiritDragonCard::CUginTheSpiritDragonCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Ugin, the Spirit Dragon"), nID,
		_T("8"), PlaneswalkerType::Ugin, 7)
	, m_PermanentFilter(_T("a permanent card"), _T("permanent cards"),
		new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)))
{
	// +2: Ugin deals 3 damage to any target.
	AddTargetLoyaltyAbility(this, +2, NewCreatureOrPlaneswalkerComparer(), TRUE, Characteristic::Negative,
		&CUginTheSpiritDragonCard::BeforeDamage);

	// -X: Exile each permanent with mana value X or less that's one or more colors.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("")));

		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), SpecialNumber::AnyNegative);
		cpAbility->SetAbilityText(_T("-X: Exile each permanent with mana value X or less that's one or more colors. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUginTheSpiritDragonCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// -10: You gain 7 life, draw seven cards, then put up to seven permanent cards from your hand onto the battlefield.
	AddLoyaltyAbility(this, -10, _T("-10: You gain 7 life, draw seven cards, then put up to seven permanent cards from your hand onto the battlefield. Activates"),
		&CUginTheSpiritDragonCard::BeforeUltimate);
}

bool CUginTheSpiritDragonCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 3);
	return false;
}

bool CUginTheSpiritDragonCard::BeforeExile(CAbilityAction* pAction)
{
	int nX = -pAction->GetCostConfigEntry().GetExtraValue();

	CCountedCardContainer cards;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if ((pCard->GetCardType() & CardType::_ColorMask).Any() && (int)pCard->GetConvertedManaCost() <= nX)
				cards.AddCard(pCard, CardPlacement::Top);
		}
	}

	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController());
	for (int i = 0; i < cards.GetSize(); ++i)
		pModifier.ApplyTo(cards.GetAt(i));
	return true;
}

bool CUginTheSpiritDragonCard::BeforeUltimate(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	GainLife(this, pController, 7);
	DrawCards(GetGame(), pController, 7);

	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Hand, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(7),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::PrimaryPlayer,
		&m_PermanentFilter,
		ZoneId::Battlefield,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CDemonicEmbraceCard::CDemonicEmbraceCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Demonic Embrace"), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT,
		Power(+3), Life(+1), CreatureKeyword::Flying)
{
	// Enchanted creature gets +3/+1, has flying, and is a Demon in addition to its other types.
	// Partial: the creature doesn't become a Demon (as Dub in Dominaria)

	// You may cast this card from your graveyard by paying 3 life and discarding a card in addition to paying its other
	// costs. (a second enchant spell, only from the graveyard, as Oathsworn Vampire)
	counted_ptr<CChgPwrTghAttrEnchant> cpSpell(
		::CreateObject<CChgPwrTghAttrEnchant>(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT,
			Power(+3), Life(+1), CreatureKeyword::Flying));

	cpSpell->SetGraveyardOnly();
	cpSpell->SetMainSpell(FALSE);
	cpSpell->AddPayLifeDeltaCost(Life(-3));
	cpSpell->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CDoubleVisionCard::CDoubleVisionCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Double Vision"), CardType::GlobalEnchantment, nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_nTurn(-1)
	, m_nSpells(0)
{
	// Whenever you cast your first instant or sorcery spell each turn, copy that spell. You may choose new targets for
	// the copy. (as Cloven Casting in Alara Reborn)
	typedef
		TTriggeredAbility< CTriggeredCopyCastAbility1, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDoubleVisionCard::SetTriggerContext));
	AddAbility(cpAbility.GetPointer());
}

bool CDoubleVisionCard::SetTriggerContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard) const
{
	// Only the first instant or sorcery spell of the turn
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nSpells = 0;
	}
	if (++m_nSpells != 1)
		return false;

	triggerContext.m_pCard = pCard;
	triggerContext.m_pStackAction = NULL;

	const CStack& stack = m_pGame->GetStack();
	for (int l = 0; l < stack.GetStackSize(); ++l)
	{
		CStackAbilityAction* pStackAction = const_cast<CStackAbilityAction*>(stack.GetStackAction(l).GetPointer());
		if (pStackAction->IsSpell() && pStackAction->GetAbility()->GetCard() == pCard)
		{
			triggerContext.m_pStackAction = pStackAction;
			break;
		}
	}

	return triggerContext.m_pStackAction != NULL;
}

//____________________________________________________________________________
//
CEnthrallingHoldCard::CEnthrallingHoldCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Enthralling Hold"), CardType::EnchantCreature, nID)
{
	// Enchant creature. You can't choose an untapped creature as this spell's target as you cast it.
	// You control enchanted creature. (as Control Magic)
	counted_ptr<CControlEnchant> cpSpell(
		::CreateObject<CControlEnchant>(this,
			_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT,
			new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new TappedComparer)));

	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CGarruksUprisingCard::CGarruksUprisingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Garruk's Uprising"), CardType::GlobalEnchantment, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, if you control a creature with power 4 or greater, draw a card.
	AddEnterIfTrigger(this, &CGarruksUprisingCard::SetEnterContext, &CGarruksUprisingCard::BeforeDraw);

	// Creatures you control have trample.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+0), Life(+0), CreatureKeyword::Trample));

		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a creature you control with power 4 or greater enters, draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::greater_equal<int>>(4)));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGarruksUprisingCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGarruksUprisingCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature->GetPower() >= 4)
			return true;
	}
	return false;
}

bool CGarruksUprisingCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGriffinAerieCard::CGriffinAerieCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Griffin Aerie"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of your end step, if you gained 3 or more life this turn, create a 2/2 white Griffin creature token
	// with flying.
	AddStepTrigger(this, NodeId::EndStep, false, &CGriffinAerieCard::SetTriggerContext, &CGriffinAerieCard::BeforeToken);
}

bool CGriffinAerieCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->GetLifeGainThisTurn() >= Life(3);
}

bool CGriffinAerieCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Griffin"), 2929, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLightOfPromiseCard::CLightOfPromiseCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Light of Promise"), nID,
		_T("2") WHITE_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::Null)
{
	// Enchanted creature has "Whenever you gain life, put that many +1/+1 counters on this creature." (the trigger is the
	// Aura's, as Curious Obsession; "you" is the controller of the enchanted creature; the life gained in nValue1)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLightOfPromiseCard::SetLifeContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CLightOfPromiseCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CLightOfPromiseCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	CCard* pCreature = GetEnchantedOn();
	if (GetZoneId() != ZoneId::Battlefield || !pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (pPlayer != pCreature->GetController() || nToLife <= nFromLife)
		return false;

	triggerContext.nValue1 = (DWORD)GET_INTEGER(nToLife - nFromLife);
	return true;
}

bool CLightOfPromiseCard::BeforeCounters(TriggeredAbility::TriggeredActionType* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	int nCount = (int)pAction->GetTriggerContext().nValue1;
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield && nCount > 0)
		CCardCounterModifier(_T("+1/+1"), nCount).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CRousingReadCard::CRousingReadCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Rousing Read"), nID,
		_T("2") BLUE_MANA_TEXT,
		Power(+1), Life(+1), CreatureKeyword::Flying)
{
	// When this Aura enters, draw two cards, then discard a card. (as Setessan Training)
	AddEnterTrigger(this, &CRousingReadCard::BeforeLoot);
}

bool CRousingReadCard::BeforeLoot(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSanctumOfAllCard::CSanctumOfAllCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sanctum of All"), CardType::GlobalEnchantment | CardType::Legendary | CardType::Shrine, nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_ShrineFilter(_T("a Shrine card"), _T("Shrine cards"), new CardTypeComparer(CardType::Shrine, false))
{
	// At the beginning of your upkeep, you may search your library and/or graveyard for a Shrine card and put it onto the
	// battlefield. If you search your library this way, shuffle.
	// Note: first the graveyard; if no card is chosen there, the library.
	AddStepTrigger<CSanctumOfAllCard>(this, NodeId::UpkeepStep, true, NULL, &CSanctumOfAllCard::BeforeSearch);

	// If a triggered ability of another Shrine you control triggers while you control six or more Shrines, that ability
	// triggers an additional time.
	// Not implemented: the engine can't make an ability trigger an additional time.
}

bool CSanctumOfAllCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nBefore = pGraveyard->GetSize();
	if (m_ShrineFilter.CountIncluded(pGraveyard->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_ShrineFilter, ZoneId::Battlefield, MoveType::Others);
	if (pGraveyard->GetSize() < nBefore)
		return true;

	SearchToBattlefield(GetGame(), pController, 1, &m_ShrineFilter, FALSE);
	return true;
}

//____________________________________________________________________________
//
CSanctumOfCalmWatersCard::CSanctumOfCalmWatersCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sanctum of Calm Waters"), CardType::GlobalEnchantment | CardType::Legendary | CardType::Shrine, nID,
		_T("3") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of your first main phase, you may draw X cards, where X is the number of Shrines you control. If
	// you do, discard a card.
	AddStepTrigger(this, NodeId::MainPhaseStep, true, &CSanctumOfCalmWatersCard::SetTriggerContext, &CSanctumOfCalmWatersCard::BeforeDraw);
}

bool CSanctumOfCalmWatersCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->IsFirstMainPhase();
}

bool CSanctumOfCalmWatersCard::BeforeDraw(CAbilityAction* pAction)
{
	int nX = CountShrines(pAction->GetController());
	if (nX > 0)
	{
		DrawCards(GetGame(), pAction->GetController(), nX);
		DiscardCards(GetGame(), pAction->GetController(), 1);
	}
	return true;
}

//____________________________________________________________________________
//
CSanctumOfFruitfulHarvestCard::CSanctumOfFruitfulHarvestCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sanctum of Fruitful Harvest"), CardType::GlobalEnchantment | CardType::Legendary | CardType::Shrine, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_ColorSelection(pGame, CSelectionSupport::SelectionCallback(this, &CSanctumOfFruitfulHarvestCard::OnColorSelected))
{
	// At the beginning of your first main phase, add X mana of any one color, where X is the number of Shrines you
	// control.
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CSanctumOfFruitfulHarvestCard::SetTriggerContext, &CSanctumOfFruitfulHarvestCard::BeforeMana);
}

bool CSanctumOfFruitfulHarvestCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->IsFirstMainPhase();
}

bool CSanctumOfFruitfulHarvestCard::BeforeMana(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = CountShrines(pController);
	if (nX <= 0)
		return true;

	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	LPCTSTR names[] = { _T("white"), _T("blue"), _T("black"), _T("red"), _T("green") };

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 5; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText.Format(_T("Add %d %s mana"), nX, names[i]);
		entries.push_back(entry);
	}
	m_ColorSelection.AddSelectionRequest(entries, 1, 1, NULL, pController, (DWORD)nX);
	return true;
}

void CSanctumOfFruitfulHarvestCard::OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	int nX = (int)dwContext1;

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		CString strMana;
		for (int i = 0; i < nX; ++i)
			strMana += colors[(int)it->dwContext];
		CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool((LPCTSTR)strMana)).ApplyTo(pSelectionPlayer);
		break;
	}
}

//____________________________________________________________________________
//
CSanctumOfShatteredHeightsCard::CSanctumOfShatteredHeightsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sanctum of Shattered Heights"), CardType::GlobalEnchantment | CardType::Legendary | CardType::Shrine, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_DiscardFilter(_T("a land card or Shrine card"), _T("land cards or Shrine cards"),
		new OrCardComparer(new CardTypeComparer(CardType::_Land, false), new CardTypeComparer(CardType::Shrine, false)))
{
	// {1}, Discard a land card or Shrine card: Sanctum of Shattered Heights deals X damage to target creature or
	// planeswalker, where X is the number of Shrines you control.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"),
			NewCreatureOrPlaneswalkerComparer(), FALSE));

	cpAbility->GetCost().AddDiscardCardCost(1, &m_DiscardFilter);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSanctumOfShatteredHeightsCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CSanctumOfShatteredHeightsCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = CountShrines(pAction->GetController());
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		DealDamageToCreatureOrPlaneswalker(this, pCard, nX);
	return false;
}

//____________________________________________________________________________
//
CSanctumOfStoneFangsCard::CSanctumOfStoneFangsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sanctum of Stone Fangs"), CardType::GlobalEnchantment | CardType::Legendary | CardType::Shrine, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of your first main phase, each opponent loses X life and you gain X life, where X is the number of
	// Shrines you control.
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CSanctumOfStoneFangsCard::SetTriggerContext, &CSanctumOfStoneFangsCard::BeforeDrain);
}

bool CSanctumOfStoneFangsCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->IsFirstMainPhase();
}

bool CSanctumOfStoneFangsCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = CountShrines(pController);
	if (nX <= 0)
		return true;

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			LoseLife(this, GetGame()->GetPlayer(ip), nX);
	GainLife(this, pController, nX);
	return true;
}

//____________________________________________________________________________
//
CSanctumOfTranquilLightCard::CSanctumOfTranquilLightCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sanctum of Tranquil Light"), CardType::GlobalEnchantment | CardType::Legendary | CardType::Shrine, nID,
		WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// {5}{W}: Tap target creature. This ability costs {1} less to activate for each Shrine you control.
	// One version of the ability for each reduction (as Ghalta); only the one that matches the number of Shrines can be
	// activated.
	AddPlayableIf(this, AddTapAbility(_T("5") WHITE_MANA_TEXT), &CSanctumOfTranquilLightCard::CanReduce0);
	AddPlayableIf(this, AddTapAbility(_T("4") WHITE_MANA_TEXT), &CSanctumOfTranquilLightCard::CanReduce1);
	AddPlayableIf(this, AddTapAbility(_T("3") WHITE_MANA_TEXT), &CSanctumOfTranquilLightCard::CanReduce2);
	AddPlayableIf(this, AddTapAbility(_T("2") WHITE_MANA_TEXT), &CSanctumOfTranquilLightCard::CanReduce3);
	AddPlayableIf(this, AddTapAbility(_T("1") WHITE_MANA_TEXT), &CSanctumOfTranquilLightCard::CanReduce4);
	AddPlayableIf(this, AddTapAbility(WHITE_MANA_TEXT), &CSanctumOfTranquilLightCard::CanReduce5);
}

CAbility* CSanctumOfTranquilLightCard::AddTapAbility(LPCTSTR strCost)
{
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, strCost,
			new AnyCreatureComparer, FALSE));

	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(TRUE));
	AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

BOOL CSanctumOfTranquilLightCard::CanReduce0(BOOL bIncludeTricks) { return CountShrines(GetController()) == 0; }
BOOL CSanctumOfTranquilLightCard::CanReduce1(BOOL bIncludeTricks) { return CountShrines(GetController()) == 1; }
BOOL CSanctumOfTranquilLightCard::CanReduce2(BOOL bIncludeTricks) { return CountShrines(GetController()) == 2; }
BOOL CSanctumOfTranquilLightCard::CanReduce3(BOOL bIncludeTricks) { return CountShrines(GetController()) == 3; }
BOOL CSanctumOfTranquilLightCard::CanReduce4(BOOL bIncludeTricks) { return CountShrines(GetController()) == 4; }
BOOL CSanctumOfTranquilLightCard::CanReduce5(BOOL bIncludeTricks) { return CountShrines(GetController()) >= 5; }

//____________________________________________________________________________
//
CTeferisTutelageCard::CTeferisTutelageCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Teferi's Tutelage"), CardType::GlobalEnchantment, nID,
		_T("2") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, draw a card, then discard a card.
	AddEnterTrigger(this, &CTeferisTutelageCard::BeforeLoot);

	// Whenever you draw a card, target opponent mills two cards.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTeferisTutelageCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());
}

bool CTeferisTutelageCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

bool CTeferisTutelageCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 2);
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBadDealCard::CBadDealCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bad Deal"), CardType::Sorcery, nID)
{
	// You draw two cards and each opponent discards two cards. Each player loses 2 life.
	AddSorcery(this, _T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CBadDealCard::BeforeResolution);
}

bool CBadDealCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 2);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		LoseLife(this, GetGame()->GetPlayer(ip), 2);
	return true;
}

//____________________________________________________________________________
//
CBasrisAegisCard::CBasrisAegisCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Basri's Aegis"), CardType::Sorcery, nID)
{
	// Put a +1/+1 counter on each of up to two target creatures. You may search your library and/or graveyard for a card
	// named Basri, Devoted Paladin, reveal it, and put it into your hand. If you search your library this way, shuffle.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Characteristic::Positive,
		&CBasrisAegisCard::BeforeResolution);
	pSpell->GetTargeting()->SetSubjectCount(0, 2);
}

bool CBasrisAegisCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(cards.GetAt(i));

	SearchNamedCardToHand(pAction->GetController(), _T("Basri, Devoted Paladin"));
	return false;
}

//____________________________________________________________________________
//
CBasrisSolidarityCard::CBasrisSolidarityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Basri's Solidarity"), CardType::Sorcery, nID)
{
	// Put a +1/+1 counter on each creature you control.
	AddSorcery(this, _T("1") WHITE_MANA_TEXT, &CBasrisSolidarityCard::BeforeResolution);
}

bool CBasrisSolidarityCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CExperimentalOverloadCard::CExperimentalOverloadCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Experimental Overload"), CardType::Sorcery, nID)
{
	// Create an X/X blue and red Weird creature token, where X is the number of instant and sorcery cards in your
	// graveyard. Then you may return an instant or sorcery card from your graveyard to your hand. Exile Experimental
	// Overload.
	// The token is a 0/0 Weird with X +1/+1 counters.
	CGenericSpell* pSpell = AddSorcery(this, _T("2") BLUE_MANA_TEXT RED_MANA_TEXT, &CExperimentalOverloadCard::BeforeResolution);
	pSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
}

bool CExperimentalOverloadCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pFilter = CCardFilter::GetFilter(_T("instant cards or sorcery cards"));
	int nX = pFilter->CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer());

	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Weird (A)"), 55171, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield && nX > 0)
			CCardCounterModifier(_T("+1/+1"), nX).ApplyTo(tokens.GetAt(i));

	if (pFilter->CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, pFilter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CHuntersEdgeCard::CHuntersEdgeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hunter's Edge"), CardType::Sorcery, nID)
{
	// Put a +1/+1 counter on target creature you control. Then that creature deals damage equal to its power to target
	// creature you don't control.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			_T("3") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHuntersEdgeCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CHuntersEdgeCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pMine;
	CCard* pOther;
	GetDoubleTargets(pAction, pMine, pOther);
	if (!pMine)
		return false;

	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pMine);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pMine);
	if (pCreature && pOther)
		DealDamageToCreature(pMine, pOther, GET_INTEGER(pCreature->GetPower()));
	return false;
}

//____________________________________________________________________________
//
CLilianasScornCard::CLilianasScornCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Liliana's Scorn"), CardType::Sorcery, nID)
{
	// Destroy target creature. You may search your library and/or graveyard for a card named Liliana, Death Mage, reveal
	// it, and put it into your hand. If you search your library this way, shuffle.
	AddCreatureSorcery(this, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Characteristic::Negative,
		&CLilianasScornCard::BeforeResolution);
}

bool CLilianasScornCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		DestroyPermanent(pCard, pAction->GetController());

	SearchNamedCardToHand(pAction->GetController(), _T("Liliana, Death Mage"));
	return false;
}

//____________________________________________________________________________
//
CPeerIntoTheAbyssCard::CPeerIntoTheAbyssCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Peer into the Abyss"), CardType::Sorcery, nID)
{
	// Target player draws cards equal to half the number of cards in their library and loses half their life. Round up
	// each time.
	AddPlayerSorcery(this, _T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, &CPeerIntoTheAbyssCard::BeforeResolution);
}

bool CPeerIntoTheAbyssCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;

	int nCards = (pPlayer->GetZoneById(ZoneId::Library)->GetSize() + 1) / 2;
	if (nCards > 0)
		DrawCards(GetGame(), pPlayer, nCards);

	int nLife = GET_INTEGER(pPlayer->GetLife());
	if (nLife > 0)
		LoseLife(this, pPlayer, (nLife + 1) / 2);
	return false;
}

//____________________________________________________________________________
//
CPestilentHazeCard::CPestilentHazeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pestilent Haze"), CardType::Sorcery, nID)
{
	// Choose one -
	// * All creatures get -2/-2 until end of turn.
	CGenericSpell* pSpell = AddSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CPestilentHazeCard::BeforeShrink);
	pSpell->SetAbilityText(_T("All creatures get -2/-2 until end of turn. Casts"));

	// * Remove two loyalty counters from each planeswalker.
	pSpell = AddSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CPestilentHazeCard::BeforeLoyalty);
	pSpell->SetAbilityText(_T("Remove two loyalty counters from each planeswalker. Casts"));
}

bool CPestilentHazeCard::BeforeShrink(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), -2, -2);
	return true;
}

bool CPestilentHazeCard::BeforeLoyalty(CAbilityAction* pAction)
{
	CCountedCardContainer planeswalkers;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetCardType().IsPlaneswalker())
				planeswalkers.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < planeswalkers.GetSize(); ++i)
		CCardCounterModifier(LOYALTY_COUNTER, -2).ApplyTo(planeswalkers.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CPrimalMightCard::CPrimalMightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Primal Might"), CardType::Sorcery, nID)
{
	// Target creature you control gets +X/+X until end of turn. Then it fights up to one target creature you don't
	// control.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPrimalMightCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CPrimalMightCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pMine;
	CCard* pOther;
	GetDoubleTargets(pAction, pMine, pOther);
	if (!pMine)
		return false;

	int nX = GetX(pAction);
	if (nX > 0)
		PumpCreature(pMine, nX, nX);
	if (pOther)
		Fight(pMine, pOther);
	return false;
}

//____________________________________________________________________________
//
CReadTheTidesCard::CReadTheTidesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Read the Tides"), CardType::Sorcery, nID)
{
	// Choose one -
	// * Draw three cards.
	CGenericSpell* pDraw = AddSorcery(this, _T("5") BLUE_MANA_TEXT, &CReadTheTidesCard::BeforeDraw);
	pDraw->SetAbilityText(_T("Draw three cards. Casts"));

	// * Return up to two target creatures to their owners' hands.
	CTargetMoveCardSpell* pReturn = AddMoveSorcery(this, _T("5") BLUE_MANA_TEXT, new AnyCreatureComparer, ZoneId::Hand, MoveType::Others);
	pReturn->GetTargeting()->SetSubjectCount(0, 2);
	pReturn->SetAbilityText(_T("Return up to two target creatures to their owners' hands. Casts"));
}

bool CReadTheTidesCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CRiseAgainCard::CRiseAgainCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rise Again"), CardType::Sorcery, nID)
{
	// Return target creature card from your graveyard to the battlefield.
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			_T("4") BLACK_MANA_TEXT,
			new AnyCreatureComparer,
			ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));

	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CSanguineIndulgenceCard::CSanguineIndulgenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sanguine Indulgence"), CardType::Sorcery, nID)
{
	// Return up to two target creature cards from your graveyard to your hand.
	AddReturnSpell(_T("3") BLACK_MANA_TEXT);

	// This spell costs {3} less to cast if you've gained 3 or more life this turn. (a second, cheaper spell)
	CTargetMoveCardSpell* pCheaper = AddReturnSpell(BLACK_MANA_TEXT);
	pCheaper->SetMainSpell(FALSE);
	AddPlayableIf(this, pCheaper, &CSanguineIndulgenceCard::CanReduce);
}

CTargetMoveCardSpell* CSanguineIndulgenceCard::AddReturnSpell(LPCTSTR strCost)
{
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			strCost,
			new AnyCreatureComparer,
			ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others));

	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetSubjectCount(0, 2);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

BOOL CSanguineIndulgenceCard::CanReduce(BOOL bIncludeTricks)
{
	return GetController()->GetLifeGainThisTurn() >= Life(3);
}

//____________________________________________________________________________
//
CSecureTheSceneCard::CSecureTheSceneCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Secure the Scene"), CardType::Sorcery, nID)
{
	// Exile target nonland permanent. Its controller creates a 1/1 white Soldier creature token.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("4") WHITE_MANA_TEXT,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSecureTheSceneCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CSecureTheSceneCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pPlayer = pCard->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CTokenCreationModifier(GetGame(), SOLDIER_O_TOKEN_NAME, SOLDIER_O_TOKEN_ID, 1).ApplyTo(pPlayer);
	return false;
}

//____________________________________________________________________________
//
CSeeTheTruthCard::CSeeTheTruthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("See the Truth"), CardType::Sorcery, nID)
{
	// Look at the top three cards of your library. Put one of those cards into your hand and the rest on the bottom of
	// your library in any order. If this spell was cast from anywhere other than your hand, put each of those cards into
	// your hand instead.
	// Note: the engine casts it only from the hand (the last sentence never applies).
	AddSorcery(this, _T("1") BLUE_MANA_TEXT, &CSeeTheTruthCard::BeforeResolution);
}

bool CSeeTheTruthCard::BeforeResolution(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 3, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CTrackDownCard::CTrackDownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Track Down"), CardType::Sorcery, nID)
{
	// Scry 3, then reveal the top card of your library. If it's a creature or land card, draw a card.
	AddSorcery(this, _T("1") GREEN_MANA_TEXT, &CTrackDownCard::BeforeResolution);
}

bool CTrackDownCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CScryModifier(GetGame(), 3, this).ApplyTo(pController);

	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	CString strPlayer = pController->GetPlayerName();
	CString strCard = pTop->GetCardName(TRUE);
	GetGame()->Log(_T("%s reveals %s"), (LPCTSTR)strPlayer, (LPCTSTR)strCard);
	if (pTop->GetCardType().IsCreature() || pTop->GetCardType().IsLand())
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CTraitorousGreedCard::CTraitorousGreedCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Traitorous Greed"), CardType::Sorcery, nID)
	, m_ColorSelection(pGame, CSelectionSupport::SelectionCallback(this, &CTraitorousGreedCard::OnColorSelected))
{
	// Gain control of target creature until end of turn. Untap that creature. It gains haste until end of turn. (as Act
	// of Treason)
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			_T("3") RED_MANA_TEXT,
			new AnyCreatureComparer,
			ZoneId::Battlefield, ZoneId::Battlefield, FALSE, MoveType::Others));

	cpSpell->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(FALSE));

	CCreatureKeywordModifier* pModifier = new CCreatureKeywordModifier;
	pModifier->GetModifier().SetToAdd(CreatureKeyword::Haste);
	pModifier->GetModifier().SetOneTurnOnly(TRUE);
	cpSpell->GetTargetModifier().CCreatureModifiers::push_back(pModifier);

	cpSpell->SetReturnToPreviousControllerAtNext(NodeId::CleanupStep2);

	// Add two mana of any one color. (chosen on resolution; the callback returns true so the spell also does the above)
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTraitorousGreedCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CTraitorousGreedCard::BeforeResolution(CAbilityAction* pAction)
{
	LPCTSTR names[] = { _T("white"), _T("blue"), _T("black"), _T("red"), _T("green") };

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 5; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText.Format(_T("Add two %s mana"), names[i]);
		entries.push_back(entry);
	}
	m_ColorSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CTraitorousGreedCard::OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount,
	CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		CString strMana = colors[(int)it->dwContext];
		strMana += colors[(int)it->dwContext];
		CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool((LPCTSTR)strMana)).ApplyTo(pSelectionPlayer);
		break;
	}
}

//____________________________________________________________________________
//
CTransmogrifyCard::CTransmogrifyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Transmogrify"), CardType::Sorcery, nID)
{
	// Exile target creature. That creature's controller reveals cards from the top of their library until they reveal a
	// creature card. That player puts that card onto the battlefield, then shuffles the rest into their library.
	AddCreatureSorcery(this, _T("3") RED_MANA_TEXT, Characteristic::Negative, &CTransmogrifyCard::BeforeResolution);
}

bool CTransmogrifyCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (!pCard)
		return false;

	CPlayer* pPlayer = pCard->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);

	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
	for (int i = pLibrary->GetSize() - 1; i >= 0; --i)
	{
		CCard* pRevealed = pLibrary->GetAt(i);
		CString strPlayer = pPlayer->GetPlayerName();
		CString strCard = pRevealed->GetCardName(TRUE);
		GetGame()->Log(_T("%s reveals %s"), (LPCTSTR)strPlayer, (LPCTSTR)strCard);
		if (pRevealed->GetCardType().IsCreature())
		{
			CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, FALSE, MoveType::Others, pPlayer);
			pModifier.SetToPlayer(pPlayer);
			pModifier.ApplyTo(pRevealed);
			break;
		}
	}
	pLibrary->Shuffle();
	return false;
}

//____________________________________________________________________________
//
CVolcanicSalvoCard::CVolcanicSalvoCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Volcanic Salvo"), CardType::Sorcery, nID)
{
	// This spell costs {X} less to cast, where X is the total power of creatures you control.
	// Volcanic Salvo deals 6 damage to each of up to two target creatures and/or planeswalkers.
	// One version of the spell for each reduction from 0 to 10 (as Ghalta, with CCountReduction): only the one that
	// matches the total power can be cast.
	for (int k = 0; k <= 10; ++k)
	{
		CString strCost = MakeCost(10 - k, RED_MANA_TEXT RED_MANA_TEXT);

		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
				(LPCTSTR)strCost,
				NewCreatureOrPlaneswalkerComparer(), FALSE));

		cpSpell->GetTargeting()->SetSubjectCount(0, 2);
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVolcanicSalvoCard::BeforeResolution));
		if (k > 0)
			cpSpell->SetMainSpell(FALSE);

		m_Reductions.push_back(CCountReduction(this, &CountTotalPower, k, k == 10));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(cpSpell.GetPointer(),
				CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		cpSpell->Add(cpTrait.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CVolcanicSalvoCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(i), 6);
	return false;
}

//____________________________________________________________________________
//
CAlchemistsGiftCard::CAlchemistsGiftCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Alchemist's Gift"), CardType::Instant, nID)
{
	// Target creature gets +1/+1 and gains your choice of deathtouch or lifelink until end of turn.
	// (one spell for each choice)
	CTargetSpell* pSpell = AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Positive, &CAlchemistsGiftCard::BeforeDeathtouch);
	pSpell->SetAbilityText(_T("Target creature gets +1/+1 and gains deathtouch until end of turn. Casts"));

	pSpell = AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Positive, &CAlchemistsGiftCard::BeforeLifelink);
	pSpell->SetAbilityText(_T("Target creature gets +1/+1 and gains lifelink until end of turn. Casts"));
}

bool CAlchemistsGiftCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
	{
		PumpCreature(pCard, 1, 1);
		GainCardKeyword(pCard, CardKeyword::Deathtouch);
	}
	return false;
}

bool CAlchemistsGiftCard::BeforeLifelink(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
	{
		PumpCreature(pCard, 1, 1);
		GainCardKeyword(pCard, CardKeyword::Lifelink);
	}
	return false;
}

//____________________________________________________________________________
//
CAngelicAscensionCard::CAngelicAscensionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Angelic Ascension"), CardType::Instant, nID)
{
	// Exile target creature or planeswalker. Its controller creates a 4/4 white Angel creature token with flying.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("1") WHITE_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAngelicAscensionCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CAngelicAscensionCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pPlayer = pCard->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CTokenCreationModifier(GetGame(), _T("Angel (J)"), 55045, 1).ApplyTo(pPlayer);
	return false;
}

//____________________________________________________________________________
//
CDiscontinuityCard::CDiscontinuityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Discontinuity"), CardType::Instant, nID)
	, m_cpEventListener(VAR_NAME(m_cpListener), ResolutionCompletedEventSource::Listener::EventCallback(this,
			&CDiscontinuityCard::OnResolutionCompleted))
	, m_cpEventListener2(VAR_NAME(m_cpListener2), ResolutionCompletedEventSource::Listener::EventCallback(this,
			&CDiscontinuityCard::OnResolutionCompleted))
{
	// End the turn. (as Time Stop)
	// Note: Discontinuity goes to its owner's graveyard instead of being exiled.
	{
		counted_ptr<CGenericSpell> cpSpell(
			::CreateObject<CGenericSpell>(this, AbilityType::Instant,
				_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT));

		cpSpell->GetResolutionCompletedEventSource()->AddListener(m_cpEventListener.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}

	// During your turn, this spell costs {2}{U}{U} less to cast. (a second, cheaper spell)
	{
		counted_ptr<CGenericSpell> cpSpell(
			::CreateObject<CGenericSpell>(this, AbilityType::Instant,
				_T("1") BLUE_MANA_TEXT));

		cpSpell->SetMainSpell(FALSE);
		cpSpell->GetResolutionCompletedEventSource()->AddListener(m_cpEventListener2.GetPointer());
		AddPlayableIf(this, cpSpell.GetPointer(), &CDiscontinuityCard::IsYourTurn);
		AddSpell(cpSpell.GetPointer());
	}
}

BOOL CDiscontinuityCard::IsYourTurn(BOOL bIncludeTricks)
{
	return GetGame()->GetActivePlayer() == GetController();
}

void CDiscontinuityCard::OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult)
{
	CStack& stack = m_pGame->GetStack();
	stack.ClearStack();

	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pZone = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		CCardFilter::GetFilter(_T("creatures"))->GetIncluded(*pZone, creatures);
	}

	for (int ic = 0; ic < creatures.GetSize(); ++ic)
		((CCreatureCard*)creatures.GetAt(ic))->RemoveFromCombat(TRUE);

	m_pGame->GetCurrentNode()->GetGraph()->SetNode(m_pGame->GetCurrentNode()->GetGraph(), m_pGame->GetCurrentNode()->GetGraph(), NodeId::CleanupStep1);
}

//____________________________________________________________________________
//
CEliminateCard::CEliminateCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Eliminate"), CardType::Instant, nID)
{
	// Destroy target creature or planeswalker with mana value 3 or less.
	AddMoveInstant(this, _T("1") BLACK_MANA_TEXT,
		new AndCardComparer(NewCreatureOrPlaneswalkerComparer(), new ConvertedManaCostComparer<std::less_equal<int>>(3)),
		ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CFinishingBlowCard::CFinishingBlowCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Finishing Blow"), CardType::Instant, nID)
{
	// Destroy target creature or planeswalker.
	AddMoveInstant(this, _T("4") BLACK_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CFranticInventoryCard::CFranticInventoryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Frantic Inventory"), CardType::Instant, nID)
{
	// Draw a card, then draw cards equal to the number of cards named Frantic Inventory in your graveyard.
	AddInstant(this, _T("1") BLUE_MANA_TEXT, &CFranticInventoryCard::BeforeResolution);
}

bool CFranticInventoryCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);

	int nCount = 0;
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (pGraveyard->GetAt(i)->GetPrintedCardName() == _T("Frantic Inventory"))
			++nCount;
	if (nCount > 0)
		DrawCards(GetGame(), pController, nCount);
	return true;
}

//____________________________________________________________________________
//
CFungalRebirthCard::CFungalRebirthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fungal Rebirth"), CardType::Instant, nID)
	, m_nDeathTurn(-1)
{
	// Return target permanent card from your graveyard to your hand. If a creature died this turn, create two 1/1 green
	// Saproling creature tokens.
	{
		counted_ptr<CTargetMoveCardSpell> cpSpell(
			::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Instant,
				_T("2") GREEN_MANA_TEXT,
				new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)),
				ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others));

		cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFungalRebirthCard::BeforeResolution));
		AddSpell(cpSpell.GetPointer());
	}
	{
		// Remembers the turn a creature died (it never triggers; it works in any zone, as Life Goes On)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFungalRebirthCard::CountDeath));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CFungalRebirthCard::CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDeathTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CFungalRebirthCard::BeforeResolution(CAbilityAction* pAction)
{
	// The card returns with the spell's own move (the callback returns true)
	if (m_nDeathTurn == GetGame()->GetGameTurnNumber())
		CTokenCreationModifier(GetGame(), SAPROLING_TOKEN_NAME, SAPROLING_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGoblinWizardryCard::CGoblinWizardryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Goblin Wizardry"), CardType::Instant, nID)
{
	// Create two 1/1 red Goblin Wizard creature tokens with prowess.
	AddInstant(this, _T("3") RED_MANA_TEXT, &CGoblinWizardryCard::BeforeResolution);
}

bool CGoblinWizardryCard::BeforeResolution(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Goblin Wizard (A)"), 55172, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CInvigoratingSurgeCard::CInvigoratingSurgeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Invigorating Surge"), CardType::Instant, nID)
{
	// Put a +1/+1 counter on target creature you control, then double the number of +1/+1 counters on that creature.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("2") GREEN_MANA_TEXT, Characteristic::Positive,
		&CInvigoratingSurgeCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CInvigoratingSurgeCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (!pCard)
		return false;

	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	int nCount = pCard->GetCounterContainer()->GetCounter(_T("+1/+1"))->GetCount();
	if (nCount > 0)
		CCardCounterModifier(_T("+1/+1"), nCount).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CLoftyDenialCard::CLoftyDenialCard(CGame* pGame, UINT nID)
	: CCounterSpellCard(pGame, _T("Lofty Denial"), CardType::Instant, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Instant,
		new TrueCardComparer)
{
	// Counter target spell unless its controller pays {1}. (as Mana Leak)
	m_pCounterSpell->SetCanBeDenied();
	m_pCounterSpell->GetDenialCost().SetManaCost(_T("1"));
	AddPlayableIf(this, m_pCounterSpell, &CLoftyDenialCard::ControlsNoFlyer);

	// If you control a creature with flying, counter that spell unless its controller pays {4} instead.
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT, new TrueCardComparer));

	cpSpell->SetCanBeDenied();
	cpSpell->GetDenialCost().SetManaCost(_T("4"));
	cpSpell->SetMainSpell(FALSE);
	AddPlayableIf(this, cpSpell.GetPointer(), &CLoftyDenialCard::ControlsFlyer);
	AddSpell(cpSpell.GetPointer());
}

BOOL CLoftyDenialCard::ControlsFlyer(BOOL bIncludeTricks)
{
	return CountFlyers(GetGame(), GetController()) > 0;
}

BOOL CLoftyDenialCard::ControlsNoFlyer(BOOL bIncludeTricks)
{
	return CountFlyers(GetGame(), GetController()) == 0;
}

//____________________________________________________________________________
//
CMiscastCard::CMiscastCard(CGame* pGame, UINT nID)
	: CCounterSpellCard(pGame, _T("Miscast"), CardType::Instant, nID,
		BLUE_MANA_TEXT, AbilityType::Instant,
		new CardTypeComparer(CardType::Instant | CardType::Sorcery, false))
{
	// Counter target instant or sorcery spell unless its controller pays {3}. (as Mana Leak)
	m_pCounterSpell->SetCanBeDenied();
	m_pCounterSpell->GetDenialCost().SetManaCost(_T("3"));
}

//____________________________________________________________________________
//
CRainOfRevelationCard::CRainOfRevelationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rain of Revelation"), CardType::Instant, nID)
{
	// Draw three cards, then discard a card.
	AddInstant(this, _T("3") BLUE_MANA_TEXT, &CRainOfRevelationCard::BeforeResolution);
}

bool CRainOfRevelationCard::BeforeResolution(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRookieMistakeCard::CRookieMistakeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rookie Mistake"), CardType::Instant, nID)
{
	// Until end of turn, target creature gets +0/+2 and another target creature gets -2/-0.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			BLUE_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRookieMistakeCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CRookieMistakeCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (pCard1 && pCard1 != pCard2)
		PumpCreature(pCard1, 0, 2);
	if (pCard2 && pCard1 != pCard2)
		PumpCreature(pCard2, -2, 0);
	return false;
}

//____________________________________________________________________________
//
CRunAfoulCard::CRunAfoulCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Run Afoul"), CardType::Instant, nID)
	, m_FlyingFilter(_T("a creature with flying"), _T("creatures with flying"),
		new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false)))
{
	// Target opponent sacrifices a creature of their choice with flying.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			GREEN_MANA_TEXT,
			FALSE_CARD_COMPARER, TRUE));

	cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRunAfoulCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CRunAfoulCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer && m_FlyingFilter.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &m_FlyingFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	return false;
}

//____________________________________________________________________________
//
CSoulSearCard::CSoulSearCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Soul Sear"), CardType::Instant, nID)
{
	// Soul Sear deals 5 damage to target creature or planeswalker. That permanent loses indestructible until end of turn.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("2") RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSoulSearCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CSoulSearCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	// It loses indestructible first, so the damage can destroy it
	CCardKeywordModifier pModifier;
	pModifier.GetModifier().SetToRemove(CardKeyword::Indestructible);
	pModifier.GetModifier().SetOneTurnOnly(TRUE);
	pModifier.ApplyTo(pCard);

	DealDamageToCreatureOrPlaneswalker(this, pCard, 5);
	return false;
}

//____________________________________________________________________________
//
CSwiftResponseCard::CSwiftResponseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Swift Response"), CardType::Instant, nID)
{
	// Destroy target tapped creature.
	AddMoveInstant(this, _T("1") WHITE_MANA_TEXT, new AndCardComparer(new AnyCreatureComparer, new TappedComparer),
		ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CUnleashFuryCard::CUnleashFuryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unleash Fury"), CardType::Instant, nID)
{
	// Double the power of target creature until end of turn.
	AddCreatureInstant(this, _T("1") RED_MANA_TEXT, Characteristic::Positive, &CUnleashFuryCard::BeforeResolution);
}

bool CUnleashFuryCard::BeforeResolution(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetTargetCreature(pAction));
	if (pCreature)
	{
		int nPower = GET_INTEGER(pCreature->GetPower());
		if (nPower > 0)
			PumpCreature(pCreature, nPower, 0);
	}
	return false;
}

//____________________________________________________________________________
//
CVillageRitesCard::CVillageRitesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Village Rites"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, sacrifice a creature. Draw two cards.
	counted_ptr<CDrawCardSpell> cpSpell(
		::CreateObject<CDrawCardSpell>(this, AbilityType::Instant, BLACK_MANA_TEXT, 2));

	cpSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CAdherentOfHopeCard::CAdherentOfHopeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Adherent of Hope"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// At the beginning of combat on your turn, if you control a Basri planeswalker, put a +1/+1 counter on this creature.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CAdherentOfHopeCard::SetTriggerContext, &CAdherentOfHopeCard::BeforeCounter);
}

bool CAdherentOfHopeCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCardFilter basri(_T("a Basri planeswalker"), _T("Basri planeswalkers"), new PlaneswalkerTypeComparer(PlaneswalkerType::Basri));
	return basri.CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0;
}

bool CAdherentOfHopeCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CAlpineWatchdogCard::CAlpineWatchdogCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Alpine Watchdog"), CardType::Creature, CREATURE_TYPE(Dog), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);
}

//____________________________________________________________________________
//
CAnointedChoristerCard::CAnointedChoristerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Anointed Chorister"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// {4}{W}: This creature gets +3/+3 until end of turn.
	AddPumpAbility(this, _T("4") WHITE_MANA_TEXT, _T("{4}{W}: This creature gets +3/+3 until end of turn. Activates"),
		&CAnointedChoristerCard::BeforePump);
}

bool CAnointedChoristerCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 3, 3);
	return true;
}

//____________________________________________________________________________
//
CAvenGagglemasterCard::CAvenGagglemasterCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Aven Gagglemaster"), CardType::Creature, CREATURE_TYPE2(Bird, Warrior), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(3))
{
	// When this creature enters, you gain 2 life for each creature you control with flying.
	AddEnterTrigger(this, &CAvenGagglemasterCard::BeforeGainLife);
}

bool CAvenGagglemasterCard::BeforeGainLife(CAbilityAction* pAction)
{
	int nFlyers = CountFlyers(GetGame(), pAction->GetController());
	if (nFlyers > 0)
		GainLife(this, pAction->GetController(), 2 * nFlyers);
	return true;
}

//____________________________________________________________________________
//
CBasrisAcolyteCard::CBasrisAcolyteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Basri's Acolyte"), CardType::Creature, CREATURE_TYPE2(Cat, Cleric), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature enters, put a +1/+1 counter on each of up to two other target creatures you control.
	// (as Timberland Guide)
	typedef
		TTriggeredTargetAbility< CTriggeredModifyCardAbility, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))));
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetSubjectCount(0, 2);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->GetCardModifiers().push_back(new CCardCounterModifier(_T("+1/+1"), +1, false));
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBasrisLieutenantCard::CBasrisLieutenantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Basri's Lieutenant"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(4))
	, m_MulticoloredFilter(_T("a multicolored card"), _T("multicolored cards"), new CardMulticoloredComparer)
{
	// Vigilance, protection from multicolored (as Mistmeadow Skulk)
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCardKeyword()->AddSpecialProtection(FALSE, &m_MulticoloredFilter);

	// When this creature enters, put a +1/+1 counter on target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBasrisLieutenantCard::BeforeCounter, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	{
		// (keeps the +1/+1 counters of your creatures as they change, as The Ozolith: the engine removes the counters
		// before the move events)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBasrisLieutenantCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Whenever this creature or another creature you control dies, if it had a +1/+1 counter on it, create a 2/2
		// white Knight creature token with vigilance.
		// Partial: a creature's counters are known from the moment this creature is on the battlefield (and the ones
		// counted when its enter trigger resolves).
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBasrisLieutenantCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBasrisLieutenantCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBasrisLieutenantCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);

	// Counts the +1/+1 counters your creatures already have
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		m_PlusCounters[creatures.GetAt(i)] = creatures.GetAt(i)->GetCounterContainer()->GetCounter(_T("+1/+1"))->GetCount();
	return false;
}

bool CBasrisLieutenantCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int nOld, int nNew)
{
	if (pFromCard && pFromCard->GetZoneId() == ZoneId::Battlefield && pFromCard->GetCardType().IsCreature() &&
		CString(name) == _T("+1/+1"))
		m_PlusCounters[pFromCard] = nNew;
	return false;
}

bool CBasrisLieutenantCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard)
		return false;

	std::map<const CCard*, int>::iterator it = m_PlusCounters.find(pCard);
	if (it == m_PlusCounters.end())
		return false;

	bool bHad = it->second > 0;
	m_PlusCounters.erase(it);
	return bHad;
}

bool CBasrisLieutenantCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), KNIGHT_E_TOKEN_NAME, KNIGHT_E_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCelestialEnforcerCard::CCelestialEnforcerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Celestial Enforcer"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// {1}{W}, {T}: Tap target creature. Activate only if you control a creature with flying.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") WHITE_MANA_TEXT,
			new AnyCreatureComparer, FALSE));

	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(TRUE));
	AddPlayableIf(this, cpAbility.GetPointer(), &CCelestialEnforcerCard::ControlsFlyer);
	AddAbility(cpAbility.GetPointer());
}

BOOL CCelestialEnforcerCard::ControlsFlyer(BOOL bIncludeTricks)
{
	return CountFlyers(GetGame(), GetController()) > 0;
}

//____________________________________________________________________________
//
CDaybreakChargerCard::CDaybreakChargerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Daybreak Charger"), CardType::Creature, CREATURE_TYPE(Unicorn), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
{
	// When this creature enters, target creature gets +2/+0 until end of turn.
	AddEnterTargetTrigger(this, &CDaybreakChargerCard::BeforePump, false, Characteristic::Positive);
}

bool CDaybreakChargerCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		PumpCreature(pCard, 2, 0);
	return false;
}

//____________________________________________________________________________
//
CFalconerAdeptCard::CFalconerAdeptCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Falconer Adept"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Whenever this creature attacks, create a 1/1 white Bird creature token with flying that's tapped and attacking.
	// Partial: the token is tapped but not attacking (a token can't enter the battlefield attacking).
	AddSelfAttackTrigger(this, &CFalconerAdeptCard::BeforeToken);
}

bool CFalconerAdeptCard::BeforeToken(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Bird (A)"), 2770, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CGaleSwooperCard::CGaleSwooperCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Gale Swooper"), CardType::Creature, CREATURE_TYPE(Griffin), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, target creature gains flying until end of turn.
	AddEnterTargetTrigger(this, &CGaleSwooperCard::BeforeFlying, false, Characteristic::Positive);
}

bool CGaleSwooperCard::BeforeFlying(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Flying);
	return false;
}

//____________________________________________________________________________
//
CMangaraTheDiplomatCard::CMangaraTheDiplomatCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mangara, the Diplomat"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Cleric), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(4))
	, m_nAttackTurn(-1)
	, m_nAttackers(0)
	, m_nSpellTurn(-1)
	, m_nSpells(0)
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Whenever an opponent attacks with creatures, if two or more of those creatures are attacking you and/or
	// planeswalkers you control, draw a card. (it triggers with the second attacking creature of the turn)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							   CWhenAttackedBlocked::PlayerEventCallback,
							   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMangaraTheDiplomatCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMangaraTheDiplomatCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever an opponent casts their second spell each turn, draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMangaraTheDiplomatCard::SetSpellContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMangaraTheDiplomatCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMangaraTheDiplomatCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	bool bAttacksMe = attacked.pPlayer == GetController() ||
		(attacked.cpPlaneswalker.GetPointer() && attacked.cpPlaneswalker->GetController() == GetController());
	if (!bAttacksMe)
		return false;

	if (GetGame()->GetGameTurnNumber() != m_nAttackTurn)
	{
		m_nAttackTurn = GetGame()->GetGameTurnNumber();
		m_nAttackers = 0;
	}
	return ++m_nAttackers == 2;
}

bool CMangaraTheDiplomatCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (GetGame()->GetGameTurnNumber() != m_nSpellTurn)
	{
		m_nSpellTurn = GetGame()->GetGameTurnNumber();
		m_nSpells = 0;
	}
	return ++m_nSpells == 2;
}

bool CMangaraTheDiplomatCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CPackLeaderCard::CPackLeaderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pack Leader"), CardType::Creature, CREATURE_TYPE(Dog), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Other Dogs you control get +1/+1.
	AddOtherTypeLord(this, CREATURE_TYPE(Dog), 1, CreatureKeyword::Null);

	// Whenever this creature attacks, prevent all combat damage that would be dealt this turn to Dogs you control.
	// Partial: only the Dogs you control as it resolves.
	AddSelfAttackTrigger(this, &CPackLeaderCard::BeforePrevent);
}

bool CPackLeaderCard::BeforePrevent(CAbilityAction* pAction)
{
	CCountedCardContainer dogs;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Dog), dogs);
	for (int i = 0; i < dogs.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(dogs.GetAt(i));
		if (pCreature)
			pCreature->GetCreatureKeyword()->AddPreventAllCombatDamage(TRUE);
	}
	return true;
}

//____________________________________________________________________________
//
CRambunctiousMuttCard::CRambunctiousMuttCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rambunctious Mutt"), CardType::Creature, CREATURE_TYPE(Dog), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, destroy target artifact or enchantment an opponent controls.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRambunctiousMuttCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CRambunctiousMuttCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CSeasonedHallowbladeCard::CSeasonedHallowbladeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Seasoned Hallowblade"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
{
	// Discard a card: Tap this creature. It gains indestructible until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));

	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetAbilityText(_T("Discard a card: Tap this creature. It gains indestructible until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSeasonedHallowbladeCard::BeforeIndestructible));
	AddAbility(cpAbility.GetPointer());
}

bool CSeasonedHallowbladeCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CCardOrientationModifier(TRUE).ApplyTo(this);
	GainCardKeyword(this, CardKeyword::Indestructible);
	return true;
}

//____________________________________________________________________________
//
CSelflessSaviorCard::CSelflessSaviorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Selfless Savior"), CardType::Creature, CREATURE_TYPE(Dog), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Sacrifice this creature: Another target creature you control gains indestructible until end of turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))), FALSE));

	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSelflessSaviorCard::BeforeIndestructible));
	AddAbility(cpAbility.GetPointer());
}

bool CSelflessSaviorCard::BeforeIndestructible(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		GainCardKeyword(pCard, CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CSiegeStrikerCard::CSiegeStrikerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Siege Striker"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSiegeStrikerCard::OnCreaturesSelected))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Whenever this creature attacks, you may tap any number of untapped creatures you control. This creature gets +1/+1
	// until end of turn for each creature tapped this way.
	AddSelfAttackTrigger(this, &CSiegeStrikerCard::BeforeTap);
}

bool CSiegeStrikerCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		if (pCard->GetOrientation()->IsTapped())
			continue;

		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Tap %s"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pAction->GetController());
	return true;
}

void CSiegeStrikerCard::OnCreaturesSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nTapped = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Battlefield && !pCard->GetOrientation()->IsTapped())
		{
			CCardOrientationModifier(TRUE).ApplyTo(pCard);
			++nTapped;
		}
	}
	if (nTapped > 0)
		PumpCreature(this, nTapped, nTapped);
}

//____________________________________________________________________________
//
CSigiledContenderCard::CSigiledContenderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sigiled Contender"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// This creature has lifelink as long as it has a +1/+1 counter on it.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 1)),
			Power(+0), Life(+0)));

	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CSpeakerOfTheHeavensCard::CSpeakerOfTheHeavensCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Speaker of the Heavens"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Vigilance, lifelink
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// {T}: Create a 4/4 white Angel creature token with flying. Activate only if you have at least 7 life more than your
	// starting life total and only as a sorcery.
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T(""),
			_T("Angel (J)"), 55045, 1));

	cpAbility->AddTapCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	AddPlayableIf(this, cpAbility.GetPointer(), &CSpeakerOfTheHeavensCard::HasSevenMoreLife);
	AddAbility(cpAbility.GetPointer());
}

BOOL CSpeakerOfTheHeavensCard::HasSevenMoreLife(BOOL bIncludeTricks)
{
	return GetController()->GetLife() >= GetController()->GetStartingLife() + Life(7);
}

//____________________________________________________________________________
//
CStaunchShieldmateCard::CStaunchShieldmateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Staunch Shieldmate"), CardType::Creature, CREATURE_TYPE2(Dwarf, Soldier), nID,
		WHITE_MANA_TEXT, Power(1), Life(3))
{
}

//____________________________________________________________________________
//
CTemperedVeteranCard::CTemperedVeteranCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tempered Veteran"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(2))
{
	// {W}, {T}: Put a +1/+1 counter on target creature with a +1/+1 counter on it.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, WHITE_MANA_TEXT,
				new AndCardComparer(new AnyCreatureComparer, new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 1)), FALSE));

		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
		AddAbility(cpAbility.GetPointer());
	}

	// {4}{W}{W}, {T}: Put a +1/+1 counter on target creature.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT,
				new AnyCreatureComparer, FALSE));

		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CValorousSteedCard::CValorousSteedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Valorous Steed"), CardType::Creature, CREATURE_TYPE(Unicorn), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, create a 2/2 white Knight creature token with vigilance.
	AddEnterTrigger(this, &CValorousSteedCard::BeforeToken);
}

bool CValorousSteedCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), KNIGHT_E_TOKEN_NAME, KNIGHT_E_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CWardedBattlementsCard::CWardedBattlementsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Warded Battlements"), CardType::Creature, CREATURE_TYPE(Wall), nID,
		_T("2") WHITE_MANA_TEXT, Power(0), Life(3))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// Attacking creatures you control get +1/+0.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AttackingCreatureComparer,
			Power(+1), Life(+0)));

	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBurlfistOakCard::CBurlfistOakCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Burlfist Oak"), CardType::Creature, CREATURE_TYPE(Treefolk), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Whenever you draw a card, this creature gets +2/+2 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBurlfistOakCard::BeforePump));
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());
}

bool CBurlfistOakCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CCanopyStalkerCard::CCanopyStalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Canopy Stalker"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(2))
	, m_nTurn(-1)
	, m_nDeaths(0)
{
	// This creature must be blocked if able.
	// Not implemented: the engine has no "must be blocked" (only Lure, where all creatures able to block it do so).

	// When this creature dies, you gain 1 life for each creature that died this turn.
	AddDiesTrigger(this, &CCanopyStalkerCard::BeforeGainLife);

	{
		// Counts the creatures that die this turn (it never triggers; it works in any zone, as Life Goes On)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCanopyStalkerCard::CountDeath));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCanopyStalkerCard::CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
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

bool CCanopyStalkerCard::BeforeGainLife(CAbilityAction* pAction)
{
	int nDeaths = GetGame()->GetGameTurnNumber() == m_nTurn ? m_nDeaths : 0;
	if (nDeaths > 0)
		GainLife(this, pAction->GetController(), nDeaths);
	return true;
}

//____________________________________________________________________________
//
CDrowsingTyrannodonCard::CDrowsingTyrannodonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Drowsing Tyrannodon"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// As long as you control a creature with power 4 or greater, this creature can attack as though it didn't have
	// defender.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+0), Life(+0), CreatureKeyword::DefenderMayAttack));

	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(
		new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::greater_equal<int>>(4)));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(1);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CElderGargarothCard::CElderGargarothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elder Gargaroth"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
	, m_ModeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CElderGargarothCard::OnModeSelected))
{
	// Reach, vigilance, trample
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this creature attacks or blocks, choose one -
	// * Create a 3/3 green Beast creature token. * You gain 3 life. * Draw a card.
	AddSelfAttackTrigger(this, &CElderGargarothCard::BeforeChoose);

	counted_ptr<BlockTriggeredAbility> cpAbility(::CreateObject<BlockTriggeredAbility>(this));
	cpAbility->SetOptionalType(BlockTriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElderGargarothCard::BeforeChoose));
	AddAbility(cpAbility.GetPointer());
}

bool CElderGargarothCard::BeforeChoose(CAbilityAction* pAction)
{
	LPCTSTR texts[] = { _T("Create a 3/3 green Beast creature token"), _T("You gain 3 life"), _T("Draw a card") };

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_ModeSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CElderGargarothCard::OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		switch ((int)it->dwContext)
		{
		case 0:
			CTokenCreationModifier(GetGame(), BEAST_O_TOKEN_NAME, BEAST_O_TOKEN_ID, 1).ApplyTo(pSelectionPlayer);
			break;
		case 1:
			GainLife(this, pSelectionPlayer, 3);
			break;
		default:
			DrawCards(GetGame(), pSelectionPlayer, 1);
			break;
		}
		break;
	}
}

//____________________________________________________________________________
//
CFelineSovereignCard::CFelineSovereignCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Feline Sovereign"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
	, m_nTurn(-1)
{
	// Other Cats you control get +1/+1 and have protection from Dogs.
	// Partial: they don't get protection from Dogs.
	AddOtherTypeLord(this, CREATURE_TYPE(Cat), 1, CreatureKeyword::Null);

	// Whenever one or more Cats you control deal combat damage to a player, destroy up to one target artifact or
	// enchantment that player controls. (the first combat damage of the turn; as Admiral Beckett Brass)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenDamageDealt,
								 CWhenDamageDealt::PlayerEventCallback,
								 &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetToOpponentsOnly(TRUE);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Cat), false));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false));
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFelineSovereignCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFelineSovereignCard::BeforeDestroy));
	AddAbility(cpAbility.GetPointer());
}

bool CFelineSovereignCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CFelineSovereignCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CGarruksGorehornCard::CGarruksGorehornCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Garruk's Gorehorn"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("4") GREEN_MANA_TEXT, Power(7), Life(3))
{
}

//____________________________________________________________________________
//
CGarruksHarbingerCard::CGarruksHarbingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Garruk's Harbinger"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(3))
	, m_HexproofFrom(this, new CardTypeComparer(CardType::Black, false))
	, m_LookFilter(_T("a creature card or Garruk planeswalker card"), _T("creature cards or Garruk planeswalker cards"),
		new OrCardComparer(new CardTypeComparer(CardType::Creature, false), new PlaneswalkerTypeComparer(PlaneswalkerType::Garruk)))
{
	// Hexproof from black (CHexproofFromSupport)

	// Whenever this creature deals combat damage to a player or planeswalker, look at that many cards from the top of your
	// library. You may reveal a creature card or Garruk planeswalker card from among them and put it into your hand. Put
	// the rest on the bottom of your library in a random order. (the damage in nValue1, as Gishath)
	// Note: the rest go to the bottom in any order.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback,
							   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGarruksHarbingerCard::SetPlayerContext));
		cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CGarruksHarbingerCard::BeforeLook));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlaneswalkerEventCallback,
							   &CWhenSelfDamageDealt::SetPlaneswalkerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGarruksHarbingerCard::SetPlaneswalkerContext));
		cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CGarruksHarbingerCard::BeforeLook));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGarruksHarbingerCard::SetPlayerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)GET_INTEGER(-damage.m_nLifeDelta);
	return true;
}

bool CGarruksHarbingerCard::SetPlaneswalkerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlaneswalkerCard* pPlaneswalker, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)GET_INTEGER(-damage.m_nLifeDelta);
	return true;
}

bool CGarruksHarbingerCard::BeforeLook(CTriggeredAbility<>::TriggeredActionType* pAction)
{
	int nCount = (int)pAction->GetTriggerContext().nValue1;
	CPlayer* pController = GetController();
	int nLibrary = pController->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > nLibrary)
		nCount = nLibrary;
	if (nCount > 0)
		LookTopToHandRestBottom(GetGame(), pController, nCount, 0, 1, &m_LookFilter);
	return true;
}

//____________________________________________________________________________
//
CGarruksWarsteedCard::CGarruksWarsteedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Garruk's Warsteed"), CardType::Creature, CREATURE_TYPE(Rhino), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(5))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, you may search your library and/or graveyard for a card named Garruk, Savage Herald,
	// reveal it, and put it into your hand. If you search your library this way, shuffle.
	AddEnterTrigger(this, &CGarruksWarsteedCard::BeforeSearch, true);
}

bool CGarruksWarsteedCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchNamedCardToHand(pAction->GetController(), _T("Garruk, Savage Herald"));
	return true;
}

//____________________________________________________________________________
//
CGnarledSageCard::CGnarledSageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gnarled Sage"), CardType::Creature, CREATURE_TYPE2(Treefolk, Druid), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// As long as you've drawn two or more cards this turn, this creature gets +0/+2 and has vigilance.
	// Partial: a trigger on your second draw of the turn gives it +0/+2 and vigilance until end of turn (it uses the
	// stack; only the draws while it's on the battlefield count).
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGnarledSageCard::SetDrawContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGnarledSageCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CGnarledSageCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CGnarledSageCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 2, CreatureKeyword::Vigilance);
	return true;
}

//____________________________________________________________________________
//
CJolraelMwonvuliRecluseCard::CJolraelMwonvuliRecluseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jolrael, Mwonvuli Recluse"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(2))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// Whenever you draw your second card each turn, create a 2/2 green Cat creature token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CJolraelMwonvuliRecluseCard::SetDrawContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJolraelMwonvuliRecluseCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}

	// {4}{G}{G}: Until end of turn, creatures you control have base power and toughness X/X, where X is the number of
	// cards in your hand.
	// Note: only the creatures you control as it resolves.
	AddPumpAbility(this, _T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT,
		_T("{4}{G}{G}: Until end of turn, creatures you control have base power and toughness X/X, where X is the number of cards in your hand. Activates"),
		&CJolraelMwonvuliRecluseCard::BeforeBase);
}

bool CJolraelMwonvuliRecluseCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CJolraelMwonvuliRecluseCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Cat (H)"), 55173, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CJolraelMwonvuliRecluseCard::BeforeBase(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = pController->GetZoneById(ZoneId::Hand)->GetSize();

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		SetBasePowerToughness(creatures.GetAt(i), nX, nX, TRUE);
	return true;
}

//____________________________________________________________________________
//
CLlanowarVisionaryCard::CLlanowarVisionaryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Llanowar Visionary"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, draw a card.
	AddEnterTrigger(this, &CLlanowarVisionaryCard::BeforeDraw);

	// {T}: Add {G}.
	AddTapManaAbility(this, GREEN_MANA_TEXT);
}

bool CLlanowarVisionaryCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
COrneryDilophosaurCard::COrneryDilophosaurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ornery Dilophosaur"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("3") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever this creature attacks, if you control a creature with power 4 or greater, this creature gets +2/+2 until
	// end of turn.
	// Note: the condition is checked as it resolves.
	AddSelfAttackTrigger(this, &COrneryDilophosaurCard::BeforePump);
}

bool COrneryDilophosaurCard::BeforePump(CAbilityAction* pAction)
{
	if (ControlsPowerFourCreature(pAction->GetController()))
		PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CPredatoryWurmCard::CPredatoryWurmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Predatory Wurm"), CardType::Creature, CREATURE_TYPE(Wurm), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// This creature gets +2/+2 as long as you control a Garruk planeswalker.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+2), Life(+2)));

	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(new PlaneswalkerTypeComparer(PlaneswalkerType::Garruk));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(1);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CPridemalkinCard::CPridemalkinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pridemalkin"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, put a +1/+1 counter on target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CPridemalkinCard::BeforeCounter, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Each creature you control with a +1/+1 counter on it has trample.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new AnyCreatureComparer, new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 1)),
			Power(+0), Life(+0), CreatureKeyword::Trample));

	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CPridemalkinCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSabertoothMaulerCard::CSabertoothMaulerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sabertooth Mauler"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(3))
	, m_nDeathTurn(-1)
{
	// At the beginning of your end step, if a creature died this turn, put a +1/+1 counter on this creature and untap it.
	AddStepTrigger(this, NodeId::EndStep, false, &CSabertoothMaulerCard::SetTriggerContext, &CSabertoothMaulerCard::BeforeCounter);

	{
		// Remembers the turn a creature died (it never triggers; it works in any zone, as Life Goes On)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSabertoothMaulerCard::CountDeath));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSabertoothMaulerCard::CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDeathTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CSabertoothMaulerCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nDeathTurn == GetGame()->GetGameTurnNumber();
}

bool CSabertoothMaulerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
		CCardOrientationModifier(FALSE).ApplyTo(this);
	}
	return true;
}

//____________________________________________________________________________
//
CSkywaySniperCard::CSkywaySniperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skyway Sniper"), CardType::Creature, CREATURE_TYPE2(Elf, Archer), nID,
		GREEN_MANA_TEXT, Power(1), Life(2))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {2}{G}: This creature deals 1 damage to target creature with flying.
	counted_ptr<CActivatedAbility<CTargetChgLifeSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgLifeSpell>>(this, _T("2") GREEN_MANA_TEXT,
			new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false)), FALSE,
			Life(-1), PreventableType::Preventable));

	cpAbility->SetDamageType(DamageType::AbilityDamage | DamageType::NonCombatDamage);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CSporewebWeaverCard::CSporewebWeaverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sporeweb Weaver"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(4))
	, m_HexproofFrom(this, new CardTypeComparer(CardType::Blue, false))
{
	// Reach, hexproof from blue
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever this creature is dealt damage, you gain 1 life and create a 1/1 green Saproling creature token.
	AddEnrageTrigger(this, &CSporewebWeaverCard::SetEnrageContext, &CSporewebWeaverCard::BeforeToken);
}

bool CSporewebWeaverCard::SetEnrageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	return pToCreature == this;
}

bool CSporewebWeaverCard::BeforeToken(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	CTokenCreationModifier(GetGame(), SAPROLING_TOKEN_NAME, SAPROLING_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTrufflesnoutCard::CTrufflesnoutCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Trufflesnout"), CardType::Creature, CREATURE_TYPE(Boar), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_ModeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CTrufflesnoutCard::OnModeSelected))
{
	// When this creature enters, choose one - * Put a +1/+1 counter on this creature. * You gain 4 life.
	AddEnterTrigger(this, &CTrufflesnoutCard::BeforeChoose);
}

bool CTrufflesnoutCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Put a +1/+1 counter on Trufflesnout");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("You gain 4 life");
		entries.push_back(entry);
	}
	m_ModeSelection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CTrufflesnoutCard::OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (it->dwContext == 0)
		{
			if (GetZoneId() == ZoneId::Battlefield)
				CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
		}
		else
			GainLife(this, pSelectionPlayer, 4);
		break;
	}
}

//____________________________________________________________________________
//
CWardenOfTheWoodsCard::CWardenOfTheWoodsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Warden of the Woods"), CardType::Creature, CREATURE_TYPE(Treefolk), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(7))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature becomes the target of a spell or ability an opponent controls, you may draw two cards.
	// (as Shield Mare in M19)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, TRUE));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWardenOfTheWoodsCard::SetTargetedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWardenOfTheWoodsCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CWardenOfTheWoodsCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	return pPlayer != GetController();
}

bool CWardenOfTheWoodsCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CWildwoodPatrolCard::CWildwoodPatrolCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wildwood Patrol"), CardType::Creature, CREATURE_TYPE2(Centaur, Scout), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(2))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CWildwoodScourgeCard::CWildwoodScourgeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wildwood Scourge"), CardType::Creature, CREATURE_TYPE(Hydra), nID,
		GREEN_MANA_TEXT, Power(0), Life(0))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CWildwoodScourgeCard::OnZoneChanged))
	, m_nX(0)
{
	// {X}{G}. This creature enters with X +1/+1 counters on it. (as Ivy Elemental)
	AddPlayableIf(this, GetSpells().GetAt(0), &CWildwoodScourgeCard::Never);

	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(this, AbilityType::Creature, GREEN_MANA_TEXT));
	cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWildwoodScourgeCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());

	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Whenever one or more +1/+1 counters are put on another non-Hydra creature you control, put a +1/+1 counter on this
	// creature. (as Simic Ascendancy)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWildwoodScourgeCard::SetCounterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWildwoodScourgeCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CWildwoodScourgeCard::BeforeResolution(CAbilityAction* pAction)
{
	m_nX = GetX(pAction);
	return true;
}

void CWildwoodScourgeCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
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

bool CWildwoodScourgeCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int nOld, int nNew)
{
	if (!pFromCard || pFromCard == this || CString(name) != _T("+1/+1") || nNew <= nOld)
		return false;
	if (pFromCard->GetZoneId() != ZoneId::Battlefield || !pFromCard->GetCardType().IsCreature())
		return false;
	return !CreatureTypeComparer(CREATURE_TYPE(Hydra), false)(pFromCard);
}

bool CWildwoodScourgeCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBoltHoundCard::CBoltHoundCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bolt Hound"), CardType::Creature, CREATURE_TYPE2(Elemental, Dog), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature attacks, other creatures you control get +1/+0 until end of turn.
	AddSelfAttackTrigger(this, &CBoltHoundCard::BeforePump);
}

bool CBoltHoundCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i) != this)
			PumpCreature(creatures.GetAt(i), 1, 0);
	return true;
}

//____________________________________________________________________________
//
CBonePitBruteCard::CBonePitBruteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bone Pit Brute"), CardType::Creature, CREATURE_TYPE(Cyclops), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(5))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, target creature gets +4/+0 until end of turn.
	AddEnterTargetTrigger(this, &CBonePitBruteCard::BeforePump, false, Characteristic::Positive);
}

bool CBonePitBruteCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		PumpCreature(pCard, 4, 0);
	return false;
}

//____________________________________________________________________________
//
CBrashTaunterCard::CBrashTaunterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brash Taunter"), CardType::Creature, CREATURE_TYPE(Goblin), nID,
		_T("4") RED_MANA_TEXT, Power(1), Life(1))
{
	// Indestructible
	GetCardKeyword()->AddIndestructible(FALSE);

	// Whenever this creature is dealt damage, it deals that much damage to target opponent. (the damage in nValue1)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenDamageDealt,
									 CWhenDamageDealt::CreatureEventCallback,
									 &CWhenDamageDealt::SetCreatureEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBrashTaunterCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrashTaunterCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{R}, {T}: This creature fights another target creature.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") RED_MANA_TEXT,
				new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))), FALSE));

		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrashTaunterCard::BeforeFight));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBrashTaunterCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	if (pToCreature != this || damage.m_nLifeDelta >= Life(0))
		return false;
	triggerContext.nValue1 = (DWORD)GET_INTEGER(-damage.m_nLifeDelta);
	return true;
}

bool CBrashTaunterCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	int nDamage = GetTriggerValue1(pAction);
	if (pPlayer && nDamage > 0)
		DealDamageToPlayer(this, pPlayer, nDamage);
	return false;
}

bool CBrashTaunterCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		Fight(this, pCard);
	return false;
}

//____________________________________________________________________________
//
CChandrasFiremawCard::CChandrasFiremawCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chandra's Firemaw"), CardType::Creature, CREATURE_TYPE(Hellion), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature enters, you may search your library and/or graveyard for a card named Chandra, Flame's
	// Catalyst, reveal it, and put it into your hand. If you search your library this way, shuffle.
	AddEnterTrigger(this, &CChandrasFiremawCard::BeforeSearch, true);
}

bool CChandrasFiremawCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchNamedCardToHand(pAction->GetController(), _T("Chandra, Flame's Catalyst"));
	return true;
}

//____________________________________________________________________________
//
CChandrasIncineratorCard::CChandrasIncineratorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chandra's Incinerator"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("5") RED_MANA_TEXT, Power(6), Life(6))
{
	// This spell costs {X} less to cast, where X is the total amount of noncombat damage dealt to your opponents this
	// turn.
	// Not implemented: the cost reduction.

	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever a source you control deals noncombat damage to an opponent, this creature deals that much damage to target
	// creature or planeswalker that player controls. (the damage in nValue1)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenDamageDealt,
								 CWhenDamageDealt::PlayerEventCallback,
								 &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetToOpponentsOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CChandrasIncineratorCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChandrasIncineratorCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CChandrasIncineratorCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	return IsNoncombatDamageToOpponent(triggerContext, damage);
}

bool CChandrasIncineratorCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nDamage = GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nDamage > 0)
		DealDamageToCreatureOrPlaneswalker(this, pCard, nDamage);
	return false;
}

//____________________________________________________________________________
//
CChandrasMagmuttCard::CChandrasMagmuttCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chandra's Magmutt"), CardType::Creature, CREATURE_TYPE2(Elemental, Dog), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// {T}: This creature deals 1 damage to target player or planeswalker.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			new CardTypeComparer(CardType::Planeswalker, false), TRUE));

	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChandrasMagmuttCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CChandrasMagmuttCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CChandrasPyrelingCard::CChandrasPyrelingCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chandra's Pyreling"), CardType::Creature, CREATURE_TYPE2(Elemental, Lizard), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// Whenever a source you control deals noncombat damage to an opponent, this creature gets +1/+0 and gains double
	// strike until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetToOpponentsOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CChandrasPyrelingCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChandrasPyrelingCard::BeforePump));
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());
}

bool CChandrasPyrelingCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	return IsNoncombatDamageToOpponent(triggerContext, damage);
}

bool CChandrasPyrelingCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 0, CreatureKeyword::DoubleStrike);
	return true;
}

//____________________________________________________________________________
//
CGadrakTheCrownScourgeCard::CGadrakTheCrownScourgeCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Gadrak, the Crown-Scourge"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Dragon), nID,
		_T("2") RED_MANA_TEXT, Power(5), Life(4))
	, m_nTurn(-1)
	, m_nDeaths(0)
{
	// Gadrak can't attack unless you control four or more artifacts. (as Lovestruck Beast in Throne of Eldraine)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new FewerThanFourArtifactsComparer),
				Power(+0), Life(+0), CreatureKeyword::CantAttack));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, create a Treasure token for each nontoken creature that died this turn.
	AddStepTrigger(this, NodeId::EndStep, false, &CGadrakTheCrownScourgeCard::SetTriggerContext, &CGadrakTheCrownScourgeCard::BeforeTreasures);

	{
		// Counts the nontoken creatures that die this turn (it never triggers; it works in any zone, as Life Goes On)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGadrakTheCrownScourgeCard::CountDeath));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGadrakTheCrownScourgeCard::CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nDeaths = 0;
	}
	if (pCard && !pCard->GetCardType().IsToken())
		++m_nDeaths;
	return false;
}

bool CGadrakTheCrownScourgeCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nTurn == GetGame()->GetGameTurnNumber() && m_nDeaths > 0;
}

bool CGadrakTheCrownScourgeCard::BeforeTreasures(CAbilityAction* pAction)
{
	if (m_nTurn == GetGame()->GetGameTurnNumber() && m_nDeaths > 0)
		CreateTreasure(GetGame(), pAction->GetController(), m_nDeaths);
	return true;
}

//____________________________________________________________________________
//
CHavocJesterCard::CHavocJesterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Havoc Jester"), CardType::Creature, CREATURE_TYPE(Devil), nID,
		_T("4") RED_MANA_TEXT, Power(5), Life(5))
{
	// Whenever you sacrifice a permanent, this creature deals 1 damage to any target.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHavocJesterCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHavocJesterCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CHavocJesterCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Sacrifice;
}

bool CHavocJesterCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CHeartfireImmolatorCard::CHeartfireImmolatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Heartfire Immolator"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Prowess
	AddProwess(this);

	// {R}, Sacrifice this creature: It deals damage equal to its power to target creature or planeswalker.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));

	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeartfireImmolatorCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CHeartfireImmolatorCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nPower = GET_INTEGER(GetLastKnownPower());
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nPower > 0)
		DealDamageToCreatureOrPlaneswalker(this, pCard, nPower);
	return false;
}

//____________________________________________________________________________
//
CHellkitePunisherCard::CHellkitePunisherCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Hellkite Punisher"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("5") RED_MANA_TEXT RED_MANA_TEXT, Power(6), Life(6))
{
	// {R}: This creature gets +1/+0 until end of turn.
	AddPumpAbility(this, RED_MANA_TEXT, _T("{R}: This creature gets +1/+0 until end of turn. Activates"),
		&CHellkitePunisherCard::BeforePump);
}

bool CHellkitePunisherCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 0);
	return true;
}

//____________________________________________________________________________
//
CHobblefiendCard::CHobblefiendCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hobblefiend"), CardType::Creature, CREATURE_TYPE(Devil), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// {1}, Sacrifice another creature: Put a +1/+1 counter on this creature.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));

	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
	cpAbility->SetAbilityText(_T("{1}, Sacrifice another creature: Put a +1/+1 counter on this creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHobblefiendCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CHobblefiendCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CIgneousCurCard::CIgneousCurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Igneous Cur"), CardType::Creature, CREATURE_TYPE2(Elemental, Dog), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(2))
{
	// {1}{R}: This creature gets +2/+0 until end of turn.
	AddPumpAbility(this, _T("1") RED_MANA_TEXT, _T("{1}{R}: This creature gets +2/+0 until end of turn. Activates"),
		&CIgneousCurCard::BeforePump);
}

bool CIgneousCurCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
//
CKeralKeepDisciplesCard::CKeralKeepDisciplesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Keral Keep Disciples"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(3))
{
	// Whenever you activate a loyalty ability of a Chandra planeswalker, this creature deals 1 damage to each opponent.
	// Partial: there's no event for activating an ability; it triggers when the loyalty of a Chandra planeswalker you
	// control changes during your main phase (abilities with a cost of 0 don't count; damage dealt to it in your main
	// phase does).
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKeralKeepDisciplesCard::SetLoyaltyContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKeralKeepDisciplesCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CKeralKeepDisciplesCard::SetLoyaltyContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int nOld, int nNew)
{
	if (!pFromCard || nOld <= 0 || nOld == nNew || CString(name) != LOYALTY_COUNTER)
		return false;
	if (pFromCard->GetZoneId() != ZoneId::Battlefield || !PlaneswalkerTypeComparer(PlaneswalkerType::Chandra)(pFromCard))
		return false;
	return IsYourMainPhase(GetController()) == TRUE;
}

bool CKeralKeepDisciplesCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKineticAugurCard::CKineticAugurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kinetic Augur"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		_T("3") RED_MANA_TEXT, Power(0), Life(4))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Kinetic Augur's power is equal to the number of instant and sorcery cards in your graveyard.
	{
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
				ZoneId::Graveyard,
				new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)));
		cpAbility->SetChangePowerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature enters, discard up to two cards, then draw that many cards.
	AddEnterTrigger(this, &CKineticAugurCard::BeforeDiscard);
}

bool CKineticAugurCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	if (nBefore > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);

	int nDiscarded = nBefore - pHand->GetSize();
	if (nDiscarded > 0)
		DrawCards(GetGame(), pController, nDiscarded);
	return true;
}

//____________________________________________________________________________
//
CStormCallerCard::CStormCallerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Storm Caller"), CardType::Creature, CREATURE_TYPE2(Ogre, Shaman), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, it deals 2 damage to each opponent.
	AddEnterTrigger(this, &CStormCallerCard::BeforeDamage);
}

bool CStormCallerCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CSubiraTulzidiCaravannerCard::CSubiraTulzidiCaravannerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Subira, Tulzidi Caravanner"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Shaman), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
	, m_nActiveTurn(-1)
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// {1}: Another target creature with power 2 or less can't be blocked this turn.
	{
		counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
				_T("1"),
				Power(+0), Life(+0),
				CreatureKeyword::Unblockable, CreatureKeyword::Null,
				TRUE, PreventableType::NotPreventable));

		cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new CreaturePowerComparer<std::less_equal<int>>(2));
		cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{R}, {T}, Discard your hand: Until end of turn, whenever a creature you control with power 2 or less deals combat
	// damage to a player, draw a card.
	// Partial: the hand is discarded as the ability resolves (not as a cost).
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") RED_MANA_TEXT));

		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("{1}{R}, {T}, Discard your hand: Until end of turn, whenever a creature you control with power 2 or less deals combat damage to a player, draw a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSubiraTulzidiCaravannerCard::BeforeActivate));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// (the effect of the ability above; Partial: it ends if Subira leaves the battlefield)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback,
							   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSubiraTulzidiCaravannerCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSubiraTulzidiCaravannerCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSubiraTulzidiCaravannerCard::BeforeActivate(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nHand = pHand->GetSize();
	if (nHand > 0)
		DiscardCards(GetGame(), pController, nHand);

	m_nActiveTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CSubiraTulzidiCaravannerCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	if (m_nActiveTurn != GetGame()->GetGameTurnNumber())
		return false;

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pFromCard);
	return pCreature && pCreature->GetCardType().IsCreature() && GET_INTEGER(pCreature->GetPower()) <= 2;
}

bool CSubiraTulzidiCaravannerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTerrorOfThePeaksCard::CTerrorOfThePeaksCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Terror of the Peaks"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(5), Life(4))
{
	// Spells your opponents cast that target this creature cost an additional 3 life to cast.
	// Not implemented: the engine can't add a cost to a spell according to its targets.

	// Whenever another creature you control enters, this creature deals damage equal to that creature's power to any
	// target. (the power in nValue1)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTerrorOfThePeaksCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTerrorOfThePeaksCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CTerrorOfThePeaksCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || pCard == this)
		return false;

	int nPower = GET_INTEGER(pCreature->GetPower());
	if (nPower <= 0)
		return false;
	triggerContext.nValue1 = (DWORD)nPower;
	return true;
}

bool CTerrorOfThePeaksCard::BeforeDamage(CAbilityAction* pAction)
{
	int nDamage = GetTriggerValue1(pAction);
	if (nDamage > 0)
		DealDamageToAnyTarget(this, pAction, nDamage);
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CArchfiendsVesselCard::CArchfiendsVesselCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Archfiend's Vessel"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature enters, if it entered from your graveyard or you cast it from your graveyard, exile it. If you
	// do, create a 5/5 black Demon creature token with flying.
	// Partial: only "entered from your graveyard" (the engine has no way to cast it from the graveyard).
	AddEnterIfTrigger(this, &CArchfiendsVesselCard::SetEnterContext, &CArchfiendsVesselCard::BeforeDemon);
}

bool CArchfiendsVesselCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pFromZone && pFromZone->GetZoneId() == ZoneId::Graveyard;
}

bool CArchfiendsVesselCard::BeforeDemon(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	if (GetZoneId() == ZoneId::Exile)
		CTokenCreationModifier(GetGame(), _T("Demon (E)"), 55048, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBloodGluttonCard::CBloodGluttonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blood Glutton"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("4") BLACK_MANA_TEXT, Power(4), Life(3))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CCagedZombieCard::CCagedZombieCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Caged Zombie"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_nDeathTurn(-1)
{
	// {1}{B}, {T}: Each opponent loses 2 life. Activate only if a creature died this turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));

	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("{1}{B}, {T}: Each opponent loses 2 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCagedZombieCard::BeforeLoseLife));
	AddPlayableIf(this, cpAbility.GetPointer(), &CCagedZombieCard::CreatureDied);
	AddAbility(cpAbility.GetPointer());

	AddDeathCounter(this, &CCagedZombieCard::CountDeath, FALSE);
}

bool CCagedZombieCard::CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDeathTurn = GetGame()->GetGameTurnNumber();
	return false;
}

BOOL CCagedZombieCard::CreatureDied(BOOL bIncludeTricks)
{
	return m_nDeathTurn == GetGame()->GetGameTurnNumber();
}

bool CCagedZombieCard::BeforeLoseLife(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 2, FALSE);
	return true;
}

//____________________________________________________________________________
//
CCarrionGrubCard::CCarrionGrubCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Carrion Grub"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("3") BLACK_MANA_TEXT, Power(0), Life(5))
	, m_nBonus(0)
{
	// This creature gets +X/+0, where X is the greatest power among creature cards in your graveyard.
	// (a permanent power modifier updated without the stack each time it enters and each time a card goes to or leaves a
	// graveyard; the context functions never trigger)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCarrionGrubCard::SetGraveyardContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCarrionGrubCard::SetGraveyardContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCarrionGrubCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature enters, mill four cards.
	AddEnterTrigger(this, &CCarrionGrubCard::BeforeMill);
}

bool CCarrionGrubCard::SetGraveyardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	const_cast<CCarrionGrubCard*>(this)->UpdateBonus();
	return false;
}

bool CCarrionGrubCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard == this)
	{
		// It entered with its printed power: the bonus starts again
		const_cast<CCarrionGrubCard*>(this)->m_nBonus = 0;
		const_cast<CCarrionGrubCard*>(this)->UpdateBonus();
	}
	return false;
}

void CCarrionGrubCard::UpdateBonus()
{
	if (GetZoneId() != ZoneId::Battlefield)
	{
		m_nBonus = 0;
		return;
	}

	int nGreatest = 0;
	CZone* pGraveyard = GetController()->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pGraveyard->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && GET_INTEGER(pCreature->GetPower()) > nGreatest)
			nGreatest = GET_INTEGER(pCreature->GetPower());
	}

	if (nGreatest != m_nBonus)
	{
		CPowerModifier(Power(nGreatest - m_nBonus), FALSE).ApplyTo(this);
		m_nBonus = nGreatest;
	}
}

bool CCarrionGrubCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 4);
	return true;
}

//____________________________________________________________________________
//
CCryptLurkerCard::CCryptLurkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Crypt Lurker"), CardType::Creature, CREATURE_TYPE(Horror), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(4))
	, m_ModeSelection(pGame, CSelectionSupport::SelectionCallback(this, &CCryptLurkerCard::OnModeSelected))
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// When this creature enters, you may sacrifice a creature or discard a creature card. If you do, draw a card.
	AddEnterTrigger(this, &CCryptLurkerCard::BeforeChoose);
}

bool CCryptLurkerCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<SelectionEntry> entries;
	if (CountCreatures(GetGame(), pController) > 0)
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Sacrifice a creature and draw a card");
		entries.push_back(entry);
	}
	if (m_CreatureCardFilter.CountIncluded(pController->GetZoneById(ZoneId::Hand)->GetCardContainer()) > 0)
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Discard a creature card and draw a card");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Do nothing");
		entries.push_back(entry);
	}
	m_ModeSelection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CCryptLurkerCard::OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		BOOL bDone = FALSE;
		if (it->dwContext == 0)
		{
			int nBefore = CountCreatures(GetGame(), pSelectionPlayer);
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")),
				ZoneId::Graveyard, MoveType::Sacrifice);
			bDone = CountCreatures(GetGame(), pSelectionPlayer) < nBefore;
		}
		else if (it->dwContext == 1)
		{
			CZone* pHand = pSelectionPlayer->GetZoneById(ZoneId::Hand);
			int nBefore = pHand->GetSize();
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Hand, 1, 1, &m_CreatureCardFilter, ZoneId::Graveyard, MoveType::Discard);
			bDone = pHand->GetSize() < nBefore;
		}
		if (bDone)
			DrawCards(GetGame(), pSelectionPlayer, 1);
		break;
	}
}

//____________________________________________________________________________
//
CGloomSowerCard::CGloomSowerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gloom Sower"), CardType::Creature, CREATURE_TYPE(Horror), nID,
		_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(8), Life(6))
{
	// Whenever this creature becomes blocked by a creature, that creature's controller loses 2 life and you gain 2 life.
	// (once for each blocker; the blocker's controller in nValue1)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback,
						   &CWhenSelfAttackedBlocked::SetBlockedEachTimeEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGloomSowerCard::SetBlockedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGloomSowerCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CGloomSowerCard::SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature1, CCreatureCard* pCreature2, int n1, int n2) const
{
	CCreatureCard* pBlocker = (pCreature1 != this) ? pCreature1 : pCreature2;
	if (!pBlocker || pBlocker == this)
		return false;
	triggerContext.nValue1 = (DWORD)pBlocker->GetController();
	return true;
}

bool CGloomSowerCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)(DWORD)GetTriggerValue1(pAction);
	if (pPlayer)
		LoseLife(this, pPlayer, 2);
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CGoremandCard::CGoremandCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Goremand"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(5))
{
	// As an additional cost to cast this spell, sacrifice a creature.
	GetSpells().GetAt(0)->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));

	// Flying, trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, each opponent sacrifices a creature.
	AddEnterTrigger(this, &CGoremandCard::BeforeSacrifice);
}

bool CGoremandCard::BeforeSacrifice(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pAction->GetController() && CountCreatures(GetGame(), pPlayer) > 0)
			ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")),
				ZoneId::Graveyard, MoveType::Sacrifice);
	}
	return true;
}

//____________________________________________________________________________
//
CHoodedBlightfangCard::CHoodedBlightfangCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hooded Blightfang"), CardType::Creature, CREATURE_TYPE(Snake), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(4))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever a creature you control with deathtouch attacks, each opponent loses 1 life and you gain 1 life.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							   CWhenAttackedBlocked::PlayerEventCallback,
							   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHoodedBlightfangCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHoodedBlightfangCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a creature you control with deathtouch deals damage to a planeswalker, destroy that planeswalker.
	// (the planeswalker in nValue1)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlaneswalkerEventCallback,
							   &CWhenDamageDealt::SetPlaneswalkerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHoodedBlightfangCard::SetPlaneswalkerContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHoodedBlightfangCard::BeforeDestroy));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHoodedBlightfangCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	return pCreature && pCreature->GetCardKeyword()->HasDeathtouch();
}

bool CHoodedBlightfangCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

bool CHoodedBlightfangCard::SetPlaneswalkerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlaneswalkerCard* pPlaneswalker, Damage damage) const
{
	if (!pFromCard || !pPlaneswalker || !pFromCard->GetCardType().IsCreature() || !pFromCard->GetCardKeyword()->HasDeathtouch())
		return false;
	triggerContext.nValue1 = (DWORD)pPlaneswalker;
	return true;
}

bool CHoodedBlightfangCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pPlaneswalker = (CCard*)(DWORD)GetTriggerValue1(pAction);
	if (pPlaneswalker && pPlaneswalker->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pPlaneswalker, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CKaervekTheSpitefulCard::CKaervekTheSpitefulCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kaervek, the Spiteful"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(2))
{
	// Other creatures get -1/-1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))),
			Power(-1), Life(-1)));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CLilianasDevoteeCard::CLilianasDevoteeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Liliana's Devotee"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_nDeathTurn(-1)
{
	// Zombies you control get +1/+0.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Zombie), false),
				Power(+1), Life(+0)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, if a creature died this turn, you may pay {1}{B}. If you do, create a 2/2 black
	// Zombie creature token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetResolutionCost(_T("1") BLACK_MANA_TEXT);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLilianasDevoteeCard::SetTriggerContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLilianasDevoteeCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}

	AddDeathCounter(this, &CLilianasDevoteeCard::CountDeath, FALSE);
}

bool CLilianasDevoteeCard::CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDeathTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CLilianasDevoteeCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nDeathTurn == GetGame()->GetGameTurnNumber();
}

bool CLilianasDevoteeCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), ZOMBIE_P_TOKEN_NAME, ZOMBIE_P_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLilianasScroungerCard::CLilianasScroungerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Liliana's Scrounger"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_nDeathTurn(-1)
{
	// At the beginning of each end step, if a creature died this turn, you may put a loyalty counter on a Liliana
	// planeswalker you control.
	// Note: the first Liliana planeswalker you control (there is usually only one).
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLilianasScroungerCard::SetTriggerContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLilianasScroungerCard::BeforeLoyalty));
		AddAbility(cpAbility.GetPointer());
	}

	AddDeathCounter(this, &CLilianasScroungerCard::CountDeath, FALSE);
}

bool CLilianasScroungerCard::CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDeathTurn = GetGame()->GetGameTurnNumber();
	return false;
}

CCard* CLilianasScroungerCard::FindLiliana() const
{
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (PlaneswalkerTypeComparer(PlaneswalkerType::Liliana)(pBattlefield->GetAt(i)))
			return pBattlefield->GetAt(i);
	return NULL;
}

bool CLilianasScroungerCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nDeathTurn == GetGame()->GetGameTurnNumber() && FindLiliana() != NULL;
}

bool CLilianasScroungerCard::BeforeLoyalty(CAbilityAction* pAction)
{
	CCard* pLiliana = FindLiliana();
	if (pLiliana)
		CCardCounterModifier(LOYALTY_COUNTER, +1).ApplyTo(pLiliana);
	return true;
}

//____________________________________________________________________________
//
CLilianasStandardBearerCard::CLilianasStandardBearerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Liliana's Standard Bearer"), CardType::Creature, CREATURE_TYPE2(Zombie, Knight), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(1))
	, m_nTurn(-1)
	, m_nDeaths(0)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, draw X cards, where X is the number of creatures that died under your control this turn.
	AddEnterTrigger(this, &CLilianasStandardBearerCard::BeforeDraw);

	AddDeathCounter(this, &CLilianasStandardBearerCard::CountDeath, TRUE);
}

bool CLilianasStandardBearerCard::CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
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

bool CLilianasStandardBearerCard::BeforeDraw(CAbilityAction* pAction)
{
	int nX = m_nTurn == GetGame()->GetGameTurnNumber() ? m_nDeaths : 0;
	if (nX > 0)
		DrawCards(GetGame(), pAction->GetController(), nX);
	return true;
}

//____________________________________________________________________________
//
CLilianasStewardCard::CLilianasStewardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Liliana's Steward"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		BLACK_MANA_TEXT, Power(1), Life(2))
{
	// {T}, Sacrifice this creature: Target opponent discards a card. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			FALSE_CARD_COMPARER, TRUE));

	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLilianasStewardCard::BeforeDiscard));
	AddAbility(cpAbility.GetPointer());
}

bool CLilianasStewardCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		DiscardCards(GetGame(), pPlayer, 1);
	return false;
}

//____________________________________________________________________________
//
CMaskedBlackguardCard::CMaskedBlackguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Masked Blackguard"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// {2}{B}: This creature gets +1/+1 until end of turn.
	AddPumpAbility(this, _T("2") BLACK_MANA_TEXT, _T("{2}{B}: This creature gets +1/+1 until end of turn. Activates"),
		&CMaskedBlackguardCard::BeforePump);
}

bool CMaskedBlackguardCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 1);
	return true;
}

//____________________________________________________________________________
//
CSilversmoteGhoulCard::CSilversmoteGhoulCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Silversmote Ghoul"), CardType::Creature, CREATURE_TYPE2(Zombie, Vampire), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// At the beginning of your end step, if you gained 3 or more life this turn, return this card from your graveyard to
	// the battlefield tapped. (a trigger from the graveyard, as Arclight Phoenix)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep, FALSE));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetPlayableFrom(ZoneId::Graveyard);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSilversmoteGhoulCard::SetTriggerContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSilversmoteGhoulCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{B}, Sacrifice this creature: Draw a card.
	{
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("1") BLACK_MANA_TEXT, 1));
		cpAbility->AddSacrificeCost();
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSilversmoteGhoulCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetZoneId() == ZoneId::Graveyard && GetController()->GetLifeGainThisTurn() >= Life(3);
}

bool CSilversmoteGhoulCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return true;

	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others);
	pModifier.SetTapped(TRUE);
	pModifier.ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CSpiritOfMalevolenceCard::CSpiritOfMalevolenceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spirit of Malevolence"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// When this creature dies, each opponent loses 1 life and you gain 1 life.
	AddDiesTrigger(this, &CSpiritOfMalevolenceCard::BeforeDrain);
}

bool CSpiritOfMalevolenceCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

//____________________________________________________________________________
//
CThievesGuildEnforcerCard::CThievesGuildEnforcerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thieves' Guild Enforcer"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Whenever this creature or another Rogue you control enters, each opponent mills two cards.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Rogue), false));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThievesGuildEnforcerCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}

	// As long as an opponent has eight or more cards in their graveyard, this creature gets +2/+1 and has deathtouch.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new OpponentEightInGraveyardComparer),
				Power(+2), Life(+1)));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Deathtouch);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CThievesGuildEnforcerCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			Mill(GetGame()->GetPlayer(ip), 2);
	return true;
}

//____________________________________________________________________________
//
CVitoThornOfTheDuskRoseCard::CVitoThornOfTheDuskRoseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vito, Thorn of the Dusk Rose"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(3))
{
	// Whenever you gain life, target opponent loses that much life. (the life gained in nValue1)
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
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVitoThornOfTheDuskRoseCard::SetLifeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVitoThornOfTheDuskRoseCard::BeforeLoseLife));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{B}{B}: Creatures you control gain lifelink until end of turn.
	AddPumpAbility(this, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT,
		_T("{3}{B}{B}: Creatures you control gain lifelink until end of turn. Activates"),
		&CVitoThornOfTheDuskRoseCard::BeforeLifelink);
}

bool CVitoThornOfTheDuskRoseCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	if (nToLife <= nFromLife)
		return false;
	triggerContext.nValue1 = (DWORD)GET_INTEGER(nToLife - nFromLife);
	return true;
}

bool CVitoThornOfTheDuskRoseCard::BeforeLoseLife(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	int nLife = GetTriggerValue1(pAction);
	if (pPlayer && nLife > 0)
		LoseLife(this, pPlayer, nLife);
	return false;
}

bool CVitoThornOfTheDuskRoseCard::BeforeLifelink(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		GainCardKeyword(creatures.GetAt(i), CardKeyword::Lifelink);
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBarrinTolarianArchmageCard::CBarrinTolarianArchmageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Barrin, Tolarian Archmage"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
	, m_nReturnTurn(-1)
{
	// When Barrin enters, return up to one other target creature or planeswalker to its owner's hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBarrinTolarianArchmageCard::BeforeReturn, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(
		new AndCardComparer(NewCreatureOrPlaneswalkerComparer(), new NegateCardComparer(new SpecificCardComparer(this))));
	pTargeting->SetSubjectCount(0, 1);

	// At the beginning of your end step, if a permanent was put into your hand from the battlefield this turn, draw a card.
	AddStepTrigger(this, NodeId::EndStep, false, &CBarrinTolarianArchmageCard::SetTriggerContext, &CBarrinTolarianArchmageCard::BeforeDraw);

	{
		// Remembers the turn a permanent was put into your hand from the battlefield (it never triggers; any zone)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::Hand, FALSE, TRUE, FALSE));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBarrinTolarianArchmageCard::CountReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBarrinTolarianArchmageCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

bool CBarrinTolarianArchmageCard::CountReturn(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard && pCard->GetOwner() == GetController() && !pCard->GetCardType().IsToken())
		m_nReturnTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CBarrinTolarianArchmageCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nReturnTurn == GetGame()->GetGameTurnNumber();
}

bool CBarrinTolarianArchmageCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGhostlyPilfererCard::CGhostlyPilfererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ghostly Pilferer"), CardType::Creature, CREATURE_TYPE2(Spirit, Rogue), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Whenever this creature becomes untapped, you may pay {2}. If you do, draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
							   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetUntapEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetResolutionCost(_T("2"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGhostlyPilfererCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever an opponent casts a spell from anywhere other than their hand, draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Stack));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromOpponentsOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGhostlyPilfererCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGhostlyPilfererCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// Discard a card: This creature can't be blocked this turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));

		cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
		cpAbility->SetAbilityText(_T("Discard a card: This creature can't be blocked this turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGhostlyPilfererCard::BeforeUnblockable));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGhostlyPilfererCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && pFromZone && pFromZone->GetZoneId() != ZoneId::Hand;
}

bool CGhostlyPilfererCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CGhostlyPilfererCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE);
	return true;
}

//____________________________________________________________________________
//
CHistorianOfZhalfirCard::CHistorianOfZhalfirCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Historian of Zhalfir"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Whenever this creature attacks, if you control a Teferi planeswalker, draw a card.
	// Note: the condition is checked as it resolves.
	AddSelfAttackTrigger(this, &CHistorianOfZhalfirCard::BeforeDraw);
}

bool CHistorianOfZhalfirCard::BeforeDraw(CAbilityAction* pAction)
{
	CCardFilter teferi(_T("a Teferi planeswalker"), _T("Teferi planeswalkers"), new PlaneswalkerTypeComparer(PlaneswalkerType::Teferi));
	if (teferi.CountIncluded(pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKeenGlidemasterCard::CKeenGlidemasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Keen Glidemaster"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// {2}{U}: Target creature gains flying until end of turn.
	counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
			_T("2") BLUE_MANA_TEXT,
			Power(+0), Life(+0),
			CreatureKeyword::Flying, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable));

	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CLibraryLarcenistCard::CLibraryLarcenistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Library Larcenist"), CardType::Creature, CREATURE_TYPE2(Merfolk, Rogue), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(2))
{
	// Whenever this creature attacks, draw a card.
	AddSelfAttackTrigger(this, &CLibraryLarcenistCard::BeforeDraw);
}

bool CLibraryLarcenistCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMistralSingerCard::CMistralSingerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Mistral Singer"), CardType::Creature, CREATURE_TYPE(Siren), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Flying, prowess
	AddProwess(this);
}

//____________________________________________________________________________
//
CMysticSkyfishCard::CMysticSkyfishCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mystic Skyfish"), CardType::Creature, CREATURE_TYPE(Fish), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(1))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// Whenever you draw your second card each turn, this creature gains flying until end of turn.
	AddDrawContextTrigger(this, &CMysticSkyfishCard::SetDrawContext, &CMysticSkyfishCard::BeforeFlying);
}

bool CMysticSkyfishCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CMysticSkyfishCard::BeforeFlying(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 0, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CPursuedWhaleCard::CPursuedWhaleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pursued Whale"), CardType::Creature, CREATURE_TYPE(Whale), nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(8), Life(8))
{
	// When this creature enters, each opponent creates a 1/1 red Pirate creature token with "This token can't block" and
	// "Creatures you control attack each combat if able."
	AddEnterTrigger(this, &CPursuedWhaleCard::BeforeToken);

	// Spells your opponents cast that target this creature cost {3} more to cast.
	// Not implemented: the engine can't add a cost to a spell according to its targets.
}

bool CPursuedWhaleCard::BeforeToken(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			CTokenCreationModifier(GetGame(), _T("Pirate (B)"), 55174, 1).ApplyTo(GetGame()->GetPlayer(ip));
	return true;
}

//____________________________________________________________________________
//
CRoamingGhostlightCard::CRoamingGhostlightCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Roaming Ghostlight"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, return up to one target non-Spirit creature to its owner's hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRoamingGhostlightCard::BeforeReturn, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Spirit), false)));
	pTargeting->SetSubjectCount(0, 1);
}

bool CRoamingGhostlightCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CShacklegeistCard::CShacklegeistCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Shacklegeist"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(2))
	, m_SpiritFilter(_T("a Spirit"), _T("Spirits"), new CreatureTypeComparer(CREATURE_TYPE(Spirit), false))
{
	// This creature can block only creatures with flying.
	GetCreatureKeyword()->AddCanOnlyBlockFlying(FALSE);

	// Tap two untapped Spirits you control: Tap target creature you don't control.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			new AnyCreatureComparer, FALSE));

	cpAbility->GetCost().AddTapCardCost(2, &m_SpiritFilter);
	cpAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(TRUE));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CShipwreckDowserCard::CShipwreckDowserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shipwreck Dowser"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Prowess
	AddProwess(this);

	// When this creature enters, return target instant or sorcery card from your graveyard to your hand. (as Gravedigger)
	typedef
		TTriggeredTargetAbility< CTriggeredMoveCardAbility, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTargeting().GetSubjectCardFilter().SetThisCardsControllerOnly(this);
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
	cpAbility->GetMoveCardModifier().SetFromZone(ZoneId::Graveyard);
	cpAbility->GetMoveCardModifier().SetToZone(ZoneId::Hand);
	cpAbility->AddAbilityTag(AbilityTag(ZoneId::Graveyard, ZoneId::Hand));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CSpinedMegalodonCard::CSpinedMegalodonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spined Megalodon"), CardType::Creature, CREATURE_TYPE(Shark), nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(7))
{
	// Hexproof
	GetCardKeyword()->AddHexproof(FALSE);

	// Whenever this creature attacks, scry 1.
	AddSelfAttackTrigger(this, &CSpinedMegalodonCard::BeforeScry);
}

bool CSpinedMegalodonCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CStormwingEntityCard::CStormwingEntityCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Stormwing Entity"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
	, m_nCastTurn(-1)
{
	// This spell costs {2}{U} less to cast if you've cast an instant or sorcery spell this turn. (a second, cheaper spell,
	// as Academy Journeymage)
	{
		counted_ptr<CSpell> cpSpell(
			::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("1") BLUE_MANA_TEXT, TRUE));
		cpSpell->SetMainSpell(FALSE);
		AddPlayableIf(this, cpSpell.GetPointer(), &CStormwingEntityCard::CastInstantOrSorcery);
		AddSpell(cpSpell.GetPointer());
	}
	{
		// Remembers the turn you cast an instant or sorcery spell (it never triggers; any zone)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
			ZoneId::_AllZones, ZoneId::Stack, FALSE, TRUE, FALSE));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStormwingEntityCard::CountCast));
		AddAbility(cpAbility.GetPointer());
	}

	// Flying, prowess
	AddProwess(this);

	// When this creature enters, scry 2.
	AddEnterTrigger(this, &CStormwingEntityCard::BeforeScry);
}

bool CStormwingEntityCard::CountCast(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard && moveType == MoveType::Cast && pCard->GetController() == GetController() &&
		CardTypeComparer(CardType::Instant | CardType::Sorcery, false)(pCard))
		m_nCastTurn = GetGame()->GetGameTurnNumber();
	return false;
}

BOOL CStormwingEntityCard::CastInstantOrSorcery(BOOL bIncludeTricks)
{
	return m_nCastTurn == GetGame()->GetGameTurnNumber();
}

bool CStormwingEntityCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTeferisProtegeCard::CTeferisProtegeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Teferi's Protege"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// {1}{U}, {T}: Draw a card, then discard a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLUE_MANA_TEXT));

	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("{1}{U}, {T}: Draw a card, then discard a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTeferisProtegeCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CTeferisProtegeCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTeferisWavecasterCard::CTeferisWavecasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Teferi's Wavecaster"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, you may search your library and/or graveyard for a card named Teferi, Timeless Voyager,
	// reveal it, and put it into your hand. If you search your library this way, shuffle.
	AddEnterTrigger(this, &CTeferisWavecasterCard::BeforeSearch, true);
}

bool CTeferisWavecasterCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchNamedCardToHand(pAction->GetController(), _T("Teferi, Timeless Voyager"));
	return true;
}

//____________________________________________________________________________
//
CTideSkimmerCard::CTideSkimmerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Tide Skimmer"), CardType::Creature, CREATURE_TYPE(Drake), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(3))
	, m_nTurn(-1)
	, m_nFlyers(0)
{
	// Whenever you attack with two or more creatures with flying, draw a card. (it triggers with the second attacking
	// creature with flying of the turn)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTideSkimmerCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTideSkimmerCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CTideSkimmerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	if (!pCreature || !pCreature->GetCreatureKeyword()->Flying())
		return false;

	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nFlyers = 0;
	}
	return ++m_nFlyers == 2;
}

bool CTideSkimmerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTolarianKrakenCard::CTolarianKrakenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tolarian Kraken"), CardType::Creature, CREATURE_TYPE(Kraken), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(6))
{
	// Whenever you draw a card, you may pay {1}. When you do, you may tap or untap target creature.
	// Partial: the target is chosen as it triggers, and it's tapped if it's untapped or untapped if it's tapped.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTolarianKrakenCard::BeforeTapUntap));
	AddAbility(cpAbility.GetPointer());
}

bool CTolarianKrakenCard::BeforeTapUntap(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (pCard)
		CCardOrientationModifier(pCard->GetOrientation()->IsTapped() ? FALSE : TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CTomeAnimaCard::CTomeAnimaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tome Anima"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// This creature can't be blocked as long as you've drawn two or more cards this turn.
	// Partial: a trigger on your second draw of the turn makes it unblockable this turn (it uses the stack; only the
	// draws while it's on the battlefield count).
	AddDrawContextTrigger(this, &CTomeAnimaCard::SetDrawContext, &CTomeAnimaCard::BeforeUnblockable);
}

bool CTomeAnimaCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CTomeAnimaCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE);
	return true;
}

//____________________________________________________________________________
//
CWakerOfWavesCard::CWakerOfWavesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Waker of Waves"), CardType::Creature, CREATURE_TYPE(Whale), nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(7), Life(7))
	, m_SelfFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	// Creatures your opponents control get -1/-0.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(-1), Life(+0)));
		cpAbility->SetAffectOpponentCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{U}, Discard this card: Look at the top two cards of your library. Put one of them into your hand and the other
	// into your graveyard. (an ability from the hand, as Tetzimoc)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLUE_MANA_TEXT));

		cpAbility->SetPlayableFrom(ZoneId::Hand);
		cpAbility->GetCost().AddDiscardCardCost(1, &m_SelfFilter);
		cpAbility->SetAbilityText(_T("{1}{U}, Discard this card: Look at the top two cards of your library. Put one of them into your hand and the other into your graveyard. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWakerOfWavesCard::BeforeLook));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CWakerOfWavesCard::BeforeLook(CAbilityAction* pAction)
{
	// One card into the hand, the other into the graveyard (as Ral, Izzet Viceroy)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 2, CZoneModifier::RoleType::PrimaryPlayer);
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

//____________________________________________________________________________
//
CAlpineHoundmasterCard::CAlpineHoundmasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Alpine Houndmaster"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, you may search your library for a card named Alpine Watchdog and/or a card named Igneous
	// Cur, reveal them, put them into your hand, then shuffle.
	AddEnterTrigger(this, &CAlpineHoundmasterCard::BeforeSearch, true);

	// Whenever this creature attacks, it gets +X/+0 until end of turn, where X is the number of other attacking creatures.
	AddSelfAttackTrigger(this, &CAlpineHoundmasterCard::BeforePump);
}

bool CAlpineHoundmasterCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	SearchLibraryNamedToHand(pController, _T("Alpine Watchdog"));
	SearchLibraryNamedToHand(pController, _T("Igneous Cur"));
	pController->GetZoneById(ZoneId::Library)->Shuffle();
	return true;
}

bool CAlpineHoundmasterCard::BeforePump(CAbilityAction* pAction)
{
	int nOthers = CountAttackingCreatures(GetGame(), pAction->GetController()) - (IsAttacking() ? 1 : 0);
	if (nOthers > 0)
		PumpCreature(this, nOthers, 0);
	return true;
}

//____________________________________________________________________________
//
CChromeReplicatorCard::CChromeReplicatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chrome Replicator"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("5"), Power(4), Life(4))
{
	// When this creature enters, if you control two or more nonland, nontoken permanents with the same name as one
	// another, create a 4/4 colorless Construct artifact creature token.
	AddEnterIfTrigger(this, &CChromeReplicatorCard::SetEnterContext, &CChromeReplicatorCard::BeforeToken);
}

bool CChromeReplicatorCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	std::vector<CString> names;
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsLand() || pCard->GetCardType().IsToken())
			continue;

		CString strName = pCard->GetPrintedCardName();
		for (size_t n = 0; n < names.size(); ++n)
			if (names[n] == strName)
				return true;
		names.push_back(strName);
	}
	return false;
}

bool CChromeReplicatorCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Construct (E)"), 55175, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CConclaveMentorCard::CConclaveMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Conclave Mentor"), CardType::Creature, CREATURE_TYPE2(Centaur, Cleric), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
	, m_bAdding(FALSE)
{
	// If one or more +1/+1 counters would be put on a creature you control, that many plus one +1/+1 counters are put on
	// that creature instead.
	// Partial: there are no replacement effects on counters; one more counter is put right after (without the stack;
	// m_bAdding keeps that counter from doing it again).
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CConclaveMentorCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, you gain life equal to its power.
	AddDiesTrigger(this, &CConclaveMentorCard::BeforeGainLife);
}

bool CConclaveMentorCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int nOld, int nNew)
{
	if (m_bAdding || !pFromCard || nNew <= nOld || CString(name) != _T("+1/+1"))
		return false;
	if (pFromCard->GetZoneId() != ZoneId::Battlefield || !pFromCard->GetCardType().IsCreature())
		return false;

	m_bAdding = TRUE;
	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pFromCard);
	m_bAdding = FALSE;
	return false;
}

bool CConclaveMentorCard::BeforeGainLife(CAbilityAction* pAction)
{
	int nPower = GET_INTEGER(GetLastKnownPower());
	if (nPower > 0)
		GainLife(this, pAction->GetController(), nPower);
	return true;
}

//____________________________________________________________________________
//
CDireFleetWarmongerCard::CDireFleetWarmongerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dire Fleet Warmonger"), CardType::Creature, CREATURE_TYPE2(Orc, Pirate), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// At the beginning of combat on your turn, you may sacrifice another creature. If you do, this creature gets +2/+2
	// and gains trample until end of turn.
	AddStepTrigger<CDireFleetWarmongerCard>(this, NodeId::BeginningOfCombatStep, true, NULL, &CDireFleetWarmongerCard::BeforeSacrifice);
}

bool CDireFleetWarmongerCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = m_OtherCreatureFilter.CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return true;

	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_OtherCreatureFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (m_OtherCreatureFilter.CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
		PumpCreature(this, 2, 2, CreatureKeyword::Trample);
	return true;
}

//____________________________________________________________________________
//
CForgottenSentinelCard::CForgottenSentinelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Forgotten Sentinel"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("4"), Power(4), Life(3))
{
	// This creature enters tapped.
	SetIntoPlayTapped();
}

//____________________________________________________________________________
//
CIndulgingPatricianCard::CIndulgingPatricianCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Indulging Patrician"), CardType::Creature, CREATURE_TYPE2(Vampire, Noble), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(4))
{
	// Flying, lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// At the beginning of your end step, if you gained 3 or more life this turn, each opponent loses 3 life.
	AddStepTrigger(this, NodeId::EndStep, false, &CIndulgingPatricianCard::SetTriggerContext, &CIndulgingPatricianCard::BeforeLoseLife);
}

bool CIndulgingPatricianCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->GetLifeGainThisTurn() >= Life(3);
}

bool CIndulgingPatricianCard::BeforeLoseLife(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 3, FALSE);
	return true;
}

//____________________________________________________________________________
//
CLeafkinAvengerCard::CLeafkinAvengerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Leafkin Avenger"), CardType::Creature, CREATURE_TYPE2(Elemental, Druid), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(3))
{
	// {T}: Add {G} for each creature with power 4 or greater you control. (the mana is added in its resolution, as Nyx
	// Lotus)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Add {G} for each creature with power 4 or greater you control"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLeafkinAvengerCard::BeforeMana));
		AddAbility(cpAbility.GetPointer());
	}

	// {7}{R}: This creature deals damage equal to its power to target player or planeswalker.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("7") RED_MANA_TEXT,
				new CardTypeComparer(CardType::Planeswalker, false), TRUE));

		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLeafkinAvengerCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CLeafkinAvengerCard::BeforeMana(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCardFilter big(_T("a creature with power 4 or greater"), _T("creatures with power 4 or greater"),
		new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::greater_equal<int>>(4)));
	int nCount = big.CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());

	CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(GREEN_MANA_TEXT));
	for (int i = 0; i < nCount; ++i)
		pModifier.ApplyTo(pController);
	return true;
}

bool CLeafkinAvengerCard::BeforeDamage(CAbilityAction* pAction)
{
	int nPower = GET_INTEGER(GetPower());
	if (nPower > 0)
		DealDamageToAnyTarget(this, pAction, nPower);
	return false;
}

//____________________________________________________________________________
//
CNiambiEsteemedSpeakerCard::CNiambiEsteemedSpeakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Niambi, Esteemed Speaker"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Cleric), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(1))
	, m_LegendaryFilter(_T("a legendary card"), _T("legendary cards"), new CardTypeComparer(CardType::Legendary, false))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When Niambi enters, you may return another target creature you control to its owner's hand. If you do, you gain life
	// equal to that creature's mana value.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CNiambiEsteemedSpeakerCard::BeforeReturn, true, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();

	// {1}{W}{U}, {T}, Discard a legendary card: Draw two cards.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, 2));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddDiscardCardCost(1, &m_LegendaryFilter);
	AddAbility(cpAbility.GetPointer());
}

bool CNiambiEsteemedSpeakerCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = GetTargetCreature(pAction);
	if (!pCard)
		return false;

	int nManaValue = (int)pCard->GetConvertedManaCost();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Hand && nManaValue > 0)
		GainLife(this, pAction->GetController(), nManaValue);
	return false;
}

//____________________________________________________________________________
//
CObsessiveStitcherCard::CObsessiveStitcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Obsessive Stitcher"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(0), Life(3))
{
	// {T}: Draw a card, then discard a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));

		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("{T}: Draw a card, then discard a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CObsessiveStitcherCard::BeforeLoot));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{U}{B}, {T}, Sacrifice this creature: Return target creature card from your graveyard to the battlefield.
	{
		counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this,
				_T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT,
				new AnyCreatureComparer,
				ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));

		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CObsessiveStitcherCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRadhaHeartOfKeldCard::CRadhaHeartOfKeldCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Radha, Heart of Keld"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
	, m_DuringYourTurn(this)
{
	// During your turn, Radha has first strike. (CDuringYourTurnSupport, as War of the Spark)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+0), Life(+0), CreatureKeyword::FirstStrike));
	AddAbility(cpAbility.GetPointer());
	m_DuringYourTurn.Add(cpAbility.GetPointer());
	m_DuringYourTurn.AddTurnTriggers();

	// You may look at the top card of your library any time, and you may play lands from the top of your library.
	// Not implemented: the engine can't play cards from the top of the library.

	// {4}{R}{G}: Radha gets +X/+X until end of turn, where X is the number of lands you control.
	AddPumpAbility(this, _T("4") RED_MANA_TEXT GREEN_MANA_TEXT,
		_T("{4}{R}{G}: Radha gets +X/+X until end of turn, where X is the number of lands you control. Activates"),
		&CRadhaHeartOfKeldCard::BeforePump);
}

bool CRadhaHeartOfKeldCard::BeforePump(CAbilityAction* pAction)
{
	int nLands = CCardFilter::GetFilter(_T("lands"))->CountIncluded(pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nLands > 0)
		PumpCreature(this, nLands, nLands);
	return true;
}

//____________________________________________________________________________
//
CRinAndSeriInseparableCard::CRinAndSeriInseparableCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rin and Seri, Inseparable"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dog, Cat), nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	// Whenever you cast a Dog spell, create a 1/1 green Cat creature token.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Dog), false));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRinAndSeriInseparableCard::BeforeCat));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you cast a Cat spell, create a 1/1 white Dog creature token.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Cat), false));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRinAndSeriInseparableCard::BeforeDog));
		AddAbility(cpAbility.GetPointer());
	}

	// {R}{G}{W}, {T}: Rin and Seri deals damage to any target equal to the number of Dogs you control. You gain life equal
	// to the number of Cats you control.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT,
				NewCreatureOrPlaneswalkerComparer(), TRUE));

		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRinAndSeriInseparableCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRinAndSeriInseparableCard::BeforeCat(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Cat (B)"), 2708, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CRinAndSeriInseparableCard::BeforeDog(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Dog (A)"), 55176, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CRinAndSeriInseparableCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();

	CCountedCardContainer dogs, cats;
	GetCreaturesOfType(GetGame(), pController, CREATURE_TYPE(Dog), dogs);
	GetCreaturesOfType(GetGame(), pController, CREATURE_TYPE(Cat), cats);

	if (dogs.GetSize() > 0)
		DealDamageToAnyTarget(this, pAction, dogs.GetSize());
	if (cats.GetSize() > 0)
		GainLife(this, pController, cats.GetSize());
	return false;
}

//____________________________________________________________________________
//
CSparkhunterMasticoreCard::CSparkhunterMasticoreCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sparkhunter Masticore"), CardType::_ArtifactCreature, CREATURE_TYPE(Masticore), nID,
		_T("3"), Power(3), Life(4))
	, m_PlaneswalkerFilter(_T("a planeswalker"), _T("planeswalkers"), new CardTypeComparer(CardType::Planeswalker, false))
{
	// As an additional cost to cast this spell, discard a card.
	GetSpells().GetAt(0)->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));

	// Protection from planeswalkers (as Mistmeadow Skulk)
	GetCardKeyword()->AddSpecialProtection(FALSE, &m_PlaneswalkerFilter);

	// {1}: This creature deals 1 damage to target planeswalker.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"),
				new CardTypeComparer(CardType::Planeswalker, false), FALSE));

		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSparkhunterMasticoreCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}: This creature gains indestructible until end of turn.
	AddPumpAbility(this, _T("3"), _T("{3}: This creature gains indestructible until end of turn. Activates"),
		&CSparkhunterMasticoreCard::BeforeIndestructible);
}

bool CSparkhunterMasticoreCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreatureOrPlaneswalker(this, pCard, 1);
	return false;
}

bool CSparkhunterMasticoreCard::BeforeIndestructible(CAbilityAction* pAction)
{
	GainCardKeyword(this, CardKeyword::Indestructible);
	return true;
}

//____________________________________________________________________________
//
CTwinbladeAssassinsCard::CTwinbladeAssassinsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Twinblade Assassins"), CardType::Creature, CREATURE_TYPE2(Elf, Assassin), nID,
		_T("3") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(4))
	, m_nDeathTurn(-1)
{
	// At the beginning of your end step, if a creature died this turn, draw a card.
	AddStepTrigger(this, NodeId::EndStep, false, &CTwinbladeAssassinsCard::SetTriggerContext, &CTwinbladeAssassinsCard::BeforeDraw);

	AddDeathCounter(this, &CTwinbladeAssassinsCard::CountDeath, FALSE);
}

bool CTwinbladeAssassinsCard::CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDeathTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CTwinbladeAssassinsCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nDeathTurn == GetGame()->GetGameTurnNumber();
}

bool CTwinbladeAssassinsCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CWatcherOfTheSpheresCard::CWatcherOfTheSpheresCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Watcher of the Spheres"), CardType::Creature, CREATURE_TYPE2(Bird, Wizard), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Creature spells with flying you cast cost {1} less to cast.
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this,
				new AndCardComparer(new CardTypeComparer(CardType::Creature, false),
					new CreatureKeywordComparer(CreatureKeyword::Flying, false)),
				_T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever another creature you control with flying enters, this creature gets +1/+1 until end of turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false)));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWatcherOfTheSpheresCard::BeforePump));
		cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CWatcherOfTheSpheresCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 1);
	return true;
}

//____________________________________________________________________________
//
#define SOUL_COUNTER	_T("soul counter")
// (PAGE_COUNTER is defined in MagicCore.h)

//____________________________________________________________________________
//
CChromaticOrreryCard::CChromaticOrreryCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Chromatic Orrery"), CardType::_LegendaryArtifact, nID,
		_T("7"), AbilityType::Artifact)
{
	// You may spend mana as though it were mana of any color.
	// Not implemented: the engine can't spend mana as though it were mana of another color.

	// {T}: Add {C}{C}{C}{C}{C}.
	AddTapManaAbility(this, _T("5"));

	// {5}, {T}: Draw a card for each color among permanents you control.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5")));

	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("{5}, {T}: Draw a card for each color among permanents you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChromaticOrreryCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CChromaticOrreryCard::BeforeDraw(CAbilityAction* pAction)
{
	int nMask = GetColorsAmongPermanents(pAction->GetController());
	int nColors = 0;
	for (int c = 0; c < 5; ++c)
		if (nMask & (1 << c))
			++nColors;
	if (nColors > 0)
		DrawCards(GetGame(), pAction->GetController(), nColors);
	return true;
}

//____________________________________________________________________________
//
CMaleficScytheCard::CMaleficScytheCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Malefic Scythe"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Artifact)
	, m_pBonusCreature(NULL)
	, m_nBonus(0)
{
	// This Equipment enters with a soul counter on it.
	GetCounterContainer()->ScheduleCounter(SOUL_COUNTER, 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Equipped creature gets +1/+1 for each soul counter on this Equipment. Equip {1}
	// (the bonus is applied as the equip ability resolves: the soul counters can't change while it's attached, since they
	// are only put when the equipped creature dies; it's removed when the Equipment is attached to another creature or
	// leaves the battlefield)
	{
		counted_ptr<CEquipAbility> cpAbility(
			::CreateObject<CEquipAbility>(this, _T("1")));

		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMaleficScytheCard::BeforeEquip));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever equipped creature dies, put a soul counter on this Equipment.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMaleficScytheCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMaleficScytheCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// (removes the bonus when the Equipment leaves the battlefield)
	AddLeaveTrigger(this, &CMaleficScytheCard::BeforeLeave);
}

void CMaleficScytheCard::RemoveBonus()
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(m_pBonusCreature);
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield && m_nBonus > 0)
	{
		CPowerModifier(Power(-m_nBonus), FALSE).ApplyTo(pCreature);
		CLifeModifier(Life(-m_nBonus), this, PreventableType::NotPreventable, DamageType::NotDealingDamage, FALSE).ApplyTo(pCreature);
	}
	m_pBonusCreature = NULL;
	m_nBonus = 0;
}

bool CMaleficScytheCard::BeforeEquip(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield)
		return true;

	RemoveBonus();

	int nSouls = GetCounterContainer()->GetCounter(SOUL_COUNTER)->GetCount();
	if (nSouls > 0)
	{
		CPowerModifier(Power(nSouls), FALSE).ApplyTo(pCreature);
		CLifeModifier(Life(nSouls), this, PreventableType::NotPreventable, DamageType::NotDealingDamage, FALSE).ApplyTo(pCreature);
	}
	m_pBonusCreature = pCreature;
	m_nBonus = nSouls;
	return true;
}

bool CMaleficScytheCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard != m_pBonusCreature)
		return false;

	// The creature is gone (with its bonus)
	m_pBonusCreature = NULL;
	return true;
}

bool CMaleficScytheCard::BeforeCounter(CAbilityAction* pAction)
{
	m_nBonus = 0;
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(SOUL_COUNTER, +1).ApplyTo(this);
	return true;
}

bool CMaleficScytheCard::BeforeLeave(CAbilityAction* pAction)
{
	RemoveBonus();
	return true;
}

//____________________________________________________________________________
//
CMazemindTomeCard::CMazemindTomeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mazemind Tome"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// {T}, Put a page counter on this artifact: Scry 1.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));

		cpAbility->AddTapCost();
		cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(PAGE_COUNTER), +1);
		cpAbility->SetAbilityText(_T("{T}, Put a page counter on this artifact: Scry 1. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMazemindTomeCard::BeforeScry));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, {T}, Put a page counter on this artifact: Draw a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));

		cpAbility->AddTapCost();
		cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(PAGE_COUNTER), +1);
		cpAbility->SetAbilityText(_T("{2}, {T}, Put a page counter on this artifact: Draw a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMazemindTomeCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// When there are four or more page counters on this artifact, exile it. If you do, you gain 4 life.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMazemindTomeCard::SetCounterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMazemindTomeCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMazemindTomeCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

bool CMazemindTomeCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CMazemindTomeCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int nOld, int nNew)
{
	return pFromCard == this && CString(name) == PAGE_COUNTER && nOld < 4 && nNew >= 4;
}

bool CMazemindTomeCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	if (GetZoneId() == ZoneId::Exile)
		GainLife(this, pAction->GetController(), 4);
	return true;
}

//____________________________________________________________________________
//
CWitchsCauldronCard::CWitchsCauldronCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Witch's Cauldron"), CardType::Artifact, nID,
		BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// {1}{B}, {T}, Sacrifice a creature: You gain 1 life and draw a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));

	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetAbilityText(_T("{1}{B}, {T}, Sacrifice a creature: You gain 1 life and draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWitchsCauldronCard::BeforeResolution));
	AddAbility(cpAbility.GetPointer());
}

bool CWitchsCauldronCard::BeforeResolution(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
