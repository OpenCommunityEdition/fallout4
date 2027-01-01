#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include <stdlib.h>
#include "Actor.h"
#include <string.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include <new>

// @f4 0x140f674f0
// AnimationEventHandlers::InitSDM   animationeventhandlers.cpp:1098
namespace f4m_140f67500 {
struct HandlerName {
    const char* text;
};

struct HandlerRegistration {
    const void* const* dispatch;
};

struct HandlerRegistryEntry {
    HandlerName name;
    HandlerRegistration* creator;
    HandlerRegistryEntry* next;
};

struct HandlerRegistry {
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const HandlerRegistryEntry* chainEnd;
    HandlerRegistryEntry inlineEntries[256];
    HandlerRegistryEntry* entries;
};

struct HandlerManager {
    BSSpinLock lock;
    HandlerRegistry handlers;
};


HandlerName* BSFixedString_ctor(HandlerName* name, const char* text);
void BSFixedString_dtor(HandlerName* name);
HandlerManager* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(HandlerRegistry* registry, const HandlerName& name,
                   HandlerRegistration* const* registration);
int atexit_f(void (*cleanup)());

extern uint32_t DAT_145ad6280;
extern uint32_t DAT_145ad6388;
extern uint32_t DAT_145ad6490;
extern uint32_t DAT_145ad6598;
extern uint32_t DAT_145ad66a0;
extern HandlerRegistration registerWeaponSwingHandler_f;
extern HandlerRegistration registerAttackWinStartHandler_f;
extern HandlerRegistration registerAttackWinEndHandler_f;
extern HandlerRegistration registerAttackStopHandler_f;
extern HandlerRegistration registerRecoilStopHandler_f;
extern HandlerRegistration registerLeftHandSpellFireHandler_f;
extern HandlerRegistration registerRightHandSpellFireHandler_f;
extern HandlerRegistration registerVoiceSpellFireHandler_f;
extern HandlerRegistration registerLeftHandSpellCastHandler_f;
extern HandlerRegistration registerRightHandSpellCastHandler_f;
extern HandlerRegistration registerVoiceSpellCastHandler_f;
extern HandlerRegistration registerWeaponBeginDrawHandler_f;
extern HandlerRegistration registerWeaponBeginSheatheHandler_f;
extern HandlerRegistration registerWeaponDrawHandler_f;
extern HandlerRegistration registerWeaponSheatheHandler_f;
extern HandlerRegistration registerCameraOverrideStartHandler_f;
extern HandlerRegistration registerCameraOverrideStopHandler_f;
extern HandlerRegistration registerHitFrameHandler_f;
extern HandlerRegistration registerAnticipateAttackHandler_f;
extern HandlerRegistration registerStaggeredStopHandler_f;
extern HandlerRegistration registerChairEnterHandler_f;
extern HandlerRegistration registerBedEnterHandler_f;
extern HandlerRegistration registerChairFurnitureExitHandler_f;
extern HandlerRegistration registerBedFurnitureExitHandler_f;
extern HandlerRegistration registerPlayerChairEnterHandler_f;
extern HandlerRegistration registerPlayerTerminalEnterHandler_f;
extern HandlerRegistration registerPlayerBedEnterHandler_f;
extern HandlerRegistration registerPlayerFurnitureExitHandler_f;
extern HandlerRegistration registerKillActorHandler_f;
extern HandlerRegistration registerFlightTakeOffHandler_f;
extern HandlerRegistration registerFlightCruisingHandler_f;
extern HandlerRegistration registerFlightHoveringHandler_f;
extern HandlerRegistration registerFlightLandingHandler_f;
extern HandlerRegistration registerFlightPerchingHandler_f;
extern HandlerRegistration registerFlightLandHandler_f;
extern HandlerRegistration registerFlightLandEndHandler_f;
extern HandlerRegistration registerFlightActionHandler_f;
extern HandlerRegistration registerFlightActionEntryEndHandler_f;
extern HandlerRegistration registerFlightActionEndHandler_f;
extern HandlerRegistration registerFlightActionGrabHandler_f;
extern HandlerRegistration registerFlightActionReleaseHandler_f;
extern HandlerRegistration registerFlightCrashLandStartHandler_f;
extern HandlerRegistration registerHeadTrackingOnHandler_f;
extern HandlerRegistration registerHeadTrackingOffHandler_f;
extern HandlerRegistration registerBowDrawnHandler_f;
extern HandlerRegistration registerBowReleaseHandler_f;
extern HandlerRegistration registerArrowAttachHandler_f;
extern HandlerRegistration registerArrowDetachHandler_f;
extern HandlerRegistration registerBowZoomStartHandler_f;
extern HandlerRegistration registerBowZoomStopHandler_f;
extern HandlerRegistration registerInterruptCastHandler_f;
extern HandlerRegistration registerEndSummonAnimationHandler_f;
extern HandlerRegistration registerPickNewIdleHandler_f;
extern HandlerRegistration registerDeathStopHandler_f;
extern HandlerRegistration registerActionActivateDoneHandler_f;
extern HandlerRegistration registerStopMountCameraHandler_f;
extern HandlerRegistration registerKillMoveStartHandler_f;
extern HandlerRegistration registerKillMoveEndHandler_f;
extern HandlerRegistration registerPairedStopHandler_f;
extern HandlerRegistration registerCameraShakeHandler_f;
extern HandlerRegistration registerDeathEmoteHandler_f;
extern HandlerRegistration registerMotionDrivenHandler_f;
extern HandlerRegistration registerAnimationDrivenHandler_f;
extern HandlerRegistration registerAllowRotationHandler_f;
extern HandlerRegistration registerAddRagdollHandler_f;
extern HandlerRegistration registerRemRagdollHandler_f;
extern HandlerRegistration registerRemCharConHandler_f;
extern HandlerRegistration registerGetUpStartHandler_f;
extern HandlerRegistration registerGetUpEndHandler_f;
extern HandlerRegistration registerRagdollAndGetUpHandler_f;
extern HandlerRegistration registerMountDismountEndHandler_f;
extern HandlerRegistration registerEnableCharacterBumperHandler_f;
extern HandlerRegistration registerDisableCharacterBumperHandler_f;
extern HandlerRegistration registerEnableCollisionHandler_f;
extern HandlerRegistration registerDisableCollisionHandler_f;
extern HandlerRegistration registerStartFloatingHandler_f;
extern HandlerRegistration registerStopFloatingHandler_f;
extern HandlerRegistration registerAnimationObjectLoadHandler_f;
extern HandlerRegistration registerAnimationObjectDrawHandler_f;
extern HandlerRegistration registerEnableCharacterPitchHandlerr_f;
extern HandlerRegistration registerDisableCharacterPitchHandlerr_f;
extern HandlerRegistration registerJumpHandler_f;
extern HandlerRegistration registerIdleDialogueEnterHandler_f;
extern HandlerRegistration registerDialogueExitHandler_f;
extern HandlerRegistration registerAnimatedCameraStartHandler_f;
extern HandlerRegistration registerAnimatedCameraDeltaStartHandler_f;
extern HandlerRegistration registerAnimatedCameraEndHandler_f;
extern HandlerRegistration registerNPCAttachHandler_f;
extern HandlerRegistration registerNPCDetachHandler_f;
extern HandlerRegistration registerPitchOverrideStartHandler_f;
extern HandlerRegistration registerPitchOverrideEndHandler_f;
extern HandlerRegistration registerZeroPitchHandler_f;
extern HandlerRegistration weaponFireHandler_f;
extern HandlerRegistration reloadStateChangeHandler_f;
extern HandlerRegistration reloadCompleteHandler_f;
extern HandlerRegistration sightedStateChangeHandler_f;
extern HandlerRegistration PlayerSightedStateChangeHandler_f;
extern HandlerRegistration attackStateChangeHandler_f;
extern HandlerRegistration attackStateChangeHandler0_f;
extern HandlerRegistration attackStateChangeHandler1_f;
extern HandlerRegistration attackStateChangeHandler2_f;
extern HandlerRegistration attackStateChangeHandler3_f;
extern HandlerRegistration attackStateChangeHandler4_f;
extern HandlerRegistration relaxedStateChangeHandler_f;
extern HandlerRegistration alertStateChangeHandler_f;
extern HandlerRegistration readyStateChangeHandler_f;
extern HandlerRegistration gunDownStateChangeHandler_f;
extern HandlerRegistration sneakStateChangeHandler_f;
extern HandlerRegistration playerSneakStateChangeHandler_f;
extern HandlerRegistration registerLoopingActivateHandler_f;
extern HandlerRegistration registerReevaluateGraphStateHandler_f;
extern HandlerRegistration registerUncullBoneHandler_f;
extern HandlerRegistration registerCullFurnitureBoneHandler_f;
extern HandlerRegistration registerUncullFurnitureBoneHandler_f;
extern HandlerRegistration registerCullWeaponsHandler_f;
extern HandlerRegistration registerUncullWeaponsHandler_f;
extern HandlerRegistration registerHeadTrackingRotationOnHandler_f;
extern HandlerRegistration registerHeadTrackingRotationOffHandler_f;
extern HandlerRegistration registerIdleFlavorHandler_f;
extern HandlerRegistration registerPerformActivationHandler_f;
extern HandlerRegistration registerAttachReferenceHandler_f;
extern HandlerRegistration registerPipboyBootSequenceHandler_f;
extern HandlerRegistration registerHolotapeLoadedHandler_f;
extern HandlerRegistration registerFaceEmotionalIdleHandler_f;
extern HandlerRegistration registerUseStimpakHandler_f;
extern HandlerRegistration registerUseStealthBoyHandler_f;
extern HandlerRegistration registerAwakeSoundFadeHandler_f;
extern HandlerRegistration registerAwakeSoundStopHandler_f;
extern HandlerRegistration registerAwakeSoundPauseHandler_f;
extern HandlerRegistration registerAwakeSoundResumeHandler_f;
extern HandlerRegistration registerPairedAttackDialogueHandler_f;
extern HandlerRegistration registerWeaponAttachHandler_f;
extern HandlerRegistration registerWeaponDetachHandler_f;
extern HandlerRegistration registerStartPCapVoiceHandler_f;
extern HandlerRegistration registerEjectShellCasingHandler_f;
extern HandlerRegistration registerSandManKillHandler_f;
extern HandlerRegistration registerKnockdownHandler_f;
extern HandlerRegistration registerKnockdownTargetHandler_f;
extern HandlerRegistration registerSyncDeferDeathHandler_f;
extern HandlerRegistration registerSyncEarlyExitHandler_f;
extern HandlerRegistration registerDoNotInterruptAnimationHandler_f;
extern HandlerRegistration registerPlayerFastEquipSoundHandler_f;
extern HandlerRegistration registerDesyncInteractionHandler_f;
extern HandlerRegistration registerUpdateSightedHandler_f;
extern const void* const DAT_142d4cc38[];
extern const void* const DAT_142d4cc58[];
extern const void* const DAT_142d4ccb0[];
extern const void* const DAT_142d4ccd0[];
extern const void* const DAT_142d4cd28[];
extern const void* const DAT_142d4cd48[];
extern const void* const DAT_142d4cda0[];
extern const void* const DAT_142d4cdc0[];
extern const void* const DAT_142d4ce18[];
extern const void* const DAT_142d4ce38[];
extern const void* const DAT_142d4ce90[];
extern const void* const DAT_142d4ceb0[];
extern const void* const DAT_142d4cf10[];
extern const void* const DAT_142d4cf30[];
extern const void* const DAT_142d4cf90[];
extern const void* const DAT_142d4cfb0[];
extern const void* const DAT_142d4d008[];
extern const void* const DAT_142d4d028[];
extern const void* const DAT_142d4d088[];
extern const void* const DAT_142d4d0a8[];
extern const void* const DAT_142d4d108[];
extern const void* const DAT_142d4d128[];
extern const void* const DAT_142d4d180[];
extern const void* const DAT_142d4d1a0[];
extern const void* const DAT_142d4d1f8[];
extern const void* const DAT_142d4d218[];
extern const void* const DAT_142d4d278[];
extern const void* const DAT_142d4d298[];
extern const void* const DAT_142d4d2f0[];
extern const void* const DAT_142d4d310[];
extern const void* const DAT_142d4d368[];
extern const void* const DAT_142d4d388[];
extern const void* const DAT_142d4d3e8[];
extern const void* const DAT_142d4d408[];
extern const void* const DAT_142d4d468[];
extern const void* const DAT_142d4d488[];
extern const void* const DAT_142d4d4d8[];
extern const void* const DAT_142d4d4f8[];
extern const void* const DAT_142d4d550[];
extern const void* const DAT_142d4d570[];
extern const void* const DAT_142d4d5c8[];
extern const void* const DAT_142d4d5e8[];
extern const void* const DAT_142d4d640[];
extern const void* const DAT_142d4d660[];
extern const void* const DAT_142d4d6b0[];
extern const void* const DAT_142d4d6d0[];
extern const void* const DAT_142d4d730[];
extern const void* const DAT_142d4d750[];
extern const void* const DAT_142d4d7a8[];
extern const void* const DAT_142d4d7c8[];
extern const void* const DAT_142d4d820[];
extern const void* const DAT_142d4d840[];
extern const void* const DAT_142d4d8a0[];
extern const void* const DAT_142d4d8c0[];
extern const void* const DAT_142d4d918[];
extern const void* const DAT_142d4d938[];
extern const void* const DAT_142d4d998[];
extern const void* const DAT_142d4d9b8[];
extern const void* const DAT_142d4da10[];
extern const void* const DAT_142d4da30[];
extern const void* const DAT_142d4da88[];
extern const void* const DAT_142d4daa8[];
extern const void* const DAT_142d4db00[];
extern const void* const DAT_142d4db20[];
extern const void* const DAT_142d4db78[];
extern const void* const DAT_142d4db98[];
extern const void* const DAT_142d4dbf0[];
extern const void* const DAT_142d4dc10[];
extern const void* const DAT_142d4dc68[];
extern const void* const DAT_142d4dc88[];
extern const void* const DAT_142d4dce0[];
extern const void* const DAT_142d4dd00[];
extern const void* const DAT_142d4dd58[];
extern const void* const DAT_142d4dd78[];
extern const void* const DAT_142d4ddd0[];
extern const void* const DAT_142d4ddf0[];
extern const void* const DAT_142d4de50[];
extern const void* const DAT_142d4de70[];
extern const void* const DAT_142d4dec8[];
extern const void* const DAT_142d4dee8[];
extern const void* const DAT_142d4df40[];
extern const void* const DAT_142d4df60[];
extern const void* const DAT_142d4dfc0[];
extern const void* const DAT_142d4dfe0[];
extern const void* const DAT_142d4e040[];
extern const void* const DAT_142d4e060[];
extern const void* const DAT_142d4e0b8[];
extern const void* const DAT_142d4e0d8[];
extern const void* const DAT_142d4e130[];
extern const void* const DAT_142d4e150[];
extern const void* const DAT_142d4e1a0[];
extern const void* const DAT_142d4e1c0[];
extern const void* const DAT_142d4e218[];
extern const void* const DAT_142d4e238[];
extern const void* const DAT_142d4e290[];
extern const void* const DAT_142d4e2b0[];
extern const void* const DAT_142d4e308[];
extern const void* const DAT_142d4e328[];
extern const void* const DAT_142d4e380[];
extern const void* const DAT_142d4e3a0[];
extern const void* const DAT_142d4e3f8[];
extern const void* const DAT_142d4e418[];
extern const void* const DAT_142d4e470[];
extern const void* const DAT_142d4e490[];
extern const void* const DAT_142d4e4f0[];
extern const void* const DAT_142d4e510[];
extern const void* const DAT_142d4e568[];
extern const void* const DAT_142d4e588[];
extern const void* const DAT_142d4e5e0[];
extern const void* const DAT_142d4e600[];
extern const void* const DAT_142d4e660[];
extern const void* const DAT_142d4e680[];
extern const void* const DAT_142d4e6d8[];
extern const void* const DAT_142d4e6f8[];
extern const void* const DAT_142d4e750[];
extern const void* const DAT_142d4e770[];
extern const void* const DAT_142d4e7c8[];
extern const void* const DAT_142d4e7e8[];
extern const void* const DAT_142d4e840[];
extern const void* const DAT_142d4e860[];
extern const void* const DAT_142d4e8b8[];
extern const void* const DAT_142d4e8d8[];
extern const void* const DAT_142d4e930[];
extern const void* const DAT_142d4e950[];
extern const void* const DAT_142d4e9a8[];
extern const void* const DAT_142d4e9c8[];
extern const void* const DAT_142d4ea20[];
extern const void* const DAT_142d4ea40[];
extern const void* const DAT_142d4ea98[];
extern const void* const DAT_142d4eab8[];
extern const void* const DAT_142d4eb10[];
extern const void* const DAT_142d4eb30[];
extern const void* const DAT_142d4eb88[];
extern const void* const DAT_142d4eba8[];
extern const void* const DAT_142d4ec10[];
extern const void* const DAT_142d4ec30[];
extern const void* const DAT_142d4ec88[];
extern const void* const DAT_142d4eca8[];
extern const void* const DAT_142d4ecf8[];
extern const void* const DAT_142d4ed18[];
extern const void* const DAT_142d4ed70[];
extern const void* const DAT_142d4ed90[];
extern const void* const DAT_142d4ede8[];
extern const void* const DAT_142d4ee08[];
extern const void* const DAT_142d4ee68[];
extern const void* const DAT_142d4ee88[];
extern const void* const DAT_142d4eee8[];
extern const void* const DAT_142d4ef08[];
extern const void* const DAT_142d4ef60[];
extern const void* const DAT_142d4ef80[];
extern const void* const DAT_142d4efd8[];
extern const void* const DAT_142d4eff8[];
extern const void* const DAT_142d4f050[];
extern const void* const DAT_142d4f070[];
extern const void* const DAT_142d4f0c8[];
extern const void* const DAT_142d4f0e8[];
extern const void* const DAT_142d4f148[];
extern const void* const DAT_142d4f168[];
extern const void* const DAT_142d4f1c8[];
extern const void* const DAT_142d4f1e8[];
extern const void* const DAT_142d4f248[];
extern const void* const DAT_142d4f268[];
extern const void* const DAT_142d4f2c8[];
extern const void* const DAT_142d4f2e8[];
extern const void* const DAT_142d4f340[];
extern const void* const DAT_142d4f360[];
extern const void* const DAT_142d4f3c0[];
extern const void* const DAT_142d4f3e0[];
extern const void* const DAT_142d4f438[];
extern const void* const DAT_142d4f458[];
extern const void* const DAT_142d4f4b8[];
extern const void* const DAT_142d4f4d8[];
extern const void* const DAT_142d4f538[];
extern const void* const DAT_142d4f558[];
extern const void* const DAT_142d4f5b8[];
extern const void* const DAT_142d4f5d8[];
extern const void* const DAT_142d4f630[];
extern const void* const DAT_142d4f650[];
extern const void* const DAT_142d4f6a8[];
extern const void* const DAT_142d4f6c8[];
extern const void* const DAT_142d4f728[];
extern const void* const DAT_142d4f748[];
extern const void* const DAT_142d4f7a0[];
extern const void* const DAT_142d4f7c0[];
extern const void* const DAT_142d4f818[];
extern const void* const DAT_142d4f838[];
extern const void* const DAT_142d4f890[];
extern const void* const DAT_142d4f8b0[];
extern const void* const DAT_142d4f910[];
extern const void* const DAT_142d4f930[];
extern const void* const DAT_142d4f988[];
extern const void* const DAT_142d4f9a8[];
extern const void* const DAT_142d4fa08[];
extern const void* const DAT_142d4fa28[];
extern const void* const DAT_142d4fa88[];
extern const void* const DAT_142d4faa8[];
extern const void* const DAT_142d4fb00[];
extern const void* const DAT_142d4fb20[];
extern const void* const DAT_142d4fb78[];
extern const void* const DAT_142d4fb98[];
extern const void* const DAT_142d4fbf0[];
extern const void* const DAT_142d4fc10[];
HandlerRegistration* AutoRegisterCreator_ctor(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_2(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_3(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_4(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_5(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_6(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_7(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_8(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_9(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_10(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_11(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_12(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_13(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_14(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_15(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_16(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_17(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_18(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_19(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_20(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_21(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_22(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_23(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_24(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_25(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_26(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_27(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_28(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_29(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_30(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_31(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_32(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_33(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_34(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_35(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_36(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_37(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_38(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_39(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_40(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_41(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_42(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* AutoRegisterCreator_ctor_43(HandlerRegistration* registration, const HandlerName& name);
void InitSDM_2_destroy_registerWeaponSwingHandler();
void InitSDM_2_destroy_registerAttackWinStartHandler();
void InitSDM_2_destroy_registerAttackWinEndHandler();
void InitSDM_2_destroy_registerAttackStopHandler();
void InitSDM_2_destroy_registerRecoilStopHandler();
void InitSDM_2_destroy_registerLeftHandSpellFireHandler();
void InitSDM_2_destroy_registerRightHandSpellFireHandler();
void InitSDM_2_destroy_registerVoiceSpellFireHandler();
void InitSDM_2_destroy_registerLeftHandSpellCastHandler();
void InitSDM_2_destroy_registerRightHandSpellCastHandler();
void InitSDM_2_destroy_registerVoiceSpellCastHandler();
void InitSDM_2_destroy_registerWeaponBeginDrawHandler();
void InitSDM_2_destroy_registerWeaponBeginSheatheHandler();
void InitSDM_2_destroy_registerWeaponDrawHandler();
void InitSDM_2_destroy_registerWeaponSheatheHandler();
void InitSDM_2_destroy_registerCameraOverrideStartHandler();
void InitSDM_2_destroy_registerCameraOverrideStopHandler();
void InitSDM_2_destroy_registerHitFrameHandler();
void InitSDM_2_destroy_registerAnticipateAttackHandler();
void InitSDM_2_destroy_registerStaggeredStopHandler();
void InitSDM_2_destroy_registerChairEnterHandler();
void InitSDM_2_destroy_registerBedEnterHandler();
void InitSDM_2_destroy_registerChairFurnitureExitHandler();
void InitSDM_2_destroy_registerBedFurnitureExitHandler();
void InitSDM_2_destroy_registerPlayerChairEnterHandler();
void InitSDM_2_destroy_registerPlayerTerminalEnterHandler();
void InitSDM_2_destroy_registerPlayerBedEnterHandler();
void InitSDM_2_destroy_registerPlayerFurnitureExitHandler();
void InitSDM_2_destroy_registerKillActorHandler();
void InitSDM_2_destroy_registerFlightTakeOffHandler();
void InitSDM_2_destroy_registerFlightCruisingHandler();
void InitSDM_2_destroy_registerFlightHoveringHandler();
void InitSDM_2_destroy_registerFlightLandingHandler();
void InitSDM_2_destroy_registerFlightPerchingHandler();
void InitSDM_2_destroy_registerFlightLandHandler();
void InitSDM_2_destroy_registerFlightLandEndHandler();
void InitSDM_2_destroy_registerFlightActionHandler();
void InitSDM_2_destroy_registerFlightActionEntryEndHandler();
void InitSDM_2_destroy_registerFlightActionEndHandler();
void InitSDM_2_destroy_registerFlightActionGrabHandler();
void InitSDM_2_destroy_registerFlightActionReleaseHandler();
void InitSDM_2_destroy_registerFlightCrashLandStartHandler();
void InitSDM_2_destroy_registerHeadTrackingOnHandler();
void InitSDM_2_destroy_registerHeadTrackingOffHandler();
void InitSDM_2_destroy_registerBowDrawnHandler();
void InitSDM_2_destroy_registerBowReleaseHandler();
void InitSDM_2_destroy_registerArrowAttachHandler();
void InitSDM_2_destroy_registerArrowDetachHandler();
void InitSDM_2_destroy_registerBowZoomStartHandler();
void InitSDM_2_destroy_registerBowZoomStopHandler();
void InitSDM_2_destroy_registerInterruptCastHandler();
void InitSDM_2_destroy_registerEndSummonAnimationHandler();
void InitSDM_2_destroy_registerPickNewIdleHandler();
void InitSDM_2_destroy_registerDeathStopHandler();
void InitSDM_2_destroy_registerActionActivateDoneHandler();
void InitSDM_2_destroy_registerStopMountCameraHandler();
void InitSDM_2_destroy_registerKillMoveStartHandler();
void InitSDM_2_destroy_registerKillMoveEndHandler();
void InitSDM_2_destroy_registerPairedStopHandler();
void InitSDM_2_destroy_registerCameraShakeHandler();
void InitSDM_2_destroy_registerDeathEmoteHandler();
void InitSDM_2_destroy_registerMotionDrivenHandler();
void InitSDM_2_destroy_registerAnimationDrivenHandler();
void InitSDM_2_destroy_registerAllowRotationHandler();
void InitSDM_2_destroy_registerAddRagdollHandler();
void InitSDM_2_destroy_registerRemRagdollHandler();
void InitSDM_2_destroy_registerRemCharConHandler();
void InitSDM_2_destroy_registerGetUpStartHandler();
void InitSDM_2_destroy_registerGetUpEndHandler();
void InitSDM_2_destroy_registerRagdollAndGetUpHandler();
void InitSDM_2_destroy_registerMountDismountEndHandler();
void InitSDM_2_destroy_registerEnableCharacterBumperHandler();
void InitSDM_2_destroy_registerDisableCharacterBumperHandler();
void InitSDM_2_destroy_registerEnableCollisionHandler();
void InitSDM_2_destroy_registerDisableCollisionHandler();
void InitSDM_2_destroy_registerStartFloatingHandler();
void InitSDM_2_destroy_registerStopFloatingHandler();
void InitSDM_2_destroy_registerAnimationObjectLoadHandler();
void InitSDM_2_destroy_registerAnimationObjectDrawHandler();
void InitSDM_2_destroy_registerEnableCharacterPitchHandlerr();
void InitSDM_2_destroy_registerDisableCharacterPitchHandlerr();
void InitSDM_2_destroy_registerJumpHandler();
void InitSDM_2_destroy_registerIdleDialogueEnterHandler();
void InitSDM_2_destroy_registerDialogueExitHandler();
void InitSDM_2_destroy_registerAnimatedCameraStartHandler();
void InitSDM_2_destroy_registerAnimatedCameraDeltaStartHandler();
void InitSDM_2_destroy_registerAnimatedCameraEndHandler();
void InitSDM_2_destroy_registerNPCAttachHandler();
void InitSDM_2_destroy_registerNPCDetachHandler();
void InitSDM_2_destroy_registerPitchOverrideStartHandler();
void InitSDM_2_destroy_registerPitchOverrideEndHandler();
void InitSDM_2_destroy_registerZeroPitchHandler();
void InitSDM_2_destroy_weaponFireHandler();
void InitSDM_2_destroy_reloadStateChangeHandler();
void InitSDM_2_destroy_reloadCompleteHandler();
void InitSDM_2_destroy_sightedStateChangeHandler();
void InitSDM_2_destroy_PlayerSightedStateChangeHandler();
void InitSDM_2_destroy_attackStateChangeHandler();
void InitSDM_2_destroy_attackStateChangeHandler0();
void InitSDM_2_destroy_attackStateChangeHandler1();
void InitSDM_2_destroy_attackStateChangeHandler2();
void InitSDM_2_destroy_attackStateChangeHandler3();
void InitSDM_2_destroy_attackStateChangeHandler4();
void InitSDM_2_destroy_relaxedStateChangeHandler();
void InitSDM_2_destroy_alertStateChangeHandler();
void InitSDM_2_destroy_readyStateChangeHandler();
void InitSDM_2_destroy_gunDownStateChangeHandler();
void InitSDM_2_destroy_sneakStateChangeHandler();
void InitSDM_2_destroy_playerSneakStateChangeHandler();
void InitSDM_2_destroy_registerLoopingActivateHandler();
void InitSDM_2_destroy_registerReevaluateGraphStateHandler();
void InitSDM_2_destroy_registerUncullBoneHandler();
void InitSDM_2_destroy_registerCullFurnitureBoneHandler();
void InitSDM_2_destroy_registerUncullFurnitureBoneHandler();
void InitSDM_2_destroy_registerCullWeaponsHandler();
void InitSDM_2_destroy_registerUncullWeaponsHandler();
void InitSDM_2_destroy_registerHeadTrackingRotationOnHandler();
void InitSDM_2_destroy_registerHeadTrackingRotationOffHandler();
void InitSDM_2_destroy_registerIdleFlavorHandler();
void InitSDM_2_destroy_registerPerformActivationHandler();
void InitSDM_2_destroy_registerAttachReferenceHandler();
void InitSDM_2_destroy_registerPipboyBootSequenceHandler();
void InitSDM_2_destroy_registerHolotapeLoadedHandler();
void InitSDM_2_destroy_registerFaceEmotionalIdleHandler();
void InitSDM_2_destroy_registerUseStimpakHandler();
void InitSDM_2_destroy_registerUseStealthBoyHandler();
void InitSDM_2_destroy_registerAwakeSoundFadeHandler();
void InitSDM_2_destroy_registerAwakeSoundStopHandler();
void InitSDM_2_destroy_registerAwakeSoundPauseHandler();
void InitSDM_2_destroy_registerAwakeSoundResumeHandler();
void InitSDM_2_destroy_registerPairedAttackDialogueHandler();
void InitSDM_2_destroy_registerWeaponAttachHandler();
void InitSDM_2_destroy_registerWeaponDetachHandler();
void InitSDM_2_destroy_registerStartPCapVoiceHandler();
void InitSDM_2_destroy_registerEjectShellCasingHandler();
void InitSDM_2_destroy_registerSandManKillHandler();
void InitSDM_2_destroy_registerKnockdownHandler();
void InitSDM_2_destroy_registerKnockdownTargetHandler();
void InitSDM_2_destroy_registerSyncDeferDeathHandler();
void InitSDM_2_destroy_registerSyncEarlyExitHandler();
void InitSDM_2_destroy_registerDoNotInterruptAnimationHandler();
void InitSDM_2_destroy_registerPlayerFastEquipSoundHandler();
void InitSDM_2_destroy_registerDesyncInteractionHandler();
void InitSDM_2_destroy_registerUpdateSightedHandler();

template <uint32_t Mask>
inline void RegisterHandler(uint32_t& flags, HandlerRegistration& storage, const char* text,
                            const void* const* factoryDispatch, const void* const* creatorDispatch,
                            void (*cleanup)())
{
    const uint32_t state = flags;
    if ((state & Mask) == 0) {
        flags = state | Mask;
        HandlerName name;
        const HandlerName& handlerName = *BSFixedString_ctor(&name, text);
        storage.dispatch = factoryDispatch;
        HandlerRegistration* registration = &storage;
        HandlerRegistry* registry = &BSTSingletonImplicit_QInstance()->handlers;
        BSTScatterTableBase_SetAtImpl(registry, handlerName, &registration);
        storage.dispatch = creatorDispatch;
        BSFixedString_dtor(&name);
        atexit_f(cleanup);
    }
}

typedef HandlerRegistration* (*FactoryConstructor)(HandlerRegistration*, const HandlerName&);

template <uint32_t Mask, FactoryConstructor Construct>
inline void RegisterHandler(uint32_t& flags, HandlerRegistration& storage, const char* text,
                            void (*cleanup)())
{
    const uint32_t state = flags;
    if ((state & Mask) == 0) {
        flags = state | Mask;
        {
            HandlerName name;
            Construct(&storage, *BSFixedString_ctor(&name, text));
            BSFixedString_dtor(&name);
        }
        atexit_f(cleanup);
    }
}

void AnimationEventHandlers_InitSDM()
{
    RegisterHandler<0x1u>(
        DAT_145ad6280, registerWeaponSwingHandler_f, "WeaponSwingHandler",
        DAT_142d4cc38, DAT_142d4cc58, InitSDM_2_destroy_registerWeaponSwingHandler);
    RegisterHandler<0x2u>(
        DAT_145ad6280, registerAttackWinStartHandler_f, "AttackWinStartHandler",
        DAT_142d4ccb0, DAT_142d4ccd0, InitSDM_2_destroy_registerAttackWinStartHandler);
    RegisterHandler<0x4u>(
        DAT_145ad6280, registerAttackWinEndHandler_f, "AttackWinEndHandler",
        DAT_142d4cd28, DAT_142d4cd48, InitSDM_2_destroy_registerAttackWinEndHandler);
    RegisterHandler<0x8u>(
        DAT_145ad6280, registerAttackStopHandler_f, "AttackStopHandler",
        DAT_142d4cda0, DAT_142d4cdc0, InitSDM_2_destroy_registerAttackStopHandler);
    RegisterHandler<0x10u>(
        DAT_145ad6280, registerRecoilStopHandler_f, "RecoilStopHandler",
        DAT_142d4ce18, DAT_142d4ce38, InitSDM_2_destroy_registerRecoilStopHandler);
    RegisterHandler<0x20u>(
        DAT_145ad6280, registerLeftHandSpellFireHandler_f, "LeftHandSpellFireHandler",
        DAT_142d4ce90, DAT_142d4ceb0, InitSDM_2_destroy_registerLeftHandSpellFireHandler);
    RegisterHandler<0x40u>(
        DAT_145ad6280, registerRightHandSpellFireHandler_f, "RightHandSpellFireHandler",
        DAT_142d4cf10, DAT_142d4cf30, InitSDM_2_destroy_registerRightHandSpellFireHandler);
    RegisterHandler<0x80u>(
        DAT_145ad6280, registerVoiceSpellFireHandler_f, "VoiceSpellFireHandler",
        DAT_142d4cf90, DAT_142d4cfb0, InitSDM_2_destroy_registerVoiceSpellFireHandler);
    RegisterHandler<0x100u>(
        DAT_145ad6280, registerLeftHandSpellCastHandler_f, "LeftHandSpellCastHandler",
        DAT_142d4d008, DAT_142d4d028, InitSDM_2_destroy_registerLeftHandSpellCastHandler);
    RegisterHandler<0x200u>(
        DAT_145ad6280, registerRightHandSpellCastHandler_f, "RightHandSpellCastHandler",
        DAT_142d4d088, DAT_142d4d0a8, InitSDM_2_destroy_registerRightHandSpellCastHandler);
    RegisterHandler<0x400u>(
        DAT_145ad6280, registerVoiceSpellCastHandler_f, "VoiceSpellCastHandler",
        DAT_142d4d108, DAT_142d4d128, InitSDM_2_destroy_registerVoiceSpellCastHandler);
    RegisterHandler<0x800u>(
        DAT_145ad6280, registerWeaponBeginDrawHandler_f, "WeaponBeginDrawHandler",
        DAT_142d4d180, DAT_142d4d1a0, InitSDM_2_destroy_registerWeaponBeginDrawHandler);
    RegisterHandler<0x1000u>(
        DAT_145ad6280, registerWeaponBeginSheatheHandler_f, "WeaponBeginSheatheHandler",
        DAT_142d4d1f8, DAT_142d4d218, InitSDM_2_destroy_registerWeaponBeginSheatheHandler);
    RegisterHandler<0x2000u>(
        DAT_145ad6280, registerWeaponDrawHandler_f, "WeaponDrawHandler",
        DAT_142d4d278, DAT_142d4d298, InitSDM_2_destroy_registerWeaponDrawHandler);
    RegisterHandler<0x4000u>(
        DAT_145ad6280, registerWeaponSheatheHandler_f, "WeaponSheatheHandler",
        DAT_142d4d2f0, DAT_142d4d310, InitSDM_2_destroy_registerWeaponSheatheHandler);
    RegisterHandler<0x8000u>(
        DAT_145ad6280, registerCameraOverrideStartHandler_f, "CameraOverrideStartHandler",
        DAT_142d4d368, DAT_142d4d388, InitSDM_2_destroy_registerCameraOverrideStartHandler);
    RegisterHandler<0x10000u>(
        DAT_145ad6280, registerCameraOverrideStopHandler_f, "CameraOverrideStopHandler",
        DAT_142d4d3e8, DAT_142d4d408, InitSDM_2_destroy_registerCameraOverrideStopHandler);
    RegisterHandler<0x20000u>(
        DAT_145ad6280, registerHitFrameHandler_f, "HitFrameHandler",
        DAT_142d4d468, DAT_142d4d488, InitSDM_2_destroy_registerHitFrameHandler);
    RegisterHandler<0x40000u>(
        DAT_145ad6280, registerAnticipateAttackHandler_f, "AnticipateAttackHandler",
        DAT_142d4d4d8, DAT_142d4d4f8, InitSDM_2_destroy_registerAnticipateAttackHandler);
    RegisterHandler<0x80000u>(
        DAT_145ad6280, registerStaggeredStopHandler_f, "StaggeredStopHandler",
        DAT_142d4d550, DAT_142d4d570, InitSDM_2_destroy_registerStaggeredStopHandler);
    RegisterHandler<0x100000u>(
        DAT_145ad6280, registerChairEnterHandler_f, "ChairEnterHandler",
        DAT_142d4d5c8, DAT_142d4d5e8, InitSDM_2_destroy_registerChairEnterHandler);
    RegisterHandler<0x200000u>(
        DAT_145ad6280, registerBedEnterHandler_f, "BedEnterHandler",
        DAT_142d4d640, DAT_142d4d660, InitSDM_2_destroy_registerBedEnterHandler);
    RegisterHandler<0x400000u>(
        DAT_145ad6280, registerChairFurnitureExitHandler_f, "ChairFurnitureExitHandler",
        DAT_142d4d6b0, DAT_142d4d6d0, InitSDM_2_destroy_registerChairFurnitureExitHandler);
    RegisterHandler<0x800000u>(
        DAT_145ad6280, registerBedFurnitureExitHandler_f, "BedFurnitureExitHandler",
        DAT_142d4d730, DAT_142d4d750, InitSDM_2_destroy_registerBedFurnitureExitHandler);
    RegisterHandler<0x1000000u>(
        DAT_145ad6280, registerPlayerChairEnterHandler_f, "PlayerChairEnterHandler",
        DAT_142d4d7a8, DAT_142d4d7c8, InitSDM_2_destroy_registerPlayerChairEnterHandler);
    RegisterHandler<0x2000000u>(
        DAT_145ad6280, registerPlayerTerminalEnterHandler_f, "PlayerTerminalEnterHandler",
        DAT_142d4d820, DAT_142d4d840, InitSDM_2_destroy_registerPlayerTerminalEnterHandler);
    RegisterHandler<0x4000000u>(
        DAT_145ad6280, registerPlayerBedEnterHandler_f, "PlayerBedEnterHandler",
        DAT_142d4d8a0, DAT_142d4d8c0, InitSDM_2_destroy_registerPlayerBedEnterHandler);
    RegisterHandler<0x8000000u>(
        DAT_145ad6280, registerPlayerFurnitureExitHandler_f, "PlayerFurnitureExitHandler",
        DAT_142d4d918, DAT_142d4d938, InitSDM_2_destroy_registerPlayerFurnitureExitHandler);
    RegisterHandler<0x10000000u>(
        DAT_145ad6280, registerKillActorHandler_f, "KillActorHandler",
        DAT_142d4d998, DAT_142d4d9b8, InitSDM_2_destroy_registerKillActorHandler);
    RegisterHandler<0x20000000u>(
        DAT_145ad6280, registerFlightTakeOffHandler_f, "FlightTakeOffHandler",
        DAT_142d4da10, DAT_142d4da30, InitSDM_2_destroy_registerFlightTakeOffHandler);
    RegisterHandler<0x40000000u>(
        DAT_145ad6280, registerFlightCruisingHandler_f, "FlightCruisingHandler",
        DAT_142d4da88, DAT_142d4daa8, InitSDM_2_destroy_registerFlightCruisingHandler);
    RegisterHandler<0x80000000u>(
        DAT_145ad6280, registerFlightHoveringHandler_f, "FlightHoveringHandler",
        DAT_142d4db00, DAT_142d4db20, InitSDM_2_destroy_registerFlightHoveringHandler);
    RegisterHandler<0x1u>(
        DAT_145ad6388, registerFlightLandingHandler_f, "FlightLandingHandler",
        DAT_142d4db78, DAT_142d4db98, InitSDM_2_destroy_registerFlightLandingHandler);
    RegisterHandler<0x2u>(
        DAT_145ad6388, registerFlightPerchingHandler_f, "FlightPerchingHandler",
        DAT_142d4dbf0, DAT_142d4dc10, InitSDM_2_destroy_registerFlightPerchingHandler);
    RegisterHandler<0x4u>(
        DAT_145ad6388, registerFlightLandHandler_f, "FlightLandHandler",
        DAT_142d4dc68, DAT_142d4dc88, InitSDM_2_destroy_registerFlightLandHandler);
    RegisterHandler<0x8u>(
        DAT_145ad6388, registerFlightLandEndHandler_f, "FlightLandEndHandler",
        DAT_142d4dce0, DAT_142d4dd00, InitSDM_2_destroy_registerFlightLandEndHandler);
    RegisterHandler<0x10u>(
        DAT_145ad6388, registerFlightActionHandler_f, "FlightActionHandler",
        DAT_142d4dd58, DAT_142d4dd78, InitSDM_2_destroy_registerFlightActionHandler);
    RegisterHandler<0x20u>(
        DAT_145ad6388, registerFlightActionEntryEndHandler_f, "FlightActionEntryEndHandler",
        DAT_142d4ddd0, DAT_142d4ddf0, InitSDM_2_destroy_registerFlightActionEntryEndHandler);
    RegisterHandler<0x40u>(
        DAT_145ad6388, registerFlightActionEndHandler_f, "FlightActionEndHandler",
        DAT_142d4de50, DAT_142d4de70, InitSDM_2_destroy_registerFlightActionEndHandler);
    RegisterHandler<0x80u>(
        DAT_145ad6388, registerFlightActionGrabHandler_f, "FlightActionGrabHandler",
        DAT_142d4dec8, DAT_142d4dee8, InitSDM_2_destroy_registerFlightActionGrabHandler);
    RegisterHandler<0x100u>(
        DAT_145ad6388, registerFlightActionReleaseHandler_f, "FlightActionReleaseHandler",
        DAT_142d4df40, DAT_142d4df60, InitSDM_2_destroy_registerFlightActionReleaseHandler);
    RegisterHandler<0x200u>(
        DAT_145ad6388, registerFlightCrashLandStartHandler_f, "FlightCrashLandStartHandler",
        DAT_142d4dfc0, DAT_142d4dfe0, InitSDM_2_destroy_registerFlightCrashLandStartHandler);
    RegisterHandler<0x400u>(
        DAT_145ad6388, registerHeadTrackingOnHandler_f, "HeadTrackingOnHandler",
        DAT_142d4e040, DAT_142d4e060, InitSDM_2_destroy_registerHeadTrackingOnHandler);
    RegisterHandler<0x800u>(
        DAT_145ad6388, registerHeadTrackingOffHandler_f, "HeadTrackingOffHandler",
        DAT_142d4e0b8, DAT_142d4e0d8, InitSDM_2_destroy_registerHeadTrackingOffHandler);
    RegisterHandler<0x1000u>(
        DAT_145ad6388, registerBowDrawnHandler_f, "BowDrawnHandler",
        DAT_142d4e130, DAT_142d4e150, InitSDM_2_destroy_registerBowDrawnHandler);
    RegisterHandler<0x2000u>(
        DAT_145ad6388, registerBowReleaseHandler_f, "BowReleaseHandler",
        DAT_142d4e1a0, DAT_142d4e1c0, InitSDM_2_destroy_registerBowReleaseHandler);
    RegisterHandler<0x4000u>(
        DAT_145ad6388, registerArrowAttachHandler_f, "arrowAttachHandler",
        DAT_142d4e218, DAT_142d4e238, InitSDM_2_destroy_registerArrowAttachHandler);
    RegisterHandler<0x8000u>(
        DAT_145ad6388, registerArrowDetachHandler_f, "arrowDetachHandler",
        DAT_142d4e290, DAT_142d4e2b0, InitSDM_2_destroy_registerArrowDetachHandler);
    RegisterHandler<0x10000u>(
        DAT_145ad6388, registerBowZoomStartHandler_f, "BowZoomStartHandler",
        DAT_142d4e308, DAT_142d4e328, InitSDM_2_destroy_registerBowZoomStartHandler);
    RegisterHandler<0x20000u>(
        DAT_145ad6388, registerBowZoomStopHandler_f, "BowZoomStopHandler",
        DAT_142d4e380, DAT_142d4e3a0, InitSDM_2_destroy_registerBowZoomStopHandler);
    RegisterHandler<0x40000u>(
        DAT_145ad6388, registerInterruptCastHandler_f, "InterruptCastHandler",
        DAT_142d4e3f8, DAT_142d4e418, InitSDM_2_destroy_registerInterruptCastHandler);
    RegisterHandler<0x80000u>(
        DAT_145ad6388, registerEndSummonAnimationHandler_f, "EndSummonAnimationHandler",
        DAT_142d4e470, DAT_142d4e490, InitSDM_2_destroy_registerEndSummonAnimationHandler);
    RegisterHandler<0x100000u>(
        DAT_145ad6388, registerPickNewIdleHandler_f, "PickNewIdleHandler",
        DAT_142d4e4f0, DAT_142d4e510, InitSDM_2_destroy_registerPickNewIdleHandler);
    RegisterHandler<0x200000u>(
        DAT_145ad6388, registerDeathStopHandler_f, "DeathStopHandler",
        DAT_142d4e568, DAT_142d4e588, InitSDM_2_destroy_registerDeathStopHandler);
    RegisterHandler<0x400000u>(
        DAT_145ad6388, registerActionActivateDoneHandler_f, "ActionActivateDoneHandler",
        DAT_142d4e5e0, DAT_142d4e600, InitSDM_2_destroy_registerActionActivateDoneHandler);
    RegisterHandler<0x800000u>(
        DAT_145ad6388, registerStopMountCameraHandler_f, "StopHorseCameraHandler",
        DAT_142d4e660, DAT_142d4e680, InitSDM_2_destroy_registerStopMountCameraHandler);
    RegisterHandler<0x1000000u>(
        DAT_145ad6388, registerKillMoveStartHandler_f, "KillMoveStartHandler",
        DAT_142d4e6d8, DAT_142d4e6f8, InitSDM_2_destroy_registerKillMoveStartHandler);
    RegisterHandler<0x2000000u>(
        DAT_145ad6388, registerKillMoveEndHandler_f, "KillMoveEndHandler",
        DAT_142d4e750, DAT_142d4e770, InitSDM_2_destroy_registerKillMoveEndHandler);
    RegisterHandler<0x4000000u>(
        DAT_145ad6388, registerPairedStopHandler_f, "PairedStopHandler",
        DAT_142d4e7c8, DAT_142d4e7e8, InitSDM_2_destroy_registerPairedStopHandler);
    RegisterHandler<0x8000000u>(
        DAT_145ad6388, registerCameraShakeHandler_f, "CameraShakeHandler",
        DAT_142d4e840, DAT_142d4e860, InitSDM_2_destroy_registerCameraShakeHandler);
    RegisterHandler<0x10000000u>(
        DAT_145ad6388, registerDeathEmoteHandler_f, "DeathEmoteHandler",
        DAT_142d4e8b8, DAT_142d4e8d8, InitSDM_2_destroy_registerDeathEmoteHandler);
    RegisterHandler<0x20000000u>(
        DAT_145ad6388, registerMotionDrivenHandler_f, "MotionDrivenHandler",
        DAT_142d4e930, DAT_142d4e950, InitSDM_2_destroy_registerMotionDrivenHandler);
    RegisterHandler<0x40000000u>(
        DAT_145ad6388, registerAnimationDrivenHandler_f, "AnimationDrivenHandler",
        DAT_142d4e9a8, DAT_142d4e9c8, InitSDM_2_destroy_registerAnimationDrivenHandler);
    RegisterHandler<0x80000000u>(
        DAT_145ad6388, registerAllowRotationHandler_f, "AllowRotationHandler",
        DAT_142d4ea20, DAT_142d4ea40, InitSDM_2_destroy_registerAllowRotationHandler);
    RegisterHandler<0x1u>(
        DAT_145ad6490, registerAddRagdollHandler_f, "AddRagdollHandler",
        DAT_142d4ea98, DAT_142d4eab8, InitSDM_2_destroy_registerAddRagdollHandler);
    RegisterHandler<0x2u>(
        DAT_145ad6490, registerRemRagdollHandler_f, "RemoveRagdollHandler",
        DAT_142d4eb10, DAT_142d4eb30, InitSDM_2_destroy_registerRemRagdollHandler);
    RegisterHandler<0x4u>(
        DAT_145ad6490, registerRemCharConHandler_f, "RemoveCharacterControllerHandler",
        DAT_142d4eb88, DAT_142d4eba8, InitSDM_2_destroy_registerRemCharConHandler);
    RegisterHandler<0x8u>(
        DAT_145ad6490, registerGetUpStartHandler_f, "GetUpStartHandler",
        DAT_142d4ec10, DAT_142d4ec30, InitSDM_2_destroy_registerGetUpStartHandler);
    RegisterHandler<0x10u>(
        DAT_145ad6490, registerGetUpEndHandler_f, "GetUpEndHandler",
        DAT_142d4ec88, DAT_142d4eca8, InitSDM_2_destroy_registerGetUpEndHandler);
    RegisterHandler<0x20u>(
        DAT_145ad6490, registerRagdollAndGetUpHandler_f, "RagdollAndGetUpHandler",
        DAT_142d4ecf8, DAT_142d4ed18, InitSDM_2_destroy_registerRagdollAndGetUpHandler);
    RegisterHandler<0x40u>(
        DAT_145ad6490, registerMountDismountEndHandler_f, "MountDismountEndHandler",
        DAT_142d4ed70, DAT_142d4ed90, InitSDM_2_destroy_registerMountDismountEndHandler);
    RegisterHandler<0x80u>(
        DAT_145ad6490, registerEnableCharacterBumperHandler_f, "EnableCharacterBumperHandler",
        DAT_142d4ede8, DAT_142d4ee08, InitSDM_2_destroy_registerEnableCharacterBumperHandler);
    RegisterHandler<0x100u>(
        DAT_145ad6490, registerDisableCharacterBumperHandler_f, "DisableCharacterBumperHandler",
        DAT_142d4ee68, DAT_142d4ee88, InitSDM_2_destroy_registerDisableCharacterBumperHandler);
    RegisterHandler<0x200u>(
        DAT_145ad6490, registerEnableCollisionHandler_f, "EnableCollisionHandler",
        DAT_142d4eee8, DAT_142d4ef08, InitSDM_2_destroy_registerEnableCollisionHandler);
    RegisterHandler<0x400u>(
        DAT_145ad6490, registerDisableCollisionHandler_f, "DisableCollisionHandler",
        DAT_142d4ef60, DAT_142d4ef80, InitSDM_2_destroy_registerDisableCollisionHandler);
    RegisterHandler<0x800u>(
        DAT_145ad6490, registerStartFloatingHandler_f, "StartFloatingHandler",
        DAT_142d4efd8, DAT_142d4eff8, InitSDM_2_destroy_registerStartFloatingHandler);
    RegisterHandler<0x1000u>(
        DAT_145ad6490, registerStopFloatingHandler_f, "StopFloatingHandler",
        DAT_142d4f050, DAT_142d4f070, InitSDM_2_destroy_registerStopFloatingHandler);
    RegisterHandler<0x2000u>(
        DAT_145ad6490, registerAnimationObjectLoadHandler_f, "AnimationObjectLoadHandler",
        DAT_142d4f0c8, DAT_142d4f0e8, InitSDM_2_destroy_registerAnimationObjectLoadHandler);
    RegisterHandler<0x4000u>(
        DAT_145ad6490, registerAnimationObjectDrawHandler_f, "AnimationObjectDrawHandler",
        DAT_142d4f148, DAT_142d4f168, InitSDM_2_destroy_registerAnimationObjectDrawHandler);
    RegisterHandler<0x8000u>(
        DAT_145ad6490, registerEnableCharacterPitchHandlerr_f, "EnableCharacterPitchHandler",
        DAT_142d4f1c8, DAT_142d4f1e8, InitSDM_2_destroy_registerEnableCharacterPitchHandlerr);
    RegisterHandler<0x10000u>(
        DAT_145ad6490, registerDisableCharacterPitchHandlerr_f, "DisableCharacterPitchHandler",
        DAT_142d4f248, DAT_142d4f268, InitSDM_2_destroy_registerDisableCharacterPitchHandlerr);
    RegisterHandler<0x20000u>(
        DAT_145ad6490, registerJumpHandler_f, "JumpAnimEventHandler",
        DAT_142d4f2c8, DAT_142d4f2e8, InitSDM_2_destroy_registerJumpHandler);
    RegisterHandler<0x40000u>(
        DAT_145ad6490, registerIdleDialogueEnterHandler_f, "IdleDialogueEnterHandler",
        DAT_142d4f340, DAT_142d4f360, InitSDM_2_destroy_registerIdleDialogueEnterHandler);
    RegisterHandler<0x80000u>(
        DAT_145ad6490, registerDialogueExitHandler_f, "IdleDialogueExitHandler",
        DAT_142d4f3c0, DAT_142d4f3e0, InitSDM_2_destroy_registerDialogueExitHandler);
    RegisterHandler<0x100000u>(
        DAT_145ad6490, registerAnimatedCameraStartHandler_f, "AnimatedCameraStartHandler",
        DAT_142d4f438, DAT_142d4f458, InitSDM_2_destroy_registerAnimatedCameraStartHandler);
    RegisterHandler<0x200000u>(
        DAT_145ad6490, registerAnimatedCameraDeltaStartHandler_f, "AnimatedCameraDeltaStartHandler",
        DAT_142d4f4b8, DAT_142d4f4d8, InitSDM_2_destroy_registerAnimatedCameraDeltaStartHandler);
    RegisterHandler<0x400000u>(
        DAT_145ad6490, registerAnimatedCameraEndHandler_f, "AnimatedCameraEndHandler",
        DAT_142d4f538, DAT_142d4f558, InitSDM_2_destroy_registerAnimatedCameraEndHandler);
    RegisterHandler<0x800000u>(
        DAT_145ad6490, registerNPCAttachHandler_f, "NPCAttachHandler",
        DAT_142d4f5b8, DAT_142d4f5d8, InitSDM_2_destroy_registerNPCAttachHandler);
    RegisterHandler<0x1000000u>(
        DAT_145ad6490, registerNPCDetachHandler_f, "NPCDetachHandler",
        DAT_142d4f630, DAT_142d4f650, InitSDM_2_destroy_registerNPCDetachHandler);
    RegisterHandler<0x2000000u>(
        DAT_145ad6490, registerPitchOverrideStartHandler_f, "PitchOverrideStartHandler",
        DAT_142d4f6a8, DAT_142d4f6c8, InitSDM_2_destroy_registerPitchOverrideStartHandler);
    RegisterHandler<0x4000000u>(
        DAT_145ad6490, registerPitchOverrideEndHandler_f, "PitchOverrideEndHandler",
        DAT_142d4f728, DAT_142d4f748, InitSDM_2_destroy_registerPitchOverrideEndHandler);
    RegisterHandler<0x8000000u>(
        DAT_145ad6490, registerZeroPitchHandler_f, "ZeroPitchHandler",
        DAT_142d4f7a0, DAT_142d4f7c0, InitSDM_2_destroy_registerZeroPitchHandler);
    RegisterHandler<0x10000000u>(
        DAT_145ad6490, weaponFireHandler_f, "WeaponFireHandler",
        DAT_142d4f818, DAT_142d4f838, InitSDM_2_destroy_weaponFireHandler);
    RegisterHandler<0x20000000u>(
        DAT_145ad6490, reloadStateChangeHandler_f, "ReloadStateChangeHandler",
        DAT_142d4f890, DAT_142d4f8b0, InitSDM_2_destroy_reloadStateChangeHandler);
    RegisterHandler<0x40000000u>(
        DAT_145ad6490, reloadCompleteHandler_f, "ReloadCompleteHandler",
        DAT_142d4f910, DAT_142d4f930, InitSDM_2_destroy_reloadCompleteHandler);
    RegisterHandler<0x80000000u>(
        DAT_145ad6490, sightedStateChangeHandler_f, "SightedStateChangeHandler",
        DAT_142d4f988, DAT_142d4f9a8, InitSDM_2_destroy_sightedStateChangeHandler);
    RegisterHandler<0x1u>(
        DAT_145ad6598, PlayerSightedStateChangeHandler_f, "PlayerSightedStateChangeHandler",
        DAT_142d4fa08, DAT_142d4fa28, InitSDM_2_destroy_PlayerSightedStateChangeHandler);
    RegisterHandler<0x2u>(
        DAT_145ad6598, attackStateChangeHandler_f, "AttackStateHandler",
        DAT_142d4fa88, DAT_142d4faa8, InitSDM_2_destroy_attackStateChangeHandler);
    RegisterHandler<0x4u>(
        DAT_145ad6598, attackStateChangeHandler0_f, "AttackStateHandler0",
        DAT_142d4fb00, DAT_142d4fb20, InitSDM_2_destroy_attackStateChangeHandler0);
    RegisterHandler<0x8u>(
        DAT_145ad6598, attackStateChangeHandler1_f, "AttackStateHandler1",
        DAT_142d4fb78, DAT_142d4fb98, InitSDM_2_destroy_attackStateChangeHandler1);
    RegisterHandler<0x10u>(
        DAT_145ad6598, attackStateChangeHandler2_f, "AttackStateHandler2",
        DAT_142d4fbf0, DAT_142d4fc10, InitSDM_2_destroy_attackStateChangeHandler2);
    RegisterHandler<0x20u, AutoRegisterCreator_ctor>(
        DAT_145ad6598, attackStateChangeHandler3_f, "AttackStateHandler3", InitSDM_2_destroy_attackStateChangeHandler3);
    RegisterHandler<0x40u, AutoRegisterCreator_ctor_2>(
        DAT_145ad6598, attackStateChangeHandler4_f, "AttackStateHandler4", InitSDM_2_destroy_attackStateChangeHandler4);
    RegisterHandler<0x80u, AutoRegisterCreator_ctor_3>(
        DAT_145ad6598, relaxedStateChangeHandler_f, "RelaxedStateChangeHandler", InitSDM_2_destroy_relaxedStateChangeHandler);
    RegisterHandler<0x100u, AutoRegisterCreator_ctor_4>(
        DAT_145ad6598, alertStateChangeHandler_f, "AlertStateChangeHandler", InitSDM_2_destroy_alertStateChangeHandler);
    RegisterHandler<0x200u, AutoRegisterCreator_ctor_5>(
        DAT_145ad6598, readyStateChangeHandler_f, "ReadyStateChangeHandler", InitSDM_2_destroy_readyStateChangeHandler);
    RegisterHandler<0x400u, AutoRegisterCreator_ctor_6>(
        DAT_145ad6598, gunDownStateChangeHandler_f, "GunDownStateChangeHandler", InitSDM_2_destroy_gunDownStateChangeHandler);
    RegisterHandler<0x800u, AutoRegisterCreator_ctor_7>(
        DAT_145ad6598, sneakStateChangeHandler_f, "SneakStateChangeHandler", InitSDM_2_destroy_sneakStateChangeHandler);
    RegisterHandler<0x1000u, AutoRegisterCreator_ctor_8>(
        DAT_145ad6598, playerSneakStateChangeHandler_f, "PlayerSneakStateChangeHandler", InitSDM_2_destroy_playerSneakStateChangeHandler);
    RegisterHandler<0x2000u, AutoRegisterCreator_ctor_9>(
        DAT_145ad6598, registerLoopingActivateHandler_f, "LoopingActivateHandler", InitSDM_2_destroy_registerLoopingActivateHandler);
    RegisterHandler<0x4000u, AutoRegisterCreator_ctor_10>(
        DAT_145ad6598, registerReevaluateGraphStateHandler_f, "ReevaluateGraphStateHandler", InitSDM_2_destroy_registerReevaluateGraphStateHandler);
    RegisterHandler<0x8000u, AutoRegisterCreator_ctor_11>(
        DAT_145ad6598, registerUncullBoneHandler_f, "UncullBoneHandler", InitSDM_2_destroy_registerUncullBoneHandler);
    RegisterHandler<0x10000u, AutoRegisterCreator_ctor_12>(
        DAT_145ad6598, registerCullFurnitureBoneHandler_f, "CullFurnitureBoneHandler", InitSDM_2_destroy_registerCullFurnitureBoneHandler);
    RegisterHandler<0x20000u, AutoRegisterCreator_ctor_13>(
        DAT_145ad6598, registerUncullFurnitureBoneHandler_f, "UncullFurnitureBoneHandler", InitSDM_2_destroy_registerUncullFurnitureBoneHandler);
    RegisterHandler<0x40000u, AutoRegisterCreator_ctor_14>(
        DAT_145ad6598, registerCullWeaponsHandler_f, "CullWeaponsHandler", InitSDM_2_destroy_registerCullWeaponsHandler);
    RegisterHandler<0x80000u, AutoRegisterCreator_ctor_15>(
        DAT_145ad6598, registerUncullWeaponsHandler_f, "UncullWeaponsHandler", InitSDM_2_destroy_registerUncullWeaponsHandler);
    RegisterHandler<0x100000u, AutoRegisterCreator_ctor_16>(
        DAT_145ad6598, registerHeadTrackingRotationOnHandler_f, "HeadTrackingRotationOnHandler", InitSDM_2_destroy_registerHeadTrackingRotationOnHandler);
    RegisterHandler<0x200000u, AutoRegisterCreator_ctor_17>(
        DAT_145ad6598, registerHeadTrackingRotationOffHandler_f, "HeadTrackingRotationOffHandler", InitSDM_2_destroy_registerHeadTrackingRotationOffHandler);
    RegisterHandler<0x400000u, AutoRegisterCreator_ctor_18>(
        DAT_145ad6598, registerIdleFlavorHandler_f, "IdleFlavorHandler", InitSDM_2_destroy_registerIdleFlavorHandler);
    RegisterHandler<0x800000u, AutoRegisterCreator_ctor_19>(
        DAT_145ad6598, registerPerformActivationHandler_f, "PerformActivationHandler", InitSDM_2_destroy_registerPerformActivationHandler);
    RegisterHandler<0x1000000u, AutoRegisterCreator_ctor_20>(
        DAT_145ad6598, registerAttachReferenceHandler_f, "AttachReferenceHandler", InitSDM_2_destroy_registerAttachReferenceHandler);
    RegisterHandler<0x2000000u, AutoRegisterCreator_ctor_21>(
        DAT_145ad6598, registerPipboyBootSequenceHandler_f, "PipboyBootSequenceHandler", InitSDM_2_destroy_registerPipboyBootSequenceHandler);
    RegisterHandler<0x4000000u, AutoRegisterCreator_ctor_22>(
        DAT_145ad6598, registerHolotapeLoadedHandler_f, "HolotapeLoadedHandler", InitSDM_2_destroy_registerHolotapeLoadedHandler);
    RegisterHandler<0x8000000u, AutoRegisterCreator_ctor_23>(
        DAT_145ad6598, registerFaceEmotionalIdleHandler_f, "FaceEmotionalIdleHandler", InitSDM_2_destroy_registerFaceEmotionalIdleHandler);
    RegisterHandler<0x10000000u, AutoRegisterCreator_ctor_24>(
        DAT_145ad6598, registerUseStimpakHandler_f, "UseStimpakHandler", InitSDM_2_destroy_registerUseStimpakHandler);
    RegisterHandler<0x20000000u, AutoRegisterCreator_ctor_25>(
        DAT_145ad6598, registerUseStealthBoyHandler_f, "UseStealthBoyHandler", InitSDM_2_destroy_registerUseStealthBoyHandler);
    RegisterHandler<0x40000000u, AutoRegisterCreator_ctor_26>(
        DAT_145ad6598, registerAwakeSoundFadeHandler_f, "AwakeSoundFadeHandler", InitSDM_2_destroy_registerAwakeSoundFadeHandler);
    RegisterHandler<0x80000000u, AutoRegisterCreator_ctor_27>(
        DAT_145ad6598, registerAwakeSoundStopHandler_f, "AwakeSoundStopHandler", InitSDM_2_destroy_registerAwakeSoundStopHandler);
    RegisterHandler<0x1u, AutoRegisterCreator_ctor_28>(
        DAT_145ad66a0, registerAwakeSoundPauseHandler_f, "AwakeSoundPauseHandler", InitSDM_2_destroy_registerAwakeSoundPauseHandler);
    RegisterHandler<0x2u, AutoRegisterCreator_ctor_29>(
        DAT_145ad66a0, registerAwakeSoundResumeHandler_f, "AwakeSoundResumeHandler", InitSDM_2_destroy_registerAwakeSoundResumeHandler);
    RegisterHandler<0x4u, AutoRegisterCreator_ctor_30>(
        DAT_145ad66a0, registerPairedAttackDialogueHandler_f, "PairedAttackDialogueHandler", InitSDM_2_destroy_registerPairedAttackDialogueHandler);
    RegisterHandler<0x8u, AutoRegisterCreator_ctor_31>(
        DAT_145ad66a0, registerWeaponAttachHandler_f, "WeaponAttachHandler", InitSDM_2_destroy_registerWeaponAttachHandler);
    RegisterHandler<0x10u, AutoRegisterCreator_ctor_32>(
        DAT_145ad66a0, registerWeaponDetachHandler_f, "WeaponDetachHandler", InitSDM_2_destroy_registerWeaponDetachHandler);
    RegisterHandler<0x20u, AutoRegisterCreator_ctor_33>(
        DAT_145ad66a0, registerStartPCapVoiceHandler_f, "StartPCapVoiceHandler", InitSDM_2_destroy_registerStartPCapVoiceHandler);
    RegisterHandler<0x40u, AutoRegisterCreator_ctor_34>(
        DAT_145ad66a0, registerEjectShellCasingHandler_f, "EjectShellCasingHandler", InitSDM_2_destroy_registerEjectShellCasingHandler);
    RegisterHandler<0x80u, AutoRegisterCreator_ctor_35>(
        DAT_145ad66a0, registerSandManKillHandler_f, "SandManKillHandler", InitSDM_2_destroy_registerSandManKillHandler);
    RegisterHandler<0x100u, AutoRegisterCreator_ctor_36>(
        DAT_145ad66a0, registerKnockdownHandler_f, "KnockdownHandler", InitSDM_2_destroy_registerKnockdownHandler);
    RegisterHandler<0x200u, AutoRegisterCreator_ctor_37>(
        DAT_145ad66a0, registerKnockdownTargetHandler_f, "KnockdownTargetHandler", InitSDM_2_destroy_registerKnockdownTargetHandler);
    RegisterHandler<0x400u, AutoRegisterCreator_ctor_38>(
        DAT_145ad66a0, registerSyncDeferDeathHandler_f, "SyncDeferDeathHandler", InitSDM_2_destroy_registerSyncDeferDeathHandler);
    RegisterHandler<0x800u, AutoRegisterCreator_ctor_39>(
        DAT_145ad66a0, registerSyncEarlyExitHandler_f, "SyncEarlyExitHandler", InitSDM_2_destroy_registerSyncEarlyExitHandler);
    RegisterHandler<0x1000u, AutoRegisterCreator_ctor_40>(
        DAT_145ad66a0, registerDoNotInterruptAnimationHandler_f, "DoNotInterruptAnimationHandler", InitSDM_2_destroy_registerDoNotInterruptAnimationHandler);
    RegisterHandler<0x2000u, AutoRegisterCreator_ctor_41>(
        DAT_145ad66a0, registerPlayerFastEquipSoundHandler_f, "PlayerFastEquipSoundHandler", InitSDM_2_destroy_registerPlayerFastEquipSoundHandler);
    RegisterHandler<0x4000u, AutoRegisterCreator_ctor_42>(
        DAT_145ad66a0, registerDesyncInteractionHandler_f, "DesyncInteractionHandler", InitSDM_2_destroy_registerDesyncInteractionHandler);
    RegisterHandler<0x8000u, AutoRegisterCreator_ctor_43>(
        DAT_145ad66a0, registerUpdateSightedHandler_f, "UpdateSightedHandler", InitSDM_2_destroy_registerUpdateSightedHandler);
}
}   // namespace f4m_140f67500

// @f4 0x140f6b2a0
// AttackWinStartHandler::executeHandler   animationeventhandlers.cpp:1270
namespace f4m_140f6b2b0 {
struct Tag {};

void GetMeleeEquipIndexFromPayload_f(void*, void*);
extern "C" __declspec(noalias) int Actor_GetAttackState(void*, int);
__declspec(noalias) void* Actor_SetAttackState(void*, int32_t, int);

uint8_t AttackWinStartHandler_executeHandler(void* apThis, void* arActor, Tag)
{
    int equipIndex;
    GetMeleeEquipIndexFromPayload_f(&equipIndex, arActor);
    Actor_SetAttackState(arActor, equipIndex, Actor_GetAttackState(arActor, equipIndex) > 8 ? 0xd : 4);
    return true;
}
}   // namespace f4m_140f6b2b0

// @f4 0x140f6b2f0
// AttackWinEndHandler::executeHandler   animationeventhandlers.cpp:1282
namespace f4m_140f6b300 {
class BSFixedString;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}

    unsigned int uiIndex;
};

// The attack states this function uses (names from the modding community's tables).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14
};

__declspec(noalias) BGSEquipIndex GetMeleeEquipIndexFromPayload_f();

// src: PC_PDB_2019 (Actor: its attack state functions)
class Actor
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const;
    void SetAttackState(BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM aeState);
};

// src: PC_PDB_2019 (AttackWinEndHandler)
class AttackWinEndHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// Ends the attack window: an attack in progress moves on to its follow-through (the bow's own one for bow states).
// src: PC_PDB_2019 0x140f6b300
bool AttackWinEndHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    const BGSEquipIndex equipIndex = GetMeleeEquipIndexFromPayload_f();
    const ATTACK_STATE_ENUM eState = arActor.GetAttackState(equipIndex);
    if (eState != ATTACK_STATE_NONE)
        arActor.SetAttackState(equipIndex, eState > ATTACK_STATE_BOW_DRAW ? ATTACK_STATE_BOW_FOLLOW_THROUGH : ATTACK_STATE_FOLLOW_THROUGH);
    return true;
}
}   // namespace f4m_140f6b300

// @f4 0x140f6b340
// AttackStopHandler::executeHandler   animationeventhandlers.cpp:1300
namespace f4m_140f6b350 {
/* Forward declarations */
struct AIProcess; // src: PDB 1.10.155
struct BSFixedString; // src: PDB 1.10.155
struct AttackStopHandler; // src: PDB 1.10.155

struct BGSEquipIndex { // src: PDB 1.10.155
    unsigned int uiIndex;
};

/* Actor minimal declaration — pCurrentProcess at offset 0x300 */
struct Actor { // src: PDB 1.10.155
    char pad_000[0x300];
    AIProcess *pCurrentProcess;
};

/* Callee declarations */
void __fastcall AIProcess_ClearAttackData(AIProcess *pCurrentProcess); // AIProcess::ClearAttackData // src: PDB 1.10.155
BGSEquipIndex* __fastcall GetMeleeEquipIndexFromPayload_f(BGSEquipIndex *outResult, Actor *arActor, const BSFixedString *arPayload); // GetMeleeEquipIndexFromPayload // src: PDB 1.10.155
void __fastcall Actor_SetAttackState(Actor *arActor, unsigned int uiIndex, int zero); // Actor::SetAttackState // src: PDB 1.10.155

char __fastcall AttackStopHandler_executeHandler(AttackStopHandler *pHandler, Actor *arActor, const BSFixedString *arPayload)
{
    AIProcess *pCurrentProcess = arActor->pCurrentProcess;
    if (pCurrentProcess != nullptr) {
        AIProcess_ClearAttackData(pCurrentProcess);
    }
    BGSEquipIndex meleeEquipIndex;
    BGSEquipIndex *pResult = GetMeleeEquipIndexFromPayload_f(&meleeEquipIndex, arActor, arPayload);
    Actor_SetAttackState(arActor, pResult->uiIndex, 0);
    return 1;
}
}   // namespace f4m_140f6b350

// @f4 0x140f6b3a0
// RecoilStopHandler::executeHandler   animationeventhandlers.cpp:1315
namespace f4m_140f6b3b0 {
class Actor;

class BSFixedString;

class RecoilStopHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct RecoilStopHandlerActorView {
    uint8_t unk000[0x134];
    uint32_t flags134;   // 134
};

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (RecoilStopHandler). It
// clears bits 0x40 and 0x80 of the actor's +0x134 flags and reports the event handled.
bool ExecuteHandler(RecoilStopHandler* handler, Actor& actor, const BSFixedString& tag)
{
    reinterpret_cast<RecoilStopHandlerActorView*>(&actor)->flags134 &= ~0xC0u;
    return true;
}
}   // namespace f4m_140f6b3b0

// @f4 0x140f6b3c0
// LeftHandSpellFireHandler::executeHandler   animationeventhandlers.cpp:1352
namespace f4m_140f6b3d0 {
class Arg1;
struct Result0;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual Result0* V124(unsigned int);
};

struct Result0
{
	char pad00[0x28];
	unsigned __int64 u28;
};

unsigned char MagicCaster_ReleaseCast(Result0*, unsigned int, unsigned char);

unsigned char LeftHandSpellFireHandler_executeHandler(void*, Arg1* apArg1)
{
	Result0* r0 = apArg1->V124(0);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u28)
	{
	unsigned char r1 = MagicCaster_ReleaseCast(v0, 0, 1);
	unsigned __int64 v1 = r1;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140f6b3d0

// @f4 0x140f6b410
// RightHandSpellFireHandler::executeHandler   animationeventhandlers.cpp:1362
namespace f4m_140f6b420 {
class Arg1;
struct Result0;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual Result0* V124(unsigned int);
};

struct Result0
{
	char pad00[0x28];
	unsigned __int64 u28;
};

unsigned char MagicCaster_ReleaseCast(Result0*, unsigned int, unsigned char);

unsigned char RightHandSpellFireHandler_executeHandler(void*, Arg1* apArg1)
{
	Result0* r0 = apArg1->V124(1);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u28)
	{
	unsigned char r1 = MagicCaster_ReleaseCast(v0, 0, 1);
	unsigned __int64 v1 = r1;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140f6b420

// @f4 0x140f6b460
// VoiceSpellFireHandler::executeHandler   animationeventhandlers.cpp:1373
namespace f4m_140f6b470 {
// src: PC_PDB_2019 0x140f6b470

class AIProcess;
class Actor;
class ActorValue;
class MagicCaster;
class TESBoundObject;
class TESShout;

enum VOICE_STATE {
    VOICE_STATE_DEFAULT = 0,
    VOICE_STATE_ATTACK = 1,
    VOICE_STATE_SPELL_READY = 4,
    VOICE_STATE_SPELL_FIRE = 5
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue {
public:
    char reserved[0x220];
    uint64_t index;
};

class TESShout {
public:
    enum VariationID {
        VARIATION_NONE = 0,
        VARIATION_SECOND = 1,
        VARIATION_THIRD = 2,
        VARIATION_FOURTH = 3
    };

    struct VariationData {
        float magnitude;
        char reserved[20];
    };

    VariationData variations[9];

    static void Rumble(VariationID aVariation);
};

class MagicCaster {
public:
    char reserved[0x28];
    TESBoundObject* pCurrentSpell;

    bool ReleaseCast(TESBoundObject* apTarget, bool abInstant);
};

class AIProcess {
public:
    VOICE_STATE GetCurrentVoiceState() const;
    void SetCurrentVoiceState(VOICE_STATE aState);
    TESShout::VariationID GetCurrentShoutVariation() const;
    TESShout* GetCurrentShout() const;
    void SetVoiceRecoveryTime(float aTime);
    void FinishCurrentShout(bool bInterrupt, const char* apReason);
};

class ActorVTableBase {
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual void unused15() = 0;
    virtual void unused16() = 0;
    virtual void unused17() = 0;
    virtual void unused18() = 0;
    virtual void unused19() = 0;
    virtual void unused20() = 0;
    virtual void unused21() = 0;
    virtual void unused22() = 0;
    virtual void unused23() = 0;
    virtual void unused24() = 0;
    virtual void unused25() = 0;
    virtual void unused26() = 0;
    virtual void unused27() = 0;
    virtual void unused28() = 0;
    virtual void unused29() = 0;
    virtual void unused30() = 0;
    virtual void unused31() = 0;
    virtual void unused32() = 0;
    virtual void unused33() = 0;
    virtual void unused34() = 0;
    virtual void unused35() = 0;
    virtual void unused36() = 0;
    virtual void unused37() = 0;
    virtual void unused38() = 0;
    virtual void unused39() = 0;
    virtual void unused40() = 0;
    virtual void unused41() = 0;
    virtual void unused42() = 0;
    virtual void unused43() = 0;
    virtual void unused44() = 0;
    virtual void unused45() = 0;
    virtual void unused46() = 0;
    virtual void unused47() = 0;
    virtual void unused48() = 0;
    virtual void unused49() = 0;
    virtual void unused50() = 0;
    virtual void unused51() = 0;
    virtual void unused52() = 0;
    virtual void unused53() = 0;
    virtual void unused54() = 0;
    virtual void unused55() = 0;
    virtual void unused56() = 0;
    virtual void unused57() = 0;
    virtual void unused58() = 0;
    virtual void unused59() = 0;
    virtual void unused60() = 0;
    virtual void unused61() = 0;
    virtual void unused62() = 0;
    virtual void unused63() = 0;
    virtual void unused64() = 0;
    virtual void unused65() = 0;
    virtual void unused66() = 0;
    virtual void unused67() = 0;
    virtual void unused68() = 0;
    virtual void unused69() = 0;
    virtual void unused70() = 0;
    virtual void unused71() = 0;
    virtual void unused72() = 0;
    virtual void unused73() = 0;
    virtual void unused74() = 0;
    virtual void unused75() = 0;
    virtual void unused76() = 0;
    virtual void unused77() = 0;
    virtual void unused78() = 0;
    virtual void unused79() = 0;
    virtual void unused80() = 0;
    virtual void unused81() = 0;
    virtual void unused82() = 0;
    virtual void unused83() = 0;
    virtual void unused84() = 0;
    virtual void unused85() = 0;
    virtual void unused86() = 0;
    virtual void unused87() = 0;
    virtual void unused88() = 0;
    virtual void unused89() = 0;
    virtual void unused90() = 0;
    virtual void unused91() = 0;
    virtual void unused92() = 0;
    virtual void unused93() = 0;
    virtual void unused94() = 0;
    virtual void unused95() = 0;
    virtual void unused96() = 0;
    virtual void unused97() = 0;
    virtual void unused98() = 0;
    virtual void unused99() = 0;
    virtual void unused100() = 0;
    virtual void unused101() = 0;
    virtual void unused102() = 0;
    virtual void unused103() = 0;
    virtual void unused104() = 0;
    virtual void unused105() = 0;
    virtual void unused106() = 0;
    virtual void unused107() = 0;
    virtual void unused108() = 0;
    virtual void unused109() = 0;
    virtual void unused110() = 0;
    virtual void unused111() = 0;
    virtual void unused112() = 0;
    virtual void unused113() = 0;
    virtual void unused114() = 0;
    virtual void unused115() = 0;
    virtual void unused116() = 0;
    virtual void unused117() = 0;
    virtual void unused118() = 0;
    virtual void unused119() = 0;
    virtual void unused120() = 0;
    virtual void unused121() = 0;
    virtual void unused122() = 0;
    virtual void unused123() = 0;
    virtual MagicCaster* GetMagicCaster(int aType) = 0;
};

class ActorValueOwner {
public:
    virtual void unused0() = 0;
    virtual float GetActorValue(uint64_t aIndex) = 0;
};

class ActorBase : public ActorVTableBase {
public:
    char reserved[0x50];
};

class Actor : public ActorBase, public ActorValueOwner {
public:
    char reserved[0x2a0];
    AIProcess* pCurrentProcess;
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern const char DAT_142d510e0[];

class VoiceSpellFireHandler {
protected:
    virtual bool executeHandler(Actor& arActor, BSFixedString const& arEventName);
};

bool VoiceSpellFireHandler::executeHandler(Actor& arActor, BSFixedString const&)
{
    AIProcess* pProcess = arActor.pCurrentProcess;
    if (!pProcess)
        return false;
    if (pProcess->GetCurrentVoiceState() != VOICE_STATE_SPELL_READY)
        return false;

    MagicCaster* pCaster = arActor.GetMagicCaster(2);
    if (!pCaster || !pCaster->pCurrentSpell || !pCaster->ReleaseCast(nullptr, true)) {
        pProcess->FinishCurrentShout(false, DAT_142d510e0);
        return false;
    }

    pProcess->SetCurrentVoiceState(VOICE_STATE_SPELL_FIRE);
    TESShout::VariationID variation = pProcess->GetCurrentShoutVariation();
    TESShout* pShout = pProcess->GetCurrentShout();

    float magnitude;
    if (static_cast<unsigned int>(variation) <= 3)
        magnitude = pShout->variations[static_cast<int>(variation) + 5].magnitude;
    else
        magnitude = 0.0f;

    ActorValue& value = BSTSingletonImplicit<ActorValue>::QInstance();
    ActorValueOwner& owner = arActor;
    float recovery = owner.GetActorValue(value.index) * magnitude;
    pProcess->SetVoiceRecoveryTime(recovery);

    if (&arActor == TESObjectREFR_pPlayerRefr)
        TESShout::Rumble(variation);
    return true;
}
}   // namespace f4m_140f6b470

// @f4 0x140f6b580
// LeftHandSpellCastHandler::executeHandler   animationeventhandlers.cpp:1411
namespace f4m_140f6b590 {
extern "C" void MagicCaster_StartCharge(void* a1);

struct ObjVtbl;

struct Obj
{
    ObjVtbl* m_pVtbl;
    char pad008[0x20];
    void* m_p28;
    unsigned int m_u30;
};

struct ObjVtbl
{
    char pad000[0x3e0];
    Obj* (*m_pfn3e0)(Obj* aSelf, int aFlags);
};

bool LeftHandSpellCastHandler_executeHandler(void* self, Obj* a2)
{
    Obj* r = a2->m_pVtbl->m_pfn3e0(a2, 0);
    if (r != NULL && r->m_u30 == 1)
    {
        MagicCaster_StartCharge(r);
        return r->m_p28 ? true : false;
    }
    return false;
}
}   // namespace f4m_140f6b590

// @f4 0x140f6b5d0
// RightHandSpellCastHandler::executeHandler   animationeventhandlers.cpp:1421
namespace f4m_140f6b5e0 {
struct ResolvedNode_140f6b5e0;

struct Owner_140f6b5e0 {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual ResolvedNode_140f6b5e0* unk3e0(int kind);
};

struct ResolvedNode_140f6b5e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t kind;
};

void MagicCaster_StartCharge(ResolvedNode_140f6b5e0* node);

bool RightHandSpellCastHandler_executeHandler(void* unused, Owner_140f6b5e0* owner)
{
    ResolvedNode_140f6b5e0* node = owner->unk3e0(1);
    bool result = false;
    if (node != 0 && node->kind == 1) {
        MagicCaster_StartCharge(node);
        result = node->unk28 != 0;
    }
    return result;
}
}   // namespace f4m_140f6b5e0

// @f4 0x140f6b620
// VoiceSpellCastHandler::executeHandler   animationeventhandlers.cpp:1432
namespace f4m_140f6b630 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual Object2* vf124(int);
    uint8_t pad8[0x2f8];
    void* m300;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
    int m30;
};

void MagicCaster_StartCharge(Object2*);
void AIProcess_SetCurrentVoiceState(void*, int);

bool VoiceSpellCastHandler_executeHandler(void* apArg1, Object* apArg2)
{
    bool value4 = 0;
    Object2* result = apArg2->vf124(2);
    if (result != 0)
    {
        bool value3 = 0;
        if (result->m30 == 1)
        {
            MagicCaster_StartCharge(result);
            value3 = (result->m28 != 0);
        }
        value4 = value3;
    }
    if (apArg2->m300 != 0)
    {
        if (value4 != 0)
        {
            AIProcess_SetCurrentVoiceState(apArg2->m300, 2);
        }
        return value4;
    }
    return false;
}
}   // namespace f4m_140f6b630

// @f4 0x140f6b6b0
// WeaponBeginDrawHandler::executeHandler   animationeventhandlers.cpp:1473
namespace f4m_140f6b6c0 {
struct Source_140f6b6c0 {
    uint8_t unk00;
};

struct Object_140f6b6c0 {
    uint8_t unk00[0x134];
    uint32_t flags;
    uint8_t unk138[0x1c8];
    Source_140f6b6c0* source;
};

struct Manager_140f6b6c0 {
    uint8_t unk00[0x64];
    uint32_t field64;
};

struct Result_140f6b6c0 {
    uint32_t value;
};

extern "C" {
extern Manager_140f6b6c0* DAT_1458ceb28;
BSSpinLock* AIProcess_GetEquippedItemArrayLock(Source_140f6b6c0* source, Object_140f6b6c0* obj);
void* AIProcess_GetEquippedItemArray(Source_140f6b6c0* source);
void BSTArray_ForEach(void* receiver, void** values);
Result_140f6b6c0* Actor_GetActorHandle(Object_140f6b6c0* obj, void* out);
bool Actor_IsOnMount(Object_140f6b6c0* obj);
void PlayerCamera_ProcessWeaponDrawnChange(Manager_140f6b6c0* manager, bool flag);
}

bool WeaponBeginDrawHandler_executeHandler(void* unused, Object_140f6b6c0* obj, void* unused2)
{
    void* holder[2];
    holder[0] = obj;
    uint8_t code = 0x2b;
    holder[1] = holder;

    Source_140f6b6c0* source = obj->source;
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(source, obj);
    if (lock)
        lock->Lock();

    void* receiver = AIProcess_GetEquippedItemArray(source);
    if (receiver) {
        void* values[2];
        values[0] = &code;
        values[1] = &holder[1];
        BSTArray_ForEach(receiver, values);
    }

    if (lock)
        lock->Unlock();

    uint32_t masked = (obj->flags >> 1) & 7u;
    if ((int32_t)masked < 3) {
        uint64_t output;
        Manager_140f6b6c0* manager = DAT_1458ceb28;
        Result_140f6b6c0* result = Actor_GetActorHandle(obj, &output);
        if (result->value == manager->field64 || Actor_IsOnMount(obj))
            PlayerCamera_ProcessWeaponDrawnChange(DAT_1458ceb28, true);
    }

    return true;
}
}   // namespace f4m_140f6b6c0

// @f4 0x140f6b850
// WeaponDrawHandler::executeHandler   animationeventhandlers.cpp:1541
namespace f4m_140f6b860 {
class Actor;

class BSFixedString;

class WeaponDrawHandler;

void WeaponHandlerHelper_WeaponDrawHandler(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (WeaponDrawHandler). The animation-event handler calls WeaponHandlerHelper_WeaponDrawHandler on the actor and reports the event handled.
bool ExecuteHandler(WeaponDrawHandler* handler, Actor& actor, const BSFixedString& tag)
{
    WeaponHandlerHelper_WeaponDrawHandler(&actor);
    return true;
}
}   // namespace f4m_140f6b860

// @f4 0x140f6b870
// WeaponSheatheHandler::executeHandler   animationeventhandlers.cpp:1553
namespace f4m_140f6b880 {
class Actor;

class BSFixedString;

class WeaponSheatheHandler;

void WeaponHandlerHelper_WeaponSheatheHandler(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (WeaponSheatheHandler). The animation-event handler calls WeaponHandlerHelper_WeaponSheatheHandler on the actor and reports the event handled.
bool ExecuteHandler(WeaponSheatheHandler* handler, Actor& actor, const BSFixedString& tag)
{
    WeaponHandlerHelper_WeaponSheatheHandler(&actor);
    return true;
}
}   // namespace f4m_140f6b880

// @f4 0x140f6b890
// CameraOverrideStartHandler::executeHandler   animationeventhandlers.cpp:1515
namespace f4m_140f6b8a0 {
struct CameraOverrideState {
    char base[0x64];
    unsigned int trackedId;
};

struct CameraStartEvent;
extern CameraOverrideState* DAT_1458ceb28;
extern const unsigned int* Actor_GetActorHandle(const CameraStartEvent*, unsigned int*);
extern void UpdateManagedByteProperty(void*, unsigned char);

bool CameraOverrideStartHandler_executeHandler(void*, const CameraStartEvent* event, void*)
{
    CameraOverrideState* state = DAT_1458ceb28;
    unsigned int id;
    if (*Actor_GetActorHandle(event, &id) == state->trackedId)
        UpdateManagedByteProperty(DAT_1458ceb28, 1);

    return true;
}
}   // namespace f4m_140f6b8a0

// @f4 0x140f6b8d0
// CameraOverrideStopHandler::executeHandler   animationeventhandlers.cpp:1527
namespace f4m_140f6b8e0 {
// src: reasoned (the camera override: its owner id at 0x64)
struct CameraOverride_140f6b8e0
{
    uint8_t  unk00[0x64];
    uint32_t ownerID; // 0x64
};

extern CameraOverride_140f6b8e0* DAT_1458ceb28; // the active camera override

const uint32_t* Actor_GetActorHandle(void* event, uint32_t* buffer); // the event's owner id
void            PlayerCamera_SetCameraOverride(CameraOverride_140f6b8e0* override, void* unused);

// src: RTTI
class CameraOverrideStopHandler
{
public:
    bool CameraOverrideStopHandler_executeHandler(void* event, void* source);
};

// Virtual slot 1: stops the camera override when the event comes from its owner. Always handled.
bool CameraOverrideStopHandler::CameraOverrideStopHandler_executeHandler(void* event, void* source)
{
    CameraOverride_140f6b8e0* active = DAT_1458ceb28;
    uint32_t buffer;
    if (*Actor_GetActorHandle(event, &buffer) == active->ownerID)
        PlayerCamera_SetCameraOverride(DAT_1458ceb28, NULL);
    return true;
}
}   // namespace f4m_140f6b8e0

// @f4 0x140f6b910
// HitFrameHandler::executeHandler   animationeventhandlers.cpp:1563
namespace f4m_140f6b920 {
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        if (pInstanceData && --pInstanceData->iRefCount == 0)
            delete pInstanceData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    bool operator!=(const BGSEquipIndex& akIndex) const { return uiIndex != akIndex.uiIndex; }

    unsigned int uiIndex;
};


// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_SWING = 2,
    ATTACK_STATE_HIT = 3,
    ATTACK_STATE_NEXT_ATTACK = 4,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BASH = 6,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_ATTACHED = 9,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14
};

class Actor
{
public:
    virtual ~Actor();
    // Slots 1 to 191 are not called here.
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual bool IsDead(bool abNotEssential) const; // slot 192

    void MeleeAttack(BGSEquipIndex aeEquipIndex, bool abHit);
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aeEquipIndex) const;
    void SetAttackState(BGSEquipIndex aeEquipIndex, ATTACK_STATE_ENUM aeState);
};

// The equip index an animation event's payload names (a helper of the handlers' unit, not in the symbol map).
BGSEquipIndex GetMeleeEquipIndexFromPayload_f(Actor& arActor, const BSFixedString& arPayload);

class HitFrameHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6b920
bool HitFrameHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    if (!arActor.IsDead(false))
    {
        const BGSEquipIndex kPayloadIndex = GetMeleeEquipIndexFromPayload_f(arActor, arPayload);
        BGSEquipIndex equipIndex(kPayloadIndex);
        arActor.MeleeAttack(equipIndex, true);
        if (arActor.GetAttackState(equipIndex) == ATTACK_STATE_SWING)
        {
            arActor.SetAttackState(equipIndex, ATTACK_STATE_HIT);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140f6b920

// @f4 0x140f6b990
// AnticipateAttackHandler::executeHandler   animationeventhandlers.cpp:1591
namespace f4m_140f6b9a0 {
// The 8-byte result filled by the lookup.  src: reasoned name
struct AttackInfo {
    uint64_t m_uValue;   // +0x00
};

// Fills the result block and returns it.  src: traced callee
extern "C" AttackInfo* GetMeleeEquipIndexFromPayload_f(AttackInfo* pResult, void* pArg1,
                                     void* pArg2);
// Applies the value to the handler's target.  src: traced callee
extern "C" void Actor_AnticipateMeleeAttack(void* pTarget, uint32_t uValue);

// Starts the handler with the looked-up value.
// src: RTTI (AnticipateAttackHandler, virtual function slot 1)
bool AnticipateAttackHandler_executeHandler(void* self, void* pTarget, void* pArg)
{
    (void)self;

    AttackInfo info;
    AttackInfo* pInfo = GetMeleeEquipIndexFromPayload_f(&info, pTarget, pArg);
    Actor_AnticipateMeleeAttack(pTarget, *(uint32_t*)pInfo);
    return true;
}
}   // namespace f4m_140f6b9a0

// @f4 0x140f6b9c0
// StaggeredStopHandler::executeHandler   animationeventhandlers.cpp:1602
namespace f4m_140f6b9d0 {
class Actor;

class BSFixedString;

class StaggeredStopHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct StaggeredStopHandlerActorView {
    uint8_t unk000[0x134];
    uint32_t flags134;   // 134
};

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (StaggeredStopHandler). It
// clears bit 0x200 of the actor's +0x134 flags and reports the event handled.
bool ExecuteHandler(StaggeredStopHandler* handler, Actor& actor, const BSFixedString& tag)
{
    reinterpret_cast<StaggeredStopHandlerActorView*>(&actor)->flags134 &= ~0x200u;
    return true;
}
}   // namespace f4m_140f6b9d0

// @f4 0x140f6bbb0
// PlayerChairEnterHandler::executeHandler   animationeventhandlers.cpp:1679
namespace f4m_140f6bbc0 {
class BGSKeyword;
class TESObjectREFR;
class TBO_InstanceData;

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
extern const ObjectRefHandle BSUntypedPointerHandle_hNull;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *apKeyword,
                          const TBO_InstanceData *apData) const throw();
};

class TESObjectREFRSinks {
public:
  virtual ~TESObjectREFRSinks();
  char sinkData[0x18];
};

class ExtraDataList;
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public TESObjectREFRSinks,
                      public IKeywordFormBase {
public:
  char referenceState[0xe0 - 0x58];
  TESForm *pObjectReference;
  char referencePlacement[0x18];
  ExtraDataList *extraList;
  ObjectRefHandle GetHandle() throw();
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class AIProcess {
public:
  ObjectRefHandle AIProcess_GetCurrentFurniture() const throw();
};
class Actor : public TESObjectREFR {
public:
  char magicAndActorState[0x134 - sizeof(TESObjectREFR)];
  unsigned actorStateFlags;
  char eventSources[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  ObjectRefHandle GetOccupiedFurniture() const {
    return pCurrentProcess ? ObjectRefHandle(pCurrentProcess->AIProcess_GetCurrentFurniture())
                           : ObjectRefHandle(BSUntypedPointerHandle_hNull);
  }
};
class PlayerCamera;
class BSInputEnableManager;
class BSInputEnableLayer {
public:
  unsigned uiLayer;
};
extern BGSKeyword *PowerArmor_GetFurnitureKeyword() throw();

extern BGSKeyword *DAT_1458e34f0;
extern PlayerCamera *DAT_1458ceb28;
extern BSInputEnableManager *DAT_1458d0780;
extern void PlayerCamera_StopFurnitureMode(PlayerCamera *, bool) throw();
extern void ExtraDataList_GetInputEnableLayer(const ExtraDataList *, BSInputEnableLayer *&) throw();
extern void BSInputEnableManager_EnableUserEvent(BSInputEnableManager *, unsigned, unsigned, bool,
                          int) throw();
extern bool TESFurniture_IsFirstOnly(const TESObjectREFR &) throw();
extern bool TESFurniture_IsThirdOnly(const TESObjectREFR &) throw();
extern bool TESFurniture_CanUseForCombat(const TESObjectREFR &) throw();
extern void TESObjectREFR_DisableInputForPlayer(TESObjectREFR *, const char *, unsigned) throw();
extern unsigned BSInputEnableLayer_DecRef(BSInputEnableLayer *) throw();
struct InputLayerPtr {
  BSInputEnableLayer *ptr;
  InputLayerPtr() : ptr(0) {}
  ~InputLayerPtr() throw() {
    BSInputEnableLayer *layer = ptr;
    if (layer && !BSInputEnableLayer_DecRef(layer))
      MemoryManager::Instance().Deallocate(layer, false);
  }
};
class SitWaitMenu {
public:
  static void OnEnterFurniture(ObjectRefHandle) throw();
};
template <class T, class U> class IHandlerFunctor {
public:
  virtual ~IHandlerFunctor();
  virtual bool executeHandler(T &arActor, const U &) = 0;
  long refCount;
};
class ChairEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
  virtual bool executeHandler(Actor &arActor, const BSFixedString &);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

class PlayerChairEnterHandler : public ChairEnterHandler {
protected:
  virtual bool executeHandler(Actor &, const BSFixedString &) throw();
};

// src: PC_PDB_2019 0x140f6bbc0
bool PlayerChairEnterHandler::executeHandler(
    Actor &arActor, const BSFixedString &arPayload) throw() {
  if ((arActor.actorStateFlags & 0xc0000) == 0x40000) {
    ObjectRefHandle curFur = arActor.GetOccupiedFurniture();
    NiPointer<TESObjectREFR> spfurptr;
    RefManager::GetSmartPointer(curFur, spfurptr);
    bool hasKeyword = false;
    if (spfurptr) {
      BGSKeyword *keyword = PowerArmor_GetFurnitureKeyword();
      hasKeyword = spfurptr->HasKeyword(keyword, 0);
    }
    if (!hasKeyword)
      PlayerCamera_StopFurnitureMode(DAT_1458ceb28, true);
    const ObjectRefHandle occupied = arActor.GetOccupiedFurniture();
    NiPointer<TESObjectREFR> spfurniture;
    RefManager::GetSmartPointer(occupied, spfurniture);
    if (spfurniture && spfurniture->pObjectReference &&
        spfurniture->pObjectReference->cFormType != 0x37) {
      SitWaitMenu::OnEnterFurniture(spfurniture->GetHandle());
      InputLayerPtr penableLayer;
      ExtraDataList_GetInputEnableLayer(spfurniture->extraList, penableLayer.ptr);
      if (penableLayer.ptr) {
        BGSKeyword *keyword = DAT_1458e34f0;
        unsigned flags = 0x945;
        if ((!TESFurniture_IsFirstOnly(*spfurptr) && !TESFurniture_IsThirdOnly(*spfurptr)) ||
            (keyword && spfurniture->HasKeyword(keyword, 0)))
          flags |= 0x20;
        BSInputEnableManager_EnableUserEvent(DAT_1458d0780, penableLayer.ptr->uiLayer, flags, true, 1);
      }
      if (!TESFurniture_CanUseForCombat(*spfurniture))
        TESObjectREFR_DisableInputForPlayer(spfurniture, "ChairEnterHandler", 0x40);
    }
  }
  return ChairEnterHandler::executeHandler(arActor, arPayload);
}
}   // namespace f4m_140f6bbc0

// @f4 0x140f6bfb0
// BedEnterHandler::executeHandler   animationeventhandlers.cpp:1750
namespace f4m_140f6bfc0 {
class BSFixedString;

// Sit and sleep states (names as in the modding community's Fallout 4 headers).
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_IS_SLEEPING = 7
};

class ActorState
{
public:
    virtual ~ActorState();
    // Slots 1 to 34 are not called here.
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();

    bool SetSitSleepState(SIT_SLEEP_STATE aeState) { return DoSetSitSleepState(aeState); }

protected:
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE aeState) = 0; // slot 35
};

class Actor;

class AIProcess
{
public:
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
};

class Actor
{
public:
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    ActorState& QActorState() { return *reinterpret_cast<ActorState*>(reinterpret_cast<char*>(this) + 0x128); }
    // Bits 18-19 of the ActorState flags word at +0x134 (the modding community calls them the interacting state).
    unsigned int QStateBits18() const { return (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x134) >> 18) & 3; }
    int Actor_GetProcessLevel() const; // Actor::GetProcessLevel (not in the map): the current process's level, -1 without one
};

namespace SitSleepIdleHandlerHelper
{
    // src: PC_PDB_2019 0x140f702d0 (inlined here)
    inline bool SetActorSitSleepState(Actor& arActor, const SIT_SLEEP_STATE& aeState)
    {
        bool bResult = true;
        AIProcess* pProcess = arActor.QCurrentProcess();
        if (pProcess && arActor.Actor_GetProcessLevel() <= 1)
            pProcess->SetSitSleepState(&arActor, aeState);
        else
            bResult = arActor.QActorState().SetSitSleepState(aeState);
        return bResult;
    }
}

class BedEnterHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6bfc0
bool BedEnterHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    bool bResult = true;
    if (arActor.QStateBits18() == 1)
        bResult = SitSleepIdleHandlerHelper::SetActorSitSleepState(arActor, SIT_SLEEP_STATE_IS_SLEEPING);
    return bResult;
}
}   // namespace f4m_140f6bfc0

// @f4 0x140f6c050
// PlayerBedEnterHandler::executeHandler   animationeventhandlers.cpp:1763
namespace f4m_140f6c060 {
struct Arg1;

struct Arg1
{
	char pad00[0x134];
	unsigned int u134;
};

extern unsigned __int64 DAT_1458ceb28;
void PlayerCamera_StopFurnitureMode(unsigned __int64, unsigned char);
void BedEnterHandler_executeHandler(unsigned __int64, Arg1*, unsigned __int64);

void PlayerBedEnterHandler_executeHandler(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	if ((apArg1->u134 & 0xc0000) == 0x40000)
	{
	PlayerCamera_StopFurnitureMode(DAT_1458ceb28, 1);
	}
	BedEnterHandler_executeHandler(auiArg0, apArg1, auiArg2);
}
}   // namespace f4m_140f6c060

// @f4 0x140f6c0b0
// ChairFurnitureExitHandler::executeHandler   animationeventhandlers.cpp:1798
namespace f4m_140f6c0c0 {
struct Source_140f6c0c0 {
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual bool Unk23(uint32_t flags);
	virtual uint32_t Unk24();
	};

struct Owner_140f6c0c0;

struct Actor_140f6c0c0 {
	uint8_t unk000[0x128];
	Source_140f6c0c0 source; // 128
	uint8_t unk130[0x1d0];
	Owner_140f6c0c0* owner; // 300
};

uint32_t FurnitureExitHelper(Actor_140f6c0c0* actor);
int Actor_GetProcessLevel(Actor_140f6c0c0* actor);
void AIProcess_SetSitSleepState(Owner_140f6c0c0* owner, Actor_140f6c0c0* actor, uint32_t flags);

bool ChairFurnitureExitHandler_executeHandler(void* handler, Actor_140f6c0c0* actor)
{
	uint32_t mode = actor->source.Unk24();
	FurnitureExitHelper(actor);
	if (mode - 1 <= 7) {
		bool result = true;
		Owner_140f6c0c0* owner = actor->owner;
		if (owner && Actor_GetProcessLevel(actor) <= 1)
			AIProcess_SetSitSleepState(owner, actor, 0);
		else
			result = actor->source.Unk23(0);
		return result;
	}
	return false;
}
}   // namespace f4m_140f6c0c0

// @f4 0x140f6c180
// BedFurnitureExitHandler::executeHandler   animationeventhandlers.cpp:1817
namespace f4m_140f6c190 {
class BSFixedString;
class Actor;

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_WANT_TO_SIT = 5,
    SIT_SLEEP_STATE_WANT_TO_WAKE = 8
};

class AIProcess
{
public:
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    char pad08[0x18 - 0x08];
};

class ActorState
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual bool SetSitSleepState(SIT_SLEEP_STATE aeState);    // slot 35 (0x118)
    virtual SIT_SLEEP_STATE GetSitSleepState() const;         // slot 36 (0x120)
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    char pad130[0x300 - 0x130];
    AIProcess* pCurrentProcess;     // 0x300
};

int Actor_GetProcessLevel(Actor* apActor);  // Actor::GetProcessLevel

class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Actor& arActor, const BSFixedString&) = 0;
};

class BedFurnitureExitHandler : public IHandlerFunctor
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6c190
bool BedFurnitureExitHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    SIT_SLEEP_STATE eState = arActor.GetSitSleepState();
    if (eState >= SIT_SLEEP_STATE_WANT_TO_SIT && eState <= SIT_SLEEP_STATE_WANT_TO_WAKE)
    {
        bool bResult = true;
        AIProcess* pProcess = arActor.pCurrentProcess;
        if (pProcess && Actor_GetProcessLevel(&arActor) <= 1)
            pProcess->SetSitSleepState(&arActor, SIT_SLEEP_STATE_NORMAL);
        else
            bResult = arActor.SetSitSleepState(SIT_SLEEP_STATE_NORMAL);
        return bResult;
    }
    return false;
}
}   // namespace f4m_140f6c190

// @f4 0x140f6c240
// PlayerFurnitureExitHandler::executeHandler   animationeventhandlers.cpp:1830
namespace f4m_140f6c250 {
struct BSPointerHandle_140f6c250;
struct HandleSource_140f6c250;
struct TESObjectREFR_140f6c250;
struct UI_140f6c250;
struct BSFixedString_140f6c250;
struct PlayerCamera_140f6c250;
struct TESCameraState_140f6c250;
struct Actor_140f6c250;

extern uint32_t BSUntypedPointerHandle_hNull;
extern UI_140f6c250* DAT_1458d0898;
extern PlayerCamera_140f6c250* DAT_1458ceb28;

uint32_t* AIProcess_GetOccupiedFurniture(HandleSource_140f6c250* source, uint32_t* out);
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle_140f6c250& handle, TESObjectREFR_140f6c250*& pointer);
void TESObjectREFR_ReenableInputForPlayer(TESObjectREFR_140f6c250* object);
bool TESFurniture_IsFirstOnly(TESObjectREFR_140f6c250* object);
const BSFixedString_140f6c250& InterfaceStrings_QPipboyOpeningSequenceMenu();
bool UI_GetMenuOpen(UI_140f6c250* ui, const BSFixedString_140f6c250& name);
TESCameraState_140f6c250* PlayerCamera_PopState(PlayerCamera_140f6c250* camera);
void TESCamera_SetState(PlayerCamera_140f6c250* camera, TESCameraState_140f6c250* state);
void PlayerCamera_StopFurnitureMode(PlayerCamera_140f6c250* camera, bool flag);
void UIUtils_ShowCraftingMenu(TESObjectREFR_140f6c250* ref);
void FurnitureExitHelper(Actor_140f6c250* actor);
int Actor_GetProcessLevel(Actor_140f6c250* actor);
void AIProcess_SetSitSleepState(HandleSource_140f6c250* source, Actor_140f6c250* actor, int mode);

struct PlayerFurnitureExitHandler {
    bool executeHandler(Actor_140f6c250& actor, const BSFixedString_140f6c250& unused);

    uint64_t unk00;                   
};

struct BSPointerHandle_140f6c250 {
    uint32_t handle;                  
};

struct HandleSource_140f6c250 {
    uint64_t unk00;                   
};

struct BSFixedString_140f6c250 {
    uint64_t unk00;                   
};

struct HandleRef_140f6c250 {
    virtual void unk00();
    virtual void Release();
    long refCount;                    
};

struct TESObjectREFR_140f6c250 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    HandleRef_140f6c250 refObj;       
};

struct UI_140f6c250 {
    uint64_t unk00;                   
};

struct TESCameraState_140f6c250 {
    uint64_t unk00;                   
};

struct PlayerCamera_140f6c250 {
    uint64_t unk000;                  
    uint64_t unk008;                  
    uint64_t unk010;                  
    uint64_t unk018;                  
    uint64_t unk020;                  
    uint64_t unk028;                  
    uint64_t unk030;                  
    uint64_t unk038;                  
    uint64_t unk040;                  
    uint64_t unk048;                  
    uint64_t unk050;                  
    uint64_t unk058;                  
    uint64_t unk060;                  
    uint64_t unk068;                  
    uint64_t unk070;                  
    uint64_t unk078;                  
    uint64_t unk080;                  
    uint64_t unk088;                  
    uint64_t unk090;                  
    uint64_t unk098;                  
    uint64_t unk0a0;                  
    uint64_t unk0a8;                  
    uint64_t unk0b0;                  
    uint64_t unk0b8;                  
    uint64_t unk0c0;                  
    uint64_t unk0c8;                  
    uint64_t unk0d0;                  
    uint64_t unk0d8;                  
    uint64_t unk0e0;                  
    uint64_t unk0e8;                  
    uint64_t unk0f0;                  
    uint64_t unk0f8;                  
    uint64_t unk100;                  
    uint64_t unk108;                  
    uint64_t unk110;                  
    uint64_t unk118;                  
    uint64_t unk120;                  
    uint64_t unk128;                  
    uint64_t unk130;                  
    uint64_t unk138;                  
    uint64_t unk140;                  
    uint64_t unk148;                  
    uint64_t unk150;                  
    uint64_t unk158;                  
    uint64_t unk160;                  
    uint64_t unk168;                  
    uint64_t unk170;                  
    uint64_t unk178;                  
    uint64_t unk180;                  
    uint64_t unk188;                  
    uint64_t unk190;                  
    uint64_t unk198;                  
    uint64_t unk1a0;                  
    uint8_t unk1a8;                   
    uint8_t unk1a9;                   
    uint8_t unk1aa;                   
    uint8_t flag1ab;                  
};

struct ExitHandler_140f6c250 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual bool unk118(bool flag);
};

struct Actor_140f6c250 {
    uint64_t unk000;                  
    uint64_t unk008;                  
    uint64_t unk010;                  
    uint64_t unk018;                  
    uint64_t unk020;                  
    uint64_t unk028;                  
    uint64_t unk030;                  
    uint64_t unk038;                  
    uint64_t unk040;                  
    uint64_t unk048;                  
    uint64_t unk050;                  
    uint64_t unk058;                  
    uint64_t unk060;                  
    uint64_t unk068;                  
    uint64_t unk070;                  
    uint64_t unk078;                  
    uint64_t unk080;                  
    uint64_t unk088;                  
    uint64_t unk090;                  
    uint64_t unk098;                  
    uint64_t unk0a0;                  
    uint64_t unk0a8;                  
    uint64_t unk0b0;                  
    uint64_t unk0b8;                  
    uint64_t unk0c0;                  
    uint64_t unk0c8;                  
    uint64_t unk0d0;                  
    uint64_t unk0d8;                  
    uint64_t unk0e0;                  
    uint64_t unk0e8;                  
    uint64_t unk0f0;                  
    uint64_t unk0f8;                  
    uint64_t unk100;                  
    uint64_t unk108;                  
    uint64_t unk110;                  
    uint64_t unk118;                  
    uint64_t unk120;                  
    ExitHandler_140f6c250 unk128;     
    uint64_t unk130;                  
    uint64_t unk138;                  
    uint64_t unk140;                  
    uint64_t unk148;                  
    uint64_t unk150;                  
    uint64_t unk158;                  
    uint64_t unk160;                  
    uint64_t unk168;                  
    uint64_t unk170;                  
    uint64_t unk178;                  
    uint64_t unk180;                  
    uint64_t unk188;                  
    uint64_t unk190;                  
    uint64_t unk198;                  
    uint64_t unk1a0;                  
    uint64_t unk1a8;                  
    uint64_t unk1b0;                  
    uint64_t unk1b8;                  
    uint64_t unk1c0;                  
    uint64_t unk1c8;                  
    uint64_t unk1d0;                  
    uint64_t unk1d8;                  
    uint64_t unk1e0;                  
    uint64_t unk1e8;                  
    uint64_t unk1f0;                  
    uint64_t unk1f8;                  
    uint64_t unk200;                  
    uint64_t unk208;                  
    uint64_t unk210;                  
    uint64_t unk218;                  
    uint64_t unk220;                  
    uint64_t unk228;                  
    uint64_t unk230;                  
    uint64_t unk238;                  
    uint64_t unk240;                  
    uint64_t unk248;                  
    uint64_t unk250;                  
    uint64_t unk258;                  
    uint64_t unk260;                  
    uint64_t unk268;                  
    uint64_t unk270;                  
    uint64_t unk278;                  
    uint64_t unk280;                  
    uint64_t unk288;                  
    uint64_t unk290;                  
    uint64_t unk298;                  
    uint64_t unk2a0;                  
    uint64_t unk2a8;                  
    uint64_t unk2b0;                  
    uint64_t unk2b8;                  
    uint64_t unk2c0;                  
    uint64_t unk2c8;                  
    uint64_t unk2d0;                  
    uint64_t unk2d8;                  
    uint64_t unk2e0;                  
    uint64_t unk2e8;                  
    uint64_t unk2f0;                  
    uint64_t unk2f8;                  
    HandleSource_140f6c250* unk300;   
};


struct RefWrap_140f6c250 { TESObjectREFR_140f6c250* p; };
// src: PC_PDB_2019 0x140f6c250
bool PlayerFurnitureExitHandler::executeHandler(Actor_140f6c250& actor, const BSFixedString_140f6c250& unused)
{
    uint32_t actorHandle;
    uint32_t defaultHandle;
    uint32_t* selectedHandle;
    if (actor.unk300 != 0) {
        uint32_t scratch;
        actorHandle = *AIProcess_GetOccupiedFurniture(actor.unk300, &scratch);
        selectedHandle = &actorHandle;
    } else {
        defaultHandle = BSUntypedPointerHandle_hNull;
        selectedHandle = &defaultHandle;
    }

    BSPointerHandle_140f6c250 pointerHandle;
    pointerHandle.handle = *selectedHandle;
    RefWrap_140f6c250 refrOut = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer(pointerHandle, (TESObjectREFR_140f6c250*&)refrOut.p);
    RefWrap_140f6c250 refr = refrOut;

    if (refr.p != 0) {
        TESObjectREFR_ReenableInputForPlayer(refr.p);
        if (TESFurniture_IsFirstOnly(refr.p)) {
            UI_140f6c250* ui = DAT_1458d0898;
            const BSFixedString_140f6c250& menuName = InterfaceStrings_QPipboyOpeningSequenceMenu();
            if (!UI_GetMenuOpen(ui, menuName)) {
                PlayerCamera_140f6c250* camera = DAT_1458ceb28;
                TESCameraState_140f6c250* state = PlayerCamera_PopState(camera);
                TESCamera_SetState(camera, state);
            } else {
                DAT_1458ceb28->flag1ab = 1;
            }
        }
    }
    PlayerCamera_StopFurnitureMode(DAT_1458ceb28, false);
    UIUtils_ShowCraftingMenu(0);

    FurnitureExitHelper(&actor);
    HandleSource_140f6c250* source = actor.unk300;
    bool result = true;
    if (source != 0 && Actor_GetProcessLevel(&actor) <= 1)
        AIProcess_SetSitSleepState(source, &actor, 0);
    else
        result = actor.unk128.unk118(false);

    if (refr.p != 0) {
        HandleRef_140f6c250* ref = &refr.p->refObj;
        long decrementedCount = _InterlockedDecrement(&ref->refCount);
        if ((decrementedCount & 0x3ff) == 0)
            ref->Release();
    }
    return result;
}
}   // namespace f4m_140f6c250

// @f4 0x140f6c3a0
// KillActorHandler::executeHandler   animationeventhandlers.cpp:1874
namespace f4m_140f6c3b0 {
struct Actor;
struct Process;
void* ActorUtils_GetSynchronizedAnimationPartner(Actor* actor);
bool Actor_IsDeferredKill(Actor* actor);
void AIProcess_ResetDeferredKillStatus(Process* process);
void Actor_Kill(Actor* actor, void* target, float delay, bool force, bool hasTarget);

struct ActorAccess {
    uint8_t unk00[0x300];
    Process* process;
};

struct ResetHandler {
    bool KillActorHandler_executeHandler(Actor* actor);
};

// Resets the actor's current target.
bool ResetHandler::KillActorHandler_executeHandler(Actor* actor) {
    void* target = ActorUtils_GetSynchronizedAnimationPartner(actor);
    if (Actor_IsDeferredKill(actor)) {
        Process* process = reinterpret_cast<ActorAccess*>(actor)->process;
        if (process) {
            AIProcess_ResetDeferredKillStatus(process);
        }
    }
    Actor_Kill(actor, target, 0.0f, true, target != 0);
    return true;
}
}   // namespace f4m_140f6c3b0

// @f4 0x140f6c410
// HeadTrackingOnHandler::executeHandler   animationeventhandlers.cpp:1893
namespace f4m_140f6c420 {
class Actor;

class BSFixedString;

class HeadTrackingOnHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct HeadTrackingOnHandlerActorView {
    uint8_t unk000[0x130];
    uint32_t flags130;   // 130
};

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (HeadTrackingOnHandler). It
// sets bit 0x80000000 of the actor's +0x130 flags and reports the event handled.
bool ExecuteHandler(HeadTrackingOnHandler* handler, Actor& actor, const BSFixedString& tag)
{
    reinterpret_cast<HeadTrackingOnHandlerActorView*>(&actor)->flags130 |= 0x80000000u;
    return true;
}
}   // namespace f4m_140f6c420

// @f4 0x140f6c430
// HeadTrackingOffHandler::executeHandler   animationeventhandlers.cpp:1904
namespace f4m_140f6c440 {
class Actor;

class BSFixedString;

class HeadTrackingOffHandler;

void Actor_TurnOffHeadtracking(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (HeadTrackingOffHandler). The animation-event handler calls Actor_TurnOffHeadtracking on the actor and reports the event handled.
bool ExecuteHandler(HeadTrackingOffHandler* handler, Actor& actor, const BSFixedString& tag)
{
    Actor_TurnOffHeadtracking(&actor);
    return true;
}
}   // namespace f4m_140f6c440

// @f4 0x140f6c450
// HeadTrackingRotationOnHandler::executeHandler   animationeventhandlers.cpp:1914
namespace f4m_140f6c460 {
class Actor;

class BSFixedString;

class HeadTrackingRotationOnHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct HeadTrackingRotationOnHandlerActorView {
    uint8_t unk000[0x134];
    uint32_t flags134;   // 134
};

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (HeadTrackingRotationOnHandler). It
// sets bit 0x100000 of the actor's +0x134 flags and reports the event handled.
bool ExecuteHandler(HeadTrackingRotationOnHandler* handler, Actor& actor, const BSFixedString& tag)
{
    reinterpret_cast<HeadTrackingRotationOnHandlerActorView*>(&actor)->flags134 |= 0x100000u;
    return true;
}
}   // namespace f4m_140f6c460

// @f4 0x140f6c470
// HeadTrackingRotationOffHandler::executeHandler   animationeventhandlers.cpp:1925
namespace f4m_140f6c480 {
class Actor;

class BSFixedString;

class HeadTrackingRotationOffHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct HeadTrackingRotationOffHandlerActorView {
    uint8_t unk000[0x134];
    uint32_t flags134;   // 134
};

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (HeadTrackingRotationOffHandler). It
// clears bit 0x100000 of the actor's +0x134 flags and reports the event handled.
bool ExecuteHandler(HeadTrackingRotationOffHandler* handler, Actor& actor, const BSFixedString& tag)
{
    reinterpret_cast<HeadTrackingRotationOffHandlerActorView*>(&actor)->flags134 &= ~0x100000u;
    return true;
}
}   // namespace f4m_140f6c480

// @f4 0x140f6c490
// FlightTakeOffHandler::executeHandler   animationeventhandlers.cpp:1934
namespace f4m_140f6c4a0 {
uint64_t TaskQueueInterface_QueueActorSetFlyState(uint64_t, uint64_t, uint32_t);

extern uint64_t TaskQueueInterface_pInstance;

uint8_t FlightTakeOffHandler_executeHandler(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueActorSetFlyState(value1, arg2, 1);
    return 1;
}
}   // namespace f4m_140f6c4a0

// @f4 0x140f6c4c0
// FlightCruisingHandler::executeHandler   animationeventhandlers.cpp:1943
namespace f4m_140f6c4d0 {
uint64_t TaskQueueInterface_QueueActorSetFlyState(uint64_t, uint64_t, uint32_t);

extern uint64_t TaskQueueInterface_pInstance;

uint8_t FlightCruisingHandler_executeHandler(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueActorSetFlyState(value1, arg2, 2);
    return 1;
}
}   // namespace f4m_140f6c4d0

// @f4 0x140f6c4f0
// FlightHoveringHandler::executeHandler   animationeventhandlers.cpp:1952
namespace f4m_140f6c500 {
uint64_t TaskQueueInterface_QueueActorSetFlyState(uint64_t, uint64_t, uint32_t);

extern uint64_t TaskQueueInterface_pInstance;

uint8_t FlightHoveringHandler_executeHandler(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueActorSetFlyState(value1, arg2, 3);
    return 1;
}
}   // namespace f4m_140f6c500

// @f4 0x140f6c520
// FlightLandingHandler::executeHandler   animationeventhandlers.cpp:1961
namespace f4m_140f6c530 {
uint64_t TaskQueueInterface_QueueActorSetFlyState(uint64_t, uint64_t, uint32_t);

extern uint64_t TaskQueueInterface_pInstance;

uint8_t FlightLandingHandler_executeHandler(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueActorSetFlyState(value1, arg2, 4);
    return 1;
}
}   // namespace f4m_140f6c530

// @f4 0x140f6c550
// FlightPerchingHandler::executeHandler   animationeventhandlers.cpp:1970
namespace f4m_140f6c560 {
uint64_t TaskQueueInterface_QueueActorSetFlyState(uint64_t, uint64_t, uint32_t);

extern uint64_t TaskQueueInterface_pInstance;

uint8_t FlightPerchingHandler_executeHandler(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueActorSetFlyState(value1, arg2, 5);
    return 1;
}
}   // namespace f4m_140f6c560

// @f4 0x140f6c580
// FlightLandHandler::executeHandler   animationeventhandlers.cpp:1979
namespace f4m_140f6c590 {
class Actor;

class BSFixedString;

class FlightLandHandler;

class HandlerTargetManager;
extern HandlerTargetManager* TaskQueueInterface_pInstance;                                        // the manager told about the actor
void TaskQueueInterface_QueueActorSetFlyState(HandlerTargetManager* manager, Actor* actor, uint32_t flags);     // hands the actor to it

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (FlightLandHandler). Hands
// the actor to TaskQueueInterface_pInstance through TaskQueueInterface_QueueActorSetFlyState and reports the event handled.
bool ExecuteHandler(FlightLandHandler* handler, Actor& actor, const BSFixedString& tag)
{
    TaskQueueInterface_QueueActorSetFlyState(TaskQueueInterface_pInstance, &actor, 0);
    return true;
}
}   // namespace f4m_140f6c590

// @f4 0x140f6c5a0
// FlightLandEndHandler::executeHandler   animationeventhandlers.cpp:1988
namespace f4m_140f6c5b0 {
void Actor_EndDeferredKill(void*, int);

bool FlightLandEndHandler_executeHandler(void*, void* object)
{
    Actor_EndDeferredKill(object, 0);
    return true;
}
}   // namespace f4m_140f6c5b0

// @f4 0x140f6c5c0
// FlightActionHandler::executeHandler   animationeventhandlers.cpp:2086
namespace f4m_140f6c5d0 {
uint64_t TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest(uint64_t, uint64_t, uint8_t);
uint64_t TaskQueueInterface_QueueActorSetFlyState(uint64_t, uint64_t, uint32_t);

extern uint64_t TaskQueueInterface_pInstance;

uint8_t FlightActionHandler_executeHandler(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest(value1, arg2, 1);
    const uint64_t value3 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueActorSetFlyState(value3, arg2, 6);
    return 1;
}
}   // namespace f4m_140f6c5d0

// @f4 0x140f6c600
// FlightActionEntryEndHandler::executeHandler   animationeventhandlers.cpp:2099
namespace f4m_140f6c610 {
class Actor;

class BSFixedString;

class FlightActionEntryEndHandler;

void Actor_StartFlightAction(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (FlightActionEntryEndHandler). The animation-event handler calls Actor_StartFlightAction on the actor and reports the event handled.
bool ExecuteHandler(FlightActionEntryEndHandler* handler, Actor& actor, const BSFixedString& tag)
{
    Actor_StartFlightAction(&actor);
    return true;
}
}   // namespace f4m_140f6c610

// @f4 0x140f6c620
// FlightActionEndHandler::executeHandler   animationeventhandlers.cpp:2109
namespace f4m_140f6c630 {
class Actor;

class BSFixedString;

class FlightActionEndHandler;

class HandlerTargetManager;
extern HandlerTargetManager* TaskQueueInterface_pInstance;                                        // the manager told about the actor
void TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest(HandlerTargetManager* manager, Actor* actor, uint32_t flags);     // hands the actor to it

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (FlightActionEndHandler). Hands
// the actor to TaskQueueInterface_pInstance through TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest and reports the event handled.
bool ExecuteHandler(FlightActionEndHandler* handler, Actor& actor, const BSFixedString& tag)
{
    TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest(TaskQueueInterface_pInstance, &actor, 0);
    return true;
}
}   // namespace f4m_140f6c630

// @f4 0x140f6c640
// FlightActionGrabHandler::executeHandler   animationeventhandlers.cpp:2118
namespace f4m_140f6c650 {
void FlightActionHelper_ConfigureConstraint(void*, void*, unsigned char);

void FlightActionGrabHandler_executeHandler(void* apArg1, void* apArg2, void* apArg3)
{
    FlightActionHelper_ConfigureConstraint(apArg2, apArg3, 1);
}
}   // namespace f4m_140f6c650

// @f4 0x140f6c660
// FlightActionReleaseHandler::executeHandler   animationeventhandlers.cpp:2126
namespace f4m_140f6c670 {
void FlightActionHelper_ConfigureConstraint(void*, void*, int);

void FlightActionReleaseHandler_executeHandler(void* apArg1, void* apArg2, void* apArg3)
{
    FlightActionHelper_ConfigureConstraint(apArg2, apArg3, 0);
}
}   // namespace f4m_140f6c670

// @f4 0x140f6c8d0
// BowDrawnHandler::executeHandler   animationeventhandlers.cpp:2180
namespace f4m_140f6c8e0 {
class BSFixedString
{
public:
    unsigned int QLength() const;
    // Q14: declared throw() for the bytes, for the same reason as Actor::GetWeaponEquipIndex below.
    const char* QString() const throw();

    const char* pString;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// A reference-counted pointer: the object is deleted when its count drops to zero.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        Release(pObject);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_SWING = 2,
    ATTACK_STATE_HIT = 3,
    ATTACK_STATE_NEXT_ATTACK = 4,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BASH = 6,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_ATTACHED = 9,
    ATTACK_STATE_BOW_DRAWN = 10,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14
};

class Actor
{
public:
    // Q14: declared throw() for the bytes: the game function has no exception frame although a temporary with a
    // destructor is alive across this call, which under /EHsc means the call could not throw.
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) const throw();
    void SetAttackState(BGSEquipIndex aeEquipIndex, ATTACK_STATE_ENUM aeState);
};

class BowDrawnHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6c8e0
bool BowDrawnHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex equipIndex = arPayload.QLength() == 0 ? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0))
                                                        : BGSEquipIndex(atoi(arPayload.QString()));
    arActor.SetAttackState(equipIndex, ATTACK_STATE_BOW_DRAWN);
    return true;
}
}   // namespace f4m_140f6c8e0

// @f4 0x140f6c990
// BowReleaseHandler::executeHandler   animationeventhandlers.cpp:2190
namespace f4m_140f6c9a0 {
extern "C" {
int BSFixedString_QLength(void* aPayload);                       // BSFixedString::QLength
const char* BSFixedString_QString(void* aPayload);               // BSFixedString::QString
__declspec(dllimport) int atoi(const char* aString);     // msvcr110.dll!atoi
}

struct BGSEquipIndex {
    unsigned int uiIndex;
};

struct TBO_InstanceData;

struct BGSObjectInstance {
    void* base;
    TBO_InstanceData* spInstanceData;
};

struct TBO_InstanceData {
    void** vtable;
    volatile long refCount;
};

struct Actor;

extern "C" {
void BGSObjectInstance_ctor(BGSObjectInstance* aInstance, void* aForm, void* aExtra); // BGSObjectInstance constructor
BGSEquipIndex* Actor_GetWeaponEquipIndex(Actor* aActor, BGSEquipIndex* aOut, const BGSObjectInstance* aInstance); // Actor::GetWeaponEquipIndex
void Actor_SetAttackState(Actor* aActor, BGSEquipIndex aState, unsigned int aAttackState); // Actor::SetAttackState
}

char BowReleaseHandler_executeHandler(void* aThis, Actor* arActor, void* arPayload) // BowReleaseHandler::executeHandler  // src: PDB 1.10.155
{
    int fromPayload = 0;
    int payloadEquipIndex = 0;
    BGSEquipIndex defaultEquipIndex;
    BGSObjectInstance defaultInstance;
    BGSEquipIndex* weaponEquipIndex;

    if (BSFixedString_QLength(arPayload) == 0)
    {
        BGSObjectInstance_ctor(&defaultInstance, nullptr, nullptr);
        fromPayload = 1;
        weaponEquipIndex = Actor_GetWeaponEquipIndex(arActor, &defaultEquipIndex, &defaultInstance);
    }
    else
    {
        const char* payloadString = BSFixedString_QString(arPayload);
        payloadEquipIndex = atoi(payloadString);
        weaponEquipIndex = (BGSEquipIndex*)&payloadEquipIndex;
    }

    BGSEquipIndex equipState = *weaponEquipIndex;
    if ((fromPayload & 1) != 0)
    {
        TBO_InstanceData* instanceData = defaultInstance.spInstanceData;
        if (instanceData != nullptr)
        {
            if (_InterlockedDecrement(&instanceData->refCount) == 0)
            {
                ((void(__fastcall*)(TBO_InstanceData*, int))instanceData->vtable[0])(instanceData, 1);
            }
        }
    }
    Actor_SetAttackState(arActor, equipState, 0xBu);
    return 1;
}
}   // namespace f4m_140f6c9a0

// @f4 0x140f6ca50
// ArrowAttachHandler::executeHandler   animationeventhandlers.cpp:2200
namespace f4m_140f6ca60 {
class BSFixedString
{
public:
    unsigned int QLength() const;
    // Q14: declared throw() for the bytes, for the same reason as Actor::GetWeaponEquipIndex below.
    const char* QString() const throw();

    const char* pString;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// Release policy of the game's intrusively counted objects: the object is deleted when its count drops to zero.
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        RefManager::Release(pObject);
    }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

class BipedAnim;

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_SWING = 2,
    ATTACK_STATE_HIT = 3,
    ATTACK_STATE_NEXT_ATTACK = 4,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BASH = 6,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_ATTACHED = 9,
    ATTACK_STATE_BOW_DRAWN = 10,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14
};

class Actor
{
public:
    virtual ~Actor();
    // Slots 1 to 236 are not called here, except 162.
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual const BSTSmartPointer<BipedAnim>& Actor_GetBiped() const; // slot 162: the biped (TESObjectREFR has an empty one)
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual void VirtualSlot192();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();
    virtual void VirtualSlot201();
    virtual void VirtualSlot202();
    virtual void VirtualSlot203();
    virtual void VirtualSlot204();
    virtual void VirtualSlot205();
    virtual void VirtualSlot206();
    virtual void VirtualSlot207();
    virtual void VirtualSlot208();
    virtual void VirtualSlot209();
    virtual void VirtualSlot210();
    virtual void VirtualSlot211();
    virtual void VirtualSlot212();
    virtual void VirtualSlot213();
    virtual void VirtualSlot214();
    virtual void VirtualSlot215();
    virtual void VirtualSlot216();
    virtual void VirtualSlot217();
    virtual void VirtualSlot218();
    virtual void VirtualSlot219();
    virtual void VirtualSlot220();
    virtual void VirtualSlot221();
    virtual void VirtualSlot222();
    virtual void VirtualSlot223();
    virtual void VirtualSlot224();
    virtual void VirtualSlot225();
    virtual void VirtualSlot226();
    virtual void VirtualSlot227();
    virtual void VirtualSlot228();
    virtual void VirtualSlot229();
    virtual void VirtualSlot230();
    virtual void VirtualSlot231();
    virtual void VirtualSlot232();
    virtual void VirtualSlot233();
    virtual void VirtualSlot234();
    virtual void VirtualSlot235();
    virtual void VirtualSlot236();
    virtual void AttachArrow(const BSTSmartPointer<BipedAnim>& arBiped, BGSEquipIndex aeEquipIndex); // slot 237

    // Q14: declared throw() for the bytes: the game function has no exception frame although a temporary with a
    // destructor is alive across this call, which under /EHsc means the call could not throw.
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) const throw();
    void SetAttackState(BGSEquipIndex aeEquipIndex, ATTACK_STATE_ENUM aeState);
};

class ArrowAttachHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6ca60
bool ArrowAttachHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex equipIndex = arPayload.QLength() == 0 ? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0))
                                                        : BGSEquipIndex(atoi(arPayload.QString()));
    arActor.AttachArrow(arActor.Actor_GetBiped(), equipIndex);
    arActor.SetAttackState(equipIndex, ATTACK_STATE_BOW_ATTACHED);
    return true;
}
}   // namespace f4m_140f6ca60

// @f4 0x140f6cb20
// ArrowDetachHandler::executeHandler   animationeventhandlers.cpp:2212
namespace f4m_140f6cb30 {
class BSFixedString
{
public:
    unsigned int QLength() const;
    // Q14: declared throw() for the bytes, for the same reason as Actor::GetWeaponEquipIndex below.
    const char* QString() const throw();

    const char* pString;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// Release policy of the game's intrusively counted objects: the object is deleted when its count drops to zero.
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        RefManager::Release(pObject);
    }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

class BipedAnim;

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_SWING = 2,
    ATTACK_STATE_HIT = 3,
    ATTACK_STATE_NEXT_ATTACK = 4,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BASH = 6,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_ATTACHED = 9,
    ATTACK_STATE_BOW_DRAWN = 10,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14
};

class Actor
{
public:
    virtual ~Actor();
    // Slots 1 to 236 are not called here, except 162.
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual const BSTSmartPointer<BipedAnim>& Actor_GetBiped() const; // slot 162: the biped (TESObjectREFR has an empty one)
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual void VirtualSlot192();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();
    virtual void VirtualSlot201();
    virtual void VirtualSlot202();
    virtual void VirtualSlot203();
    virtual void VirtualSlot204();
    virtual void VirtualSlot205();
    virtual void VirtualSlot206();
    virtual void VirtualSlot207();
    virtual void VirtualSlot208();
    virtual void VirtualSlot209();
    virtual void VirtualSlot210();
    virtual void VirtualSlot211();
    virtual void VirtualSlot212();
    virtual void VirtualSlot213();
    virtual void VirtualSlot214();
    virtual void VirtualSlot215();
    virtual void VirtualSlot216();
    virtual void VirtualSlot217();
    virtual void VirtualSlot218();
    virtual void VirtualSlot219();
    virtual void VirtualSlot220();
    virtual void VirtualSlot221();
    virtual void VirtualSlot222();
    virtual void VirtualSlot223();
    virtual void VirtualSlot224();
    virtual void VirtualSlot225();
    virtual void VirtualSlot226();
    virtual void VirtualSlot227();
    virtual void VirtualSlot228();
    virtual void VirtualSlot229();
    virtual void VirtualSlot230();
    virtual void VirtualSlot231();
    virtual void VirtualSlot232();
    virtual void VirtualSlot233();
    virtual void VirtualSlot234();
    virtual void VirtualSlot235();
    virtual void VirtualSlot236();
    virtual void AttachArrow(const BSTSmartPointer<BipedAnim>& arBiped, BGSEquipIndex aeEquipIndex); // slot 237
    virtual void DetachArrow(const BSTSmartPointer<BipedAnim>& arBiped, BGSEquipIndex aeEquipIndex); // slot 238

    // Q14: declared throw() for the bytes: the game function has no exception frame although a temporary with a
    // destructor is alive across this call, which under /EHsc means the call could not throw.
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) const throw();
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aeEquipIndex) const;
    void SetAttackState(BGSEquipIndex aeEquipIndex, ATTACK_STATE_ENUM aeState);
};

class ArrowDetachHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6cb30
bool ArrowDetachHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex equipIndex = arPayload.QLength() == 0 ? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0))
                                                        : BGSEquipIndex(atoi(arPayload.QString()));
    if (arActor.GetAttackState(equipIndex) >= ATTACK_STATE_BOW_ATTACHED)
    {
        arActor.DetachArrow(arActor.Actor_GetBiped(), equipIndex);
        arActor.SetAttackState(equipIndex, ATTACK_STATE_NONE);
    }
    return true;
}
}   // namespace f4m_140f6cb30

// @f4 0x140f6cdc0
// InterruptCastHandler::executeHandler   animationeventhandlers.cpp:2277
namespace f4m_140f6cdd0 {
uint64_t Actor_InterruptCast(uint64_t, uint8_t);

uint8_t InterruptCastHandler_executeHandler(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x134);
    Actor_InterruptCast(arg2, ((~static_cast<uint8_t>((value1 >> 9))) & 1));
    return 1;
}
}   // namespace f4m_140f6cdd0

// @f4 0x140f6cdf0
// EndSummonAnimationHandler::executeHandler   animationeventhandlers.cpp:2291
namespace f4m_140f6ce00 {
class Actor;

class BSFixedString;

class EndSummonAnimationHandler;

void Actor_BeginSummonBehavior(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (EndSummonAnimationHandler). The animation-event handler calls Actor_BeginSummonBehavior on the actor and reports the event handled.
bool ExecuteHandler(EndSummonAnimationHandler* handler, Actor& actor, const BSFixedString& tag)
{
    Actor_BeginSummonBehavior(&actor);
    return true;
}
}   // namespace f4m_140f6ce00

// @f4 0x140f6cfa0
// DoNotInterruptAnimationHandler::executeHandler   animationeventhandlers.cpp:2335
namespace f4m_140f6cfb0 {
struct AnimationState_140f6cfb0;
struct AnimationManager_140f6cfb0;

struct AnimationEventSource_140f6cfb0 {
    char unknown[0x300];
    AnimationState_140f6cfb0* state;
};

extern AnimationManager_140f6cfb0* DAT_1458ceb30;
void AIProcess_ToggleDonotInterruptAnimation(AnimationState_140f6cfb0*);
bool AIProcess_GetDonotInterruptAnimation(AnimationState_140f6cfb0*);
bool AIProcess_IsQueueDialogueInterrupt(AnimationState_140f6cfb0*);
void MenuTopicManager_TryToInterruptDialogueLine(AnimationManager_140f6cfb0*, unsigned action);

struct DoNotInterruptAnimationHandler {
    bool DoNotInterruptAnimationHandler_executeHandler(const AnimationEventSource_140f6cfb0& source);
};

bool DoNotInterruptAnimationHandler::DoNotInterruptAnimationHandler_executeHandler(const AnimationEventSource_140f6cfb0& source)
{
    if (source.state) {
        AIProcess_ToggleDonotInterruptAnimation(source.state);
        if (!AIProcess_GetDonotInterruptAnimation(source.state) && AIProcess_IsQueueDialogueInterrupt(source.state)) {
            MenuTopicManager_TryToInterruptDialogueLine(DAT_1458ceb30, 0x71);
        }
    }
    return true;
}
}   // namespace f4m_140f6cfb0

// @f4 0x140f6d000
// DeathStopHandler::executeHandler   animationeventhandlers.cpp:2351
namespace f4m_140f6d010 {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202();
	virtual void V203();
};



unsigned char DeathStopHandler_executeHandler(void*, Arg1* apArg1)
{
	apArg1->V203();
	return 1;
}
}   // namespace f4m_140f6d010

// @f4 0x140f6d100
// StopMountCameraHandler::executeHandler   animationeventhandlers.cpp:2379
namespace f4m_140f6d110 {
class Actor;

class BSFixedString;

class StopMountCameraHandler;

// src: reasoned layout from this function: the actor's state interface at +0x128 (slot 36 its state, slot 35 sets one)
class MountCameraActorState {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35(uint32_t value);
    virtual int32_t v36();
};

// src: RTTI (.?AVActor@@); fields from this function
struct MountCameraActorView {
    uint8_t unk000[0x128];
    MountCameraActorState state;   // 128
    uint8_t unk130[0x1d0];
    void* unk300;                  // 300 (the mount data)
};

int32_t Actor_GetProcessLevel(Actor* actor);                       // a count for the actor
void AIProcess_SetSitSleepState(void* mount, Actor* actor, uint32_t flags);  // the mount's stop
void RefrInteraction_EndInteractionFinalize(Actor* actor);                          // the final actor update

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (StopMountCameraHandler). For an actor in state 4, stops the mount (with at most one of the counted things) or
// sets state 0; then runs the final update and reports the event handled.
bool ExecuteHandler(StopMountCameraHandler* handler, Actor& actor, const BSFixedString& tag)
{
    MountCameraActorView* view = reinterpret_cast<MountCameraActorView*>(&actor);
    if (view->state.v36() == 4) {
        void* mount = view->unk300;
        if (mount && Actor_GetProcessLevel(&actor) <= 1) {
            AIProcess_SetSitSleepState(mount, &actor, 0);
        } else {
            view->state.v35(0);
        }
    }
    RefrInteraction_EndInteractionFinalize(&actor);
    return true;
}
}   // namespace f4m_140f6d110

// @f4 0x140f6d190
// PairedStopHandler::executeHandler   animationeventhandlers.cpp:2393
namespace f4m_140f6d1a0 {
class AIProcess;
class Actor;
class RefrInteraction;
enum SIT_SLEEP_STATE {};
class TESObjectREFR;
bool PairedStopHandler_executeHandler(uint8_t *self,uint8_t *a1,uint8_t *a2);
class AIProcess {
public:
    void SetSitSleepState(Actor *, SIT_SLEEP_STATE);
};
class RefrInteraction {
public:
    static void BeginInteractionFinalize(TESObjectREFR &);
};

extern uint8_t * DAT_1459d7608;
uint8_t * TESObjectREFR_GetHandle(uint8_t *, uint8_t *);
void BGSSynchronizedAnimationManager_RemoveScenesContainingReference(uint8_t *, uint8_t);
int Actor_GetProcessLevel(uint8_t *);

bool PairedStopHandler_executeHandler(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    uint8_t *this_00;
    uint8_t *v1;
    int v2;
    uint64_t home_10;

    v2 = (*(int (**)(uint8_t *))(*(int64_t *)(a1 + 0x128) + 0x120))(a1 + 0x128);
    if (v2 != 2) goto LAB_140f6d218;
    this_00 = *(uint8_t **)(a1 + 0x300);
    if (this_00 != (uint8_t *)0x0) {
        v2 = Actor_GetProcessLevel(a1);
        if (1 < v2) goto LAB_140f6d1f7;
        ((AIProcess *)(this_00))->SetSitSleepState((Actor *)(a1), (SIT_SLEEP_STATE)(3));
    }
    else {
LAB_140f6d1f7:
        (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)(a1 + 0x128) + 0x118))(a1 + 0x128,3);
    }
    RefrInteraction::BeginInteractionFinalize(*(TESObjectREFR *)((uint8_t *)a1));
LAB_140f6d218:
    v1 = DAT_1459d7608;
    BGSSynchronizedAnimationManager_RemoveScenesContainingReference(v1,(uint8_t)((TESObjectREFR_GetHandle((uint8_t *)a1,(uint8_t *)(&home_10)))));
    return true;
}
}   // namespace f4m_140f6d1a0

// @f4 0x140f6d240
// CameraShakeHandler::executeHandler   animationeventhandlers.cpp:2413
namespace f4m_140f6d250 {
void ShakeCamera(float afStrength, const NiPoint3& arPosition, float afDuration, float afFrequency);

extern const float DAT_142c48d60;   // 1.0

// src: PC_PDB_2019 (CameraShakeHandler: an animation event handler)
class CameraShakeHandler
{
public:
    virtual ~CameraShakeHandler();

protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// Shakes the camera at the actor for an event payload "strength[,duration[,frequency]]".
// src: PC_PDB_2019 0x140f6d250
bool CameraShakeHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    if (arPayload.QLength())
    {
        const float fStrength = static_cast<float>(atof(arPayload.QString()));
        float fDuration = 0.0f;
        float fFrequency = DAT_142c48d60;
        const char* pDuration = strchr(arPayload.QString(), ',');
        if (pDuration)
        {
            ++pDuration;
            fDuration = static_cast<float>(atof(pDuration));
            const char* pFrequency = strchr(pDuration, ',');
            if (pFrequency)
                fFrequency = static_cast<float>(atof(pFrequency + 1));
        }
        if (fStrength > 0.0f)
            ShakeCamera(fStrength, arActor.data.Location, fDuration, fFrequency);
    }
    return true;
}
}   // namespace f4m_140f6d250

// @f4 0x140f6d350
// KillMoveStartHandler::executeHandler   animationeventhandlers.cpp:2444
namespace f4m_140f6d360 {
class KillMoveStartHandler;

bool KillMoveStartHandler_executeHandler(const KillMoveStartHandler*)
{
    return true;
}
}   // namespace f4m_140f6d360

// @f4 0x140f6d360
// KillMoveEndHandler::executeHandler   animationeventhandlers.cpp:2456
namespace f4m_140f6d370 {
class Actor;

class BSFixedString;

class KillMoveEndHandler;

void Actor_EndKillMove(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (KillMoveEndHandler). The animation-event handler calls Actor_EndKillMove on the actor and reports the event handled.
bool ExecuteHandler(KillMoveEndHandler* handler, Actor& actor, const BSFixedString& tag)
{
    Actor_EndKillMove(&actor);
    return true;
}
}   // namespace f4m_140f6d370

// @f4 0x140f6d380
// DeathEmoteHandler::executeHandler   animationeventhandlers.cpp:2467
namespace f4m_140f6d390 {
class Actor;

class BSFixedString;

class DeathEmoteHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct DeathEmoteHandlerActorView {
    uint8_t unk000[0x300];
    void* unk300;   // 300
};

void AIProcess_QueueDeathDialogue(void* value);   // the handling of the actor's +0x300 object

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (DeathEmoteHandler). Runs
// AIProcess_QueueDeathDialogue on the actor's +0x300 object when it has one and reports the event handled.
bool ExecuteHandler(DeathEmoteHandler* handler, Actor& actor, const BSFixedString& tag)
{
    void* value = reinterpret_cast<DeathEmoteHandlerActorView*>(&actor)->unk300;
    if (value) {
        AIProcess_QueueDeathDialogue(value);
    }
    return true;
}
}   // namespace f4m_140f6d390

// @f4 0x140f6d900
// RemoveRagdollHandler::executeHandler   animationeventhandlers.cpp:2588
namespace f4m_140f6d910 {
class bhkWorld;

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

struct Reference_140f6d910
{
    char pad00[0xb8];
    TESObjectCELL* cell;            // 0xb8
};

struct Ragdoll_140f6d910;

extern void* TaskQueueInterface_pInstance;

Ragdoll_140f6d910* Actor_GetRoot3D(Reference_140f6d910* ref);
void TaskQueueInterface_QueueHavokRemove(void* manager, Ragdoll_140f6d910* ragdoll);

class RemoveRagdollHandler
{
public:
    virtual void v0();
    virtual bool RemoveRagdollHandler_executeHandler(Reference_140f6d910* ref);
};

bool RemoveRagdollHandler::RemoveRagdollHandler_executeHandler(Reference_140f6d910* ref)
{
    TESObjectCELL* cell = ref->cell;
    bhkWorld* world = cell ? cell->GetHavokWorld() : 0;
    Ragdoll_140f6d910* ragdoll = Actor_GetRoot3D(ref);
    if (world && ragdoll)
        TaskQueueInterface_QueueHavokRemove(TaskQueueInterface_pInstance, ragdoll);
    return true;
}
}   // namespace f4m_140f6d910

// @f4 0x140f6dcd0
// GetUpStartHandler::executeHandler   animationeventhandlers.cpp:2833
namespace f4m_140f6dce0 {
class Actor;

class BSFixedString;

class GetUpStartHandler;

bool GetUpStartImpl(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (GetUpStartHandler). The animation-event handler returns what GetUpStartImpl reports for the actor.
bool ExecuteHandler(GetUpStartHandler* handler, Actor& actor, const BSFixedString& tag)
{
    return GetUpStartImpl(&actor);
}
}   // namespace f4m_140f6dce0

// @f4 0x140f6dce0
// GetUpEndHandler::executeHandler   animationeventhandlers.cpp:2843
namespace f4m_140f6dcf0 {
class Actor;

class BSFixedString;

class GetUpEndHandler;

bool GetUpEndImpl_f(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (GetUpEndHandler). The animation-event handler returns what GetUpEndImpl_f reports for the actor.
bool ExecuteHandler(GetUpEndHandler* handler, Actor& actor, const BSFixedString& tag)
{
    return GetUpEndImpl_f(&actor);
}
}   // namespace f4m_140f6dcf0

// @f4 0x140f6dcf0
// RagdollAndGetUpHandler::executeHandler   animationeventhandlers.cpp:2853
namespace f4m_140f6dd00 {
struct Result0;
struct Arg2;

struct Result0
{
	unsigned __int64 u0;
};

struct Arg2
{
	unsigned __int64 u0;
};

Result0* BSAnimationGraphEventUtils_QStateExitPayload();
unsigned char GetUpEndImpl_f(unsigned __int64);

unsigned char RagdollAndGetUpHandler_executeHandler(void*, unsigned __int64 auiArg1, Arg2* apArg2)
{
	Result0* r0 = BSAnimationGraphEventUtils_QStateExitPayload();
	if (apArg2->u0 == r0->u0)
	{
	return GetUpEndImpl_f(auiArg1);

	}
	return 1;
}
}   // namespace f4m_140f6dd00

// @f4 0x140f6ddb0
// NPCAttachHandler::executeHandler   animationeventhandlers.cpp:2878
namespace f4m_140f6ddc0 {
class NiAVObject;
class NiTransform;
struct HandleRefObject_140f6ddc0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;
};

class TESObjectREFR
{
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual NiAVObject* Get3D();
    char pad[0x18];
    HandleRefObject_140f6ddc0 handleRefObject;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* ptr;
};

struct Actor : TESObjectREFR
{
    char pad2[0x300 - 0x30];
    void* pCurrentProcess;
};

uint32_t* AIProcess_GetCurrentFurnitureHandle(void* process, uint32_t* out);
bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
class BSUtilities { public: static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool a, bool b); };
namespace TESObjectREFRSync { bool Add(TESObjectREFR* a, TESObjectREFR* b, NiAVObject* c, const NiTransform& t, bool flag); }
extern NiTransform NiTransform_IDENTITY;

class NPCAttachHandler
{
public:
    virtual void v0();
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6ddc0
bool NPCAttachHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    uint32_t tmp;
    uint32_t* handle = AIProcess_GetCurrentFurnitureHandle(arActor.pCurrentProcess, &tmp);
    SmartPtr_14000ac90 spfurniture;
    spfurniture.ptr = 0;
    ResolveHandle_14000ac90(handle, spfurniture);
    TESObjectREFR* furn = spfurniture.ptr;
    if (furn)
    {
        NiAVObject* root = furn->Get3D();
        if (root)
        {
            NiAVObject* node = BSUtilities::GetObjectByName(root, arPayload, true, true);
            if (node)
                TESObjectREFRSync::Add(&arActor, furn, node, NiTransform_IDENTITY, true);
        }
        HandleRefObject_140f6ddc0* o = &furn->handleRefObject;
        if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return true;
}
}   // namespace f4m_140f6ddc0

// @f4 0x140f6de70
// NPCDetachHandler::executeHandler   animationeventhandlers.cpp:2916
namespace f4m_140f6de80 {
class Actor;

class BSFixedString;

class NPCDetachHandler;

void TESObjectREFRSync_Remove(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (NPCDetachHandler). The animation-event handler calls TESObjectREFRSync_Remove on the actor and reports the event handled.
bool ExecuteHandler(NPCDetachHandler* handler, Actor& actor, const BSFixedString& tag)
{
    TESObjectREFRSync_Remove(&actor);
    return true;
}
}   // namespace f4m_140f6de80

// @f4 0x140f6de90
// EnableCharacterBumperHandler::executeHandler   animationeventhandlers.cpp:2925
namespace f4m_140f6dea0 {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueCharConBumperState(void* manager, void* argument, bool flag);

bool EnableCharacterBumperHandler_executeHandler(void* unused, void* argument)
{
    TaskQueueInterface_QueueCharConBumperState(TaskQueueInterface_pInstance, argument, true);
    return true;
}
}   // namespace f4m_140f6dea0

// @f4 0x140f6deb0
// DisableCharacterBumperHandler::executeHandler   animationeventhandlers.cpp:2934
namespace f4m_140f6dec0 {
class Actor;

class BSFixedString;

class DisableCharacterBumperHandler;

class HandlerTargetManager;
extern HandlerTargetManager* TaskQueueInterface_pInstance;                                        // the manager told about the actor
void TaskQueueInterface_QueueCharConBumperState(HandlerTargetManager* manager, Actor* actor, uint32_t flags);     // hands the actor to it

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (DisableCharacterBumperHandler). Hands
// the actor to TaskQueueInterface_pInstance through TaskQueueInterface_QueueCharConBumperState and reports the event handled.
bool ExecuteHandler(DisableCharacterBumperHandler* handler, Actor& actor, const BSFixedString& tag)
{
    TaskQueueInterface_QueueCharConBumperState(TaskQueueInterface_pInstance, &actor, 0);
    return true;
}
}   // namespace f4m_140f6dec0

// @f4 0x140f6ded0
// EnableCollisionHandler::executeHandler   animationeventhandlers.cpp:2943
namespace f4m_140f6dee0 {
class Actor;

class BSFixedString;

class EnableCollisionHandler;

void Actor_EnableCollision(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (EnableCollisionHandler). The animation-event handler calls Actor_EnableCollision on the actor and reports the event handled.
bool ExecuteHandler(EnableCollisionHandler* handler, Actor& actor, const BSFixedString& tag)
{
    Actor_EnableCollision(&actor);
    return true;
}
}   // namespace f4m_140f6dee0

// @f4 0x140f6def0
// DisableCollisionHandler::executeHandler   animationeventhandlers.cpp:2952
namespace f4m_140f6df00 {
class Actor;

class BSFixedString;

class DisableCollisionHandler;

void Actor_DisableCollision(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (DisableCollisionHandler). The animation-event handler calls Actor_DisableCollision on the actor and reports the event handled.
bool ExecuteHandler(DisableCollisionHandler* handler, Actor& actor, const BSFixedString& tag)
{
    Actor_DisableCollision(&actor);
    return true;
}
}   // namespace f4m_140f6df00

// @f4 0x140f6df10
// StartFloatingHandler::executeHandler   animationeventhandlers.cpp:2961
namespace f4m_140f6df20 {
class Actor;

class BSFixedString;

class StartFloatingHandler;

void Actor_StartFloating(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (StartFloatingHandler). The animation-event handler calls Actor_StartFloating on the actor and reports the event handled.
bool ExecuteHandler(StartFloatingHandler* handler, Actor& actor, const BSFixedString& tag)
{
    Actor_StartFloating(&actor);
    return true;
}
}   // namespace f4m_140f6df20

// @f4 0x140f6df30
// StopFloatingHandler::executeHandler   animationeventhandlers.cpp:2970
namespace f4m_140f6df40 {
class Actor;

class BSFixedString;

class StopFloatingHandler;

void Actor_StopFloating(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (StopFloatingHandler). The animation-event handler calls Actor_StopFloating on the actor and reports the event handled.
bool ExecuteHandler(StopFloatingHandler* handler, Actor& actor, const BSFixedString& tag)
{
    Actor_StopFloating(&actor);
    return true;
}
}   // namespace f4m_140f6df40

// @f4 0x140f6df50
// AnimationObjectLoadHandler::executeHandler   animationeventhandlers.cpp:2980
namespace f4m_140f6df60 {
// A named entry returned by the animation-object lookup. The byte at 0x1a is
// the object's type tag.
struct AnimObjectEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t type;
};

AnimObjectEntry* TESForm_GetFormByEditorID(void* name);
uint32_t* TESObjectREFR_GetHandle(void* actor, uint32_t* id);
void AnimationObjects_QueueAnimationObject(void* database, uint32_t* id, AnimObjectEntry* entry);
void BSFixedString_QLength(void* name);

extern void* DAT_1459d75c0;

// AnimationObjectLoadHandler, virtual function slot 1.  src: RTTI
class AnimationObjectLoadHandler {
public:
    bool AnimationObjectLoadHandler_executeHandler(void* actor, void* name);
};

// Resolves an animation object by name and, when it is one, registers it with
// the object database. The handler reports success in every case.
bool AnimationObjectLoadHandler::AnimationObjectLoadHandler_executeHandler(void* actor, void* name)
{
    AnimObjectEntry* entry = TESForm_GetFormByEditorID(name);
    if (entry && entry->type == 0x56) {
        uint32_t id;
        void* database = DAT_1459d75c0;
        AnimationObjects_QueueAnimationObject(database, TESObjectREFR_GetHandle(actor, &id), entry);
        return true;
    }
    BSFixedString_QLength(name);
    return true;
}
}   // namespace f4m_140f6df60

// @f4 0x140f6dfd0
// AnimationObjectDrawHandler::executeHandler   animationeventhandlers.cpp:3002
namespace f4m_140f6dfe0 {
class Actor;
class BSFixedString;
class AnimationObjectDrawHandler;

// src: modding community (ObjectRefHandle: a 32-bit handle, returned through the caller's buffer)
struct AnimObjectRefHandle {
    uint32_t value;

    AnimObjectRefHandle(const AnimObjectRefHandle& other) : value(other.value) {}
};

// src: reasoned layout from this function: a form (its type byte at +0x1A; 0x56 is an animation object)
struct AnimObjectForm {
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

// src: modding community (TESObjectREFR::GetHandle, called on the actor)
class AnimObjectActorView {
public:
    AnimObjectRefHandle TESObjectREFR_GetHandle();
};

// src: reasoned layout: the manager that loads animation objects for actors
class AnimObjectManager {
public:
    void AnimationObjects_DrawAnimationObject(const AnimObjectRefHandle& actor, AnimObjectForm* object);  // draws the object for the actor
};

extern AnimObjectManager* DAT_1459d75c0;

AnimObjectForm* TESForm_GetFormByEditorID(const BSFixedString& editorID);  // the form with that editor ID
void BSFixedString_QLength(const BSFixedString& text);                // reports an unknown animation object

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (AnimationObjectDrawHandler). Draws the animation object named by the event's tag for the actor, or reports it.
bool ExecuteHandler(AnimationObjectDrawHandler* handler, Actor& actor, const BSFixedString& tag)
{
    AnimObjectForm* object = TESForm_GetFormByEditorID(tag);
    if (object && object->formType == 0x56) {
        AnimObjectManager* manager = DAT_1459d75c0;
        manager->AnimationObjects_DrawAnimationObject(reinterpret_cast<AnimObjectActorView&>(actor).TESObjectREFR_GetHandle(), object);
    } else {
        BSFixedString_QLength(tag);
    }
    return true;
}
}   // namespace f4m_140f6dfe0

// @f4 0x140f6e050
// EnableCharacterPitchHandler::executeHandler   animationeventhandlers.cpp:3023
namespace f4m_140f6e060 {
uint64_t Actor_GetCharController(uint64_t);

uint8_t EnableCharacterPitchHandler_executeHandler(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = Actor_GetCharController(arg2);
    if (callResult1 == 0) {
        return 1;
    }
    *reinterpret_cast<uint32_t*>(callResult1 + 0x300) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x300) | 0x2000000);
    return 1;
}
}   // namespace f4m_140f6e060

// @f4 0x140f6e080
// DisableCharacterPitchHandler::executeHandler   animationeventhandlers.cpp:3037
namespace f4m_140f6e090 {
uint64_t Actor_GetCharController(uint64_t);

uint8_t DisableCharacterPitchHandler_executeHandler(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = Actor_GetCharController(arg2);
    if (callResult1 == 0) {
        return 1;
    }
    *reinterpret_cast<uint32_t*>(callResult1 + 0x300) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x300) & 0xfdffffffu);
    *reinterpret_cast<uint32_t*>(callResult1 + 0x334) = 0;
    return 1;
}
}   // namespace f4m_140f6e090

// @f4 0x140f6e0c0
// JumpAnimEventHandler::executeHandler   animationeventhandlers.cpp:3055
namespace f4m_140f6e0d0 {
class Actor;

class BSFixedString;

class JumpAnimEventHandler;

// src: reasoned layout from this function: the actor's character controller (slot 64 gives an object; a state at +0x2A0)
class JumpCharacterController {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void* v64();

    uint8_t unk008[0x298];
    uint8_t unk2A0[8];   // 2A0
};

// src: RTTI (.?AVActor@@); fields from this function
struct JumpActorView {
    uint8_t unk000[0x43c];
    uint32_t flags43C;   // 43C (bit 1)

    bool TestFlag(uint32_t bit) const throw() { return (flags43C >> bit) & 1; }
};

extern float DAT_14372aae8;   // the jump scale
extern float DAT_14372ab00;   // the extra scale for state 5
JumpCharacterController* Actor_GetCharController(Actor* actor);         // the actor's character controller
bool Actor_IsOnMount(Actor* actor);                            // a state test
float TESObjectREFR_GetScale(Actor* actor);                           // the actor's jump value
int32_t hknpCharacterContext_getState(void* state);                          // the controller's state
void bhkCharacterController_Jump(JumpCharacterController* controller, float value);  // starts the jump

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (JumpAnimEventHandler). Starts the jump on the actor's character controller with the scaled jump value (scaled again
// in state 5 without flag bit 1) and reports the event handled.
bool ExecuteHandler(JumpAnimEventHandler* handler, Actor& actor, const BSFixedString& tag)
{
    JumpCharacterController* controller = Actor_GetCharController(&actor);
    if (controller && controller->v64() && !Actor_IsOnMount(&actor)) {
        float scale = DAT_14372aae8;
        float value = TESObjectREFR_GetScale(&actor) * scale;
        if (hknpCharacterContext_getState(controller->unk2A0) == 5 && !reinterpret_cast<JumpActorView*>(&actor)->TestFlag(1)) {
            value *= DAT_14372ab00;
        }
        bhkCharacterController_Jump(controller, value);
    }
    return true;
}
}   // namespace f4m_140f6e0d0

// @f4 0x140f6e170
// IdleDialogueEnterHandler::executeHandler   animationeventhandlers.cpp:3071
namespace f4m_140f6e180 {
class IdleDialogueEnterHandler;

bool IdleDialogueEnterHandler_executeHandler(const IdleDialogueEnterHandler*)
{
    return true;
}
}   // namespace f4m_140f6e180

// @f4 0x140f6e180
// IdleDialogueExitHandler::executeHandler   animationeventhandlers.cpp:3076
namespace f4m_140f6e190 {
struct Actor;
struct ActorProcess;
struct ActorPackage;
struct ObjectReference;

struct ReferenceHandle
{
    uint32_t value;

};

struct ActorProcess { const ReferenceHandle* AIProcess_GetCurrentProcessIdleTarget(ReferenceHandle* result); };

struct ReferenceCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long references;
};

struct ObjectReference
{
    const void* formDispatch;
    uint32_t formFlags;
    uint32_t formId;
    void* formData;
    void* formSource;
    ReferenceCounted lifetime;
};

struct ReferenceLookup
{
    ObjectReference* reference;

    ReferenceLookup() : reference(0) {}

    void Release() const
    {
        ObjectReference* current = reference;
        if (current)
        {
            ReferenceCounted* lifetime = &current->lifetime;
            if ((_InterlockedDecrement(&lifetime->references) & 0x3ff) == 0)
                lifetime->DeleteThis();
        }
    }
};

struct Actor
{
    ActorProcess* Process() const
    {
        const size_t processOffset = 0x300;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ActorProcess* const*>(storage + processOffset);
    }
};

struct ActorTask
{
    bool IdleDialogueExitHandler_executeHandler(Actor* actor, uint32_t taskFlags);
};

ActorPackage* AIProcess_GetCurrentProcessIdle(ActorProcess* process);

bool BSPointerHandleManagerInterface_GetSmartPointer(const ReferenceHandle* handle, ObjectReference** reference);
void AIProcess_SetupSpecialIdle(ActorProcess* process, Actor* actor, uint32_t reason,
                   ActorPackage* package, bool immediate, ObjectReference* target);

bool ActorTask::IdleDialogueExitHandler_executeHandler(Actor* actor, uint32_t taskFlags)
{
    ActorProcess* process = actor->Process();
    if (process)
    {
        ActorPackage* package = AIProcess_GetCurrentProcessIdle(process);

        ReferenceHandle returnedHandle;
        const ReferenceHandle* handle = process->AIProcess_GetCurrentProcessIdleTarget(&returnedHandle);

        ReferenceLookup lookup;
        BSPointerHandleManagerInterface_GetSmartPointer(handle, &lookup.reference);
        const ReferenceLookup target = lookup;
        if (package)
            AIProcess_SetupSpecialIdle(process, actor, 0x35, package, true, target.reference);
        target.Release();
    }
    return true;
}
}   // namespace f4m_140f6e190

// @f4 0x140f6e240
// AnimatedCameraStartHandler::executeHandler   animationeventhandlers.cpp:3094
namespace f4m_140f6e250 {
extern void* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueStartAnimatedCamera(void*, void*, int);

bool AnimatedCameraStartHandler_executeHandler(void*, void*, void* object)
{
    TaskQueueInterface_QueueStartAnimatedCamera(TaskQueueInterface_pInstance, object, 0);
    return true;
}
}   // namespace f4m_140f6e250

// @f4 0x140f6e270
// AnimatedCameraDeltaStartHandler::executeHandler   animationeventhandlers.cpp:3103
namespace f4m_140f6e280 {
extern void* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueStartAnimatedCamera(void*, void*, bool);

bool AnimatedCameraDeltaStartHandler_executeHandler(void*, void*, void* object)
{
    TaskQueueInterface_QueueStartAnimatedCamera(TaskQueueInterface_pInstance, object, true);
    return true;
}
}   // namespace f4m_140f6e280

// @f4 0x140f6e2a0
// AnimatedCameraEndHandler::executeHandler   animationeventhandlers.cpp:3112
namespace f4m_140f6e2b0 {
extern void* DAT_1458ceb28;

void PlayerCamera_StopAnimatedMode(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool AnimatedCameraEndHandler_executeHandler(void* context, void* const& item)
{
    PlayerCamera_StopAnimatedMode(DAT_1458ceb28, item);
    return true;
}
}   // namespace f4m_140f6e2b0

// @f4 0x140f6e2c0
// PitchOverrideStartHandler::executeHandler   animationeventhandlers.cpp:3121
namespace f4m_140f6e2d0 {
extern void* DAT_1458ceb28;

void PlayerCamera_Set1stPersonCameraPitchOverride(void*, bool);
uint8_t PlayerCamera_QCameraEquals(void*, int);

bool PitchOverrideStartHandler_executeHandler()
{
    if (PlayerCamera_QCameraEquals(DAT_1458ceb28, 0) != 0) {
        PlayerCamera_Set1stPersonCameraPitchOverride(DAT_1458ceb28, true);
    }
    return true;
}
}   // namespace f4m_140f6e2d0

// @f4 0x140f6e300
// PitchOverrideEndHandler::executeHandler   animationeventhandlers.cpp:3132
namespace f4m_140f6e310 {
extern void* DAT_1458ceb28;

void PlayerCamera_Set1stPersonCameraPitchOverride(void*, int);
uint8_t PlayerCamera_QCameraEquals(void*, int);

bool PitchOverrideEndHandler_executeHandler()
{
    if (PlayerCamera_QCameraEquals(DAT_1458ceb28, 0) != 0) {
        PlayerCamera_Set1stPersonCameraPitchOverride(DAT_1458ceb28, 0);
    }
    return true;
}
}   // namespace f4m_140f6e310

// @f4 0x140f6e340
// ZeroPitchHandler::executeHandler   animationeventhandlers.cpp:3143
namespace f4m_140f6e350 {
extern void* DAT_1458ceb28;

void PlayerCamera_SetZeroOutPitch(void*, bool);

bool ZeroPitchHandler_executeHandler()
{
    PlayerCamera_SetZeroOutPitch(DAT_1458ceb28, true);
    return true;
}
}   // namespace f4m_140f6e350

// @f4 0x140f6e360
// WeaponFireHandler::executeHandler   animationeventhandlers.cpp:3154
namespace f4m_140f6e370 {
class BSStringPool
{
public:
    struct Entry;
};

class BSFixedString
{
public:
    unsigned int QLength() const;
    // Q14: declared throw() for the bytes, for the same reason as Actor::GetWeaponEquipIndex below.
    const char* QString() const throw();

    BSStringPool::Entry* pData;
};

class TESAmmo;
class AlchemyItem;

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// A reference-counted pointer: the object is deleted when its count drops to zero.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        Release(pObject);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
public:
    // The weapon data of an instance (also embedded in the weapon form itself).
    class InstanceData : public TBO_InstanceData
    {
    public:
        unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x110); }
        bool QAutomatic() const { return (QFlags() >> 15) & 1; } // flag 0x8000
    };

    const InstanceData& QWeaponData() const { return *reinterpret_cast<const InstanceData*>(reinterpret_cast<const char*>(this) + 0x198); }

    // Q14: declared throw() for the bytes, as Actor::GetAttackState below.
    static void Fire(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon, TESObjectREFR* apShooter, BGSEquipIndex aeEquipIndex,
                     TESAmmo* apAmmo, AlchemyItem* apPoison) throw();
};


// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_SWING = 2,
    ATTACK_STATE_HIT = 3,
    ATTACK_STATE_NEXT_ATTACK = 4,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BASH = 6,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_ATTACHED = 9,
    ATTACK_STATE_BOW_DRAWN = 10,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14,
    ATTACK_STATE_FIRE = 15,
    ATTACK_STATE_FIRING = 16,
    ATTACK_STATE_FIRED = 17
};

class Actor : public TESObjectREFR
{
public:
    // Q14: declared throw() for the bytes: the game function has no exception frame although a temporary with a
    // destructor is alive across these calls, which under /EHsc means they could not throw.
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) const throw();
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aeEquipIndex) const throw();
    void SetAttackState(BGSEquipIndex aeEquipIndex, ATTACK_STATE_ENUM aeState) throw();
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aeEquipIndex) const;
};

namespace NVFlex
{
    // Q14: declared throw() for the bytes, as Actor::GetAttackState above.
    void SpawnDebrisFromCreature(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon, Actor& arActor, BGSEquipIndex aeEquipIndex) throw();
}

// Whether the weapon fires automatically, from its instance data when it has one.
inline bool IsAutomatic(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon)
{
    return akWeapon.spInstanceData.pObject ? static_cast<const TESObjectWEAP::InstanceData*>(akWeapon.spInstanceData.pObject)->QAutomatic()
                                           : static_cast<const TESObjectWEAP*>(akWeapon.pObject)->QWeaponData().QAutomatic();
}


class WeaponFireHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6e370
bool WeaponFireHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex equipIndex = arPayload.QLength() == 0 ? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0))
                                                        : BGSEquipIndex(atoi(arPayload.QString()));
    BGSObjectInstanceT<TESObjectWEAP> weapon = arActor.GetCurrentWeapon(equipIndex);
    ATTACK_STATE_ENUM eState = arActor.GetAttackState(equipIndex);
    if (weapon.pObject)
    {
        if (eState >= ATTACK_STATE_FIRE && eState <= ATTACK_STATE_FIRED)
        {
            if (eState == ATTACK_STATE_FIRE)
                arActor.SetAttackState(equipIndex, IsAutomatic(weapon) ? ATTACK_STATE_FIRING : ATTACK_STATE_FIRED);
            TESObjectWEAP::Fire(weapon, &arActor, equipIndex, 0, 0);
        }
        if (weapon.pObject)
            NVFlex::SpawnDebrisFromCreature(weapon, arActor, equipIndex);
    }
    return true;
}
}   // namespace f4m_140f6e370

// @f4 0x140f6e4d0
// ReloadStateChangeHandler::executeHandler   animationeventhandlers.cpp:3185
namespace f4m_140f6e4e0 {
class Actor;

class BSFixedString;

class ReloadStateChangeHandler;

// src: reasoned layout from this function: the actor's state interface at +0x128 (slot 38 takes a flag)
class ReloadActorState {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38(bool flag);
};

// src: RTTI (.?AVActor@@); fields from this function
struct ReloadActorView {
    uint8_t unk000[0x128];
    ReloadActorState state;   // 128
};

// src: modding community (BSFixedString compares by its interned pointer)
inline bool SameReloadTag(const BSFixedString& a, const BSFixedString& b) throw()
{
    return *reinterpret_cast<const void* const*>(&a) == *reinterpret_cast<const void* const*>(&b);
}

const BSFixedString* BSAnimationGraphEventUtils_QStateEnterPayload();                              // the "reload started" tag
const BSFixedString* BSAnimationGraphEventUtils_QStateExitPayload();                              // the "reload ended" tag
void ActorState_SetGunState(ReloadActorState* state, uint32_t kind, bool on);  // sets the reload state

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (ReloadStateChangeHandler). Sets or clears reload state 4 for the two reload tags and reports the event handled.
bool ExecuteHandler(ReloadStateChangeHandler* handler, Actor& actor, const BSFixedString& tag)
{
    ReloadActorView* view = reinterpret_cast<ReloadActorView*>(&actor);
    if (SameReloadTag(tag, *BSAnimationGraphEventUtils_QStateEnterPayload())) {
        ActorState_SetGunState(&view->state, 4, true);
        view->state.v38(true);
    } else if (SameReloadTag(tag, *BSAnimationGraphEventUtils_QStateExitPayload())) {
        ActorState_SetGunState(&view->state, 4, false);
        view->state.v38(false);
    }
    return true;
}
}   // namespace f4m_140f6e4e0

// @f4 0x140f6e550
// ReloadCompleteHandler::executeHandler   animationeventhandlers.cpp:3200
namespace f4m_140f6e560 {
class TESForm { };
class TESObjectWEAP : public TESForm { };

// Q14: the out-of-line functions declared in this file carry throw(); see the note above ReloadCurrentWeapon.
class BSFixedString
{
public:
    unsigned int QLength() const throw();
    const char* QString() const throw();
    void* pData;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData() throw();
    long uiRefCount;   // 0x8
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr) throw()
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }
    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();

    TESForm* pObject;                               // 0x0
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x8
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject = 0, TBO_InstanceData* apInstanceData = 0) : BGSObjectInstance(apObject, apInstanceData) {}
};

class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}
    unsigned int uiIndex;
};

class Actor
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual void Unk0C0();
    virtual void Unk0C1();
    virtual void Unk0C2();
    virtual void Unk0C3();
    virtual void Unk0C4();
    virtual void Unk0C5();
    virtual void Unk0C6();
    virtual void Unk0C7();
    virtual void Unk0C8();
    virtual void Unk0C9();
    virtual void Unk0CA();
    virtual void Unk0CB();
    virtual void Unk0CC();
    virtual void Unk0CD();
    virtual void Unk0CE();
    virtual void Unk0CF();
    virtual void Unk0D0();
    virtual void Unk0D1();
    virtual void Unk0D2();
    virtual void Unk0D3();
    virtual void Unk0D4();
    virtual void Unk0D5();
    virtual void Unk0D6();
    virtual void Unk0D7();
    virtual void Unk0D8();
    virtual void Unk0D9();
    virtual void Unk0DA();
    virtual void Unk0DB();
    virtual void Unk0DC();
    virtual void Unk0DD();
    virtual void Unk0DE();
    virtual void Unk0DF();
    virtual void Unk0E0();
    virtual void Unk0E1();
    virtual void Unk0E2();
    virtual void Unk0E3();
    virtual void Unk0E4();
    virtual void Unk0E5();
    virtual void Unk0E6();
    virtual void Unk0E7();
    virtual void Unk0E8();
    virtual void Unk0E9();
    virtual void Unk0EA();
    virtual void Unk0EB();
    virtual void Unk0EC();
    virtual void Unk0ED();
    virtual void Unk0EE();
    virtual void ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex) throw();   // slot 0xEF

    void ReloadCurrentWeapon(BGSEquipIndex aEquipIndex) throw();
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const throw();
};

