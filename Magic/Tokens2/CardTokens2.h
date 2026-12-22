#pragma once

//____________________________________________________________________________
//
__declspec(dllexport)
counted_ptr<CCard> _cdecl CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID);

__declspec(dllexport) 
counted_ptr<CCard> _cdecl CreateToken(CGame* pGame, LPCTSTR strTokenName, UINT uID);

//____________________________________________________________________________
//
class CSnakeHToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSnakeHToken);
};

//____________________________________________________________________________
//
class CSphinxAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSphinxAToken);
};

//____________________________________________________________________________
//
class CSpiderDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiderDToken);
};

//____________________________________________________________________________
//
class CHydraAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHydraAToken);
};

//____________________________________________________________________________
//
class CConstructAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructAToken);
};

//____________________________________________________________________________
//
class CWolfKToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWolfKToken);
};

//____________________________________________________________________________
//
class CSquirrelEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSquirrelEToken);
};

//____________________________________________________________________________
//
class CElephantEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElephantEToken);
};

//____________________________________________________________________________
//
class COgreAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COgreAToken);
};

//____________________________________________________________________________
//
class CDemonDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDemonDToken);
};

//____________________________________________________________________________
//
class CSpiritOToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritOToken);
};

//____________________________________________________________________________
//
class CZombiePToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombiePToken);
};

//____________________________________________________________________________
//
class CBirdLToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBirdLToken);
};

//____________________________________________________________________________
//
class CSpiritPToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritPToken);
};

//____________________________________________________________________________
//
class CWarriorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWarriorAToken);
};

//____________________________________________________________________________
//
class CWarriorBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWarriorBToken);
};

//____________________________________________________________________________
//
class CVampireDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVampireDToken);
};

//____________________________________________________________________________
//
class CZombieQToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieQToken);
};

//____________________________________________________________________________
//
class CBearCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBearCToken);
};

//____________________________________________________________________________
//
class CSnakeIToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSnakeIToken);
};

//____________________________________________________________________________
//
class CGoblinNToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGoblinNToken);
};

//____________________________________________________________________________
//
class CSpiritWarriorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritWarriorAToken);
};

//____________________________________________________________________________
//
class CSpiritQToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritQToken);
};

//____________________________________________________________________________
//
class CWarriorCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWarriorCToken);
};

//____________________________________________________________________________
//
class CMonkAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMonkAToken);
};

//____________________________________________________________________________
//
class CCatFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCatFToken);
};

//____________________________________________________________________________
//
class CClericBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CClericBToken);
};

//____________________________________________________________________________
//
class CDragonHToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDragonHToken);
};

//____________________________________________________________________________
//
class CWarriorDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWarriorDToken);
};

//____________________________________________________________________________
//
class CDjinnMonkAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDjinnMonkAToken);
};

//____________________________________________________________________________
//
class CZombieRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieRToken);
};

//____________________________________________________________________________
//
class CZombieHorrorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieHorrorAToken);
};

//____________________________________________________________________________
//
class CGoblinOToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGoblinOToken);
};

//____________________________________________________________________________
//
class CSliverDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSliverDToken);
};

//____________________________________________________________________________
//
class CSoldierRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSoldierRToken);
};

//____________________________________________________________________________
//
class CZombieSToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieSToken);
};

//____________________________________________________________________________
//
class CGoblinPToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGoblinPToken);
};

//____________________________________________________________________________
//
class CBeastOToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeastOToken);
};

//____________________________________________________________________________
//
class CBeastPToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeastPToken);
};

//____________________________________________________________________________
//
class CInsectIToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CInsectIToken);
};

//____________________________________________________________________________
//
class CSpiritRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritRToken);
};

//____________________________________________________________________________
//
class CSquidAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSquidAToken);
};

//____________________________________________________________________________
//
class CDragonIToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDragonIToken);
};

//____________________________________________________________________________
//
class CTreefolkWarriorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTreefolkWarriorAToken);
};

