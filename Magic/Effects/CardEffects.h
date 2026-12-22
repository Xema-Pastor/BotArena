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

class CGruulCharmEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CGruulCharmEffectToken);
};

//____________________________________________________________________________
//
class CVizkopaGuildmageEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CVizkopaGuildmageEffectToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, 
											const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;
	bool BeforeResolveSelection(TriggeredAbility::TriggeredActionType* pAction) const;
};

//____________________________________________________________________________
//
class CInterventionPactEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CInterventionPactEffectToken);

private:
	CCard* CreateTemporaryAbility();
	void PreRemoveAbilityCallback(CCard* pCard, CPlayer* pTriggeredPlayer);
	bool SetTriggerContext(CTriggeredCreateTemporaryAbilityAbility::TriggerContextType& triggerContext, CNode* pToNode) const;

public:
	OVERRIDE(void, Move)(CZone* pToZone,
					     const CPlayer* pByPlayer,
						 MoveType moveType,
					     CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

/*	void OnResolutionCompleted1(const CAbilityAction* pAbilityAction, BOOL bResult);

	ListenerPtr<ResolutionCompletedEventSource::Listener>	m_cpEventListener1;*/
};

//____________________________________________________________________________
//
class CPactofNegationEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CPactofNegationEffectToken);

private:
	CCard* CreateTemporaryAbility();
	void PreRemoveAbilityCallback(CCard* pCard, CPlayer* pTriggeredPlayer);
	bool SetTriggerContext(CTriggeredCreateTemporaryAbilityAbility::TriggerContextType& triggerContext, CNode* pToNode) const;

public:
	OVERRIDE(void, Move)(CZone* pToZone,
					     const CPlayer* pByPlayer,
						 MoveType moveType,
					     CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);
};

//____________________________________________________________________________
//
class CPactOfTheTitanEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CPactOfTheTitanEffectToken);

private:
	CCard* CreateTemporaryAbility();
	void PreRemoveAbilityCallback(CCard* pCard, CPlayer* pTriggeredPlayer);
	bool SetTriggerContext(CTriggeredCreateTemporaryAbilityAbility::TriggerContextType& triggerContext, CNode* pToNode) const;

public:
	OVERRIDE(void, Move)(CZone* pToZone,
					     const CPlayer* pByPlayer,
						 MoveType moveType,
					     CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);
};

//____________________________________________________________________________
//
class CSlaughterPactEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CSlaughterPactEffectToken);

private:
	CCard* CreateTemporaryAbility();
	void PreRemoveAbilityCallback(CCard* pCard, CPlayer* pTriggeredPlayer);
	bool SetTriggerContext(CTriggeredCreateTemporaryAbilityAbility::TriggerContextType& triggerContext, CNode* pToNode) const;

public:
	OVERRIDE(void, Move)(CZone* pToZone,
					     const CPlayer* pByPlayer,
						 MoveType moveType,
					     CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);
};

//____________________________________________________________________________
//
class CSummonersPactEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CSummonersPactEffectToken);

private:
	CCard* CreateTemporaryAbility();
	void PreRemoveAbilityCallback(CCard* pCard, CPlayer* pTriggeredPlayer);
	bool SetTriggerContext(CTriggeredCreateTemporaryAbilityAbility::TriggerContextType& triggerContext, CNode* pToNode) const;

public:
	OVERRIDE(void, Move)(CZone* pToZone,
					     const CPlayer* pByPlayer,
						 MoveType moveType,
					     CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);
};

//____________________________________________________________________________
//
class CVenserTheSojournerEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CVenserTheSojournerEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext,
							CCard* pCard) const;
};

//____________________________________________________________________________
//
class CDomriRadeEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CDomriRadeEmblemToken);
};

//____________________________________________________________________________
//
class CKothOfTheHammerEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CKothOfTheHammerEmblemToken);

protected:
	counted_ptr<CAbility> CreateAbility(CCard* pCard);
};

//____________________________________________________________________________
//
class CSorinLordOfInnistradEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CSorinLordOfInnistradEmblemToken);
};

//____________________________________________________________________________
//
class CTamiyoTheMoonSageEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTamiyoTheMoonSageEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext,
						 CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CLilianaOfTheDarkRealmsEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CLilianaOfTheDarkRealmsEmblemToken);

