#pragma once

//____________________________________________________________________________
//
__declspec(dllexport)
counted_ptr<CCard> _cdecl CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID);

__declspec(dllexport) 
counted_ptr<CCard> _cdecl CreateToken(CGame* pGame, LPCTSTR strTokenName, UINT uID);

//____________________________________________________________________________
//
// Add new card class declaractions here

class CAnimatedArtifactAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedArtifactAToken);
};

//____________________________________________________________________________
//
class CAnimatedForestAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedForestAToken);
};

//____________________________________________________________________________
//
class CAnimatedForestBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedForestBToken);
};

//____________________________________________________________________________
//
class CBirdAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBirdAAToken);
};

//____________________________________________________________________________
//
class CBirdABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBirdABToken);
};

//____________________________________________________________________________
//
class CAnimatedGideonJuraToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedGideonJuraToken);
};

//____________________________________________________________________________
//
class CAnimatedGideonChampionOfJusticeToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedGideonChampionOfJusticeToken);
};

//____________________________________________________________________________
//
class CAnimatedLandAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedLandAToken);
};

//____________________________________________________________________________
//
class CAnimatedLandBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedLandBToken);
};

//____________________________________________________________________________
//
class CAnimatedLandCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedLandCToken);
};

//____________________________________________________________________________
//
class CAnimatedSwampToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedSwampToken);
};

//____________________________________________________________________________
//
class CApeAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CApeAAToken);
};

//____________________________________________________________________________
//
class CAngelAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAngelAAToken);
};

//____________________________________________________________________________
//
class CAssemblyWorkerAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAssemblyWorkerAAToken);
};

//____________________________________________________________________________
//
class CAtogAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAtogAAToken);
};

//____________________________________________________________________________
//
class CBeastAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeastAAToken);
};

//____________________________________________________________________________
//
class CBeastABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeastABToken);
};

//____________________________________________________________________________
//
class CBeastACToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeastACToken);
};

//____________________________________________________________________________
//
class CBlinkmothAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBlinkmothAAToken);
};

//____________________________________________________________________________
//
class CBlinkmothABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBlinkmothABToken);
};

//____________________________________________________________________________
//
class CCentaurAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCentaurAAToken);
};

//____________________________________________________________________________
//
class CConstructAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructAAToken);
};

//____________________________________________________________________________
//
class CConstructABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructABToken);
};

//____________________________________________________________________________
//
class CConstructACToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructACToken);
};

//____________________________________________________________________________
//
class CConstructADToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructADToken);
};

//____________________________________________________________________________
//
class CThrullAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CThrullAAToken);
};

//____________________________________________________________________________
//
class CCrabAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCrabAAToken);
};

//____________________________________________________________________________
//
class CHorrorAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHorrorAAToken);
};

//____________________________________________________________________________
//
class CHorrorABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHorrorABToken);
};

//____________________________________________________________________________
//
class CDevilAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDevilAAToken);
};

//____________________________________________________________________________
//
class COozeAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COozeAAToken);	
};

//____________________________________________________________________________
//
class CElementalAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAAToken);
};

//____________________________________________________________________________
//
class CElementalABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalABToken);
};

//____________________________________________________________________________
//
class CElementalACToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalACToken);
};

//____________________________________________________________________________
//
class CElementalADToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalADToken);
};

//____________________________________________________________________________
//
class CElementalAEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAEToken);
};

//____________________________________________________________________________
//
class CElementalAFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAFToken);
};

//____________________________________________________________________________
//
class CElementalAGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAGToken);
};

//____________________________________________________________________________
//
class CElementalAHToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAHToken);
};

//____________________________________________________________________________
//
class CElementalAIToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAIToken);
};

//____________________________________________________________________________
//
class CElementalAJToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAJToken);
};

//____________________________________________________________________________
//
class CElementalAKToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAKToken);
};

//____________________________________________________________________________
//
class CElfAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElfAAToken);
};

//____________________________________________________________________________
//
class CFaerieAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFaerieAAToken);
};

