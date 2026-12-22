#include "stdafx.h"
#include "CardTokens2.h"

#define new DEBUG_NEW

#define DEFINE_TOKEN(T)	\
	if (!_tcsicmp(strTokenName, _T(#T))) { cpCard = counted_ptr<CCard>(new T(pGame, uID)); break; }

//____________________________________________________________________________
//
counted_ptr<CCard> CreateToken(CGame* pGame, LPCTSTR strTokenName, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_TOKEN(CAngelJToken);
		DEFINE_TOKEN(CAngelKToken);
		DEFINE_TOKEN(CAngelLToken);
		DEFINE_TOKEN(CAshayaTheAwokenWorldToken);
		DEFINE_TOKEN(CBearCToken);
		DEFINE_TOKEN(CBeastOToken);
		DEFINE_TOKEN(CBeastPToken);
		DEFINE_TOKEN(CBirdLToken);
		DEFINE_TOKEN(CCatFToken);
		DEFINE_TOKEN(CClericBToken);
		DEFINE_TOKEN(CConstructAToken);
		DEFINE_TOKEN(CDemonDToken);
		DEFINE_TOKEN(CDemonEToken);
		DEFINE_TOKEN(CDevilAToken);
		DEFINE_TOKEN(CDjinnMonkAToken);
		DEFINE_TOKEN(CDragonHToken);
		DEFINE_TOKEN(CDragonIToken);
		DEFINE_TOKEN(CDragonJToken);
		DEFINE_TOKEN(CEldraziAToken);
		DEFINE_TOKEN(CEldraziScionAToken);
		DEFINE_TOKEN(CEldraziScionBToken);
		DEFINE_TOKEN(CEldraziScionCToken);
		DEFINE_TOKEN(CEldraziScionDToken);
		DEFINE_TOKEN(CEldraziScionEToken);
		DEFINE_TOKEN(CEldraziScionFToken);
		DEFINE_TOKEN(CAwakenedLandToken);
		DEFINE_TOKEN(CElementalXToken);
		DEFINE_TOKEN(CElementalYToken);
		DEFINE_TOKEN(CElementalZToken);
		DEFINE_TOKEN(CElementalZAToken);
		DEFINE_TOKEN(CElementalZBToken);
		DEFINE_TOKEN(CElephantEToken);
		DEFINE_TOKEN(CElfWarriorDToken);
		DEFINE_TOKEN(CGoblinNToken);
		DEFINE_TOKEN(CGoblinOToken);
		DEFINE_TOKEN(CGoblinPToken);
		DEFINE_TOKEN(CGoblinQToken);
		DEFINE_TOKEN(CHumanClericAToken);
		DEFINE_TOKEN(CHumanSoldierAToken);
		DEFINE_TOKEN(CHydraAToken);
		DEFINE_TOKEN(CInsectIToken);
		DEFINE_TOKEN(CInsectJToken);
		DEFINE_TOKEN(CKnightAllyAToken);
		DEFINE_TOKEN(CKorAllyAToken);
		DEFINE_TOKEN(CKnightEToken);
		DEFINE_TOKEN(CMonkAToken);
		DEFINE_TOKEN(COctopusAToken);
		DEFINE_TOKEN(COgreAToken);
		DEFINE_TOKEN(COozeFToken);
		DEFINE_TOKEN(CPlantBToken);
		DEFINE_TOKEN(CPlantCToken);
		DEFINE_TOKEN(CSliverDToken);
		DEFINE_TOKEN(CSnakeHToken);
		DEFINE_TOKEN(CSnakeIToken);
		DEFINE_TOKEN(CSoldierRToken);
		DEFINE_TOKEN(CSoldierSToken);
		DEFINE_TOKEN(CSphinxAToken);
		DEFINE_TOKEN(CSpiderDToken);
		DEFINE_TOKEN(CSpiritOToken);
		DEFINE_TOKEN(CSpiritPToken);
		DEFINE_TOKEN(CSpiritQToken);
		DEFINE_TOKEN(CSpiritRToken);
		DEFINE_TOKEN(CSpiritSToken);
		DEFINE_TOKEN(CSpiritWarriorAToken);
		DEFINE_TOKEN(CSquidAToken);
		DEFINE_TOKEN(CSquirrelEToken);
		DEFINE_TOKEN(CThopterDToken);
		DEFINE_TOKEN(CThopterEToken);
		DEFINE_TOKEN(CTreefolkWarriorAToken)
		DEFINE_TOKEN(CVampireDToken);
		DEFINE_TOKEN(CVampireKnightAToken);
		DEFINE_TOKEN(CWarriorAToken);
		DEFINE_TOKEN(CWarriorBToken);
		DEFINE_TOKEN(CWarriorCToken);
		DEFINE_TOKEN(CWarriorDToken);
		DEFINE_TOKEN(CWolfKToken);
		DEFINE_TOKEN(CWolfLToken);
		DEFINE_TOKEN(CZombieHorrorAToken);
		DEFINE_TOKEN(CZombiePToken);
		DEFINE_TOKEN(CZombieQToken);
		DEFINE_TOKEN(CZombieRToken);
		DEFINE_TOKEN(CZombieSToken);
		DEFINE_TOKEN(CZombieTToken);
		DEFINE_TOKEN(CZombieUToken);
		DEFINE_TOKEN(CZombieVToken);
		DEFINE_TOKEN(CClueAToken);
		DEFINE_TOKEN(CHumanDToken);
		DEFINE_TOKEN(CEldraziHorrorAToken);
		DEFINE_TOKEN(CSpiderEToken);
		DEFINE_TOKEN(CHumanWizardAToken);
		DEFINE_TOKEN(CServoAToken);
		DEFINE_TOKEN(CConstructBToken);
		DEFINE_TOKEN(CBeastQToken);
		DEFINE_TOKEN(CEtheriumCellToken);
		DEFINE_TOKEN(CWarriorEToken);
		DEFINE_TOKEN(CWurmIToken);
		DEFINE_TOKEN(CBeastRToken);
		DEFINE_TOKEN(CHippoCToken);
		DEFINE_TOKEN(CCatGToken);
		DEFINE_TOKEN(CSnakeJToken);
		DEFINE_TOKEN(CHorseAToken);
		DEFINE_TOKEN(CInsectKToken);
		DEFINE_TOKEN(CTreasureToken);
		DEFINE_TOKEN(CDinosaurAToken);
		DEFINE_TOKEN(CPirateAToken);
		DEFINE_TOKEN(CIllusionCToken);
		DEFINE_TOKEN(CVampireEToken);
		DEFINE_TOKEN(CMerfolkAToken);
		DEFINE_TOKEN(CElementalZCToken);
		DEFINE_TOKEN(CConstructCToken);
		DEFINE_TOKEN(CClericCToken);
		DEFINE_TOKEN(CDemonFToken);
		DEFINE_TOKEN(CNightmareHorrorAToken);
		DEFINE_TOKEN(CKaroxBladewingToken);
		DEFINE_TOKEN(CZombieKnightToken);
		DEFINE_TOKEN(CAvatarAToken);
		DEFINE_TOKEN(COxAToken);
		DEFINE_TOKEN(CAngelMToken);
		DEFINE_TOKEN(CSoldierTToken);
		DEFINE_TOKEN(CElfKnightAToken);
		DEFINE_TOKEN(CBirdIllusionAToken);
		DEFINE_TOKEN(CInsectLToken);
		DEFINE_TOKEN(CBeastSToken);
		DEFINE_TOKEN(CFrogLizardAToken);
		DEFINE_TOKEN(CSphinxBToken);
		DEFINE_TOKEN(CCentaurEToken);
		DEFINE_TOKEN(COozeGToken);
		DEFINE_TOKEN(CIllusionDToken);
		DEFINE_TOKEN(CZombieArmyAToken);
		DEFINE_TOKEN(CWizardAToken);
		DEFINE_TOKEN(CWallCToken);
		DEFINE_TOKEN(CAssassinAToken);
		DEFINE_TOKEN(CSpiritTToken);
		DEFINE_TOKEN(CSoldierUToken);
		DEFINE_TOKEN(CCitizenBToken);
		DEFINE_TOKEN(CZombieWarriorAToken);
		DEFINE_TOKEN(CVojaFriendtoElvesToken);
		DEFINE_TOKEN(CElementalBirdAToken);
		DEFINE_TOKEN(CAjanisPridemateToken);
		DEFINE_TOKEN(CGolemFToken);
		DEFINE_TOKEN(CFoodToken);
		DEFINE_TOKEN(CGoldToken);
		DEFINE_TOKEN(CBloodToken);
		DEFINE_TOKEN(CPowerstoneToken);
		DEFINE_TOKEN(CMapToken);
		DEFINE_TOKEN(CLanderToken);
		DEFINE_TOKEN(CShardToken);
		DEFINE_TOKEN(CWalkerToken);
		DEFINE_TOKEN(CDwarfAToken);
		DEFINE_TOKEN(CWolfMToken);
		DEFINE_TOKEN(CFaerieAToken);
		DEFINE_TOKEN(CHumanWarriorAToken);
		DEFINE_TOKEN(CHumanClericBToken);
		DEFINE_TOKEN(CHumanRogueAToken);
		DEFINE_TOKEN(CMouseAToken);
		DEFINE_TOKEN(CGiantACToken);
		DEFINE_TOKEN(CBoarCToken);
		DEFINE_TOKEN(CNightmareAToken);
		DEFINE_TOKEN(CKrakenBToken);
		DEFINE_TOKEN(CWallDToken);
		DEFINE_TOKEN(CSatyrAToken);
		DEFINE_TOKEN(CElementalZDToken);
		DEFINE_TOKEN(CPegasusDToken);
		DEFINE_TOKEN(CReflectionCToken);
		DEFINE_TOKEN(CTentacleAToken);
		DEFINE_TOKEN(CSharkAToken);
		DEFINE_TOKEN(CKrakenCToken);
		DEFINE_TOKEN(CDinosaurBToken);
		DEFINE_TOKEN(CDinosaurBeastAToken);
		DEFINE_TOKEN(CCatBirdAToken);
		DEFINE_TOKEN(CWeirdAToken);
		DEFINE_TOKEN(CGoblinWizardAToken);
		DEFINE_TOKEN(CCatHToken);
		DEFINE_TOKEN(CPirateBToken);
		DEFINE_TOKEN(CConstructEToken);
		DEFINE_TOKEN(CDogAToken);
		DEFINE_TOKEN(CKorWarriorAToken);
		DEFINE_TOKEN(CCatBeastAToken);
		DEFINE_TOKEN(CAngelWarriorAToken);
		DEFINE_TOKEN(CIllusionEToken);
		DEFINE_TOKEN(CCatIToken);
		DEFINE_TOKEN(CGoblinConstructAToken);
		DEFINE_TOKEN(CHydraBToken);
		DEFINE_TOKEN(CTrollWarriorAToken);
		DEFINE_TOKEN(CHumanWarriorBToken);
		DEFINE_TOKEN(CShapeshifterBToken);
		DEFINE_TOKEN(CDemonBerserkerAToken);
		DEFINE_TOKEN(CBirdMToken);
		DEFINE_TOKEN(CBearDToken);
		DEFINE_TOKEN(CZombieBerserkerAToken);
		DEFINE_TOKEN(CDwarfBerserkerAToken);
		DEFINE_TOKEN(CGiantWizardAToken);
		DEFINE_TOKEN(CReplicatedRingToken);
		DEFINE_TOKEN(CKomasCoilToken);
		DEFINE_TOKEN(CIcyManalithToken);
		DEFINE_TOKEN(CFractalAToken);
		DEFINE_TOKEN(CElementalBEToken);
		DEFINE_TOKEN(CInklingAToken);
		DEFINE_TOKEN(CSpiritUToken);
		DEFINE_TOKEN(CPestAToken);
		DEFINE_TOKEN(CAvatarBToken);
		DEFINE_TOKEN(CSkeletonCToken);
		DEFINE_TOKEN(CTheAtropalToken);
		DEFINE_TOKEN(CDogIllusionAToken);
		DEFINE_TOKEN(CSpiderFToken);
		DEFINE_TOKEN(CVecnaToken);
		DEFINE_TOKEN(CIcingdeathFrostTongueToken);
		DEFINE_TOKEN(CFaerieDragonAToken);
		DEFINE_TOKEN(CGuenhwyvarToken);
		DEFINE_TOKEN(CBooToken);
		DEFINE_TOKEN(CTreefolkAToken);
		DEFINE_TOKEN(CZombieWToken);
		DEFINE_TOKEN(CBirdNToken);
		DEFINE_TOKEN(CVampireFToken);
		DEFINE_TOKEN(CInsectMToken);
		DEFINE_TOKEN(CBeastTToken);
		DEFINE_TOKEN(CElementalBFToken);
		DEFINE_TOKEN(CZombieXToken);
		DEFINE_TOKEN(CVampireGToken);
		DEFINE_TOKEN(CSpiritClericAToken);
		DEFINE_TOKEN(CBoarDToken);
		DEFINE_TOKEN(CWolfNToken);
		DEFINE_TOKEN(CDragonIllusionAToken);
		DEFINE_TOKEN(CSlugAToken);
		DEFINE_TOKEN(CZombieYToken);
		DEFINE_TOKEN(CVampireHToken);
		DEFINE_TOKEN(CHumanSoldierBToken);
		DEFINE_TOKEN(CSpiritVToken);
		DEFINE_TOKEN(CNinjaAToken);
		DEFINE_TOKEN(CSamuraiAToken);
		DEFINE_TOKEN(CTamiyosNotebookToken);
		DEFINE_TOKEN(CHumanMonkAToken);
		DEFINE_TOKEN(CGoblinShamanAToken);
		DEFINE_TOKEN(CSpiritWToken);
		DEFINE_TOKEN(CRatRogueAToken);
		DEFINE_TOKEN(CPilotAToken);
		DEFINE_TOKEN(CConstructFToken);
		DEFINE_TOKEN(CSpiritXToken);
		DEFINE_TOKEN(CSpiritYToken);
		DEFINE_TOKEN(CDragonSpiritAToken);
		DEFINE_TOKEN(CConstructGToken);
		DEFINE_TOKEN(CKeimiToken);
		DEFINE_TOKEN(CRhinoWarriorAToken);
		DEFINE_TOKEN(CCitizenCToken);
		DEFINE_TOKEN(CFishAToken);
		DEFINE_TOKEN(CSpiritZToken);
		DEFINE_TOKEN(COgreWarriorAToken);
		DEFINE_TOKEN(CWizardBToken);
		DEFINE_TOKEN(CRogueAToken);
		DEFINE_TOKEN(CMonkBToken);
		DEFINE_TOKEN(CPhyrexianAToken);
		DEFINE_TOKEN(COrnithopterToken);
		DEFINE_TOKEN(CBirdOToken);
		DEFINE_TOKEN(CElementalZEToken);
		DEFINE_TOKEN(CSpiritAMToken);
		DEFINE_TOKEN(CGolemGToken);
		DEFINE_TOKEN(CZombieZToken);
		DEFINE_TOKEN(CForestDryadAToken);
		DEFINE_TOKEN(CSoldierACToken);
		DEFINE_TOKEN(CConstructHToken);
		DEFINE_TOKEN(CRebelAToken);
		DEFINE_TOKEN(CPhyrexianMiteAToken);
		DEFINE_TOKEN(CPhyrexianBeastAToken);
		DEFINE_TOKEN(CDroneAToken);
		DEFINE_TOKEN(CPhyrexianHorrorAToken);
		DEFINE_TOKEN(CSamuraiBToken);
		DEFINE_TOKEN(CPhyrexianGoblinAToken);
		DEFINE_TOKEN(CPhyrexianGolemAToken);
		DEFINE_TOKEN(CPhyrexianHorrorBToken);
		DEFINE_TOKEN(CTheHollowSentinelToken);
		DEFINE_TOKEN(CIncubatorToken);
		DEFINE_TOKEN(CKnightFToken);
		DEFINE_TOKEN(CElementalBHToken);
		DEFINE_TOKEN(CKrakenDToken);
		DEFINE_TOKEN(CWarriorFToken);
		DEFINE_TOKEN(CPhyrexianHydraAToken);
		DEFINE_TOKEN(CPhyrexianHydraBToken);
		DEFINE_TOKEN(CPhyrexianSaprolingAToken);
		DEFINE_TOKEN(CFirstMateRagavanToken);
		DEFINE_TOKEN(CCursedRoleToken);
		DEFINE_TOKEN(CMonsterRoleToken);
		DEFINE_TOKEN(CRoyalRoleToken);
		DEFINE_TOKEN(CSorcererRoleToken);
		DEFINE_TOKEN(CWickedRoleToken);
		DEFINE_TOKEN(CYoungHeroRoleToken);
		DEFINE_TOKEN(CNightmareBToken);
		DEFINE_TOKEN(CFaerieBToken);
		DEFINE_TOKEN(CRatEToken);
		DEFINE_TOKEN(CVampireDemonAToken);
		DEFINE_TOKEN(CSkeletonPirateAToken);
		DEFINE_TOKEN(CDinosaurCToken);
		DEFINE_TOKEN(CGolemHToken);
		DEFINE_TOKEN(CGnomeSoldierAToken);
		DEFINE_TOKEN(CFungusDinosaurAToken);
		DEFINE_TOKEN(CDinosaurDToken);
		DEFINE_TOKEN(CFungusAToken);
		DEFINE_TOKEN(CDinosaurEggAToken);
		DEFINE_TOKEN(CCloakedToken);
		DEFINE_TOKEN(CMerfolkBToken);
		DEFINE_TOKEN(CSkeletonDToken);
		DEFINE_TOKEN(CDetectiveAToken);
		DEFINE_TOKEN(CSpiderGToken);
		DEFINE_TOKEN(CVojaFenstalkerToken);
		DEFINE_TOKEN(CMercenaryAToken);
		DEFINE_TOKEN(COxBToken);
		DEFINE_TOKEN(CVarmintAToken);
		DEFINE_TOKEN(CElementalBJToken);
		DEFINE_TOKEN(CSheepAToken);
		DEFINE_TOKEN(CScorpionDragonAToken);
		DEFINE_TOKEN(CZombieRogueAToken);
		DEFINE_TOKEN(CVampireRogueAToken);
		DEFINE_TOKEN(CBeauToken);
		DEFINE_TOKEN(CFishBToken);
		DEFINE_TOKEN(COtterAToken);
		DEFINE_TOKEN(CRabbitAToken);
		DEFINE_TOKEN(CWallEToken);
		DEFINE_TOKEN(CSwordAToken);
		DEFINE_TOKEN(CSnailAToken);
		DEFINE_TOKEN(CCragflameAToken);
		DEFINE_TOKEN(CManifestedToken);
		DEFINE_TOKEN(CGlimmerAToken);
		DEFINE_TOKEN(CHorrorDToken);
		DEFINE_TOKEN(CToyAToken);
		DEFINE_TOKEN(CDemonGToken);
		DEFINE_TOKEN(CSpiritANToken);
		DEFINE_TOKEN(CGremlinAToken);
		DEFINE_TOKEN(CInsectABToken);
		DEFINE_TOKEN(CSpiritAOToken);
		DEFINE_TOKEN(CBeastADToken);
		DEFINE_TOKEN(CSpiderHToken);
		DEFINE_TOKEN(CEverywhereToken);
		DEFINE_TOKEN(CInsectACToken);
		DEFINE_TOKEN(CPrimotheIndivisibleToken);
		DEFINE_TOKEN(CPilotBToken);
		DEFINE_TOKEN(CVehicleAToken);
		DEFINE_TOKEN(CDinosaurDragonAToken);
		DEFINE_TOKEN(CWarriorMobilizeToken);
		DEFINE_TOKEN(CSpiritAPToken);
		DEFINE_TOKEN(CElephantFToken);
		DEFINE_TOKEN(CSoldierVToken);
		DEFINE_TOKEN(CZombieDruidAToken);
		DEFINE_TOKEN(CSpiritAQToken);
		DEFINE_TOKEN(CWarriorGToken);
		DEFINE_TOKEN(CReliquaryDragonAToken);
		DEFINE_TOKEN(CRobotAToken);
		DEFINE_TOKEN(CDroneBToken);
		DEFINE_TOKEN(CMunitionsToken);
		DEFINE_TOKEN(CRobotHarrierToken);
		DEFINE_TOKEN(CCadetToken);
		DEFINE_TOKEN(CBeastAEToken);
		DEFINE_TOKEN(CIllusionFToken);
		DEFINE_TOKEN(CJaceFRAToken);
		DEFINE_TOKEN(CHeartwoodToken);
		DEFINE_TOKEN(CMowuFRAToken);
		DEFINE_TOKEN(CForestTentacleToken);
		DEFINE_TOKEN(CAngelFRAToken);
		DEFINE_TOKEN(CLeviathanFRAToken);
		DEFINE_TOKEN(CLotusToken);
		DEFINE_TOKEN(CSculptureTreasureToken);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
void CTokenCreature::Move(CZone* pToZone,
							const CPlayer* pByPlayer,
							MoveType moveType,
							CardPlacement cardPlacement, BOOL can_dredge)
{
	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);

	if (GetZoneId() != ZoneId::Battlefield && !this->GetCardType().IsToken())
		__super::Move(GetOwner()->GetZoneById(ZoneId::_Tokens), pByPlayer, MoveType::Others);
}

//____________________________________________________________________________
//
CSnakeHToken::CSnakeHToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Snake"), CardType::Creature | CardType::GlobalEnchantment | CardType::Token,
		CREATURE_TYPE(Snake), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);
	GetCardKeyword()->AddDeathtouch(FALSE);
// JOU version: used by Pharika, God of Affliction
}

//____________________________________________________________________________
//
CSphinxAToken::CSphinxAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Sphinx"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Sphinx), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// JOU version: used by Hour of Need 
}