protected:
	counted_ptr<CAbility> CreateAbility(CCard* pCard);
};

//____________________________________________________________________________
//
class CAlchemistsRefugeEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CAlchemistsRefugeEffectToken);
};

//____________________________________________________________________________
//
class CApproachMyMoltenRealmEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CApproachMyMoltenRealmEffectToken);
};

//____________________________________________________________________________
//
class CArcaneDenialEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CArcaneDenialEffectToken);

protected:
	int_ bPrimed;
	int_ bFired;

	bool SetTriggerContext1(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool SetTriggerContext3(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CBubblingMuckEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CBubblingMuckEffectToken);
};

//____________________________________________________________________________
//
class CChannelEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CChannelEffectToken);
};

//____________________________________________________________________________
//
class CChandraTheFirebrandEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CChandraTheFirebrandEffectToken);

protected:
	int_ bFired;

	bool SetTriggerContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, 
										 CCard* pCard);
};

//____________________________________________________________________________
//
class CDuskmantleGuildmageEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CDuskmantleGuildmageEffectToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard,
							CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;
	bool BeforeResolveSelection(TriggeredAbility::TriggeredActionType* pAction) const;
};

//____________________________________________________________________________
//
class CEnterTheInfiniteEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CEnterTheInfiniteEffectToken);
};

//____________________________________________________________________________
//
class CFalterEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CFalterEffectToken);
};

//____________________________________________________________________________
//
class CFlashOfDefianceEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CFlashOfDefianceEffectToken);
};

//____________________________________________________________________________
//
class CGlimpseofNatureEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CGlimpseofNatureEffectToken);

protected:
	bool SetTriggerContext(CTriggeredDrawCardAbility::TriggerContextType& triggerContext,
							CCard* pCard) const;
};

//____________________________________________________________________________
//
class CHighTideEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CHighTideEffectToken);
};

//____________________________________________________________________________
//
class CJaceArchitectOfThoughtEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CJaceArchitectOfThoughtEffectToken);

private:
	bool SetTriggerContext(CTriggeredModifyCreatureAbility::TriggerContextType& triggerContext,
										 CCreatureCard* pCreature,
										 AttackSubject attacked) const;
};

//____________________________________________________________________________
//
class COnduRisingEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(COnduRisingEffectToken);

private:
	bool SetTriggerContext(CTriggeredModifyCreatureAbility::TriggerContextType& triggerContext,
										 CCreatureCard* pCreature,
										 AttackSubject attacked) const;
};

//____________________________________________________________________________
//
class CGideonAllyOfZendikarEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CGideonAllyOfZendikarEmblemToken);
};

//____________________________________________________________________________
//
class CObNixilisReignitedEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CObNixilisReignitedEmblemToken);

private:
	bool SetTriggerContext(CTriggeredModifyLifeAbility::TriggerContextType& triggerContext,
						   CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
};

//____________________________________________________________________________
//
class CJaceUnravelerOfSecretsEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CJaceUnravelerOfSecretsEmblemToken);

private:
	bool SetTriggerContext(CTriggeredCounterSpellAbility::TriggerContextType& triggerContext, CCard* pCard) const;
};

//____________________________________________________________________________
//
class CArlinnEmbracedByTheMoonEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CArlinnEmbracedByTheMoonEmblemToken);

private:
	counted_ptr<CAbility> CreateDamageAbility(CCard* pCard);
	bool BeforeDamage(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CLilianaTheLastHopeEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CLilianaTheLastHopeEmblemToken);

private:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class COtherworldlyOutburstEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(COtherworldlyOutburstEffectToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
						   CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
	bool SetTriggerContextCleanup(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CChandraTorchOfDefianceEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CChandraTorchOfDefianceEmblemToken);

private:
	bool SetTriggerContext(CTriggeredModifyLifeAbility::TriggerContextType& triggerContext, CCard* pCard) const;
};

//____________________________________________________________________________
//
class CDovinBaanEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CDovinBaanEmblemToken);
};

//____________________________________________________________________________
//
class CNissaVitalForceEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CNissaVitalForceEmblemToken);

