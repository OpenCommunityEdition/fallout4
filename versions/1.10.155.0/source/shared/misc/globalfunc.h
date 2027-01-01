#pragma once
#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "gamebryo/gamebryoenums.h"
#include "bscore/bsscraparray.h"
#endif
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#endif

class BSFadeNode;
class BSShaderProperty;
class NiAVObject;
class NiBound;
class NiCamera;
class NiColorA;
class NiNode;
class NiObjectNET;
class NiTimeController;
class TESForm;
class TESObjectCELL;
class TESWorldSpace;
class bhkNPCollisionObject;
namespace bhkWorldNS { struct ObjectRecData; }

void FillUserNameGlobal(char *apUserName);
int GetHighestPriority(NiAVObject *apRoot, NiAVObject *apObj);
bool RemoveScabbard(NiNode *apNode);
void RunOnPreDisplayOnAllControllers(NiObjectNET *apObj);
bool RemoveEditorMarkers(NiNode *apNode);
bool NodeInFrustum(NiAVObject *apObject, NiCamera *apCamera);
bool BoundInFrustum(const NiBound &aBound, NiCamera *apCamera);
bool PointInFrustum(NiPoint3 aTestLocation, NiCamera *apCamera, float afDistance);
float FindTimeForNoteKey(NiAVObject *pObject, const char *pcSequenceName, const char *pcKeyName);
void TintScenegraph(NiAVObject *apRoot, const NiColorA &arColor);
void UnTintScenegraph(NiAVObject *apRoot);
bool GetTintColor(NiAVObject *apRoot, NiColorA &arColor);
void GetCollisionObjectIndex(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
int GetCollisionObjectIndexInSceneGraph(NiAVObject *apRoot, bhkNPCollisionObject *apCollision, bool abIgnoreWeaponBone, bool abIgnoreFadeNodes, bool abIgnoreArrows);
void GetCollisionObjectByIndex(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
bhkNPCollisionObject *GetCollisionObjectByIndexInSceneGraph(NiAVObject *apRoot, int aiIndex, bool abIgnoreWeaponBone, bool abIgnoreFadeNodes, bool abIgnoreArrows);
int GetObjectCountInSceneGraph(NiAVObject *apRoot, bool abIgnoreDecals, bool abIgnoreSkinnedDecals);
bool RecurseAndGetObjectIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, int &ariIndex, bool abIgnoreDecals, bool abIgnoreSkinnedDecals);
int GetObjectIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, bool abIgnoreDecals, bool abIgnoreSkinnedDecals);
NiAVObject *RecurseAndGetObjectByIndexInSceneGraph(NiAVObject *apRoot, int &ariIndex, bool abIgnoreDecals, bool abIgnoreSkinnedDecals);
NiAVObject *GetObjectByIndexInSceneGraph(NiAVObject *apRoot, int aiIndex, bool abIgnoreDecals, bool abIgnoreSkinnedDecals);
int GetGeometryCountInSceneGraph(NiAVObject *apRoot, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals);
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, int &ariIndex, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals);
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *apRoot, BSShaderProperty *apShaderProperty, int &ariIndex, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals);
int GetGeometryIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals);
int GetGeometryIndexInSceneGraph(NiAVObject *apRoot, BSShaderProperty *apShaderProperty, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals);
NiAVObject *RecurseAndGetGeometryByIndexInSceneGraph(NiAVObject *apRoot, int &ariIndex, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals);
NiAVObject *GetGeometryByIndexInSceneGraph(NiAVObject *apRoot, int aiIndex, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals);
NiTimeController *FindFirstNiTimeControllerRecurse(NiAVObject *apObject);
NiCamera *FindFirstNiCameraRecurse(NiAVObject *apObject);
void AddAlphaProperties(NiAVObject *apObject);
void RemoveAlphaProperties(NiAVObject *apObject);
void ResetAllParticleSystems(NiAVObject *apObject);
void SetPhase(NiObjectNET *apObj, float afPhase);
bool GetLocationCellOrWorld(TESForm *apLocation, TESObjectCELL *&arpCell, TESWorldSpace *&arpWorld);
TESObjectCELL *GetLocationCell(TESForm *apLocationForm, const NiPoint3 &arLocation);
void ConfigureFadeNodeRange(BSFadeNode &arFadeNode, float afCellWidthMultiplier, bool abMaxRange);
void CullChildMarkersOn3D(NiAVObject *ap3D, bool abCull);