//____________________________________________________________________________
//
CSpiderDToken::CSpiderDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spider"), CardType::Creature | CardType::GlobalEnchantment | CardType::Token,
		CREATURE_TYPE(Spider), nID,
		_T(""),
		Power(1), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddReach(FALSE);
// JOU version: used by Renowned Weaver
}

//____________________________________________________________________________
//
CHydraAToken::CHydraAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Hydra"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Hydra), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// JOU version: used by Hydra Broodmaster
}

//____________________________________________________________________________
//
CConstructAToken::CConstructAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Construct), nID,
		_T(""),
		Power(1), Life(1))
{
	GetCreatureKeyword()->Defender();
// CNS version: used by Flamewright
}

//____________________________________________________________________________
//
CWolfKToken::CWolfKToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wolf"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Wolf), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// CNS version: used by Predator's Howl
}

//____________________________________________________________________________
//
CSquirrelEToken::CSquirrelEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Squirrel"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Squirrel), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// CNS version: used by Squirrel Nest
}

//____________________________________________________________________________
//
CElephantEToken::CElephantEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elephant"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elephant), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// CNS version: used by Selvala's Charge, Terastodon
}

//____________________________________________________________________________
//
COgreAToken::COgreAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ogre"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Ogre), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// CNS version: used by Grenzo's Rebuttal
}

//____________________________________________________________________________
//
CDemonDToken::CDemonDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Demon"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Demon), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// CNS version: used by Reign of the Pit
}

//____________________________________________________________________________
//
CSpiritOToken::CSpiritOToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// CNS version: used by Custodi Soulbinders, Doomed Traveler
}

//____________________________________________________________________________
//
CZombiePToken::CZombiePToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Zombie), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// CNS version: used by Wakedancer
}

//____________________________________________________________________________
//
CBirdLToken::CBirdLToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bird"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Bird), nID,
		_T(""),
		Power(3), Life(4))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// KTK version: used by Wingmate Roc 
}

//____________________________________________________________________________
//
CSpiritPToken::CSpiritPToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// KTK version: used by Abzan Ascendancy
}

//____________________________________________________________________________
//
CWarriorAToken::CWarriorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Warrior), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// KTK version: used by Herald of Anafenza, Mardu Charm,  Mardu Hordechief, Take Up Arms 
}

//____________________________________________________________________________
//
CWarriorBToken::CWarriorBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Warrior), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// KTK version: used by Herald of Anafenza, Mardu Charm,  Mardu Hordechief, Take Up Arms
}

//____________________________________________________________________________
//
CVampireDToken::CVampireDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Vampire"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Vampire), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// KTK version: used by Sorin, Solemn Visitor
}

//____________________________________________________________________________
//
CZombieQToken::CZombieQToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Zombie), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// KTK version: used by Empty the Pits, Sidisi, Brood Tyrant
}

//____________________________________________________________________________
//
CBearCToken::CBearCToken(CGame* pGame, UINT nID)
    : CTokenCreature(pGame, _T("Bear"), CardType::Creature | CardType::Token,
        CREATURE_TYPE(Bear), nID,
        _T(""),
        Power(4), Life(4))
{
    AddCardType(CardType::Green, CardType::_ColorMask);
// KTK version: used by Bear's Companion
}

//____________________________________________________________________________
//
CSnakeIToken::CSnakeIToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Snake"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Snake), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// KTK version: used by Hooded Hydra, Rite of the Serpent
}

//____________________________________________________________________________
//
CGoblinNToken::CGoblinNToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Goblin"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Goblin), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// KTK version: used by Goblinslide, Hordeling Outburst, Mardu Ascendancy, Ponyback Brigade
}

//____________________________________________________________________________
//
CSpiritWarriorAToken::CSpiritWarriorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Spirit, Warrior), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green | CardType::Black, CardType::_ColorMask);
// KTK version: used by Kin-Tree Invocation
}

//____________________________________________________________________________
//
CSpiritQToken::CSpiritQToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// FRF version: used by Sandsteppe Outcast
}

//____________________________________________________________________________
//
CWarriorCToken::CWarriorCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Warrior), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// FRF version: used by Mardu Strike Leader 
}

//____________________________________________________________________________
//
CMonkAToken::CMonkAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Monk"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	// prowess
	typedef
		TTriggeredAbility< CTriggeredModifyCreatureAbility, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));

	cpAbility->GetPowerModifier().SetPowerDelta(Power(+1));
	cpAbility->GetLifeModifier().SetLifeDelta(Life(+1));
	cpAbility->GetLifeModifier().SetPreventable(PreventableType::NotPreventable);

	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);

	AddAbility(cpAbility.GetPointer());
// FRF version: used by Monastery Mentor
}

//____________________________________________________________________________
//
CCatFToken::CCatFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cat"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Cat), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);

// M14 version used by Ajani, Caller of the Pride and Ajani's Chosen
}

//____________________________________________________________________________
//
CClericBToken::CClericBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cleric"), CardType::Creature | CardType::GlobalEnchantment | CardType::Token,
		CREATURE_TYPE(Cleric), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// THS version: used by Heliod, God of the Sun 
}

//____________________________________________________________________________
//
CDragonHToken::CDragonHToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dragon"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Dragon), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Dragons of Tarkir version: used by Descent of the Dragons, Dragon Whisperer and Sarkhan Unbroken.
}

//____________________________________________________________________________
//
CWarriorDToken::CWarriorDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Warrior), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Dragons of Tarkir version: used by Secure the Wastes.
}

//____________________________________________________________________________
//
CDjinnMonkAToken::CDjinnMonkAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Djinn Monk"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Djinn, Monk), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Dragons of Tarkir version: used by Ojutai's Summons and Skywise Teachings. 
}

//____________________________________________________________________________
//
CZombieRToken::CZombieRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Zombie), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Dragons of Tarkir version: used by Necromaster Dragon and Rakshasa Gravecaller.
}

//____________________________________________________________________________
//
CZombieHorrorAToken::CZombieHorrorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie Horror"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Zombie, Horror), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Dragons of Tarkir version: used by Corpseweft.
}

//____________________________________________________________________________
//
CGoblinOToken::CGoblinOToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Goblin"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Goblin), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// Dragons of Tarkir version: used by Dragon Fodder.
}

//____________________________________________________________________________
//
CSliverDToken::CSliverDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Sliver"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Sliver), nID,
		_T(""),
		Power(1), Life(1))
{
// M15 version: used by Sliver Hive.
}

//____________________________________________________________________________
//
CSoldierRToken::CSoldierRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Soldier"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Soldier), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// M15 version: used by First Response and Raise the Alarm.
}
//____________________________________________________________________________
//
CZombieSToken::CZombieSToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Zombie), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// M15 version: used by Necromancer's Stockpile and Waste Not. 
}

//____________________________________________________________________________
//
CGoblinPToken::CGoblinPToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Goblin"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Goblin), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddHaste(FALSE);
// M15 version: used by Goblin Rabblemaster.
}

//____________________________________________________________________________
//
CBeastOToken::CBeastOToken(CGame* pGame, UINT nID)
    : CTokenCreature(pGame, _T("Beast"), CardType::Creature | CardType::Token,
        CREATURE_TYPE(Beast), nID,
        _T(""),
        Power(3), Life(3))
{
    AddCardType(CardType::Green, CardType::_ColorMask);
// M15 version: used by Feral Incarnation and Soul of Zendikar.
}

//____________________________________________________________________________
//
CBeastPToken::CBeastPToken(CGame* pGame, UINT nID)
    : CTokenCreature(pGame, _T("Beast"), CardType::Creature | CardType::Token,
        CREATURE_TYPE(Beast), nID,
        _T(""),
        Power(3), Life(3))
{
    AddCardType(CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddDeathtouch(FALSE);
// M15 version: used by Garruk, Apex Predator.
}

//____________________________________________________________________________
//
CInsectIToken::CInsectIToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Insect"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Insect), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);
// M15 version: used by Hornet Nest and Hornet Queen.
}

//____________________________________________________________________________
//
CSpiritRToken::CSpiritRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// M15 version: used by Spirit Bonds and Triplicate Spirits.
}

//____________________________________________________________________________
//
CSquidAToken::CSquidAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Squid"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddLandwalk(CreatureKeyword::Islandwalk, FALSE);
// M15 version: used by Chasm Skulker and Coral Barrier.
}

//____________________________________________________________________________
//
CDragonIToken::CDragonIToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dragon"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Dragon), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);

	counted_ptr<CPumpAbility> cpAbility(
		::CreateObject<CPumpAbility>(this,
			RED_MANA_TEXT,
			Power(+1), Life(+0)));
	ATLASSERT(cpAbility);

	AddAbility(cpAbility.GetPointer());
// M15 version: used by Brood Keeper.
}

//____________________________________________________________________________
//
CTreefolkWarriorAToken::CTreefolkWarriorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Treefolk Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Treefolk, Warrior), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
			ZoneId::Battlefield,
			new CardTypeComparer(CardType::Forest, false)));

	AddAbility(cpAbility.GetPointer());
// M15 version: used by Kalonian Twingrove.
}

//____________________________________________________________________________
//
CAshayaTheAwokenWorldToken::CAshayaTheAwokenWorldToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ashaya, the Awoken World"), CardType::_LegendaryCreature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Origins version: used by Nissa, Sage Animist.
}

//____________________________________________________________________________
//
CAngelJToken::CAngelJToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Angel"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Angel), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);

// Origins version: used by Sigil of the Empty Throne.
}

//____________________________________________________________________________
//
CKnightEToken::CKnightEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Knight"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Knight), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddVigilance(FALSE);

// Origins version: used by Gideon's Phalanx and Knightly Valor.
}

//____________________________________________________________________________
//
CSoldierSToken::CSoldierSToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Soldier"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Soldier), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Origins version: used by Murder Investigation.
}
//____________________________________________________________________________
//
CDemonEToken::CDemonEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Demon"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Demon), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Origins version: used by Priest of the Blood Rite.
}

//____________________________________________________________________________
//
CZombieTToken::CZombieTToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Zombie), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Origins version: used by Undead Servant and Liliana, Heretical Healer.
}

//____________________________________________________________________________
//
CGoblinQToken::CGoblinQToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Goblin"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Goblin), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// Origins version: used by Dragon Fodder.
}

//____________________________________________________________________________
//
CElementalXToken::CElementalXToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Origins version: used by Zendikar's Roil. 
}

//____________________________________________________________________________
//
CElfWarriorDToken::CElfWarriorDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elf Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Elf, Warrior), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Origins version: used by Dwynen's Elite. 
}

//____________________________________________________________________________
//
CThopterDToken::CThopterDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Thopter"), CardType::_ArtifactCreature | CardType::Token, 
		CREATURE_TYPE(Thopter), nID,
		_T(""),
		Power(1), Life(1))
{
	GetCreatureKeyword()->AddFlying(FALSE);

// Origins version: used by  Aspiring Aeronaut, Foundry of the Consuls, Ghirapur Gearcrafter, 
// Hangarback Walker, Pia and Kiran Nalaar, Thopter Engineer, Thopter Spy Network and Whirler Rogue. 
}

//____________________________________________________________________________
//
CThopterEToken::CThopterEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Thopter"), CardType::_ArtifactCreature | CardType::Token, 
		CREATURE_TYPE(Thopter), nID,
		_T(""),
		Power(1), Life(1))
{
	GetCreatureKeyword()->AddFlying(FALSE);

// Origins version: used by  Aspiring Aeronaut, Foundry of the Consuls, Ghirapur Gearcrafter, 
// Hangarback Walker, Pia and Kiran Nalaar, Thopter Engineer, Thopter Spy Network and Whirler Rogue. 
}

//____________________________________________________________________________
//
COctopusAToken::COctopusAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Octopus"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Octopus), nID,
		_T(""),
		Power(8), Life(8))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// BFZ / OGW version: used by Kiora, Master of the Depths and Crush of Tentacles.
}

//____________________________________________________________________________
//
CEldraziScionAToken::CEldraziScionAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Eldrazi Scion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Eldrazi, Scion), nID,
		_T(""),
		Power(1), Life(1))
{
	counted_ptr<CManaProductionBySacificeAbility> cpAbility(
		::CreateObject<CManaProductionBySacificeAbility>(this,
			_T("1")));

	AddAbility(cpAbility.GetPointer());
// BFZ version: used by Adverse Conditions, Blight Herder, Blisterpod, Brood Butcher, Brood Monitor, 
// Call the Scions, Catacomb Sifter, Drowner of Hope, Eldrazi Skyspawner, Eyeless Watcher, From Beyond, 
// Grave Birthing, Incubator Drone, Spawning Bed and Void Attendant.
}