private:
	bool SetTriggerContext(CTriggeredDrawCardAbility::TriggerContextType& triggerContext,
						   CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CLatNamsLegacyEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CLatNamsLegacyEffectToken);

protected:
	int_ bPrimed;
	int_ bFired;

	typedef
		TTriggeredAbility< CTriggeredModifyCardAbility, CWhenSpellCastAny > TriggeredAbility;

	bool SetTriggerContext1(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool SetTriggerContext3(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CPraetorsCounselEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CPraetorsCounselEffectToken);
};

//____________________________________________________________________________
//
class CQuickenEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CQuickenEffectToken);

protected:
	bool SetTriggerContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext,
							CCard* pCard) const;
};

//____________________________________________________________________________
//
class CRuthlessInvasionEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CRuthlessInvasionEffectToken);
};

//____________________________________________________________________________
//
class CScoutsWarningEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CScoutsWarningEffectToken);

protected:
	bool SetTriggerContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext,
							CCard* pCard) const;
};

//____________________________________________________________________________
//
class CSlowtripEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CSlowtripEffectToken);

protected:
	int_ bPrimed;
	int_ bFired;

	bool SetTriggerContext1(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool SetTriggerContext2(CTriggeredDrawCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
	bool SetTriggerContext3(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CThePiecesAreComingTogetherEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CThePiecesAreComingTogetherEffectToken);
};

//____________________________________________________________________________
//
class CYourPunyMindsCannotFathomEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CYourPunyMindsCannotFathomEffectToken);
};

//____________________________________________________________________________
//
class CWindingCanyonsEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CWindingCanyonsEffectToken);
};

//____________________________________________________________________________
//
class CHazezonTamarEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CHazezonTamarEffectToken);

protected:
	int_ bFired;

	typedef
		TTriggeredAbility< CTriggeredCreateTokenAbility, CWhenNodeChanged > TriggeredAbility;

	bool SetTriggerContext1(CTriggeredCreateTokenAbility::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(TriggeredAbility::TriggeredActionType* pAction);
	bool SetTriggerContext2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CMoonmistEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CMoonmistEffectToken);
};

//____________________________________________________________________________
//
class CEtherswornShieldmageEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CEtherswornShieldmageEffectToken);
};

//____________________________________________________________________________
//
class CArchangelOfStrifeWarEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CArchangelOfStrifeWarEffectToken);
};

//____________________________________________________________________________
//
class CArchangelOfStrifePeaceEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CArchangelOfStrifePeaceEffectToken);
};

//____________________________________________________________________________
//
/*
class CChancellorOfTheAnnexEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CChancellorOfTheAnnexEffectToken);

protected:
	std::vector<int> bFired;
	BOOL_ bPristine;

	bool SetTriggerContext1(CTriggeredAllCounterSpellAbility::TriggerContextType& triggerContext, CCard* pCard);
											
	bool SetTriggerContext2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};
*/
//____________________________________________________________________________
//
/*
class CADisplayOfMyDarkPowerEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CADisplayOfMyDarkPowerEffectToken);

private:
	typedef
		TTriggeredAbility< CTriggeredSpecialProdManaAbility, CWhenTappedForMana > TriggeredAbility;
	bool SetTriggerContext(CTriggeredSpecialProdManaAbility::TriggerContextType& triggerContext,
							const CManaProductionAbilityAction* pManaAction) const;
	TriggeredAbility* m_pTriggeredAbility;

	typedef
		TTriggeredAbility< CTriggeredModifyCardAbility, CWhenTappedForMana > TriggeredAbility1;
	bool SetTriggerContext1(CTriggeredModifyCardAbility::TriggerContextType& triggerContext,
							const CManaProductionAbilityAction* pManaAction) const;
	TriggeredAbility1* m_pTriggeredAbility1;
};
*/
//____________________________________________________________________________
//
class CEndOfCombatBounceEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndOfCombatBounceEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CEndOfCombatDestroyEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndOfCombatDestroyEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CAcidicDaggerEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CAcidicDaggerEffectToken);

protected:
	bool SetTriggerContext1(CTriggeredMoveCardAbility::TriggerContextType& triggerContext,
										  CCard* pCard, CCreatureCard* pToCreature, Damage pDamage);
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CBerserkEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CBerserkEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CZombieBoaWhiteEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CZombieBoaWhiteEffectToken);

