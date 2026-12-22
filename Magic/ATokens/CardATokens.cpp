#include "stdafx.h"
#include "CardATokens.h"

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
		DEFINE_TOKEN(CAnimatedArtifactAToken);
		DEFINE_TOKEN(CAnimatedArtifactBToken);
		DEFINE_TOKEN(CAnimatedForestAToken);
		DEFINE_TOKEN(CAnimatedForestBToken);
		DEFINE_TOKEN(CAnimatedGideonJuraToken);
		DEFINE_TOKEN(CAnimatedGideonChampionOfJusticeToken);
		DEFINE_TOKEN(CAnimatedLandAToken);
		DEFINE_TOKEN(CAnimatedLandBToken);
		DEFINE_TOKEN(CAnimatedLandCToken);
		DEFINE_TOKEN(CAnimatedLandDToken);
		DEFINE_TOKEN(CAnimatedLandEToken);
		DEFINE_TOKEN(CAnimatedLandFToken);
		DEFINE_TOKEN(CAnimatedLandGToken);
		DEFINE_TOKEN(CAnimatedLandHToken);
		DEFINE_TOKEN(CAnimatedSwampToken);
		DEFINE_TOKEN(CAngelAAToken);
		DEFINE_TOKEN(CApeAAToken);
		DEFINE_TOKEN(CAssemblyWorkerAAToken);
		DEFINE_TOKEN(CAtogAAToken);
		DEFINE_TOKEN(CBeastAAToken);
		DEFINE_TOKEN(CBeastABToken);
		DEFINE_TOKEN(CBeastACToken);
		DEFINE_TOKEN(CBirdAAToken);
		DEFINE_TOKEN(CBirdABToken);
		DEFINE_TOKEN(CBlinkmothAAToken);
		DEFINE_TOKEN(CBlinkmothABToken);										
		DEFINE_TOKEN(CCentaurAAToken);
		DEFINE_TOKEN(CConstructAAToken);
		DEFINE_TOKEN(CConstructABToken);
		DEFINE_TOKEN(CConstructACToken);
		DEFINE_TOKEN(CConstructADToken);
		DEFINE_TOKEN(CConstructAEToken);
		DEFINE_TOKEN(CConstructAFToken);
		DEFINE_TOKEN(CCrabAAToken);
		DEFINE_TOKEN(CDevilAAToken);
		DEFINE_TOKEN(CDragonAAToken);
		DEFINE_TOKEN(CDragonABToken);
		DEFINE_TOKEN(CDragonACToken);
		DEFINE_TOKEN(CDragonADToken);
		DEFINE_TOKEN(CDragonAEToken);
		DEFINE_TOKEN(CElementalAAToken);
		DEFINE_TOKEN(CElementalABToken);
		DEFINE_TOKEN(CElementalACToken);
		DEFINE_TOKEN(CElementalADToken);
		DEFINE_TOKEN(CElementalAEToken);
		DEFINE_TOKEN(CElementalAFToken);
		DEFINE_TOKEN(CElementalAGToken);
		DEFINE_TOKEN(CElementalAHToken);
		DEFINE_TOKEN(CElementalAIToken);
		DEFINE_TOKEN(CElementalAJToken);
		DEFINE_TOKEN(CElementalAKToken);
		DEFINE_TOKEN(CElementalALToken);
		DEFINE_TOKEN(CElementalAMToken);
		DEFINE_TOKEN(CElementalANToken);
		DEFINE_TOKEN(CElementalAOToken);
		DEFINE_TOKEN(CElementalAPToken);
		DEFINE_TOKEN(CElementalAQToken);
		DEFINE_TOKEN(CAnimatedGideonAllyOfZendikarToken);
		DEFINE_TOKEN(CAnimatedGideonOfTheTrialsToken);
		DEFINE_TOKEN(CAnimatedGideonMartialParagonToken);
		DEFINE_TOKEN(CElementalAVToken);
		DEFINE_TOKEN(CSphinxAAToken);
		DEFINE_TOKEN(CDuskLegionDreadnoughtVehicleToken);
		DEFINE_TOKEN(CFellFlagshipVehicleToken);
		DEFINE_TOKEN(CShadowedCaravelVehicleToken);
		DEFINE_TOKEN(CSleekSchoonerVehicleToken);
		DEFINE_TOKEN(CElementalAWToken);
		DEFINE_TOKEN(CWeatherlightVehicleToken);
		DEFINE_TOKEN(CElementalAXToken);
		DEFINE_TOKEN(CElementalARToken);
		DEFINE_TOKEN(CElementalASToken);
		DEFINE_TOKEN(CElementalATToken);
		DEFINE_TOKEN(CElementalAUToken);
		DEFINE_TOKEN(CAradaraExpressVehicleToken);
		DEFINE_TOKEN(CBallistaChargerVehicleToken);
		DEFINE_TOKEN(CBomatBazaarBargeVehicleToken);
		DEFINE_TOKEN(CCultivatorsCaravanVehicleToken);
		DEFINE_TOKEN(CDemolitionStomperVehicleToken);
		DEFINE_TOKEN(CFleetwheelCruiserVehicleToken);
		DEFINE_TOKEN(COvalchaseDragsterVehicleToken);
		DEFINE_TOKEN(CRenegadeFreighterVehicleToken);
		DEFINE_TOKEN(CSkySkiffVehicleToken);
		DEFINE_TOKEN(CSkysovereignConsulFlagshipVehicleToken);
		DEFINE_TOKEN(CSmugglersCopterVehicleToken);
		DEFINE_TOKEN(CAethersphereHarvesterVehicleToken);
		DEFINE_TOKEN(CConsulateDreadnoughtVehicleToken);
		DEFINE_TOKEN(CHeartofKiranVehicleToken);
		DEFINE_TOKEN(CIrontreadCrusherVehicleToken);
		DEFINE_TOKEN(CMobileGarrisonVehicleToken);
		DEFINE_TOKEN(CPeacewalkerColossusVehicleToken);
		DEFINE_TOKEN(CUntetheredExpressVehicleToken);
		DEFINE_TOKEN(CElementalHorrorAAToken);
		DEFINE_TOKEN(CElfAAToken);
		DEFINE_TOKEN(CFaerieAAToken);
		DEFINE_TOKEN(CGiantAAToken);
		DEFINE_TOKEN(CGiantABToken);
		DEFINE_TOKEN(CGolemAAToken);
		DEFINE_TOKEN(CGolemABToken);
		DEFINE_TOKEN(CGolemACToken);
		DEFINE_TOKEN(CGolemADToken);
		DEFINE_TOKEN(CHorrorAAToken);
		DEFINE_TOKEN(CHorrorABToken);
		DEFINE_TOKEN(CInsectAAToken);
		DEFINE_TOKEN(CInsectMonkAAToken);
		DEFINE_TOKEN(CJuggernautAAToken);
		DEFINE_TOKEN(COozeAAToken);
		DEFINE_TOKEN(CPlantZombieAAToken);
		DEFINE_TOKEN(CShapeshifterAAToken);
		DEFINE_TOKEN(CSkeletonAAToken);
		DEFINE_TOKEN(CSoldierAAToken);
		DEFINE_TOKEN(CSoldierABToken);
		DEFINE_TOKEN(CSpiritAAToken);
		DEFINE_TOKEN(CSpiritABToken);
		DEFINE_TOKEN(CSpiritACToken);
		DEFINE_TOKEN(CSpiritADToken);
		DEFINE_TOKEN(CSpiritAEToken);
		DEFINE_TOKEN(CSpiritAFToken);
		DEFINE_TOKEN(CSpiritAGToken);
		DEFINE_TOKEN(CSpiritAHToken);
		DEFINE_TOKEN(CSpiritAIToken);
		DEFINE_TOKEN(CThrullAAToken);
		DEFINE_TOKEN(CTreefolkAAToken);
		DEFINE_TOKEN(CTreefolkABToken);
		DEFINE_TOKEN(CTreefolkACToken);
		DEFINE_TOKEN(CTreefolkWarriorAAToken);
		DEFINE_TOKEN(CTurtleAAToken);
		DEFINE_TOKEN(CWallAAToken);
		DEFINE_TOKEN(CWallABToken);
		DEFINE_TOKEN(CWarriorAAToken);
		DEFINE_TOKEN(CWarriorABToken);
		DEFINE_TOKEN(CWolfAAToken);
		DEFINE_TOKEN(CCitizenAToken);
		DEFINE_TOKEN(CAnimatedGideonBlackbladeToken);
		DEFINE_TOKEN(CAnimatedGideonTheOathswornToken);
		DEFINE_TOKEN(CDragonAFToken);
		DEFINE_TOKEN(CElementalAYToken);
		DEFINE_TOKEN(CMizziumTankVehicleToken);
		DEFINE_TOKEN(CParhelionIIVehicleToken);
		DEFINE_TOKEN(CSilentSubmersibleVehicleToken);
		DEFINE_TOKEN(CVituGhaziAToken);
		DEFINE_TOKEN(CElementalAZToken);
		DEFINE_TOKEN(CElkAToken);
		DEFINE_TOKEN(CEnchantedCarriageVehicleToken);
		DEFINE_TOKEN(CErebosGodToken);
		DEFINE_TOKEN(CHeliodGodToken);
		DEFINE_TOKEN(CNyleaGodToken);
		DEFINE_TOKEN(CPurphorosGodToken);
		DEFINE_TOKEN(CThassaGodToken);
		DEFINE_TOKEN(CEpharaGodToken);
		DEFINE_TOKEN(CKarametraGodToken);
		DEFINE_TOKEN(CMogisGodToken);
		DEFINE_TOKEN(CPhenaxGodToken);
		DEFINE_TOKEN(CXenagosGodToken);
		DEFINE_TOKEN(CAthreosGodToken);
		DEFINE_TOKEN(CIroasGodToken);
		DEFINE_TOKEN(CKeranosGodToken);
		DEFINE_TOKEN(CKruphixGodToken);
		DEFINE_TOKEN(CPharikaGodToken);
		DEFINE_TOKEN(CThunderingChariotVehicleToken);
		DEFINE_TOKEN(CHeliodSCGodToken);
		DEFINE_TOKEN(CNyleaKEGodToken);
		DEFINE_TOKEN(CElementalBAToken);
		DEFINE_TOKEN(CPurphorosBBGodToken);
		DEFINE_TOKEN(CErebosBHGodToken);
		DEFINE_TOKEN(CThassaDDGodToken);
		DEFINE_TOKEN(CAthreosSVGodToken);
		DEFINE_TOKEN(CKlothysGoDGodToken);
		DEFINE_TOKEN(CDinosaurBAToken);
		DEFINE_TOKEN(CElementalBBToken);
		DEFINE_TOKEN(CElementalBCToken);
		DEFINE_TOKEN(CElementalBDToken);
		DEFINE_TOKEN(CShapeshifterABToken);
		DEFINE_TOKEN(CColossalPlowVehicleToken);
		DEFINE_TOKEN(CEsikasChariotVehicleToken);
		DEFINE_TOKEN(CFuneralLongboatVehicleToken);
		DEFINE_TOKEN(CGildedAssaultCartVehicleToken);
		DEFINE_TOKEN(CRaidersKarveVehicleToken);
		DEFINE_TOKEN(CTheOmenkeelVehicleToken);
		DEFINE_TOKEN(CFractalBToken);
		DEFINE_TOKEN(CDragonAFRToken);
		DEFINE_TOKEN(CGoblinAFRToken);
		DEFINE_TOKEN(CGiantAFRToken);
		DEFINE_TOKEN(CBeholderAFRToken);
		DEFINE_TOKEN(CHydraAFRToken);
		DEFINE_TOKEN(CBahamutAFRToken);
		DEFINE_TOKEN(CAnimatedLandAFRToken);
		DEFINE_TOKEN(CConstructAFRToken);
		DEFINE_TOKEN(CShapeshifterAFRToken);
		DEFINE_TOKEN(CAnimatedArtifactAFRToken);
		DEFINE_TOKEN(CArlinntheMoonsFuryWerewolfToken);
		DEFINE_TOKEN(CStuffedBearBearToken);
		DEFINE_TOKEN(CWolfMIDToken);
		DEFINE_TOKEN(CHoneymoonHearseVehicleToken);
		DEFINE_TOKEN(CSanguineStatuetteVampireToken);
		DEFINE_TOKEN(CBloodBatToken);
		DEFINE_TOKEN(CAnimatedSarkhantheDragonspeakerToken);
		DEFINE_TOKEN(CSpiritAJToken);
		DEFINE_TOKEN(CSpiritAKToken);
		DEFINE_TOKEN(CSpiritALToken);
		DEFINE_TOKEN(CCapennaExpressVehicleToken);
		DEFINE_TOKEN(CGetawayCarVehicleToken);
		DEFINE_TOKEN(CHoardHaulerVehicleToken);
		DEFINE_TOKEN(CMysteriousLimousineVehicleToken);
		DEFINE_TOKEN(CGoldenArgosyVehicleToken);
		DEFINE_TOKEN(CWeatherlightCompleatedVehicleToken);
		DEFINE_TOKEN(CConstructAGToken);
		DEFINE_TOKEN(CMeldwebStriderVehicleToken);
		DEFINE_TOKEN(CRibskiffVehicleToken);
		DEFINE_TOKEN(CPhyrexianEyeAToken);
		DEFINE_TOKEN(CElementalBGToken);
		DEFINE_TOKEN(CFlywheelRacerVehicleToken);
		DEFINE_TOKEN(CMaraudingDreadshipVehicleToken);
		DEFINE_TOKEN(CElementalBIToken);
		DEFINE_TOKEN(CAetherwingGoldenScaleFlagshipVehicleToken);
		DEFINE_TOKEN(CCityLandAToken);
		DEFINE_TOKEN(CBirdACToken);
		DEFINE_TOKEN(COxLandToken);
		DEFINE_TOKEN(CHorrorLandToken);
		DEFINE_TOKEN(CNightmareLandToken);
		DEFINE_TOKEN(CElementalLandToken);
		DEFINE_TOKEN(CPlantLandToken);
		DEFINE_TOKEN(CBirdLandToken);
		DEFINE_TOKEN(CLlamaLandToken);
		DEFINE_TOKEN(CSharkLandToken);
		DEFINE_TOKEN(CDinosaurLandToken);
		DEFINE_TOKEN(CInsectLandToken);
		DEFINE_TOKEN(CElementalCaveToken);
		DEFINE_TOKEN(CGolemGlyphToken);
		DEFINE_TOKEN(CBladewheelChariotVehicleToken);
		DEFINE_TOKEN(CWatertightGondolaVehicleToken);
		DEFINE_TOKEN(CDinosaurSlumberToken);
		DEFINE_TOKEN(CDinosaurRoarToken);
		DEFINE_TOKEN(CCareeningMineCartVehicleToken);
		DEFINE_TOKEN(CMagmaticGalleonVehicleToken);
		DEFINE_TOKEN(CSubterraneanSchoonerVehicleToken);
		DEFINE_TOKEN(CTheBelligerentVehicleToken);
		DEFINE_TOKEN(CFungusMycotyrantToken);
		DEFINE_TOKEN(CGorgonCaseToken);
		DEFINE_TOKEN(CKyloxsVoltstriderVehicleToken);
		DEFINE_TOKEN(CLuxuriousLocomotiveVehicleToken);
		DEFINE_TOKEN(CMobileHomesteadVehicleToken);
		DEFINE_TOKEN(CSpiritHauntingToken);
		DEFINE_TOKEN(CTangleTumblerVehicleToken);
		DEFINE_TOKEN(CAnimatedKaitoBaneofNightmaresToken);
		DEFINE_TOKEN(CHauntedScreenSpiritToken);
		DEFINE_TOKEN(CHedgeShredderVehicleToken);
		DEFINE_TOKEN(CUnidentifiedHovershipVehicleToken);
		DEFINE_TOKEN(COverlordoftheMistmoorsOverlordToken);
		DEFINE_TOKEN(CEnduringInnocenceEnduringToken);
		DEFINE_TOKEN(COverlordoftheHauntwoodsOverlordToken);
		DEFINE_TOKEN(CEnduringVitalityEnduringToken);
		DEFINE_TOKEN(COverlordoftheBoilerbilgesOverlordToken);
		DEFINE_TOKEN(CEnduringCourageEnduringToken);
		DEFINE_TOKEN(COverlordoftheBalemurkOverlordToken);
		DEFINE_TOKEN(CEnduringTenacityEnduringToken);
		DEFINE_TOKEN(COverlordoftheFloodpitsOverlordToken);
		DEFINE_TOKEN(CEnduringCuriosityEnduringToken);
		DEFINE_TOKEN(CVehicleAVehicleToken);
		DEFINE_TOKEN(CAirResponseUnitVehicleToken);
		DEFINE_TOKEN(CApocalypseRunnerVehicleToken);
		DEFINE_TOKEN(CBoommobileVehicleToken);
		DEFINE_TOKEN(CBoostedSloopVehicleToken);
		DEFINE_TOKEN(CBroadcastRamblerVehicleToken);
		DEFINE_TOKEN(CBurnerRocketVehicleToken);
		DEFINE_TOKEN(CCarrionCruiserVehicleToken);
		DEFINE_TOKEN(CClamorousIroncladVehicleToken);
		DEFINE_TOKEN(CCloudspireSkycycleVehicleToken);
		DEFINE_TOKEN(CCryptcallerChariotVehicleToken);
		DEFINE_TOKEN(CDebrisBeetleVehicleToken);
		DEFINE_TOKEN(CDemonicJunkerVehicleToken);
		DEFINE_TOKEN(CDetentionChariotVehicleToken);
		DEFINE_TOKEN(CEarthrumblerVehicleToken);
		DEFINE_TOKEN(CGastalThrillrollerVehicleToken);
		DEFINE_TOKEN(CGuidelightPathmakerVehicleToken);
		DEFINE_TOKEN(CHauntedHellrideVehicleToken);
		DEFINE_TOKEN(CHulldrifterVehicleToken);
		DEFINE_TOKEN(CMarshalsPathcruiserVehicleToken);
		DEFINE_TOKEN(CMidnightManglerVehicleToken);
		DEFINE_TOKEN(CRangersAetherhiveVehicleToken);
		DEFINE_TOKEN(CRangersRefuelerVehicleToken);
		DEFINE_TOKEN(CRipclawWranglerVehicleToken);
		DEFINE_TOKEN(CRocketeerBoostbuggyVehicleToken);
		DEFINE_TOKEN(CSalvationEngineVehicleToken);
		DEFINE_TOKEN(CSkyboxFerryVehicleToken);
		DEFINE_TOKEN(CSpireMechcycleVehicleToken);
		DEFINE_TOKEN(CSpotcycleScouterVehicleToken);
		DEFINE_TOKEN(CThopterFabricatorVehicleToken);
		DEFINE_TOKEN(CThunderingBroodwagonVehicleToken);
		DEFINE_TOKEN(CThunderousVelocipedeVehicleToken);
		DEFINE_TOKEN(CValorsFlagshipVehicleToken);
		DEFINE_TOKEN(CVeloheartBikeVehicleToken);
		DEFINE_TOKEN(CVoyagerGlidecarVehicleToken);
		DEFINE_TOKEN(CReverberatingSummonsMonkToken);
		DEFINE_TOKEN(CRobotTezzeretToken);
		DEFINE_TOKEN(CAtmosphericGreenhouseSpacecraftToken);
		DEFINE_TOKEN(CDawnsireSunstarDreadnoughtSpacecraftToken);
		DEFINE_TOKEN(CDebrisFieldCrusherSpacecraftToken);
		DEFINE_TOKEN(CEntropicBattlecruiserSpacecraftToken);
		DEFINE_TOKEN(CExtinguisherBattleshipSpacecraftToken);
		DEFINE_TOKEN(CFellGravshipSpacecraftToken);
		DEFINE_TOKEN(CGalvanizingSawshipSpacecraftToken);
		DEFINE_TOKEN(CInfiniteGuidelineStationSpacecraftToken);
		DEFINE_TOKEN(CLarvalScoutlanderSpacecraftToken);
		DEFINE_TOKEN(CLumenClassFrigateSpacecraftToken);
		DEFINE_TOKEN(CPinnacleKillShipSpacecraftToken);
		DEFINE_TOKEN(CRescueSkiffSpacecraftToken);
		DEFINE_TOKEN(CSledgeClassSeedshipSpacecraftToken);
		DEFINE_TOKEN(CSpecimenFreighterSpacecraftToken);
		DEFINE_TOKEN(CSusurianDirgecraftSpacecraftToken);
		DEFINE_TOKEN(CSynthesizerLabshipSpacecraftToken);
		DEFINE_TOKEN(CTheSeriemaSpacecraftToken);
		DEFINE_TOKEN(CUthrosScanshipSpacecraftToken);
		DEFINE_TOKEN(CWarmakerGunshipSpacecraftToken);
		DEFINE_TOKEN(CWedgelightRammerSpacecraftToken);
		DEFINE_TOKEN(CWurmwallSweeperSpacecraftToken);
		DEFINE_TOKEN(CAnimatedArtifactLabshipToken);
		DEFINE_TOKEN(CConstructPuppetToken);
						
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
// Add new card class definitions here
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
CAnimatedArtifactAToken::CAnimatedArtifactAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Artifact"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
// Used by Tezzeret the Seeker, Tezzeret, Agent of Bolas
}