//____________________________________________________________________________
//
CEldraziScionBToken::CEldraziScionBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Eldrazi Scion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Eldrazi, Scion), nID,
		_T(""),
		Power(1), Life(1))
{
	counted_ptr<CManaProductionBySacificeAbility> cpAbility(
		::CreateObject<CManaProductionBySacificeAbility>(this,
			_T("1")));

	AddAbility(cpAbility.GetPointer());
// BFZ version: used by Adverse Conditions, Blight Herder, Blisterpod, Brood Butcher, Brood Monitor, 
// Call the Scions, Catacomb Sifter, Drowner of Hope, Eldrazi Skyspawner, Eyeless Watcher, From Beyond, 
// Grave Birthing, Incubator Drone, Spawning Bed and Void Attendant.
}

//____________________________________________________________________________
//
CEldraziScionCToken::CEldraziScionCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Eldrazi Scion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Eldrazi, Scion), nID,
		_T(""),
		Power(1), Life(1))
{
	counted_ptr<CManaProductionBySacificeAbility> cpAbility(
		::CreateObject<CManaProductionBySacificeAbility>(this,
			_T("1")));

	AddAbility(cpAbility.GetPointer());
// BFZ version: used by Adverse Conditions, Blight Herder, Blisterpod, Brood Butcher, Brood Monitor, 
// Call the Scions, Catacomb Sifter, Drowner of Hope, Eldrazi Skyspawner, Eyeless Watcher, From Beyond, 
// Grave Birthing, Incubator Drone, Spawning Bed and Void Attendant.
}

//____________________________________________________________________________
//
CEldraziAToken::CEldraziAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Eldrazi"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Eldrazi), nID,
		_T(""),
		Power(10), Life(10))
{
// BFZ version: used by Desolation Twin. 
}

//____________________________________________________________________________
//
CKnightAllyAToken::CKnightAllyAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Knight Ally"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Knight, Ally), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);

// BFZ / OGW version: used by  Gideon, Ally of Zendikar and Allied Reinforcements.
}

//____________________________________________________________________________
//
CKorAllyAToken::CKorAllyAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Kor Ally"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Kor, Ally), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);

// BFZ / OGW version: used by Retreat to Emeria, Unified Front, Captain's Claws and Oath of Gideon.
}

//____________________________________________________________________________
//
CDragonJToken::CDragonJToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dragon"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Dragon), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// BFZ version: used by Dragonmaster Outcast.
}

//____________________________________________________________________________
//
CElementalYToken::CElementalYToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Akoum Stonewaker: "Exile that token at the beginning of the next end step." (as Ball Lightning)
	{
		typedef
			TTriggeredAbility< CTriggeredMoveCardAbility, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetMoveCardModifier().SetToZone(ZoneId::Exile);
		cpAbility->GetMoveCardModifier().SetMoveType(MoveType::Others);

		cpAbility->AddAbilityTag(AbilityTag(ZoneId::Battlefield, ZoneId::Exile));

		AddAbility(cpAbility.GetPointer());
	}
// BFZ version: used by Akoum Stonewaker.
}

//____________________________________________________________________________
//
CPlantBToken::CPlantBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Plant"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Plant), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// BFZ version: used by Grovetender Druids.
}

//____________________________________________________________________________
//
CElementalZToken::CElementalZToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);
// BFZ version: used by Omnath, Locus of Rage.
}

//____________________________________________________________________________
//
CPlantCToken::CPlantCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Plant"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Plant), nID,
		_T(""),
		Power(0), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// OGW version: used by Nissa, Voice of Zendikar.
}

//____________________________________________________________________________
//
CElementalZAToken::CElementalZAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// OGW version: used by Seed Guardian.
}

//____________________________________________________________________________
//
CElementalZBToken::CElementalZBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Chandra, Flamecaller: "Exile them at the beginning of the next end step." (as Ball Lightning)
	{
		typedef
			TTriggeredAbility< CTriggeredMoveCardAbility, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetMoveCardModifier().SetToZone(ZoneId::Exile);
		cpAbility->GetMoveCardModifier().SetMoveType(MoveType::Others);

		cpAbility->AddAbilityTag(AbilityTag(ZoneId::Battlefield, ZoneId::Exile));

		AddAbility(cpAbility.GetPointer());
	}
// OGW version: used by Chandra, Flamecaller.
}

//____________________________________________________________________________
//
CZombieUToken::CZombieUToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Zombie), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// OGW version: used by Drana's Chosen, Kalitas, Traitor of Ghet and Null Caller.
}

//____________________________________________________________________________
//
CAngelKToken::CAngelKToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Angel"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Angel), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);

// OGW version: used by Linvala, the Preserver.
}

//____________________________________________________________________________
//
CEldraziScionDToken::CEldraziScionDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Eldrazi Scion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Eldrazi, Scion), nID,
		_T(""),
		Power(1), Life(1))
{
	counted_ptr<CManaProductionBySacificeAbility> cpAbility(
		::CreateObject<CManaProductionBySacificeAbility>(this,
			_T("1")));

	AddAbility(cpAbility.GetPointer());
// OGW version: used by Abstruse Interference, Birthing Hulk, Scion Summoner, Sifter of Skulls, 
// Vile Redeemer and Warping Wail.
}

//____________________________________________________________________________
//
CEldraziScionEToken::CEldraziScionEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Eldrazi Scion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Eldrazi, Scion), nID,
		_T(""),
		Power(1), Life(1))
{
	counted_ptr<CManaProductionBySacificeAbility> cpAbility(
		::CreateObject<CManaProductionBySacificeAbility>(this,
			_T("1")));

	AddAbility(cpAbility.GetPointer());
// OGW version: used by Abstruse Interference, Birthing Hulk, Scion Summoner, Sifter of Skulls, 
// Vile Redeemer and Warping Wail.
}

//____________________________________________________________________________
//
CEldraziScionFToken::CEldraziScionFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Eldrazi Scion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Eldrazi, Scion), nID,
		_T(""),
		Power(1), Life(1))
{
	counted_ptr<CManaProductionBySacificeAbility> cpAbility(
		::CreateObject<CManaProductionBySacificeAbility>(this,
			_T("1")));

	AddAbility(cpAbility.GetPointer());
// OGW version: used by Abstruse Interference, Birthing Hulk, Scion Summoner, Sifter of Skulls, 
// Vile Redeemer and Warping Wail.
}

CAwakenedLandToken::CAwakenedLandToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Awakened Land"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID, _T(""), Power(0), Life(0))
{
}

//____________________________________________________________________________
//
CAngelLToken::CAngelLToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Angel"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Angel), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);
// Shadows over Innistrad version: used by Descend upon the Sinful and Invocation of Saint Traft.
}

//____________________________________________________________________________
//
CHumanSoldierAToken::CHumanSoldierAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Human Soldier"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Human, Soldier), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Shadows over Innistrad version: used by Sigarda, Heron's Grace, Strength of Arms 
// and Ulvenwald Mysteries.
}
//____________________________________________________________________________
//
CSpiritSToken::CSpiritSToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Shadows over Innistrad version: used by Dauntless Cathar, Drogskol Cavalry,
// Emissary of the Sleepless, Nearheath Chaplain, Not Forgotten, Slayer's Plate and
// Vessel of Ephemera.
}

//____________________________________________________________________________
//
CVampireKnightAToken::CVampireKnightAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Vampire Knight"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Vampire), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);

	GetCardKeyword()->AddLifelink(FALSE);
// Shadows over Innistrad version: used by Call the Bloodline and Sorin, Grim Nemesis. 
}

//____________________________________________________________________________
//
CZombieVToken::CZombieVToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Zombie), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Shadows over Innistrad version: used by Diregraf Colossus, Drunau Corpse Trawler, 
// From Under the Floorboards, Ghoulcaller's Accomplice, Gisa's Bidding, 
// Rise from the Tides and Shamble Back.
}

//____________________________________________________________________________
//
CDevilAToken::CDevilAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Devil"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Devil), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	
	typedef
		TTriggeredTargetAbility< CTriggeredModifyCreatureAbility, CWhenSelfMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(
		::CreateObject<TriggeredAbility>(this,
			ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetLifeModifier().SetLifeDelta(Life(-1));
	cpAbility->GetLifeModifier().SetDamageType(DamageType::AbilityDamage | DamageType::NonCombatDamage);

	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludePlayers(true);

	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);

	cpAbility->SetTriggerToPlayerOption(TriggerToPlayerOption::TriggerToParameter1);

	cpAbility->AddAbilityTag(AbilityTag::DamageSource);

	AddAbility(cpAbility.GetPointer());
// Shadows over Innistrad version: used by Dance with Devils and Devils' Playground.
}

//____________________________________________________________________________
//
CInsectJToken::CInsectJToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Insect"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Insect), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Shadows over Innistrad version: used by Crawling Sensation.
}

//____________________________________________________________________________
//
COozeFToken::COozeFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ooze"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Ooze), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Shadows over Innistrad version: used by Inexorable Blob.
}

//____________________________________________________________________________
//
CWolfLToken::CWolfLToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wolf"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Wolf), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Shadows over Innistrad version: Arlinn Kord, Cult of the Waxing Moon, 
// Pack Guardian and Silverfur Partisan. 
}

//____________________________________________________________________________
//
CHumanClericAToken::CHumanClericAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Human Cleric"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Human, Soldier), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White | CardType::Black, CardType::_ColorMask);
// Shadows over Innistrad version: used by Westvale Abbey and Westvale Cult Leader.
}
//____________________________________________________________________________
//
// Clue: an artifact token, not a creature. There is no noncreature token class (CTokenCreationModifier
// treats every token as a CTokenCreature), so it is a CTokenCreature without the creature card type:
// it can't attack or block and the state-based actions don't check its toughness.
CClueAToken::CClueAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Clue"), CardType::Artifact | CardType::Clue | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// {2}, Sacrifice this artifact: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this,
			_T("2"), 1));

	cpAbility->AddSacrificeCost();

	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
CHumanDToken::CHumanDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Human"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Human), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// Eldritch Moon version: used by Hanweir Garrison.
}

//____________________________________________________________________________
CEldraziHorrorAToken::CEldraziHorrorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Eldrazi Horror"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Eldrazi, Horror), nID,
		_T(""),
		Power(3), Life(2))
{
// Eldritch Moon version: used by Hanweir, the Writhing Township.
}

//____________________________________________________________________________
CSpiderEToken::CSpiderEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spider"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spider), nID,
		_T(""),
		Power(1), Life(2))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddReach(FALSE);
// Eldritch Moon version: used by Ishkanah, Grafwidow.
}

//____________________________________________________________________________
CHumanWizardAToken::CHumanWizardAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Human Wizard"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Human, Wizard), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Eldritch Moon version: used by Docent of Perfection.
}

//____________________________________________________________________________
CServoAToken::CServoAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Servo"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Servo), nID,
		_T(""),
		Power(1), Life(1))
{
// Kaladesh version: used by Fabricate and the Servo makers.
}

//____________________________________________________________________________
CConstructBToken::CConstructBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Construct), nID,
		_T(""),
		Power(0), Life(0))
{
// Kaladesh version: used by Metallurgic Summonings (an X/X Construct: its power and toughness are set when created).
}

//____________________________________________________________________________
CBeastQToken::CBeastQToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Beast"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Beast), nID,
		_T(""),
		Power(6), Life(6))
{
// Kaladesh version: used by Architect of the Untamed.
}

//____________________________________________________________________________
CEtheriumCellToken::CEtheriumCellToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Etherium Cell"), CardType::Artifact | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// {T}, Sacrifice this token: Add one mana of any color. (one mana ability for each color, as Lotus Petal)
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < _countof(colors); ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		AddAbility(cpAbility.GetPointer());
	}
// Aether Revolt version: used by Tezzeret the Schemer.
}
//____________________________________________________________________________
//
CWarriorEToken::CWarriorEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Warrior), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddVigilance(FALSE);
// Amonkhet version (1/1 white Warrior with vigilance): used by Oketra's Monument.
}
//____________________________________________________________________________
//
CWurmIToken::CWurmIToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wurm"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Wurm), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Amonkhet version: used by Sandwurm Convergence.
}
//____________________________________________________________________________
//
CBeastRToken::CBeastRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Beast"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Beast), nID,
		_T(""),
		Power(4), Life(2))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Amonkhet version: used by Trial of Strength.
}
//____________________________________________________________________________
//
CHippoCToken::CHippoCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Hippo"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Hippo), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Amonkhet version: used by Mouth // Feed.
}
//____________________________________________________________________________
//
CCatGToken::CCatGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cat"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Cat), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCardKeyword()->AddLifelink(FALSE);
// Amonkhet version (1/1 white Cat with lifelink): used by Regal Caracal.
}
//____________________________________________________________________________
//
CSnakeJToken::CSnakeJToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Snake"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Snake), nID,
		_T(""),
		Power(5), Life(4))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Hour of Devastation version: used by Rhonas's Last Stand.
}
//____________________________________________________________________________
//
CHorseAToken::CHorseAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Horse"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Horse), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Hour of Devastation version: used by Crested Sunmare.
}
//____________________________________________________________________________
//
CInsectKToken::CInsectKToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Insect"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Insect), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue | CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Hour of Devastation version: used by The Locust God.
}
//____________________________________________________________________________
//
CTreasureToken::CTreasureToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Treasure"), CardType::Artifact | CardType::Treasure | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// {T}, Sacrifice this token: Add one mana of any color. (as Etherium Cell)
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < _countof(colors); ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		AddAbility(cpAbility.GetPointer());
	}
// Ixalan version: used by the Treasure makers of Ixalan and Rivals of Ixalan.
}
//____________________________________________________________________________
//
CDinosaurAToken::CDinosaurAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dinosaur"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Dinosaur), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
// Ixalan version: used by Huatli, Warrior Poet.
}
//____________________________________________________________________________
//
CPirateAToken::CPirateAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Pirate"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Pirate), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Ixalan version: used by Vraska, Relic Seeker.
}
//____________________________________________________________________________
//
CIllusionCToken::CIllusionCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Illusion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Illusion), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);

	// When this token becomes the target of a spell, sacrifice it. (as Phantasmal Bear in M12)
	typedef
		TTriggeredAbility< CTriggeredMoveCardAbility, CWhenSubjectTargeted,
							CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(
		::CreateObject<TriggeredAbility>(this, TRUE, FALSE));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->GetMoveCardModifier().SetToZone(ZoneId::Graveyard);
	cpAbility->GetMoveCardModifier().SetMoveType(MoveType::Sacrifice);
	cpAbility->AddAbilityTag(AbilityTag(ZoneId::Battlefield, ZoneId::Graveyard));
	AddAbility(cpAbility.GetPointer());
// Ixalan version: used by Jace, Cunning Castaway.
}
//____________________________________________________________________________
//
CVampireEToken::CVampireEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Vampire"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Vampire), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCardKeyword()->AddLifelink(FALSE);
// Ixalan version: used by Legion's Landing and Adanto, the First Fort.
}
//____________________________________________________________________________
//
CMerfolkAToken::CMerfolkAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Merfolk"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Merfolk), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCardKeyword()->AddHexproof(FALSE);
// Ixalan version: used by Deeproot Waters.
}
//____________________________________________________________________________
//
CElementalZCToken::CElementalZCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(0), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

	// At the beginning of your upkeep, sacrifice this token and return target card named Rekindling Phoenix from your
	// graveyard to the battlefield. It gains haste until end of turn.
	// Note: the Phoenix isn't targeted (the first one in the graveyard)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElementalZCToken::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
// Rivals of Ixalan version: used by Rekindling Phoenix.
}

bool CElementalZCToken::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (GetZoneId() == ZoneId::Battlefield)
	{
		CMoveCardModifier pSacrifice = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pController);
		pSacrifice.ApplyTo(this);
	}

	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	for (int i = pGraveyard->GetSize() - 1; i >= 0; --i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (pCard->GetCardType().IsToken() || _tcscmp(pCard->GetPrintedCardName(), _T("Rekindling Phoenix")) != 0)
			continue;

		CMoveCardModifier pReturn = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController);
		pReturn.ApplyTo(pCard);

		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
		if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
			pCreature->GetCreatureKeyword()->AddHaste(TRUE);
		break;
	}
	return true;
}
//____________________________________________________________________________
//
CConstructCToken::CConstructCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Construct), nID,
		_T(""),
		Power(0), Life(0))
{
	// This token gets +1/+1 for each artifact you control. (as Nim Grotesque in Fifth Dawn)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
			ZoneId::Battlefield,
			new CardTypeComparer(CardType::Artifact, false)));

	AddAbility(cpAbility.GetPointer());
// Dominaria version: used by Karn, Scion of Urza.
}
//____________________________________________________________________________
//
CClericCToken::CClericCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cleric"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Cleric), nID,
		_T(""),
		Power(0), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Dominaria version: used by Rite of Belzenlok.
}
//____________________________________________________________________________
//
CDemonFToken::CDemonFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Demon"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Demon), nID,
		_T(""),
		Power(6), Life(6))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// At the beginning of your upkeep, sacrifice another creature. If you can't, this token deals 6 damage to you.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDemonFToken::BeforeSacrifice));
	AddAbility(cpAbility.GetPointer());
// Dominaria version: used by Rite of Belzenlok.
}