protected:
	bool SetTriggerContext1(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, 
											CCreatureCard* pCreature, CCreatureCard* pCreature2) const;
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CZombieBoaBlueEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CZombieBoaBlueEffectToken);

protected:
	bool SetTriggerContext1(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, 
											CCreatureCard* pCreature, CCreatureCard* pCreature2) const;
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CZombieBoaBlackEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CZombieBoaBlackEffectToken);

protected:
	bool SetTriggerContext1(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, 
											CCreatureCard* pCreature, CCreatureCard* pCreature2) const;
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CZombieBoaRedEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CZombieBoaRedEffectToken);

protected:
	bool SetTriggerContext1(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, 
											CCreatureCard* pCreature, CCreatureCard* pCreature2) const;
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CZombieBoaGreenEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CZombieBoaGreenEffectToken);

protected:
	bool SetTriggerContext1(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, 
											CCreatureCard* pCreature, CCreatureCard* pCreature2) const;
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CAdarkarValkyrieEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CAdarkarValkyrieEffectToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(TriggeredAbility::TriggeredActionType* pAction) const;
};

//____________________________________________________________________________
//
class CGracefulReprieveEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CGracefulReprieveEffectToken);

protected:
	bool SetTriggerContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CInitiateOfBloodEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CInitiateOfBloodEffectToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CReincarnationEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CReincarnationEffectToken);

protected:
	CSelectionSupport m_CardSelection;
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolveSelection(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CSandalsOfAbdallahEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CSandalsOfAbdallahEffectToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CSkeletonizeEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CSkeletonizeEffectToken);

protected:
	CCountedCardContainer_ pDamagedCreatures;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
										  CCard* pCard, CCreatureCard* pToCreature, Damage pDamage);
	bool SetTriggerContextAux2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CVirulentWoundEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CVirulentWoundEffectToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolveSelection(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CGenericContainerExileToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CGenericContainerExileToken);

protected:
	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CEndStepReturnFromExileEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndStepReturnFromExileEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CEndStepSacrificeEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndStepSacrificeEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CEndStepBounceEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndStepBounceEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CEndStepDestroyEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndStepDestroyEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CEndStepExileEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndStepExileEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CBloodlordOfVaasgothEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CBloodlordOfVaasgothEffectToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CBroodOfCockroachesEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CBroodOfCockroachesEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CEndStepSureSacrificeEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndStepSureSacrificeEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CFalseMemoriesEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CFalseMemoriesEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CFlickerformEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CFlickerformEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CGiantCaterpillarPupaToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CGiantCaterpillarPupaToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CGoblinKitesEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CGoblinKitesEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction);

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);

	CSelectionSupport m_FlipSelection;
	void OnFlipSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
};

//____________________________________________________________________________
//
class CGraveBetrayalEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CGraveBetrayalEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CIdeasUnboundEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CIdeasUnboundEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CIgnorantBlissEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CIgnorantBlissEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CEndStepReanimateEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndStepReanimateEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CTatsumasaTheDragonsFangEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CTatsumasaTheDragonsFangEffectToken);

protected:
	bool SetTriggerContext1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CLoyalCatharEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CLoyalCatharEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CEndStepDestroyPacifistsEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndStepDestroyPacifistsEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CMaddeningImpEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CMaddeningImpEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CShireiShizosCaretakerEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CShireiShizosCaretakerEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext1(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction);
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContext3(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);

	CSelectionSupport m_Selection;
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
};

//____________________________________________________________________________
//
class CShichifukujinDragonEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CShichifukujinDragonEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CSirensCallEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CSirensCallEffectToken);

protected:
	BOOL_ bFired;

	CPlayer* pPlayer;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);

	bool SetTriggerContextS(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CMemoryJarEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CMemoryJarEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CMagusOfTheJarEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CMagusOfTheJarEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CEndStepRaiseEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndStepRaiseEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CMystifyingMazeEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CMystifyingMazeEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CNecropotenceEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CNecropotenceEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class COtherworldlyJourneyEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(COtherworldlyJourneyEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CProteanHydraEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CProteanHydraEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CPureIntentionsEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CPureIntentionsEffectToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard,
							CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolveSelection(TriggeredAbility::TriggeredActionType* pAction) const;
};

//____________________________________________________________________________
//
class CRainbowValeEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CRainbowValeEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction);

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);

	CSelectionSupport m_OpponentSelection;
	void OnOpponentSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
};