//____________________________________________________________________________
//
CAnimatedForestAToken::CAnimatedForestAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Forest"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(2), Life(3))
{
// Used by Thelonite Druid
}

//____________________________________________________________________________
//
CAnimatedForestBToken::CAnimatedForestBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Forest"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(1), Life(1))
{
// Used by Living Lands
}

//____________________________________________________________________________
//
CBirdAAToken::CBirdAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bird"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Bird), nID,
		_T("2"),
		Power(2), Life(2))
{
	GetCreatureKeyword()->AddFlying(FALSE);

// Animation of Glint Hawk Idol
}

//____________________________________________________________________________
//
CBirdABToken::CBirdABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bird"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Bird), nID,
		_T("3"),
		Power(2), Life(2))
{
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);

// Animation of Azorius Keyrune
}

//____________________________________________________________________________
//
CAnimatedGideonJuraToken::CAnimatedGideonJuraToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Gideon Jura"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		Power(6), Life(6))
{
	Life prevent(PreventionType::PreventAllDamage);
	CDamagePreventionEntry entry(prevent);
	entry.SetOneTurnOnly(FALSE);

	GetDamagePrevention().AddDamagePreventionEntry(entry);

// Animation of Gideon Jura
}

//____________________________________________________________________________
//
CAnimatedGideonChampionOfJusticeToken::CAnimatedGideonChampionOfJusticeToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Gideon, Champion of Justice"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		Power(0), Life(0))
{
	Life prevent(PreventionType::PreventAllDamage);
	CDamagePreventionEntry entry(prevent);
	entry.SetOneTurnOnly(FALSE);

	GetDamagePrevention().AddDamagePreventionEntry(entry);
	GetCardKeyword()->AddIndestructible(FALSE);

	{
		counted_ptr<CCounterPwrTghAbility> cpAbility(
			::CreateObject<CCounterPwrTghAbility>(this, LOYALTY_COUNTER));

		AddAbility(cpAbility.GetPointer());
	}

// Animation of Gideon, Champion of Justice
}

//____________________________________________________________________________
//
CAnimatedLandAToken::CAnimatedLandAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Land"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(2), Life(2))
{
	GetCreatureKeyword()->AddFirstStrike(FALSE);

// Used by Natural Emergence
}

//____________________________________________________________________________
//
CAnimatedLandBToken::CAnimatedLandBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Land"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(2), Life(2))
{
// Used by Balduvian Conjurer, Natural Affinity, Nature's Revolt, Spike Tiller, Verdant Touch
}

//____________________________________________________________________________
//
CAnimatedLandCToken::CAnimatedLandCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Land"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(1), Life(1))
{
// Used by Kamahl, Fist of Krosa; Life//Death, Living Plane
}

//____________________________________________________________________________
//
CAnimatedSwampToken::CAnimatedSwampToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Swamp"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);

// Used by Kormus Bell
}

//____________________________________________________________________________
//
CApeAAToken::CApeAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ape"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Ape), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

	GetCreatureKeyword()->AddTrample(FALSE);

// Animation of Treetop Village
}

//____________________________________________________________________________
//
CAngelAAToken::CAngelAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Angel"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Angel), nID,
		_T("3"),
		Power(3), Life(3))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);

// Used by Angel's Tomb
}

//____________________________________________________________________________
//
CAssemblyWorkerAAToken::CAssemblyWorkerAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Assembly-Worker"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(AssemblyWorker), nID,
		_T(""),
		Power(2), Life(2))
{
// Animation of Mishra's Factory
}

//____________________________________________________________________________
//
CAtogAAToken::CAtogAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Atog"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Atog), nID,
		_T("3"),
		Power(1), Life(2))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);

// Animation of Chronatog Totem
}

//____________________________________________________________________________
//
CBeastAAToken::CBeastAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Beast"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Beast), nID,
		_T("2"),
		Power(2), Life(2))
{
	GetCardKeyword()->AddIndestructible(FALSE);

// Animation of Darksteel Brute
}

//____________________________________________________________________________
//
CBeastABToken::CBeastABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Beast"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Beast), nID,
		_T(""),
		Power(4), Life(2))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

	GetCreatureKeyword()->AddTrample(FALSE);

// Used by Crushing Zendikon
}

//____________________________________________________________________________
//
CBeastACToken::CBeastACToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Beast"), CardType::_ArtifactCreature/* | CardType::Token*/,
	CREATURE_TYPE(Beast), nID,
		_T("3"),
		Power(3), Life(2))
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);

	GetCreatureKeyword()->AddTrample(FALSE);

// Animation of Gruul Keyrune
}

//____________________________________________________________________________
//
CBlinkmothAAToken::CBlinkmothAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Blinkmoth"), CardType::_ArtifactCreature/* | CardType::Token*/, 
		CREATURE_TYPE(Blinkmoth), nID,
		_T(""),
		Power(1), Life(1))
{
	GetCreatureKeyword()->AddFlying(FALSE);

// Animation of Blinkmoth Nexus
}

//____________________________________________________________________________
//
CBlinkmothABToken::CBlinkmothABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Blinkmoth"), CardType::_ArtifactCreature/* | CardType::Token*/, 
		CREATURE_TYPE(Blinkmoth), nID,
		_T(""),
		Power(1), Life(1))
{
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddInfect(FALSE);

// Animation of Inkmoth Nexus
}

//____________________________________________________________________________
//
CCentaurAAToken::CCentaurAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Centaur"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Centaur), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT,
		Power(4), Life(3))
{
// Animation of Still Life
}

//____________________________________________________________________________
//
CConstructAAToken::CConstructAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature/* | CardType::Token*/, 
		CREATURE_TYPE(Construct), nID,
		_T("3"),
		Power(2), Life(1))
{
	GetCreatureKeyword()->AddFlying(FALSE);

// Animation of Chimeric Sphere
}

//____________________________________________________________________________
//
CConstructABToken::CConstructABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature/* | CardType::Token*/, 
		CREATURE_TYPE(Construct), nID,
		_T("3"),
		Power(3), Life(2))
{
	GetCreatureKeyword()->RemoveFlying(FALSE);

// Animation of Chimeric Sphere
}