//____________________________________________________________________________
//
class CAshayaTheAwokenWorldToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAshayaTheAwokenWorldToken);
};

//____________________________________________________________________________
//
class CAngelJToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAngelJToken);
};

//____________________________________________________________________________
//
class CKnightEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKnightEToken);
};

//____________________________________________________________________________
//
class CSoldierSToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSoldierSToken);
};

//____________________________________________________________________________
//
class CDemonEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDemonEToken);
};

//____________________________________________________________________________
//
class CZombieTToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieTToken);
};

//____________________________________________________________________________
//
class CGoblinQToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGoblinQToken);
};

//____________________________________________________________________________
//
class CElementalXToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalXToken);
};

//____________________________________________________________________________
//
class CElfWarriorDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElfWarriorDToken);
};

//____________________________________________________________________________
//
class CThopterDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CThopterDToken);
};

//_____________________________________________________________________________
//
class CThopterEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CThopterEToken);
};

//_____________________________________________________________________________
//
class COctopusAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COctopusAToken);
};

//_____________________________________________________________________________
//
class CEldraziScionAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEldraziScionAToken);
};

//____________________________________________________________________________
//
class CEldraziScionBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEldraziScionBToken);
};

//____________________________________________________________________________
//
class CEldraziScionCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEldraziScionCToken);
};

//____________________________________________________________________________
//
class CEldraziAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEldraziAToken);
};

//____________________________________________________________________________
//
class CKnightAllyAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKnightAllyAToken);
};

//____________________________________________________________________________
//
class CKorAllyAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKorAllyAToken);
};

//____________________________________________________________________________
//
class CDragonJToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDragonJToken);
};

//____________________________________________________________________________
//
class CElementalYToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalYToken);
};

//____________________________________________________________________________
//
class CPlantBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPlantBToken);
};

//____________________________________________________________________________
//
class CElementalZToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalZToken);
};

//____________________________________________________________________________
//
class CPlantCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPlantCToken);
};

//____________________________________________________________________________
//
class CElementalZAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalZAToken);
};

//____________________________________________________________________________
//
class CElementalZBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalZBToken);
};

//____________________________________________________________________________
//
class CZombieUToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieUToken);
};

//____________________________________________________________________________
//
class CAngelKToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAngelKToken);
};

//____________________________________________________________________________
//
class CEldraziScionDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEldraziScionDToken);
};

//____________________________________________________________________________
//
class CEldraziScionEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEldraziScionEToken);
};

//____________________________________________________________________________
//
class CEldraziScionFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEldraziScionFToken);
};

class CAwakenedLandToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAwakenedLandToken);
};

//____________________________________________________________________________
//
class CAngelLToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAngelLToken);
};

//____________________________________________________________________________
//
class CHumanSoldierAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHumanSoldierAToken);
};

//____________________________________________________________________________
//
class CSpiritSToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritSToken);
};

//____________________________________________________________________________
//
class CVampireKnightAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVampireKnightAToken);
};

//____________________________________________________________________________
//
class CZombieVToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieVToken);
};

//____________________________________________________________________________
//
class CDevilAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDevilAToken);
};

//____________________________________________________________________________
//
class CInsectJToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CInsectJToken);
};

//____________________________________________________________________________
//
class COozeFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COozeFToken);
};

//____________________________________________________________________________
//
class CWolfLToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWolfLToken);
};

//____________________________________________________________________________
//
class CHumanClericAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHumanClericAToken);
};

//____________________________________________________________________________
//
class CClueAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CClueAToken);
};

//____________________________________________________________________________
//
class CHumanDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHumanDToken);
};

//____________________________________________________________________________
//
class CEldraziHorrorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEldraziHorrorAToken);
};

//____________________________________________________________________________
//
class CSpiderEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiderEToken);
};

//____________________________________________________________________________
//
class CHumanWizardAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHumanWizardAToken);
};

//____________________________________________________________________________
//
class CServoAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CServoAToken);
};