//____________________________________________________________________________
//
class CRukhEggEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CRukhEggEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CSandGolemEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CSandGolemEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CSeraphFirstEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CSeraphFirstEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext1(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContext3(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CSeraphSecondEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CSeraphSecondEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CShiftyDoppelgangerEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CShiftyDoppelgangerEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext1(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContext3(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CSpinalEmbraceEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CSpinalEmbraceEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CTransluminantEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTransluminantEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CBattleCryEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CBattleCryEffectToken);

protected:
	bool SetTriggerContext(CTriggeredModifyCreatureAbility::TriggerContextType& triggerContext,
							CCreatureCard* pCreature) const;
};

//____________________________________________________________________________
//
class CHeartWolfEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CHeartWolfEffectToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CKjeldoranEliteGuardEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CKjeldoranEliteGuardEffectToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CKjeldoranGuardEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CKjeldoranGuardEffectToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CPhantasmalMountEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CPhantasmalMountEffectToken);

protected:
	bool SetTriggerContext1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution1(CAbilityAction* pAction) const;

	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution2(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CSaffiEriksdotterEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CSaffiEriksdotterEffectToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(TriggeredAbility::TriggeredActionType* pAction) const;
};

//____________________________________________________________________________
//
class CWarBargeEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CWarBargeEffectToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CBasaltGolemEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CBasaltGolemEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CEndOfCombatRemovePlusCounterEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndOfCombatRemovePlusCounterEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CContemptEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CContemptEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CEndOfCombatSacrificeEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndOfCombatSacrificeEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CRuneswordEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CRuneswordEffectToken);

protected:
	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
										  CCard* pCard, CCreatureCard* pToCreature, Damage pDamage);
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CDwarvenSeaClanEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CDwarvenSeaClanEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CFickleEfreetEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CFickleEfreetEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction);

	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	void OpponentSelection(CPlayer* pSelectionPlayer);

	CSelectionSupport m_FlipSelection;
	void OnFlipSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	CSelectionSupport m_OpponentSelection;
	void OnOpponentSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
};

//____________________________________________________________________________
//
class CFrostwebSpiderEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CFrostwebSpiderEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CEndOfCombatExileEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndOfCombatExileEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CGlyphOfLifeEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CGlyphOfLifeEffectToken);

protected:
	bool SetTriggerContext1(CTriggeredModifyLifeAbility::TriggerContextType& triggerContext,
										  CCard* pCard, CCreatureCard* pToCreature, Damage pDamage);
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CEndOfCombatTopOfLibraryEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CEndOfCombatTopOfLibraryEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CSawtoothOgreEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CSawtoothOgreEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CCoffinQueenEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CCoffinQueenEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContext2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, Orientation pFromOrientation, Orientation pToOrientation);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CBeckEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CBeckEffectToken);

protected:
	bool SetTriggerContext(CTriggeredDrawCardAbility::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CVanishIntoMemoryEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CVanishIntoMemoryEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CLegionsInitiativeEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CLegionsInitiativeEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CAweForTheGuildsEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CAweForTheGuildsEffectToken);
};

//____________________________________________________________________________
//
class CManaDrainEffectToken : public CNumberEffectCard
{
	DECLARE_CARD_CSTOR(CManaDrainEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CPlasmCaptureEffectToken : public CNumberEffectCard
{
	DECLARE_CARD_CSTOR(CPlasmCaptureEffectToken);

protected:
	BOOL_ bFired;
	int Remaining;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction);

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);