//____________________________________________________________________________
//
class CGiantAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGiantAAToken);
};

//____________________________________________________________________________
//
class CGolemAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGolemAAToken);
};

//____________________________________________________________________________
//
class CGolemABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGolemABToken);
};

//____________________________________________________________________________
//
class CGolemACToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGolemACToken);
};

//____________________________________________________________________________
//
class CGolemADToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGolemADToken);
};

//____________________________________________________________________________
//
class CAnimatedLandDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedLandDToken);
};

//____________________________________________________________________________
//
class CAnimatedLandEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedLandEToken);
};

//____________________________________________________________________________
//
class CAnimatedLandFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedLandFToken);
};

//____________________________________________________________________________
//
class CAnimatedLandGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedLandGToken);
};

//____________________________________________________________________________
//
class CTreefolkAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTreefolkAAToken);
};

//____________________________________________________________________________
//
class CElementalHorrorAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalHorrorAAToken);
};

//____________________________________________________________________________
//
class CElementalALToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalALToken);
};

//____________________________________________________________________________
//
class CTreefolkWarriorAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTreefolkWarriorAAToken);
};

//____________________________________________________________________________
//
class CAnimatedLandHToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedLandHToken);
};

//____________________________________________________________________________
//
class CAnimatedArtifactBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedArtifactBToken);
};

//____________________________________________________________________________
//
class CElementalAMToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAMToken);
};

//____________________________________________________________________________
//
class CInsectAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CInsectAAToken);
};

//____________________________________________________________________________
//
class CInsectMonkAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CInsectMonkAAToken);
};

//____________________________________________________________________________
//
class CJuggernautAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CJuggernautAAToken);
};

//____________________________________________________________________________
//
class CPlantZombieAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPlantZombieAAToken);

	OVERRIDE(void, Move)(CZone* pToZone,
					    const CPlayer* pByPlayer,	// Card moved by this player (NULL if not applicable)
						MoveType moveType,
						CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);
};

//____________________________________________________________________________
//
class CShapeshifterAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CShapeshifterAAToken);
};

//____________________________________________________________________________
//
class CSkeletonAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSkeletonAAToken);
};

//____________________________________________________________________________
//
class CSoldierAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSoldierAAToken);
};

//____________________________________________________________________________
//
class CSoldierABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSoldierABToken);
};

//____________________________________________________________________________
//
class CSpiritAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritAAToken);
};

//____________________________________________________________________________
//
class CSpiritABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritABToken);
};

//____________________________________________________________________________
//
class CSpiritACToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritACToken);
};

//____________________________________________________________________________
//
class CSpiritADToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritADToken);
};

//____________________________________________________________________________
//
class CSpiritAEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritAEToken);
};

//____________________________________________________________________________
//
class CSpiritAFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritAFToken);

protected:
	bool SetTriggerContext(CTriggeredModifyLifeAbility::TriggerContextType& triggerContext, Damage damage) const;
};

//____________________________________________________________________________
//
class CSpiritAGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritAGToken);
};

//____________________________________________________________________________
//
class CSpiritAHToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritAHToken);
};

//____________________________________________________________________________
//
class CTreefolkABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTreefolkABToken);
};

//____________________________________________________________________________
//
class CTreefolkACToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTreefolkACToken);
};

//____________________________________________________________________________
//
class CTurtleAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTurtleAAToken);
};

//____________________________________________________________________________
//
class CWallAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWallAAToken);
};

//____________________________________________________________________________
//
class CWarriorAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWarriorAAToken);
};

//____________________________________________________________________________
//
class CWolfAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWolfAAToken);
};

//____________________________________________________________________________
//
class CConstructAEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructAEToken);
};

//____________________________________________________________________________
//
class CWallABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWallABToken);
};

//____________________________________________________________________________
//
class CConstructAFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructAFToken);
};

//____________________________________________________________________________
//
class CGiantABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGiantABToken);
};

//____________________________________________________________________________
//
class CWarriorABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWarriorABToken);
};