bool CDemonFToken::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCardFilter others(_T("another creature"), _T("other creatures"), new AnyCreatureComparer);
	others.AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	if (others.CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) == 0)
	{
		CLifeModifier pDamage = CLifeModifier(Life(-6), this, PreventableType::Preventable,
			DamageType::AbilityDamage | DamageType::NonCombatDamage);
		pDamage.ApplyTo(pController);
		return true;
	}

	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Battlefield, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(1), MaximumValue(1), // another creature
		CZoneModifier::RoleType::PrimaryPlayer, // select by
		CZoneModifier::RoleType::PrimaryPlayer, // reveal to
		&others, // what cards
		ZoneId::Graveyard, // if selected, move cards to
		CZoneModifier::RoleType::PrimaryPlayer, // select by this player
		CardPlacement::Top, // put selected cards on
		MoveType::Sacrifice, // move type
		CZoneModifier::RoleType::PrimaryPlayer); // order selected cards by this player
	pModifier.ApplyTo(pController);
	return true;
}
//____________________________________________________________________________
//
CNightmareHorrorAToken::CNightmareHorrorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Nightmare Horror"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Nightmare, Horror), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Dominaria version: used by Chainer's Torment (it gets X +1/+1 counters).
}
//____________________________________________________________________________
//
CKaroxBladewingToken::CKaroxBladewingToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Karox Bladewing"), CardType::Creature | CardType::Legendary | CardType::Token,
		CREATURE_TYPE(Dragon), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Dominaria version: used by Verix Bladewing.
}
//____________________________________________________________________________
//
CZombieKnightToken::CZombieKnightToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie Knight"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Zombie, Knight), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Dominaria version: used by Josu Vess, Lich Knight.
}
//____________________________________________________________________________
//
CAvatarAToken::CAvatarAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Avatar"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Avatar), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Core Set 2019 version: used by Ajani's Last Stand.
}
//____________________________________________________________________________
//
COxAToken::COxAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ox"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Ox), nID,
		_T(""),
		Power(2), Life(4))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Core Set 2019 version: used by Transmogrifying Wand.
}
//____________________________________________________________________________
//
CAngelMToken::CAngelMToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Angel"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Angel), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
// Core Set 2019 version: used by Resplendent Angel.
}
//____________________________________________________________________________
//
CSoldierTToken::CSoldierTToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Soldier"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Soldier), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCardKeyword()->AddLifelink(FALSE);
// Guilds of Ravnica version: used by Dawn of Hope.
}
//____________________________________________________________________________
//
CElfKnightAToken::CElfKnightAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elf Knight"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Elf, Knight), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Green | CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddVigilance(FALSE);
// Guilds of Ravnica version: used by Sprouting Renewal.
}
//____________________________________________________________________________
//
CBirdIllusionAToken::CBirdIllusionAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bird Illusion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Bird, Illusion), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Guilds of Ravnica version: used by Murmuring Mystic.
}
//____________________________________________________________________________
//
CInsectLToken::CInsectLToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Insect"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Insect), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);
// Guilds of Ravnica version: used by Izoni, Thousand-Eyed.
}
//____________________________________________________________________________
//
CBeastSToken::CBeastSToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Beast"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Beast), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
// Ravnica Allegiance version: used by the Domri, Chaos Bringer emblem.
}
//____________________________________________________________________________
//
CFrogLizardAToken::CFrogLizardAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Frog Lizard"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Frog, Lizard), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Ravnica Allegiance version: used by Incubation // Incongruity.
}
//____________________________________________________________________________
//
CSphinxBToken::CSphinxBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Sphinx"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Sphinx), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
// Ravnica Allegiance version: used by Warrant // Warden.
}
//____________________________________________________________________________
//
CCentaurEToken::CCentaurEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Centaur"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Centaur), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Ravnica Allegiance version: used by Rampage of the Clans.
}
//____________________________________________________________________________
//
COozeGToken::COozeGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ooze"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Ooze), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Ravnica Allegiance version: used by Biogenic Ooze.
}
//____________________________________________________________________________
//
CIllusionDToken::CIllusionDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Illusion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Illusion), nID,
		_T(""),
		Power(0), Life(2))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);

	// Whenever this token blocks a creature, that creature doesn't untap during its controller's next untap step.
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CIllusionDToken::SetBlockContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CIllusionDToken::BeforeSkipUntap));
	AddAbility(cpAbility.GetPointer());
// Ravnica Allegiance version: used by Mesmerizing Benthid.
}

bool CIllusionDToken::SetBlockContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature1, CCreatureCard* pCreature2, int n1, int n2) const
{
	// The blocked creature is the one that isn't this token
	CCreatureCard* pBlocked = (pCreature1 != this) ? pCreature1 : pCreature2;
	if (!pBlocked || pBlocked == this)
		return false;
	triggerContext.nValue1 = (DWORD)pBlocked;
	return true;
}

bool CIllusionDToken::BeforeSkipUntap(TriggeredAbility::TriggeredActionType* pAction)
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
CZombieArmyAToken::CZombieArmyAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie Army"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Zombie, Army), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// War of the Spark version: the Army of Amass.
}
//____________________________________________________________________________
//
CWizardAToken::CWizardAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wizard"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Wizard), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// War of the Spark version: used by Kasmina, Enigmatic Mentor.
}

//____________________________________________________________________________
//
CWallCToken::CWallCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wall"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Wall), nID,
		_T(""),
		Power(0), Life(3))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddDefender(FALSE);
// War of the Spark version: used by Teyo, the Shieldmage.
}

//____________________________________________________________________________
//
CAssassinAToken::CAssassinAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Assassin"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Assassin), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever this token deals damage to a planeswalker, destroy that planeswalker.
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAssassinAToken::SetDamageContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CAssassinAToken::BeforeDestroy));
	AddAbility(cpAbility.GetPointer());
// War of the Spark version: used by Vraska, Swarm's Eminence.
}

bool CAssassinAToken::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CPlaneswalkerCard* pPlaneswalker, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)pPlaneswalker;
	return pPlaneswalker != NULL;
}

bool CAssassinAToken::BeforeDestroy(TriggeredAbility::TriggeredActionType* pAction)
{
	CCard* pCard = (CCard*)pAction->GetTriggerContext().nValue1;
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy, pAction->GetController()).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CSpiritTToken::CSpiritTToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(2), Life(2))
{
// War of the Spark version (colorless): used by Ugin, the Ineffable.
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CSoldierUToken::CSoldierUToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Soldier"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Soldier), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddVigilance(FALSE);
// War of the Spark version: used by Finale of Glory.
}
//____________________________________________________________________________
//
CCitizenBToken::CCitizenBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Citizen"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Citizen), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::_ColorMask, CardType::_ColorMask);
// War of the Spark version (all colors): used by Planewide Celebration.
}
//____________________________________________________________________________
//
CZombieWarriorAToken::CZombieWarriorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Zombie, Warrior), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddVigilance(FALSE);
// War of the Spark version: used by God-Eternal Oketra.
}
//____________________________________________________________________________
//
CVojaFriendtoElvesToken::CVojaFriendtoElvesToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Voja, Friend to Elves"), CardType::Creature | CardType::Token | CardType::Legendary,
		CREATURE_TYPE(Wolf), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green | CardType::White, CardType::_ColorMask);
// War of the Spark version: used by Tolsimir, Friend to Wolves.
}
//____________________________________________________________________________
//
CElementalBirdAToken::CElementalBirdAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental Bird"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Elemental, Bird), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Core Set 2020 version: used by Mu Yanling, Sky Dancer.
}

//____________________________________________________________________________
//
CAjanisPridemateToken::CAjanisPridemateToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ajani's Pridemate"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Cat, Soldier), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	// Whenever you gain life, put a +1/+1 counter on this token. (as Ajani's Pridemate in M11)
	typedef
		TTriggeredAbility< CTriggeredModifyCreatureAbility, CWhenPlayerLifeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTriggeredCardModifiers().push_back(new CCardCounterModifier(_T("+1/+1"), +1));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAjanisPridemateToken::SetTriggerContext));
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());
// Core Set 2020 version: used by Ajani, Strength of the Pride.
}

bool CAjanisPridemateToken::SetTriggerContext(CTriggeredModifyCreatureAbility::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife;
}
//____________________________________________________________________________
//
CGolemFToken::CGolemFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Golem"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Golem), nID,
		_T(""),
		Power(3), Life(3))
{
// Core Set 2020 version: used by Masterful Replication and Cavalier of Dawn.
}
//____________________________________________________________________________
//
CFoodToken::CFoodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Food"), CardType::Artifact | CardType::Food | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// {2}, {T}, Sacrifice this token: You gain 3 life. (rule 111.10b)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("2")));

	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetResolutionModifier().CPlayerModifiers::push_back(
		new CLifeModifier(Life(+3), this, PreventableType::NotPreventable, DamageType::NotDealingDamage));
	cpAbility->SetAbilityText(_T("You gain 3 life. Activates"));
	cpAbility->AddAbilityTag(AbilityTag::LifeGain);
	AddAbility(cpAbility.GetPointer());
// Predefined token (Throne of Eldraine and later).
}

//____________________________________________________________________________
//
CGoldToken::CGoldToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Gold"), CardType::Artifact | CardType::Gold | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// Sacrifice this token: Add one mana of any color. (rule 111.10c; as the Treasure, without tapping)
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < _countof(colors); ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddSacrificeCost();
		AddAbility(cpAbility.GetPointer());
	}
// Predefined token.
}

//____________________________________________________________________________
//
CBloodToken::CBloodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Blood"), CardType::Artifact | CardType::Blood | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// {1}, {T}, Discard a card, Sacrifice this token: Draw a card. (rule 111.10g)
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this,
			_T("1"), 1));

	cpAbility->AddTapCost();
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	cpAbility->AddSacrificeCost();
	AddAbility(cpAbility.GetPointer());
// Predefined token.
}

//____________________________________________________________________________
//
CPowerstoneToken::CPowerstoneToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Powerstone"), CardType::Artifact | CardType::Powerstone | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// {T}: Add {C}. This mana can't be spent to cast a nonartifact spell. (rule 111.10h)
	// Partial: the mana isn't restricted (the engine has no restricted mana).
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("1")));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());
// Predefined token.
}

//____________________________________________________________________________
//
CMapToken::CMapToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Map"), CardType::Artifact | CardType::Map | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// {1}, {T}, Sacrifice this token: Target creature you control explores. Activate only as a sorcery. (rule 111.10s)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T("1"),
			new AnyCreatureComparer, FALSE));

	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMapToken::BeforeExplore));
	AddAbility(cpAbility.GetPointer());
// Predefined token.
}

bool CMapToken::BeforeExplore(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CExploreSupport::Explore(pCard);
	return false;
}

//____________________________________________________________________________
//
CLanderToken::CLanderToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Lander"), CardType::Artifact | CardType::Lander | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// {2}, {T}, Sacrifice this token: Search your library for a basic land card, put it onto the battlefield tapped, then
	// shuffle. (rule 111.10u; as Evolving Wilds)
	counted_ptr<CActivatedAbility<CSearchLibrarySpell>> cpAbility(
		::CreateObject<CActivatedAbility<CSearchLibrarySpell>>(this,
			_T("2"),
			CCardFilter::GetFilter(_T("basic lands")),
			ZoneId::Battlefield, FALSE, TRUE, TRUE));

	cpAbility->SetSearchCount(MinimumValue(0), MaximumValue(1));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	AddAbility(cpAbility.GetPointer());
// Predefined token.
}

//____________________________________________________________________________
//
CShardToken::CShardToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Shard"), CardType::GlobalEnchantment | CardType::Shard | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// {2}, Sacrifice this token: Scry 1, then draw a card. (rule 111.10e)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("2")));

	cpAbility->AddSacrificeCost();
	cpAbility->GetResolutionModifier().CPlayerModifiers::push_back(new CScryModifier(pGame, 1, this));
	cpAbility->GetResolutionModifier().CPlayerModifiers::push_back(new CDrawCardModifier(pGame, MinimumValue(1), MaximumValue(1)));
	cpAbility->SetAbilityText(_T("Scry 1, then draw a card. Activates"));
	AddAbility(cpAbility.GetPointer());
// Predefined token.
}

//____________________________________________________________________________
//
CWalkerToken::CWalkerToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Walker"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Zombie), nID,
		_T(""),
		Power(2), Life(2))
{
	// A 2/2 black Zombie creature token named Walker. (rule 111.10d)
	AddCardType(CardType::Black, CardType::_ColorMask);
// Predefined token.
}
//____________________________________________________________________________
//
CDwarfAToken::CDwarfAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dwarf"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Dwarf), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// Throne of Eldraine version: used by Dwarven Mine.
}
//____________________________________________________________________________
//
CWolfMToken::CWolfMToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wolf"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Wolf), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);

	// When this token dies, put a loyalty counter on each Garruk you control.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWolfMToken::BeforeLoyalty));
	AddAbility(cpAbility.GetPointer());
// Throne of Eldraine version: used by Garruk, Cursed Huntsman.
}

bool CWolfMToken::BeforeLoyalty(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer garruks;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (PlaneswalkerTypeComparer(PlaneswalkerType::Garruk)(pBattlefield->GetAt(i)))
			garruks.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < garruks.GetSize(); ++i)
		CCardCounterModifier(LOYALTY_COUNTER, +1).ApplyTo(garruks.GetAt(i));
	return true;
}
//____________________________________________________________________________
//
CFaerieAToken::CFaerieAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Faerie"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Faerie), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Throne of Eldraine version: used by Improbable Alliance.
}

//____________________________________________________________________________
//
CHumanWarriorAToken::CHumanWarriorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Human Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Human, Warrior), nID,
		_T(""),
		Power(3), Life(1))
{
	AddCardType(CardType::Red | CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Throne of Eldraine version: used by Outlaws' Merriment.
}

//____________________________________________________________________________
//
CHumanClericBToken::CHumanClericBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Human Cleric"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Human, Cleric), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Red | CardType::White, CardType::_ColorMask);
	GetCardKeyword()->AddLifelink(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Throne of Eldraine version: used by Outlaws' Merriment.
}

//____________________________________________________________________________
//
CHumanRogueAToken::CHumanRogueAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Human Rogue"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Human, Rogue), nID,
		_T(""),
		Power(1), Life(2))
{
	AddCardType(CardType::Red | CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this token enters, it deals 1 damage to any target.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(
		new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false));
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHumanRogueAToken::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
// Throne of Eldraine version: used by Outlaws' Merriment.
}

bool CHumanRogueAToken::BeforeDamage(CAbilityAction* pAction)
{
	CLifeModifier pModifier = CLifeModifier(Life(-1), this, PreventableType::Preventable,
		DamageType::AbilityDamage | DamageType::NonCombatDamage);

	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	CCard* pCard = pAction->GetAssociatedCard();
	if (pPlayer)
		pModifier.ApplyTo(pPlayer);
	else if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
		if (pCreature && pCard->GetCardType().IsCreature())
			pModifier.ApplyTo(pCreature);
		else if (pCard->GetCardType().IsPlaneswalker())
			CCardCounterModifier(LOYALTY_COUNTER, -1).ApplyTo(pCard);	// (the planeswalkers lose loyalty)
	}
	return false;
}
//____________________________________________________________________________
//
CMouseAToken::CMouseAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Mouse"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Mouse), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Throne of Eldraine version: used by Enchanted Carriage.
}
//____________________________________________________________________________
//
CGiantACToken::CGiantACToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Giant"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Giant), nID,
		_T(""),
		Power(7), Life(7))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Throne of Eldraine version: used by Giant Opportunity.
}

//____________________________________________________________________________
//
CBoarCToken::CBoarCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Boar"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Boar), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

	// When this token dies, create a Food token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBoarCToken::BeforeFood));
	AddAbility(cpAbility.GetPointer());
// Throne of Eldraine version: used by Wolf's Quarry.
}

bool CBoarCToken::BeforeFood(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), FOOD_TOKEN_NAME, FOOD_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}
//____________________________________________________________________________
//
CNightmareAToken::CNightmareAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Nightmare"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Nightmare), nID,
		_T(""),
		Power(2), Life(3))
{
	AddCardType(CardType::Blue | CardType::Black, CardType::_ColorMask);

	// Whenever this token attacks or blocks, each opponent exiles the top two cards of their library.
	// (as Inferno Hellion in M19)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::EventCallback, &CWhenSelfAttackedBlocked::SetAttackingOrBlockingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNightmareAToken::BeforeExile));
	AddAbility(cpAbility.GetPointer());
// Theros Beyond Death version: used by Ashiok, Nightmare Muse.
}

bool CNightmareAToken::BeforeExile(CAbilityAction* pAction)
{
	CGame* pGame = GetGame();
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others);
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = pGame->GetPlayer(ip);
		if (pPlayer == pAction->GetController())
			continue;
		CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
		for (int i = 0; i < 2 && pLibrary->GetSize() > 0; ++i)
			pModifier.ApplyTo(pLibrary->GetAt(pLibrary->GetSize() - 1));
	}
	return true;
}
//____________________________________________________________________________
//
CKrakenBToken::CKrakenBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Kraken"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Kraken), nID,
		_T(""),
		Power(8), Life(8))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCardKeyword()->AddHexproof(FALSE);
// Theros Beyond Death version: used by Kiora Bests the Sea God.
}

//____________________________________________________________________________
//
CWallDToken::CWallDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wall"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Wall), nID,
		_T(""),
		Power(0), Life(4))
{
	GetCreatureKeyword()->AddDefender(FALSE);
// Theros Beyond Death version: used by The Birth of Meletis.
}
//____________________________________________________________________________
//
CSatyrAToken::CSatyrAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Satyr"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Satyr), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBlock(FALSE);
// Theros Beyond Death version: used by Satyr's Cunning.
}