	void OnNumberSelectedW(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void OnNumberSelectedU(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void OnNumberSelectedB(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void OnNumberSelectedR(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	CSelectionSupport m_NumberSelectionW;
	CSelectionSupport m_NumberSelectionU;
	CSelectionSupport m_NumberSelectionB;
	CSelectionSupport m_NumberSelectionR;
};

//____________________________________________________________________________
//
class CScatteringStrokeEffectToken : public CNumberEffectCard
{
	DECLARE_CARD_CSTOR(CScatteringStrokeEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction);

	bool SetTriggerContextAux(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);

	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSavageSummoningFirstEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CSavageSummoningFirstEffectToken);

protected:
	bool SetTriggerContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext,
							CCard* pCard) const;
};

//____________________________________________________________________________
//
class CSavageSummoningSecondEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CSavageSummoningSecondEffectToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CInsistEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CInsistEffectToken);

protected:
	bool SetTriggerContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext,
							CCard* pCard) const;
};

//____________________________________________________________________________
//
class COvermasterEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(COvermasterEffectToken);

protected:
	bool SetTriggerContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext,
							CCard* pCard) const;
};

//____________________________________________________________________________
//
class CGoblinDiplomatsEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CGoblinDiplomatsEffectToken);
};

//____________________________________________________________________________
//
class CGenericContainerBattlefieldToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CGenericContainerBattlefieldToken);

protected:
	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CSeismicStompEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CSeismicStompEffectToken);
};

//____________________________________________________________________________
//
class CStoneshockGiantEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CStoneshockGiantEffectToken);
};

//____________________________________________________________________________
//
class CElspethSunsChampionEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CElspethSunsChampionEmblemToken);
};

//____________________________________________________________________________
//
class CBidentOfThassaEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CBidentOfThassaEffectToken);
};

//____________________________________________________________________________
//
class CGiftOfImmortalityEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CGiftOfImmortalityEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux3(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CRescueFromTheUnderworldEffectToken : public CDoubleContainerEffectCard
{
	DECLARE_CARD_CSTOR(CRescueFromTheUnderworldEffectToken);

protected:
	BOOL_ bFired;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;

	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredAbility<>::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux3(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CTimeToFeedEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CTimeToFeedEffectToken);

protected:
	bool SetTriggerContext(CTriggeredModifyLifeAbility::TriggerContextType& triggerContext,
											CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
};

//____________________________________________________________________________
//
class CTemurCharmEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTemurCharmEffectToken);
};

//____________________________________________________________________________
//
class CSearingBloodEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CSearingBloodEffectToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
						   CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolveSelection(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CBurnAwayEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CBurnAwayEffectToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
						   CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeResolveSelection(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CUpkeepStepReanimateEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CUpkeepStepReanimateEffectToken);

protected:
	BOOL_ bFired;
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeResolution(CAbilityAction* pAction) const;
	bool SetTriggerContextAux1(CTriggeredAbility<>::TriggerContextType& triggerContext,
							   CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTriggerContextAux2(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CTezzeretTheSchemerEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTezzeretTheSchemerEmblemToken);

private:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CHuatliRadiantChampionEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CHuatliRadiantChampionEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredDrawCardAbility::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CVraskaSchemingGorgonEffectToken : public CContainerEffectCard
{
	DECLARE_CARD_CSTOR(CVraskaSchemingGorgonEffectToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage);
	bool BeforeLose(TriggeredAbility::TriggeredActionType* pAction);
	bool SetTriggerContextCleanup(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CTeferiHeroOfDominariaEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTeferiHeroOfDominariaEffectToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode);
	bool BeforeUntap(CAbilityAction* pAction);
	void OnLandsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_LandSelection;
};

//____________________________________________________________________________
//
class CTeferiHeroOfDominariaEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTeferiHeroOfDominariaEmblemToken);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAjaniAdversaryOfTyrantsEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CAjaniAdversaryOfTyrantsEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTezzeretArtificeMasterEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTezzeretArtificeMasterEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CVivienReidEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CVivienReidEmblemToken);
};

//____________________________________________________________________________
//
class CRalIzzetViceroyEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CRalIzzetViceroyEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVraskaGolgariQueenEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CVraskaGolgariQueenEmblemToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealtAny,
						   CWhenDamageDealtAny::PlayerEventCallback,
						   &CWhenDamageDealtAny::SetPlayerEventCallback > TriggeredAbility;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeLose(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CDomriChaosBringerEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CDomriChaosBringerEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//

//____________________________________________________________________________
//
class CNissaWhoShakesTheWorldEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CNissaWhoShakesTheWorldEmblemToken);
};