//____________________________________________________________________________
//
class CSpiritAIToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritAIToken);
};

//____________________________________________________________________________
//
class CDragonAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDragonAAToken);
};

//____________________________________________________________________________
//
class CDragonABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDragonABToken);
};

//____________________________________________________________________________
//
class CDragonACToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDragonACToken);
};

//____________________________________________________________________________
//
class CDragonADToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDragonADToken);
};

//____________________________________________________________________________
//
class CDragonAEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDragonAEToken);
};

//____________________________________________________________________________
//
class CElementalANToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalANToken);
};

//____________________________________________________________________________
//
class CElementalAOToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAOToken);
};

//____________________________________________________________________________
//
class CElementalAPToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAPToken);
};

//____________________________________________________________________________
//
class CElementalAQToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAQToken);
};

//____________________________________________________________________________
//
class CAnimatedGideonAllyOfZendikarToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedGideonAllyOfZendikarToken);
};

//____________________________________________________________________________
//
class CElementalARToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalARToken);
};

//____________________________________________________________________________
//
class CElementalASToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalASToken);
};

//____________________________________________________________________________
//
class CElementalATToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalATToken);
};

//____________________________________________________________________________
//

//____________________________________________________________________________
//
class CElementalAUToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAUToken);
};

//____________________________________________________________________________
//
class CAradaraExpressVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAradaraExpressVehicleToken);
};

//____________________________________________________________________________
//
class CBallistaChargerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBallistaChargerVehicleToken);
};

//____________________________________________________________________________
//
class CBomatBazaarBargeVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBomatBazaarBargeVehicleToken);
};

//____________________________________________________________________________
//
class CCultivatorsCaravanVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCultivatorsCaravanVehicleToken);
};

//____________________________________________________________________________
//
class CDemolitionStomperVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDemolitionStomperVehicleToken);
};

//____________________________________________________________________________
//
class CFleetwheelCruiserVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFleetwheelCruiserVehicleToken);
};

//____________________________________________________________________________
//
class COvalchaseDragsterVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COvalchaseDragsterVehicleToken);
};

//____________________________________________________________________________
//
class CRenegadeFreighterVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRenegadeFreighterVehicleToken);
};

//____________________________________________________________________________
//
class CSkySkiffVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSkySkiffVehicleToken);
};

//____________________________________________________________________________
//
class CSkysovereignConsulFlagshipVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSkysovereignConsulFlagshipVehicleToken);
};

//____________________________________________________________________________
//
class CSmugglersCopterVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSmugglersCopterVehicleToken);
};

//____________________________________________________________________________
//
class CAethersphereHarvesterVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAethersphereHarvesterVehicleToken);
};

//____________________________________________________________________________
//
class CConsulateDreadnoughtVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConsulateDreadnoughtVehicleToken);
};

//____________________________________________________________________________
//
class CHeartofKiranVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHeartofKiranVehicleToken);
};

//____________________________________________________________________________
//
class CIrontreadCrusherVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CIrontreadCrusherVehicleToken);
};

//____________________________________________________________________________
//
class CMobileGarrisonVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMobileGarrisonVehicleToken);

protected:
	bool BeforeUntap(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CPeacewalkerColossusVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPeacewalkerColossusVehicleToken);
};

//____________________________________________________________________________
//
class CUntetheredExpressVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CUntetheredExpressVehicleToken);

protected:
	bool BeforeCounter(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CAnimatedGideonOfTheTrialsToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedGideonOfTheTrialsToken);
};

//____________________________________________________________________________
//
class CAnimatedGideonMartialParagonToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedGideonMartialParagonToken);
};

//____________________________________________________________________________
//
class CElementalAVToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAVToken);
};

//____________________________________________________________________________
//
class CSphinxAAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSphinxAAToken);
};

//____________________________________________________________________________
//
class CDuskLegionDreadnoughtVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDuskLegionDreadnoughtVehicleToken);
};

//____________________________________________________________________________
//
class CFellFlagshipVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFellFlagshipVehicleToken);

protected:
	bool BeforeDiscard(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CShadowedCaravelVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CShadowedCaravelVehicleToken);
};

//____________________________________________________________________________
//
class CSleekSchoonerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSleekSchoonerVehicleToken);
};

//____________________________________________________________________________
//
class CElementalAWToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAWToken);
};

//____________________________________________________________________________
//
class CWeatherlightVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWeatherlightVehicleToken);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_HistoricFilter;
};

//____________________________________________________________________________
//
class CElementalAXToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAXToken);
};

//____________________________________________________________________________
//
class CCitizenAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCitizenAToken);
};

//____________________________________________________________________________
//

//____________________________________________________________________________
//
class CAnimatedGideonBlackbladeToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedGideonBlackbladeToken);
};

//____________________________________________________________________________
//
class CAnimatedGideonTheOathswornToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedGideonTheOathswornToken);
};

//____________________________________________________________________________
//
class CDragonAFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDragonAFToken);
};

//____________________________________________________________________________
//
class CElementalAYToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAYToken);
};

//____________________________________________________________________________
//

//____________________________________________________________________________
//
class CMizziumTankVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMizziumTankVehicleToken);
};

//____________________________________________________________________________
//
class CParhelionIIVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CParhelionIIVehicleToken);

protected:
	bool BeforeAngels(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSilentSubmersibleVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSilentSubmersibleVehicleToken);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//

//____________________________________________________________________________
//
class CVituGhaziAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVituGhaziAToken);
};

//____________________________________________________________________________
//
class CElementalAZToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalAZToken);
};

//____________________________________________________________________________
//
class CElkAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElkAToken);
};

//____________________________________________________________________________
//
class CEnchantedCarriageVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEnchantedCarriageVehicleToken);
};

//____________________________________________________________________________
//
class CErebosGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CErebosGodToken);
};

//____________________________________________________________________________
//
class CHeliodGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHeliodGodToken);
};

//____________________________________________________________________________
//
class CNyleaGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CNyleaGodToken);
};

//____________________________________________________________________________
//
class CPurphorosGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPurphorosGodToken);
};

//____________________________________________________________________________
//
class CThassaGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CThassaGodToken);
};

//____________________________________________________________________________
//
class CEpharaGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEpharaGodToken);
};

//____________________________________________________________________________
//
class CKarametraGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKarametraGodToken);
};

//____________________________________________________________________________
//
class CMogisGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMogisGodToken);
};

//____________________________________________________________________________
//
class CPhenaxGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPhenaxGodToken);
};

//____________________________________________________________________________
//
class CXenagosGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CXenagosGodToken);
};

//____________________________________________________________________________
//
class CAthreosGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAthreosGodToken);
};

//____________________________________________________________________________
//
class CIroasGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CIroasGodToken);
};

//____________________________________________________________________________
//
class CKeranosGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKeranosGodToken);
};

//____________________________________________________________________________
//
class CKruphixGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKruphixGodToken);
};

//____________________________________________________________________________
//
class CPharikaGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPharikaGodToken);
};

//____________________________________________________________________________
//
class CThunderingChariotVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CThunderingChariotVehicleToken);
};

//____________________________________________________________________________
//
class CHeliodSCGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHeliodSCGodToken);
};

//____________________________________________________________________________
//
class CNyleaKEGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CNyleaKEGodToken);
};

//____________________________________________________________________________
//
class CElementalBAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalBAToken);
};

//____________________________________________________________________________
//
class CPurphorosBBGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPurphorosBBGodToken);
};

//____________________________________________________________________________
//
class CErebosBHGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CErebosBHGodToken);
};

//____________________________________________________________________________
//
class CThassaDDGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CThassaDDGodToken);
};

//____________________________________________________________________________
//
class CAthreosSVGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAthreosSVGodToken);
};

//____________________________________________________________________________
//
class CKlothysGoDGodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKlothysGoDGodToken);
};

//____________________________________________________________________________
//
class CDinosaurBAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDinosaurBAToken);
};

//____________________________________________________________________________
//
class CElementalBBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalBBToken);
};