//____________________________________________________________________________
//
class CConstructBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructBToken);
};

//____________________________________________________________________________
//
class CBeastQToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeastQToken);
};

//____________________________________________________________________________
//
class CEtheriumCellToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEtheriumCellToken);
};

//____________________________________________________________________________
//
class CWarriorEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWarriorEToken);
};

//____________________________________________________________________________
//
class CWurmIToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWurmIToken);
};

//____________________________________________________________________________
//
class CBeastRToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeastRToken);
};

//____________________________________________________________________________
//
class CHippoCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHippoCToken);
};

//____________________________________________________________________________
//
class CCatGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCatGToken);
};

//____________________________________________________________________________
//
class CSnakeJToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSnakeJToken);
};

//____________________________________________________________________________
//
class CHorseAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHorseAToken);
};

//____________________________________________________________________________
//
class CInsectKToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CInsectKToken);
};

//____________________________________________________________________________
//
class CTreasureToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTreasureToken);
};

//____________________________________________________________________________
//
class CDinosaurAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDinosaurAToken);
};

//____________________________________________________________________________
//
class CPirateAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPirateAToken);
};

//____________________________________________________________________________
//
class CIllusionCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CIllusionCToken);
};

//____________________________________________________________________________
//
class CVampireEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVampireEToken);
};

//____________________________________________________________________________
//
class CMerfolkAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMerfolkAToken);
};

//____________________________________________________________________________
//
class CElementalZCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalZCToken);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CConstructCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructCToken);
};

//____________________________________________________________________________
//
class CClericCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CClericCToken);
};

//____________________________________________________________________________
//
class CDemonFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDemonFToken);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNightmareHorrorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CNightmareHorrorAToken);
};

//____________________________________________________________________________
//
class CKaroxBladewingToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKaroxBladewingToken);
};

//____________________________________________________________________________
//
class CZombieKnightToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieKnightToken);
};

//____________________________________________________________________________
//
class CAvatarAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAvatarAToken);
};

//____________________________________________________________________________
//
class COxAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COxAToken);
};

//____________________________________________________________________________
//
class CAngelMToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAngelMToken);
};

//____________________________________________________________________________
//
class CSoldierTToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSoldierTToken);
};

//____________________________________________________________________________
//
class CElfKnightAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElfKnightAToken);
};

//____________________________________________________________________________
//
class CBirdIllusionAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBirdIllusionAToken);
};

//____________________________________________________________________________
//
class CInsectLToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CInsectLToken);
};

//____________________________________________________________________________
//
class CBeastSToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeastSToken);
};

//____________________________________________________________________________
//
class CFrogLizardAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFrogLizardAToken);
};

//____________________________________________________________________________
//
class CSphinxBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSphinxBToken);
};

//____________________________________________________________________________
//
class CCentaurEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCentaurEToken);
};

//____________________________________________________________________________
//
class COozeGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COozeGToken);
};

//____________________________________________________________________________
//
class CIllusionDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CIllusionDToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback,
						   &CWhenSelfAttackedBlocked::SetBlockingEventCallback > TriggeredAbility;

	bool SetBlockContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCreatureCard* pCreature1, CCreatureCard* pCreature2, int n1, int n2) const;
	bool BeforeSkipUntap(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CZombieArmyAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieArmyAToken);
};

//____________________________________________________________________________
//
class CWizardAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWizardAToken);
};

//____________________________________________________________________________
//
class CWallCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWallCToken);
};

//____________________________________________________________________________
//
class CAssassinAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAssassinAToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlaneswalkerEventCallback,
						   &CWhenSelfDamageDealt::SetPlaneswalkerEventCallback > TriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlaneswalkerCard* pPlaneswalker, Damage damage) const;
	bool BeforeDestroy(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CSpiritTToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritTToken);
};

//____________________________________________________________________________
//

//____________________________________________________________________________
//
class CSoldierUToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSoldierUToken);
};