//____________________________________________________________________________
//
CElementalZDToken::CElementalZDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(0), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Theros Beyond Death version: used by Purphoros's Intervention (it gets +X/+0).
}
//____________________________________________________________________________
//
CPegasusDToken::CPegasusDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Pegasus"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Pegasus), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Theros Beyond Death version: used by Archon of Sun's Grace.
}
//____________________________________________________________________________
//
CReflectionCToken::CReflectionCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Reflection"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Reflection), nID,
		_T(""),
		Power(3), Life(2))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Theros Beyond Death version: used by Alirios, Enraptured.
}

//____________________________________________________________________________
//
CTentacleAToken::CTentacleAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Tentacle"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Tentacle), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Theros Beyond Death version: used by Nadir Kraken.
}
//____________________________________________________________________________
//
CSharkAToken::CSharkAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Shark"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Shark), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Ikoria version: used by Shark Typhoon (an X/X with X +1/+1 counters).
}

//____________________________________________________________________________
//
CKrakenCToken::CKrakenCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Kraken"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Kraken), nID,
		_T(""),
		Power(8), Life(8))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Ikoria version: used by Ominous Seas.
}
//____________________________________________________________________________
//
CDinosaurBToken::CDinosaurBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dinosaur"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Dinosaur), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddHaste(FALSE);
// Ikoria version: used by Forbidden Friendship.
}
//____________________________________________________________________________
//
CDinosaurBeastAToken::CDinosaurBeastAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dinosaur Beast"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Dinosaur, Beast), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
// Ikoria version: used by Quartzwood Crasher (an X/X with X +1/+1 counters).
}

//____________________________________________________________________________
//
CCatBirdAToken::CCatBirdAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cat Bird"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Cat, Bird), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Ikoria version: used by Skycat Sovereign.
}

//____________________________________________________________________________
//
CWeirdAToken::CWeirdAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Weird"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Weird), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Blue | CardType::Red, CardType::_ColorMask);
// Core Set 2021 version: used by Experimental Overload (an X/X token: X +1/+1 counters).
}

//____________________________________________________________________________
//
CGoblinWizardAToken::CGoblinWizardAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Goblin Wizard"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Goblin, Wizard), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

	// Prowess (as Amonkhet and Eldritch Moon)
	typedef
		TTriggeredAbility< CTriggeredModifyCreatureAbility, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
	cpAbility->GetPowerModifier().SetPowerDelta(Power(+1));
	cpAbility->GetLifeModifier().SetLifeDelta(Life(+1));
	cpAbility->GetLifeModifier().SetPreventable(PreventableType::NotPreventable);
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());
// Core Set 2021 version: used by Goblin Wizardry.
}

//____________________________________________________________________________
//
CCatHToken::CCatHToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cat"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Cat), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Core Set 2021 version: used by Jolrael, Mwonvuli Recluse.
}

//____________________________________________________________________________
//
CPirateBToken::CPirateBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Pirate"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Pirate), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// Creatures you control attack each combat if able.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AnyCreatureComparer,
			Power(+0), Life(+0), CreatureKeyword::MustAttackEachCombat));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
// Core Set 2021 version: used by Pursued Whale.
}

//____________________________________________________________________________
//
CConstructEToken::CConstructEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Construct), nID,
		_T(""),
		Power(4), Life(4))
{
// Core Set 2021 version: used by Chrome Replicator.
}

//____________________________________________________________________________
//
CDogAToken::CDogAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dog"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Dog), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Core Set 2021 version: used by Rin and Seri, Inseparable.
}

//____________________________________________________________________________
//
CKorWarriorAToken::CKorWarriorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Kor Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Kor, Warrior), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Zendikar Rising version: used by Nahiri, Heir of the Ancients and other cards.
}

//____________________________________________________________________________
//
CCatBeastAToken::CCatBeastAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cat Beast"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Cat, Beast), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Zendikar Rising version: used by Felidar Retreat.
}

//____________________________________________________________________________
//
CAngelWarriorAToken::CAngelWarriorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Angel Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Angel, Warrior), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Zendikar Rising version: used by Emeria's Call.
}

//____________________________________________________________________________
//
CIllusionEToken::CIllusionEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Illusion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Illusion), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Zendikar Rising version: used by Inscription of Insight (an X/X token: X +1/+1 counters).
}

//____________________________________________________________________________
//
CCatIToken::CCatIToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cat"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Cat), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Zendikar Rising version: used by Attended Healer.
}

//____________________________________________________________________________
//
CGoblinConstructAToken::CGoblinConstructAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Goblin Construct"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE2(Goblin, Construct), nID,
		_T(""),
		Power(0), Life(1))
{
	// This token can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// At the beginning of your upkeep, this token deals 1 damage to you.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoblinConstructAToken::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
// Zendikar Rising version: used by Relic Robber.
}

bool CGoblinConstructAToken::BeforeDamage(CAbilityAction* pAction)
{
	CLifeModifier pDamage = CLifeModifier(Life(-1), this, PreventableType::Preventable,
		DamageType::AbilityDamage | DamageType::NonCombatDamage);
	pDamage.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHydraBToken::CHydraBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Hydra"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Hydra), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);
// Zendikar Rising version: used by Grakmaw, Skyclave Ravager (X/X with X +1/+1 counters).
}

//____________________________________________________________________________
//
CTrollWarriorAToken::CTrollWarriorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Troll Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Troll, Warrior), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
// Kaldheim version: used by Gnottvold Slumbermound.
}

//____________________________________________________________________________
//
CHumanWarriorBToken::CHumanWarriorBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Human Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Human, Warrior), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Kaldheim version: used by Battle for Bretagard.
}

//____________________________________________________________________________
//
CShapeshifterBToken::CShapeshifterBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Shapeshifter"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Shapeshifter), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCardKeyword()->AddChangeling(FALSE);
// Kaldheim version: used by The Bears of Littjara.
}

//____________________________________________________________________________
//
CDemonBerserkerAToken::CDemonBerserkerAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Demon Berserker"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Demon, Berserker), nID,
		_T(""),
		Power(2), Life(3))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Kaldheim version: used by The Bloodsky Massacre.
}

//____________________________________________________________________________
//
CBirdMToken::CBirdMToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bird"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Bird), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Kaldheim version: used by The Raven's Warning.
}

//____________________________________________________________________________
//
CBearDToken::CBearDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bear"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Bear), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Kaldheim version: used by Path to the World Tree.
}

//____________________________________________________________________________
//
CZombieBerserkerAToken::CZombieBerserkerAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie Berserker"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Zombie, Berserker), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Kaldheim version: used by Draugr's Helm.
}

//____________________________________________________________________________
//
CDwarfBerserkerAToken::CDwarfBerserkerAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dwarf Berserker"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Dwarf, Berserker), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// Kaldheim version: used by Dwarven Hammer.
}

//____________________________________________________________________________
//
CGiantWizardAToken::CGiantWizardAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Giant Wizard"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Giant, Wizard), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Kaldheim version: used by Giant's Amulet.
}

//____________________________________________________________________________
//
CReplicatedRingToken::CReplicatedRingToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Replicated Ring"), CardType::Artifact | CardType::Snow | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// {T}: Add one mana of any color.
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
// Kaldheim version: used by Replicating Ring.
}

//____________________________________________________________________________
//
CKomasCoilToken::CKomasCoilToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Koma's Coil"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Serpent), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Kaldheim version: used by Koma, Cosmos Serpent.
}

//____________________________________________________________________________
//
CIcyManalithToken::CIcyManalithToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Icy Manalith"), CardType::Artifact | CardType::Snow | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// {T}: Add one mana of any color.
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
// Kaldheim version: used by Svella, Ice Shaper.
}

//____________________________________________________________________________
//
CFractalAToken::CFractalAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Fractal"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Fractal), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green | CardType::Blue, CardType::_ColorMask);
// Strixhaven version: used by Kasmina, Enigma Sage and the Quandrix cards (0/0 with +1/+1 counters).
}

//____________________________________________________________________________
//
CElementalBEToken::CElementalBEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Blue | CardType::Red, CardType::_ColorMask);
// Strixhaven version: used by Will, Scholar of Frost and Elemental Expressionist.
}

//____________________________________________________________________________
//
CInklingAToken::CInklingAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Inkling"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Inkling), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::White | CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Strixhaven version: used by Dramatic Finale and the Silverquill cards.
}

//____________________________________________________________________________
//
CSpiritUToken::CSpiritUToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(3), Life(2))
{
	AddCardType(CardType::Red | CardType::White, CardType::_ColorMask);
// Strixhaven version: used by Lorehold Excavation and the Lorehold cards.
}

//____________________________________________________________________________
//
CPestAToken::CPestAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Pest"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Pest), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);

	// When this token dies, you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPestAToken::BeforeLife));
	AddAbility(cpAbility.GetPointer());
// Strixhaven version: used by Pestilent Cauldron and the Witherbloom cards.
}

bool CPestAToken::BeforeLife(CAbilityAction* pAction)
{
	CLifeModifier(Life(+1), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CAvatarBToken::CAvatarBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Avatar"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Avatar), nID,
		_T(""),
		Power(3), Life(6))
{
	AddCardType(CardType::Black | CardType::Red, CardType::_ColorMask);

	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this token attacks, it deals 3 damage to each opponent.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAvatarBToken::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
// Strixhaven version: used by Awaken the Blood Avatar.
}

bool CAvatarBToken::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CLifeModifier pModifier = CLifeModifier(Life(-3), this, PreventableType::Preventable,
		DamageType::AbilityDamage | DamageType::NonCombatDamage);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			pModifier.ApplyTo(GetGame()->GetPlayer(ip));
	return true;
}
//____________________________________________________________________________
//
CSkeletonCToken::CSkeletonCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Skeleton (C)"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Skeleton), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Adventures in the Forgotten Realms version: used by Muiral's Graveyard (Dungeon of the Mad Mage).
}
//____________________________________________________________________________
//
CTheAtropalToken::CTheAtropalToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("The Atropal"), CardType::Creature | CardType::Legendary | CardType::Token,
		CREATURE_TYPE2(God, Horror), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddDeathtouch(FALSE);
// Adventures in the Forgotten Realms version: used by Cradle of the Death God (Tomb of Annihilation).
}
//____________________________________________________________________________
//
//____________________________________________________________________________
//
CDogIllusionAToken::CDogIllusionAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dog Illusion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Dog, Illusion), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);

	// This token's power and toughness are each equal to twice the number of cards in your hand.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Hand, new TrueCardComparer));
	cpAbility->SetPowerMultiplier(Power(2));
	cpAbility->SetToughnessMultiplier(Life(2));
	AddAbility(cpAbility.GetPointer());
// Adventures in the Forgotten Realms version: used by Mordenkainen.
}
//____________________________________________________________________________
//
CSpiderFToken::CSpiderFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spider"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spider), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Adventures in the Forgotten Realms version: used by Lolth, Spider Queen.
}
//____________________________________________________________________________
//
//____________________________________________________________________________
//
CVecnaToken::CVecnaToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Vecna"), CardType::Creature | CardType::Legendary | CardType::Token,
		CREATURE_TYPE2(Zombie, God), nID,
		_T(""),
		Power(8), Life(8))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);

	// When Vecna enters, you draw a card and you lose 2 life. (Eye of Vecna)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVecnaToken::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
	// At the beginning of your upkeep, you may pay {2}. If you do, you draw a card and you lose 2 life. (Eye of Vecna)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetResolutionCost(_T("2"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVecnaToken::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
	// At the beginning of combat on your turn, Vecna gets +X/+X until end of turn, where X is the number of cards in your hand.
	// (Hand of Vecna)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVecnaToken::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
	// At the beginning of your end step, if you lost 2 or more life this turn, create a 2/2 black Zombie creature token.
	// (The Book of Vile Darkness)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVecnaToken::SetEndStepContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVecnaToken::BeforeZombie));
		AddAbility(cpAbility.GetPointer());
	}
// Adventures in the Forgotten Realms: created by The Book of Vile Darkness.
}

bool CVecnaToken::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CDrawCardModifier(GetGame(), MinimumValue(1), MaximumValue(1)).ApplyTo(pController);
	CLifeModifier(Life(-2), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pController);
	return true;
}

bool CVecnaToken::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	int nX = pAction->GetController()->GetZoneById(ZoneId::Hand)->GetSize();
	CPowerModifier(Power(nX)).ApplyTo(this);
	CLifeModifier(Life(nX), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(this);
	return true;
}

bool CVecnaToken::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GET_INTEGER(GetController()->GetLifeLossTakenThisTurn()) >= 2;
}

bool CVecnaToken::BeforeZombie(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Zombie (P)"), 55009, 1).ApplyTo(pAction->GetController());
	return true;
}
//____________________________________________________________________________
//
//____________________________________________________________________________
//
CIcingdeathFrostTongueToken::CIcingdeathFrostTongueToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Icingdeath, Frost Tongue"), CardType::Artifact | CardType::Equipment | CardType::Legendary | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	// Equipped creature gets +2/+0. Equip {2}
	{
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("2")));
		cpAbility->AddCreatureModifier(new CPowerModifier(Power(+2), FALSE));
		cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever equipped creature attacks, tap target creature defending player controls.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
									 CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CIcingdeathFrostTongueToken::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIcingdeathFrostTongueToken::BeforeTap));
		AddAbility(cpAbility.GetPointer());
	}
// Adventures in the Forgotten Realms: created by Icingdeath, Frost Tyrant.
}

bool CIcingdeathFrostTongueToken::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature, AttackSubject attacked) const
{
	return pCreature && EquippedByComparer(this)(pCreature);
}

bool CIcingdeathFrostTongueToken::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}
//____________________________________________________________________________
//
//____________________________________________________________________________
//
CFaerieDragonAToken::CFaerieDragonAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Faerie Dragon"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Faerie, Dragon), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Adventures in the Forgotten Realms version: used by Feywild Trickster.
}
//____________________________________________________________________________
//
//____________________________________________________________________________
//
CGuenhwyvarToken::CGuenhwyvarToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Guenhwyvar"), CardType::Creature | CardType::Legendary | CardType::Token,
		CREATURE_TYPE(Cat), nID,
		_T(""),
		Power(4), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
// Adventures in the Forgotten Realms: created by Drizzt Do'Urden.
}
//____________________________________________________________________________
//
CBooToken::CBooToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Boo"), CardType::Creature | CardType::Legendary | CardType::Token,
		CREATURE_TYPE(Hamster), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Adventures in the Forgotten Realms: created by Minsc, Beloved Ranger.
}
//____________________________________________________________________________
//
//____________________________________________________________________________
//
CTreefolkAToken::CTreefolkAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Treefolk"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Treefolk), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddReach(FALSE);

	// This token's power and toughness are each equal to the number of lands you control.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield, new CardTypeComparer(CardType::_Land, false)));
	AddAbility(cpAbility.GetPointer());
// Innistrad: Midnight Hunt version: used by Wrenn and Seven.
}
//____________________________________________________________________________
//
//____________________________________________________________________________
//
CZombieWToken::CZombieWToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Zombie), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);

	// Decayed: this creature can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// When it attacks, sacrifice it at end of combat.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZombieWToken::BeforeSchedule));
	AddAbility(cpAbility.GetPointer());
// Innistrad: Midnight Hunt version (decayed): used by Ghoulish Procession and other cards.
}

bool CZombieWToken::BeforeSchedule(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CScheduledCardModifier pModifier = CScheduledCardModifier(GetGame(),
		new CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice),
		TurnNumberDelta(+0), NodeId::EndOfCombatStep, true, CScheduledCardModifier::Operation::ApplyToLater,
		CScheduledCardModifier::DeltaOption::ActivePlayerTurn);
	pModifier.ApplyTo(this);
	return true;
}
//____________________________________________________________________________
//
CBirdNToken::CBirdNToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bird"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Bird), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddCanOnlyBlockFlying(FALSE);
// Innistrad: Midnight Hunt version: used by Ominous Roost.
}
//____________________________________________________________________________
//
//____________________________________________________________________________
//
CVampireFToken::CVampireFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Vampire"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Vampire), nID,
		_T(""),
		Power(3), Life(1))
{
	AddCardType(CardType::Black | CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
// Innistrad: Midnight Hunt version: used by Hungry for More.
}
//____________________________________________________________________________
//
CInsectMToken::CInsectMToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Insect"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Insect), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Innistrad: Midnight Hunt version: used by Rise of the Ants.
}
//____________________________________________________________________________
//
CBeastTToken::CBeastTToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Beast"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Beast), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Innistrad: Midnight Hunt version: used by Shadowbeast Sighting.
}
//____________________________________________________________________________
//
CElementalBFToken::CElementalBFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);

	// This token's power and toughness are each equal to the number of instant and sorcery cards in your graveyard plus the
	// number of cards with flashback you own in exile.
	// Partial: the cards with flashback in exile aren't counted.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Graveyard,
			new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)));
	AddAbility(cpAbility.GetPointer());