//____________________________________________________________________________
//
class CElementalBCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalBCToken);
};

//____________________________________________________________________________
//
class CElementalBDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalBDToken);
};

//____________________________________________________________________________
//
class CShapeshifterABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CShapeshifterABToken);
};

//____________________________________________________________________________
//
class CColossalPlowVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CColossalPlowVehicleToken);

protected:
	bool BeforeMana(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEsikasChariotVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEsikasChariotVehicleToken);

protected:
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFuneralLongboatVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFuneralLongboatVehicleToken);
};

//____________________________________________________________________________
//
class CGildedAssaultCartVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGildedAssaultCartVehicleToken);
};

//____________________________________________________________________________
//
class CRaidersKarveVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRaidersKarveVehicleToken);

protected:
	bool BeforeLand(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheOmenkeelVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTheOmenkeelVehicleToken);
};

//____________________________________________________________________________
//
class CFractalBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFractalBToken);
};

//____________________________________________________________________________
//
class CDragonAFRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDragonAFRToken);
};

//____________________________________________________________________________
//
class CGoblinAFRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGoblinAFRToken);

protected:
	bool BeforeGoblin(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGiantAFRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGiantAFRToken);
};

//____________________________________________________________________________
//
class CBeholderAFRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeholderAFRToken);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHydraAFRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHydraAFRToken);
};

//____________________________________________________________________________
//
class CBahamutAFRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBahamutAFRToken);
};

//____________________________________________________________________________
//
class CAnimatedLandAFRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedLandAFRToken);
};

//____________________________________________________________________________
//
class CConstructAFRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructAFRToken);
};

//____________________________________________________________________________
//
class CShapeshifterAFRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CShapeshifterAFRToken);
};

//____________________________________________________________________________
//
class CAnimatedArtifactAFRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedArtifactAFRToken);
};

//____________________________________________________________________________
//
class CArlinntheMoonsFuryWerewolfToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CArlinntheMoonsFuryWerewolfToken);
};

//____________________________________________________________________________
//
class CStuffedBearBearToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CStuffedBearBearToken);
};

//____________________________________________________________________________
//
class CWolfMIDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWolfMIDToken);
};

//____________________________________________________________________________
//
class CHoneymoonHearseVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHoneymoonHearseVehicleToken);
};

//____________________________________________________________________________
//
class CSanguineStatuetteVampireToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSanguineStatuetteVampireToken);
};

//____________________________________________________________________________
//
class CBloodBatToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBloodBatToken);
};

//____________________________________________________________________________
//
class CAnimatedSarkhantheDragonspeakerToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedSarkhantheDragonspeakerToken);
};

//____________________________________________________________________________
//
class CSpiritAJToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritAJToken);
};

//____________________________________________________________________________
//
class CSpiritAKToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritAKToken);
};

//____________________________________________________________________________
//
class CSpiritALToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritALToken);
};

//____________________________________________________________________________
//
class CCapennaExpressVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCapennaExpressVehicleToken);
};

//____________________________________________________________________________
//
class CGetawayCarVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGetawayCarVehicleToken);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHoardHaulerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHoardHaulerVehicleToken);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeTreasures(CTriggeredAbility<>::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CMysteriousLimousineVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMysteriousLimousineVehicleToken);
};

//____________________________________________________________________________
//
class CGoldenArgosyVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGoldenArgosyVehicleToken);
};

//____________________________________________________________________________
//
class CWeatherlightCompleatedVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWeatherlightCompleatedVehicleToken);
};

//____________________________________________________________________________
//
class CConstructAGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructAGToken);
};

//____________________________________________________________________________
//
class CMeldwebStriderVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMeldwebStriderVehicleToken);
};

//____________________________________________________________________________
//
class CRibskiffVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRibskiffVehicleToken);
};

//____________________________________________________________________________
//
class CPhyrexianEyeAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPhyrexianEyeAToken);
};

//____________________________________________________________________________
//
class CElementalBGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalBGToken);
};

//____________________________________________________________________________
//
class CFlywheelRacerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFlywheelRacerVehicleToken);
};