// Q14: the callees and this helper are declared throw() so that the temporary's constructed flag is stored
// after its constructor call, as in the game, without an exception frame.
inline void Actor::ReloadCurrentWeapon(BGSEquipIndex aEquipIndex) throw()
{
    ReloadWeapon(GetCurrentWeapon(aEquipIndex), aEquipIndex);
}

class ReloadCompleteHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6e560
bool ReloadCompleteHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex equipIndex = arPayload.QLength() == 0 ? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>()) : BGSEquipIndex(atoi(arPayload.QString()));
    arActor.ReloadCurrentWeapon(equipIndex);
    return true;
}
}   // namespace f4m_140f6e560

// @f4 0x140f6e630
// SightedStateChangeHandler::executeHandler   animationeventhandlers.cpp:3239
namespace f4m_140f6e640 {
void HandleSightedStageChangeEvent(void*, void*);

bool SightedStateChangeHandler_executeHandler(void*, void* object, void* object2)
{
    HandleSightedStageChangeEvent(object, object2);
    return true;
}
}   // namespace f4m_140f6e640

// @f4 0x140f6e650
// PlayerSightedStateChangeHandler::executeHandler   animationeventhandlers.cpp:3250
namespace f4m_140f6e660 {
class PlayerCharacter {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v6a();
    virtual void v6b();
    virtual void v6c();
    virtual void v6d();
    virtual void v6e();
    virtual void v6f();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v7a();
    virtual void v7b();
    virtual void v7c();
    virtual void v7d();
    virtual void v7e();
    virtual void v7f();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v8a();
    virtual void v8b();
    virtual void v8c();
    virtual void v8d();
    virtual bool IsInCombatState();