// Innistrad: Midnight Hunt version: used by Seize the Storm.
}
//____________________________________________________________________________
//
//____________________________________________________________________________
//
CZombieXToken::CZombieXToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Zombie), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Blue | CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Innistrad: Midnight Hunt version (X/X with +1/+1 counters): used by Corpse Cobble.
}
//____________________________________________________________________________
//
//____________________________________________________________________________
//
CVampireGToken::CVampireGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Vampire"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Vampire), nID,
		_T(""),
		Power(2), Life(3))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
// Innistrad: Crimson Vow version: used by Sorin the Mirthless.
}
//____________________________________________________________________________
//
//____________________________________________________________________________
//
CSpiritClericAToken::CSpiritClericAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit Cleric"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Spirit, Cleric), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	// This token's power and toughness are each equal to the number of Spirits you control.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield, new CreatureTypeComparer(CREATURE_TYPE(Spirit), false)));
	AddAbility(cpAbility.GetPointer());
// Innistrad: Crimson Vow version: used by Hallowed Haunting.
}
//____________________________________________________________________________
//
CBoarDToken::CBoarDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Boar"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Boar), nID,
		_T(""),
		Power(3), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Innistrad: Crimson Vow version: used by Rural Recruit.
}

//____________________________________________________________________________
//
CWolfNToken::CWolfNToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wolf"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Wolf), nID,
		_T(""),
		Power(3), Life(2))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

// Innistrad: Crimson Vow version: used by Kessig Wolfrider.
}

//____________________________________________________________________________
//
CDragonIllusionAToken::CDragonIllusionAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dragon Illusion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Dragon, Illusion), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Innistrad: Crimson Vow version: used by Manaform Hellkite (it becomes X/X).
}

//____________________________________________________________________________
//
CSlugAToken::CSlugAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Slug"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Slug), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Innistrad: Crimson Vow version: used by Toxrill, the Corrosive.
}

//____________________________________________________________________________
//
CZombieYToken::CZombieYToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Zombie), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Innistrad: Crimson Vow version: used by Geralf, Visionary Stitcher (it becomes X/X).
}

//____________________________________________________________________________
//
CVampireHToken::CVampireHToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Vampire"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Vampire), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White | CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddLifelink(FALSE);
// Innistrad: Crimson Vow version: used by Edgar Markov's Coffin.
}

//____________________________________________________________________________
//
CHumanSoldierBToken::CHumanSoldierBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Human Soldier"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Human, Soldier), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green | CardType::White, CardType::_ColorMask);

	// Training (an attack trigger that checks the other attackers as it resolves)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHumanSoldierBToken::BeforeTraining));
	AddAbility(cpAbility.GetPointer());
// Innistrad: Crimson Vow version (training): used by Torens, Fist of the Angels.
}

bool CHumanSoldierBToken::BeforeTraining(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || !IsAttacking())
		return true;
	int nPower = GET_INTEGER(GetPower());
	const CCountedCardContainer& battlefield = GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCreatureCard* pOther = dynamic_cast<CCreatureCard*>(battlefield.GetAt(i));
		if (pOther && pOther != this && pOther->IsAttacking() && GET_INTEGER(pOther->GetPower()) > nPower)
		{
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
			break;
		}
	}
	return true;
}

//____________________________________________________________________________
//
CSpiritVToken::CSpiritVToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(1), Life(1))
{
// Kamigawa: Neon Dynasty version (colorless): used by Sokenzan, Crucible of Defiance and other cards.
}

//____________________________________________________________________________
//
CNinjaAToken::CNinjaAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ninja"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Ninja), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddUnblockable(FALSE);
// Kamigawa: Neon Dynasty version: used by Kaito Shizuki.
}

//____________________________________________________________________________
//
CSamuraiAToken::CSamuraiAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Samurai"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Samurai), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddVigilance(FALSE);
// Kamigawa: Neon Dynasty version: used by The Wandering Emperor.
}

//____________________________________________________________________________
//
CTamiyosNotebookToken::CTamiyosNotebookToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Tamiyo's Notebook"), CardType::Artifact | CardType::Legendary | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// Spells you cast cost {2} less to cast.
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new TrueCardComparer, _T("2")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Draw a card.
	{
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T(""), 1));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
// Kamigawa: Neon Dynasty: created by Tamiyo, Compleated Sage.
}

//____________________________________________________________________________
//
CHumanMonkAToken::CHumanMonkAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Human Monk"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Human, Monk), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	// {T}: Add {G}.
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());
// Kamigawa: Neon Dynasty version: used by Careful Cultivation and Jugan Defends the Temple.
}

//____________________________________________________________________________
//
CGoblinShamanAToken::CGoblinShamanAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Goblin Shaman"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Goblin, Shaman), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	// Whenever this token attacks, create a Treasure token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoblinShamanAToken::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());
// Kamigawa: Neon Dynasty version: used by Fable of the Mirror-Breaker.
}

bool CGoblinShamanAToken::BeforeTreasure(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Treasure"), 55102, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSpiritWToken::CSpiritWToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Kamigawa: Neon Dynasty version: used by Gift of Wrath.
}

//____________________________________________________________________________
//
CRatRogueAToken::CRatRogueAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Rat Rogue"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Rat, Rogue), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Kamigawa: Neon Dynasty version: used by Tribute to Horobi.
}

//____________________________________________________________________________
//
CPilotAToken::CPilotAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Pilot"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Pilot), nID,
		_T(""),
		Power(1), Life(1))
	, m_Crewer(this, 2)
{
	// This token crews Vehicles as though its power were 2 greater. (CCrewerSupport, since Aetherdrift; it also counts for saddle)
// Kamigawa: Neon Dynasty version: used by Born to Drive.
}

//____________________________________________________________________________
//
CConstructFToken::CConstructFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Construct), nID,
		_T(""),
		Power(1), Life(1))
{
// Kamigawa: Neon Dynasty version: used by Oni-Cult Anvil.
}

//____________________________________________________________________________
//
CSpiritXToken::CSpiritXToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(4), Life(5))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Kamigawa: Neon Dynasty version: used by Invoke the Ancients.
}

//____________________________________________________________________________
//
CSpiritYToken::CSpiritYToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Kamigawa: Neon Dynasty version: used by Kura, the Boundless Sky (X/X).
}

//____________________________________________________________________________
//
CDragonSpiritAToken::CDragonSpiritAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dragon Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Dragon, Spirit), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Kamigawa: Neon Dynasty version: used by Goro-Goro, Disciple of Ryusei.
}

//____________________________________________________________________________
//
CConstructGToken::CConstructGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Construct), nID,
		_T(""),
		Power(3), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddHaste(FALSE);
// Kamigawa: Neon Dynasty version: used by Sokenzan Smelter.
}

//____________________________________________________________________________
//
CKeimiToken::CKeimiToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Keimi"), CardType::Creature | CardType::Token | CardType::Legendary,
		CREATURE_TYPE(Frog), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);

	// Whenever you cast an enchantment spell, each opponent loses 1 life and you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKeimiToken::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
// Kamigawa: Neon Dynasty version: used by Tatsunari, Toad Rider.
}

bool CKeimiToken::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CLifeModifier pLoss = CLifeModifier(Life(-1), this, PreventableType::NotPreventable, DamageType::NotDealingDamage);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			pLoss.ApplyTo(GetGame()->GetPlayer(ip));
	CLifeModifier(Life(+1), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CRhinoWarriorAToken::CRhinoWarriorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Rhino Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Rhino, Warrior), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Streets of New Capenna version: used by Vivien on the Hunt.
}

//____________________________________________________________________________
//
CCitizenCToken::CCitizenCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Citizen"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Citizen), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green | CardType::White, CardType::_ColorMask);
// Streets of New Capenna version: used by Rabble Rousing, Stimulus Package and other cards.
}

//____________________________________________________________________________
//
CFishAToken::CFishAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Fish"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Fish), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddUnblockable(FALSE);
// Streets of New Capenna version: used by Sleep with the Fishes.
}

//____________________________________________________________________________
//
CSpiritZToken::CSpiritZToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Streets of New Capenna version: used by Obscura Ascendancy.
}

//____________________________________________________________________________
//
COgreWarriorAToken::COgreWarriorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ogre Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Ogre, Warrior), nID,
		_T(""),
		Power(4), Life(3))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Streets of New Capenna version: used by Join the Maestros.
}

//____________________________________________________________________________
//
CWizardBToken::CWizardBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wizard"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Wizard), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);

	// {1}, Sacrifice this token: Counter target noncreature spell unless its controller pays {1}.
	counted_ptr<CActivatedAbility<CCounterSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CCounterSpell>>(this,
			_T("1"),
			new NegateCardComparer(new CardTypeComparer(CardType::Creature, false))));
	cpAbility->AddSacrificeCost();
	cpAbility->SetCanBeDenied();
	cpAbility->GetDenialCost().SetManaCost(_T("1"));
	AddAbility(cpAbility.GetPointer());
// Streets of New Capenna version: used by Mage's Attendant.
}

//____________________________________________________________________________
//
CRogueAToken::CRogueAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Rogue"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Rogue), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Streets of New Capenna version: used by Girder Goons.
}

//____________________________________________________________________________
//
CMonkBToken::CMonkBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Monk"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Monk), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

	// Prowess (as Monk (A) of Fate Reforged)
	typedef
		TTriggeredAbility< CTriggeredModifyCreatureAbility, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
	cpAbility->GetPowerModifier().SetPowerDelta(Power(+1));
	cpAbility->GetLifeModifier().SetLifeDelta(Life(+1));
	cpAbility->GetLifeModifier().SetPreventable(PreventableType::NotPreventable);
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());
// Dominaria United version: used by Jaya, Fiery Negotiator.
}

//____________________________________________________________________________
//
CPhyrexianAToken::CPhyrexianAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Phyrexian"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Phyrexian), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Dominaria United version: used by The Phasing of Zhalfir.
}

//____________________________________________________________________________
//
COrnithopterToken::COrnithopterToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ornithopter"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Thopter), nID,
		_T(""),
		Power(0), Life(2))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Dominaria United version: used by Yotia Declares War.
}

//____________________________________________________________________________
//
CBirdOToken::CBirdOToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bird"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Bird), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddCantBlock(FALSE);
// Dominaria United version: used by The Raven Man.
}

//____________________________________________________________________________
//
CElementalZEToken::CElementalZEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Dominaria United version: used by Lagomos, Hand of Hatred.
}

//____________________________________________________________________________
//
CSpiritAMToken::CSpiritAMToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever you draw a card, put a +1/+1 counter on this token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpiritAMToken::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
// The Brothers' War version: used by Teferi, Temporal Pilgrim.
}

bool CSpiritAMToken::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CGolemGToken::CGolemGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Golem"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Golem), nID,
		_T(""),
		Power(0), Life(0))
{
// The Brothers' War version: used by Mask of the Jadecrafter (an X/X Golem).
}

//____________________________________________________________________________
//
CZombieZToken::CZombieZToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Zombie), nID,
		_T(""),
		Power(3), Life(3))
{
// The Brothers' War version: used by Transmogrant Altar.
}

//____________________________________________________________________________
//
CForestDryadAToken::CForestDryadAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Forest Dryad"), CardType::Creature | CardType::_Land | CardType::Forest | CardType::Token,
		CREATURE_TYPE(Dryad), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

	// ({T}: Add {G}.) The Forest's mana ability (it's affected by summoning sickness, as a creature)
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());
// The Brothers' War version: used by Awaken the Woods.
}

//____________________________________________________________________________
//
CSoldierACToken::CSoldierACToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Soldier"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Soldier), nID,
		_T(""),
		Power(1), Life(1))
{
// The Brothers' War version: used by Emergency Weld, Mass Production and other cards.
}

//____________________________________________________________________________
//
CConstructHToken::CConstructHToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Construct), nID,
		_T(""),
		Power(2), Life(2))
{
// The Brothers' War version: used by Kayla's Command and other cards.
}

//____________________________________________________________________________
//
CRebelAToken::CRebelAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Rebel"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Rebel), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// Phyrexia: All Will Be One version: For Mirrodin!
}

//____________________________________________________________________________
//
CPhyrexianMiteAToken::CPhyrexianMiteAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Phyrexian Mite"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE2(Phyrexian, Mite), nID,
		_T(""),
		Power(1), Life(1))
{
	// Toxic 1
	SetToxic(1);

	// This token can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);
// Phyrexia: All Will Be One version: Basilica Shepherd, Charge of the Mites, Mirrex and other cards.
}

//____________________________________________________________________________
//
CPhyrexianBeastAToken::CPhyrexianBeastAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Phyrexian Beast"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Phyrexian, Beast), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

	// Toxic 1
	SetToxic(1);
// Phyrexia: All Will Be One version: Goliath Hatchery, Viral Spawning.
}

//____________________________________________________________________________
//
CDroneAToken::CDroneAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Drone"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Drone), nID,
		_T(""),
		Power(2), Life(2))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When this token leaves the battlefield, each opponent loses 2 life and you gain 2 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDroneAToken::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
// Phyrexia: All Will Be One version: Kaito, Dancing Shadow.
}

bool CDroneAToken::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pController)
			CLifeModifier(Life(-2), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pPlayer);
	}
	CLifeModifier(Life(+2), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CPhyrexianHorrorAToken::CPhyrexianHorrorAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Phyrexian Horror"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Phyrexian, Horror), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Phyrexia: All Will Be One version: Nissa, Ascended Animist (an X/X).
}

//____________________________________________________________________________
//
CSamuraiBToken::CSamuraiBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Samurai"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Samurai), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddDoubleStrike(FALSE);
// Phyrexia: All Will Be One version: The Eternal Wanderer.
}

//____________________________________________________________________________
//
CPhyrexianGoblinAToken::CPhyrexianGoblinAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Phyrexian Goblin"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Phyrexian, Goblin), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// Phyrexia: All Will Be One version: Churning Reservoir.
}

//____________________________________________________________________________
//
CPhyrexianGolemAToken::CPhyrexianGolemAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Phyrexian Golem"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE2(Phyrexian, Golem), nID,
		_T(""),
		Power(3), Life(3))
{
// Phyrexia: All Will Be One version: Incubation Sac.
}

//____________________________________________________________________________
//
CPhyrexianHorrorBToken::CPhyrexianHorrorBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Phyrexian Horror"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Phyrexian, Horror), nID,
		_T(""),
		Power(0), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Phyrexia: All Will Be One version: Urabrask's Forge (an X/1).
}

//____________________________________________________________________________
//
CTheHollowSentinelToken::CTheHollowSentinelToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("The Hollow Sentinel"), CardType::_ArtifactCreature | CardType::Legendary | CardType::Token,
		CREATURE_TYPE2(Phyrexian, Golem), nID,
		_T(""),
		Power(3), Life(3))
{
// Phyrexia: All Will Be One version: Venser, Corpse Puppet.
}

//____________________________________________________________________________
//
CIncubatorToken::CIncubatorToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Incubator"), CardType::Artifact | CardType::Incubator | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(0))
{
	// {2}: Transform this token. (CIncubateSupport::Transform: the back face is a 0/0 colorless Phyrexian artifact creature named
	// "Phyrexian Token")
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->SetAbilityText(_T("Transform this token. Activates"));
	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(
			cpAbility.GetPointer(),
			CPlayableIfTrait::PlayableCallback(this, &CIncubatorToken::CanTransform)));
	cpAbility->Add(cpTrait.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIncubatorToken::BeforeTransform));
	AddAbility(cpAbility.GetPointer());
// March of the Machine: Incubate.
}

CString CIncubatorToken::GetCardName(BOOL bIncludeDetails) const
{
	if (GetOrientation()->IsSecondFaced())
		return INCUBATOR_BACK_FACE_NAME;
	return __super::GetCardName(bIncludeDetails);
}

BOOL CIncubatorToken::CanTransform(BOOL bIncludeTricks)
{
	return CIncubateSupport::CanTransform(this);
}

bool CIncubatorToken::BeforeTransform(CAbilityAction* pAction)
{
	CIncubateSupport::Transform(this);
	return true;
}

//____________________________________________________________________________
//
CKnightFToken::CKnightFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Knight"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Knight), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddVigilance(FALSE);
// March of the Machine version: Invasion of New Phyrexia.
}

//____________________________________________________________________________
//
CElementalBHToken::CElementalBHToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue | CardType::Red, CardType::_ColorMask);
// March of the Machine version: Ral's Reinforcements.
}

//____________________________________________________________________________
//
CKrakenDToken::CKrakenDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Kraken"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Kraken), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
// March of the Machine version: Invasion of Segovia.
}

//____________________________________________________________________________
//
CWarriorFToken::CWarriorFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Warrior), nID,
		_T(""),
		Power(3), Life(2))
{
	AddCardType(CardType::Red | CardType::White, CardType::_ColorMask);

	// Whenever this token and at least one other creature token attack, put a +1/+1 counter on this token. (the other attacking token
	// is checked as the ability resolves)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWarriorFToken::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
// March of the Machine version: Valor's Reach Tag Team (the back face of Invasion of Kylem).
}

bool CWarriorFToken::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature != this && pCreature->GetCardType().IsToken() && pCreature->GetCardType().IsCreature() &&
			pCreature->IsAttacking())
		{
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
			break;
		}
	}
	return true;
}

//____________________________________________________________________________
//
CPhyrexianHydraAToken::CPhyrexianHydraAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Phyrexian Hydra"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Phyrexian, Hydra), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green | CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddReach(FALSE);
// March of the Machine version: Polukranos, Engine of Ruin.
}