//____________________________________________________________________________
//
class CChandraAwakenedInfernoEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CChandraAwakenedInfernoEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGarrukCursedHuntsmanEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CGarrukCursedHuntsmanEmblemToken);
};

//____________________________________________________________________________
//
class CNarsetOfTheAncientWayEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CNarsetOfTheAncientWayEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBasriKetEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CBasriKetEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBasriKetEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CBasriKetEffectToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlockedAny,
						   CWhenAttackedBlockedAny::PlayerEventCallback,
						   &CWhenAttackedBlockedAny::SetAttackingEventCallback > AttackAbility;

	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeResolution(AttackAbility::TriggeredActionType* pAction);
	bool SetCleanupContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CBasriDevotedPaladinEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CBasriDevotedPaladinEffectToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlockedAny,
						   CWhenAttackedBlockedAny::PlayerEventCallback,
						   &CWhenAttackedBlockedAny::SetAttackingEventCallback > AttackAbility;

	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeResolution(AttackAbility::TriggeredActionType* pAction);
	bool SetCleanupContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, CNode* pToNode);
};

//____________________________________________________________________________
//
class CGarrukUnleashedEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CGarrukUnleashedEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CLilianaWakerOfTheDeadEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CLilianaWakerOfTheDeadEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTyvarKellEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTyvarKellEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLukkaWaywardBonderEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CLukkaWaywardBonderEmblemToken);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRowanScholarOfSparksEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CRowanScholarOfSparksEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard);
};

//____________________________________________________________________________
//
class CLostMineofPhandelverToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CLostMineofPhandelverToken);

protected:
	bool BeforeCaveEntrance(CAbilityAction* pAction);
	bool BeforeGoblinLair(CAbilityAction* pAction);
	bool BeforeMineTunnels(CAbilityAction* pAction);
	bool BeforeStoreroom(CAbilityAction* pAction);
	bool BeforeDarkPool(CAbilityAction* pAction);
	bool BeforeFungiCavern(CAbilityAction* pAction);
	bool BeforeTempleOfDumathoin(CAbilityAction* pAction);

	CDungeonSupport m_Dungeon;
};

//____________________________________________________________________________
//
class CDungeonoftheMadMageToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CDungeonoftheMadMageToken);

protected:
	bool BeforeYawningPortal(CAbilityAction* pAction);
	bool BeforeDungeonLevel(CAbilityAction* pAction);
	bool BeforeGoblinBazaar(CAbilityAction* pAction);
	bool BeforeTwistedCaverns(CAbilityAction* pAction);
	bool BeforeLostLevel(CAbilityAction* pAction);
	bool BeforeRunestoneCaverns(CAbilityAction* pAction);
	bool BeforeMuiralsGraveyard(CAbilityAction* pAction);
	bool BeforeDeepMines(CAbilityAction* pAction);
	bool BeforeMadWizardsLair(CAbilityAction* pAction);

	CDungeonSupport m_Dungeon;
};

//____________________________________________________________________________
//
class CTombofAnnihilationToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTombofAnnihilationToken);

protected:
	enum
	{
		SELECTION_DISCARD_OR_LIFE = 1,
		SELECTION_SACRIFICE_OR_LIFE,
		SELECTION_DISCARD,
		SELECTION_SACRIFICE
	};

	bool BeforeTrappedEntry(CAbilityAction* pAction);
	bool BeforeVeilsOfFear(CAbilityAction* pAction);
	bool BeforeSandfallCell(CAbilityAction* pAction);
	bool BeforeOubliette(CAbilityAction* pAction);
	bool BeforeCradleOfTheDeathGod(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CDungeonSupport m_Dungeon;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
// "You've completed at least N differently named dungeons" (Ellywick Tumblestrum Emblem)
struct CompletedDungeonsComparer : public CardComparer
{
	CompletedDungeonsComparer(int nCount) : m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return pCard->GetController() && CDungeonSupport::CountDifferentCompletedDungeons(pCard->GetController()) >= m_nCount;
	}

	virtual CompletedDungeonsComparer* Clone() const
	{
		return new CompletedDungeonsComparer(m_nCount);
	}

	int m_nCount;
};