    uint8_t unk08[0xdfa];
    uint8_t playerFlags;
};

extern PlayerCharacter* pPlayer;

struct TESForm;
TESForm** BSAnimationGraphEventUtils_QStateExitPayload();

struct TargetList;
void HandleSightedStageChangeEvent(TargetList* list, TESForm** form);

struct TargetFilter {
    bool PlayerSightedStateChangeHandler_executeHandler(TargetList* list, TESForm** form);
};

// Adds the form unless the player is in the special state and it is the current form.
bool TargetFilter::PlayerSightedStateChangeHandler_executeHandler(TargetList* list, TESForm** form) {
    PlayerCharacter* player = pPlayer;
    if (!(player->playerFlags & 2) || player->IsInCombatState() || *form != *BSAnimationGraphEventUtils_QStateExitPayload()) {
        HandleSightedStageChangeEvent(list, form);
    }
    return true;
}
}   // namespace f4m_140f6e660

// @f4 0x140f6e6b0
// AttackStateChangeHandler::HandleAttackStateChange   animationeventhandlers.cpp:3264
namespace f4m_140f6e6c0 {
class BSStringPool
{
public:
    struct Entry;
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    BSStringPool::Entry* pData;
};

namespace BSAnimationGraphEventUtils
{
    const BSFixedString& QStateEnterPayload();
    const BSFixedString& QStateExitPayload();
}

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

extern const BGSEquipIndex BGSEquipIndex_INVALID; // no particular equip index

// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_FIRE = 15
};