//____________________________________________________________________________
//
CConstructACToken::CConstructACToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature/* | CardType::Token*/, 
		CREATURE_TYPE(Construct), nID,
		_T("3"),
		Power(6), Life(6))
{
	GetCreatureKeyword()->AddTrample(FALSE);

// Animation of Chimeric Egg
}

//____________________________________________________________________________
//
CConstructADToken::CConstructADToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Construct), nID,
		_T(""),
		Power(0), Life(0))
{	
	counted_ptr<CCounterPwrTghAbility> cpAbility(
		::CreateObject<CCounterPwrTghAbility>(this, CHARGE_COUNTER));

	AddAbility(cpAbility.GetPointer());

// Animation of Chimeric Mass
}

//____________________________________________________________________________
//
CThrullAAToken::CThrullAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Thrull"), CardType::_ArtifactCreature/* | CardType::Token*/,
	CREATURE_TYPE(Thrull), nID,
		_T("3"),
		Power(1), Life(4))
{
	AddCardType(CardType::White | CardType::Black, CardType::_ColorMask);

	GetCardKeyword()->AddLifelink(FALSE);

// Animation of Orzhov Keyrune
}

//____________________________________________________________________________
//
CCrabAAToken::CCrabAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Crab"), CardType::_ArtifactCreature/* | CardType::Token*/,
	CREATURE_TYPE(Crab), nID,
		_T("3"),
		Power(2), Life(3))
{
	AddCardType(CardType::Green | CardType::Blue, CardType::_ColorMask);

	GetCardKeyword()->AddHexproof(FALSE);

// Animation of Simic Keyrune
}

//____________________________________________________________________________
//
CHorrorAAToken::CHorrorAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Horror"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Horror), nID,
		_T("3"),
		Power(5), Life(5))
{
	AddCardType(CardType::Black, CardType::_ColorMask);

	GetCreatureKeyword()->AddTrample(FALSE);

// Animation of Phyrexian Totem
}

//____________________________________________________________________________
//
CHorrorABToken::CHorrorABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Horror"), CardType::_ArtifactCreature/* | CardType::Token*/,
	CREATURE_TYPE(Horror), nID,
		_T("3"),
		Power(2), Life(2))
{
	AddCardType(CardType::Blue | CardType::Black, CardType::_ColorMask);

	GetCardKeyword()->AddHexproof(FALSE);

// Animation of Dimir Keyrune
}

//____________________________________________________________________________
//
CDevilAAToken::CDevilAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Devil"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Devil), nID,
		_T("3"),
		Power(3), Life(1))
{
	AddCardType(CardType::Black | CardType::Red, CardType::_ColorMask);

	GetCreatureKeyword()->AddFirstStrike(FALSE);

// Animation of Rakdos Keyrune
}

//____________________________________________________________________________
//
COozeAAToken::COozeAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ooze"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Ooze), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Black, CardType::_ColorMask);

// Used by Corrupted Zendikon
}

//____________________________________________________________________________
//
CElementalAAToken::CElementalAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

// Used by Koth of the Hammer
}
//____________________________________________________________________________
//
CElementalABToken::CElementalABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

// Animation of Celestial Colonnade
}

//____________________________________________________________________________
//
CElementalACToken::CElementalACToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(2))
{
	AddCardType(CardType::Black | CardType::Blue, CardType::_ColorMask);

// Animation of Creeping Tar Pit
}

//____________________________________________________________________________
//
CElementalADToken::CElementalADToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(4))
{
	AddCardType(CardType::Green | CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddReach(FALSE);

// Animation of Stirring Wildwood
}

//____________________________________________________________________________
//
CElementalAEToken::CElementalAEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(6), Life(4))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

// Used by Vastwood Zendikon
}

//____________________________________________________________________________
//
CElementalAFToken::CElementalAFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);

// Used by Balduvian Frostwaker, Wind Zendikon
}

//____________________________________________________________________________
//
CElementalAGToken::CElementalAGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(3))
{
// Animation of Stalking Stones
}

//____________________________________________________________________________
//
CElementalAHToken::CElementalAHToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black | CardType::Red, CardType::_ColorMask);

	{
		counted_ptr<CExtraPumpAbility> cpAbility(
			::CreateObject<CExtraPumpAbility>(this, _T(""), Power(+1), Life(+0)));
		ATLASSERT(cpAbility);

		cpAbility->GetCost().SetExtraManaCost();
		cpAbility->SetExtraActionValueVector();

		AddAbility(cpAbility.GetPointer());
	}

// Animation of Lavaclaw Reaches
}

//____________________________________________________________________________
//
CElementalAIToken::CElementalAIToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green | CardType::Red, CardType::_ColorMask);

	{
	typedef 
		TTriggeredAbility< CTriggeredModifyCardAbility, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);

		cpAbility->GetCardModifiers().Add(new CCardCounterModifier(_T("+1/+1"), +1));

		AddAbility(cpAbility.GetPointer());
	}

// Animation of Raging Ravine
}

//____________________________________________________________________________
//
CElementalAJToken::CElementalAJToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T("3"),
		Power(2), Life(1))
{
	AddCardType(CardType::Blue | CardType::Red, CardType::_ColorMask);

// Animation of Izzet Keyrune
}

//____________________________________________________________________________
//
CElementalAKToken::CElementalAKToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(4), Life(4))
{
// Used by Skarrg Guildmage
}

//____________________________________________________________________________
//
CElfAAToken::CElfAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elf"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elf), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

//Used by Ambush Commander
}

//____________________________________________________________________________
//
CFaerieAAToken::CFaerieAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Faerie"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Faerie), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);

// Animation of Faerie Conclave
}

//____________________________________________________________________________
//
CGiantAAToken::CGiantAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Giant"), CardType::_ArtifactCreature/* | CardType::Token*/, 
		CREATURE_TYPE(Giant), nID,
		_T("3"),
		Power(4), Life(4))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

	GetCreatureKeyword()->AddTrample(FALSE);
	SetMaxBlockingCount(2);

// Animation of Foriysian Totem
}

//____________________________________________________________________________
//
CGolemAAToken::CGolemAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Golem"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Golem), nID,
		_T("2"),
		Power(2), Life(2))
{
// Animation of Guardian Idol
}

//____________________________________________________________________________
//
CGolemABToken::CGolemABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Golem"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Golem), nID,
		_T("8"),
		Power(8), Life(8))
{
	GetCreatureKeyword()->AddTrample(FALSE);

// Animation of Xanthic Statue
}

//____________________________________________________________________________
//
CGolemACToken::CGolemACToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Golem"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Golem), nID,
		_T(""),
		Power(4), Life(2))
{
// Animation of Dread Statuary
}

//____________________________________________________________________________
//
CGolemADToken::CGolemADToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Golem"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Golem), nID,
		_T("4"),
		Power(3), Life(6))
{
// Animation of Jade Statue
}

//____________________________________________________________________________
//
CAnimatedLandDToken::CAnimatedLandDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Land"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
// Used by Animate Land, Jolrael, Empress of Beasts; Lifespark Spellbomb, Soilshaper, Vivify
}

//____________________________________________________________________________
//
CAnimatedLandEToken::CAnimatedLandEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Land"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
// Used by Mishra's Groundbreaker
}

//____________________________________________________________________________
//
CAnimatedLandFToken::CAnimatedLandFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Land"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
// Used by Murasa
}

//____________________________________________________________________________
//
CAnimatedLandGToken::CAnimatedLandGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Land"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

// Used by Quirion Druid
}

//____________________________________________________________________________
//
CTreefolkAAToken::CTreefolkAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Treefolk"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Treefolk), nID,
		_T(""),
		Power(0), Life(0))
{
// Used by Elvish Branchbender
}

//____________________________________________________________________________
//
CElementalHorrorAAToken::CElementalHorrorAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental Horror"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE2(Elemental, Horror), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);

// Used by Woodwraith Corrupter
}

//____________________________________________________________________________
//
CElementalALToken::CElementalALToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(0), Life(0))
{
// Used by Vastwood Animist
}

//____________________________________________________________________________
//
CTreefolkWarriorAAToken::CTreefolkWarriorAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Treefolk Warrior"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE2(Treefolk, Warrior), nID,
		_T(""),
		Power(3), Life(5))
{
// Used by Fendeep Summoner
}

//____________________________________________________________________________
//
CAnimatedLandHToken::CAnimatedLandHToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Land"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

	GetCreatureKeyword()->AddHaste(FALSE);

// Used by Hunting Wilds
}

//____________________________________________________________________________
//
CAnimatedArtifactBToken::CAnimatedArtifactBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Artifact"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(0), Life(0))
{
// Used by Karn's Touch, Karn, Silver Golem; Toymaker, Xenic Poltergeist
}

//____________________________________________________________________________
//
CElementalAMToken::CElementalAMToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(3))
{
	GetCreatureKeyword()->AddFlying(FALSE);

// Used by Hydroform
}

//____________________________________________________________________________
//
CInsectAAToken::CInsectAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Insect"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Insect), nID,
		_T("3"),
		Power(2), Life(2))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);

	GetCardKeyword()->AddDeathtouch(FALSE);

// Animation of Golgari Keyrune
}

//____________________________________________________________________________
//
CInsectMonkAAToken::CInsectMonkAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Insect Monk"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE2(Insect, Monk), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	AddCardType(CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddFirstStrike(FALSE);

// Animation of Nantuko Monastery
}

//____________________________________________________________________________
//
CJuggernautAAToken::CJuggernautAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Juggernaut"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Juggernaut), nID,
		_T("4"),
		Power(4), Life(4))
{
// Animation of Gruul War Plow
}

//____________________________________________________________________________
//
CPlantZombieAAToken::CPlantZombieAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Plant Zombie"), CardType::Creature,
	CREATURE_TYPE2(Plant, Zombie), nID,
	_T(""),
	Power(0), Life(0))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);

	{
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
			ZoneId::Graveyard,
			new AnyCreatureComparer));

		//cpAbility->StartListening(GetController()); //causes a crash

		AddAbility(cpAbility.GetPointer());
	}

// Animation of Svogthos, the Restless Tomb
}

void CPlantZombieAAToken::Move(CZone* pToZone,
					  const CPlayer* pByPlayer,
					  MoveType moveType,
					  CardPlacement cardPlacement, BOOL can_dredge)
{
	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);

	if (pToZone->GetZoneId() != ZoneId::Battlefield) return;

	for (int i = 0; i < GetAbilityCount(); ++i)
	{
		CTriggeredChgPwrTghWhenCardPlayedAbility* pCTriggeredChgPwrTghWhenCardPlayedAbility = dynamic_cast<CTriggeredChgPwrTghWhenCardPlayedAbility*>(GetAbility(i));
		if (!pCTriggeredChgPwrTghWhenCardPlayedAbility) //|| !pSpecialProtectionAbility->GetEnabled())
			continue;

		pCTriggeredChgPwrTghWhenCardPlayedAbility->ForceStart(TRUE);
		
	}
}

//____________________________________________________________________________
//
CShapeshifterAAToken::CShapeshifterAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Shapeshifter"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Shapeshifter), nID,
		_T(""),
		Power(2), Life(2))
{
	GetCardKeyword()->AddChangeling(FALSE);

// Animation of Mutavault
}

//____________________________________________________________________________
//
CSkeletonAAToken::CSkeletonAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Skeleton"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Skeleton), nID,
		_T(""),
		Power(1), Life(1))
{
	AddCardType(CardType::Black, CardType::_ColorMask);

	{
		counted_ptr<CRegenerationAbility> cpAbility(
			::CreateObject<CRegenerationAbility>(this,
				BLACK_MANA_TEXT));

		AddAbility(cpAbility.GetPointer());
	}

// Animation of Spawning Pool
}

//____________________________________________________________________________
//
CSoldierAAToken::CSoldierAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Soldier"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Soldier), nID,
		_T(""),
		Power(1), Life(5))
{
	AddCardType(CardType::White, CardType::_ColorMask);

// Animation of Forbidding Watchtower
}

//____________________________________________________________________________
//
CSoldierABToken::CSoldierABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Soldier"), CardType::_ArtifactCreature/* | CardType::Token*/,
	CREATURE_TYPE(Soldier), nID,
		_T("3"),
		Power(1), Life(1))
{
	AddCardType(CardType::Red | CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddDoubleStrike(FALSE);

// Animation of Boros Keyrune
}

//____________________________________________________________________________
//
CSpiritAAToken::CSpiritAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Spirit), nID,
		_T("3"),
		Power(2), Life(2))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddFirstStrike(FALSE);

// Animation of Thunder Totem
}

//____________________________________________________________________________
//
CSpiritABToken::CSpiritABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T("3"),
		Power(1), Life(5))
{
	GetCreatureKeyword()->AddFlying(FALSE);

// Animation of Ensouled Scimitar
}

//____________________________________________________________________________
//
CSpiritACToken::CSpiritACToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

// Used by Genju of the Cedars
}

//____________________________________________________________________________
//
CSpiritADToken::CSpiritADToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(3), Life(2))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);

// Used by Genju of the Falls
}

//____________________________________________________________________________
//
CSpiritAEToken::CSpiritAEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);

	counted_ptr<CPumpAbility> cpAbility(
		::CreateObject<CPumpAbility>(this,
			BLACK_MANA_TEXT,
			Power(+1), Life(+1)));

	AddAbility(cpAbility.GetPointer());

// Used by Genju of the Fens
}

//____________________________________________________________________________
//
CSpiritAFToken::CSpiritAFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(2), Life(5))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	typedef
		TTriggeredAbility< CTriggeredModifyLifeAbility, CWhenSelfDamageDealt, 
							CWhenSelfDamageDealt::DamageEventCallback, &CWhenSelfDamageDealt::SetDamageEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSpiritAFToken::SetTriggerContext));

	cpAbility->AddAbilityTag(AbilityTag::LifeGain);

	AddAbility(cpAbility.GetPointer());