//____________________________________________________________________________
//
class CCitizenBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCitizenBToken);
};

//____________________________________________________________________________
//
class CZombieWarriorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieWarriorAToken);
};

//____________________________________________________________________________
//
class CVojaFriendtoElvesToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVojaFriendtoElvesToken);
};

//____________________________________________________________________________
//
class CElementalBirdAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalBirdAToken);
};

//____________________________________________________________________________
//
class CAjanisPridemateToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAjanisPridemateToken);

protected:
	bool SetTriggerContext(CTriggeredModifyCreatureAbility::TriggerContextType& triggerContext,
		const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
};

//____________________________________________________________________________
//
class CGolemFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGolemFToken);
};

//____________________________________________________________________________
//
class CFoodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFoodToken);
};

//____________________________________________________________________________
//
class CGoldToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGoldToken);
};

//____________________________________________________________________________
//
class CBloodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBloodToken);
};

//____________________________________________________________________________
//
class CPowerstoneToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPowerstoneToken);
};

//____________________________________________________________________________
//
class CMapToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMapToken);

protected:
	bool BeforeExplore(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLanderToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CLanderToken);
};

//____________________________________________________________________________
//
class CShardToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CShardToken);
};

//____________________________________________________________________________
//
class CWalkerToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWalkerToken);
};

//____________________________________________________________________________
//
class CDwarfAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDwarfAToken);
};

//____________________________________________________________________________
//
class CWolfMToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWolfMToken);

protected:
	bool BeforeLoyalty(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFaerieAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFaerieAToken);
};

//____________________________________________________________________________
//
class CHumanWarriorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHumanWarriorAToken);
};

//____________________________________________________________________________
//
class CHumanClericBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHumanClericBToken);
};

//____________________________________________________________________________
//
class CHumanRogueAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHumanRogueAToken);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMouseAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMouseAToken);
};

//____________________________________________________________________________
//
class CGiantACToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGiantACToken);
};

//____________________________________________________________________________
//
class CBoarCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBoarCToken);

protected:
	bool BeforeFood(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNightmareAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CNightmareAToken);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKrakenBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKrakenBToken);
};

//____________________________________________________________________________
//
class CWallDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWallDToken);
};

//____________________________________________________________________________
//
class CSatyrAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSatyrAToken);
};

//____________________________________________________________________________
//
class CElementalZDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalZDToken);
};

//____________________________________________________________________________
//
class CPegasusDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPegasusDToken);
};

//____________________________________________________________________________
//
class CReflectionCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CReflectionCToken);
};

//____________________________________________________________________________
//
class CTentacleAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTentacleAToken);
};

//____________________________________________________________________________
//
class CSharkAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSharkAToken);
};

//____________________________________________________________________________
//
class CKrakenCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKrakenCToken);
};

//____________________________________________________________________________
//
class CDinosaurBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDinosaurBToken);
};

//____________________________________________________________________________
//
class CDinosaurBeastAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDinosaurBeastAToken);
};

//____________________________________________________________________________
//
class CCatBirdAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCatBirdAToken);
};

//____________________________________________________________________________
//
class CWeirdAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWeirdAToken);
};

//____________________________________________________________________________
//
class CGoblinWizardAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGoblinWizardAToken);
};

//____________________________________________________________________________
//
class CCatHToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCatHToken);
};

//____________________________________________________________________________
//
class CPirateBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPirateBToken);
};

//____________________________________________________________________________
//
class CConstructEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructEToken);
};

//____________________________________________________________________________
//
class CDogAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDogAToken);
};

//____________________________________________________________________________
//
class CKorWarriorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKorWarriorAToken);
};

//____________________________________________________________________________
//
class CCatBeastAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCatBeastAToken);
};

//____________________________________________________________________________
//
class CAngelWarriorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAngelWarriorAToken);
};

//____________________________________________________________________________
//
class CIllusionEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CIllusionEToken);
};

//____________________________________________________________________________
//
class CCatIToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCatIToken);
};