enum GUN_STATE
{
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Closure of the lambda this function passes to Actor::ForEachAttackState (<lambda_7a2acddf96a8d48b6213a8e566565283>):
// it has no captures.
struct AttackStateLambda
{
};

class Actor
{
public:
    void SetAttackState(BGSEquipIndex aeEquipIndex, ATTACK_STATE_ENUM aeState);
    bool IsRangedAttacking(BGSEquipIndex aeEquipIndex) const;
    void SetGunState(GUN_STATE aeState, bool abValue);
    // Actor::ForEachAttackState<lambda> (the map has no name for this instance)
    BSContainer::ForEachResult Actor_ForEachAttackState(const AttackStateLambda& akFunctor);
};

class AttackStateChangeHandler
{
public:
    void HandleAttackStateChange(Actor& arActor, const BSFixedString& arPayload, BGSEquipIndex aEquipIndex);
};

// src: PC_PDB_2019 0x140f6e6c0
void AttackStateChangeHandler::HandleAttackStateChange(Actor& arActor, const BSFixedString& arPayload, BGSEquipIndex aEquipIndex)
{
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload())
    {
        arActor.SetAttackState(aEquipIndex, ATTACK_STATE_FIRE);
        arActor.SetGunState(static_cast<GUN_STATE>(7), true);
    }
    else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload())
    {
        if (arActor.IsRangedAttacking(BGSEquipIndex_INVALID))
            arActor.SetAttackState(aEquipIndex, ATTACK_STATE_NONE);
        if (arActor.Actor_ForEachAttackState(AttackStateLambda()) != BSContainer::kStop)
            arActor.SetGunState(static_cast<GUN_STATE>(7), false);
    }
}
}   // namespace f4m_140f6e6c0