// The names that the code of the game shares: nodes, events and variables of the animation graphs.
namespace FixedStrings {

extern const BSFixedString strBip01Spine;
extern const BSFixedString strBip01Spine2;
extern const BSFixedString strSpecialIdle_AreaEffect;
extern const BSFixedString strAttachSound;
extern const BSFixedString strSoundMarker;
extern const BSFixedString strSkinnedDecalNode;
extern const BSFixedString strDecalNode;
extern const BSFixedString strModelSwapNode;
extern const BSFixedString strRefAttachNode;
extern const BSFixedString strOpenString;
extern const BSFixedString strCloseString;
extern const BSFixedString strDVPG;
extern const BSFixedString strPrn;
extern const BSFixedString strWeapon;
extern const BSFixedString strWeaponLeft;
extern const BSFixedString strSwordBone;
extern const BSFixedString strDaggerBone;
extern const BSFixedString strAxeBone;
extern const BSFixedString strMaceBone;
extern const BSFixedString strShieldBone;
extern const BSFixedString strWeapBackBone;
extern const BSFixedString strBowBone;
extern const BSFixedString strQuiverBone;
extern const BSFixedString strEditorMarker;
extern const BSFixedString strArrow;
extern const BSFixedString strArrowQuiver;
extern const BSFixedString strMarkerSource;
extern const BSFixedString strMarkerTarget;
extern const BSFixedString strAttachLight;
extern const BSFixedString strAttachLightOverride;
extern const BSFixedString strUnequip;
extern const BSFixedString strLaserSightsName;
extern const BSFixedString strAimSightsName;
extern const BSFixedString strDecal;
extern const BSFixedString strPermanentDecal;
extern const BSFixedString strArrow0;
extern const BSFixedString strRaceHeadSkinned;
extern const BSFixedString strPinnedLimb;
extern const BSFixedString strBackpack;
extern const BSFixedString strProjectileNode;
extern const BSFixedString strBlastRadiusNode;
extern const BSFixedString strTorchFire;
extern const BSFixedString strLightOn;
extern const BSFixedString strNifRound;
extern const BSFixedString strScb;
extern const BSFixedString strUpperBody;
extern const BSFixedString strLightOff;
extern const BSFixedString strHeadMagicNode;
extern const BSFixedString strLeftMagicNode;
extern const BSFixedString strRightMagicNode;
extern const BSFixedString strMagicLeft;
extern const BSFixedString strMagicRight;
extern const BSFixedString strMagicOther;
extern const BSFixedString strCameraControlNode;
extern const BSFixedString strHorseSaddleNode;
extern const BSFixedString strPerchFireNode;
extern const BSFixedString strLimbNodeName;
extern const BSFixedString strAmmoSingle;
extern const BSFixedString strAmmoMultiple;
extern const BSFixedString strBodyMorphOffset;
extern const BSFixedString strGraphDeleting;
extern const BSFixedString strIsShouting;
extern const BSFixedString strIsPlayer;
extern const BSFixedString strIsNPC;
extern const BSFixedString striIsPlayer;
extern const BSFixedString strAnimVariableScaleName;
extern const BSFixedString strFemaleOffset;
extern const BSFixedString strIsFirstPerson;
extern const BSFixedString strHumanoidFootIKEnable;
extern const BSFixedString strSyncLocomotionState;
extern const BSFixedString strSyncTurnState;
extern const BSFixedString strIsVoiceReady;
extern const BSFixedString strIsFemale;
extern const BSFixedString strIsLeftCastReady;
extern const BSFixedString strIsRightCastReady;
extern const BSFixedString strHitFrame;
extern const BSFixedString strWantSprint;
extern const BSFixedString strWeaponAdjust;
extern const BSFixedString strWeaponSpeed;
extern const BSFixedString strLeftWeaponSpeed;
extern const BSFixedString strBowZoom;
extern const BSFixedString strIsBowZoomed;
extern const BSFixedString strLeftGraphName;
extern const BSFixedString strRightGraphName;
extern const BSFixedString strInjured;
extern const BSFixedString strLand;
extern const BSFixedString strCrashLand;
extern const BSFixedString strLandTypeIndex;
extern const BSFixedString strActorResponse;
extern const BSFixedString strPlayerResponse;
extern const BSFixedString strMaxHeadTrackAngle;
extern const BSFixedString strEnglish;
extern const BSFixedString strLeftSpellRelease;
extern const BSFixedString strRightSpellRelease;
extern const BSFixedString strVoiceRelease;
extern const BSFixedString strArrowRelease;
extern const BSFixedString strEndAnim;
extern const BSFixedString strStopEffect;
extern const BSFixedString strTweenPosition;
extern const BSFixedString strTweenRotation;
extern const BSFixedString strWardStrengthC;
extern const BSFixedString strMovementDirection;
extern const BSFixedString strStaggerMagnitude;
extern const BSFixedString strStaggerDirection;
extern const BSFixedString strImod;
extern const BSFixedString strRimod;
extern const BSFixedString strPreHitFrame;
extern const BSFixedString strWeaponSwing;
extern const BSFixedString strWeaponLeftSwing;
extern const BSFixedString strAttackWinStart;
extern const BSFixedString strAttackWinEnd;
extern const BSFixedString strVelocityZ;
extern const BSFixedString strSpeed;
extern const BSFixedString strTurnDelta;
extern const BSFixedString strTurnDeltaSmoothed;
extern const BSFixedString strLookAtOnGain;
extern const BSFixedString strLookAtOnLeadIn;
extern const BSFixedString strDirection;
extern const BSFixedString strSpeedSampled;
extern const BSFixedString strSpeedSmoothed;
extern const BSFixedString strHorseSpeedSampled;
extern const BSFixedString strLookAtOutOfRange;
extern const BSFixedString strSyncForwardState;
extern const BSFixedString strSyncSightedState;
extern const BSFixedString strSyncStrafeState;
extern const BSFixedString strAnimationDriven;
extern const BSFixedString strAllowRotation;
extern const BSFixedString strGetUpType;
extern const BSFixedString strObjectActivated;
extern const BSFixedString strFlameProjectileLength;
extern const BSFixedString strPairedKillTarget;
extern const BSFixedString strIsAimActive;
extern const BSFixedString strAimHeadingMaxLeft;
extern const BSFixedString strAimHeadingMaxRight;
extern const BSFixedString strAimLookingMaxUp;
extern const BSFixedString strAimLookingMaxDown;
extern const BSFixedString strAimHeadingCurrent;
extern const BSFixedString strAimLookingCurrent;
extern const BSFixedString strHavokDynamicEvent;
extern const BSFixedString strConstraintOffset;
extern const BSFixedString strLeft;
extern const BSFixedString strPickup;
extern const BSFixedString strTweenStartEvent;
extern const BSFixedString strTweenEndEvent;
extern const BSFixedString strTweenRotateStartEvent;
extern const BSFixedString strTweenRotateEndEvent;
extern const BSFixedString strHitReactionXChainTwist;
extern const BSFixedString strHitReactionYChainTwist;
extern const BSFixedString strHitReactionZChainTwist;
extern const BSFixedString strInitialStumbleDirection;
extern const BSFixedString strHitReactionBodyPart;
extern const BSFixedString strHitReactionDir;
extern const BSFixedString strSyncFootLeftEvent;
extern const BSFixedString strSyncFootRightEvent;
extern const BSFixedString strSecondSyncFootLeftEvent;
extern const BSFixedString strSecondSyncFootRightEvent;
extern const BSFixedString strIdleStopEvent;
extern const BSFixedString strWeaponCharge;
extern const BSFixedString strWeaponPower;
extern const BSFixedString strAimWobble;
extern const BSFixedString strAimWobbleSpeedMult;
extern const BSFixedString strAimCrippleWobble;
extern const BSFixedString ActorMobilityNotFullyCrippled;
extern const BSFixedString strAttackStopEvent;
extern const BSFixedString strDirectionDegrees;
extern const BSFixedString strPartialCover;
extern const BSFixedString strArmorModBodyPartPropName;
extern const BSFixedString strWeaponDrawnSyncState;
extern const BSFixedString strReloadSpeedMult;
extern const BSFixedString strIsGraphDriven;
extern const BSFixedString strStumpGeomName;
extern const BSFixedString strDismemberedLimbName;
extern const BSFixedString strWeaponFire;
extern const BSFixedString strSyncGunDown;
extern const BSFixedString strTunneling;
extern const BSFixedString strReloadEnd;
extern const BSFixedString strReloadComplete;
extern const BSFixedString strCullBoneEvent;
extern const BSFixedString strIsInSneak;
extern const BSFixedString strIsInMT;
extern const BSFixedString strLookAtNode;
extern const BSFixedString strDialogueCameraMidLookAtNode;
extern const BSFixedString strDialogueCameraMidGroundNode;
extern const BSFixedString strDialogueCameraEventRefNode;
extern const BSFixedString strSightedSpeedMult;
extern const BSFixedString strIdleStopTime;
extern const BSFixedString strAnimObjLoad;
extern const BSFixedString strAnimObjDraw;
extern const BSFixedString strSyncJumpState;
extern const BSFixedString strSyncSwimState;
extern const BSFixedString strPowered;
extern const BSFixedString strUnpowered;
extern const BSFixedString strOriginPointString;
extern const BSFixedString strRotationPointString;
extern const BSFixedString strSinkMaxPointString;
extern const BSFixedString strForwardCastPointString;
extern const BSFixedString strWorkshopSnapPointString;
extern const BSFixedString strWorkshopPowerInputString;
extern const BSFixedString strWorkshopPowerOutputString;
extern const BSFixedString strMantleHeight;
extern const BSFixedString strMantleDistance;
extern const BSFixedString strSnapToDirectAtTarget;
extern const BSFixedString strDogNose;

inline const BSFixedString &QBip01Spine() { return strBip01Spine; }
inline const BSFixedString &QSpecialIdle_AreaEffect() { return strSpecialIdle_AreaEffect; }
inline const BSFixedString &QAttachSound() { return strAttachSound; }
inline const BSFixedString &QSkinnedDecalNode() { return strSkinnedDecalNode; }
inline const BSFixedString &QDecalNode() { return strDecalNode; }
inline const BSFixedString &QModelSwapNode() { return strModelSwapNode; }
inline const BSFixedString &QRefAttachNode() { return strRefAttachNode; }
inline const BSFixedString &QOpenString() { return strOpenString; }
inline const BSFixedString &QCloseString() { return strCloseString; }
inline const BSFixedString &QPrn() { return strPrn; }
inline const BSFixedString &QWeapon() { return strWeapon; }
inline const BSFixedString &QWeaponLeft() { return strWeaponLeft; }
inline const BSFixedString &QSwordBone() { return strSwordBone; }
inline const BSFixedString &QDaggerBone() { return strDaggerBone; }
inline const BSFixedString &QAxeBone() { return strAxeBone; }
inline const BSFixedString &QMaceBone() { return strMaceBone; }
inline const BSFixedString &QShieldBone() { return strShieldBone; }
inline const BSFixedString &QWeapBackBone() { return strWeapBackBone; }
inline const BSFixedString &QBowBone() { return strBowBone; }
inline const BSFixedString &QQuiverBone() { return strQuiverBone; }
inline const BSFixedString &QEditorMarker() { return strEditorMarker; }
inline const BSFixedString &QArrow() { return strArrow; }
inline const BSFixedString &QArrowQuiver() { return strArrowQuiver; }
inline const BSFixedString &QAttachLight() { return strAttachLight; }
inline const BSFixedString &QAttachLightOverride() { return strAttachLightOverride; }
inline const BSFixedString &QUnequip() { return strUnequip; }
inline const BSFixedString &QDecal() { return strDecal; }
inline const BSFixedString &QArrow0() { return strArrow0; }
inline const BSFixedString &QRaceHeadSkinned() { return strRaceHeadSkinned; }
inline const BSFixedString &QPinnedLimb() { return strPinnedLimb; }
inline const BSFixedString &QBackpack() { return strBackpack; }
inline const BSFixedString &QProjectileNode() { return strProjectileNode; }
inline const BSFixedString &QBlastRadiusNode() { return strBlastRadiusNode; }
inline const BSFixedString &QTorchFire() { return strTorchFire; }
inline const BSFixedString &QLightOn() { return strLightOn; }
inline const BSFixedString &QNifRound() { return strNifRound; }
inline const BSFixedString &QScb() { return strScb; }
inline const BSFixedString &QLightOff() { return strLightOff; }
inline const BSFixedString &QHeadMagicNode() { return strHeadMagicNode; }
inline const BSFixedString &QLeftMagicNode() { return strLeftMagicNode; }
inline const BSFixedString &QRightMagicNode() { return strRightMagicNode; }
inline const BSFixedString &QMagicLeft() { return strMagicLeft; }
inline const BSFixedString &QMagicRight() { return strMagicRight; }
inline const BSFixedString &QMagicOther() { return strMagicOther; }
inline const BSFixedString &QCameraControlNode() { return strCameraControlNode; }
inline const BSFixedString &QHorseSaddleNode() { return strHorseSaddleNode; }
inline const BSFixedString &QPerchFireNode() { return strPerchFireNode; }
inline const BSFixedString &QSeveredLimbsNode() { return strLimbNodeName; }
inline const BSFixedString &QAmmoSingle() { return strAmmoSingle; }
inline const BSFixedString &QAmmoMultiple() { return strAmmoMultiple; }
inline const BSFixedString &QBodyMorphOffset() { return strBodyMorphOffset; }
inline const BSFixedString &QActorResponse() { return strActorResponse; }
inline const BSFixedString &QPlayerResponse() { return strPlayerResponse; }
inline const BSFixedString &QGraphDeleting() { return strGraphDeleting; }
inline const BSFixedString &QIsPlayer() { return strIsPlayer; }
inline const BSFixedString &QIsNPC() { return strIsNPC; }
inline const BSFixedString &QiIsPlayer() { return striIsPlayer; }
inline const BSFixedString &QAnimationVariableScaleName() { return strAnimVariableScaleName; }
inline const BSFixedString &QFemaleOffset() { return strFemaleOffset; }
inline const BSFixedString &QIsFirstPerson() { return strIsFirstPerson; }
inline const BSFixedString &QHumanoidFootIKEnable() { return strHumanoidFootIKEnable; }
inline const BSFixedString &QSyncLocomotionState() { return strSyncLocomotionState; }
inline const BSFixedString &QSyncTurnState() { return strSyncTurnState; }
inline const BSFixedString &QIsFemale() { return strIsFemale; }
inline const BSFixedString &QIsLeftCastReady() { return strIsLeftCastReady; }
inline const BSFixedString &QIsRightCastReady() { return strIsRightCastReady; }
inline const BSFixedString &QHitFrame() { return strHitFrame; }
inline const BSFixedString &QWantSprint() { return strWantSprint; }
inline const BSFixedString &QWeaponSpeed() { return strWeaponSpeed; }
inline const BSFixedString &QLeftWeaponSpeed() { return strLeftWeaponSpeed; }
inline const BSFixedString &QBowZoom() { return strBowZoom; }
inline const BSFixedString &QLeftGraphName() { return strLeftGraphName; }
inline const BSFixedString &QRightGraphName() { return strRightGraphName; }
inline const BSFixedString &QInjured() { return strInjured; }
inline const BSFixedString &QMaxHeadTrackAngle() { return strMaxHeadTrackAngle; }
inline const BSFixedString &QEnglish() { return strEnglish; }
inline const BSFixedString &QLeftSpellRelease() { return strLeftSpellRelease; }
inline const BSFixedString &QRightSpellRelease() { return strRightSpellRelease; }
inline const BSFixedString &QArrowRelease() { return strArrowRelease; }
inline const BSFixedString &QEndAnim() { return strEndAnim; }
inline const BSFixedString &QStopEffect() { return strStopEffect; }
inline const BSFixedString &QTweenPosition() { return strTweenPosition; }
inline const BSFixedString &QTweenRotation() { return strTweenRotation; }
inline const BSFixedString &QMovementDirection() { return strMovementDirection; }
inline const BSFixedString &QWardStrength() { return strWardStrengthC; }
inline const BSFixedString &QStaggerMagnitude() { return strStaggerMagnitude; }
inline const BSFixedString &QStaggerDirection() { return strStaggerDirection; }
inline const BSFixedString &QImageSpaceModStart() { return strImod; }
inline const BSFixedString &QImageSpaceModStop() { return strRimod; }
inline const BSFixedString &QAttackWinStart() { return strAttackWinStart; }
inline const BSFixedString &QVelocityZ() { return strVelocityZ; }
inline const BSFixedString &QGraphSpeed() { return strSpeed; }
inline const BSFixedString &QGraphTurnDelta() { return strTurnDelta; }
inline const BSFixedString &QGraphDirection() { return strDirection; }
inline const BSFixedString &QGraphDirectionDegrees() { return strDirectionDegrees; }
inline const BSFixedString &QHorseSpeedSampled() { return strHorseSpeedSampled; }
inline const BSFixedString &QLookAtOutOfRange() { return strLookAtOutOfRange; }
inline const BSFixedString &QSyncForwardState() { return strSyncForwardState; }
inline const BSFixedString &QSyncSightedState() { return strSyncSightedState; }
inline const BSFixedString &QSyncStrafeState() { return strSyncStrafeState; }
inline const BSFixedString &QAnimationDriven() { return strAnimationDriven; }
inline const BSFixedString &QAllowRotation() { return strAllowRotation; }
inline const BSFixedString &QGetUpType() { return strGetUpType; }
inline const BSFixedString &QObjectActivated() { return strObjectActivated; }
inline const BSFixedString &QFlameProjectileLength() { return strFlameProjectileLength; }
inline const BSFixedString &QAimHeadingMaxLeft() { return strAimHeadingMaxLeft; }
inline const BSFixedString &QAimHeadingMaxRight() { return strAimHeadingMaxRight; }
inline const BSFixedString &QAimLookingMaxUp() { return strAimLookingMaxUp; }
inline const BSFixedString &QAimLookingMaxDown() { return strAimLookingMaxDown; }
inline const BSFixedString &QHavokDynamicEvent() { return strHavokDynamicEvent; }
inline const BSFixedString &QConstraintOffset() { return strConstraintOffset; }
inline const BSFixedString &QPickup() { return strPickup; }
inline const BSFixedString &QTweenerStartEvent() { return strTweenStartEvent; }
inline const BSFixedString &QTweenerEndEvent() { return strTweenEndEvent; }
inline const BSFixedString &QTweenerRotateStartEvent() { return strTweenRotateStartEvent; }
inline const BSFixedString &QTweenerRotateEndEvent() { return strTweenRotateEndEvent; }
inline const BSFixedString &QHitReactionXChainTwist() { return strHitReactionXChainTwist; }
inline const BSFixedString &QHitReactionYChainTwist() { return strHitReactionYChainTwist; }
inline const BSFixedString &QHitReactionZChainTwist() { return strHitReactionZChainTwist; }
inline const BSFixedString &QInitialStumbleDirection() { return strInitialStumbleDirection; }
inline const BSFixedString &QHitReactionBodyPart() { return strHitReactionBodyPart; }
inline const BSFixedString &QHitReactionDir() { return strHitReactionDir; }
inline const BSFixedString &QSyncFootLeftEvent() { return strSyncFootLeftEvent; }
inline const BSFixedString &QSyncFootRightEvent() { return strSyncFootRightEvent; }
inline const BSFixedString &QSecondSyncFootLeftEvent() { return strSecondSyncFootLeftEvent; }
inline const BSFixedString &QSecondSyncFootRightEvent() { return strSecondSyncFootRightEvent; }
inline const BSFixedString &QIdleStopEvent() { return strIdleStopEvent; }
inline const BSFixedString &QWeaponCharge() { return strWeaponCharge; }
inline const BSFixedString &QWeaponPower() { return strWeaponPower; }
inline const BSFixedString &QAimWobble() { return strAimWobble; }
inline const BSFixedString &QAimWobbleSpeedMult() { return strAimWobbleSpeedMult; }
inline const BSFixedString &QAimCrippleWobble() { return strAimCrippleWobble; }
inline const BSFixedString &QActorMobilityNotFullyCrippled() { return ActorMobilityNotFullyCrippled; }
inline const BSFixedString &QAttackStopEvent() { return strAttackStopEvent; }
inline const BSFixedString &QPartialCover() { return strPartialCover; }
inline const BSFixedString &QWeaponDrawSyncState() { return strWeaponDrawnSyncState; }
inline const BSFixedString &QReloadSpeedMult() { return strReloadSpeedMult; }
inline const BSFixedString &QStumpGeomName() { return strStumpGeomName; }
inline const BSFixedString &QWeaponFire() { return strWeaponFire; }
inline const BSFixedString &QSyncGunDown() { return strSyncGunDown; }
inline const BSFixedString &QReloadEnd() { return strReloadEnd; }
inline const BSFixedString &QReloadComplete() { return strReloadComplete; }
inline const BSFixedString &QCullBoneEvent() { return strCullBoneEvent; }
inline const BSFixedString &QIsInSneak() { return strIsInSneak; }
inline const BSFixedString &QIsInMT() { return strIsInMT; }
inline const BSFixedString &QLookAtNode() { return strLookAtNode; }
inline const BSFixedString &QSightedSpeedMult() { return strSightedSpeedMult; }
inline const BSFixedString &QIdleStopTime() { return strIdleStopTime; }
inline const BSFixedString &QAnimObjDraw() { return strAnimObjDraw; }
inline const BSFixedString &QAnimObjLoad() { return strAnimObjLoad; }
inline const BSFixedString &QSyncJumpState() { return strSyncJumpState; }
inline const BSFixedString &QSyncSwimState() { return strSyncSwimState; }
inline const BSFixedString &QPowered() { return strPowered; }
inline const BSFixedString &QUnpowered() { return strUnpowered; }
inline const BSFixedString &QOriginPoint() { return strOriginPointString; }
inline const BSFixedString &QRotationPoint() { return strRotationPointString; }
inline const BSFixedString &QSinkMaxPoint() { return strSinkMaxPointString; }
inline const BSFixedString &QForwardCastPoint() { return strForwardCastPointString; }
inline const BSFixedString &QWorkshopSnapPoint() { return strWorkshopSnapPointString; }
inline const BSFixedString &QPowerInputString() { return strWorkshopPowerInputString; }
inline const BSFixedString &QPowerOutputString() { return strWorkshopPowerOutputString; }
inline const BSFixedString &QMantleHeight() { return strMantleHeight; }
inline const BSFixedString &QMantleDistance() { return strMantleDistance; }
inline const BSFixedString &QSnapToDirectAtTarget() { return strSnapToDirectAtTarget; }
inline const BSFixedString &QDogNose() { return strDogNose; }

}  // namespace FixedStrings