// Used by Genju of the Fields
}

bool CSpiritAFToken::SetTriggerContext(CTriggeredModifyLifeAbility::TriggerContextType& triggerContext, Damage damage) const
{
	triggerContext.m_LifeModifier.SetLifeDelta(Life(-damage.m_nLifeDelta));
	return true;
}

//____________________________________________________________________________
//
CSpiritAGToken::CSpiritAGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(6), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

// Used by Genju of the Spires
}

//____________________________________________________________________________
//
CSpiritAHToken::CSpiritAHToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Legendary | CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(8), Life(12))
{
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CTreefolkABToken::CTreefolkABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Treefolk"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Treefolk), nID,
		_T(""),
		Power(5), Life(6))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

// Used by Living Terrain
}

//____________________________________________________________________________
//
CTreefolkACToken::CTreefolkACToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Treefolk"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Treefolk), nID,
		_T("3"),
		Power(5), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);

	GetCreatureKeyword()->AddTrample(FALSE);

// Animation of Weatherseed Totem
}

//____________________________________________________________________________
//
CTurtleAAToken::CTurtleAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Turtle"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Turtle), nID,
		_T("3"),
		Power(3), Life(3))
{
// Animation of Chimeric Idol
}

//____________________________________________________________________________
//
CWallAAToken::CWallAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wall"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Wall), nID,
		_T(""),
		Power(2), Life(6))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddDefender(FALSE);

// Used by Guardian Zendikon
}

//____________________________________________________________________________
//
CWarriorAAToken::CWarriorAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Warrior"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Warrior), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

	GetCreatureKeyword()->AddFirstStrike(FALSE);

// Animation of Ghitu Encampment
}

//____________________________________________________________________________
//
CWolfAAToken::CWolfAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wolf"), CardType::_ArtifactCreature/* | CardType::Token*/,
		CREATURE_TYPE(Wolf), nID,
		_T("3"),
		Power(3), Life(3))
{
	AddCardType(CardType::Green | CardType::White, CardType::_ColorMask);

// Animation of Selesnya Keyrune
}

//____________________________________________________________________________
//
CConstructAEToken::CConstructAEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature/* | CardType::Token*/, 
		CREATURE_TYPE(Construct), nID,
		_T("4"),
		Power(0), Life(0))
{
// Animation of Chimeric Staff
}

//____________________________________________________________________________
//
CWallABToken::CWallABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wall"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Wall), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddDefender(FALSE);

// Animation of Testament of Faith
}

//____________________________________________________________________________
//
CConstructAFToken::CConstructAFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature/* | CardType::Token*/, 
		CREATURE_TYPE(Construct), nID,
		_T("1"),
		Power(0), Life(0))
{
// Animation of Chimeric Coils
}

//____________________________________________________________________________
//
CGiantABToken::CGiantABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Giant"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Giant), nID,
		_T(""),
		Power(7), Life(7))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

	GetCreatureKeyword()->AddHaste(FALSE);

// Used by Awaken the Ancient
}

//____________________________________________________________________________
//
CWarriorABToken::CWarriorABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Warrior"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Warrior), nID,
		_T(""),
		Power(2), Life(2))
{
// Used by Anthousa, Setessan Hero
}

//____________________________________________________________________________
//
CSpiritAIToken::CSpiritAIToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature | CardType::Token,
		CREATURE_TYPE(Spirit), nID,
		_T("4"),
		Power(4), Life(4))
{
// Animation of Haunted Plate Mail
}

//____________________________________________________________________________
//
CDragonAAToken::CDragonAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dragon"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Dragon), nID,
		_T(""),							// not used
		Power(4), Life(4))
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);

// Animation of DTK Atarka Monument
}

//____________________________________________________________________________
//
CDragonABToken::CDragonABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dragon"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Dragon), nID,
		_T(""),							// not used
		Power(4), Life(4))
{
	AddCardType(CardType::Green | CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);

// Animation of DTK Dromoka Monument
}

//____________________________________________________________________________
//
CDragonACToken::CDragonACToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dragon"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Dragon), nID,
		_T(""),							// not used
		Power(4), Life(4))
{
	AddCardType(CardType::Black | CardType::Red, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);

// Animation of DTK Kolaghan Monument
}

//____________________________________________________________________________
//
CDragonADToken::CDragonADToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dragon"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Dragon), nID,
		_T(""),							// not used
		Power(4), Life(4))
{
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);

// Animation of DTK Ojutai Monument
}

//____________________________________________________________________________
//
CDragonAEToken::CDragonAEToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dragon"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Dragon), nID,
		_T(""),							// not used
		Power(4), Life(4))
{
	AddCardType(CardType::Blue | CardType::Black, CardType::_ColorMask);

	GetCreatureKeyword()->AddFlying(FALSE);

// Animation of DTK Silumgar Monument
}

//____________________________________________________________________________
//
CElementalANToken::CElementalANToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(4), Life(4))
{
	GetCreatureKeyword()->AddTrample(FALSE);

// Used by M15 Nissa, Worldwaker
}

//____________________________________________________________________________
//
CElementalAOToken::CElementalAOToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(3))
{
	GetCreatureKeyword()->AddHaste(FALSE);

// Used by OGW Embodiment of Insight
}

//____________________________________________________________________________
//
CElementalAPToken::CElementalAPToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green | CardType::Blue, CardType::_ColorMask);

	GetCardKeyword()->AddHexproof(FALSE);

// Animation of BFZ Lumbering Falls
}

//____________________________________________________________________________
//
CElementalAQToken::CElementalAQToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(2), Life(3))
{
	AddCardType(CardType::White | CardType::Black, CardType::_ColorMask);

	GetCardKeyword()->AddLifelink(FALSE);

// Animation of BFZ Shambling Vent
}

//____________________________________________________________________________
//
CAnimatedGideonAllyOfZendikarToken::CAnimatedGideonAllyOfZendikarToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Gideon, Ally of Zendikar"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE3(Human, Soldier, Ally), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		Power(5), Life(5))
{
	Life prevent(PreventionType::PreventAllDamage);
	CDamagePreventionEntry entry(prevent);
	entry.SetOneTurnOnly(FALSE);

	GetDamagePrevention().AddDamagePreventionEntry(entry);
	GetCardKeyword()->AddIndestructible(FALSE);

// Animation of BFZ Gideon, Ally of Zendikar
}

//____________________________________________________________________________
//
CElementalARToken::CElementalARToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);

	GetCardKeyword()->AddDeathtouch(FALSE);

// Animation of OGW Hissing Quagmire
}

//____________________________________________________________________________
//
CElementalASToken::CElementalASToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Red | CardType::White, CardType::_ColorMask);

	GetCreatureKeyword()->AddDoubleStrike(FALSE);

// Animation of OGW Needle Spires
}

//____________________________________________________________________________
//
CElementalATToken::CElementalATToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature/* | CardType::Token*/,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(1), Life(4))
{
	AddCardType(CardType::Blue | CardType::Red, CardType::_ColorMask);

	// {0}: Switch this creature's power and toughness until end of turn. (as Windreaver)
	counted_ptr<CPumpAbility> cpAbility(
		::CreateObject<CPumpAbility>(this,
			_T("0"),
			Power(+0), Life(+0), CreatureKeyword::SwitchedPT));

	AddAbility(cpAbility.GetPointer());

// Animation of OGW Wandering Fumarole
}

//____________________________________________________________________________
//

//____________________________________________________________________________
//
CElementalAUToken::CElementalAUToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(5), Life(5))
{
	GetCreatureKeyword()->AddHaste(FALSE);

// Used by KLD Nissa, Vital Force (a land that becomes a 5/5 Elemental creature with haste)
}

//____________________________________________________________________________
//
CAradaraExpressVehicleToken::CAradaraExpressVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Aradara Express"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(8), Life(6))
{
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);	// Menace