//____________________________________________________________________________
//
class CGoblinConstructAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGoblinConstructAToken);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHydraBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHydraBToken);
};

//____________________________________________________________________________
//
class CTrollWarriorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTrollWarriorAToken);
};

//____________________________________________________________________________
//
class CHumanWarriorBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHumanWarriorBToken);
};

//____________________________________________________________________________
//
class CShapeshifterBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CShapeshifterBToken);
};

//____________________________________________________________________________
//
class CDemonBerserkerAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDemonBerserkerAToken);
};

//____________________________________________________________________________
//
class CBirdMToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBirdMToken);
};

//____________________________________________________________________________
//
class CBearDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBearDToken);
};

//____________________________________________________________________________
//
class CZombieBerserkerAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieBerserkerAToken);
};

//____________________________________________________________________________
//
class CDwarfBerserkerAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDwarfBerserkerAToken);
};

//____________________________________________________________________________
//
class CGiantWizardAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGiantWizardAToken);
};

//____________________________________________________________________________
//
class CReplicatedRingToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CReplicatedRingToken);
};

//____________________________________________________________________________
//
class CKomasCoilToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKomasCoilToken);
};

//____________________________________________________________________________
//
class CIcyManalithToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CIcyManalithToken);
};

//____________________________________________________________________________
//
class CFractalAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFractalAToken);
};

//____________________________________________________________________________
//
class CElementalBEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalBEToken);
};

//____________________________________________________________________________
//
class CInklingAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CInklingAToken);
};

//____________________________________________________________________________
//
class CSpiritUToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritUToken);
};

//____________________________________________________________________________
//
class CPestAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPestAToken);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAvatarBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAvatarBToken);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};
//____________________________________________________________________________
//
class CSkeletonCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSkeletonCToken);
};

//____________________________________________________________________________
//
class CTheAtropalToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTheAtropalToken);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CDogIllusionAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDogIllusionAToken);
};

//____________________________________________________________________________
//
class CSpiderFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiderFToken);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CVecnaToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVecnaToken);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeZombie(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CIcingdeathFrostTongueToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CIcingdeathFrostTongueToken);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CFaerieDragonAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFaerieDragonAToken);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CGuenhwyvarToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGuenhwyvarToken);
};

//____________________________________________________________________________
//
class CBooToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBooToken);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CTreefolkAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTreefolkAToken);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CZombieWToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieWToken);

protected:
	bool BeforeSchedule(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBirdNToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBirdNToken);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CVampireFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVampireFToken);
};

//____________________________________________________________________________
//
class CInsectMToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CInsectMToken);
};

//____________________________________________________________________________
//
class CBeastTToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeastTToken);
};

//____________________________________________________________________________
//
class CElementalBFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalBFToken);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CZombieXToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieXToken);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CVampireGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVampireGToken);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CSpiritClericAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritClericAToken);
};

//____________________________________________________________________________
//
class CBoarDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBoarDToken);
};

//____________________________________________________________________________
//
class CWolfNToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWolfNToken);
};

//____________________________________________________________________________
//
class CDragonIllusionAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDragonIllusionAToken);
};

//____________________________________________________________________________
//
class CSlugAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSlugAToken);
};

//____________________________________________________________________________
//
class CZombieYToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieYToken);
};

//____________________________________________________________________________
//
class CVampireHToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVampireHToken);
};

//____________________________________________________________________________
//
class CHumanSoldierBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHumanSoldierBToken);

protected:
	bool BeforeTraining(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpiritVToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritVToken);
};

//____________________________________________________________________________
//
class CNinjaAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CNinjaAToken);
};

//____________________________________________________________________________
//
class CSamuraiAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSamuraiAToken);
};

//____________________________________________________________________________
//
class CTamiyosNotebookToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTamiyosNotebookToken);
};

//____________________________________________________________________________
//
class CHumanMonkAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHumanMonkAToken);
};

//____________________________________________________________________________
//
class CGoblinShamanAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGoblinShamanAToken);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpiritWToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritWToken);
};