// The value between aMin and aMax where arEval, which says on which side of it a value is, returns 0.
template <class Functor>
float BinarySearch(float aMin, float aMax, float aGranularity, const Functor &arEval) {
    while (aMax - aMin > aGranularity) {
        float mid = (aMin + aMax) * 0.5f;
        int result = arEval(mid);
        if (result >= 0)
            aMax = mid;
        if (result <= 0)
            aMin = mid;
    }
    return (aMin + aMax) * 0.5f;
}

// Replaces <tag.subtag=label> in a text with what arReplaceFunc(tag, subtag, label) returns; 0 leaves it as it is. A subtag that ends
// with Cap makes the first letter a capital.
template <class Functor>
void ReplaceTagsWithText(BSStringT<char, -1, DynamicMemoryManagementPol> &aInOutText, Functor &arReplaceFunc) {
    if (strchr(aInOutText.QString(), '<')) {
        unsigned int uibuffsize = aInOutText.QLength() + 1;
        char *pbuffer = static_cast<char *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uibuffsize, 8));
        BSstrcpy(pbuffer, uibuffsize, aInOutText.QString());
        aInOutText = "";

        char *ptext = pbuffer;
        char *ptag = strchr(ptext, '<');
        while (ptag) {
            const char *pswaptext = 0;
            char *ptagend = strchr(ptag, '>');
            if (ptagend) {
                *ptagend = 0;
                char *psubtag = strchr(ptag, '.');
                if (psubtag && psubtag > ptagend)
                    psubtag = 0;
                char *plabel = strchr(ptag, '=');
                if (plabel && plabel > ptagend)
                    plabel = 0;
                if (psubtag)
                    *psubtag++ = 0;
                if (plabel)
                    *plabel++ = 0;

                bool bforcecap = false;
                if (psubtag) {
                    char *pcap = strstr(psubtag, "Cap");
                    if (pcap) {
                        bforcecap = true;
                        *pcap = 0;
                    }
                }

                pswaptext = arReplaceFunc(ptag + 1, psubtag, plabel);
                if (pswaptext) {
                    *ptag = 0;
                    aInOutText += ptext;
                    unsigned int uicapindex = 0;
                    if (bforcecap)
                        uicapindex = aInOutText.QLength();
                    aInOutText += pswaptext;
                    if (bforcecap && *pswaptext && !isupper(static_cast<unsigned char>(*pswaptext)))
                        aInOutText.SetChar(uicapindex, toupper(static_cast<unsigned char>(*pswaptext)));
                    ptext = ptagend + 1;
                } else {
                    *ptagend = '>';
                    if (psubtag)
                        psubtag[-1] = '.';
                    if (plabel)
                        plabel[-1] = '=';
                }
            }
            if (!pswaptext) {
                *ptag = 0;
                aInOutText += ptext;
                aInOutText += "<";
                ptext = ptag + 1;
            }
            ptag = strchr(ptext, '<');
        }
        aInOutText += ptext;
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pbuffer);
    }
}

#ifdef BETAVERSION
class NiTexture;

struct TextureCollectorFunctor {
    TextureCollectorFunctor() {}
    BSVisit::BSVisitControl operator()(NiAVObject *apObject);
    BSScrapArray<NiTexture *> TexturesA;
};
#endif

#ifdef BETAVERSION
class TESObjectREFR;

struct FindRefsWithTexturesFunctor {
    FindRefsWithTexturesFunctor(BSScrapArray<TESObjectREFR *> &arRefsA, const BSScrapArray<NiTexture *> &arTexturesA) :
        rRefsA(arRefsA),
        rTexturesA(arTexturesA) {
    }
    void operator=(FindRefsWithTexturesFunctor &);
    BSContainer::ForEachResult operator()(TESObjectREFR *apRef) const;
    BSScrapArray<TESObjectREFR *> &rRefsA;
    const BSScrapArray<NiTexture *> &rTexturesA;
};
#endif