//____________________________________________________________________________
//
class CEllywickTumblestrumEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CEllywickTumblestrumEmblemToken);
};

//____________________________________________________________________________
//
class CLolthSpiderQueenEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CLolthSpiderQueenEmblemToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealtAny,
						   CWhenDamageDealtAny::PlayerEventCallback,
						   &CWhenDamageDealtAny::SetPlayerEventCallback > TriggeredAbility;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeLoseLife(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CMordenkainenEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CMordenkainenEmblemToken);
};

//____________________________________________________________________________
//
class CZarielArchdukeofAvernusEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CZarielArchdukeofAvernusEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeUntap(CAbilityAction* pAction);

	mutable int m_nLastTurn;	// the turn of the last trigger (only the first combat phase)
};

//____________________________________________________________________________
//
class CArlinnthePacksHopeEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CArlinnthePacksHopeEffectToken);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CTeferiWhoSlowstheSunsetEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTeferiWhoSlowstheSunsetEmblemToken);

protected:
	bool SetUntapContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWrennandSevenEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CWrennandSevenEmblemToken);
};

//____________________________________________________________________________
//
class CChandraDressedtoKillEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CChandraDressedtoKillEmblemToken);

protected:
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCastAny > TriggeredAbility;

	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSarkhantheDragonspeakerEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CSarkhantheDragonspeakerEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSorinSolemnVisitorEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CSorinSolemnVisitorEmblemToken);

protected:
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKaitoShizukiEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CKaitoShizukiEmblemToken);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealtAny,
						   CWhenDamageDealtAny::PlayerEventCallback,
						   &CWhenDamageDealtAny::SetPlayerEventCallback > TriggeredAbility;

	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CTezzeretBetrayerofFleshEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTezzeretBetrayerofFleshEmblemToken);

protected:
	bool SetTapContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, Orientation fromOrientation, Orientation toOrientation) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAjaniSleeperAgentEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CAjaniSleeperAgentEmblemToken);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforePoison(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJayaFieryNegotiatorEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CJayaFieryNegotiatorEmblemToken);

protected:
	bool SetCopyContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard);
};

//____________________________________________________________________________
//
class CKarnLivingLegacyEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CKarnLivingLegacyEmblemToken);

protected:
	CCardFilter m_ArtifactFilter;
};

//____________________________________________________________________________
//
class CSaheeliFiligreeMasterEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CSaheeliFiligreeMasterEmblemToken);
};

//____________________________________________________________________________
//
class CKothFireofResistanceEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CKothFireofResistanceEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTeferiAkosaofZhalfirEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTeferiAkosaofZhalfirEmblemToken);
};

//____________________________________________________________________________
//
class CWrennandRealmbreakerEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CWrennandRealmbreakerEmblemToken);

protected:
	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CKaitoBaneofNightmaresEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CKaitoBaneofNightmaresEmblemToken);
};

//____________________________________________________________________________
//
class CChandraSparkHunterEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CChandraSparkHunterEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTezzeretCruelCaptainEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CTezzeretCruelCaptainEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAjaniResoluteEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CAjaniResoluteEmblemToken);
};

//____________________________________________________________________________
//
class CChandraChillofComplianceEmblemToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CChandraChillofComplianceEmblemToken);

protected:
	bool SetTriggerContext(CTriggeredDrawCardAbility::TriggerContextType& triggerContext, CCard* pCard) const;
};

//____________________________________________________________________________
//
class CGarrukCurseBreakerEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CGarrukCurseBreakerEffectToken);

protected:
	bool SetTriggerContext(CTriggeredModifyCreatureAbility::TriggerContextType& triggerContext,
		CCreatureCard* pCreature, AttackSubject attacked) const;
};

//____________________________________________________________________________
//
class CJaceRealitySculptorEffectToken : public CEffectCard
{
	DECLARE_CARD_CSTOR(CJaceRealitySculptorEffectToken);

protected:
	bool SetTriggerContext(CTriggeredModifyCreatureAbility::TriggerContextType& triggerContext,
		CCreatureCard* pCreature, AttackSubject attacked) const;
};

//____________________________________________________________________________
//
