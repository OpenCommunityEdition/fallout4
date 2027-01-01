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