// Used by KLD Aradara Express (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CBallistaChargerVehicleToken::CBallistaChargerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ballista Charger"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(6))
{
	// Whenever this Vehicle attacks, it deals 1 damage to any target.
	typedef
		TTriggeredTargetAbility< CTriggeredModifyLifeAbility, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetLifeModifier().SetLifeDelta(Life(-1));
	cpAbility->GetLifeModifier().SetDamageType(DamageType::AbilityDamage | DamageType::NonCombatDamage);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->AddAbilityTag(AbilityTag::DamageSource);
	AddAbility(cpAbility.GetPointer());

// Used by KLD Ballista Charger (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CBomatBazaarBargeVehicleToken::CBomatBazaarBargeVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bomat Bazaar Barge"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
// Used by KLD Bomat Bazaar Barge (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CCultivatorsCaravanVehicleToken::CCultivatorsCaravanVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cultivator's Caravan"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
// Used by KLD Cultivator's Caravan (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CDemolitionStomperVehicleToken::CDemolitionStomperVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Demolition Stomper"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(10), Life(7))
{
	// Note: "This Vehicle can't be blocked by creatures with power 2 or less." is not implemented.

// Used by KLD Demolition Stomper (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CFleetwheelCruiserVehicleToken::CFleetwheelCruiserVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Fleetwheel Cruiser"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(3))
{
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

// Used by KLD Fleetwheel Cruiser (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
COvalchaseDragsterVehicleToken::COvalchaseDragsterVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ovalchase Dragster"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(1))
{
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

// Used by KLD Ovalchase Dragster (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CRenegadeFreighterVehicleToken::CRenegadeFreighterVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Renegade Freighter"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(3))
{
	// Whenever this Vehicle attacks, it gets +1/+1 and gains trample until end of turn.
	typedef
		TTriggeredAbility< CTriggeredModifyCreatureAbility, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetPowerModifier().SetPowerDelta(Power(+1));
	cpAbility->GetLifeModifier().SetLifeDelta(Life(+1));
	cpAbility->GetLifeModifier().SetPreventable(PreventableType::NotPreventable);
	cpAbility->GetCreatureKeywordMod().GetModifier().SetToAdd(CreatureKeyword::Trample);
	cpAbility->GetCreatureKeywordMod().GetModifier().SetOneTurnOnly(TRUE);
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());

// Used by KLD Renegade Freighter (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CSkySkiffVehicleToken::CSkySkiffVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Sky Skiff"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(2), Life(3))
{
	GetCreatureKeyword()->AddFlying(FALSE);

// Used by KLD Sky Skiff (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CSkysovereignConsulFlagshipVehicleToken::CSkysovereignConsulFlagshipVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Skysovereign, Consul Flagship"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(5))
{
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever Skysovereign attacks, it deals 3 damage to target creature or planeswalker an opponent controls.
	// Note: not legendary (the Vehicle card is); only creatures can be targeted
	typedef
		TTriggeredTargetAbility< CTriggeredModifyLifeAbility, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetLifeModifier().SetLifeDelta(Life(-3));
	cpAbility->GetLifeModifier().SetDamageType(DamageType::AbilityDamage | DamageType::NonCombatDamage);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->AddAbilityTag(AbilityTag::DamageSource);
	AddAbility(cpAbility.GetPointer());

// Used by KLD Skysovereign, Consul Flagship (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CSmugglersCopterVehicleToken::CSmugglersCopterVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Smuggler's Copter"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever this Vehicle attacks or blocks, you may draw a card. If you do, discard a card.
	typedef
		TTriggeredAbility< CTriggeredDrawCardAbility, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::EventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingOrBlockingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetDrawCount(1);
	cpAbility->SetDiscard(1, FALSE, MoveType::Discard);
	AddAbility(cpAbility.GetPointer());

// Used by KLD Smuggler's Copter (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CAethersphereHarvesterVehicleToken::CAethersphereHarvesterVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Aethersphere Harvester"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(5))
{
	GetCreatureKeyword()->AddFlying(FALSE);

// Used by AER Aethersphere Harvester (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CConsulateDreadnoughtVehicleToken::CConsulateDreadnoughtVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Consulate Dreadnought"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(7), Life(11))
{
// Used by AER Consulate Dreadnought (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CHeartofKiranVehicleToken::CHeartofKiranVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Heart of Kiran"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

// Used by AER Heart of Kiran (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CIrontreadCrusherVehicleToken::CIrontreadCrusherVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Irontread Crusher"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(6))
{
// Used by AER Irontread Crusher (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CMobileGarrisonVehicleToken::CMobileGarrisonVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Mobile Garrison"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(4))
{
	// Whenever this Vehicle attacks, untap another target artifact or creature you control.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMobileGarrisonVehicleToken::BeforeUntap));
	AddAbility(cpAbility.GetPointer());

// Used by AER Mobile Garrison (the creature it becomes when crewed, see CCrewSupport)
}

bool CMobileGarrisonVehicleToken::BeforeUntap(CAbilityAction* pAction) const
{
	// "another": not the Vehicle itself (the card this creature is linked to)
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard != GetIsAlsoOf() && pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetOrientation()->IsTapped())
	{
		CCardOrientationModifier pModifier = CCardOrientationModifier(FALSE);
		pModifier.ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CPeacewalkerColossusVehicleToken::CPeacewalkerColossusVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Peacewalker Colossus"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(6))
{
// Used by AER Peacewalker Colossus (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CUntetheredExpressVehicleToken::CUntetheredExpressVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Untethered Express"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this Vehicle attacks, put a +1/+1 counter on it.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUntetheredExpressVehicleToken::BeforeCounter));
	AddAbility(cpAbility.GetPointer());

// Used by AER Untethered Express (the creature it becomes when crewed, see CCrewSupport)
}

bool CUntetheredExpressVehicleToken::BeforeCounter(CAbilityAction* pAction) const
{
	// The counter goes on the Vehicle card (it stays when the Vehicle stops being a creature); the counters of the
	// card and of its creature are kept in sync by the IsAlsoA mechanism
	CCard* pVehicle = GetIsAlsoOf() ? GetIsAlsoOf() : (CCard*)this;
	if (pVehicle->GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier pModifier = CCardCounterModifier(_T("+1/+1"), +1);
		pModifier.ApplyTo(pVehicle);
	}
	return true;
}

//____________________________________________________________________________
//
CAnimatedGideonOfTheTrialsToken::CAnimatedGideonOfTheTrialsToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Gideon of the Trials"), CardType::Creature,
		CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		Power(4), Life(4))
{
	Life prevent(PreventionType::PreventAllDamage);
	CDamagePreventionEntry entry(prevent);
	entry.SetOneTurnOnly(FALSE);

	GetDamagePrevention().AddDamagePreventionEntry(entry);
	GetCardKeyword()->AddIndestructible(FALSE);

// Animation of AKH Gideon of the Trials (as Animated Gideon, Ally of Zendikar)
}

//____________________________________________________________________________
//
CAnimatedGideonMartialParagonToken::CAnimatedGideonMartialParagonToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Gideon, Martial Paragon"), CardType::Creature,
		CREATURE_TYPE2(Human, Soldier), nID,
		_T("4") WHITE_MANA_TEXT,
		Power(5), Life(5))
{
	Life prevent(PreventionType::PreventAllDamage);
	CDamagePreventionEntry entry(prevent);
	entry.SetOneTurnOnly(FALSE);

	GetDamagePrevention().AddDamagePreventionEntry(entry);
	GetCardKeyword()->AddIndestructible(FALSE);

// Animation of AKH Gideon, Martial Paragon (as Animated Gideon, Ally of Zendikar)
}

//____________________________________________________________________________
//
CElementalAVToken::CElementalAVToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(4))
{
// Animation of HOU Hostile Desert (colorless)
}

//____________________________________________________________________________
//
CSphinxAAToken::CSphinxAAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Sphinx"), CardType::Creature,
		CREATURE_TYPE(Sphinx), nID,
		_T("1") BLUE_MANA_TEXT,
		Power(3), Life(3))
{
	GetCreatureKeyword()->AddFlying(FALSE);

// Animation of HOU Riddleform
}

//____________________________________________________________________________
//
CDuskLegionDreadnoughtVehicleToken::CDuskLegionDreadnoughtVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dusk Legion Dreadnought"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(6))
{
	GetCreatureKeyword()->AddVigilance(FALSE);

// Used by XLN Dusk Legion Dreadnought (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CFellFlagshipVehicleToken::CFellFlagshipVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Fell Flagship"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
	// Whenever this Vehicle deals combat damage to a player, that player discards a card.
	// Note: the player is the opponent (two-player games)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback,
						   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFellFlagshipVehicleToken::BeforeDiscard));
	AddAbility(cpAbility.GetPointer());

// Used by XLN Fell Flagship (the creature it becomes when crewed, see CCrewSupport)
}

bool CFellFlagshipVehicleToken::BeforeDiscard(CAbilityAction* pAction) const
{
	CPlayer* pPlayer = GetGame()->GetNextPlayer(pAction->GetController());
	if (pPlayer->GetZoneById(ZoneId::Hand)->GetSize() == 0)
		return true;

	CZoneModifier pModifier = CZoneModifier(GetGame(),
		ZoneId::Hand, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(1), MaximumValue(1), // select a card to discard
		CZoneModifier::RoleType::PrimaryPlayer, // select by
		CZoneModifier::RoleType::PrimaryPlayer, // reveal to
		CCardFilter::GetFilter(_T("cards")), // what cards
		ZoneId::Graveyard, // if selected, move cards to
		CZoneModifier::RoleType::PrimaryPlayer, // select by this player
		CardPlacement::Top, // put selected cards on
		MoveType::Discard, // move type
		CZoneModifier::RoleType::PrimaryPlayer); // order selected cards by this player
	pModifier.ApplyTo(pPlayer);
	return true;
}

//____________________________________________________________________________
//
CShadowedCaravelVehicleToken::CShadowedCaravelVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Shadowed Caravel"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(2), Life(2))
{
// Used by XLN Shadowed Caravel (the creature it becomes when crewed, see CCrewSupport; its +1/+1 counters are
// on the Vehicle card)
}

//____________________________________________________________________________
//
CSleekSchoonerVehicleToken::CSleekSchoonerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Sleek Schooner"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(3))
{
// Used by XLN Sleek Schooner (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CElementalAWToken::CElementalAWToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(0), Life(0))
{
	GetCreatureKeyword()->AddHaste(FALSE);

// Animation of XLN Waker of the Wilds (colorless; its +1/+1 counters are on the land)
}

//____________________________________________________________________________
//
CWeatherlightVehicleToken::CWeatherlightVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Weatherlight"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(5))
	, m_HistoricFilter(_T("a historic card"), _T("historic cards"), new HistoricComparer)
{
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever this Vehicle deals combat damage to a player, look at the top five cards of your library. You may reveal
	// a historic card from among them and put it into your hand. Put the rest on the bottom of your library in a random
	// order. (the rest in any order)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback,
						   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWeatherlightVehicleToken::BeforeLook));
	AddAbility(cpAbility.GetPointer());

// Used by DOM Weatherlight (the creature it becomes when crewed, see CCrewSupport)
}

bool CWeatherlightVehicleToken::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	int nCount = pLibrary->GetSize() < 5 ? pLibrary->GetSize() : 5;
	if (nCount <= 0)
		return true;

	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nCount, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1), // up to one historic card
		CZoneModifier::RoleType::PrimaryPlayer, // select by
		CZoneModifier::RoleType::AllPlayers, // reveal to
		&m_HistoricFilter, // what cards
		ZoneId::Hand, // if selected, move cards to
		CZoneModifier::RoleType::PrimaryPlayer, // select by this player
		CardPlacement::Top, // placement
		MoveType::Others, // move type
		CZoneModifier::RoleType::PrimaryPlayer); // order selected cards by this player
	pModifier.SetReorderInformation(true, ZoneId::Library, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom);
	pModifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CElementalAXToken::CElementalAXToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(2), Life(2))
{
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
	GetCardKeyword()->AddIndestructible(FALSE);

// Animation of DOM Sylvan Awakening (the lands stay lands)
}

//____________________________________________________________________________
//
CCitizenAToken::CCitizenAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Citizen"), CardType::Creature,
		CREATURE_TYPE(Citizen), nID,
		_T(""),
		Power(3), Life(3))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
// Animation of WAR Mobilized District (colorless)
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CAnimatedGideonBlackbladeToken::CAnimatedGideonBlackbladeToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Gideon Blackblade"), CardType::Creature,
		CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		Power(4), Life(4))
{
	Life prevent(PreventionType::PreventAllDamage);
	CDamagePreventionEntry entry(prevent);
	entry.SetOneTurnOnly(FALSE);

	GetDamagePrevention().AddDamagePreventionEntry(entry);
	GetCardKeyword()->AddIndestructible(FALSE);

// Animation of WAR Gideon Blackblade during your turn (as Animated Gideon, Martial Paragon)
}

//____________________________________________________________________________
//
CAnimatedGideonTheOathswornToken::CAnimatedGideonTheOathswornToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Gideon, the Oathsworn"), CardType::Creature,
		CREATURE_TYPE(Soldier), nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		Power(5), Life(5))
{
	Life prevent(PreventionType::PreventAllDamage);
	CDamagePreventionEntry entry(prevent);
	entry.SetOneTurnOnly(FALSE);

	GetDamagePrevention().AddDamagePreventionEntry(entry);

// Animation of WAR Gideon, the Oathsworn (as Animated Gideon, Martial Paragon)
}

//____________________________________________________________________________
//
CDragonAFToken::CDragonAFToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dragon"), CardType::Creature,
		CREATURE_TYPE(Dragon), nID,
		RED_MANA_TEXT,
		Power(4), Life(4))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Animation of the planeswalkers of WAR Sarkhan the Masterless (+1)
}

//____________________________________________________________________________
//
CElementalAYToken::CElementalAYToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(0), Life(0))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Animation of the lands of WAR Nissa, Who Shakes the World (+1)
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CMizziumTankVehicleToken::CMizziumTankVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Mizzium Tank"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(2))
{
	GetCreatureKeyword()->AddTrample(FALSE);
// Used by WAR Mizzium Tank (the creature it becomes, see CCrewSupport)
}

//____________________________________________________________________________
//
CParhelionIIVehicleToken::CParhelionIIVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Parhelion II"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever Parhelion II attacks, create two 4/4 white Angel creature tokens with flying and vigilance that are
	// attacking. (Partial: a token can't enter attacking)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CParhelionIIVehicleToken::BeforeAngels));
	AddAbility(cpAbility.GetPointer());
// Used by WAR Parhelion II (the creature it becomes, see CCrewSupport)
}

bool CParhelionIIVehicleToken::BeforeAngels(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Angel (M)"), 55117, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSilentSubmersibleVehicleToken::CSilentSubmersibleVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Silent Submersible"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(2), Life(3))
{
	// Whenever this Vehicle deals combat damage to a player or planeswalker, draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback,
							   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSilentSubmersibleVehicleToken::BeforeDraw));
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
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSilentSubmersibleVehicleToken::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
// Used by WAR Silent Submersible (the creature it becomes, see CCrewSupport)
}

bool CSilentSubmersibleVehicleToken::BeforeDraw(CAbilityAction* pAction)
{
	CDrawCardModifier(GetGame(), MinimumValue(1), MaximumValue(1)).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
CVituGhaziAToken::CVituGhaziAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Vitu-Ghazi"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(0), Life(0))
{
	GetCreatureKeyword()->AddHaste(FALSE);
// Animation of the land of WAR Awakening of Vitu-Ghazi
}

//____________________________________________________________________________
//
CElementalAZToken::CElementalAZToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(5), Life(5))
{
	GetCreatureKeyword()->AddHaste(FALSE);

// Animation of M20 Wakeroot Elemental (a 5/5 Elemental with haste that's still a land)
}

//____________________________________________________________________________
//
CElkAToken::CElkAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elk"), CardType::Creature,
		CREATURE_TYPE(Elk), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Animation of ELD Oko, Thief of Crowns (a noncreature artifact becomes a 3/3 green Elk)
}

//____________________________________________________________________________
//
CEnchantedCarriageVehicleToken::CEnchantedCarriageVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Enchanted Carriage"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
// Used by ELD Enchanted Carriage (the creature it becomes, see CCrewSupport)
}