//____________________________________________________________________________
//
class CMaraudingDreadshipVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMaraudingDreadshipVehicleToken);
};

//____________________________________________________________________________
//
class CElementalBIToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalBIToken);
};

//____________________________________________________________________________
//
class CAetherwingGoldenScaleFlagshipVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAetherwingGoldenScaleFlagshipVehicleToken);
};

//____________________________________________________________________________
//
class CCityLandAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCityLandAToken);
};

//____________________________________________________________________________
//
class CBirdACToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBirdACToken);
};

//____________________________________________________________________________
//
class COxLandToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COxLandToken);
};

//____________________________________________________________________________
//
class CHorrorLandToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHorrorLandToken);
};

//____________________________________________________________________________
//
class CNightmareLandToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CNightmareLandToken);
};

//____________________________________________________________________________
//
class CElementalLandToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalLandToken);
};

//____________________________________________________________________________
//
class CPlantLandToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPlantLandToken);
};

//____________________________________________________________________________
//
class CBirdLandToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBirdLandToken);
};

//____________________________________________________________________________
//
class CLlamaLandToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CLlamaLandToken);
};

//____________________________________________________________________________
//
class CSharkLandToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSharkLandToken);
};

//____________________________________________________________________________
//
class CDinosaurLandToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDinosaurLandToken);
};

//____________________________________________________________________________
//
class CInsectLandToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CInsectLandToken);
};

//____________________________________________________________________________
//
class CElementalCaveToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalCaveToken);
};

//____________________________________________________________________________
//
class CGolemGlyphToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGolemGlyphToken);
};

//____________________________________________________________________________
//
class CBladewheelChariotVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBladewheelChariotVehicleToken);
};

//____________________________________________________________________________
//
class CWatertightGondolaVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWatertightGondolaVehicleToken);
};

//____________________________________________________________________________
//
class CDinosaurSlumberToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDinosaurSlumberToken);
};

//____________________________________________________________________________
//
class CDinosaurRoarToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDinosaurRoarToken);
};

//____________________________________________________________________________
//
class CCareeningMineCartVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCareeningMineCartVehicleToken);
};

//____________________________________________________________________________
//
class CMagmaticGalleonVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMagmaticGalleonVehicleToken);
};

//____________________________________________________________________________
//
class CSubterraneanSchoonerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSubterraneanSchoonerVehicleToken);
};

//____________________________________________________________________________
//
class CTheBelligerentVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTheBelligerentVehicleToken);
};

//____________________________________________________________________________
//
class CFungusMycotyrantToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFungusMycotyrantToken);
};

//____________________________________________________________________________
//
class CGorgonCaseToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGorgonCaseToken);
};

//____________________________________________________________________________
//
class CKyloxsVoltstriderVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKyloxsVoltstriderVehicleToken);
};

//____________________________________________________________________________
//
class CLuxuriousLocomotiveVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CLuxuriousLocomotiveVehicleToken);
};

//____________________________________________________________________________
//
class CMobileHomesteadVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMobileHomesteadVehicleToken);
};

//____________________________________________________________________________
//
class CSpiritHauntingToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritHauntingToken);
};

//____________________________________________________________________________
//
class CTangleTumblerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTangleTumblerVehicleToken);
};

//____________________________________________________________________________
//
class CAnimatedKaitoBaneofNightmaresToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedKaitoBaneofNightmaresToken);
};

//____________________________________________________________________________
//
class CHauntedScreenSpiritToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHauntedScreenSpiritToken);
};

//____________________________________________________________________________
//
class CHedgeShredderVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHedgeShredderVehicleToken);
};

//____________________________________________________________________________
//
class CUnidentifiedHovershipVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CUnidentifiedHovershipVehicleToken);
};

//____________________________________________________________________________
//
class COverlordoftheMistmoorsOverlordToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COverlordoftheMistmoorsOverlordToken);
};

//____________________________________________________________________________
//
class CEnduringInnocenceEnduringToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEnduringInnocenceEnduringToken);
};