// @f4 0x140f6e750
// AttackStateChangeHandler::executeHandler   animationeventhandlers.cpp:3284
namespace f4m_140f6e760 {
class Actor;

class BSFixedString;

class AttackStateChangeHandler;

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class AttackStateRefCounted {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: reasoned layout from BGSObjectInstance_ctor: a value and a reference held on its owner
struct AttackStateValue {
    void* unk00;                       // 00
    AttackStateRefCounted* owner;      // 08 (holds a reference)
};

void BGSObjectInstance_ctor(AttackStateValue* value, void* object, uint32_t flags);                         // builds an empty value
uint32_t* Actor_GetWeaponEquipIndex(Actor* actor, uint32_t* result, AttackStateValue* value);                  // the actor's attack state for it
void AttackStateChangeHandler_HandleAttackStateChange(AttackStateChangeHandler* handler, Actor* actor, const BSFixedString& tag, uint32_t state);  // the change itself

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (AttackStateChangeHandler). Applies the attack-state change for the actor's current state and reports the event
// handled.
bool ExecuteHandler(AttackStateChangeHandler* handler, Actor& actor, const BSFixedString& tag)
{
    AttackStateValue value;
    BGSObjectInstance_ctor(&value, 0, 0);
    uint32_t state;
    AttackStateChangeHandler_HandleAttackStateChange(handler, &actor, tag, *Actor_GetWeaponEquipIndex(&actor, &state, &value));
    AttackStateRefCounted* owner = value.owner;
    if (owner && _InterlockedDecrement(&owner->refCount) == 0) {
        owner->DeletingDestructor(1);
    }
    return true;
}
}   // namespace f4m_140f6e760

// @f4 0x140f6e7e0
// AttackStateChangeHandler0::executeHandler   animationeventhandlers.cpp:3293
namespace f4m_140f6e7f0 {
class Actor;

class BSFixedString;

class AttackStateChangeHandler0;

void AttackStateChangeHandler_HandleAttackStateChange(AttackStateChangeHandler0* handler, Actor& actor, const BSFixedString& tag, uint32_t state);   // the shared handling

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (AttackStateChangeHandler0). Runs the shared attack-state handling for state 0 and reports the event handled.
bool ExecuteHandler(AttackStateChangeHandler0* handler, Actor& actor, const BSFixedString& tag)
{
    AttackStateChangeHandler_HandleAttackStateChange(handler, actor, tag, 0);
    return true;
}
}   // namespace f4m_140f6e7f0

// @f4 0x140f6e800
// AttackStateChangeHandler1::executeHandler   animationeventhandlers.cpp:3302
namespace f4m_140f6e810 {
void AttackStateChangeHandler_HandleAttackStateChange(void* a, void* b, void* c, uint32_t kind);

bool AttackStateChangeHandler1_executeHandler(void* a, void* b, void* c)
{
    AttackStateChangeHandler_HandleAttackStateChange(a, b, c, 1);
    return true;
}
}   // namespace f4m_140f6e810

// @f4 0x140f6e820
// AttackStateChangeHandler2::executeHandler   animationeventhandlers.cpp:3311
namespace f4m_140f6e830 {
void AttackStateChangeHandler_HandleAttackStateChange(void* a, void* b, void* c, uint32_t kind);

bool AttackStateChangeHandler2_executeHandler(void* a, void* b, void* c)
{
    AttackStateChangeHandler_HandleAttackStateChange(a, b, c, 2);
    return true;
}
}   // namespace f4m_140f6e830

// @f4 0x140f6e840
// AttackStateChangeHandler3::executeHandler   animationeventhandlers.cpp:3320
namespace f4m_140f6e850 {
void AttackStateChangeHandler_HandleAttackStateChange(void* a, void* b, void* c, uint32_t kind);

bool AttackStateChangeHandler3_executeHandler(void* a, void* b, void* c)
{
    AttackStateChangeHandler_HandleAttackStateChange(a, b, c, 3);
    return true;
}
}   // namespace f4m_140f6e850

// @f4 0x140f6e860
// AttackStateChangeHandler4::executeHandler   animationeventhandlers.cpp:3329
namespace f4m_140f6e870 {
void AttackStateChangeHandler_HandleAttackStateChange(void* a, void* b, void* c, uint32_t kind);

bool AttackStateChangeHandler4_executeHandler(void* a, void* b, void* c)
{
    AttackStateChangeHandler_HandleAttackStateChange(a, b, c, 4);
    return true;
}
}   // namespace f4m_140f6e870

// @f4 0x140f6e880
// RelaxedStateChangeHandler::executeHandler   animationeventhandlers.cpp:3338
namespace f4m_140f6e890 {
void** BSAnimationGraphEventUtils_QStateEnterPayload(void* object);
void** BSAnimationGraphEventUtils_QStateExitPayload(void* object);
void Actor_SetGunState(void* target, int mode, bool flag);

// Notifies the target with a flag saying which of the object's two handles the argument matched; always true.
bool RelaxedStateChangeHandler_executeHandler(void* object, void* target, void** handle)
{
    void* first = *BSAnimationGraphEventUtils_QStateEnterPayload(object);
    if (*handle == first) {
        Actor_SetGunState(target, 1, true);
    } else {
        void* second = *BSAnimationGraphEventUtils_QStateExitPayload(first);
        if (*handle == second) {
            Actor_SetGunState(target, 1, false);
        }
    }
    return true;
}
}   // namespace f4m_140f6e890

// @f4 0x140f6e8e0
// AlertStateChangeHandler::executeHandler   animationeventhandlers.cpp:3353
namespace f4m_140f6e8f0 {
struct Actor_140f6e8f0;
struct Event_140f6e8f0 {
    uint64_t type;
};

const uint64_t* BSAnimationGraphEventUtils_QStateEnterPayload() throw();
const uint64_t* BSAnimationGraphEventUtils_QStateExitPayload() throw();
void Actor_SetGunState(Actor_140f6e8f0* actor, int a, bool b) throw();

class AlertStateChangeHandler {
public:
    virtual void Slot0();
    virtual bool AlertStateChangeHandler_executeHandler(Actor_140f6e8f0* actor, const Event_140f6e8f0* event);
};

bool AlertStateChangeHandler::AlertStateChangeHandler_executeHandler(Actor_140f6e8f0* actor, const Event_140f6e8f0* event)
{
    if (event->type == *BSAnimationGraphEventUtils_QStateEnterPayload())
        Actor_SetGunState(actor, 3, true);
    else if (event->type == *BSAnimationGraphEventUtils_QStateExitPayload())
        Actor_SetGunState(actor, 3, false);
    return true;
}
}   // namespace f4m_140f6e8f0

// @f4 0x140f6e940
// ReadyStateChangeHandler::executeHandler   animationeventhandlers.cpp:3368
namespace f4m_140f6e950 {
extern void** BSAnimationGraphEventUtils_QStateEnterPayload();
extern void** BSAnimationGraphEventUtils_QStateExitPayload();
extern void Actor_SetGunState(void* object, unsigned int flag, bool enabled);
// src: reasoned name; toggles object flag 5 for paired interned-string events.
bool HandlePairedObjectFlagEvent(void* handler, void* object, void* const* event)
{
    if (*event == *BSAnimationGraphEventUtils_QStateEnterPayload())
        Actor_SetGunState(object, 5, true);
    else if (*event == *BSAnimationGraphEventUtils_QStateExitPayload())
        Actor_SetGunState(object, 5, false);
    return true;
}
}   // namespace f4m_140f6e950

// @f4 0x140f6e9a0
// GunDownStateChangeHandler::executeHandler   animationeventhandlers.cpp:3384
namespace f4m_140f6e9b0 {
void* BSAnimationGraphEventUtils_QStateEnterPayload();
void* BSAnimationGraphEventUtils_QStateExitPayload();
void Actor_SetGunState(void* object, int flags, bool value);

bool GunDownStateChangeHandler_executeHandler(void* unused, void* object, uint64_t* expected)
{
    (void)unused;
    uint64_t* first = (uint64_t*)BSAnimationGraphEventUtils_QStateEnterPayload();
    uint64_t value = *first;
    if (*expected == value)
    {
        Actor_SetGunState(object, 2, true);
    }
    else
    {
        uint64_t* second = (uint64_t*)BSAnimationGraphEventUtils_QStateExitPayload();
        if (*expected == *second)
        {
            Actor_SetGunState(object, 2, false);
        }
    }
    return true;
}
}   // namespace f4m_140f6e9b0

// @f4 0x140f6ea00
// SneakStateChangeHandler::executeHandler   animationeventhandlers.cpp:3413
namespace f4m_140f6ea10 {
// The object whose virtual is called.  src: reasoned name
struct Obj
{
    void* m_pVtable;   // 0x00
};

// The object's vtable, with the entry this function uses.  src: reasoned name
struct VTable
{
    char pad000[0x900];
    void (*m_pVf900)(void* aObj, bool aFlag);   // 0x900
};

// The comparison source.  src: reasoned name
extern "C" void** BSAnimationGraphEventUtils_QStateEnterPayload(void* a1);

// The alternative comparison source.  src: reasoned name
extern "C" void** BSAnimationGraphEventUtils_QStateExitPayload(void* a1);

// Selects the flag from the current pointer and applies it.
// src: reasoned name
bool SneakStateChangeHandler_executeHandler(void* self, Obj* a2, void** a3)
{
    void* p = *BSAnimationGraphEventUtils_QStateEnterPayload(self);
    if (*a3 == p)
        ((VTable*)a2->m_pVtable)->m_pVf900(a2, true);
    else if (*a3 == *BSAnimationGraphEventUtils_QStateExitPayload(p))
        ((VTable*)a2->m_pVtable)->m_pVf900(a2, false);

    return true;
}
}   // namespace f4m_140f6ea10

// @f4 0x140f6ea50
// PlayerSneakStateChangeHandler::executeHandler   animationeventhandlers.cpp:3422
namespace f4m_140f6ea60 {
class Actor_140f6ea60 {
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void Reserved40();
    virtual void Reserved41();
    virtual void Reserved42();
    virtual void Reserved43();
    virtual void Reserved44();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void Reserved47();
    virtual void Reserved48();
    virtual void Reserved49();
    virtual void Reserved50();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void Reserved55();
    virtual void Reserved56();
    virtual void Reserved57();
    virtual void Reserved58();
    virtual void Reserved59();
    virtual void Reserved60();
    virtual void Reserved61();
    virtual void Reserved62();
    virtual void Reserved63();
    virtual void Reserved64();
    virtual void Reserved65();
    virtual void Reserved66();
    virtual void Reserved67();
    virtual void Reserved68();
    virtual void Reserved69();
    virtual void Reserved70();
    virtual void Reserved71();
    virtual void Reserved72();
    virtual void Reserved73();
    virtual void Reserved74();
    virtual void Reserved75();
    virtual void Reserved76();
    virtual void Reserved77();
    virtual void Reserved78();
    virtual void Reserved79();
    virtual void Reserved80();
    virtual void Reserved81();
    virtual void Reserved82();
    virtual void Reserved83();
    virtual void Reserved84();
    virtual void Reserved85();
    virtual void Reserved86();
    virtual void Reserved87();
    virtual void Reserved88();
    virtual void Reserved89();
    virtual void Reserved90();
    virtual void Reserved91();
    virtual void Reserved92();
    virtual void Reserved93();
    virtual void Reserved94();
    virtual void Reserved95();
    virtual void Reserved96();
    virtual void Reserved97();
    virtual void Reserved98();
    virtual void Reserved99();
    virtual void Reserved100();
    virtual void Reserved101();
    virtual void Reserved102();
    virtual void Reserved103();
    virtual void Reserved104();
    virtual void Reserved105();
    virtual void Reserved106();
    virtual void Reserved107();
    virtual void Reserved108();
    virtual void Reserved109();
    virtual void Reserved110();
    virtual void Reserved111();
    virtual void Reserved112();
    virtual void Reserved113();
    virtual void Reserved114();
    virtual void Reserved115();
    virtual void Reserved116();
    virtual void Reserved117();
    virtual void Reserved118();
    virtual void Reserved119();
    virtual void Reserved120();
    virtual void Reserved121();
    virtual void Reserved122();
    virtual void Reserved123();
    virtual void Reserved124();
    virtual void Reserved125();
    virtual void Reserved126();
    virtual void Reserved127();
    virtual void Reserved128();
    virtual void Reserved129();
    virtual void Reserved130();
    virtual void Reserved131();
    virtual void Reserved132();
    virtual void Reserved133();
    virtual void Reserved134();
    virtual void Reserved135();
    virtual void Reserved136();
    virtual void Reserved137();
    virtual void Reserved138();
    virtual void Reserved139();
    virtual void Reserved140();
    virtual void Reserved141();
    virtual void Reserved142();
    virtual void Reserved143();
    virtual void Reserved144();
    virtual void Reserved145();
    virtual void Reserved146();
    virtual void Reserved147();
    virtual void Reserved148();
    virtual void Reserved149();
    virtual void Reserved150();
    virtual void Reserved151();
    virtual void Reserved152();
    virtual void Reserved153();
    virtual void Reserved154();
    virtual void Reserved155();
    virtual void Reserved156();
    virtual void Reserved157();
    virtual void Reserved158();
    virtual void Reserved159();
    virtual void Reserved160();
    virtual void Reserved161();
    virtual void Reserved162();
    virtual void Reserved163();
    virtual void Reserved164();
    virtual void Reserved165();
    virtual void Reserved166();
    virtual void Reserved167();
    virtual void Reserved168();
    virtual void Reserved169();
    virtual void Reserved170();
    virtual void Reserved171();
    virtual void Reserved172();
    virtual void Reserved173();
    virtual void Reserved174();
    virtual void Reserved175();
    virtual void Reserved176();
    virtual void Reserved177();
    virtual void Reserved178();
    virtual void Reserved179();
    virtual void Reserved180();
    virtual void Reserved181();
    virtual void Reserved182();
    virtual void Reserved183();
    virtual void Reserved184();
    virtual void Reserved185();
    virtual void Reserved186();
    virtual void Reserved187();
    virtual void Reserved188();
    virtual void Reserved189();
    virtual void Reserved190();
    virtual void Reserved191();
    virtual void Reserved192();
    virtual void Reserved193();
    virtual void Reserved194();
    virtual void Reserved195();
    virtual void Reserved196();
    virtual void Reserved197();
    virtual void Reserved198();
    virtual void Reserved199();
    virtual void Reserved200();
    virtual void Reserved201();
    virtual void Reserved202();
    virtual void Reserved203();
    virtual void Reserved204();
    virtual void Reserved205();
    virtual void Reserved206();
    virtual void Reserved207();
    virtual void Reserved208();
    virtual void Reserved209();
    virtual void Reserved210();
    virtual void Reserved211();
    virtual void Reserved212();
    virtual void Reserved213();
    virtual void Reserved214();
    virtual void Reserved215();
    virtual void Reserved216();
    virtual void Reserved217();
    virtual void Reserved218();
    virtual void Reserved219();
    virtual void Reserved220();
    virtual void Reserved221();
    virtual void Reserved222();
    virtual void Reserved223();
    virtual void Reserved224();
    virtual void Reserved225();
    virtual void Reserved226();
    virtual void Reserved227();
    virtual void Reserved228();
    virtual void Reserved229();
    virtual void Reserved230();
    virtual void Reserved231();
    virtual void Reserved232();
    virtual void Reserved233();
    virtual void Reserved234();
    virtual void Reserved235();
    virtual void Reserved236();
    virtual void Reserved237();
    virtual void Reserved238();
    virtual void Reserved239();
    virtual void Reserved240();
    virtual void Reserved241();
    virtual void Reserved242();
    virtual void Reserved243();
    virtual void Reserved244();
    virtual void Reserved245();
    virtual void Reserved246();
    virtual void Reserved247();
    virtual void Reserved248();
    virtual void Reserved249();
    virtual void Reserved250();
    virtual void Reserved251();
    virtual void Reserved252();
    virtual void Reserved253();
    virtual void Reserved254();
    virtual void Reserved255();
    virtual void Reserved256();
    virtual void Reserved257();
    virtual void Reserved258();
    virtual void Reserved259();
    virtual void Reserved260();
    virtual void Reserved261();
    virtual void Reserved262();
    virtual void Reserved263();
    virtual void Reserved264();
    virtual void Reserved265();
    virtual void Reserved266();
    virtual void Reserved267();
    virtual void Reserved268();
    virtual void Reserved269();
    virtual void Reserved270();
    virtual void Reserved271();
    virtual void Reserved272();
    virtual void Reserved273();
    virtual void Reserved274();
    virtual void Reserved275();
    virtual void Reserved276();
    virtual void Reserved277();
    virtual void Reserved278();
    virtual void Reserved279();
    virtual void Reserved280();
    virtual void Reserved281();
    virtual void Reserved282();
    virtual void Reserved283();
    virtual void Reserved284();
    virtual void Reserved285();
    virtual void Reserved286();
    virtual void Reserved287();
    virtual void SetSneaking(bool sneaking);
};

struct Player_140f6ea60 {
    char pad[0xe02];
    uint8_t flags;
};
extern Player_140f6ea60* pPlayer;

struct Event_140f6ea60 {
    uint64_t id;
};
struct Id_140f6ea60 {
    uint64_t value;
};

Id_140f6ea60* BSAnimationGraphEventUtils_QStateEnterPayload();
Id_140f6ea60* BSAnimationGraphEventUtils_QStateExitPayload();

struct PlayerSneakStateChangeHandler_140f6ea60 {
    virtual void Reserved0();
    virtual bool PlayerSneakStateChangeHandler_executeHandler(Actor_140f6ea60* actor, const Event_140f6ea60* event);
};

bool PlayerSneakStateChangeHandler_140f6ea60::PlayerSneakStateChangeHandler_executeHandler(Actor_140f6ea60* actor, const Event_140f6ea60* event)
{
    if (!(pPlayer->flags & 2)) {
        if (event->id == BSAnimationGraphEventUtils_QStateEnterPayload()->value)
            actor->SetSneaking(true);
        else if (event->id == BSAnimationGraphEventUtils_QStateExitPayload()->value)
            actor->SetSneaking(false);
    }
    return true;
}
}   // namespace f4m_140f6ea60

// @f4 0x140f6eab0
// LoopingActivateHandler::executeHandler   animationeventhandlers.cpp:3432
namespace f4m_140f6eac0 {
extern void* TESObjectREFR_pPlayerRefr;
extern void* pPlayer;

void PlayerCharacter_DoLoopingActivate(void*);

bool LoopingActivateHandler_executeHandler(void*, void* value2)
{
    if (value2 == TESObjectREFR_pPlayerRefr) {
        PlayerCharacter_DoLoopingActivate(pPlayer);
    }
    return true;
}
}   // namespace f4m_140f6eac0

// @f4 0x140f6ebc0
// UncullBoneHandler::executeHandler   animationeventhandlers.cpp:3532
namespace f4m_140f6ebd0 {
void TESObjectREFR_SetBoneCulled(void*, void*, int);

void UncullBoneHandler_executeHandler(void* apArg1, void* apArg2, void* apArg3)
{
    TESObjectREFR_SetBoneCulled(apArg2, apArg3, 0);
}
}   // namespace f4m_140f6ebd0

// @f4 0x140f6ebe0
// CullFurnitureBoneHandler::executeHandler   animationeventhandlers.cpp:3542
namespace f4m_140f6ebf0 {
struct RefCounted_140f6ebf0 {
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Reference_140f6ebf0 {
    char pad[0x20];
    RefCounted_140f6ebf0 handleRef;
};

struct Actor_140f6ebf0 {
    char pad[0x300];
    void* process;
};

extern uint32_t BSUntypedPointerHandle_hNull;
uint32_t* AIProcess_GetCurrentFurnitureHandle(void* process, uint32_t* out);
void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t* handle, Reference_140f6ebf0** reference);
bool TESObjectREFR_SetBoneCulled(Reference_140f6ebf0* ref, void* arg, bool flag);

struct CullFurnitureBoneHandler {
    virtual void v0();
    virtual bool CullFurnitureBoneHandler_executeHandler(Actor_140f6ebf0* actor, void* arg);
};

bool CullFurnitureBoneHandler::CullFurnitureBoneHandler_executeHandler(Actor_140f6ebf0* actor, void* arg)
{
    uint32_t tmp;
    uint32_t a, b;
    const uint32_t* src;
    if (actor->process) {
        a = *AIProcess_GetCurrentFurnitureHandle(actor->process, &tmp);
        src = &a;
    } else {
        b = BSUntypedPointerHandle_hNull;
        src = &b;
    }
    uint32_t handle = *src;
    Reference_140f6ebf0* held = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &held);
    Reference_140f6ebf0* ref = held;
    if (ref) {
        bool result = TESObjectREFR_SetBoneCulled(ref, arg, true);
        RefCounted_140f6ebf0* c = &ref->handleRef;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->DeleteThis();
        return result;
    }
    return false;
}
}   // namespace f4m_140f6ebf0