//____________________________________________________________________________
//
CPhyrexianHydraBToken::CPhyrexianHydraBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Phyrexian Hydra"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Phyrexian, Hydra), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green | CardType::White, CardType::_ColorMask);
	GetCardKeyword()->AddLifelink(FALSE);
// March of the Machine version: Polukranos, Engine of Ruin.
}

//____________________________________________________________________________
//
CPhyrexianSaprolingAToken::CPhyrexianSaprolingAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Phyrexian Saproling"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Phyrexian, Saproling), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// March of the Machine version: Blightsower Thallid.
}

//____________________________________________________________________________
//
CFirstMateRagavanToken::CFirstMateRagavanToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("First Mate Ragavan"), CardType::Creature | CardType::Token | CardType::Legendary,
		CREATURE_TYPE2(Monkey, Pirate), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// March of the Machine version: Baral and Kari Zev.
}

//____________________________________________________________________________
//
CCursedRoleToken::CCursedRoleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cursed Role"), CardType::EnchantCreature | CardType::Role | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(0))
{
	// Enchant creature (a Role token: it's attached by the effect that creates it, it isn't cast)
	counted_ptr<CChgPwrTghAttrEnchant> cpEnchant(
		::CreateObject<CChgPwrTghAttrEnchant>(this, _T(""), Power(+0), Life(+0), CreatureKeyword::Null));
	m_pEnchant = cpEnchant.GetPointer();
	AddSpell(cpEnchant.GetPointer());
	m_pEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// Enchanted creature has base power and toughness 1/1.
	CPowerModifier* pPower = new CPowerModifier;
	pPower->SetPowerDelta(Power(1));
	pPower->SetToBase(TRUE);
	pPower->SetReplacement(TRUE);
	pPower->SetOneTurnOnly(FALSE);
	m_pEnchant->AddCreatureModifier(pPower);
	CLifeModifier* pLife = new CLifeModifier;
	pLife->SetLifeDelta(Life(1));
	pLife->SetToBase(TRUE);
	pLife->SetReplacement(TRUE);
	pLife->SetOneTurnOnly(FALSE);
	m_pEnchant->AddCreatureModifier(pLife);
// Wilds of Eldraine: the Cursed Role (rule 111.10j).
}

//____________________________________________________________________________
//
CMonsterRoleToken::CMonsterRoleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Monster Role"), CardType::EnchantCreature | CardType::Role | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(0))
{
	// Enchant creature (a Role token: it's attached by the effect that creates it, it isn't cast)
	counted_ptr<CChgPwrTghAttrEnchant> cpEnchant(
		::CreateObject<CChgPwrTghAttrEnchant>(this, _T(""), Power(+1), Life(+1), CreatureKeyword::Trample));
	m_pEnchant = cpEnchant.GetPointer();
	AddSpell(cpEnchant.GetPointer());
// Wilds of Eldraine: the Monster Role (rule 111.10k).
}

//____________________________________________________________________________
//
CRoyalRoleToken::CRoyalRoleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Royal Role"), CardType::EnchantCreature | CardType::Role | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(0))
	, m_Ward(this)
{
	// Enchant creature (a Role token: it's attached by the effect that creates it, it isn't cast)
	counted_ptr<CChgPwrTghAttrEnchant> cpEnchant(
		::CreateObject<CChgPwrTghAttrEnchant>(this, _T(""), Power(+1), Life(+1), CreatureKeyword::Null));
	m_pEnchant = cpEnchant.GetPointer();
	AddSpell(cpEnchant.GetPointer());

	// Ward {1} for the enchanted creature
	m_Ward.SetManaCost(_T("1"));
	m_Ward.SetEnchantedCreature(TRUE);
// Wilds of Eldraine: the Royal Role (rule 111.10m).
}

//____________________________________________________________________________
//
CSorcererRoleToken::CSorcererRoleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Sorcerer Role"), CardType::EnchantCreature | CardType::Role | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(0))
{
	// Enchant creature (a Role token: it's attached by the effect that creates it, it isn't cast)
	counted_ptr<CChgPwrTghAttrEnchant> cpEnchant(
		::CreateObject<CChgPwrTghAttrEnchant>(this, _T(""), Power(+1), Life(+1), CreatureKeyword::Null));
	m_pEnchant = cpEnchant.GetPointer();
	AddSpell(cpEnchant.GetPointer());

	// Enchanted creature has "Whenever this creature attacks, scry 1." (a trigger of the Role)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSorcererRoleToken::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSorcererRoleToken::BeforeScry));
	AddAbility(cpAbility.GetPointer());
// Wilds of Eldraine: the Sorcerer Role (rule 111.10n).
}

bool CSorcererRoleToken::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature, AttackSubject attacked) const
{
	return pCreature && (const CCard*)pCreature == (const CCard*)m_pEnchant->GetEnchantedOnCard();
}

bool CSorcererRoleToken::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CWickedRoleToken::CWickedRoleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wicked Role"), CardType::EnchantCreature | CardType::Role | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(0))
{
	// Enchant creature (a Role token: it's attached by the effect that creates it, it isn't cast)
	counted_ptr<CChgPwrTghAttrEnchant> cpEnchant(
		::CreateObject<CChgPwrTghAttrEnchant>(this, _T(""), Power(+1), Life(+1), CreatureKeyword::Null));
	m_pEnchant = cpEnchant.GetPointer();
	AddSpell(cpEnchant.GetPointer());

	// When this token is put into a graveyard from the battlefield, each opponent loses 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWickedRoleToken::BeforeLoseLife));
	AddAbility(cpAbility.GetPointer());
// Wilds of Eldraine: the Wicked Role (rule 111.10q).
}

bool CWickedRoleToken::BeforeLoseLife(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CLifeModifier pModifier = CLifeModifier(Life(-1), this, PreventableType::NotPreventable, DamageType::NotDealingDamage);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			pModifier.ApplyTo(GetGame()->GetPlayer(ip));
	return true;
}

//____________________________________________________________________________
//
CYoungHeroRoleToken::CYoungHeroRoleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Young Hero Role"), CardType::EnchantCreature | CardType::Role | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(0))
{
	// Enchant creature (a Role token: it's attached by the effect that creates it, it isn't cast)
	counted_ptr<CChgPwrTghAttrEnchant> cpEnchant(
		::CreateObject<CChgPwrTghAttrEnchant>(this, _T(""), Power(+0), Life(+0), CreatureKeyword::Null));
	m_pEnchant = cpEnchant.GetPointer();
	AddSpell(cpEnchant.GetPointer());

	// Enchanted creature has "Whenever this creature attacks, if its toughness is 3 or less, put a +1/+1 counter on it." (a trigger of
	// the Role)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CYoungHeroRoleToken::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CYoungHeroRoleToken::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
// Wilds of Eldraine: the Young Hero Role (rule 111.10r).
}

bool CYoungHeroRoleToken::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature, AttackSubject attacked) const
{
	if (!pCreature || (const CCard*)pCreature != (const CCard*)m_pEnchant->GetEnchantedOnCard())
		return false;
	return GET_INTEGER(pCreature->GetToughness()) <= 3;
}

bool CYoungHeroRoleToken::BeforeCounter(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(m_pEnchant->GetEnchantedOnCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield && GET_INTEGER(pCreature->GetToughness()) <= 3)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CNightmareBToken::CNightmareBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Nightmare"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Nightmare), nID,
		_T(""),
		Power(1), Life(1))
	, m_nExileTurn(-1)
{
	AddCardType(CardType::Black, CardType::_ColorMask);

	// (remembers the turn a card was put into exile, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Exile));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNightmareBToken::SetExileContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of combat on your turn, if a card was put into exile this turn, put a +1/+1 counter on this token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNightmareBToken::SetCombatContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNightmareBToken::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
// Wilds of Eldraine version: Ashiok, Wicked Manipulator.
}

bool CNightmareBToken::SetExileContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nExileTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CNightmareBToken::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nExileTurn == GetGame()->GetGameTurnNumber();
}

bool CNightmareBToken::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CFaerieBToken::CFaerieBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Faerie"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Faerie), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddCanOnlyBlockFlying(FALSE);
// Wilds of Eldraine version: Faerie Slumber Party, Into the Fae Court.
}

//____________________________________________________________________________
//
CRatEToken::CRatEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Rat"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Rat), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBlock(FALSE);
// Wilds of Eldraine version: Song of Totentanz.
}

//____________________________________________________________________________
//
CVampireDemonAToken::CVampireDemonAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Vampire Demon"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Vampire, Demon), nID,
		_T(""),
		Power(4), Life(3))
{
	AddCardType(CardType::White | CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// The Lost Caverns of Ixalan version: Canonized in Blood.
}

//____________________________________________________________________________
//
CSkeletonPirateAToken::CSkeletonPirateAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Skeleton Pirate"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Skeleton, Pirate), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// The Lost Caverns of Ixalan version: Corpses of the Lost.
}

//____________________________________________________________________________
//
CDinosaurCToken::CDinosaurCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dinosaur"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Dinosaur), nID,
		_T(""),
		Power(3), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// The Lost Caverns of Ixalan version: Poetic Ingenuity.
}

//____________________________________________________________________________
//
CGolemHToken::CGolemHToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Golem"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Golem), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);
// The Lost Caverns of Ixalan version: Master's Guide-Mural, Master's Manufactory.
}

//____________________________________________________________________________
//
CGnomeSoldierAToken::CGnomeSoldierAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Gnome Soldier"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE2(Gnome, Soldier), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	// This token's power and toughness are each equal to the number of artifacts and/or creatures you control. (as Construct (C))
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
			ZoneId::Battlefield,
			new CardTypeComparer(CardType::Artifact | CardType::Creature, false)));

	AddAbility(cpAbility.GetPointer());
// The Lost Caverns of Ixalan version: Thousand Moons Smithy.
}

//____________________________________________________________________________
//
CFungusDinosaurAToken::CFungusDinosaurAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Fungus Dinosaur"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Fungus, Dinosaur), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// The Lost Caverns of Ixalan version: The Skullspore Nexus (its base power and toughness are set as it's created).
}

//____________________________________________________________________________
//
CDinosaurDToken::CDinosaurDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dinosaur"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Dinosaur), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// The Lost Caverns of Ixalan version: Nurturing Bristleback, Roar of the Fifth People.
}

//____________________________________________________________________________
//
CFungusAToken::CFungusAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Fungus"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Fungus), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBlock(FALSE);
// The Lost Caverns of Ixalan version: Broodrage Mycoid, Synapse Necromage.
}

//____________________________________________________________________________
//
CDinosaurEggAToken::CDinosaurEggAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dinosaur Egg"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Dinosaur, Egg), nID,
		_T(""),
		Power(0), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// The Lost Caverns of Ixalan version: Palani's Hatcher.
}

//____________________________________________________________________________
//
CCloakedToken::CCloakedToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cloaked"), CardType::Creature | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(2), Life(2))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// Turn it face up any time for its mana cost if it's a creature card. (CCloakSupport::Cloak sets the cost)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->SetAbilityText(_T("Turn this creature face up. Activates"));
	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(
			cpAbility.GetPointer(),
			CPlayableIfTrait::PlayableCallback(this, &CCloakedToken::CanTurnFaceUp)));
	cpAbility->Add(cpTrait.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCloakedToken::BeforeTurnFaceUp));
	m_pTurnFaceUpAbility = cpAbility.GetPointer();
	AddAbility(cpAbility.GetPointer());
// Murders at Karlov Manor: Cloak.
}

BOOL CCloakedToken::CanTurnFaceUp(BOOL bIncludeTricks)
{
	return CCloakSupport::CanTurnFaceUp(this);
}

bool CCloakedToken::BeforeTurnFaceUp(CAbilityAction* pAction)
{
	CCloakSupport::TurnFaceUp(this);
	return true;
}

void CCloakedToken::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement, BOOL can_dredge)
{
	// Leaving the battlefield to a graveyard, a hand or a library: the cloaked card goes there (as CMdfcBackFaceLandCard)
	ZoneId toZoneId = pToZone->GetZoneId();
	CCard* pCard = NULL;
	if (GetZoneId() == ZoneId::Battlefield && toZoneId != ZoneId::Battlefield)
	{
		pCard = m_pCloakedCard;
		m_pCloakedCard = NULL;
	}

	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);

	if (pCard && pCard->GetZoneId() == ZoneId::Exile &&
		(toZoneId == ZoneId::Hand || toZoneId == ZoneId::Library || toZoneId == ZoneId::Graveyard))
		pCard->Move(pCard->GetOwner()->GetZoneById(toZoneId), pByPlayer, moveType, cardPlacement, can_dredge);
}

//____________________________________________________________________________
//
CMerfolkBToken::CMerfolkBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Merfolk"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Merfolk), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Murders at Karlov Manor version: A Killer Among Us.
}

//____________________________________________________________________________
//
CSkeletonDToken::CSkeletonDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Skeleton"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Skeleton), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Murders at Karlov Manor version: Case of the Stashed Skeleton.
}

//____________________________________________________________________________
//
CDetectiveAToken::CDetectiveAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Detective"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Detective), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);
// Murders at Karlov Manor version: Chalk Outline.
}

//____________________________________________________________________________
//
CSpiderGToken::CSpiderGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spider"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spider), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Used by Izoni, Center of the Web (MKM)
}

//____________________________________________________________________________
//
CVojaFenstalkerToken::CVojaFenstalkerToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Voja Fenstalker"), CardType::Creature | CardType::Legendary | CardType::Token,
		CREATURE_TYPE(Wolf), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::Green | CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
// Used by Tolsimir, Midnight's Light (MKM)
}

//____________________________________________________________________________
//
CMercenaryAToken::CMercenaryAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Mercenary"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Mercenary), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

	// {T}: Target creature you control gets +1/+0 until end of turn. Activate only as a sorcery.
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
// Outlaws of Thunder Junction version: At Knifepoint, Brimstone Roundup, Lassoed by the Law, Rakish Crew and others.
}

//____________________________________________________________________________
//
COxBToken::COxBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ox"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Ox), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Used by Bovine Intervention (OTJ)
}

//____________________________________________________________________________
//
CVarmintAToken::CVarmintAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Varmint"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Varmint), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Used by Rise of the Varmints (OTJ)
}

//____________________________________________________________________________
//
CElementalBJToken::CElementalBJToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// X/X with +1/+1 counters: Dance of the Tumbleweeds, Tumbleweed Rising (OTJ)
}

//____________________________________________________________________________
//
CSheepAToken::CSheepAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Sheep"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Sheep), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Used by Bridled Bighorn (OTJ)
}

//____________________________________________________________________________
//
CScorpionDragonAToken::CScorpionDragonAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Scorpion Dragon"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Scorpion, Dragon), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Used by Magda, the Hoardmaster (OTJ)
}

//____________________________________________________________________________
//
CZombieRogueAToken::CZombieRogueAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie Rogue"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Zombie, Rogue), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Blue | CardType::Black, CardType::_ColorMask);
// Used by Gisa, the Hellraiser and Rictus Robber (OTJ)
}

//____________________________________________________________________________
//
CVampireRogueAToken::CVampireRogueAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Vampire Rogue"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Vampire, Rogue), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddLifelink(FALSE);
// Used by Baron Bertram Graywater (OTJ)
}

//____________________________________________________________________________
//
CBeauToken::CBeauToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Beau"), CardType::Creature | CardType::Token | CardType::Legendary,
		CREATURE_TYPE(Ox), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);

	// Beau's power and toughness are each equal to the number of lands you control. (as Molimo, Maro-Sorcerer)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
			ZoneId::Battlefield,
			new CardTypeComparer(CardType::_Land, false)));
	AddAbility(cpAbility.GetPointer());
// Outlaws of Thunder Junction version: Bonny Pall, Clearcutter.
}

//____________________________________________________________________________
//
CFishBToken::CFishBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Fish"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Fish), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Bloomburrow version: used by Fountainport and the gifts of a tapped Fish.
}

//____________________________________________________________________________
//
COtterAToken::COtterAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Otter"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Otter), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue | CardType::Red, CardType::_ColorMask);

	// Prowess (as Goblin Wizard (A))
	typedef
		TTriggeredAbility< CTriggeredModifyCreatureAbility, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
	cpAbility->GetPowerModifier().SetPowerDelta(Power(+1));
	cpAbility->GetLifeModifier().SetLifeDelta(Life(+1));
	cpAbility->GetLifeModifier().SetPreventable(PreventableType::NotPreventable);
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());
// Bloomburrow version: used by Ral, Crackling Wit.
}

//____________________________________________________________________________
//
CRabbitAToken::CRabbitAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Rabbit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Rabbit), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Bloomburrow version: used by Carrot Cake and other BLB cards.
}

//____________________________________________________________________________
//
CWallEToken::CWallEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wall"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Wall), nID,
		_T(""),
		Power(0), Life(4))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddDefender(FALSE);
// Bloomburrow version: used by Builder's Talent.
}

//____________________________________________________________________________
//
CSwordAToken::CSwordAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Sword"), CardType::Artifact | CardType::Equipment | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(0))
{
	// Equipped creature gets +1/+1. Equip {2} (as Icingdeath, Frost Tongue)
	counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("2")));
	cpAbility->AddCreatureModifier(new CPowerModifier(Power(+1), FALSE));
	cpAbility->AddCreatureModifier(new CLifeModifier(Life(+1), this, PreventableType::NotPreventable, DamageType::NotDealingDamage, FALSE));
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());
// Bloomburrow version: used by Blacksmith's Talent.
}