//____________________________________________________________________________
//
class CRatRogueAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRatRogueAToken);
};

//____________________________________________________________________________
//
class CPilotAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPilotAToken);

protected:
	CCrewerSupport m_Crewer;
};

//____________________________________________________________________________
//
class CConstructFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructFToken);
};

//____________________________________________________________________________
//
class CSpiritXToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritXToken);
};

//____________________________________________________________________________
//
class CSpiritYToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritYToken);
};

//____________________________________________________________________________
//
class CDragonSpiritAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDragonSpiritAToken);
};

//____________________________________________________________________________
//
class CConstructGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructGToken);
};

//____________________________________________________________________________
//
class CKeimiToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKeimiToken);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRhinoWarriorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRhinoWarriorAToken);
};

//____________________________________________________________________________
//
class CCitizenCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCitizenCToken);
};

//____________________________________________________________________________
//
class CFishAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFishAToken);
};

//____________________________________________________________________________
//
class CSpiritZToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritZToken);
};

//____________________________________________________________________________
//
class COgreWarriorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COgreWarriorAToken);
};

//____________________________________________________________________________
//
class CWizardBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWizardBToken);
};

//____________________________________________________________________________
//
class CRogueAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRogueAToken);
};

//____________________________________________________________________________
//
class CMonkBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMonkBToken);
};

//____________________________________________________________________________
//
class CPhyrexianAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPhyrexianAToken);
};

//____________________________________________________________________________
//
class COrnithopterToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COrnithopterToken);
};

//____________________________________________________________________________
//
class CBirdOToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBirdOToken);
};

//____________________________________________________________________________
//
class CElementalZEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalZEToken);
};

//____________________________________________________________________________
//
class CSpiritAMToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritAMToken);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGolemGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGolemGToken);
};

//____________________________________________________________________________
//
class CZombieZToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieZToken);
};

//____________________________________________________________________________
//
class CForestDryadAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CForestDryadAToken);
};

//____________________________________________________________________________
//
class CSoldierACToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSoldierACToken);
};

//____________________________________________________________________________
//
class CConstructHToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CConstructHToken);
};

//____________________________________________________________________________
//
class CRebelAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRebelAToken);
};

//____________________________________________________________________________
//
class CPhyrexianMiteAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPhyrexianMiteAToken);
};

//____________________________________________________________________________
//
class CPhyrexianBeastAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPhyrexianBeastAToken);
};

//____________________________________________________________________________
//
class CDroneAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDroneAToken);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhyrexianHorrorAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPhyrexianHorrorAToken);
};

//____________________________________________________________________________
//
class CSamuraiBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSamuraiBToken);
};

//____________________________________________________________________________
//
class CPhyrexianGoblinAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPhyrexianGoblinAToken);
};

//____________________________________________________________________________
//
class CPhyrexianGolemAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPhyrexianGolemAToken);
};

//____________________________________________________________________________
//
class CPhyrexianHorrorBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPhyrexianHorrorBToken);
};

//____________________________________________________________________________
//
class CTheHollowSentinelToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CTheHollowSentinelToken);
};

//____________________________________________________________________________
//
class CIncubatorToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CIncubatorToken);

public:
	OVERRIDE (CString, GetCardName)(BOOL bIncludeDetails = TRUE) const;

protected:
	BOOL CanTransform(BOOL bIncludeTricks);
	bool BeforeTransform(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKnightFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKnightFToken);
};

//____________________________________________________________________________
//
class CElementalBHToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalBHToken);
};

//____________________________________________________________________________
//
class CKrakenDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CKrakenDToken);
};

//____________________________________________________________________________
//
class CWarriorFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWarriorFToken);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhyrexianHydraAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPhyrexianHydraAToken);
};

//____________________________________________________________________________
//
class CPhyrexianHydraBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPhyrexianHydraBToken);
};

//____________________________________________________________________________
//
class CPhyrexianSaprolingAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPhyrexianSaprolingAToken);
};

