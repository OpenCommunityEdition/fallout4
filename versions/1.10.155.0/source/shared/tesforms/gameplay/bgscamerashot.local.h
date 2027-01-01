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
    BSSpring::SpringState<NiPoint3> LocationSpring;
    BSSpring::SpringState<NiPoint3> LocationRadiusSpring;
    BSSpring::SpringState<float> LocationPitchSpring;
    BSSpring::SpringState<NiPoint3> TargetSpring;
    BSSpring::SpringState<NiPoint3> TargetOffscreenSpring;
    BSSpring::SpringState<NiPoint3> TargetRefrPosSpring;
    BSSpring::SpringState<NiPoint3> RotationOffsetSpring;
    NiPoint3A RefrRelativeLocationPos;
    NiPointer<NiAVObject> spLocationNode;
    NiAVObject *pPrevLocationNode;
    NiPointer<NiAVObject> spTargetNode;
    NiAVObject *pPrevTargetNode;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttackerRef;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRef;
    NiPointer<NiNode> spCameraNode;
    NiPointer<NiAVObject> spImagespaceTarget;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hCameraHandle;
    BSFixedString PrevCameraModel;
    BGSCameraShot::CAM_USER eCamUser;
    float fTargetOffscreenBorder;
    float fCameraPosPitch;
    float fCameraPosYaw;
    char cCameraHasRotation;
    bool bResetSprings;
    bool bReferenceRelative;
    bool bSynchronizedAnimActive;
    bool bEnableFOVChange;
    NiPoint3 CurrentCameraPos;
};