//____________________________________________________________________________
//
CErebosGodToken::CErebosGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Erebos, God of the Dead"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(5), Life(7))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Erebos, God of the Dead while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CHeliodGodToken::CHeliodGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Heliod, God of the Sun"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(5), Life(6))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Heliod, God of the Sun while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CNyleaGodToken::CNyleaGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Nylea, God of the Hunt"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(6), Life(6))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Nylea, God of the Hunt while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CPurphorosGodToken::CPurphorosGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Purphoros, God of the Forge"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(6), Life(5))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Purphoros, God of the Forge while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CThassaGodToken::CThassaGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Thassa, God of the Sea"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Thassa, God of the Sea while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CEpharaGodToken::CEpharaGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ephara, God of the Polis"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(6), Life(5))
{
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Ephara, God of the Polis while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CKarametraGodToken::CKarametraGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Karametra, God of Harvests"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(6), Life(7))
{
	AddCardType(CardType::Green | CardType::White, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Karametra, God of Harvests while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CMogisGodToken::CMogisGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Mogis, God of Slaughter"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(7), Life(5))
{
	AddCardType(CardType::Black | CardType::Red, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Mogis, God of Slaughter while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CPhenaxGodToken::CPhenaxGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Phenax, God of Deception"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(4), Life(7))
{
	AddCardType(CardType::Blue | CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Phenax, God of Deception while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CXenagosGodToken::CXenagosGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Xenagos, God of Revels"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(6), Life(5))
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Xenagos, God of Revels while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CAthreosGodToken::CAthreosGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Athreos, God of Passage"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(5), Life(4))
{
	AddCardType(CardType::White | CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Athreos, God of Passage while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CIroasGodToken::CIroasGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Iroas, God of Victory"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(7), Life(4))
{
	AddCardType(CardType::Red | CardType::White, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Iroas, God of Victory while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CKeranosGodToken::CKeranosGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Keranos, God of Storms"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(6), Life(5))
{
	AddCardType(CardType::Blue | CardType::Red, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Keranos, God of Storms while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CKruphixGodToken::CKruphixGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Kruphix, God of Horizons"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(4), Life(7))
{
	AddCardType(CardType::Green | CardType::Blue, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Kruphix, God of Horizons while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CPharikaGodToken::CPharikaGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Pharika, God of Affliction"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of Pharika, God of Affliction while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CThunderingChariotVehicleToken::CThunderingChariotVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Thundering Chariot"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Used by THB Thundering Chariot (the creature it becomes, see CCrewSupport)
}

//____________________________________________________________________________
//
CHeliodSCGodToken::CHeliodSCGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Heliod, Sun-Crowned"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of THB Heliod, Sun-Crowned while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CNyleaKEGodToken::CNyleaKEGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Nylea, Keen-Eyed"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(5), Life(6))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of THB Nylea, Keen-Eyed while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CElementalBAToken::CElementalBAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(0), Life(0))
{
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Used by THB Destiny Spinner (an X/X land until end of turn: X is set on the IsAlsoA creature)
}

//____________________________________________________________________________
//
CPurphorosBBGodToken::CPurphorosBBGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Purphoros, Bronze-Blooded"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(7), Life(6))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of THB Purphoros, Bronze-Blooded while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CErebosBHGodToken::CErebosBHGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Erebos, Bleak-Hearted"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(5), Life(6))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of THB Erebos, Bleak-Hearted while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CThassaDDGodToken::CThassaDDGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Thassa, Deep-Dwelling"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(6), Life(5))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of THB Thassa, Deep-Dwelling while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CAthreosSVGodToken::CAthreosSVGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Athreos, Shroud-Veiled"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(4), Life(7))
{
	AddCardType(CardType::White | CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of THB Athreos, Shroud-Veiled while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CKlothysGoDGodToken::CKlothysGoDGodToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Klothys, God of Destiny"), CardType::Creature,
		CREATURE_TYPE(God), nID,
		_T(""),
		Power(4), Life(5))
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);
	GetCardKeyword()->AddIndestructible(FALSE);
// The creature of THB Klothys, God of Destiny while its controller's devotion is enough (CDevotionGodSupport)
}

//____________________________________________________________________________
//
CDinosaurBAToken::CDinosaurBAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dinosaur"), CardType::Creature,
		CREATURE_TYPE(Dinosaur), nID,
		_T(""),
		Power(5), Life(4))
{
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Used by IKO Reptilian Reflection (the enchantment becomes this creature until end of turn)
}

//____________________________________________________________________________
//
CElementalBBToken::CElementalBBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(0), Life(0))
{
// Animation of ZNR Crawling Barrens (colorless; its +1/+1 counters are on the land)
}

//____________________________________________________________________________
//
CElementalBCToken::CElementalBCToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(3))
{
	GetCreatureKeyword()->AddHaste(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Animation of ZNR Nissa of Shadowed Boughs (colorless; the land becomes this creature until end of turn)
}

//____________________________________________________________________________
//
CElementalBDToken::CElementalBDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(4), Life(4))
{
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Used by ZNR Nissa's Zendikon (the enchanted land is this creature, as the Zendikons of Worldwake)
}

//____________________________________________________________________________
//
CShapeshifterABToken::CShapeshifterABToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Shapeshifter"), CardType::Creature,
		CREATURE_TYPE(Shapeshifter), nID,
		_T(""),
		Power(4), Life(3))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCardKeyword()->AddChangeling(FALSE);
// Animation of KHM Faceless Haven (colorless, every creature type, as Shapeshifter (AA) of Mutavault)
}

//____________________________________________________________________________
//
CColossalPlowVehicleToken::CColossalPlowVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Colossal Plow"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(3))
{
	// Whenever this Vehicle attacks, add {W}{W}{W} and you gain 3 life. Until end of turn, you don't lose this mana as steps and
	// phases end. (partial: the mana is lost as steps and phases end)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CColossalPlowVehicleToken::BeforeMana));
	AddAbility(cpAbility.GetPointer());
// Used by KHM Colossal Plow (the creature it becomes when crewed, see CCrewSupport)
}

bool CColossalPlowVehicleToken::BeforeMana(CAbilityAction* pAction)
{
	CManaPoolModifier(CManaPoolModifier::Operation::Add,
		CManaPool::CManaPool(WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT)).ApplyTo(pAction->GetController());
	CLifeModifier(Life(+3), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CEsikasChariotVehicleToken::CEsikasChariotVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Esika's Chariot"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
	// Whenever Esika's Chariot attacks, create a token that's a copy of target token you control.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Token, false));
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEsikasChariotVehicleToken::BeforeCopy));
	AddAbility(cpAbility.GetPointer());
// Used by KHM Esika's Chariot (the creature it becomes when crewed, see CCrewSupport)
}

bool CEsikasChariotVehicleToken::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pToken = pAction->GetAssociatedCard();
	if (pToken && pToken->GetZoneId() == ZoneId::Battlefield)
		CCardCopyModifier(GetGame(), pToken).ApplyTo(pToken);
	return false;
}

//____________________________________________________________________________
//
CFuneralLongboatVehicleToken::CFuneralLongboatVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Funeral Longboat"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
// Used by KHM Funeral Longboat (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CGildedAssaultCartVehicleToken::CGildedAssaultCartVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Gilded Assault Cart"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(1))
{
	GetCreatureKeyword()->AddTrample(FALSE);
// Used by KHM Gilded Assault Cart (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CRaidersKarveVehicleToken::CRaidersKarveVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Raiders' Karve"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
	// Whenever this Vehicle attacks, look at the top card of your library. If it's a land card, you may put it onto the battlefield
	// tapped. (partial: a land is always put onto the battlefield)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRaidersKarveVehicleToken::BeforeLand));
	AddAbility(cpAbility.GetPointer());
// Used by KHM Raiders' Karve (the creature it becomes when crewed, see CCrewSupport)
}

bool CRaidersKarveVehicleToken::BeforeLand(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if (!CardTypeComparer(CardType::_Land, false)(pTop))
		return true;
	CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pTop);
	if (pTop->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pTop);
	return true;
}

//____________________________________________________________________________
//
CTheOmenkeelVehicleToken::CTheOmenkeelVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("The Omenkeel"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
// Used by KHM The Omenkeel (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CFractalBToken::CFractalBToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Fractal"), CardType::Creature,
		CREATURE_TYPE(Fractal), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green | CardType::Blue, CardType::_ColorMask);
// Animation of STX Emergent Sequence (its +1/+1 counters are on the land)
}

//____________________________________________________________________________
//
CDragonAFRToken::CDragonAFRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dragon"), CardType::Creature,
		CREATURE_TYPE(Dragon), nID,
		_T(""),
		Power(3), Life(4))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Animation of AFR Cave of the Frost Dragon
}

//____________________________________________________________________________
//
CGoblinAFRToken::CGoblinAFRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Goblin"), CardType::Creature,
		CREATURE_TYPE(Goblin), nID,
		_T(""),
		Power(3), Life(2))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

	// Whenever this creature attacks, create a 1/1 red Goblin creature token that's tapped and attacking.
	// Partial: a token can't enter attacking; it's created tapped.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoblinAFRToken::BeforeGoblin));
	AddAbility(cpAbility.GetPointer());
// Animation of AFR Den of the Bugbear
}

bool CGoblinAFRToken::BeforeGoblin(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier pModifier = CTokenCreationModifier(GetGame(), _T("Goblin (C)"), 2702, 1, FALSE, ZoneId::Battlefield, &tokens);
	pModifier.ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CGiantAFRToken::CGiantAFRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Giant"), CardType::Creature,
		CREATURE_TYPE(Giant), nID,
		_T(""),
		Power(7), Life(7))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Animation of AFR Hall of Storm Giants (its ward {3} is on the land: CWardSupport::SetCreatureOnly)
}

//____________________________________________________________________________
//
CBeholderAFRToken::CBeholderAFRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Beholder"), CardType::Creature,
		CREATURE_TYPE(Beholder), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever this creature attacks, exile target card from defending player's graveyard.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBeholderAFRToken::BeforeExile));
	AddAbility(cpAbility.GetPointer());
// Animation of AFR Hive of the Eye Tyrant
}

bool CBeholderAFRToken::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CHydraAFRToken::CHydraAFRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Hydra"), CardType::Creature,
		CREATURE_TYPE(Hydra), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Animation of AFR Lair of the Hydra (X/X with SetPrintedPower and SetPrintedToughness)
}

//____________________________________________________________________________
//
CBahamutAFRToken::CBahamutAFRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bahamut"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE2(Dragon, God), nID,
		_T(""),
		Power(7), Life(7))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddIndestructible(FALSE);
// AFR Grand Master of Flowers with seven or more loyalty counters
}

//____________________________________________________________________________
//
CAnimatedLandAFRToken::CAnimatedLandAFRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Land"), CardType::Creature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(0), Life(0))
{
	GetCreatureKeyword()->AddHaste(FALSE);

	// This creature's power and toughness are each equal to the number of lands you control.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield,
			new CardTypeComparer(CardType::_Land, false)));
	AddAbility(cpAbility.GetPointer());
// Animation of AFR Druid Class (level 3)
}

//____________________________________________________________________________
//
CConstructAFRToken::CConstructAFRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Construct), nID,
		_T(""),
		Power(2), Life(1))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Animation of AFR Dancing Sword (its ward {1} is on the card)
}

//____________________________________________________________________________
//
CShapeshifterAFRToken::CShapeshifterAFRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Shapeshifter"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Shapeshifter), nID,
		_T(""),
		Power(3), Life(3))
{
// Animation of AFR Mimic (until end of turn)
}

//____________________________________________________________________________
//
CAnimatedArtifactAFRToken::CAnimatedArtifactAFRToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Artifact"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
// Animation of AFR The Blackstaff of Waterdeep (as long as it remains tapped)
}

//____________________________________________________________________________
//
CArlinntheMoonsFuryWerewolfToken::CArlinntheMoonsFuryWerewolfToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Arlinn, the Moon's Fury (Werewolf)"), CardType::Creature,
		CREATURE_TYPE(Werewolf), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT,
		Power(5), Life(5))
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
	GetCardKeyword()->AddIndestructible(FALSE);
// Animation of MID Arlinn, the Moon's Fury (as the Gideons of Amonkhet)
}

//____________________________________________________________________________
//
CStuffedBearBearToken::CStuffedBearBearToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Stuffed Bear (Bear)"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Bear), nID,
		_T("2"),
		Power(4), Life(4))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// Animation of MID Stuffed Bear (until end of turn)
}

//____________________________________________________________________________
//
CWolfMIDToken::CWolfMIDToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wolf"), CardType::Creature,
		CREATURE_TYPE(Wolf), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddHaste(FALSE);
// Animation of MID Primal Adversary (a 3/3 Wolf with haste that's still a land)
}

//____________________________________________________________________________
//
CHoneymoonHearseVehicleToken::CHoneymoonHearseVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Honeymoon Hearse (Vehicle)"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T("2") RED_MANA_TEXT,
		Power(5), Life(5))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
// Animation of VOW Honeymoon Hearse (until end of turn)
}

//____________________________________________________________________________
//
CSanguineStatuetteVampireToken::CSanguineStatuetteVampireToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Sanguine Statuette (Vampire)"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Vampire), nID,
		_T("1") RED_MANA_TEXT,
		Power(3), Life(3))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddHaste(FALSE);
// Animation of VOW Sanguine Statuette (until end of turn)
}

//____________________________________________________________________________
//
CBloodBatToken::CBloodBatToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Blood (Bat)"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Bat), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Animation of VOW Bloodbat Summoner (a Blood token becomes a 2/2 black Bat with flying and haste)
}

//____________________________________________________________________________
//
CAnimatedSarkhantheDragonspeakerToken::CAnimatedSarkhantheDragonspeakerToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Sarkhan, the Dragonspeaker"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE(Dragon), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT,
		Power(4), Life(4))
{
	AddCardType(CardType::Red, CardType::_ColorMask);

	Life prevent(PreventionType::PreventAllDamage);
	CDamagePreventionEntry entry(prevent);
	entry.SetOneTurnOnly(FALSE);

	GetDamagePrevention().AddDamagePreventionEntry(entry);
	GetCardKeyword()->AddIndestructible(FALSE);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

// Animation of KTK Sarkhan, the Dragonspeaker (as Animated Gideon of the Trials)
}

//____________________________________________________________________________
//
CSpiritAJToken::CSpiritAJToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddHaste(FALSE);
// Land animated by NEO Crackling Emergence (a 3/3 red Spirit creature with haste that's still a land)
}

//____________________________________________________________________________
//
CSpiritAKToken::CSpiritAKToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(4), Life(5))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Land animated by NEO Harmonious Emergence (a 4/5 green Spirit creature with vigilance and haste that's still a land)
}

//____________________________________________________________________________
//
CSpiritALToken::CSpiritALToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddHaste(FALSE);
// Land animated by NEO Roaring Earth's channel (a 0/0 green Spirit creature with haste that's still a land)
}

//____________________________________________________________________________
//
CCapennaExpressVehicleToken::CCapennaExpressVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Capenna Express"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(6))
{
// Used by SNC Capenna Express (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CGetawayCarVehicleToken::CGetawayCarVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Getaway Car"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(3))
{
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this Vehicle attacks or blocks, return up to one target creature that crewed it this turn to its owner's hand.
	// Partial: up to one other target tapped creature you control (the creatures that crewed it are tapped)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
									 CWhenSelfAttackedBlocked::AttackEventCallback,
									 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new TappedComparer);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGetawayCarVehicleToken::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
									 CWhenSelfAttackedBlocked::BlockEventCallback,
									 &CWhenSelfAttackedBlocked::SetBlockingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new TappedComparer);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGetawayCarVehicleToken::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
// Used by SNC Getaway Car (the creature it becomes when crewed, see CCrewSupport)
}

bool CGetawayCarVehicleToken::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CHoardHaulerVehicleToken::CHoardHaulerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Hoard Hauler"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this Vehicle deals combat damage to a player, create a Treasure token for each artifact they control.
	// (the number of artifacts in nValue1, as Gishath)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback,
						   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHoardHaulerVehicleToken::SetDamageContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CHoardHaulerVehicleToken::BeforeTreasures));
	AddAbility(cpAbility.GetPointer());
// Used by SNC Hoard Hauler (the creature it becomes when crewed, see CCrewSupport)
}

bool CHoardHaulerVehicleToken::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	CardTypeComparer artifacts(CardType::Artifact, false);
	int nCount = 0;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (artifacts(pBattlefield->GetAt(i)))
			++nCount;
	triggerContext.nValue1 = (DWORD)nCount;
	return nCount > 0;
}