//____________________________________________________________________________
//
class CFirstMateRagavanToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFirstMateRagavanToken);
};

//____________________________________________________________________________
//
class CCursedRoleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCursedRoleToken);

protected:
	CChgPwrTghAttrEnchant* m_pEnchant;
};

//____________________________________________________________________________
//
class CMonsterRoleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMonsterRoleToken);

protected:
	CChgPwrTghAttrEnchant* m_pEnchant;
};

//____________________________________________________________________________
//
class CRoyalRoleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRoyalRoleToken);

protected:
	CChgPwrTghAttrEnchant* m_pEnchant;
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CSorcererRoleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSorcererRoleToken);

protected:
	CChgPwrTghAttrEnchant* m_pEnchant;
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWickedRoleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWickedRoleToken);

protected:
	CChgPwrTghAttrEnchant* m_pEnchant;
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYoungHeroRoleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CYoungHeroRoleToken);

protected:
	CChgPwrTghAttrEnchant* m_pEnchant;
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNightmareBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CNightmareBToken);

protected:
	bool SetExileContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nExileTurn;
};

//____________________________________________________________________________
//
class CFaerieBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFaerieBToken);
};

//____________________________________________________________________________
//
class CRatEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRatEToken);
};

//____________________________________________________________________________
//
class CVampireDemonAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVampireDemonAToken);
};

//____________________________________________________________________________
//
class CSkeletonPirateAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSkeletonPirateAToken);
};

//____________________________________________________________________________
//
class CDinosaurCToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDinosaurCToken);
};

//____________________________________________________________________________
//
class CGolemHToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGolemHToken);
};

//____________________________________________________________________________
//
class CGnomeSoldierAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGnomeSoldierAToken);
};

//____________________________________________________________________________
//
class CFungusDinosaurAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFungusDinosaurAToken);
};

//____________________________________________________________________________
//
class CDinosaurDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDinosaurDToken);
};

//____________________________________________________________________________
//
class CFungusAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFungusAToken);
};

//____________________________________________________________________________
//
class CDinosaurEggAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDinosaurEggAToken);
};

//____________________________________________________________________________
//
class CCloakedToken : public CTokenCreature, public CCloakedPermanent
{
	DECLARE_CARD_CSTOR(CCloakedToken);

public:
	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	BOOL CanTurnFaceUp(BOOL bIncludeTricks);
	bool BeforeTurnFaceUp(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CMerfolkBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMerfolkBToken);
};

//____________________________________________________________________________
//
class CSkeletonDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSkeletonDToken);
};

//____________________________________________________________________________
//
class CDetectiveAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDetectiveAToken);
};

//____________________________________________________________________________
//
class CSpiderGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiderGToken);
};

//____________________________________________________________________________
//
class CVojaFenstalkerToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVojaFenstalkerToken);
};

//____________________________________________________________________________
//
class CMercenaryAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMercenaryAToken);
};

//____________________________________________________________________________
//
class COxBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COxBToken);
};

//____________________________________________________________________________
//
class CVarmintAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVarmintAToken);
};

//____________________________________________________________________________
//
class CElementalBJToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElementalBJToken);
};

//____________________________________________________________________________
//
class CSheepAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSheepAToken);
};

//____________________________________________________________________________
//
class CScorpionDragonAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CScorpionDragonAToken);
};

//____________________________________________________________________________
//
class CZombieRogueAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieRogueAToken);
};

//____________________________________________________________________________
//
class CVampireRogueAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVampireRogueAToken);
};

//____________________________________________________________________________
//
class CBeauToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeauToken);
};

//____________________________________________________________________________
//
class CFishBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CFishBToken);
};

//____________________________________________________________________________
//
class COtterAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(COtterAToken);
};

//____________________________________________________________________________
//
class CRabbitAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRabbitAToken);
};

//____________________________________________________________________________
//
class CWallEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWallEToken);
};

//____________________________________________________________________________
//
class CSwordAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSwordAToken);
};

