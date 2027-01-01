#pragma once
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsspring.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"

class NiAVObject;
class NiNode;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

class BGSCameraShotContext {
public:
    BGSCameraShotContext();
    void ResetCamera();
    void ResetPath();
    void ResetContext();
    BSSpring::SpringState<NiPoint3> LocationSpring;  // 0x0
    BSSpring::SpringState<NiPoint3> LocationRadiusSpring;  // 0x1c
    BSSpring::SpringState<float> LocationPitchSpring;  // 0x38
    BSSpring::SpringState<NiPoint3> TargetSpring;  // 0x44
    BSSpring::SpringState<NiPoint3> TargetOffscreenSpring;  // 0x60
    BSSpring::SpringState<NiPoint3> TargetRefrPosSpring;  // 0x7c
    BSSpring::SpringState<NiPoint3> RotationOffsetSpring;  // 0x98
    NiPoint3A RefrRelativeLocationPos;  // 0xc0
    NiPointer<NiAVObject> spLocationNode;  // 0xd0
    NiAVObject * pPrevLocationNode;  // 0xd8
    NiPointer<NiAVObject> spTargetNode;  // 0xe0
    NiAVObject * pPrevTargetNode;  // 0xe8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttackerRef;  // 0xf0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRef;  // 0xf4
    NiPointer<NiNode> spCameraNode;  // 0xf8
    NiPointer<NiAVObject> spImagespaceTarget;  // 0x100
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hCameraHandle;  // 0x108
    BSFixedString PrevCameraModel;  // 0x110
    BGSCameraShot::CAM_USER eCamUser;  // 0x118
    float fTargetOffscreenBorder;  // 0x11c
    float fCameraPosPitch;  // 0x120
    float fCameraPosYaw;  // 0x124
    char cCameraHasRotation;  // 0x128
    bool bResetSprings;  // 0x129
    bool bReferenceRelative;  // 0x12a
    bool bSynchronizedAnimActive;  // 0x12b
    bool bEnableFOVChange;  // 0x12c
    NiPoint3 CurrentCameraPos;  // 0x130
};