bool CHoardHaulerVehicleToken::BeforeTreasures(CTriggeredAbility<>::TriggeredActionType* pAction)
{
	int nCount = (int)pAction->GetTriggerContext().nValue1;
	if (nCount > 0)
		CTokenCreationModifier(GetGame(), _T("Treasure"), 55102, nCount).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMysteriousLimousineVehicleToken::CMysteriousLimousineVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Mysterious Limousine"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
// Used by SNC Mysterious Limousine (the creature it becomes when crewed, see CCrewSupport; the attack trigger is on the card)
}

//____________________________________________________________________________
//
CGoldenArgosyVehicleToken::CGoldenArgosyVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Golden Argosy"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(6))
{
// Used by DMU Golden Argosy (the creature it becomes when crewed, see CCrewSupport; the attack trigger is on the card)
}

//____________________________________________________________________________
//
CWeatherlightCompleatedVehicleToken::CWeatherlightCompleatedVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Weatherlight Compleated"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Phyrexian), nID,
		_T(""),
		Power(5), Life(5))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by DMU Weatherlight Compleated (the creature it is with four or more phyresis counters)
}

//____________________________________________________________________________
//
CConstructAGToken::CConstructAGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Construct), nID,
		_T(""),
		Power(1), Life(1))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by BRO Levitating Statue (the creature it becomes until end of turn, as Mishra's Factory)
}

//____________________________________________________________________________
//
CMeldwebStriderVehicleToken::CMeldwebStriderVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Meldweb Strider (Vehicle)"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T("4") BLUE_MANA_TEXT,
		Power(5), Life(5))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddVigilance(FALSE);
// Animation of ONE Meldweb Strider (until end of turn)
}

//____________________________________________________________________________
//
CRibskiffVehicleToken::CRibskiffVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ribskiff (Vehicle)"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T("4"),
		Power(4), Life(4))
{
	// Toxic 2 (the creature deals the combat damage)
	SetToxic(2);
// Animation of ONE Ribskiff (until end of turn)
}

//____________________________________________________________________________
//
CPhyrexianEyeAToken::CPhyrexianEyeAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Phyrexian Eye"), CardType::_ArtifactCreature,
		CREATURE_TYPE2(Phyrexian, Eye), nID,
		_T("2") BLUE_MANA_TEXT,
		Power(4), Life(4))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// Animation of ONE Eye of Malcator (until end of turn)
}

//____________________________________________________________________________
//
CElementalBGToken::CElementalBGToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(3))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
	GetCardKeyword()->AddHexproof(FALSE);
// Used by MOM Wrenn and Realmbreaker (+1: a land you control becomes this creature until your next turn)
}

//____________________________________________________________________________
//
CFlywheelRacerVehicleToken::CFlywheelRacerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Flywheel Racer (Vehicle)"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T("2"),
		Power(3), Life(2))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
// Animation of MOM Flywheel Racer (until end of turn)
}

//____________________________________________________________________________
//
CMaraudingDreadshipVehicleToken::CMaraudingDreadshipVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Marauding Dreadship (Vehicle)"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T("2") RED_MANA_TEXT,
		Power(4), Life(1))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddHaste(FALSE);
// Animation of MOM Marauding Dreadship (until end of turn)
}

//____________________________________________________________________________
//
CElementalBIToken::CElementalBIToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(4), Life(4))
{
	GetCreatureKeyword()->AddHaste(FALSE);
// Used by MOM Vengeant Earth (a land you control becomes this creature until end of turn)
}

//____________________________________________________________________________
//
CAetherwingGoldenScaleFlagshipVehicleToken::CAetherwingGoldenScaleFlagshipVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Aetherwing, Golden-Scale Flagship (Vehicle)"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(0), Life(4))
{
	AddCardType(CardType::Blue | CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);

	// Aetherwing's power is equal to the number of artifacts you control.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield, new CardTypeComparer(CardType::Artifact, false)));
	cpAbility->SetChangePowerOnly();
	AddAbility(cpAbility.GetPointer());
// Animation of MOM Aetherwing, Golden-Scale Flagship (until end of turn)
}

//____________________________________________________________________________
//
CCityLandAToken::CCityLandAToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("City Land"), CardType::Creature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Animation of MAT Rebuild the City (the copies of the land stay lands)
}

//____________________________________________________________________________
//
CBirdACToken::CBirdACToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bird"), CardType::Creature,
		CREATURE_TYPE(Bird), nID,
		_T(""),
		Power(0), Life(0))
{
	AddCardType(CardType::Green | CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Animation of MAT Jolrael, Voice of Zhalfir (until end of turn; the land stays a land)
}

//____________________________________________________________________________
//
COxLandToken::COxLandToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ox"), CardType::Creature,
		CREATURE_TYPE(Ox), nID,
		_T(""),
		Power(2), Life(2))
{
	AddCardType(CardType::Red | CardType::White, CardType::_ColorMask);
// Animation of WOE Restless Bivouac (until end of turn; the land stays a land)
}

//____________________________________________________________________________
//
CHorrorLandToken::CHorrorLandToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Horror"), CardType::Creature,
		CREATURE_TYPE(Horror), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Black | CardType::Green, CardType::_ColorMask);
// Animation of WOE Restless Cottage (until end of turn; the land stays a land)
}

//____________________________________________________________________________
//
CNightmareLandToken::CNightmareLandToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Nightmare"), CardType::Creature,
		CREATURE_TYPE(Nightmare), nID,
		_T(""),
		Power(1), Life(4))
{
	AddCardType(CardType::White | CardType::Black, CardType::_ColorMask);
// Animation of WOE Restless Fortress (until end of turn; the land stays a land)
}

//____________________________________________________________________________
//
// The card belongs to the active player (during your turn)
struct WoeYourTurnComparer : public CardComparer
{
	WoeYourTurnComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return pCard == m_pSource && m_pSource->GetController() && m_pSource->GetGame()->GetActivePlayer() == m_pSource->GetController();
	}

	virtual WoeYourTurnComparer* Clone() const
	{
		return new WoeYourTurnComparer(m_pSource);
	}

protected:
	const CCard* m_pSource;
};

CElementalLandToken::CElementalLandToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::Blue | CardType::Red, CardType::_ColorMask);

	// During your turn, this creature has first strike.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new WoeYourTurnComparer(this), Power(+0), Life(+0), CreatureKeyword::FirstStrike));
	AddAbility(cpAbility.GetPointer());
// Animation of WOE Restless Spire (until end of turn; the land stays a land)
}

//____________________________________________________________________________
//
CPlantLandToken::CPlantLandToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Plant"), CardType::Creature,
		CREATURE_TYPE(Plant), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::Green | CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
// Animation of WOE Restless Vinestalk (until end of turn; the land stays a land)
}

//____________________________________________________________________________
//
CBirdLandToken::CBirdLandToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bird"), CardType::Creature,
		CREATURE_TYPE(Bird), nID,
		_T(""),
		Power(2), Life(3))
{
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Animation of LCI Restless Anchorage (until end of turn; the land stays a land)
}

//____________________________________________________________________________
//
CLlamaLandToken::CLlamaLandToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Llama"), CardType::Creature,
		CREATURE_TYPE(Llama), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green | CardType::White, CardType::_ColorMask);
// Animation of LCI Restless Prairie (until end of turn; the land stays a land)
}

//____________________________________________________________________________
//
CSharkLandToken::CSharkLandToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Shark"), CardType::Creature,
		CREATURE_TYPE(Shark), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Blue | CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddDeathtouch(FALSE);
// Animation of LCI Restless Reef (until end of turn; the land stays a land)
}

//____________________________________________________________________________
//
CDinosaurLandToken::CDinosaurLandToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dinosaur"), CardType::Creature,
		CREATURE_TYPE(Dinosaur), nID,
		_T(""),
		Power(3), Life(4))
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);
// Animation of LCI Restless Ridgeline (until end of turn; the land stays a land)
}

//____________________________________________________________________________
//
CInsectLandToken::CInsectLandToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Insect"), CardType::Creature,
		CREATURE_TYPE(Insect), nID,
		_T(""),
		Power(2), Life(3))
{
	AddCardType(CardType::Black | CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Animation of LCI Restless Vents (until end of turn; the land stays a land)
}

//____________________________________________________________________________
//
CElementalCaveToken::CElementalCaveToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Elemental"), CardType::Creature,
		CREATURE_TYPE(Elemental), nID,
		_T(""),
		Power(3), Life(3))
{
// Animation of LCI Cavernous Maw (until end of turn; the land stays a land)
}

//____________________________________________________________________________
//
CGolemGlyphToken::CGolemGlyphToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Golem"), CardType::Creature,
		CREATURE_TYPE(Golem), nID,
		_T(""),
		Power(5), Life(4))
{
// Animation of the artifact enchanted by LCI Zoetic Glyph (while the Aura stays on the battlefield; it's still an artifact)
}

//____________________________________________________________________________
//
CBladewheelChariotVehicleToken::CBladewheelChariotVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Bladewheel Chariot"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
// Used by LCI Bladewheel Chariot (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CWatertightGondolaVehicleToken::CWatertightGondolaVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Watertight Gondola"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
// Used by LCI Watertight Gondola (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CDinosaurSlumberToken::CDinosaurSlumberToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dinosaur"), CardType::Creature,
		CREATURE_TYPE(Dinosaur), nID,
		_T(""),
		Power(4), Life(4))
{
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Used by LCI Disturbed Slumber (a land that becomes a creature until end of turn)
}

//____________________________________________________________________________
//
CDinosaurRoarToken::CDinosaurRoarToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dinosaur"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Dinosaur), nID,
		_T(""),
		Power(4), Life(3))
{
// Used by LCI Relic's Roar (an artifact that becomes a creature until end of turn)
}

//____________________________________________________________________________
//
CCareeningMineCartVehicleToken::CCareeningMineCartVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Careening Mine Cart"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
// Used by LCI Careening Mine Cart (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CMagmaticGalleonVehicleToken::CMagmaticGalleonVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Magmatic Galleon"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
// Used by LCI Magmatic Galleon (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CSubterraneanSchoonerVehicleToken::CSubterraneanSchoonerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Subterranean Schooner"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(4))
{
// Used by LCI Subterranean Schooner (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CTheBelligerentVehicleToken::CTheBelligerentVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("The Belligerent"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
// Used by LCI The Belligerent (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CFungusMycotyrantToken::CFungusMycotyrantToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Fungus"), CardType::Creature,
		CREATURE_TYPE(Fungus), nID,
		_T(""),
		Power(0), Life(0))
{
	GetCreatureKeyword()->AddHaste(FALSE);
// Used by LCI Tendril of the Mycotyrant (a land that becomes a 0/0 Fungus creature with haste)
}

//____________________________________________________________________________
//
CGorgonCaseToken::CGorgonCaseToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Gorgon"), CardType::Creature,
		CREATURE_TYPE(Gorgon), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddDeathtouch(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
// Animation of MKM Case of the Gorgon's Kiss (solved)
}

//____________________________________________________________________________
//
CKyloxsVoltstriderVehicleToken::CKyloxsVoltstriderVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Kylox's Voltstrider"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
// Used by MKM Kylox's Voltstrider (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CLuxuriousLocomotiveVehicleToken::CLuxuriousLocomotiveVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Luxurious Locomotive"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(5))
{
// Used by OTJ Luxurious Locomotive (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CMobileHomesteadVehicleToken::CMobileHomesteadVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Mobile Homestead"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
// Used by OTJ Mobile Homestead (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CSpiritHauntingToken::CSpiritHauntingToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spirit"), CardType::Creature,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Animation of OTJ Emergent Haunting (IsAlsoA: the enchantment becomes a 3/3 Spirit creature with flying)
}

//____________________________________________________________________________
//
CTangleTumblerVehicleToken::CTangleTumblerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Tangle Tumbler"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(6))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
// Used by BLB Tangle Tumbler (the creature it becomes, as CCrewSupport::Animate).
}

//____________________________________________________________________________
//
CAnimatedKaitoBaneofNightmaresToken::CAnimatedKaitoBaneofNightmaresToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Kaito, Bane of Nightmares"), CardType::Creature,
		CREATURE_TYPE(Ninja), nID,
		_T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT,
		Power(3), Life(4))
{
	GetCardKeyword()->AddHexproof(FALSE);

// Animation of DSK Kaito, Bane of Nightmares during your turn (as Animated Gideon Blackblade, without damage prevention)
}

//____________________________________________________________________________
//
CHauntedScreenSpiritToken::CHauntedScreenSpiritToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Haunted Screen"), CardType::Creature,
		CREATURE_TYPE(Spirit), nID,
		_T(""),
		Power(0), Life(0))
{
// Animation of DSK Haunted Screen (IsAlsoA, with seven +1/+1 counters).
}

//____________________________________________________________________________
//
CHedgeShredderVehicleToken::CHedgeShredderVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Hedge Shredder"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
// Used by DSK Hedge Shredder (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CUnidentifiedHovershipVehicleToken::CUnidentifiedHovershipVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Unidentified Hovership"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(2), Life(2))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by DSK Unidentified Hovership (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
COverlordoftheMistmoorsOverlordToken::COverlordoftheMistmoorsOverlordToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Overlord of the Mistmoors"), CardType::Creature,
		CREATURE_TYPE2(Avatar, Horror), nID,
		_T(""),
		Power(6), Life(6))
{
	AddCardType(CardType::White, CardType::_ColorMask);
// The creature of DSK Overlord of the Mistmoors while it has no time counters (CDskEnchantmentCreatureSupport)
}

//____________________________________________________________________________
//
CEnduringInnocenceEnduringToken::CEnduringInnocenceEnduringToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Enduring Innocence"), CardType::Creature,
		CREATURE_TYPE2(Sheep, Glimmer), nID,
		_T(""),
		Power(2), Life(1))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCardKeyword()->AddLifelink(FALSE);