//____________________________________________________________________________
//
CSnailAToken::CSnailAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Snail"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Snail), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Used by Wick, the Whorled Mind (BLB)
}

//____________________________________________________________________________
//
CCragflameAToken::CCragflameAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cragflame"), CardType::Artifact | CardType::Equipment | CardType::Legendary | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(0))
{
	// Equipped creature gets +1/+1 and has vigilance, trample, and haste. Equip {2} (as Sword (A) and Loxodon Warhammer)
	counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("2")));
	cpAbility->AddCreatureModifier(new CPowerModifier(Power(+1), FALSE));
	cpAbility->AddCreatureModifier(new CLifeModifier(Life(+1), this, PreventableType::NotPreventable, DamageType::NotDealingDamage, FALSE));
	cpAbility->AddCreatureModifier(new CCreatureKeywordModifier(CreatureKeyword::Vigilance, true, false));
	cpAbility->AddCreatureModifier(new CCreatureKeywordModifier(CreatureKeyword::Trample, true, false));
	cpAbility->AddCreatureModifier(new CCreatureKeywordModifier(CreatureKeyword::Haste, true, false));
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());
// Bloomburrow version: used by Mabel, Heir to Cragflame.
}

//____________________________________________________________________________
//
CManifestedToken::CManifestedToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Manifested"), CardType::Creature | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(2), Life(2))
{
	// Turn it face up any time for its mana cost if it's a creature card. (CCloakSupport::Manifest sets the cost)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->SetAbilityText(_T("Turn this creature face up. Activates"));
	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(
			cpAbility.GetPointer(),
			CPlayableIfTrait::PlayableCallback(this, &CManifestedToken::CanTurnFaceUp)));
	cpAbility->Add(cpTrait.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CManifestedToken::BeforeTurnFaceUp));
	m_pTurnFaceUpAbility = cpAbility.GetPointer();
	AddAbility(cpAbility.GetPointer());
// Duskmourn: House of Horror: Manifest dread.
}

BOOL CManifestedToken::CanTurnFaceUp(BOOL bIncludeTricks)
{
	return CCloakSupport::CanTurnFaceUp(this);
}

bool CManifestedToken::BeforeTurnFaceUp(CAbilityAction* pAction)
{
	CCloakSupport::TurnFaceUp(this);
	return true;
}

void CManifestedToken::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement, BOOL can_dredge)
{
	// Leaving the battlefield to a graveyard, a hand or a library: the manifested card goes there (as CCloakedToken)
	ZoneId toZoneId = pToZone->GetZoneId();
	CCard* pCard = NULL;
	if (GetZoneId() == ZoneId::Battlefield && toZoneId != ZoneId::Battlefield)
	{
		pCard = m_pCloakedCard;
		m_pCloakedCard = NULL;
	}

	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);

	if (pCard && pCard->GetZoneId() == ZoneId::Exile &&
		(toZoneId == ZoneId::Hand || toZoneId == ZoneId::Library || toZoneId == ZoneId::Graveyard))
		pCard->Move(pCard->GetOwner()->GetZoneById(toZoneId), pByPlayer, moveType, cardPlacement, can_dredge);
}

//____________________________________________________________________________
//
CGlimmerAToken::CGlimmerAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Glimmer"), CardType::Creature | CardType::GlobalEnchantment | CardType::Token,
		CREATURE_TYPE(Glimmer), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Duskmourn: House of Horror version: Glimmerlight, Grand Entryway, Glimmer Seeker...
}

//____________________________________________________________________________
//
CHorrorDToken::CHorrorDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Horror"), CardType::Creature | CardType::GlobalEnchantment | CardType::Token,
		CREATURE_TYPE(Horror), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Duskmourn: House of Horror version: Defiled Crypt.
}

//____________________________________________________________________________
//
CToyAToken::CToyAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Toy"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Toy), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Duskmourn: House of Horror version: Dollmaker's Shop.
}

//____________________________________________________________________________
//
CDemonGToken::CDemonGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Demon"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Demon), nID,
		_T(""),
		Power(6), Life(6))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Duskmourn: House of Horror version: Ritual Chamber.
}

//____________________________________________________________________________
//
CSpiritANToken::CSpiritANToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Duskmourn: House of Horror version: Misty Salon (X/X with +1/+1 counters).
}

//____________________________________________________________________________
//
CGremlinAToken::CGremlinAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Gremlin"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Gremlin), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// Duskmourn: House of Horror version: Midnight Mayhem.
}

//____________________________________________________________________________
//
CInsectABToken::CInsectABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Insect"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Insect), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by DSK Overlord of the Mistmoors
}

//____________________________________________________________________________
//
CSpiritAOToken::CSpiritAOToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(3), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by DSK Ghostly Dancers
}

//____________________________________________________________________________
//
CBeastADToken::CBeastADToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Beast"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Beast), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Used by DSK Toby, Beastie Befriender (not implemented: This token can't attack or block alone.)
}

//____________________________________________________________________________
//
CSpiderHToken::CSpiderHToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spider"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spider), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddReach(FALSE);
// Used by DSK Twitching Doll
}

//____________________________________________________________________________
//
CEverywhereToken::CEverywhereToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Everywhere"),
		CardType::NonbasicLand | CardType::Plains | CardType::Island | CardType::Swamp | CardType::Mountain | CardType::Forest |
		CardType::Token,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(0), Life(0))
{
	// A colorless land that is every basic land type: {T}: Add {W}, {U}, {B}, {R}, or {G}.
	LPCTSTR mana[5] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
// Used by DSK Overlord of the Hauntwoods
}

//____________________________________________________________________________
//
CInsectACToken::CInsectACToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Insect"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Insect), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by DSK Broodspinner and The Swarmweaver
}

//____________________________________________________________________________
//
CPrimotheIndivisibleToken::CPrimotheIndivisibleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Primo, the Indivisible"), CardType::Creature | CardType::Legendary | CardType::Token,
		CREATURE_TYPE(Fractal), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green | CardType::Blue, CardType::_ColorMask);
// Used by DSK Zimone, All-Questioning
}

//____________________________________________________________________________
//
CPilotBToken::CPilotBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Pilot"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Pilot), nID,
		_T(""),
		Power(1), Life(1))
	, m_Crewer(this, 2)
{
	// This token saddles Mounts and crews Vehicles as though its power were 2 greater. (CCrewerSupport)
// Aetherdrift version: used by Back on Track, Cloudspire Coordinator, Defend the Rider, Roadside Assistance, Valor's Flagship and
// the Roads (Country Roads, Foul Roads, Reef Roads, Rocky Roads, Wild Roads).
}

//____________________________________________________________________________
//
CVehicleAToken::CVehicleAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Vehicle"), CardType::Artifact | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
	, m_Crew(this)
{
	// Crew 1 (the 3/2 creature it becomes is Vehicle (A) (Vehicle) in ATokens)
	m_Crew.AddCrewAbility(1, _T("Vehicle (A) (Vehicle)"), 64257);
// Aetherdrift version: used by Mu Yanling, Wind Rider and Chandra, Spark Hunter.
}

//____________________________________________________________________________
//
CDinosaurDragonAToken::CDinosaurDragonAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dinosaur Dragon"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Dinosaur, Dragon), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by Draconautics Engineer (DFT)
}

//____________________________________________________________________________
//
CWarriorMobilizeToken::CWarriorMobilizeToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Warrior), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

	// Mobilize (TDM): "Sacrifice them at the beginning of the next end step." (as Elemental (Y), sacrificed instead of exiled)
	{
		typedef
			TTriggeredAbility< CTriggeredMoveCardAbility, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetMoveCardModifier().SetToZone(ZoneId::Graveyard);
		cpAbility->GetMoveCardModifier().SetMoveType(MoveType::Sacrifice);

		cpAbility->AddAbilityTag(AbilityTag(ZoneId::Battlefield, ZoneId::Graveyard));

		AddAbility(cpAbility.GetPointer());
	}
// TDM: Mobilize; sacrificed at the beginning of the next end step
}

//____________________________________________________________________________
//
CSpiritAPToken::CSpiritAPToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// TDM: Great Arashin City, Revival of the Ancestors
}

//____________________________________________________________________________
//
CElephantFToken::CElephantFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elephant"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Elephant), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// TDM: Mammoth Bellow, Roar of Endless Song
}

//____________________________________________________________________________
//
CSoldierVToken::CSoldierVToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Soldier"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Soldier), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Used by TDM Teeming Dragonstorm
}

//____________________________________________________________________________
//
CZombieDruidAToken::CZombieDruidAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Zombie Druid"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Zombie, Druid), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// Used by TDM The Sibsig Ceremony
}

//____________________________________________________________________________
//
CSpiritAQToken::CSpiritAQToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// Used by TDM Abzan Monument and Endure (X/X: SetBasePowerToughness)
}

//____________________________________________________________________________
//
CWarriorGToken::CWarriorGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Warrior"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Warrior), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// Used by TDM Mardu Monument
}

//____________________________________________________________________________
//
CReliquaryDragonAToken::CReliquaryDragonAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Reliquary Dragon"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Dragon), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::White | CardType::Blue | CardType::Black | CardType::Red | CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// When this token enters, it deals 3 damage to any target. (as Human Rogue (A))
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(
		new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false));
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReliquaryDragonAToken::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
// Used by TDM Dragonbroods' Relic
}

bool CReliquaryDragonAToken::BeforeDamage(CAbilityAction* pAction)
{
	CLifeModifier pModifier = CLifeModifier(Life(-3), this, PreventableType::Preventable,
		DamageType::AbilityDamage | DamageType::NonCombatDamage);

	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	CCard* pCard = pAction->GetAssociatedCard();
	if (pPlayer)
		pModifier.ApplyTo(pPlayer);
	else if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
		if (pCreature && pCard->GetCardType().IsCreature())
			pModifier.ApplyTo(pCreature);
		else if (pCard->GetCardType().IsPlaneswalker())
			CCardCounterModifier(LOYALTY_COUNTER, -3).ApplyTo(pCard);	// (the planeswalkers lose loyalty)
	}
	return false;
}

//____________________________________________________________________________
//
CRobotAToken::CRobotAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Robot"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Robot), nID,
		_T(""),
		Power(2), Life(2))
{
// Used by EOE (2/2 colorless Robot artifact creature)
}

//____________________________________________________________________________
//
CDroneBToken::CDroneBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Drone"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Drone), nID,
		_T(""),
		Power(1), Life(1))
{
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddCanOnlyBlockFlying(FALSE);
// Used by EOE (1/1 colorless Drone with flying that can block only creatures with flying)
}

//____________________________________________________________________________
//
CMunitionsToken::CMunitionsToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Munitions"), CardType::Artifact | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// When this token leaves the battlefield, it deals 2 damage to any target. (as Drone (A); the target as Chandra, Spark
	// Hunter Emblem)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(
		new CardTypeComparer(CardType::Creature | CardType::Planeswalker | CardType::Battle, false));
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMunitionsToken::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
// Edge of Eternities: Weapons Manufacturing.
}

bool CMunitionsToken::BeforeDamage(CAbilityAction* pAction)
{
	CLifeModifier pModifier = CLifeModifier(Life(-2), this, PreventableType::Preventable, DamageType::AbilityDamage | DamageType::NonCombatDamage);
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	CCard* pCard = pAction->GetAssociatedCard();
	if (pPlayer)
		pModifier.ApplyTo(pPlayer);
	else if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		if (pCard->GetCardType().IsCreature() && dynamic_cast<CCreatureCard*>(pCard))
			pModifier.ApplyTo((CCreatureCard*)pCard);
		else if (dynamic_cast<CPlaneswalkerCard*>(pCard))
			pModifier.ApplyTo((CPlaneswalkerCard*)pCard);	// (a planeswalker or a battle)
	}
	return false;
}

//____________________________________________________________________________
//
CRobotHarrierToken::CRobotHarrierToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Robot"), CardType::_ArtifactCreature | CardType::Token,
		CREATURE_TYPE(Robot), nID,
		_T(""),
		Power(2), Life(2))
{
	// Kavaron Harrier (EOE): "Sacrifice that token at end of combat." (as Warrior (Mobilize), at the end of combat step)
	typedef
		TTriggeredAbility< CTriggeredMoveCardAbility, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndOfCombatStep));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetMoveCardModifier().SetToZone(ZoneId::Graveyard);
	cpAbility->GetMoveCardModifier().SetMoveType(MoveType::Sacrifice);
	cpAbility->AddAbilityTag(AbilityTag(ZoneId::Battlefield, ZoneId::Graveyard));
	AddAbility(cpAbility.GetPointer());
// EOE: Kavaron Harrier; sacrificed at end of combat
}

//____________________________________________________________________________
//
CCadetToken::CCadetToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cadet"), CardType::Creature | CardType::Token,
		CREATURE_TYPE2(Wizard, Soldier), nID,
		_T(""),
		Power(2), Life(2))
{
// Used by FRA (Cadet: Ajani Unrelenting, Hexhaven Battalion, Peer Review...)
}

//____________________________________________________________________________
//
CBeastAEToken::CBeastAEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Beast"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Beast), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
// Used by FRA Garruk, Curse Breaker and Garruk, Veiled Butcher
}

//____________________________________________________________________________
//
CIllusionFToken::CIllusionFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Illusion"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Illusion), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Used by FRA The Theorist, Jace Beleren
}

//____________________________________________________________________________
//
CJaceFRAToken::CJaceFRAToken(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Jace"), nID,
		_T(""), PlaneswalkerType::Jace, 0, CardType::Planeswalker | CardType::Token)
{
	// A blue Jace planeswalker token (Empower Jace, Reality Fracture). It enters with no loyalty counters: FraEmpowerJace (module
	// RealityFracture) puts them right after creating it.
	AddCardType(CardType::Blue, CardType::_ColorMask);

	// -1: Surveil 1.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("")));

		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -1);
		cpAbility->GetResolutionModifier().CPlayerModifiers::push_back(new CSurveilModifier(pGame, 1, this));
		cpAbility->SetAbilityText(_T("-1: Surveil 1."));
		AddAbility(cpAbility.GetPointer());
	}
	// -3: Draw a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("")));

		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -3);
		cpAbility->GetResolutionModifier().CPlayerModifiers::push_back(
			new CDrawCardModifier(pGame, MinimumValue(1), MaximumValue(1)));
		cpAbility->SetAbilityText(_T("-3: Draw a card."));
		AddAbility(cpAbility.GetPointer());
	}
// Reality Fracture: Empower Jace (FraEmpowerJace).
}

//____________________________________________________________________________
//
CHeartwoodToken::CHeartwoodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Heartwood"), CardType::Artifact | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);

	// {T}: Add {R} or {G}. (as Firewild Borderpost)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, RED_MANA_TEXT));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, GREEN_MANA_TEXT));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
// Reality Fracture version: used by Soul Tether (prepare spell) and Hungering Puppetbeast.
}

//____________________________________________________________________________
//
CMowuFRAToken::CMowuFRAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Mowu"), CardType::Creature | CardType::Token | CardType::Legendary,
		CREATURE_TYPE(Dog), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Reality Fracture version: used by Jiang Yanggu, Never Alone.
}

//____________________________________________________________________________
//
CForestTentacleToken::CForestTentacleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Forest Tentacle"), CardType::Creature | CardType::_Land | CardType::Forest | CardType::Token,
		CREATURE_TYPE(Tentacle), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

	// ({T}: Add {G}.) The Forest's mana ability (it's affected by summoning sickness, as a creature; as Forest Dryad (A))
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());
// Reality Fracture version: used by Verdant Kraken.
}

//____________________________________________________________________________
//
CAngelFRAToken::CAngelFRAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Angel"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Angel), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Reality Fracture version: used by Lyra, Tolarian Archangel.
}

//____________________________________________________________________________
//
CLeviathanFRAToken::CLeviathanFRAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Leviathan"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Leviathan), nID,
		_T(""),
		Power(8), Life(8))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCardKeyword()->AddHexproof(FALSE);
// Reality Fracture version: used by Kiora of Salt and Sand.
}

//____________________________________________________________________________
//
CLotusToken::CLotusToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Lotus"), CardType::Artifact | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,
		_T(""),
		Power(0), Life(1))
{
	// {T}, Sacrifice this token: Add three mana of any one color. (one mana ability for each color, as the Treasure token)
	LPCTSTR colors[] = {
		WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT,
		BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT };
	for (int i = 0; i < _countof(colors); ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		AddAbility(cpAbility.GetPointer());
	}
// Reality Fracture version: used by Kwia Vigorbloom.
}

//____________________________________________________________________________
//
CSculptureTreasureToken::CSculptureTreasureToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Sculpture Treasure"), CardType::_ArtifactCreature | CardType::Treasure | CardType::Token,
		CreatureType(SingleCreatureType::Null), nID,	// (the engine has no Sculpture creature type)
		_T(""),
		Power(1), Life(1))
{
	// {T}, Sacrifice this token: Add one mana of any color. (as the Treasure token; it's affected by summoning sickness, as a
	// creature)
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < _countof(colors); ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		AddAbility(cpAbility.GetPointer());
	}
// Reality Fracture version: used by Vraska, Soul of Stone.
}

//____________________________________________________________________________
//