//____________________________________________________________________________
//
class CSnailAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSnailAToken);
};

//____________________________________________________________________________
//
class CCragflameAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCragflameAToken);
};

//____________________________________________________________________________
//
class CManifestedToken : public CTokenCreature, public CCloakedPermanent
{
	DECLARE_CARD_CSTOR(CManifestedToken);

public:
	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	BOOL CanTurnFaceUp(BOOL bIncludeTricks);
	bool BeforeTurnFaceUp(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGlimmerAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGlimmerAToken);
};

//____________________________________________________________________________
//
class CHorrorDToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHorrorDToken);
};

//____________________________________________________________________________
//
class CToyAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CToyAToken);
};

//____________________________________________________________________________
//
class CDemonGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDemonGToken);
};

//____________________________________________________________________________
//
class CSpiritANToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritANToken);
};

//____________________________________________________________________________
//
class CGremlinAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CGremlinAToken);
};

//____________________________________________________________________________
//
class CInsectABToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CInsectABToken);
};

//____________________________________________________________________________
//
class CSpiritAOToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritAOToken);
};

//____________________________________________________________________________
//
class CBeastADToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeastADToken);
};

//____________________________________________________________________________
//
class CSpiderHToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiderHToken);
};

//____________________________________________________________________________
//
class CEverywhereToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CEverywhereToken);
};

//____________________________________________________________________________
//
class CInsectACToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CInsectACToken);
};

//____________________________________________________________________________
//
class CPrimotheIndivisibleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPrimotheIndivisibleToken);
};

//____________________________________________________________________________
//
class CPilotBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CPilotBToken);

protected:
	CCrewerSupport m_Crewer;
};

//____________________________________________________________________________
//
class CVehicleAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CVehicleAToken);

protected:
	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CDinosaurDragonAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDinosaurDragonAToken);
};

//____________________________________________________________________________
//
class CWarriorMobilizeToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWarriorMobilizeToken);
};

//____________________________________________________________________________
//
class CSpiritAPToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritAPToken);
};

//____________________________________________________________________________
//
class CElephantFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CElephantFToken);
};

//____________________________________________________________________________
//
class CSoldierVToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSoldierVToken);
};

//____________________________________________________________________________
//
class CZombieDruidAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CZombieDruidAToken);
};

//____________________________________________________________________________
//
class CSpiritAQToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSpiritAQToken);
};

//____________________________________________________________________________
//
class CWarriorGToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CWarriorGToken);
};

//____________________________________________________________________________
//
class CReliquaryDragonAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CReliquaryDragonAToken);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRobotAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRobotAToken);
};

//____________________________________________________________________________
//
class CDroneBToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CDroneBToken);
};

//____________________________________________________________________________
//
class CMunitionsToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMunitionsToken);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRobotHarrierToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CRobotHarrierToken);
};

//____________________________________________________________________________
//
class CCadetToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CCadetToken);
};

//____________________________________________________________________________
//
class CBeastAEToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CBeastAEToken);
};

//____________________________________________________________________________
//
class CIllusionFToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CIllusionFToken);
};

//____________________________________________________________________________
//
class CJaceFRAToken : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CJaceFRAToken);
};

//____________________________________________________________________________
//
class CHeartwoodToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CHeartwoodToken);
};

//____________________________________________________________________________
//
class CMowuFRAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CMowuFRAToken);
};

//____________________________________________________________________________
//
class CForestTentacleToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CForestTentacleToken);
};

//____________________________________________________________________________
//
class CAngelFRAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CAngelFRAToken);
};

//____________________________________________________________________________
//
class CLeviathanFRAToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CLeviathanFRAToken);
};

//____________________________________________________________________________
//
class CLotusToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CLotusToken);
};

//____________________________________________________________________________
//
class CSculptureTreasureToken : public CTokenCreature
{
	DECLARE_CARD_CSTOR(CSculptureTreasureToken);
};

//____________________________________________________________________________
//