// @f4 0x140f6eca0
// UncullFurnitureBoneHandler::executeHandler   animationeventhandlers.cpp:3556
namespace f4m_140f6ecb0 {
struct RefCounted_140f6ecb0 {
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Reference_140f6ecb0 {
    char pad[0x20];
    RefCounted_140f6ecb0 handleRef;
};

struct Actor_140f6ecb0 {
    char pad[0x300];
    void* process;
};

extern uint32_t BSUntypedPointerHandle_hNull;
uint32_t* AIProcess_GetCurrentFurnitureHandle(void* process, uint32_t* out);
void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t* handle, Reference_140f6ecb0** reference);
bool TESObjectREFR_SetBoneCulled(Reference_140f6ecb0* ref, void* arg, int flag);

struct UncullFurnitureBoneHandler {
    virtual void v0();
    virtual bool UncullFurnitureBoneHandler_executeHandler(Actor_140f6ecb0* actor, void* arg);
};

bool UncullFurnitureBoneHandler::UncullFurnitureBoneHandler_executeHandler(Actor_140f6ecb0* actor, void* arg)
{
    uint32_t tmp;
    uint32_t a, b;
    const uint32_t* src;
    if (actor->process) {
        a = *AIProcess_GetCurrentFurnitureHandle(actor->process, &tmp);
        src = &a;
    } else {
        b = BSUntypedPointerHandle_hNull;
        src = &b;
    }
    uint32_t handle = *src;
    Reference_140f6ecb0* held = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &held);
    Reference_140f6ecb0* ref = held;
    if (ref) {
        bool result = TESObjectREFR_SetBoneCulled(ref, arg, 0);
        RefCounted_140f6ecb0* c = &ref->handleRef;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->DeleteThis();
        return result;
    }
    return false;
}
}   // namespace f4m_140f6ecb0

// @f4 0x140f6ed60
// CullWeaponsHandler::executeHandler   animationeventhandlers.cpp:3569
namespace f4m_140f6ed70 {
struct Obj
{
    uint8_t m_auGap00[0x300];
    void*   m_pField300;
};
extern "C" bool AIProcess_SetWeaponBonesCulled(void* a1, void* a2, bool a3, int a4);
bool CullWeaponsHandler_executeHandler(void* self, Obj* obj)
{
    void* p = obj->m_pField300;
    if (p && AIProcess_SetWeaponBonesCulled(p, obj, true, 1))
        return true;
    return false;
}
}   // namespace f4m_140f6ed70

// @f4 0x140f6eda0
// UncullWeaponsHandler::executeHandler   animationeventhandlers.cpp:3577
namespace f4m_140f6edb0 {
struct Arg1;

struct Arg1
{
	char pad00[0x300];
	unsigned __int64 u300;
};

unsigned char AIProcess_SetWeaponBonesCulled(unsigned __int64, Arg1*, unsigned int, unsigned int);

unsigned char UncullWeaponsHandler_executeHandler(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u300;
	if (v0)
	{
	unsigned char r0 = AIProcess_SetWeaponBonesCulled(v0, apArg1, 0, 1);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140f6edb0

// @f4 0x140f6ede0
// IdleFlavorHandler::executeHandler   animationeventhandlers.cpp:3460
namespace f4m_140f6edf0 {
struct BGSAction;
struct ActionInputData { // ActionInput::Data  // src: PDB 1.10.155
    union {
        float fData;
        int iData;
        unsigned int uiData;
    };
};

struct ActionInput { // src: PDB 1.10.155
    void** vftable;
    void* spRef;
    void* spTargetRef;
    BGSAction* pAction;
    int ePriority;
    ActionInputData ActionData;
};

struct ActionOutput { // src: PDB 1.10.155
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    void* pSequence;
    void* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

struct BGSActionData : ActionInput, ActionOutput { // src: PDB 1.10.155
    unsigned int uiFlags;
};

struct TESActionData : BGSActionData { // src: PDB 1.10.155
};

struct Actor { // src: PDB 1.10.155
    char pad_000[0x48];
    char IAnimationGraphManagerHolder;
};

extern "C" {
extern const unsigned char DAT_142c4a270[];
extern const unsigned char DAT_142c4a2a8[];
extern unsigned char FlavorIdleFilterIndexStrSC_f[];

int BSFixedString_QLength(void* aPayload);                       // BSFixedString::QLength  // src: PDB 1.10.155
const char* BSFixedString_QString(void* aPayload);               // BSFixedString::QString  // src: PDB 1.10.155
__declspec(dllimport) int atoi(const char* aString);
void IAnimationGraphManagerHolder_SetGraphVariable(void* pMgr, const BSFixedString* pName, int aValue); // IAnimationGraphManagerHolder::SetGraphVariable  // src: PDB 1.10.155
void* AnimationSystemUtils_GetDefaultObjectForActionIdleFlavor();                                   // AnimationSystemUtils::GetDefaultObjectForActionIdleFlavor  // src: PDB 1.10.155
void ActionInput_ctor(ActionInput* pInput, int ePriority, Actor* arRef, BGSAction* pAction, void* pTargetRef, ActionInputData actionData); // ActionInput::ActionInput  // src: PDB 1.10.155
void BSFixedString_ctor_2(BSFixedString* pString);              // BSFixedString::BSFixedString  // src: PDB 1.10.155
bool BGSAnimationSystemUtils_RunActionOnActor(Actor* arActor, TESActionData* pData, bool bForce); // BGSAnimationSystemUtils::RunActionOnActor  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* pString);              // BSFixedString::~BSFixedString  // src: PDB 1.10.155
void ActionInput_dtor(ActionInput* pInput);                 // ActionInput::~ActionInput  // src: PDB 1.10.155
}

bool IdleFlavorHandler_executeHandler(void* aThis, Actor* arActor, void* arPayload) // IdleFlavorHandler::executeHandler  // src: PDB 1.10.155
{
    if (BSFixedString_QLength(arPayload) != 0)
    {
        const char* payloadString = BSFixedString_QString(arPayload);
        int flavorIndex = atoi(payloadString);
        IAnimationGraphManagerHolder_SetGraphVariable(&arActor->IAnimationGraphManagerHolder, (const BSFixedString*)FlavorIdleFilterIndexStrSC_f, flavorIndex);
    }

    ActionInputData actionInputData;
    actionInputData.fData = 0.0f;
    BGSAction* action = (BGSAction*)AnimationSystemUtils_GetDefaultObjectForActionIdleFlavor();

    TESActionData actionData;
    ActionInput_ctor(&actionData, 2, arActor, action, nullptr, actionInputData);
    BSFixedString_ctor_2(&actionData.AnimEvent);
    BSFixedString_ctor_2(&actionData.TargetAnimEvent);
    actionData.pSequence = nullptr;
    actionData.pAnimObjIdle = nullptr;
    actionData.vftable = (void**)DAT_142c4a2a8;
    actionData.iResult = 0;
    actionData.uiSequenceIndex = 0;
    actionData.uiFlags = 0;

    bool result = BGSAnimationSystemUtils_RunActionOnActor(arActor, &actionData, false);
    IAnimationGraphManagerHolder_SetGraphVariable(&arActor->IAnimationGraphManagerHolder, (const BSFixedString*)FlavorIdleFilterIndexStrSC_f, -1);
    actionData.vftable = (void**)DAT_142c4a270;
    BSFixedString_dtor(&actionData.TargetAnimEvent);
    BSFixedString_dtor(&actionData.AnimEvent);
    ActionInput_dtor(&actionData);
    return result;
}
}   // namespace f4m_140f6edf0

// @f4 0x140f6ef00
// PerformActivationHandler::executeHandler   animationeventhandlers.cpp:3479
namespace f4m_140f6ef10 {
// The object that owns the target pointer.  src: reasoned name
struct Holder
{
    uint8_t m_auUnk000[0x300];
    void* m_pTarget;   // 0x300
};

// Runs the target with the given flag.  src: reasoned name
extern "C" void AIProcess_SetActivateReady(void* pTarget, bool bFlag);

// Runs the holder's target when it is present.  src: reasoned name
bool PerformActivationHandler_executeHandler(void* pUnused, Holder* pHolder)
{
    if (pHolder->m_pTarget != NULL)
        AIProcess_SetActivateReady(pHolder->m_pTarget, true);
    return true;
}
}   // namespace f4m_140f6ef10

// @f4 0x140f6f0c0
// PipboyBootSequenceHandler::executeHandler   animationeventhandlers.cpp:3583
namespace f4m_140f6f0d0 {
extern const char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern uint32_t DAT_1458d4178;

void GenericMenu_ShowPipboyBootSequence(void*);
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

bool PipboyBootSequenceHandler_executeHandler()
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    GenericMenu_ShowPipboyBootSequence(DAT_1458d4170);
    return true;
}
}   // namespace f4m_140f6f0d0

// @f4 0x140f6f110
// FaceEmotionalIdleHandler::executeHandler   animationeventhandlers.cpp:3593
namespace f4m_140f6f120 {
uint64_t AIProcess_TransitionToExpression(uint64_t);

uint8_t FaceEmotionalIdleHandler_executeHandler(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
    if (!(value1 == 0)) {
        AIProcess_TransitionToExpression(value1);
        return 1;
    }
    return 0;
}
}   // namespace f4m_140f6f120

// @f4 0x140f6f260
// UseStealthBoyHandler::executeHandler   animationeventhandlers.cpp:3644
namespace f4m_140f6f270 {
struct VObject {
    virtual void Unk_00(int);
};
struct VObject2 {
    virtual unsigned char Unk_00(int);
};
typedef unsigned char (*Callback)(__int64);

extern __int64 TESObjectREFR_pPlayerRefr;
extern __int64 DAT_1459d75c8;
extern __int64 DAT_1459d9dd0;
extern __int64 DAT_1459dcd38;
extern __int64 pPlayer;
void BGSObjectInstance_ctor(__int64, __int64, int);
unsigned char TESObjectREFR_HasObjectId(__int64, int, int);
int ActorEquipManager_EquipObject(__int64, __int64, __int64, int, int, __int64, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
__int64 PlayerCharacter_GetActorDoingPlayerCommand(__int64);
unsigned char PlayerCharacter_SetActorDoingPlayerCommand(__int64, int);

unsigned char UseStealthBoyHandler_executeHandler(__int64 unused, __int64 value)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
    } locals;
    __int64 ptr;
    __int64 value2;
    __int64 value3;
    unsigned int value4;
    __int64 ptr2;
    unsigned char result;
    __int64 ptr3;
    __int64 ptr4;
    ptr = DAT_1459dcd38;
    if (value == TESObjectREFR_pPlayerRefr) {
        value2 = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer);
        value3 = value2;
    } else {
        value3 = 0;
    }
    if (ptr != 0) {
        value2 = ((Callback)*(__int64*)((char*)*(__int64*)ptr + 0x170))(ptr);
        if ((unsigned char)value2 != 0) {
            if (value3 != 0) {
                if (TESObjectREFR_HasObjectId(value3, (unsigned int)*(int*)((char*)ptr + 0x14), 0) != 0) {
                    BGSObjectInstance_ctor((__int64)&locals, ptr, 0);
                    value4 = ActorEquipManager_EquipObject(DAT_1459d75c8, value3, (__int64)&locals, 0, 1, 0, 0, 1, 1, 0, 0);
                    ptr2 = locals.second;
                    if (ptr2 != 0) {
                        if ((unsigned int)(int)_InterlockedExchangeAdd((long*)((char*)ptr2 + 8), (long)(int)(value4 | -1)) - 1 == 0) {
                            ((VObject*)ptr2)->Unk_00(1);
                        }
                    }
                    PlayerCharacter_SetActorDoingPlayerCommand(pPlayer, 0);
                    result = 1;
                    goto done;
                }
            }
            ptr3 = TESObjectREFR_HasObjectId(value, (unsigned int)*(int*)((char*)ptr + 0x14), 0);
            if ((unsigned char)ptr3 != 0) {
                BGSObjectInstance_ctor((__int64)&locals.third, ptr, 0);
                ptr3 = ActorEquipManager_EquipObject(DAT_1459d75c8, value, (__int64)&locals.third, 0, 1, 0, 0, 1, 1, 0, 0);
                ptr4 = locals.fourth;
                if (ptr4 != 0) {
                    ptr3 = (unsigned int)(int)_InterlockedExchangeAdd((long*)((char*)ptr4 + 8), (long)(int)((unsigned int)ptr3 | -1)) - 1;
                    if ((unsigned int)ptr3 == 0) {
                        ptr3 = ((VObject2*)ptr4)->Unk_00(1);
                    }
                }
            }
            if (value == TESObjectREFR_pPlayerRefr) {
                ptr3 = DAT_1459d9dd0;
                *(__int64*)((char*)ptr3 + 0x1b0) = 0;
            }
            result = 1;
            goto done;
        }
    }
    result = 0;
    done:
    return result;
}
}   // namespace f4m_140f6f270

// @f4 0x140f6f420
// HolotapeLoadedHandler::executeHandler   animationeventhandlers.cpp:3680
namespace f4m_140f6f430 {
struct PlayerCharacter;
struct ObjectReference;

extern PlayerCharacter* pPlayer;
void PlayerCharacter_PlayHolotape(PlayerCharacter* player, ObjectReference* target);

bool HolotapeLoadedHandler_executeHandler()
{
    PlayerCharacter_PlayHolotape(pPlayer, 0);
    return true;
}
}   // namespace f4m_140f6f430

// @f4 0x140f6f440
// AwakeSoundFadeHandler::executeHandler   animationeventhandlers.cpp:3692
namespace f4m_140f6f450 {
class Actor;

namespace ActorSounds  // src: PC_PDB_2019 0x140d6e4c0
{
    void FadeAwakeSound(Actor& arActor, float fFade, unsigned short uTime);
}

class AwakeSoundFadeHandler  // src: PC_PDB_2019 0x140f6f450
{
public:
    virtual bool executeHandler(Actor& arActor, BSFixedString const& arPayload);
};

// src: PC_PDB_2019 0x140f6f450
// Splits the payload into a fade time in seconds and a duration, then fades the awake sound.
bool AwakeSoundFadeHandler::executeHandler(Actor& arActor, BSFixedString const& arPayload)
{
    bool bFaded = false;
    if (arPayload.QLength() != 0) {
        int iField;
        unsigned short uFadeTime = 0;
        float fFade = 1.0f;
        const char* pCur = arPayload.QString();
        const char* pTok = arPayload.QString();
        iField = 0;
        char buf[260];

        do {
            if (pCur == nullptr)
                break;

            char ch = *pCur++;
            if ((ch & 0xDF) == 0) {
                unsigned int uiLen = (unsigned int)(pCur - pTok);
                if (uiLen > 0x103)
                    uiLen = 0x103;
                strncpy_s(buf, (size_t)uiLen + 1, pTok, uiLen);
                buf[uiLen] = 0;
                if (iField == 0) {
                    fFade = (float)atof(buf);
                    iField = 1;
                } else {
                    bFaded = true;
                    uFadeTime = (unsigned short)atoi(buf);
                }
                pTok = pCur;
            }
        } while (!bFaded);

        if (bFaded) {
            ActorSounds::FadeAwakeSound(arActor, fFade, uFadeTime);
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace f4m_140f6f450

// @f4 0x140f6f580
// AwakeSoundStopHandler::executeHandler   animationeventhandlers.cpp:3750
namespace f4m_140f6f590 {
class Actor;

class AwakeSoundStopHandler;

class BSFixedString;

void ActorSounds_StopAwakeSound(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (AwakeSoundStopHandler). The animation-event handler calls ActorSounds_StopAwakeSound on the actor and reports the event handled.
bool ExecuteHandler(AwakeSoundStopHandler* handler, Actor& actor, const BSFixedString& tag)
{
    ActorSounds_StopAwakeSound(&actor);
    return true;
}
}   // namespace f4m_140f6f590

// @f4 0x140f6f5a0
// AwakeSoundPauseHandler::executeHandler   animationeventhandlers.cpp:3760
namespace f4m_140f6f5b0 {
class Actor;

class AwakeSoundPauseHandler;

class BSFixedString;

void ActorSounds_PauseAwakeSound(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (AwakeSoundPauseHandler). The animation-event handler calls ActorSounds_PauseAwakeSound on the actor and reports the event handled.
bool ExecuteHandler(AwakeSoundPauseHandler* handler, Actor& actor, const BSFixedString& tag)
{
    ActorSounds_PauseAwakeSound(&actor);
    return true;
}
}   // namespace f4m_140f6f5b0

// @f4 0x140f6f5c0
// AwakeSoundResumeHandler::executeHandler   animationeventhandlers.cpp:3770
namespace f4m_140f6f5d0 {
class Actor;

class AwakeSoundResumeHandler;

class BSFixedString;

void ActorSounds_ResumeAwakeSound(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (AwakeSoundResumeHandler). The animation-event handler calls ActorSounds_ResumeAwakeSound on the actor and reports the event handled.
bool ExecuteHandler(AwakeSoundResumeHandler* handler, Actor& actor, const BSFixedString& tag)
{
    ActorSounds_ResumeAwakeSound(&actor);
    return true;
}
}   // namespace f4m_140f6f5d0

// @f4 0x140f6f5e0
// PairedAttackDialogueHandler::executeHandler   animationeventhandlers.cpp:3780
namespace f4m_140f6f5f0 {
struct BSFixedString_140f6f5f0 {
    const char* data;                   
};

struct BSPointerHandle_140f6f5f0 {
    uint32_t value;                     
};

struct Actor_140f6f5f0 {
    virtual void unk00() {}  virtual void unk08() {}  virtual void unk10() {}  virtual void unk18() {}
    virtual void unk20() {}  virtual void unk28() {}  virtual void unk30() {}  virtual void unk38() {}
    virtual void unk40() {}  virtual void unk48() {}  virtual void unk50() {}  virtual void unk58() {}
    virtual void unk60() {}  virtual void unk68() {}  virtual void unk70() {}  virtual void unk78() {}
    virtual void unk80() {}  virtual void unk88() {}  virtual void unk90() {}  virtual void unk98() {}
    virtual void unkA0() {}  virtual void unkA8() {}  virtual void unkB0() {}  virtual void unkB8() {}
    virtual void unkC0() {}  virtual void unkC8() {}  virtual void unkD0() {}  virtual void unkD8() {}
    virtual void unkE0() {}  virtual void unkE8() {}  virtual void unkF0() {}  virtual void unkF8() {}
    virtual void unk100() {} virtual void unk108() {} virtual void unk110() {} virtual void unk118() {}
    virtual void unk120() {} virtual void unk128() {} virtual void unk130() {} virtual void unk138() {}
    virtual void unk140() {} virtual void unk148() {} virtual void unk150() {} virtual void unk158() {}
    virtual void unk160() {} virtual void unk168() {} virtual void unk170() {} virtual void unk178() {}
    virtual void unk180() {} virtual void unk188() {} virtual void unk190() {} virtual void unk198() {}
    virtual void unk1A0() {} virtual void unk1A8() {} virtual void unk1B0() {} virtual void unk1B8() {}
    virtual void unk1C0() {} virtual void unk1C8() {} virtual void unk1D0() {} virtual void unk1D8() {}
    virtual void unk1E0() {} virtual void unk1E8() {} virtual void unk1F0() {} virtual void unk1F8() {}
    virtual void unk200() {} virtual void unk208() {} virtual void unk210() {} virtual void unk218() {}
    virtual void unk220() {} virtual void unk228() {} virtual void unk230() {} virtual void unk238() {}
    virtual void unk240() {} virtual void unk248() {} virtual void unk250() {} virtual void unk258() {}
    virtual void unk260() {} virtual void unk268() {} virtual void unk270() {} virtual void unk278() {}
    virtual void unk280() {} virtual void unk288() {} virtual void unk290() {} virtual void unk298() {}
    virtual void unk2A0() {} virtual void unk2A8() {} virtual void unk2B0() {} virtual void unk2B8() {}
    virtual void unk2C0() {} virtual void unk2C8() {} virtual void unk2D0() {} virtual void unk2D8() {}
    virtual void unk2E0() {} virtual void unk2E8() {} virtual void unk2F0() {} virtual void unk2F8() {}
    virtual void unk300() {}
    virtual void unk308(int arg) {}
    uint8_t unk08Data[0x2f8];           
    void* aiProcess;                    
};

void TESObjectREFR_GetHandle(Actor_140f6f5f0* actor, BSPointerHandle_140f6f5f0* handle);

struct BGSSynchronizedAnimationManager_140f6f5f0;

extern "C" {
    extern BGSSynchronizedAnimationManager_140f6f5f0* DAT_1459d7608;
}

struct BSScrapArray_140f6f5f0;

bool BGSSynchronizedAnimationManager_FindSceneCharacters(BGSSynchronizedAnimationManager_140f6f5f0* manager,
                   BSPointerHandle_140f6f5f0* handle,
                   BSScrapArray_140f6f5f0* array);

struct RefCounted_140f6f5f0 {
    virtual void unk00() {}
    virtual void release() {}
    long refCount;                      
};

struct TESObjectREFR_140f6f5f0 {
    uint8_t unk00[0x1a];                
    uint8_t type;                       
    uint8_t unk1b[5];                   
    RefCounted_140f6f5f0 refObj;        
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(BSScrapArray_140f6f5f0* array);

bool BSPointerHandleManagerInterface_GetSmartPointer_2(BSPointerHandle_140f6f5f0* handle,
                   TESObjectREFR_140f6f5f0** target);

void AIProcess_ProcessGreet(void* aiProcess, Actor_140f6f5f0* actor, int type,
                   int subtype, TESObjectREFR_140f6f5f0* greeter,
                   void* branch, bool b1, bool b2, bool b3, bool b4);

struct BSScrapArray_140f6f5f0 {
    void* unk00;                        
    BSPointerHandle_140f6f5f0* data;    
    uint32_t capacity;                  
    uint32_t unk14;                     
    BSTArrayBase base;                  
};

bool PairedAttackDialogueHandler_executeHandler(void* self, Actor_140f6f5f0& actor,
                   const BSFixedString_140f6f5f0* unused)
{
    actor.unk308(0);
    BSPointerHandle_140f6f5f0 actorHandle;
    TESObjectREFR_GetHandle(&actor, &actorHandle);

    BSScrapArray_140f6f5f0 array;
    array.unk00 = 0;
    array.data = 0;
    array.capacity = 0;
    BSTArrayBase_ctor(&array.base);

    BSPointerHandle_140f6f5f0 handleCopy = actorHandle;
    TESObjectREFR_140f6f5f0* greeter = 0;
    if (BGSSynchronizedAnimationManager_FindSceneCharacters(DAT_1459d7608, &handleCopy, &array)) {
        for (uint32_t index = 0; index < array.base.size; ++index) {
            if (greeter) break;
            BSPointerHandle_140f6f5f0& handle = array.data[index];
            if (handle.value == actorHandle.value) continue;
            TESObjectREFR_140f6f5f0* smartPointer = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &smartPointer);
            TESObjectREFR_140f6f5f0* target = smartPointer;
            if (!target) continue;
            RefCounted_140f6f5f0* refObj = &target->refObj;
            greeter = (target->type == 0x41) ? target : 0;
            if ((_InterlockedDecrement(&refObj->refCount) & 0x3ff) == 0)
                refObj->release();
        }
    }

    AIProcess_ProcessGreet(actor.aiProcess, &actor, 3, 45, greeter, 0, false, false, false, false);

    if (array.data) {
        BSScrapArrayAllocator_Deallocate(&array);
        array.base.size = 0;
    }
    BSTArrayBase_dtor(&array.base);
    return true;
}
}   // namespace f4m_140f6f5f0

// @f4 0x140f6f860
// WeaponDetachHandler::executeHandler   animationeventhandlers.cpp:3821
namespace f4m_140f6f870 {
class BSFixedString
{
public:
    unsigned int QLength() const;
    // Q14: declared throw() for the bytes, for the same reason as Actor::GetWeaponEquipIndex below.
    const char* QString() const throw();

    const char* pString;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// A reference-counted pointer: the object is deleted when its count drops to zero.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        Release(pObject);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_SWING = 2,
    ATTACK_STATE_HIT = 3,
    ATTACK_STATE_NEXT_ATTACK = 4,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BASH = 6,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_ATTACHED = 9,
    ATTACK_STATE_BOW_DRAWN = 10,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14,
    ATTACK_STATE_FIRE = 15,
    ATTACK_STATE_FIRING = 16
};

class Actor
{
public:
    // Q14: declared throw() for the bytes: the game function has no exception frame although a temporary with a
    // destructor is alive across these calls, which under /EHsc means they could not throw.
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) const throw();
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aeEquipIndex) const throw();
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aeEquipIndex) const;
};

class TaskQueueInterface
{
public:
    // Q14: declared throw() for the bytes, as Actor::GetAttackState above.
    void QueueRemoveWeapon(Actor* apActor, TESObjectWEAP* apWeapon, BGSEquipIndex aeEquipIndex) throw();
};

extern TaskQueueInterface* TaskQueueInterface_pInstance; // the task queue


class WeaponDetachHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6f870
bool WeaponDetachHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex equipIndex = arPayload.QLength() == 0 ? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0))
                                                        : BGSEquipIndex(atoi(arPayload.QString()));
    BGSObjectInstanceT<TESObjectWEAP> weapon = arActor.GetCurrentWeapon(equipIndex);
    ATTACK_STATE_ENUM eState = arActor.GetAttackState(equipIndex);
    if (weapon.pObject && (eState == ATTACK_STATE_FIRE || eState == ATTACK_STATE_FIRING))
        TaskQueueInterface_pInstance->QueueRemoveWeapon(&arActor, static_cast<TESObjectWEAP*>(weapon.pObject), equipIndex);
    return true;
}
}   // namespace f4m_140f6f870

// @f4 0x140f6f970
// StartPCapVoiceHandler::executeHandler   animationeventhandlers.cpp:3835
namespace f4m_140f6f980 {
class BSFixedString;
class Actor;
class BGSSoundOutput;
class DialogueResponse;

class TESTopicInfo
{
public:
    BGSSoundOutput* GetSoundOutputModel() const;

    // Bit 13 of the flags word at +0x44.
    bool QFlag13() const { return ((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x44) >> 13) & 1) != 0; }
    // The topic info at +0x30.
    TESTopicInfo* QInfo30() const { return *reinterpret_cast<TESTopicInfo* const*>(reinterpret_cast<const char*>(this) + 0x30); }
};

class DialogueItem
{
public:
    DialogueResponse* GetCurrentResponse() const;

    TESTopicInfo* QInfo() const { return *reinterpret_cast<TESTopicInfo* const*>(reinterpret_cast<const char*>(this) + 0x18); }
};

enum ACTOR_SOUND_HANDLE
{
};

class AIProcess
{
public:
    DialogueItem* GetGreetingInfo();
    void StopSoundHandle(ACTOR_SOUND_HANDLE aeHandle);
    void PlayVoiceFile(DialogueResponse* apResponse, Actor* apSpeaker, BGSSoundOutput* apOutputModel, bool abFlag);
    void SetPlayingPCap(bool abPlaying);
    void AIProcess_SetPCapLineFailed(bool abFailed); // AIProcess::SetPCapLineFailed (not in the map)
};

class Actor
{
public:
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    float QVoiceTimer() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x38c); }
};

class StartPCapVoiceHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6f980
bool StartPCapVoiceHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    if (arActor.QCurrentProcess())
    {
        if (arActor.QVoiceTimer() <= 0.0f)
        {
            DialogueItem* pGreeting = arActor.QCurrentProcess()->GetGreetingInfo();
            if (pGreeting)
            {
                DialogueResponse* pResponse = pGreeting->GetCurrentResponse();
                if (pResponse)
                {
                    BGSSoundOutput* pOutputModel = 0;
                    if (pGreeting->QInfo()->QFlag13() || (pGreeting->QInfo()->QInfo30() && pGreeting->QInfo()->QInfo30()->QFlag13()))
                        pOutputModel = pGreeting->QInfo()->GetSoundOutputModel();
                    arActor.QCurrentProcess()->StopSoundHandle(static_cast<ACTOR_SOUND_HANDLE>(0));
                    arActor.QCurrentProcess()->PlayVoiceFile(pResponse, &arActor, pOutputModel, true);
                }
            }
        }
        arActor.QCurrentProcess()->SetPlayingPCap(true);
        arActor.QCurrentProcess()->AIProcess_SetPCapLineFailed(false);
    }
    return true;
}
}   // namespace f4m_140f6f980

// @f4 0x140f6fa60
// EjectShellCasingHandler::executeHandler   animationeventhandlers.cpp:3867
namespace f4m_140f6fa70 {
// src: PC_PDB_2019 0x140f6fa70 (EjectShellCasingHandler::executeHandler, Game/AI/Animation/AnimationEventHandlers.cpp)
// The animation event handler that ejects a shell casing from the weapon in the payload's equip slot (or the slot
// of the actor's default weapon when the payload is empty).

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>; the count is at +8)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	~BSTSmartPointer()
	{
		T* p = pPtr;
		if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
			delete p;
	}

	T* pPtr;
};

// src: PC_PDB_2019 (TBO_InstanceData : BSIntrusiveRefCounted)
class TBO_InstanceData
{
public:
	virtual ~TBO_InstanceData();

	volatile long uiRefCount;   // 08
};

class TESForm;
class TESObjectWEAP;

// src: PC_PDB_2019
class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();

	TESForm* pObject;                                    // 00
	BSTSmartPointer<TBO_InstanceData> spInstanceData;    // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>: a form and its instance data)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
	BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

// src: PC_PDB_2019
class BGSEquipIndex
{
public:
	BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

	unsigned int uiIndex;
};

// src: PC_PDB_2019
class BSFixedString
{
public:
	const char* QString() const throw();
	unsigned int QLength() const throw();

	void* pData;
};

// src: PC_PDB_2019 (TESObjectWEAP, reduced)
class TESObjectWEAP
{
public:
	static void EjectShellCasing(TESObjectREFR& arRef, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex) throw();
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR
{
public:
	BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
	BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const throw();
};

// src: PC_PDB_2019
template <class T, class U>
class IHandlerFunctor
{
public:
	virtual ~IHandlerFunctor() {}
	virtual bool executeHandler(T& arHandler, const U& arParameter) = 0;

	unsigned int uiRefCount;   // 08
};

// src: PC_PDB_2019
class EjectShellCasingHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
	virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

bool EjectShellCasingHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
	BGSEquipIndex kEquipIndex = arPayload.QLength() == 0
		? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0))
		: BGSEquipIndex(atoi(arPayload.QString()));
	BGSObjectInstanceT<TESObjectWEAP> kWeapon = arActor.GetCurrentWeapon(kEquipIndex);
	if (kWeapon.pObject)
		TESObjectWEAP::EjectShellCasing(arActor, kWeapon, kEquipIndex);
	return true;
}
}   // namespace f4m_140f6fa70

// @f4 0x140f6fb60
// SandManKillHandler::executeHandler   animationeventhandlers.cpp:3879
namespace f4m_140f6fb70 {
class Actor;

class BSFixedString;

class SandManKillHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct SandManKillHandlerActorView {
    uint8_t unk000[0x300];
    void* unk300;   // 300
};

void AIProcess_CallVampireFeedAttack(void* value);   // the handling of the actor's +0x300 object

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (SandManKillHandler). Runs
// AIProcess_CallVampireFeedAttack on the actor's +0x300 object when it has one and reports the event handled.
bool ExecuteHandler(SandManKillHandler* handler, Actor& actor, const BSFixedString& tag)
{
    void* value = reinterpret_cast<SandManKillHandlerActorView*>(&actor)->unk300;
    if (value) {
        AIProcess_CallVampireFeedAttack(value);
    }
    return true;
}
}   // namespace f4m_140f6fb70

// @f4 0x140f6fb90
// KnockdownHandler::executeHandler   animationeventhandlers.cpp:3888
namespace f4m_140f6fba0 {
struct AIProcess;
struct BGSAction;

struct ActionInputData { // ActionInput::Data  // src: PDB 1.10.155
    union {
        float fData;
        int iData;
        unsigned int uiData;
    };
};

struct ActionInput { // src: PDB 1.10.155
    void** vftable;
    void* spRef;
    void* spTargetRef;
    BGSAction* pAction;
    int ePriority;
    ActionInputData ActionData;
};

struct ActionOutput { // src: PDB 1.10.155
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    void* pSequence;
    const void* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

struct BGSActionData : ActionInput, ActionOutput { // src: PDB 1.10.155
    unsigned int uiFlags;
};

struct TESActionData : BGSActionData { // src: PDB 1.10.155
};

struct NiPoint3A { // src: PDB 1.10.155
    float x;
    float y;
    float z;
    float pad;
};

struct ObjectRefData { // OBJ_REFR  // src: PDB 1.10.155
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
};

struct Actor { // src: PDB 1.10.155
    void** vftable;
    char pad_008[0xb8];
    ObjectRefData data;
    char pad_0e8[0x218];
    AIProcess* pCurrentProcess;
};

extern "C" {
extern const unsigned char DAT_142c4a270[];
extern const unsigned char DAT_142c4a2a8[];
extern unsigned __int64 DAT_1459d7608;

bool Actor_CanKnockDown(Actor* arActor, bool abArg);                    // Actor::CanKnockDown  // src: PDB 1.10.155
unsigned int Actor_GetProcessLevel(Actor* arActor);                        // Actor::GetProcessLevel  // src: PDB 1.10.155
void AIProcess_KnockExplosion(AIProcess* pProcess, Actor* arActor, NiPoint3A* pLocation, float fMagnitude); // AIProcess::KnockExplosion  // src: PDB 1.10.155
void* TESObjectREFR_GetHandle(Actor* arRef, void* pOut);                     // TESObjectREFR::GetHandle  // src: PDB 1.10.155
void BGSSynchronizedAnimationManager_DisableSynchronizationForReference(void* pManager, void* pHandle);                 // BGSSynchronizedAnimationManager::DisableSynchronizationForReference  // src: PDB 1.10.155
void* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();                                             // AnimationSystemUtils::GetDefaultObjectForActionInitializeToBaseState  // src: PDB 1.10.155
void ActionInput_ctor(ActionInput* pInput, int ePriority, Actor* arRef, BGSAction* pAction, void* pTargetRef, ActionInputData actionData); // ActionInput::ActionInput  // src: PDB 1.10.155
void BSFixedString_ctor_2(BSFixedString* pString);                        // BSFixedString::BSFixedString  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* pString);                        // BSFixedString::~BSFixedString  // src: PDB 1.10.155
void TESActionData_DoIt(TESActionData* pData);                          // TESActionData::DoIt  // src: PDB 1.10.155
void ActionInput_dtor(ActionInput* pInput);                           // ActionInput::~ActionInput  // src: PDB 1.10.155
}

char KnockdownHandler_executeHandler(void* aThis, Actor* arActor, const void* arFormal) // KnockdownHandler::executeHandler  // src: PDB 1.10.155
{
    if (Actor_CanKnockDown(arActor, false))
    {
        AIProcess* currentProcess = arActor->pCurrentProcess;
        if (currentProcess != nullptr && Actor_GetProcessLevel(arActor) == 0)
        {
            AIProcess_KnockExplosion(currentProcess, arActor, &arActor->data.Location, 0.0f);
            void* syncManager = (void*)DAT_1459d7608;
            unsigned __int64 handleOut;
            void* handle = TESObjectREFR_GetHandle(arActor, &handleOut);
            BGSSynchronizedAnimationManager_DisableSynchronizationForReference(syncManager, handle);
        }
    }
    else if (((bool(__fastcall*)(Actor*, bool))arActor->vftable[0xC0])(arActor, true))
    {
        ActionInputData actionInputData;
        actionInputData.fData = 0.0f;
        BGSAction* action = (BGSAction*)AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();
        TESActionData actionData;
        ActionInput_ctor(&actionData, 2, arActor, action, nullptr, actionInputData);
        BSFixedString_ctor_2(&actionData.AnimEvent);
        BSFixedString_ctor_2(&actionData.TargetAnimEvent);
        actionData.pSequence = nullptr;
        actionData.pAnimObjIdle = nullptr;
        actionData.vftable = (void**)DAT_142c4a2a8;
        actionData.iResult = 0;
        actionData.uiSequenceIndex = 0;
        actionData.uiFlags = 0;
        TESActionData_DoIt(&actionData);
        actionData.vftable = (void**)DAT_142c4a270;
        BSFixedString_dtor(&actionData.TargetAnimEvent);
        BSFixedString_dtor(&actionData.AnimEvent);
        ActionInput_dtor(&actionData);
    }
    return 1;
}
}   // namespace f4m_140f6fba0

// @f4 0x140f6fcf0
// KnockdownTargetHandler::executeHandler   animationeventhandlers.cpp:3910
namespace f4m_140f6fd00 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <uint32_t Bits, uint32_t Age>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) throw() : handle(o.handle) {}
    uint32_t handle;
};