// The creature of DSK Enduring Innocence (CDskEnchantmentCreatureSupport)
}

//____________________________________________________________________________
//
COverlordoftheHauntwoodsOverlordToken::COverlordoftheHauntwoodsOverlordToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Overlord of the Hauntwoods"), CardType::Creature,
		CREATURE_TYPE2(Avatar, Horror), nID,
		_T(""),
		Power(6), Life(5))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
// The creature of DSK Overlord of the Hauntwoods while it has no time counters (CDskEnchantmentCreatureSupport)
}

//____________________________________________________________________________
//
CEnduringVitalityEnduringToken::CEnduringVitalityEnduringToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Enduring Vitality"), CardType::Creature,
		CREATURE_TYPE2(Elk, Glimmer), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddVigilance(FALSE);
// The creature of DSK Enduring Vitality (CDskEnchantmentCreatureSupport)
}

//____________________________________________________________________________
//
COverlordoftheBoilerbilgesOverlordToken::COverlordoftheBoilerbilgesOverlordToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Overlord of the Boilerbilges"), CardType::Creature,
		CREATURE_TYPE2(Avatar, Horror), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// The creature of DSK Overlord of the Boilerbilges while it has no time counters (CDskEnchantmentCreatureSupport)
}

//____________________________________________________________________________
//
CEnduringCourageEnduringToken::CEnduringCourageEnduringToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Enduring Courage"), CardType::Creature,
		CREATURE_TYPE2(Dog, Glimmer), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
// The creature of DSK Enduring Courage (CDskEnchantmentCreatureSupport)
}

//____________________________________________________________________________
//
COverlordoftheBalemurkOverlordToken::COverlordoftheBalemurkOverlordToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Overlord of the Balemurk"), CardType::Creature,
		CREATURE_TYPE2(Avatar, Horror), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// The creature of DSK Overlord of the Balemurk while it has no time counters (CDskEnchantmentCreatureSupport)
}

//____________________________________________________________________________
//
CEnduringTenacityEnduringToken::CEnduringTenacityEnduringToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Enduring Tenacity"), CardType::Creature,
		CREATURE_TYPE2(Snake, Glimmer), nID,
		_T(""),
		Power(4), Life(3))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
// The creature of DSK Enduring Tenacity (CDskEnchantmentCreatureSupport)
}

//____________________________________________________________________________
//
COverlordoftheFloodpitsOverlordToken::COverlordoftheFloodpitsOverlordToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Overlord of the Floodpits"), CardType::Creature,
		CREATURE_TYPE2(Avatar, Horror), nID,
		_T(""),
		Power(5), Life(3))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// The creature of DSK Overlord of the Floodpits while it has no time counters (CDskEnchantmentCreatureSupport)
}

//____________________________________________________________________________
//
CEnduringCuriosityEnduringToken::CEnduringCuriosityEnduringToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Enduring Curiosity"), CardType::Creature,
		CREATURE_TYPE2(Cat, Glimmer), nID,
		_T(""),
		Power(4), Life(3))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
// The creature of DSK Enduring Curiosity (CDskEnchantmentCreatureSupport)
}

//____________________________________________________________________________
//
CVehicleAVehicleToken::CVehicleAVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Vehicle"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(2))
{
// Used by the Tokens2 Vehicle (A) (Aetherdrift: the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CAirResponseUnitVehicleToken::CAirResponseUnitVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Air Response Unit"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
// Used by DFT Air Response Unit (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CApocalypseRunnerVehicleToken::CApocalypseRunnerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Apocalypse Runner"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(5))
{
// Used by DFT Apocalypse Runner (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CBoommobileVehicleToken::CBoommobileVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Boommobile"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
// Used by DFT Boommobile (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CBoostedSloopVehicleToken::CBoostedSloopVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Boosted Sloop"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Used by DFT Boosted Sloop (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CBroadcastRamblerVehicleToken::CBroadcastRamblerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Broadcast Rambler"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(4))
{
// Used by DFT Broadcast Rambler (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CBurnerRocketVehicleToken::CBurnerRocketVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Burner Rocket"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(1))
{
// Used by DFT Burner Rocket (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CCarrionCruiserVehicleToken::CCarrionCruiserVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Carrion Cruiser"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(2))
{
// Used by DFT Carrion Cruiser (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CClamorousIroncladVehicleToken::CClamorousIroncladVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Clamorous Ironclad"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(3))
{
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Used by DFT Clamorous Ironclad (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CCloudspireSkycycleVehicleToken::CCloudspireSkycycleVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cloudspire Skycycle"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(2), Life(3))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by DFT Cloudspire Skycycle (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CCryptcallerChariotVehicleToken::CCryptcallerChariotVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Cryptcaller Chariot"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Used by DFT Cryptcaller Chariot (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CDebrisBeetleVehicleToken::CDebrisBeetleVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Debris Beetle"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(6))
{
	GetCreatureKeyword()->AddTrample(FALSE);
// Used by DFT Debris Beetle (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CDemonicJunkerVehicleToken::CDemonicJunkerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Demonic Junker"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(3))
{
// Used by DFT Demonic Junker (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CDetentionChariotVehicleToken::CDetentionChariotVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Detention Chariot"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(6))
{
// Used by DFT Detention Chariot (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CEarthrumblerVehicleToken::CEarthrumblerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Earthrumbler"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(7), Life(6))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
// Used by DFT Earthrumbler (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CGastalThrillrollerVehicleToken::CGastalThrillrollerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Gastal Thrillroller"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(2))
{
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Used by DFT Gastal Thrillroller (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CGuidelightPathmakerVehicleToken::CGuidelightPathmakerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Guidelight Pathmaker"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(5))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
// Used by DFT Guidelight Pathmaker (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CHauntedHellrideVehicleToken::CHauntedHellrideVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Haunted Hellride"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
// Used by DFT Haunted Hellride (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CHulldrifterVehicleToken::CHulldrifterVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Hulldrifter"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(2))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by DFT Hulldrifter (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CMarshalsPathcruiserVehicleToken::CMarshalsPathcruiserVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Marshals' Pathcruiser"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(5))
{
// Used by DFT Marshals' Pathcruiser (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CMidnightManglerVehicleToken::CMidnightManglerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Midnight Mangler"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
// Used by DFT Midnight Mangler (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CRangersAetherhiveVehicleToken::CRangersAetherhiveVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Rangers' Aetherhive"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(5))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
// Used by DFT Rangers' Aetherhive (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CRangersRefuelerVehicleToken::CRangersRefuelerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Rangers' Refueler"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
// Used by DFT Rangers' Refueler (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CRipclawWranglerVehicleToken::CRipclawWranglerVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Ripclaw Wrangler"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(3))
{
// Used by DFT Ripclaw Wrangler (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CRocketeerBoostbuggyVehicleToken::CRocketeerBoostbuggyVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Rocketeer Boostbuggy"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(2))
{
// Used by DFT Rocketeer Boostbuggy (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CSalvationEngineVehicleToken::CSalvationEngineVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Salvation Engine"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(10))
{
// Used by DFT Salvation Engine (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CSkyboxFerryVehicleToken::CSkyboxFerryVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Skybox Ferry"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by DFT Skybox Ferry (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CSpireMechcycleVehicleToken::CSpireMechcycleVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spire Mechcycle"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(4))
{
	GetCreatureKeyword()->AddHaste(FALSE);
// Used by DFT Spire Mechcycle (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CSpotcycleScouterVehicleToken::CSpotcycleScouterVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Spotcycle Scouter"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(2))
{
// Used by DFT Spotcycle Scouter (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CThopterFabricatorVehicleToken::CThopterFabricatorVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Thopter Fabricator"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by DFT Thopter Fabricator (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CThunderingBroodwagonVehicleToken::CThunderingBroodwagonVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Thundering Broodwagon"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(5))
{
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
// Used by DFT Thundering Broodwagon (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CThunderousVelocipedeVehicleToken::CThunderousVelocipedeVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Thunderous Velocipede"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
	GetCreatureKeyword()->AddTrample(FALSE);
// Used by DFT Thunderous Velocipede (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CValorsFlagshipVehicleToken::CValorsFlagshipVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Valor's Flagship"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(7), Life(7))
{
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
// Used by DFT Valor's Flagship (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CVeloheartBikeVehicleToken::CVeloheartBikeVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Veloheart Bike"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(2))
{
// Used by DFT Veloheart Bike (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CVoyagerGlidecarVehicleToken::CVoyagerGlidecarVehicleToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Voyager Glidecar"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(2), Life(3))
{
// Used by DFT Voyager Glidecar (the creature it becomes when crewed, see CCrewSupport)
}

//____________________________________________________________________________
//
CReverberatingSummonsMonkToken::CReverberatingSummonsMonkToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Reverberating Summons"), CardType::Creature,
		CREATURE_TYPE(Monk), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddHaste(FALSE);
// Used by TDM Reverberating Summons (the creature it becomes until end of turn)
}

//____________________________________________________________________________
//
CRobotTezzeretToken::CRobotTezzeretToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Robot"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Robot), nID,
		_T(""),
		Power(0), Life(0))
{
// Used by EOE Tezzeret, Cruel Captain Emblem (a noncreature artifact becomes a 0/0 Robot artifact creature, IsAlsoA)
}

//____________________________________________________________________________
//
CAtmosphericGreenhouseSpacecraftToken::CAtmosphericGreenhouseSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Atmospheric Greenhouse"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(4))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
// Used by EOE Atmospheric Greenhouse (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CDawnsireSunstarDreadnoughtSpacecraftToken::CDawnsireSunstarDreadnoughtSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Dawnsire, Sunstar Dreadnought"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(20), Life(20))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Dawnsire, Sunstar Dreadnought (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CDebrisFieldCrusherSpacecraftToken::CDebrisFieldCrusherSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Debris Field Crusher"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(1), Life(5))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Debris Field Crusher (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CEntropicBattlecruiserSpacecraftToken::CEntropicBattlecruiserSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Entropic Battlecruiser"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(10))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);
// Used by EOE Entropic Battlecruiser (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CExtinguisherBattleshipSpacecraftToken::CExtinguisherBattleshipSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Extinguisher Battleship"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(10), Life(10))
{
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
// Used by EOE Extinguisher Battleship (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CFellGravshipSpacecraftToken::CFellGravshipSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Fell Gravship"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(2))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
// Used by EOE Fell Gravship (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CGalvanizingSawshipSpacecraftToken::CGalvanizingSawshipSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Galvanizing Sawship"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(6), Life(5))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
// Used by EOE Galvanizing Sawship (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CInfiniteGuidelineStationSpacecraftToken::CInfiniteGuidelineStationSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Infinite Guideline Station"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(7), Life(15))
{
	AddCardType(CardType::White | CardType::Blue | CardType::Black | CardType::Red | CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Infinite Guideline Station (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CLarvalScoutlanderSpacecraftToken::CLarvalScoutlanderSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Larval Scoutlander"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(3))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Larval Scoutlander (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CLumenClassFrigateSpacecraftToken::CLumenClassFrigateSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Lumen-Class Frigate"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(5))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
// Used by EOE Lumen-Class Frigate (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CPinnacleKillShipSpacecraftToken::CPinnacleKillShipSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Pinnacle Kill-Ship"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(7), Life(7))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Pinnacle Kill-Ship (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CRescueSkiffSpacecraftToken::CRescueSkiffSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Rescue Skiff"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(6))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Rescue Skiff (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CSledgeClassSeedshipSpacecraftToken::CSledgeClassSeedshipSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Sledge-Class Seedship"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(5))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Sledge-Class Seedship (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CSpecimenFreighterSpacecraftToken::CSpecimenFreighterSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Specimen Freighter"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(7))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Specimen Freighter (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CSusurianDirgecraftSpacecraftToken::CSusurianDirgecraftSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Susurian Dirgecraft"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(3))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Susurian Dirgecraft (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CSynthesizerLabshipSpacecraftToken::CSynthesizerLabshipSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Synthesizer Labship"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
// Used by EOE Synthesizer Labship (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CTheSeriemaSpacecraftToken::CTheSeriemaSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("The Seriema"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(5), Life(5))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE The Seriema (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CUthrosScanshipSpacecraftToken::CUthrosScanshipSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Uthros Scanship"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(4))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Uthros Scanship (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CWarmakerGunshipSpacecraftToken::CWarmakerGunshipSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Warmaker Gunship"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(4), Life(3))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Warmaker Gunship (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CWedgelightRammerSpacecraftToken::CWedgelightRammerSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wedgelight Rammer"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(3), Life(4))
{
	AddCardType(CardType::White, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddFirstStrike(FALSE);
// Used by EOE Wedgelight Rammer (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CWurmwallSweeperSpacecraftToken::CWurmwallSweeperSpacecraftToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Wurmwall Sweeper"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(2), Life(2))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Wurmwall Sweeper (the creature it is at its station threshold, see CEoeStationSupport)
}

//____________________________________________________________________________
//
CAnimatedArtifactLabshipToken::CAnimatedArtifactLabshipToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Animated Artifact"), CardType::_ArtifactCreature,
		CREATURE_TYPE(Null), nID,
		_T(""),
		Power(2), Life(2))
{
	GetCreatureKeyword()->AddFlying(FALSE);
// Used by EOE Synthesizer Labship (an artifact becomes a 2/2 artifact creature with flying until end of turn)
}

//____________________________________________________________________________
//
CConstructPuppetToken::CConstructPuppetToken(CGame* pGame, UINT nID)
	: CTokenCreature(pGame, _T("Construct"), CardType::Creature,
		CREATURE_TYPE(Construct), nID,
		_T(""),
		Power(5), Life(5))
{
// Animation of the artifact or enchantment enchanted by FRA Puppet Crafting (IsAlsoA, while the Aura stays on the battlefield)
}

//____________________________________________________________________________
//