//____________________________________________________________________________
//
class COverlordoftheHauntwoodsOverlordToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COverlordoftheHauntwoodsOverlordToken);
};

//____________________________________________________________________________
//
class CEnduringVitalityEnduringToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEnduringVitalityEnduringToken);
};

//____________________________________________________________________________
//
class COverlordoftheBoilerbilgesOverlordToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COverlordoftheBoilerbilgesOverlordToken);
};

//____________________________________________________________________________
//
class CEnduringCourageEnduringToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEnduringCourageEnduringToken);
};

//____________________________________________________________________________
//
class COverlordoftheBalemurkOverlordToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COverlordoftheBalemurkOverlordToken);
};

//____________________________________________________________________________
//
class CEnduringTenacityEnduringToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEnduringTenacityEnduringToken);
};

//____________________________________________________________________________
//
class COverlordoftheFloodpitsOverlordToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COverlordoftheFloodpitsOverlordToken);
};

//____________________________________________________________________________
//
class CEnduringCuriosityEnduringToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEnduringCuriosityEnduringToken);
};

//____________________________________________________________________________
//
class CVehicleAVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVehicleAVehicleToken);
};

//____________________________________________________________________________
//
class CAirResponseUnitVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAirResponseUnitVehicleToken);
};

//____________________________________________________________________________
//
class CApocalypseRunnerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CApocalypseRunnerVehicleToken);
};

//____________________________________________________________________________
//
class CBoommobileVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBoommobileVehicleToken);
};

//____________________________________________________________________________
//
class CBoostedSloopVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBoostedSloopVehicleToken);
};

//____________________________________________________________________________
//
class CBroadcastRamblerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBroadcastRamblerVehicleToken);
};

//____________________________________________________________________________
//
class CBurnerRocketVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBurnerRocketVehicleToken);
};

//____________________________________________________________________________
//
class CCarrionCruiserVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCarrionCruiserVehicleToken);
};

//____________________________________________________________________________
//
class CClamorousIroncladVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CClamorousIroncladVehicleToken);
};

//____________________________________________________________________________
//
class CCloudspireSkycycleVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCloudspireSkycycleVehicleToken);
};

//____________________________________________________________________________
//
class CCryptcallerChariotVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCryptcallerChariotVehicleToken);
};

//____________________________________________________________________________
//
class CDebrisBeetleVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDebrisBeetleVehicleToken);
};

//____________________________________________________________________________
//
class CDemonicJunkerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDemonicJunkerVehicleToken);
};

//____________________________________________________________________________
//
class CDetentionChariotVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDetentionChariotVehicleToken);
};

//____________________________________________________________________________
//
class CEarthrumblerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEarthrumblerVehicleToken);
};

//____________________________________________________________________________
//
class CGastalThrillrollerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGastalThrillrollerVehicleToken);
};

//____________________________________________________________________________
//
class CGuidelightPathmakerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGuidelightPathmakerVehicleToken);
};

//____________________________________________________________________________
//
class CHauntedHellrideVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHauntedHellrideVehicleToken);
};

//____________________________________________________________________________
//
class CHulldrifterVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHulldrifterVehicleToken);
};

//____________________________________________________________________________
//
class CMarshalsPathcruiserVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMarshalsPathcruiserVehicleToken);
};

//____________________________________________________________________________
//
class CMidnightManglerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMidnightManglerVehicleToken);
};

//____________________________________________________________________________
//
class CRangersAetherhiveVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRangersAetherhiveVehicleToken);
};

//____________________________________________________________________________
//
class CRangersRefuelerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRangersRefuelerVehicleToken);
};

//____________________________________________________________________________
//
class CRipclawWranglerVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRipclawWranglerVehicleToken);
};

//____________________________________________________________________________
//
class CRocketeerBoostbuggyVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRocketeerBoostbuggyVehicleToken);
};

//____________________________________________________________________________
//
class CSalvationEngineVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSalvationEngineVehicleToken);
};

//____________________________________________________________________________
//
class CSkyboxFerryVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSkyboxFerryVehicleToken);
};