template <class T, class U>
class BSPointerHandle : public U
{
};

class BSFixedString;
class Actor;
class HandleManager;
class AIProcess;

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : pObject(0) {}
    T* pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& aspOut) throw();
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();

    char pad00[0x20];
    class RefCountedHandle {
    public:
        virtual void Slot0();
        virtual void DeleteThis() throw();
        volatile long count;
        void DecRefHandle() throw()
        {
            if (((_InterlockedExchangeAdd(&count, -1) - 1) & 0x3ff) == 0)
                DeleteThis();
        }
    } kHandle;                  // 0x20

    void DecRef() throw() { kHandle.DecRefHandle(); }
};

class BGSSynchronizedAnimationManager
{
public:
    bool DisableSynchronizationForReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) throw();
};

extern BGSSynchronizedAnimationManager* DAT_1459d7608;      // pinstanceS
extern const float DAT_14379b888;

class Actor : public TESObjectREFR
{
public:
    bool CanKnockDown(bool abFlag) throw();

    char pad30[0x300 - 0x30];
    AIProcess* pCurrentProcess;     // 0x300
    char pad308[0x380 - 0x308];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;    // 0x380
};

class AIProcess
{
public:
    void KnockExplosion(Actor* apActor, const NiPoint3& arPos, float afForce) throw();
};

int Actor_GetProcessLevel(Actor* actor) throw();

class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Actor& arActor, const BSFixedString&) = 0;
};

class KnockdownTargetHandler : public IHandlerFunctor
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6fd00
bool KnockdownTargetHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    NiPointer<Actor> spcombatTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget = arActor.hCurrentCombatTarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, spcombatTarget);
    Actor* target = spcombatTarget.pObject;
    if (target)
    {
        if (target->CanKnockDown(false))
        {
            AIProcess* process = target->pCurrentProcess;
            if (process && Actor_GetProcessLevel(target) == 0)
            {
                process->KnockExplosion(target, *(const NiPoint3*)((char*)&arActor + 0xd0), DAT_14379b888);
                BGSSynchronizedAnimationManager* pManager = DAT_1459d7608;
                pManager->DisableSynchronizationForReference(target->GetHandle());
            }
        }
        target->DecRef();
    }
    return true;
}
}   // namespace f4m_140f6fd00

// @f4 0x140f6fdd0
// SyncDeferDeathHandler::executeHandler   animationeventhandlers.cpp:3926
namespace f4m_140f6fde0 {
struct Actor;

// Interned engine string (BSFixedString: one pointer into the string pool, compared by identity).
struct FixedString
{
    const char* data;
};

const FixedString* BSAnimationGraphEventUtils_QStateEnterPayload();
const FixedString* BSAnimationGraphEventUtils_QStateExitPayload();
void Actor_StartDeferredKill(Actor* actor, bool value);
void Actor_EndDeferredKill(Actor* actor, bool value);

// Animation event handler for deferred-death sync (RTTI name SyncDeferDeathHandler).
class SyncDeferDeathHandler
{
public:
    bool SyncDeferDeathHandler_executeHandler(Actor* actor, const FixedString* eventName);
};

// Clears the matching deferred-death state on the actor for either of the two sync events.
bool SyncDeferDeathHandler::SyncDeferDeathHandler_executeHandler(Actor* actor, const FixedString* eventName)
{
    if (eventName->data == BSAnimationGraphEventUtils_QStateEnterPayload()->data)
        Actor_StartDeferredKill(actor, false);
    else if (eventName->data == BSAnimationGraphEventUtils_QStateExitPayload()->data)
        Actor_EndDeferredKill(actor, false);
    return true;
}
}   // namespace f4m_140f6fde0

// @f4 0x140f6fe30
// SyncEarlyExitHandler::executeHandler   animationeventhandlers.cpp:3937
namespace f4m_140f6fe40 {
extern void* DAT_1459d7608;

void BGSSynchronizedAnimationManager_FlagActorForEarlyExit(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool SyncEarlyExitHandler_executeHandler(void* context, void* const& item)
{
    BGSSynchronizedAnimationManager_FlagActorForEarlyExit(DAT_1459d7608, item);
    return true;
}
}   // namespace f4m_140f6fe40

// @f4 0x140f6fe50
// PlayerFastEquipSoundHandler::executeHandler   animationeventhandlers.cpp:3944
namespace f4m_140f6fe60 {
class Actor;

class BSFixedString;

class PlayerFastEquipSoundHandler;
class NiAVObject;

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class FastEquipRefCounted {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
    uint8_t unk0C[0x3c];
    void* sound;             // 48
};

// src: reasoned layout from this function: the equipped item (its sound at +0x1E0)
struct FastEquipItem {
    uint8_t unk000[0x1e0];
    void* sound;   // 1E0
};

// src: reasoned layout from this function: the query result, the item and a reference held on its owner
struct FastEquipResult {
    FastEquipItem* item;            // 00
    FastEquipRefCounted* owner;     // 08 (holds a reference)
};

// src: RTTI (.?AVActor@@); slot 140 gives its 3D node; fields from this function
class FastEquipActorView {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* v140();

    uint8_t unk008[0xc8];
    uint8_t unk0D0[8];   // D0
};

extern uint32_t BGSEquipIndex_DEFAULT;   // the key the query uses
void Actor_GetCurrentWeapon(Actor* actor, FastEquipResult* result, uint32_t key);                  // finds the equipped item
void BGSAudio_PlayOneShot(void* sound, uint32_t flags, void* position, NiAVObject* node);       // plays the sound

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (PlayerFastEquipSoundHandler). Plays the equipped item's sound (the owner's, else the item's own) at the actor and
// reports the event handled.
bool ExecuteHandler(PlayerFastEquipSoundHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FastEquipResult result;
    Actor_GetCurrentWeapon(&actor, &result, BGSEquipIndex_DEFAULT);
    if (result.item) {
        void* sound = result.owner ? result.owner->sound : result.item->sound;
        if (sound) {
            FastEquipActorView* view = reinterpret_cast<FastEquipActorView*>(&actor);
            BGSAudio_PlayOneShot(sound, 0, view->unk0D0, view->v140());
        }
    }
    FastEquipRefCounted* owner = result.owner;
    if (owner && _InterlockedDecrement(&owner->refCount) == 0) {
        owner->DeletingDestructor(1);
    }
    return true;
}
}   // namespace f4m_140f6fe60

// @f4 0x140f6fef0
// DesyncInteractionHandler::executeHandler   animationeventhandlers.cpp:3956
namespace f4m_140f6ff00 {
struct Actor;

// RefrInteraction::Desync(Actor*, bool)   // src: PDB 1.10.155
void RefrInteraction_Desync(Actor* actor, bool desync);

// DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>   // src: RTTI
struct DesyncInteractionHandler
{
    bool executeHandler(Actor* actor, const BSFixedString& formal);
};

// src: PDB 1.10.155
bool DesyncInteractionHandler::executeHandler(Actor* actor, const BSFixedString& formal)
{
    (void)formal;
    RefrInteraction_Desync(actor, true);
    return true;
}
}   // namespace f4m_140f6ff00

// @f4 0x140f6ff10
// UpdateSightedHandler::executeHandler   animationeventhandlers.cpp:3968
namespace f4m_140f6ff20 {
class Actor;
class BSFixedString;
class UpdateSightedHandler;

extern BSFixedString FixedStrings_strSyncSightedState;  // the animation-graph variable this handler reads

// src: modding community (IAnimationGraphManagerHolder: GetGraphVariableImplBool is vtable slot 21)
class SightedGraphHolder {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual bool GetGraphVariableImplBool(const BSFixedString& name, bool& value);  // slot 21
};

// src: modding community (Actor: its IAnimationGraphManagerHolder base at +0x48); the 4-bit state at bits 14-17 of
// the flags at +0x134 from this function
struct ActorSightedView {
    uint8_t unk000[0x48];
    SightedGraphHolder graphHolder;  // 48
    uint8_t unk050[0x134 - 0x50];
    uint32_t unk134a : 14;
    uint32_t stateBits : 4;           // 134 bits 14-17
    uint32_t unk134b : 14;
};

// src: reasoned name: the actor's 4-bit state at bits 14-17, 6 and 8 being the sighted ones
inline bool IsSighted(const ActorSightedView* view)
{
    return view->stateBits == 6 || view->stateBits == 8;
}

void Actor_PerformAction(Actor* actor, int state, int unused);  // moves the actor to the given sighted state (0x6E / 0x6F)

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (UpdateSightedHandler). Reads the graph's sighted variable and, when it disagrees with the actor's state
// (states 6 and 8 count as sighted), switches the actor to state 0x6E (sighted) or 0x6F.
bool ExecuteHandler(UpdateSightedHandler* handler, Actor& actor, const BSFixedString& tag)
{
    ActorSightedView* view = reinterpret_cast<ActorSightedView*>(&actor);
    bool sighted;
    if (view->graphHolder.GetGraphVariableImplBool(FixedStrings_strSyncSightedState, sighted)) {
        if (IsSighted(view) != sighted) {
            if (sighted) {
                Actor_PerformAction(&actor, 0x6E, 0);
            } else {
                Actor_PerformAction(&actor, 0x6F, 0);
            }
        }
    }
    return true;
}
}   // namespace f4m_140f6ff20

// @f4 0x140f6ff90
// GetEquipIndexFromPayload   animationeventhandlers.cpp:1251
namespace f4m_140f6ffa0 {
struct Object_140f6ffa0;
struct Object2_140f6ffa0;
struct Object3_140f6ffa0;

struct Object_140f6ffa0
{
    int m0; 
};

struct Object2_140f6ffa0
{
    int m0; 
};

struct Object3_140f6ffa0
{
    virtual void* unk0(int);
    int m8; 
};

struct StackObj20_140f6ffa0
{
    uint8_t pad0[0x8];
    Object3_140f6ffa0* m8; 
};


extern "C" void* BGSObjectInstance_ctor(void*, int, int);
extern "C" void* Actor_GetWeaponEquipIndex(void*, void*, void*);
extern "C" void* BSFixedString_QString(void*);
extern "C" int BSFixedString_QLength(void*, void*, void*);
extern "C" int (*imp_atoi)(void*);

void* GetEquipIndexFromPayload_f(Object2_140f6ffa0* apArg1, void* apArg2, void* apArg3)
{
    int tmp;
    StackObj20_140f6ffa0 tmp2;
    int tmp3;
    tmp = 0;
    int result = BSFixedString_QLength(apArg3, apArg2, apArg3);
    void* value6;
    int value7;
    if (result == 0)
    {
        BGSObjectInstance_ctor(&tmp2, 0, 0);
        value7 = 1;
        value6 = Actor_GetWeaponEquipIndex(apArg2, &tmp3, &tmp2);
    }
    else
    {
        void* result4 = BSFixedString_QString(apArg3);
        int result5 = imp_atoi(result4);
        tmp = result5;
        value6 = &tmp;
        value7 = 0;
    }
    apArg1->m0 = *(int*)value6;
    if ((value7 & 1) != 0 && tmp2.m8 != 0)
    {
        Object3_140f6ffa0* ref = tmp2.m8;
        if (_InterlockedDecrement((long*)&ref->m8) == 0)
        {
            ref->unk0(1);
        }
    }
    return apArg1;
}
}   // namespace f4m_140f6ffa0

// @f4 0x140f70040
// GetMeleeEquipIndexFromPayload   animationeventhandlers.cpp:1260
namespace f4m_140f70050 {
extern "C" __declspec(dllimport) int atoi(const char* str);

extern "C" int BGSEquipIndex_INVALID;

struct RefCounted_140f70050
{
    virtual void unk00(int flags) = 0;    
    long refCount;                          
};

struct Temporary_140f70050
{
    int unk00;                              
    int unk04;                              
    RefCounted_140f70050* object;           
};

struct Result_140f70050
{
    int value;                              
};

extern "C" int BSFixedString_QLength(const char* text);
extern "C" const char* BSFixedString_QString(const char* text);
extern "C" int* Actor_GetCurrentMeleeAttackEquipIndex(void* context, int* out);
extern "C" void BGSObjectInstance_ctor(Temporary_140f70050* object, int first, int second);
extern "C" int* Actor_GetWeaponEquipIndex(void* context, int* out, Temporary_140f70050* object);

Result_140f70050* GetMeleeEquipIndexFromPayload_f(Result_140f70050* result, void* context, const char* text)
{
    int flag = 0;
    int numeric = flag;
    int lookupOut;
    int parseOut;
    Temporary_140f70050 temp;
    int fallback;
    int* valuePtr;

    if (BSFixedString_QLength(text) == 0)
        valuePtr = Actor_GetCurrentMeleeAttackEquipIndex(context, &lookupOut);
    else {
        numeric = atoi(BSFixedString_QString(text));
        valuePtr = &numeric;
    }

    int current = *valuePtr;
    if (current != BGSEquipIndex_INVALID) {
        fallback = current;
        valuePtr = &fallback;
    } else {
        BGSObjectInstance_ctor(&temp, 0, 0);
        flag = 1;
        valuePtr = Actor_GetWeaponEquipIndex(context, &parseOut, &temp);
    }

    result->value = *valuePtr;

    if ((flag & 1) != 0 && temp.object != 0) {
        RefCounted_140f70050* object = temp.object;
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
    }

    return result;
}
}   // namespace f4m_140f70050

// @f4 0x140f70110
// MagicEventHelper::ReleaseCastForActor   animationeventhandlers.cpp:1326
namespace f4m_140f70120 {
class Object;
struct Arg1;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual Result0* V124(unsigned int);
};

struct Arg1
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x28];
	unsigned __int64 u28;
};

unsigned char MagicCaster_ReleaseCast(Result0*, unsigned int, unsigned char);

unsigned char MagicEventHelper_ReleaseCastForActor(Object* apThis, Arg1* apArg1)
{
	Result0* r0 = apThis->V124(apArg1->u0);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u28)
	{
	unsigned char r1 = MagicCaster_ReleaseCast(v0, 0, 1);
	unsigned __int64 v1 = r1;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140f70120

// @f4 0x140f70150
// MagicEventHelper::StartCastForActor   animationeventhandlers.cpp:1336
namespace f4m_140f70160 {
struct Obj_140f70160 {
    char pad00[0x28];
    void* field28;          // 0x28
    uint32_t type;          // 0x30
};

void MagicCaster_StartCharge(Obj_140f70160* obj);

class Owner_140f70160 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual Obj_140f70160* Lookup(uint32_t id);
    bool MagicEventHelper_StartCastForActor(const uint32_t* id);
};

bool Owner_140f70160::MagicEventHelper_StartCastForActor(const uint32_t* id)
{
    Obj_140f70160* obj = Lookup(*id);
    if (obj && obj->type == 1) {
        MagicCaster_StartCharge(obj);
        return obj->field28 != 0 ? true : false;
    }
    return false;
}
}   // namespace f4m_140f70160

// @f4 0x140f701b0
// <lambda_88f31714b3dd228110189e7b3b27700a>::operator()   animationeventhandlers.cpp:1475
namespace f4m_140f701c0 {
struct Sub {
    uint64_t unk00;
};

struct Owner {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Slot3D();
    virtual void Slot3E();
    virtual void Slot3F();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot4A();
    virtual void Slot4B();
    virtual void Slot4C();
    virtual void Slot4D();
    virtual void Slot4E();
    virtual void Slot4F();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot5A();
    virtual void Slot5B();
    virtual void Slot5C();
    virtual void Slot5D();
    virtual void Slot5E();
    virtual void Slot5F();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot6A();
    virtual void Slot6B();
    virtual void Slot6C();
    virtual void Slot6D();
    virtual void Slot6E();
    virtual void Slot6F();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot7A();
    virtual void Slot7B();
    virtual void Slot7C();
    virtual void Slot7D();
    virtual void Slot7E();
    virtual void Slot7F();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot8A();
    virtual void Slot8B();
    virtual void* GetContext();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    Sub sub;
};

struct Holder {
    Owner* owner;
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* handle;
};

struct Actor {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    void* handle;
};

struct Pair {
    Actor* actor;
    Target* target;
};

void BGSAudio_PlayOneShot(void* handle, uint32_t a, Sub* sub, void* context);

static inline void* GetHandle(Pair* pair)
{
    if (pair->target)
        return pair->target->handle;
    return pair->actor->handle;
}

int32_t lambda_88f31714_op_call(Holder* self, Pair* pair)
{
    if (pair->actor) {
        if (GetHandle(pair)) {
            Owner* owner = self->owner;
            Sub* sub = &owner->sub;
            BGSAudio_PlayOneShot(GetHandle(pair), 0, sub, owner->GetContext());
        }
    }
    return 1;
}
}   // namespace f4m_140f701c0

// @f4 0x140f70240
// <lambda_4ba64de5eac12bc59935f8d44730a47a>::operator()   animationeventhandlers.cpp:1498
namespace f4m_140f70250 {
extern "C" void BGSAudio_PlayOneShot(void* a, int b, void* c, void* d);

struct Cls_140f70250_outer {
    void* unk00;
};

struct Cls_140f70250_inner {
    uint8_t unk00[0x40];
    void* unk40;
};

struct Cls_140f70250_arg {
    Cls_140f70250_inner* unk00;
    Cls_140f70250_inner* unk08;
};

struct Cls_140f70250_vtbl {
    uint8_t unk00[0x460];
    void* (*unk460)(void*);
};

struct Cls_140f70250_obj {
    Cls_140f70250_vtbl* vtable;
};

extern "C" int lambda_4ba64de5_op_call(Cls_140f70250_outer* self, Cls_140f70250_arg* arg)
{
    Cls_140f70250_inner* r8 = arg->unk00;
    if (r8 != nullptr) {
        Cls_140f70250_inner* rax = arg->unk08;
        void* rdx;
        if (rax != nullptr) {
            rdx = rax->unk40;
        } else {
            rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0x1d8);
        }
        if (rdx != nullptr) {
            Cls_140f70250_obj* rcx = static_cast<Cls_140f70250_obj*>(self->unk00);
            void* rdi = reinterpret_cast<uint8_t*>(rcx) + 0xd0;
            void* rbx;
            if (rax != nullptr) {
                rbx = rax->unk40;
            } else {
                rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0x1d8);
            }
            void* rax2 = rcx->vtable->unk460(rcx);
            BGSAudio_PlayOneShot(rbx, 0, rdi, rax2);
        }
    }
    return 1;
}
}   // namespace f4m_140f70250

// @f4 0x140f702c0
// SitSleepIdleHandlerHelper::SetActorSitSleepState   animationeventhandlers.cpp:1614
namespace f4m_140f702d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class Actor;

enum SIT_SLEEP_STATE : uint32_t
{
};

class AIProcess
{
public:
    void SetSitSleepState(Actor* actor, SIT_SLEEP_STATE state);
};

class ActorPart
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual bool unknown118(SIT_SLEEP_STATE state);
};

class Actor
{
public:
    uint8_t unknown000[0x128];
    ActorPart unknown128;
    uint8_t unknown130[0x1d0];
    AIProcess* process;
};

int Actor_GetProcessLevel();

bool SitSleepIdleHandlerHelper_SetActorSitSleepState(Actor& arActor, const SIT_SLEEP_STATE& areSitSleepState)
{
    AIProcess* process = arActor.process;
    if (process != NULL && Actor_GetProcessLevel() <= 1)
    {
        process->SetSitSleepState(&arActor, areSitSleepState);
        return true;
    }
    return arActor.unknown128.unknown118(areSitSleepState);
}
}   // namespace f4m_140f702d0

// @f4 0x140f70ac0
// `anonymous namespace'::GetUpEndImpl   animationeventhandlers.cpp:2774
namespace f4m_140f70ad0 {
// src: PC_PDB_2019 0x140f70ad0 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;
extern uint64_t TaskQueueInterface_pInstance;
extern uint8_t FixedStrings_strGetUpType[];
uint8_t* Actor_GetRoot3D(uint8_t*);
uint8_t* Actor_GetCharController(uint8_t*);
void TaskQueueInterface_QueueActorClearKnock(uint64_t, uint64_t, uint8_t);
void TaskQueueInterface_QueueHavokRemove(uint64_t, uint8_t*);
void TaskQueueInterface_QueueHavokMotionChange(uint64_t, uint8_t*, uint32_t, uint32_t);
void TaskQueueInterface_QueueHavokCollisionLayerChange(uint64_t, uint8_t*, uint32_t);
void Actor_PostReanimate(uint8_t*);
void GetUpStartImpl(uint64_t);
void bhkCharacterController_SetPosition(uint8_t*, uint8_t*);

bool GetUpEndImpl_f(uint64_t a0)
{
    uint32_t h10;
    uint64_t t0;
    uint64_t r1;
    uint8_t* r2;
    uint8_t* r3;
    if (((uint8_t)((uint8_t)(BGSSaveLoadGame_iThreadSpecificFlags >> (uint8_t)0x3) & (uint8_t)0x1) == (uint8_t)0x0)) {
        if (((*(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x130) & 0x1e00000) != 0xc00000)) {
            if (((uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x134) & (uint8_t)0x1) == (uint8_t)0x0)) {
                GetUpStartImpl(a0);
            }
        }
        ((void (*)(uint64_t, uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x48) + 0xa0))((a0 + (uint64_t)0x48), FixedStrings_strGetUpType, (uint8_t*)&h10);
        t0 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
        r1 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x2d0))(a0);
        if (((uint8_t)r1 != (uint8_t)0x0)) {
            r2 = Actor_GetCharController((uint8_t*)a0);
            if (((uint64_t)r2 != (uint64_t)0)) {
                bhkCharacterController_SetPosition(r2, (uint8_t*)(a0 + (uint64_t)0xd0));
            }
        }
        r3 = Actor_GetRoot3D((uint8_t*)a0);
        TaskQueueInterface_QueueHavokRemove(TaskQueueInterface_pInstance, r3);
        if ((h10 != 0)) {
            if (((h10 - 1) <= 1)) {
                TaskQueueInterface_QueueActorClearKnock(TaskQueueInterface_pInstance, a0, (uint8_t)0x1);
                return true;
            } else {
                return true;
            }
        } else {
            Actor_PostReanimate((uint8_t*)a0);
            TaskQueueInterface_QueueHavokCollisionLayerChange(TaskQueueInterface_pInstance, r3, 8);
            TaskQueueInterface_QueueHavokMotionChange(TaskQueueInterface_pInstance, r3, 2, 0);
            return true;
        }
    } else {
        return true;
    }
}
}   // namespace f4m_140f70ad0

// @f4 0x140f70d80
// `anonymous namespace'::HandleSneakingEvent   animationeventhandlers.cpp:3399
namespace f4m_140f70d90 {
struct Id_140f70d90
{
    uint64_t value;
};

Id_140f70d90* BSAnimationGraphEventUtils_QStateEnterPayload();
Id_140f70d90* BSAnimationGraphEventUtils_QStateExitPayload();

class Object_140f70d90
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual void v08c();
    virtual void v08d();
    virtual void v08e();
    virtual void v08f();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v09a();
    virtual void v09b();
    virtual void v09c();
    virtual void v09d();
    virtual void v09e();
    virtual void v09f();
    virtual void v0a0();
    virtual void v0a1();
    virtual void v0a2();
    virtual void v0a3();
    virtual void v0a4();
    virtual void v0a5();
    virtual void v0a6();
    virtual void v0a7();
    virtual void v0a8();
    virtual void v0a9();
    virtual void v0aa();
    virtual void v0ab();
    virtual void v0ac();
    virtual void v0ad();
    virtual void v0ae();
    virtual void v0af();
    virtual void v0b0();
    virtual void v0b1();
    virtual void v0b2();
    virtual void v0b3();
    virtual void v0b4();
    virtual void v0b5();
    virtual void v0b6();
    virtual void v0b7();
    virtual void v0b8();
    virtual void v0b9();
    virtual void v0ba();
    virtual void v0bb();
    virtual void v0bc();
    virtual void v0bd();
    virtual void v0be();
    virtual void v0bf();
    virtual void v0c0();
    virtual void v0c1();
    virtual void v0c2();
    virtual void v0c3();
    virtual void v0c4();
    virtual void v0c5();
    virtual void v0c6();
    virtual void v0c7();
    virtual void v0c8();
    virtual void v0c9();
    virtual void v0ca();
    virtual void v0cb();
    virtual void v0cc();
    virtual void v0cd();
    virtual void v0ce();
    virtual void v0cf();
    virtual void v0d0();
    virtual void v0d1();
    virtual void v0d2();
    virtual void v0d3();
    virtual void v0d4();
    virtual void v0d5();
    virtual void v0d6();
    virtual void v0d7();
    virtual void v0d8();
    virtual void v0d9();
    virtual void v0da();
    virtual void v0db();
    virtual void v0dc();
    virtual void v0dd();
    virtual void v0de();
    virtual void v0df();
    virtual void v0e0();
    virtual void v0e1();
    virtual void v0e2();
    virtual void v0e3();
    virtual void v0e4();
    virtual void v0e5();
    virtual void v0e6();
    virtual void v0e7();
    virtual void v0e8();
    virtual void v0e9();
    virtual void v0ea();
    virtual void v0eb();
    virtual void v0ec();
    virtual void v0ed();
    virtual void v0ee();
    virtual void v0ef();
    virtual void v0f0();
    virtual void v0f1();
    virtual void v0f2();
    virtual void v0f3();
    virtual void v0f4();
    virtual void v0f5();
    virtual void v0f6();
    virtual void v0f7();
    virtual void v0f8();
    virtual void v0f9();
    virtual void v0fa();
    virtual void v0fb();
    virtual void v0fc();
    virtual void v0fd();
    virtual void v0fe();
    virtual void v0ff();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v10a();
    virtual void v10b();
    virtual void v10c();
    virtual void v10d();
    virtual void v10e();
    virtual void v10f();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v11a();
    virtual void v11b();
    virtual void v11c();
    virtual void v11d();
    virtual void v11e();
    virtual void v11f();
    virtual void SetFlag(bool value);   // 0x900

    void HandleSneakingEvent_f(Id_140f70d90* id);
};

void Object_140f70d90::HandleSneakingEvent_f(Id_140f70d90* id)
{
    if (id->value == BSAnimationGraphEventUtils_QStateEnterPayload()->value)
        SetFlag(true);
    else if (id->value == BSAnimationGraphEventUtils_QStateExitPayload()->value)
        SetFlag(false);
}
}   // namespace f4m_140f70d90

// @f4 0x140f70de0
// <lambda_4357d07fe41d677dec942f05a7876dc3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f70df0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_4357d07f_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f70df0

// @f4 0x140f710b0
// <lambda_4a618095d4d66839b51fc453d34bd68b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f710c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4a618095_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f710c0

// @f4 0x140f710d0
// <lambda_4a618095d4d66839b51fc453d34bd68b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f710e0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_4a618095(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f710e0

// @f4 0x140f71780
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_1dd05823db8254816608c4ef8d3c73b3> >   bstarray.h:712
namespace f4m_140f71790 {
struct Key_140f71790
{
    uint8_t code;
};

struct Resource_140f71790;

struct VTable_140f71790
{
    int8_t unk00[0x460];
    void* (*unk460)(void* self);
};

struct Worker2_140f71790
{
    VTable_140f71790* vtable;
    uint8_t unk08[0xc8];
    uint64_t unkD0;
};

struct Holder_140f71790
{
    Worker2_140f71790* worker;
};

struct Context_140f71790
{
    Key_140f71790* key;
    Holder_140f71790** holder;
};

struct Primary_140f71790
{
    uint8_t unk00[0x1a];
    uint8_t code;
    uint8_t unk1b[0x1bd];
    Resource_140f71790* fallback;
};

struct Secondary_140f71790
{
    uint8_t unk00[0x40];
    Resource_140f71790* target;
};

struct Entry_140f71790
{
    Primary_140f71790* primary;
    Secondary_140f71790* secondary;
    uint8_t unk10[0x18];
};

struct EntryArray_140f71790
{
    Entry_140f71790* data;
    uint8_t unk08[8];
    uint32_t count;

    Entry_140f71790* begin() const
    {
        return !count ? 0 : data;
    }

    Entry_140f71790* end() const
    {
        if (!count)
            return 0;
        return data + count;
    }
    int BSTArray_ForEach_2(const Context_140f71790& context) const;
};

void BGSAudio_PlayOneShot(Resource_140f71790* resource, uint32_t flags, uint64_t* state, void* result);

int EntryArray_140f71790::BSTArray_ForEach_2(const Context_140f71790& context) const
{
    Entry_140f71790* it = this->begin();
    Entry_140f71790* end = this->end();
    for (; it != end; ++it)
    {
        if (it->primary->code != context.key->code)
            continue;

        Holder_140f71790* holder = *context.holder;
        if (!it->primary)
            continue;

        Secondary_140f71790* secondary = it->secondary;
        if (!(secondary ? secondary->target : it->primary->fallback))
            continue;

        Worker2_140f71790* worker = holder->worker;
        uint64_t* state = &worker->unkD0;
        Resource_140f71790* target = secondary ? secondary->target : it->primary->fallback;
        void* res = worker->vtable->unk460(worker);
        BGSAudio_PlayOneShot(target, 0, state, res);
    }
    return 1;
}
}   // namespace f4m_140f71790