//____________________________________________________________________________
//
class CSpireMechcycleVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpireMechcycleVehicleToken);
};

//____________________________________________________________________________
//
class CSpotcycleScouterVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpotcycleScouterVehicleToken);
};

//____________________________________________________________________________
//
class CThopterFabricatorVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CThopterFabricatorVehicleToken);
};

//____________________________________________________________________________
//
class CThunderingBroodwagonVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CThunderingBroodwagonVehicleToken);
};

//____________________________________________________________________________
//
class CThunderousVelocipedeVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CThunderousVelocipedeVehicleToken);
};

//____________________________________________________________________________
//
class CValorsFlagshipVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CValorsFlagshipVehicleToken);
};

//____________________________________________________________________________
//
class CVeloheartBikeVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVeloheartBikeVehicleToken);
};

//____________________________________________________________________________
//
class CVoyagerGlidecarVehicleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVoyagerGlidecarVehicleToken);
};

//____________________________________________________________________________
//
class CReverberatingSummonsMonkToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CReverberatingSummonsMonkToken);
};

//____________________________________________________________________________
//
class CRobotTezzeretToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRobotTezzeretToken);
};

//____________________________________________________________________________
//
class CAtmosphericGreenhouseSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAtmosphericGreenhouseSpacecraftToken);
};

//____________________________________________________________________________
//
class CDawnsireSunstarDreadnoughtSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDawnsireSunstarDreadnoughtSpacecraftToken);
};

//____________________________________________________________________________
//
class CDebrisFieldCrusherSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDebrisFieldCrusherSpacecraftToken);
};

//____________________________________________________________________________
//
class CEntropicBattlecruiserSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEntropicBattlecruiserSpacecraftToken);
};

//____________________________________________________________________________
//
class CExtinguisherBattleshipSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CExtinguisherBattleshipSpacecraftToken);
};

//____________________________________________________________________________
//
class CFellGravshipSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFellGravshipSpacecraftToken);
};

//____________________________________________________________________________
//
class CGalvanizingSawshipSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGalvanizingSawshipSpacecraftToken);
};

//____________________________________________________________________________
//
class CInfiniteGuidelineStationSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CInfiniteGuidelineStationSpacecraftToken);
};

//____________________________________________________________________________
//
class CLarvalScoutlanderSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CLarvalScoutlanderSpacecraftToken);
};

//____________________________________________________________________________
//
class CLumenClassFrigateSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CLumenClassFrigateSpacecraftToken);
};

//____________________________________________________________________________
//
class CPinnacleKillShipSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPinnacleKillShipSpacecraftToken);
};

//____________________________________________________________________________
//
class CRescueSkiffSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRescueSkiffSpacecraftToken);
};

//____________________________________________________________________________
//
class CSledgeClassSeedshipSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSledgeClassSeedshipSpacecraftToken);
};

//____________________________________________________________________________
//
class CSpecimenFreighterSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpecimenFreighterSpacecraftToken);
};

//____________________________________________________________________________
//
class CSusurianDirgecraftSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSusurianDirgecraftSpacecraftToken);
};

//____________________________________________________________________________
//
class CSynthesizerLabshipSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSynthesizerLabshipSpacecraftToken);
};

//____________________________________________________________________________
//
class CTheSeriemaSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTheSeriemaSpacecraftToken);
};

//____________________________________________________________________________
//
class CUthrosScanshipSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CUthrosScanshipSpacecraftToken);
};

//____________________________________________________________________________
//
class CWarmakerGunshipSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWarmakerGunshipSpacecraftToken);
};

//____________________________________________________________________________
//
class CWedgelightRammerSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWedgelightRammerSpacecraftToken);
};

//____________________________________________________________________________
//
class CWurmwallSweeperSpacecraftToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWurmwallSweeperSpacecraftToken);
};

//____________________________________________________________________________
//
class CAnimatedArtifactLabshipToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAnimatedArtifactLabshipToken);
};

//____________________________________________________________________________
//
class CConstructPuppetToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructPuppetToken);
};

//____________________________________________________________________________
//