// @f4 0x140f71860
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_a4d3b9072b134bbe99ac1b930a98bb58> >   bstarray.h:712
namespace f4m_140f71870 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach_3(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140f71870

// @f4 0x140f718e0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_fd55d80e656b8db94faebb6d2f1042ea> >   bstarray.h:712
namespace f4m_140f718f0 {
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_fd55d80e656b8db94faebb6d2f1042ea> >
// src: PC_PDB_2019 0x140f718f0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BGSSoundDescriptorForm;
class NiPoint3;
class NiAVObject;
namespace BGSAudio
{
    void PlayOneShot(const BGSSoundDescriptorForm* apSound, unsigned int auiFlags, const NiPoint3* apPosition, NiAVObject* apNode);
}

class TESForm
{
public:
    char pad00[0x1a];
    unsigned char cFormType;                 // +0x1a
    char pad1b[0x1d0 - 0x1b];
    BGSSoundDescriptorForm* pPickupSound;    // +0x1d0
};

struct EquippedItemData
{
    char pad00[0x38];
    BGSSoundDescriptorForm* pPickupSound;    // +0x38
};

struct EquippedItem
{
    TESForm* pObject;            // +0x00
    EquippedItemData* pData;     // +0x08
    char pad10[0x18];
    BGSSoundDescriptorForm* GetSound() const { return pData ? pData->pPickupSound : pObject->pPickupSound; }
};

class TESObjectREFR
{
public:
    virtual void vf00();
    NiAVObject* Get3D() const { return (*(NiAVObject* (**)(const TESObjectREFR*))((*(char**)this) + 0x460))(this); }
    char pad08[0xd0 - 0x8];
    char kPosition[0xc];         // +0xd0
};

template <class T, class A> class Array_140f718f0 : public A
{
public:
    unsigned int uiSize; // +0x10
    const T* begin() const { return uiSize == 0 ? NULL : (const T*)A::data; }
    const T* end() const { return uiSize == 0 ? NULL : (const T*)A::data + uiSize; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

struct Outer_140f718f0
{
    TESObjectREFR* pRef;
};

struct Lambda_140f718f0
{
    const unsigned char* pcFormType;
    Outer_140f718f0** ppOuter;
    __forceinline BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == *pcFormType)
        {
            Outer_140f718f0* pOuter = *ppOuter;
            if (arItem.pObject && arItem.GetSound())
            {
                TESObjectREFR* pRef = pOuter->pRef;
                const NiPoint3* pPos = (const NiPoint3*)pRef->kPosition;
                BGSSoundDescriptorForm* pSound = arItem.GetSound();
                NiAVObject* p3D = pRef->Get3D();
                BGSAudio::PlayOneShot(pSound, 0, pPos, p3D);
            }
        }
        return BSContainer::kContinue;
    }
};

template BSContainer::ForEachResult Array_140f718f0<EquippedItem, BSTArrayHeapAllocator>::ForEach<Lambda_140f718f0>(const Lambda_140f718f0&) const;
}   // namespace f4m_140f718f0

// @f4 0x140f71c20
// Actor::ForEachAttackState<<lambda_7a2acddf96a8d48b6213a8e566565283> >   actor.h:3130
namespace f4m_140f71c30 {
struct RefHandle_140f71c30
{
    virtual void unk00(int flags) = 0;
    long refCount;              
};

struct ParseResult_140f71c30
{
    bool* flag;                 
    void* value;                
    uint64_t unk10;             
    RefHandle_140f71c30* handle; 
};

struct ParseContext_140f71c30
{
    ParseResult_140f71c30* result; 
};

struct GameObject_140f71c30
{
    uint64_t unk000;  
    uint64_t unk008;  
    uint64_t unk010;  
    uint64_t unk018;  
    uint64_t unk020;  
    uint64_t unk028;  
    uint64_t unk030;  
    uint64_t unk038;  
    uint64_t unk040;  
    uint64_t unk048;  
    uint64_t unk050;  
    uint64_t unk058;  
    uint64_t unk060;  
    uint64_t unk068;  
    uint64_t unk070;  
    uint64_t unk078;  
    uint64_t unk080;  
    uint64_t unk088;  
    uint64_t unk090;  
    uint64_t unk098;  
    uint64_t unk0a0;  
    uint64_t unk0a8;  
    uint64_t unk0b0;  
    uint64_t unk0b8;  
    uint64_t unk0c0;  
    uint64_t unk0c8;  
    uint64_t unk0d0;  
    uint64_t unk0d8;  
    uint64_t unk0e0;  
    uint64_t unk0e8;  
    uint64_t unk0f0;  
    uint64_t unk0f8;  
    uint64_t unk100;  
    uint64_t unk108;  
    uint64_t unk110;  
    uint64_t unk118;  
    uint64_t unk120;  
    uint64_t unk128;  
    uint32_t flags;   
    uint32_t unk134;  
    uint64_t unk138;  
    uint64_t unk140;  
    uint64_t unk148;  
    uint64_t unk150;  
    uint64_t unk158;  
    uint64_t unk160;  
    uint64_t unk168;  
    uint64_t unk170;  
    uint64_t unk178;  
    uint64_t unk180;  
    uint64_t unk188;  
    uint64_t unk190;  
    uint64_t unk198;  
    uint64_t unk1a0;  
    uint64_t unk1a8;  
    uint64_t unk1b0;  
    uint64_t unk1b8;  
    uint64_t unk1c0;  
    uint64_t unk1c8;  
    uint64_t unk1d0;  
    uint64_t unk1d8;  
    uint64_t unk1e0;  
    uint64_t unk1e8;  
    uint64_t unk1f0;  
    uint64_t unk1f8;  
    uint64_t unk200;  
    uint64_t unk208;  
    uint64_t unk210;  
    uint64_t unk218;  
    uint64_t unk220;  
    uint64_t unk228;  
    uint64_t unk230;  
    uint64_t unk238;  
    uint64_t unk240;  
    uint64_t unk248;  
    uint64_t unk250;  
    uint64_t unk258;  
    uint64_t unk260;  
    uint64_t unk268;  
    uint64_t unk270;  
    uint64_t unk278;  
    uint64_t unk280;  
    uint64_t unk288;  
    uint64_t unk290;  
    uint64_t unk298;  
    uint64_t unk2a0;  
    uint64_t unk2a8;  
    uint64_t unk2b0;  
    uint64_t unk2b8;  
    uint64_t unk2c0;  
    uint64_t unk2c8;  
    uint64_t unk2d0;  
    uint64_t unk2d8;  
    uint64_t unk2e0;  
    uint64_t unk2e8;  
    uint64_t unk2f0;  
    uint64_t unk2f8;  
    void* parser;     
};

int AIProcess_ForEachEquippedItem(void* parser, uint8_t op, ParseContext_140f71c30* context);
void BGSObjectInstance_ctor(uint64_t* subobject, int first, int second);

inline int NotRange_140f71c30(uint32_t k) { switch (k) { case 15: case 16: case 17: return 0; } return 1; }
int Actor_ForEachAttackState(GameObject_140f71c30* object, void* value)
{
    bool flag = false;
    ParseResult_140f71c30 result;
    result.flag = &flag;
    result.value = value;
    ParseContext_140f71c30 context;
    context.result = &result;

    int status = AIProcess_ForEachEquippedItem(object->parser, 0x2b, &context);
    if (status != 1 || flag || (object->flags & 0xe000000) == 0)
        return status;

    BGSObjectInstance_ctor(&result.unk10, 0, 0);

    uint32_t kind = (object->flags >> 25) & 7;
    int special = NotRange_140f71c30(kind);

    RefHandle_140f71c30* handle = result.handle;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk00(1);

    return special;
}
}   // namespace f4m_140f71c30

// @f4 0x140f71cc0
// BGSEquipSlot::ForEachBaseSlot<<lambda_3b39c89860ce9e794081c53349555d15>,<lambda_8ee686d95342d34e804a10c0e5a98ea0> >   bgsequipslot.h:126
namespace f4m_140f71cd0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140f71cd0

// @f4 0x140f71e80
// AIProcess::ForEachEquippedItem<<lambda_a3010043aa2f08505bfcce56dc27d8cc> >   aiprocess.h:1438
namespace f4m_140f71e90 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_2(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140f71e90

// @f4 0x140f71f30
// AIProcess::ForEachEquippedItem<<lambda_fd800ed5b7522d616cd8ed8f4d8dbb05> >   aiprocess.h:1438
namespace f4m_140f71f40 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach_2(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_3(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach_2(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140f71f40

// @f4 0x140f71fe0
// AIProcess::ForEachEquippedWeapon<<lambda_3913d00b8ff27d02c85ac41fa52cda8b> >   aiprocess.h:1452
namespace f4m_140f71ff0 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem(process, 0x2b, &slot);
}
}   // namespace f4m_140f71ff0

// @f4 0x140f72000
// AIProcess::ForEachEquippedWeapon<<lambda_4ba64de5eac12bc59935f8d44730a47a> >   aiprocess.h:1452
namespace f4m_140f72010 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140f72010 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach_2(void*, void**);

int AIProcess_ForEachEquippedWeapon_2(Rel140f72010* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140f72010* obj = (Rel140f72010*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach_2(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140f72010

// @f4 0x140f720a0
// AIProcess::ForEachEquippedWeapon<<lambda_88f31714b3dd228110189e7b3b27700a> >   aiprocess.h:1452
namespace f4m_140f720b0 {
struct Registry;
struct RegistryEntries;
struct VisitorContext;

struct RegistryLock
{
    uint32_t owner;
    long depth;
};

struct EntryFilter
{
    const uint8_t* type;
    VisitorContext* const* context;
};

RegistryLock* AIProcess_GetEquippedItemArrayLock(Registry* registry);
RegistryEntries* AIProcess_GetEquippedItemArray(Registry* registry);
void BSSpinLock_Lock(RegistryLock* lock, uint32_t spinCount);
int BSTArray_ForEach(RegistryEntries* entries, const EntryFilter& filter);

struct RegistryLockScope
{
    RegistryLock* lock;

    void Enter(RegistryLock* target)
    {
        lock = target;
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long depth = lock->depth;
            long next = depth - 1;
            if (!next)
            {
                lock->owner = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, next, depth);
            }
            else
                _InterlockedDecrement(&lock->depth);
        }
    }
};

int AIProcess_ForEachEquippedWeapon_3(Registry* registry, VisitorContext* context)
{
    VisitorContext* visitorContext = context;
    uint8_t formType = 0x2b;
    RegistryLockScope scope;
    scope.Enter(AIProcess_GetEquippedItemArrayLock(registry));

    int result;
    RegistryEntries* entries = AIProcess_GetEquippedItemArray(registry);
    if (entries)
    {
        EntryFilter filter = { &formType, &visitorContext };
        result = BSTArray_ForEach(entries, filter);
    }
    else
        result = 1;

    scope.Leave();
    return result;
}
}   // namespace f4m_140f720b0

// @f4 0x142ab34b0
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142ab34c0 {
void atexit_f(void (*)());
void BSAttachTechniques_destroy_AttachTechniqueM();

void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142ab34c0

// @f4 0x142ab3510
// `anonymous namespace'::`dynamic initializer for 'FlavorIdleFilterIndexStrSC''   animationeventhandlers.cpp:142
namespace f4m_142ab3520 {
class BSFixedString;

extern BSFixedString FlavorIdleFilterIndexStrSC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_FlavorIdleFilterIndexStrSC();

// src: The initializer's string literal supplies the name.
void InitializeIFlavorIdleFilterIndexFixedString()
{
    BSFixedString_ctor(&FlavorIdleFilterIndexStrSC_f, "iFlavorIdleFilterIndex");
    atexit_f(destroy_FlavorIdleFilterIndexStrSC);
}
}   // namespace f4m_142ab3520

// @f4 0x142ab3540
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab3550 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab3550

// @f4 0x142ab35f0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab3600 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab3600

// @f4 0x142ab36b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab36c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6264;
extern float DAT_145ad6268;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6264 = fBS2HkScaleSC_f;
    DAT_145ad6268 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab36c0

// @f4 0x142ab36e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab36f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6254;
extern float DAT_145ad6258;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6254 = fHk2BSScaleSC;
    DAT_145ad6258 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab36f0

// @f4 0x142be73d0
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142be73e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14379b838;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_14379b838); }
}   // namespace f4m_142be73e0

// @f4 0x142be73e0
// `anonymous namespace'::`dynamic atexit destructor for 'FlavorIdleFilterIndexStrSC''
namespace f4m_142be73f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlavorIdleFilterIndexStrSC_f;
void BSFixedString_dtor(void *object);

void destroy_FlavorIdleFilterIndexStrSC() { BSFixedString_dtor(&FlavorIdleFilterIndexStrSC_f); }
}   // namespace f4m_142be73f0

// @f4 0x142be73f0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'PlayerSightedStateChangeHandler''
namespace f4m_142be7400 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* PlayerSightedStateChangeHandler_f;

void InitSDM_2_destroy_PlayerSightedStateChangeHandler()
{
    PlayerSightedStateChangeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7400

// @f4 0x142be7400
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'alertStateChangeHandler''
namespace f4m_142be7410 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* alertStateChangeHandler_f;

void InitSDM_2_destroy_alertStateChangeHandler()
{
    alertStateChangeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7410

// @f4 0x142be7410
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'attackStateChangeHandler0''
namespace f4m_142be7420 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* attackStateChangeHandler0_f;

void InitSDM_2_destroy_attackStateChangeHandler0()
{
    attackStateChangeHandler0_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7420

// @f4 0x142be7420
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'attackStateChangeHandler1''
namespace f4m_142be7430 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* attackStateChangeHandler1_f;

void InitSDM_2_destroy_attackStateChangeHandler1()
{
    attackStateChangeHandler1_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7430

// @f4 0x142be7430
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'attackStateChangeHandler2''
namespace f4m_142be7440 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* attackStateChangeHandler2_f;

void InitSDM_2_destroy_attackStateChangeHandler2()
{
    attackStateChangeHandler2_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7440

// @f4 0x142be7440
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'attackStateChangeHandler3''
namespace f4m_142be7450 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* attackStateChangeHandler3_f;

void InitSDM_2_destroy_attackStateChangeHandler3()
{
    attackStateChangeHandler3_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7450

// @f4 0x142be7450
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'attackStateChangeHandler4''
namespace f4m_142be7460 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* attackStateChangeHandler4_f;

void InitSDM_2_destroy_attackStateChangeHandler4()
{
    attackStateChangeHandler4_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7460

// @f4 0x142be7460
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'attackStateChangeHandler''
namespace f4m_142be7470 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* attackStateChangeHandler_f;

void InitSDM_2_destroy_attackStateChangeHandler()
{
    attackStateChangeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7470

// @f4 0x142be74b0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'gunDownStateChangeHandler''
namespace f4m_142be74c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* gunDownStateChangeHandler_f;

void InitSDM_2_destroy_gunDownStateChangeHandler()
{
    gunDownStateChangeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be74c0

// @f4 0x142be74c0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'playerSneakStateChangeHandler''
namespace f4m_142be74d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* playerSneakStateChangeHandler_f;

void InitSDM_2_destroy_playerSneakStateChangeHandler()
{
    playerSneakStateChangeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be74d0

// @f4 0x142be74d0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'readyStateChangeHandler''
namespace f4m_142be74e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* readyStateChangeHandler_f;

void InitSDM_2_destroy_readyStateChangeHandler()
{
    readyStateChangeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be74e0

// @f4 0x142be74e0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerActionActivateDoneHandler''
namespace f4m_142be74f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerActionActivateDoneHandler_f;

void InitSDM_2_destroy_registerActionActivateDoneHandler()
{
    registerActionActivateDoneHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be74f0

// @f4 0x142be74f0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAddRagdollHandler''
namespace f4m_142be7500 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAddRagdollHandler_f;

void InitSDM_2_destroy_registerAddRagdollHandler()
{
    registerAddRagdollHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7500

// @f4 0x142be7500
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAllowRotationHandler''
namespace f4m_142be7510 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAllowRotationHandler_f;

void InitSDM_2_destroy_registerAllowRotationHandler()
{
    registerAllowRotationHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7510

// @f4 0x142be7510
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAnimatedCameraDeltaStartHandler''
namespace f4m_142be7520 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAnimatedCameraDeltaStartHandler_f;

void InitSDM_2_destroy_registerAnimatedCameraDeltaStartHandler()
{
    registerAnimatedCameraDeltaStartHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7520

// @f4 0x142be7520
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAnimatedCameraEndHandler''
namespace f4m_142be7530 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAnimatedCameraEndHandler_f;

void InitSDM_2_destroy_registerAnimatedCameraEndHandler()
{
    registerAnimatedCameraEndHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7530

// @f4 0x142be7530
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAnimatedCameraStartHandler''
namespace f4m_142be7540 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAnimatedCameraStartHandler_f;

void InitSDM_2_destroy_registerAnimatedCameraStartHandler()
{
    registerAnimatedCameraStartHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7540

// @f4 0x142be7540
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAnimationDrivenHandler''
namespace f4m_142be7550 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAnimationDrivenHandler_f;

void InitSDM_2_destroy_registerAnimationDrivenHandler()
{
    registerAnimationDrivenHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7550

// @f4 0x142be7550
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAnimationObjectDrawHandler''
namespace f4m_142be7560 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAnimationObjectDrawHandler_f;

void InitSDM_2_destroy_registerAnimationObjectDrawHandler()
{
    registerAnimationObjectDrawHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7560

// @f4 0x142be7560
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAnimationObjectLoadHandler''
namespace f4m_142be7570 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAnimationObjectLoadHandler_f;

void InitSDM_2_destroy_registerAnimationObjectLoadHandler()
{
    registerAnimationObjectLoadHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7570

// @f4 0x142be7570
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAnticipateAttackHandler''
namespace f4m_142be7580 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAnticipateAttackHandler_f;

void InitSDM_2_destroy_registerAnticipateAttackHandler()
{
    registerAnticipateAttackHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7580

// @f4 0x142be7580
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerArrowAttachHandler''
namespace f4m_142be7590 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerArrowAttachHandler_f;

void InitSDM_2_destroy_registerArrowAttachHandler()
{
    registerArrowAttachHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7590

// @f4 0x142be7590
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerArrowDetachHandler''
namespace f4m_142be75a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerArrowDetachHandler_f;

void InitSDM_2_destroy_registerArrowDetachHandler()
{
    registerArrowDetachHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be75a0

// @f4 0x142be75a0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAttachReferenceHandler''
namespace f4m_142be75b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAttachReferenceHandler_f;

void InitSDM_2_destroy_registerAttachReferenceHandler()
{
    registerAttachReferenceHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be75b0

// @f4 0x142be75b0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAttackStopHandler''
namespace f4m_142be75c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAttackStopHandler_f;

void InitSDM_2_destroy_registerAttackStopHandler()
{
    registerAttackStopHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be75c0

// @f4 0x142be75c0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAttackWinEndHandler''
namespace f4m_142be75d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAttackWinEndHandler_f;

void InitSDM_2_destroy_registerAttackWinEndHandler()
{
    registerAttackWinEndHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be75d0

// @f4 0x142be75d0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAttackWinStartHandler''
namespace f4m_142be75e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAttackWinStartHandler_f;

void InitSDM_2_destroy_registerAttackWinStartHandler()
{
    registerAttackWinStartHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be75e0

// @f4 0x142be75e0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAwakeSoundFadeHandler''
namespace f4m_142be75f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAwakeSoundFadeHandler_f;

void InitSDM_2_destroy_registerAwakeSoundFadeHandler()
{
    registerAwakeSoundFadeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be75f0

// @f4 0x142be75f0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAwakeSoundPauseHandler''
namespace f4m_142be7600 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAwakeSoundPauseHandler_f;

void InitSDM_2_destroy_registerAwakeSoundPauseHandler()
{
    registerAwakeSoundPauseHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7600

// @f4 0x142be7600
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAwakeSoundResumeHandler''
namespace f4m_142be7610 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAwakeSoundResumeHandler_f;

void InitSDM_2_destroy_registerAwakeSoundResumeHandler()
{
    registerAwakeSoundResumeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7610

// @f4 0x142be7610
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerAwakeSoundStopHandler''
namespace f4m_142be7620 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerAwakeSoundStopHandler_f;

void InitSDM_2_destroy_registerAwakeSoundStopHandler()
{
    registerAwakeSoundStopHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7620

// @f4 0x142be7620
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerBedEnterHandler''
namespace f4m_142be7630 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerBedEnterHandler_f;

void InitSDM_2_destroy_registerBedEnterHandler()
{
    registerBedEnterHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7630

// @f4 0x142be7630
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerBedFurnitureExitHandler''
namespace f4m_142be7640 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerBedFurnitureExitHandler_f;

void InitSDM_2_destroy_registerBedFurnitureExitHandler()
{
    registerBedFurnitureExitHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7640

// @f4 0x142be7640
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerBowDrawnHandler''
namespace f4m_142be7650 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerBowDrawnHandler_f;

void InitSDM_2_destroy_registerBowDrawnHandler()
{
    registerBowDrawnHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7650

// @f4 0x142be7650
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerBowReleaseHandler''
namespace f4m_142be7660 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerBowReleaseHandler_f;

void InitSDM_2_destroy_registerBowReleaseHandler()
{
    registerBowReleaseHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7660

// @f4 0x142be7660
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerBowZoomStartHandler''
namespace f4m_142be7670 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerBowZoomStartHandler_f;

void InitSDM_2_destroy_registerBowZoomStartHandler()
{
    registerBowZoomStartHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7670

// @f4 0x142be7670
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerBowZoomStopHandler''
namespace f4m_142be7680 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerBowZoomStopHandler_f;

void InitSDM_2_destroy_registerBowZoomStopHandler()
{
    registerBowZoomStopHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7680

// @f4 0x142be7680
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerCameraOverrideStartHandler''
namespace f4m_142be7690 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerCameraOverrideStartHandler_f;

void InitSDM_2_destroy_registerCameraOverrideStartHandler()
{
    registerCameraOverrideStartHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7690

// @f4 0x142be7690
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerCameraOverrideStopHandler''
namespace f4m_142be76a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerCameraOverrideStopHandler_f;

void InitSDM_2_destroy_registerCameraOverrideStopHandler()
{
    registerCameraOverrideStopHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be76a0

// @f4 0x142be76a0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerCameraShakeHandler''
namespace f4m_142be76b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerCameraShakeHandler_f;

void InitSDM_2_destroy_registerCameraShakeHandler()
{
    registerCameraShakeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be76b0

// @f4 0x142be76b0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerChairEnterHandler''
namespace f4m_142be76c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerChairEnterHandler_f;

void InitSDM_2_destroy_registerChairEnterHandler()
{
    registerChairEnterHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be76c0

// @f4 0x142be76c0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerChairFurnitureExitHandler''
namespace f4m_142be76d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerChairFurnitureExitHandler_f;

void InitSDM_2_destroy_registerChairFurnitureExitHandler()
{
    registerChairFurnitureExitHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be76d0

// @f4 0x142be76d0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerCullFurnitureBoneHandler''
namespace f4m_142be76e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerCullFurnitureBoneHandler_f;

void InitSDM_2_destroy_registerCullFurnitureBoneHandler()
{
    registerCullFurnitureBoneHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be76e0

// @f4 0x142be76e0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerCullWeaponsHandler''
namespace f4m_142be76f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerCullWeaponsHandler_f;

void InitSDM_2_destroy_registerCullWeaponsHandler()
{
    registerCullWeaponsHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be76f0

// @f4 0x142be76f0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerDeathEmoteHandler''
namespace f4m_142be7700 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerDeathEmoteHandler_f;

void InitSDM_2_destroy_registerDeathEmoteHandler()
{
    registerDeathEmoteHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7700

// @f4 0x142be7700
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerDeathStopHandler''
namespace f4m_142be7710 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerDeathStopHandler_f;

void InitSDM_2_destroy_registerDeathStopHandler()
{
    registerDeathStopHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7710

// @f4 0x142be7710
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerDesyncInteractionHandler''
namespace f4m_142be7720 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerDesyncInteractionHandler_f;

void InitSDM_2_destroy_registerDesyncInteractionHandler()
{
    registerDesyncInteractionHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7720

// @f4 0x142be7720
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerDialogueExitHandler''
namespace f4m_142be7730 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerDialogueExitHandler_f;

void InitSDM_2_destroy_registerDialogueExitHandler()
{
    registerDialogueExitHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7730

// @f4 0x142be7730
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerDisableCharacterBumperHandler''
namespace f4m_142be7740 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerDisableCharacterBumperHandler_f;

void InitSDM_2_destroy_registerDisableCharacterBumperHandler()
{
    registerDisableCharacterBumperHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7740

// @f4 0x142be7740
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerDisableCharacterPitchHandlerr''
namespace f4m_142be7750 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerDisableCharacterPitchHandlerr_f;

void InitSDM_2_destroy_registerDisableCharacterPitchHandlerr()
{
    registerDisableCharacterPitchHandlerr_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7750

// @f4 0x142be7750
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerDisableCollisionHandler''
namespace f4m_142be7760 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerDisableCollisionHandler_f;

void InitSDM_2_destroy_registerDisableCollisionHandler()
{
    registerDisableCollisionHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7760

// @f4 0x142be7760
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerDoNotInterruptAnimationHandler''
namespace f4m_142be7770 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerDoNotInterruptAnimationHandler_f;

void InitSDM_2_destroy_registerDoNotInterruptAnimationHandler()
{
    registerDoNotInterruptAnimationHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7770

// @f4 0x142be7770
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerEjectShellCasingHandler''
namespace f4m_142be7780 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerEjectShellCasingHandler_f;

void InitSDM_2_destroy_registerEjectShellCasingHandler()
{
    registerEjectShellCasingHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7780

// @f4 0x142be7780
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerEnableCharacterBumperHandler''
namespace f4m_142be7790 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerEnableCharacterBumperHandler_f;

void InitSDM_2_destroy_registerEnableCharacterBumperHandler()
{
    registerEnableCharacterBumperHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7790

// @f4 0x142be7790
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerEnableCharacterPitchHandlerr''
namespace f4m_142be77a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerEnableCharacterPitchHandlerr_f;

void InitSDM_2_destroy_registerEnableCharacterPitchHandlerr()
{
    registerEnableCharacterPitchHandlerr_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be77a0

// @f4 0x142be77a0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerEnableCollisionHandler''
namespace f4m_142be77b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerEnableCollisionHandler_f;

void InitSDM_2_destroy_registerEnableCollisionHandler()
{
    registerEnableCollisionHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be77b0

// @f4 0x142be77b0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerEndSummonAnimationHandler''
namespace f4m_142be77c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerEndSummonAnimationHandler_f;

void InitSDM_2_destroy_registerEndSummonAnimationHandler()
{
    registerEndSummonAnimationHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be77c0

// @f4 0x142be77c0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFaceEmotionalIdleHandler''
namespace f4m_142be77d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFaceEmotionalIdleHandler_f;

void InitSDM_2_destroy_registerFaceEmotionalIdleHandler()
{
    registerFaceEmotionalIdleHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be77d0

// @f4 0x142be77d0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightActionEndHandler''
namespace f4m_142be77e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightActionEndHandler_f;

void InitSDM_2_destroy_registerFlightActionEndHandler()
{
    registerFlightActionEndHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be77e0

// @f4 0x142be77e0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightActionEntryEndHandler''
namespace f4m_142be77f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightActionEntryEndHandler_f;

void InitSDM_2_destroy_registerFlightActionEntryEndHandler()
{
    registerFlightActionEntryEndHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be77f0

// @f4 0x142be77f0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightActionGrabHandler''
namespace f4m_142be7800 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightActionGrabHandler_f;

void InitSDM_2_destroy_registerFlightActionGrabHandler()
{
    registerFlightActionGrabHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7800

// @f4 0x142be7800
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightActionHandler''
namespace f4m_142be7810 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightActionHandler_f;

void InitSDM_2_destroy_registerFlightActionHandler()
{
    registerFlightActionHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7810

// @f4 0x142be7810
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightActionReleaseHandler''
namespace f4m_142be7820 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightActionReleaseHandler_f;

void InitSDM_2_destroy_registerFlightActionReleaseHandler()
{
    registerFlightActionReleaseHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7820

// @f4 0x142be7820
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightCrashLandStartHandler''
namespace f4m_142be7830 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightCrashLandStartHandler_f;

void InitSDM_2_destroy_registerFlightCrashLandStartHandler()
{
    registerFlightCrashLandStartHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7830

// @f4 0x142be7830
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightCruisingHandler''
namespace f4m_142be7840 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightCruisingHandler_f;

void InitSDM_2_destroy_registerFlightCruisingHandler()
{
    registerFlightCruisingHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7840

// @f4 0x142be7840
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightHoveringHandler''
namespace f4m_142be7850 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightHoveringHandler_f;

void InitSDM_2_destroy_registerFlightHoveringHandler()
{
    registerFlightHoveringHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7850

// @f4 0x142be7850
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightLandEndHandler''
namespace f4m_142be7860 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightLandEndHandler_f;

void InitSDM_2_destroy_registerFlightLandEndHandler()
{
    registerFlightLandEndHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7860

// @f4 0x142be7860
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightLandHandler''
namespace f4m_142be7870 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightLandHandler_f;

void InitSDM_2_destroy_registerFlightLandHandler()
{
    registerFlightLandHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7870

// @f4 0x142be7870
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightLandingHandler''
namespace f4m_142be7880 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightLandingHandler_f;

void InitSDM_2_destroy_registerFlightLandingHandler()
{
    registerFlightLandingHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7880

// @f4 0x142be7880
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightPerchingHandler''
namespace f4m_142be7890 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightPerchingHandler_f;

void InitSDM_2_destroy_registerFlightPerchingHandler()
{
    registerFlightPerchingHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7890

// @f4 0x142be7890
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerFlightTakeOffHandler''
namespace f4m_142be78a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerFlightTakeOffHandler_f;

void InitSDM_2_destroy_registerFlightTakeOffHandler()
{
    registerFlightTakeOffHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be78a0

// @f4 0x142be78a0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerGetUpEndHandler''
namespace f4m_142be78b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerGetUpEndHandler_f;

void InitSDM_2_destroy_registerGetUpEndHandler()
{
    registerGetUpEndHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be78b0

// @f4 0x142be78b0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerGetUpStartHandler''
namespace f4m_142be78c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerGetUpStartHandler_f;

void InitSDM_2_destroy_registerGetUpStartHandler()
{
    registerGetUpStartHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be78c0

// @f4 0x142be78c0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerHeadTrackingOffHandler''
namespace f4m_142be78d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerHeadTrackingOffHandler_f;

void InitSDM_2_destroy_registerHeadTrackingOffHandler()
{
    registerHeadTrackingOffHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be78d0

// @f4 0x142be78d0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerHeadTrackingOnHandler''
namespace f4m_142be78e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerHeadTrackingOnHandler_f;

void InitSDM_2_destroy_registerHeadTrackingOnHandler()
{
    registerHeadTrackingOnHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be78e0

// @f4 0x142be78e0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerHeadTrackingRotationOffHandler''
namespace f4m_142be78f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerHeadTrackingRotationOffHandler_f;

void InitSDM_2_destroy_registerHeadTrackingRotationOffHandler()
{
    registerHeadTrackingRotationOffHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be78f0

// @f4 0x142be78f0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerHeadTrackingRotationOnHandler''
namespace f4m_142be7900 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerHeadTrackingRotationOnHandler_f;

void InitSDM_2_destroy_registerHeadTrackingRotationOnHandler()
{
    registerHeadTrackingRotationOnHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7900

// @f4 0x142be7900
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerHitFrameHandler''
namespace f4m_142be7910 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerHitFrameHandler_f;

void InitSDM_2_destroy_registerHitFrameHandler()
{
    registerHitFrameHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7910

// @f4 0x142be7910
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerHolotapeLoadedHandler''
namespace f4m_142be7920 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerHolotapeLoadedHandler_f;

void InitSDM_2_destroy_registerHolotapeLoadedHandler()
{
    registerHolotapeLoadedHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7920

// @f4 0x142be7920
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerIdleDialogueEnterHandler''
namespace f4m_142be7930 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerIdleDialogueEnterHandler_f;

void InitSDM_2_destroy_registerIdleDialogueEnterHandler()
{
    registerIdleDialogueEnterHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7930

// @f4 0x142be7930
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerIdleFlavorHandler''
namespace f4m_142be7940 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerIdleFlavorHandler_f;

void InitSDM_2_destroy_registerIdleFlavorHandler()
{
    registerIdleFlavorHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7940

// @f4 0x142be7940
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerInterruptCastHandler''
namespace f4m_142be7950 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerInterruptCastHandler_f;

void InitSDM_2_destroy_registerInterruptCastHandler()
{
    registerInterruptCastHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7950

// @f4 0x142be7950
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerJumpHandler''
namespace f4m_142be7960 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerJumpHandler_f;

void InitSDM_2_destroy_registerJumpHandler()
{
    registerJumpHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7960

// @f4 0x142be7960
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerKillActorHandler''
namespace f4m_142be7970 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerKillActorHandler_f;

void InitSDM_2_destroy_registerKillActorHandler()
{
    registerKillActorHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7970

// @f4 0x142be7970
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerKillMoveEndHandler''
namespace f4m_142be7980 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerKillMoveEndHandler_f;

void InitSDM_2_destroy_registerKillMoveEndHandler()
{
    registerKillMoveEndHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7980

// @f4 0x142be7980
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerKillMoveStartHandler''
namespace f4m_142be7990 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerKillMoveStartHandler_f;

void InitSDM_2_destroy_registerKillMoveStartHandler()
{
    registerKillMoveStartHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7990

// @f4 0x142be7990
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerKnockdownHandler''
namespace f4m_142be79a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerKnockdownHandler_f;

void InitSDM_2_destroy_registerKnockdownHandler()
{
    registerKnockdownHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be79a0

// @f4 0x142be79a0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerKnockdownTargetHandler''
namespace f4m_142be79b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerKnockdownTargetHandler_f;

void InitSDM_2_destroy_registerKnockdownTargetHandler()
{
    registerKnockdownTargetHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be79b0

// @f4 0x142be79b0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerLeftHandSpellCastHandler''
namespace f4m_142be79c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerLeftHandSpellCastHandler_f;

void InitSDM_2_destroy_registerLeftHandSpellCastHandler()
{
    registerLeftHandSpellCastHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be79c0

// @f4 0x142be79c0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerLeftHandSpellFireHandler''
namespace f4m_142be79d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerLeftHandSpellFireHandler_f;

void InitSDM_2_destroy_registerLeftHandSpellFireHandler()
{
    registerLeftHandSpellFireHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be79d0

// @f4 0x142be79d0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerLoopingActivateHandler''
namespace f4m_142be79e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerLoopingActivateHandler_f;

void InitSDM_2_destroy_registerLoopingActivateHandler()
{
    registerLoopingActivateHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be79e0

// @f4 0x142be79e0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerMotionDrivenHandler''
namespace f4m_142be79f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerMotionDrivenHandler_f;

void InitSDM_2_destroy_registerMotionDrivenHandler()
{
    registerMotionDrivenHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be79f0

// @f4 0x142be79f0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerMountDismountEndHandler''
namespace f4m_142be7a00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerMountDismountEndHandler_f;

void InitSDM_2_destroy_registerMountDismountEndHandler()
{
    registerMountDismountEndHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a00

// @f4 0x142be7a00
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerNPCAttachHandler''
namespace f4m_142be7a10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerNPCAttachHandler_f;

void InitSDM_2_destroy_registerNPCAttachHandler()
{
    registerNPCAttachHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a10

// @f4 0x142be7a10
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerNPCDetachHandler''
namespace f4m_142be7a20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerNPCDetachHandler_f;

void InitSDM_2_destroy_registerNPCDetachHandler()
{
    registerNPCDetachHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a20

// @f4 0x142be7a20
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerPairedAttackDialogueHandler''
namespace f4m_142be7a30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerPairedAttackDialogueHandler_f;

void InitSDM_2_destroy_registerPairedAttackDialogueHandler()
{
    registerPairedAttackDialogueHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a30

// @f4 0x142be7a30
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerPairedStopHandler''
namespace f4m_142be7a40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerPairedStopHandler_f;

void InitSDM_2_destroy_registerPairedStopHandler()
{
    registerPairedStopHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a40

// @f4 0x142be7a40
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerPerformActivationHandler''
namespace f4m_142be7a50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerPerformActivationHandler_f;

void InitSDM_2_destroy_registerPerformActivationHandler()
{
    registerPerformActivationHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a50

// @f4 0x142be7a50
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerPickNewIdleHandler''
namespace f4m_142be7a60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerPickNewIdleHandler_f;

void InitSDM_2_destroy_registerPickNewIdleHandler()
{
    registerPickNewIdleHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a60

// @f4 0x142be7a60
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerPipboyBootSequenceHandler''
namespace f4m_142be7a70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerPipboyBootSequenceHandler_f;

void InitSDM_2_destroy_registerPipboyBootSequenceHandler()
{
    registerPipboyBootSequenceHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a70

// @f4 0x142be7a70
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerPitchOverrideEndHandler''
namespace f4m_142be7a80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerPitchOverrideEndHandler_f;

void InitSDM_2_destroy_registerPitchOverrideEndHandler()
{
    registerPitchOverrideEndHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a80

// @f4 0x142be7a80
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerPitchOverrideStartHandler''
namespace f4m_142be7a90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerPitchOverrideStartHandler_f;

void InitSDM_2_destroy_registerPitchOverrideStartHandler()
{
    registerPitchOverrideStartHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a90

// @f4 0x142be7a90
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerPlayerBedEnterHandler''
namespace f4m_142be7aa0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerPlayerBedEnterHandler_f;

void InitSDM_2_destroy_registerPlayerBedEnterHandler()
{
    registerPlayerBedEnterHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7aa0

// @f4 0x142be7aa0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerPlayerChairEnterHandler''
namespace f4m_142be7ab0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerPlayerChairEnterHandler_f;

void InitSDM_2_destroy_registerPlayerChairEnterHandler()
{
    registerPlayerChairEnterHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ab0

// @f4 0x142be7ab0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerPlayerFastEquipSoundHandler''
namespace f4m_142be7ac0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerPlayerFastEquipSoundHandler_f;

void InitSDM_2_destroy_registerPlayerFastEquipSoundHandler()
{
    registerPlayerFastEquipSoundHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ac0

// @f4 0x142be7ac0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerPlayerFurnitureExitHandler''
namespace f4m_142be7ad0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerPlayerFurnitureExitHandler_f;

void InitSDM_2_destroy_registerPlayerFurnitureExitHandler()
{
    registerPlayerFurnitureExitHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ad0

// @f4 0x142be7ad0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerPlayerTerminalEnterHandler''
namespace f4m_142be7ae0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerPlayerTerminalEnterHandler_f;

void InitSDM_2_destroy_registerPlayerTerminalEnterHandler()
{
    registerPlayerTerminalEnterHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ae0

// @f4 0x142be7ae0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerRagdollAndGetUpHandler''
namespace f4m_142be7af0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerRagdollAndGetUpHandler_f;

void InitSDM_2_destroy_registerRagdollAndGetUpHandler()
{
    registerRagdollAndGetUpHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7af0

// @f4 0x142be7af0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerRecoilStopHandler''
namespace f4m_142be7b00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerRecoilStopHandler_f;

void InitSDM_2_destroy_registerRecoilStopHandler()
{
    registerRecoilStopHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b00

// @f4 0x142be7b00
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerReevaluateGraphStateHandler''
namespace f4m_142be7b10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerReevaluateGraphStateHandler_f;

void InitSDM_2_destroy_registerReevaluateGraphStateHandler()
{
    registerReevaluateGraphStateHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b10

// @f4 0x142be7b10
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerRemCharConHandler''
namespace f4m_142be7b20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerRemCharConHandler_f;

void InitSDM_2_destroy_registerRemCharConHandler()
{
    registerRemCharConHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b20

// @f4 0x142be7b20
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerRemRagdollHandler''
namespace f4m_142be7b30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerRemRagdollHandler_f;

void InitSDM_2_destroy_registerRemRagdollHandler()
{
    registerRemRagdollHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b30

// @f4 0x142be7b30
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerRightHandSpellCastHandler''
namespace f4m_142be7b40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerRightHandSpellCastHandler_f;

void InitSDM_2_destroy_registerRightHandSpellCastHandler()
{
    registerRightHandSpellCastHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b40

// @f4 0x142be7b40
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerRightHandSpellFireHandler''
namespace f4m_142be7b50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerRightHandSpellFireHandler_f;

void InitSDM_2_destroy_registerRightHandSpellFireHandler()
{
    registerRightHandSpellFireHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b50

// @f4 0x142be7b50
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerSandManKillHandler''
namespace f4m_142be7b60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerSandManKillHandler_f;

void InitSDM_2_destroy_registerSandManKillHandler()
{
    registerSandManKillHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b60

// @f4 0x142be7b60
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerStaggeredStopHandler''
namespace f4m_142be7b70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerStaggeredStopHandler_f;

void InitSDM_2_destroy_registerStaggeredStopHandler()
{
    registerStaggeredStopHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b70

// @f4 0x142be7b70
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerStartFloatingHandler''
namespace f4m_142be7b80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerStartFloatingHandler_f;

void InitSDM_2_destroy_registerStartFloatingHandler()
{
    registerStartFloatingHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b80

// @f4 0x142be7b80
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerStartPCapVoiceHandler''
namespace f4m_142be7b90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerStartPCapVoiceHandler_f;

void InitSDM_2_destroy_registerStartPCapVoiceHandler()
{
    registerStartPCapVoiceHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b90

// @f4 0x142be7b90
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerStopFloatingHandler''
namespace f4m_142be7ba0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerStopFloatingHandler_f;

void InitSDM_2_destroy_registerStopFloatingHandler()
{
    registerStopFloatingHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ba0

// @f4 0x142be7ba0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerStopMountCameraHandler''
namespace f4m_142be7bb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerStopMountCameraHandler_f;

void InitSDM_2_destroy_registerStopMountCameraHandler()
{
    registerStopMountCameraHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7bb0

// @f4 0x142be7bb0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerSyncDeferDeathHandler''
namespace f4m_142be7bc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerSyncDeferDeathHandler_f;

void InitSDM_2_destroy_registerSyncDeferDeathHandler()
{
    registerSyncDeferDeathHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7bc0

// @f4 0x142be7bc0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerSyncEarlyExitHandler''
namespace f4m_142be7bd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerSyncEarlyExitHandler_f;

void InitSDM_2_destroy_registerSyncEarlyExitHandler()
{
    registerSyncEarlyExitHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7bd0

// @f4 0x142be7bd0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerUncullBoneHandler''
namespace f4m_142be7be0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerUncullBoneHandler_f;

void InitSDM_2_destroy_registerUncullBoneHandler()
{
    registerUncullBoneHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7be0

// @f4 0x142be7be0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerUncullFurnitureBoneHandler''
namespace f4m_142be7bf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerUncullFurnitureBoneHandler_f;

void InitSDM_2_destroy_registerUncullFurnitureBoneHandler()
{
    registerUncullFurnitureBoneHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7bf0

// @f4 0x142be7bf0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerUncullWeaponsHandler''
namespace f4m_142be7c00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerUncullWeaponsHandler_f;

void InitSDM_2_destroy_registerUncullWeaponsHandler()
{
    registerUncullWeaponsHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c00

// @f4 0x142be7c00
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerUpdateSightedHandler''
namespace f4m_142be7c10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerUpdateSightedHandler_f;

void InitSDM_2_destroy_registerUpdateSightedHandler()
{
    registerUpdateSightedHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c10

// @f4 0x142be7c10
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerUseStealthBoyHandler''
namespace f4m_142be7c20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerUseStealthBoyHandler_f;

void InitSDM_2_destroy_registerUseStealthBoyHandler()
{
    registerUseStealthBoyHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c20

// @f4 0x142be7c20
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerUseStimpakHandler''
namespace f4m_142be7c30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerUseStimpakHandler_f;

void InitSDM_2_destroy_registerUseStimpakHandler()
{
    registerUseStimpakHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c30

// @f4 0x142be7c30
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerVoiceSpellCastHandler''
namespace f4m_142be7c40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerVoiceSpellCastHandler_f;

void InitSDM_2_destroy_registerVoiceSpellCastHandler()
{
    registerVoiceSpellCastHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c40

// @f4 0x142be7c40
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerVoiceSpellFireHandler''
namespace f4m_142be7c50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerVoiceSpellFireHandler_f;

void InitSDM_2_destroy_registerVoiceSpellFireHandler()
{
    registerVoiceSpellFireHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c50

// @f4 0x142be7c50
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerWeaponAttachHandler''
namespace f4m_142be7c60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerWeaponAttachHandler_f;

void InitSDM_2_destroy_registerWeaponAttachHandler()
{
    registerWeaponAttachHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c60

// @f4 0x142be7c60
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerWeaponBeginDrawHandler''
namespace f4m_142be7c70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerWeaponBeginDrawHandler_f;

void InitSDM_2_destroy_registerWeaponBeginDrawHandler()
{
    registerWeaponBeginDrawHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c70

// @f4 0x142be7c70
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerWeaponBeginSheatheHandler''
namespace f4m_142be7c80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerWeaponBeginSheatheHandler_f;

void InitSDM_2_destroy_registerWeaponBeginSheatheHandler()
{
    registerWeaponBeginSheatheHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c80

// @f4 0x142be7c80
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerWeaponDetachHandler''
namespace f4m_142be7c90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerWeaponDetachHandler_f;

void InitSDM_2_destroy_registerWeaponDetachHandler()
{
    registerWeaponDetachHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c90

// @f4 0x142be7c90
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerWeaponDrawHandler''
namespace f4m_142be7ca0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerWeaponDrawHandler_f;

void InitSDM_2_destroy_registerWeaponDrawHandler()
{
    registerWeaponDrawHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ca0

// @f4 0x142be7ca0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerWeaponSheatheHandler''
namespace f4m_142be7cb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerWeaponSheatheHandler_f;

void InitSDM_2_destroy_registerWeaponSheatheHandler()
{
    registerWeaponSheatheHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7cb0

// @f4 0x142be7cb0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerWeaponSwingHandler''
namespace f4m_142be7cc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerWeaponSwingHandler_f;

void InitSDM_2_destroy_registerWeaponSwingHandler()
{
    registerWeaponSwingHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7cc0

// @f4 0x142be7cc0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'registerZeroPitchHandler''
namespace f4m_142be7cd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* registerZeroPitchHandler_f;

void InitSDM_2_destroy_registerZeroPitchHandler()
{
    registerZeroPitchHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7cd0

// @f4 0x142be7cd0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'relaxedStateChangeHandler''
namespace f4m_142be7ce0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* relaxedStateChangeHandler_f;

void InitSDM_2_destroy_relaxedStateChangeHandler()
{
    relaxedStateChangeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ce0

// @f4 0x142be7ce0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'reloadCompleteHandler''
namespace f4m_142be7cf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* reloadCompleteHandler_f;

void InitSDM_2_destroy_reloadCompleteHandler()
{
    reloadCompleteHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7cf0

// @f4 0x142be7cf0
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'reloadStateChangeHandler''
namespace f4m_142be7d00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* reloadStateChangeHandler_f;

void InitSDM_2_destroy_reloadStateChangeHandler()
{
    reloadStateChangeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7d00

// @f4 0x142be7d40
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'sightedStateChangeHandler''
namespace f4m_142be7d50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* sightedStateChangeHandler_f;

void InitSDM_2_destroy_sightedStateChangeHandler()
{
    sightedStateChangeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7d50

// @f4 0x142be7d50
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'sneakStateChangeHandler''
namespace f4m_142be7d60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* sneakStateChangeHandler_f;

void InitSDM_2_destroy_sneakStateChangeHandler()
{
    sneakStateChangeHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7d60

// @f4 0x142be7d60
// `AnimationEventHandlers::InitSDM'::`2'::`dynamic atexit destructor for 'weaponFireHandler''
namespace f4m_142be7d70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* weaponFireHandler_f;

void InitSDM_2_destroy_weaponFireHandler()
{
    weaponFireHandler_f = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7d70
