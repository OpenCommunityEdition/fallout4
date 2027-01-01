#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include <cstddef>
#include "Setting.h"
#include "havok_base.h"
#include <atomic>
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include <windows.h>
#include <stddef.h>
#include <float.h>

// @f4 0x141249a10
// PlayerCamera::PerformInputProcessing   playercamera.cpp:310
namespace f4m_141249a20 {
class InputEvent {
public:
    virtual ~InputEvent();
    uint32_t eDevice;
    int32_t _DeviceID;
    int32_t eEventType;
    InputEvent* pNext;
    uint32_t uiTimeCode;
    uint32_t eHandled;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    uint8_t unk08;
    virtual void OnKinectEvent(const InputEvent* apEvent);
    virtual void OnDeviceConnectEvent(const InputEvent* apEvent);
    virtual void OnThumbstickEvent(const InputEvent* apEvent);
    virtual void OnCursorMoveEvent(const InputEvent* apEvent);
    virtual void OnMouseMoveEvent(const InputEvent* apEvent);
    virtual void OnCharEvent(const InputEvent* apEvent);
    virtual void OnButtonEvent(const InputEvent* apEvent);
    void HandleInputEvent(const InputEvent* apEvent);
};

class TESCamera {
public:
    virtual ~TESCamera();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSInputEventUser* pCurrentState;  // +0x28
    uint64_t unk30;
};

class BSInputEventReceiver {
public:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

class PlayerCamera : public TESCamera, public BSInputEventReceiver {
public:
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    BSInputEventUser* pCameraState3;  // +0xf8 (CameraStatesA[3])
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
    float fWorldFOV;
    float f1stPersonFOV;
    float fFOVAdjustCurrent;
    float fFOVAdjustTarget;
    float fFOVAdjustPerSec;
    float fFOVAnimatorAdjust;
    float fCollisionDistPercent;
    float fCurPlayerVisible;
    float bufferedCameraPosX;
    float bufferedCameraPosY;
    float bufferedCameraPosZ;
    float fHeading;
    float fTimeInPitchZero;
    float fOriginalPitchToZero;
    uint32_t uiFurnitureCollisionGroup;
    bool bAllowAutoVanityMode;
    bool bBowZoomedIn;
    bool bFreeRotationReady;
    bool bCameraPosBuffered;
    bool bZeroOutPitch;
    bool bAdjustFOV;
    bool bTrailerCameraMode;  // +0x1aa
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);
};

// src: PC_PDB_2019 0x141249a20
void PlayerCamera::PerformInputProcessing(const InputEvent* apQueueHead)
{
    if (!pCurrentState || !apQueueHead)
        return;
    for (const InputEvent* ev = apQueueHead; ev; ev = ev->pNext) {
        if (ev->eHandled == 2)
            continue;
        BSInputEventUser* st = pCurrentState;
        if (st->unk08 && st->ShouldHandleEvent(ev)) {
            switch (ev->eEventType) {
            case 0: st->OnButtonEvent(ev); break;
            case 3: st->OnCharEvent(ev); break;
            case 1: st->OnMouseMoveEvent(ev); break;
            case 2: st->OnCursorMoveEvent(ev); break;
            case 4: st->OnThumbstickEvent(ev); break;
            case 5: st->OnDeviceConnectEvent(ev); break;
            case 6: st->OnKinectEvent(ev); break;
            }
        }
        if (bTrailerCameraMode)
            pCameraState3->HandleInputEvent(ev);
    }
}
}   // namespace f4m_141249a20

// @f4 0x141249b40
// PlayerCamera::SetEnabled   playercamera.cpp:333
namespace f4m_141249b50 {
// src: PC_PDB_2019 0x141249b50

extern "C" __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;
extern "C" const float fBS2HkScaleSC_f;
extern "C" const hkVector4f DAT_143828470;

class TESCamera {
public:
    virtual void SetEnabled(bool abEnabled);
};

struct hknpBodyId {
    unsigned int m_value;
};
struct hknpActivationBehavior { enum Enum { ACTIVE = 1 }; };

class hknpBSWorld {
public:
    void setBodyPosition(hknpBodyId id, hkVector4f const& pos, hknpActivationBehavior::Enum activation);
    void setBodyVelocity(hknpBodyId id, hkVector4f const& vel, hkVector4f const& vel2);
};

extern "C" {
void hknpBSWorld_markForWrite(void* p);
void hknpBSWorld_unmarkForWrite(void* p);
void hknpBSWorld_unmarkForRead(void* p);
}

struct PosSource { char m_pad00[0xa0]; float m_x, m_y, m_z; };

class PlayerCamera : public TESCamera {
public:
    char m_pad08[0x18];
    PosSource* m_source;              // 0x20
    char m_pad28[0x120];
    hknpBodyId m_bodyId;              // 0x148
    char m_pad14c[0xc];
    hknpBSWorld* m_world;             // 0x158
    void SetEnabled(bool abEnabled);
};

void PlayerCamera::SetEnabled(bool abEnabled)
{
    TESCamera::SetEnabled(abEnabled);
    if (abEnabled)
        return;

    PosSource* src = m_source;
    if (!src)
        return;
    void* token = m_world;
    if (!token)
        return;
    if (m_bodyId.m_value == 0x7fffffff)
        return;

    int mode = 1;
    if (!bhkAutoWorldMark_UseEmptyMarks)
    {
        hknpBSWorld_markForWrite(token);
    }
    else
    {
        token = 0;
        mode = 2;
    }

    struct Vec4 { float x, y, z, w; } pos;
    float s = fBS2HkScaleSC_f;
    pos.x = s * src->m_x;
    pos.y = s * src->m_y;
    pos.z = s * src->m_z;
    pos.w = 0.0f;
    m_world->setBodyPosition(m_bodyId, *(hkVector4f const*)&pos, hknpActivationBehavior::ACTIVE);
    m_world->setBodyVelocity(m_bodyId, DAT_143828470, DAT_143828470);

    if (token)
    {
        if (mode == 0)
            hknpBSWorld_unmarkForRead(token);
        else
            hknpBSWorld_unmarkForWrite(token);
    }
}
}   // namespace f4m_141249b50

// @f4 0x141249c80
// PlayerCamera::ProcessEvent   playercamera.cpp:448
namespace f4m_141249c90 {
// src: reasoned layout from this function: the UI's open-menu count at +0x1E0
struct PlayerCameraUIView {
    uint8_t unk000[0x1e0];
    uint32_t unk1E0;   // 1E0
};

// src: reasoned layout from this function: the player camera singleton (two targets compared)
struct PlayerCameraTargetsView {
    uint8_t unk00[0x28];
    void* unk28;       // 28
    uint8_t unk30[0xc8];
    void* unkF8;       // F8
};

// src: RTTI (PlayerCamera's event-sink base at +0x48); fields from this function
struct PlayerCameraSinkView {
    uint8_t unk000[0x15c];
    bool unk15C;       // 15C
};

class PlayerCamera;
class PlayerTutorialManager;
extern PlayerCameraUIView* DAT_1458d0898;          // the UI
extern PlayerCameraTargetsView* DAT_1458ceb28;     // the player camera
extern PlayerTutorialManager* DAT_1459da218;       // the manager asked first
bool PlayerControls_QAllowChangePOV(PlayerTutorialManager* manager);  // whether the change may happen
void PlayerCamera_StartAutoVanityMode(PlayerCamera* camera);            // the camera's update on the event
void PlayerCamera_StopAutoVanityMode(PlayerCamera* camera);            // the camera's update when the event is off

// src: RTTI (slot 1 of PlayerCamera's vtable for its event-sink base at +0x48); the function's name is not known.
// Runs the off update for a cleared event; otherwise, with +0x15C set, the manager agreeing, the two camera targets
// not the same and no menus open, runs the camera's update. Continues the event chain (0).
uint32_t PlayerCamera_ProcessEvent(PlayerCameraSinkView* sink, const bool* event)
{
    if (*event) {
        if (sink->unk15C && PlayerControls_QAllowChangePOV(DAT_1459da218)) {
            PlayerCameraTargetsView* targets = DAT_1458ceb28;
            if ((!targets->unk28 || targets->unk28 != targets->unkF8) && DAT_1458d0898->unk1E0 <= 0) {
                PlayerCamera_StartAutoVanityMode(reinterpret_cast<PlayerCamera*>(reinterpret_cast<char*>(sink) - 0x48));
            }
        }
    } else {
        PlayerCamera_StopAutoVanityMode(reinterpret_cast<PlayerCamera*>(reinterpret_cast<char*>(sink) - 0x48));
    }
    return 0;
}
}   // namespace f4m_141249c90

// @f4 0x141249d30
// PlayerCamera::ProcessEvent   playercamera.cpp:479
namespace f4m_141249d40 {
uint64_t PlayerCamera_StopAutoVanityMode(uint64_t);

extern uint64_t DAT_1458ceb28;

uint32_t PlayerCamera_ProcessEvent_3(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
    if ((value1 & 8) == 0) {
        return 0;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2);
    if ((value2 & 8) != 0) {
        return 0;
    }
    const uint64_t value3 = DAT_1458ceb28;
    PlayerCamera_StopAutoVanityMode(value3);
    return 0;
}
}   // namespace f4m_141249d40

// @f4 0x141249fe0
// PlayerCamera::Get1stPersonDampeningOffset   playercamera.cpp:1297
namespace f4m_141249ff0 {
// src: reasoned name (sibling accessors at 0x141249f70/0x141249fb0 read the same field)
// A vector (x, y, z) is taken from the object held in the owner's field at 0xe0, or from the three
// module-level defaults when that object is absent.

struct Vector3f {
    float x;
    float y;
    float z;
};

class VectorHolder {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    Vector3f position;   // 0x40
};

class VectorOwner {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    VectorHolder* holder;   // 0xe0

    void PlayerCamera_Get1stPersonDampeningOffset(Vector3f& out);
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void VectorOwner::PlayerCamera_Get1stPersonDampeningOffset(Vector3f& out)
{
    if (holder)
        out = holder->position;
    else {
        out.x = NiPoint3_ZERO;
        out.y = DAT_145c08da4;
        out.z = DAT_145c08da8;
    }
}
}   // namespace f4m_141249ff0

// @f4 0x14124a350
// PlayerCamera::SetSittingRotationPitch   playercamera.cpp:2307
namespace f4m_14124a360 {
struct CameraOffsets
{
    float horizontal;
    float vertical;
};

struct CameraState
{
    void** dispatch;
    uint32_t references;
    void* camera;
    void* sceneRoot;
    uint32_t stateId;
    uint64_t transitionData[7];
    CameraOffsets offsets;
};

struct CameraRig
{
    uint64_t rigState[24];
    CameraOffsets offsets;
};

struct PlayerCamera
{
    uint64_t cameraSettings[5];
    CameraState* activeState;
    CameraState* states[22];
    CameraState* preferredState;
    void* cameraNodes[7];
    CameraRig* rig;
};

struct CameraController;
extern CameraOffsets NiPoint2_ZERO;
extern CameraController* pPlayer_f;

void Actor_SetLooking(CameraController* controller, float vertical);

void PlayerCamera_SetSittingRotationPitch(PlayerCamera* camera, float horizontal, float vertical)
{
    CameraState* active = camera->activeState;
    if (active)
    {
        CameraState* preferred = camera->preferredState;
        if (camera->activeState == preferred)
        {
            preferred->offsets.horizontal = horizontal;
            preferred->offsets.vertical = vertical;
        }
        else if (camera->activeState && active->stateId >= 8)
        {
            CameraOffsets offsets = NiPoint2_ZERO;
            offsets.horizontal = horizontal;
            camera->rig->offsets = offsets;
            Actor_SetLooking(pPlayer_f, vertical);
        }
    }
}
}   // namespace f4m_14124a360

// @f4 0x14124a470
// PlayerCamera::Set3rdPerson   playercamera.cpp:515
namespace f4m_14124a480 {
class Actor;
class NiAVObject;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    void InitTransition(bool abToThirdPerson);

    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
    float fFreeRotationY;   // 0xc4
    uint64_t uiUnkC8;    // 0xc8
    NiAVObject* pCameraNode;   // 0xd0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    NiAVObject* GetCameraNode() const;
    void Set3rdPerson();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void Force3rdPerson();
    void StopPipboyMode();
    TESCameraState* PopState();

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    uint64_t TempReturnStatesData[14];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>: buffer)
    unsigned int uiTempReturnStatesSize;   // 0xd8
    unsigned int uiUnkDC;   // 0xdc
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;           // 0x1a5
    bool bFreeRotationReady;     // 0x1a6
    bool bCameraPosBuffered;     // 0x1a7
    bool bZeroOutPitch;          // 0x1a8
    bool bAdjustFOV;             // 0x1a9
    bool bTrailerCameraMode;     // 0x1aa
    bool bPipboyMode;            // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};

class PlayerControls {
public:
    bool QAllowChangePOV() const;
};

class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerControls* DAT_1459da218;     // PlayerControls singleton
extern PlayerCharacter* pPlayer_f;    // PlayerCharacter singleton

// src: PC_PDB_2019 0x14124a480
void PlayerCamera::Set3rdPerson()
{
    if (!IsInThirdPerson() && DAT_1459da218->QAllowChangePOV() && !pPlayer_f->TryDialogueCamera(true, false)) {
        if (pPlayer_f->IsOnMount())
            hCameraTarget = pPlayer_f->GetMountHandle();
        ThirdPersonState* pThirdPersonState = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(CameraStatesA[8]));
        pThirdPersonState->InitTransition(true);
        SetCameraState(pThirdPersonState);
    }
}
}   // namespace f4m_14124a480

// @f4 0x14124a510
// PlayerCamera::Force3rdPerson   playercamera.cpp:530
namespace f4m_14124a520 {
class Actor;
class NiAVObject;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    void InitTransition(bool abToThirdPerson);

    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
    float fFreeRotationY;   // 0xc4
    uint64_t uiUnkC8;    // 0xc8
    NiAVObject* pCameraNode;   // 0xd0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    NiAVObject* GetCameraNode() const;
    void Set3rdPerson();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void Force3rdPerson();
    void StopPipboyMode();
    TESCameraState* PopState();

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    uint64_t TempReturnStatesData[14];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>: buffer)
    unsigned int uiTempReturnStatesSize;   // 0xd8
    unsigned int uiUnkDC;   // 0xdc
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;           // 0x1a5
    bool bFreeRotationReady;     // 0x1a6
    bool bCameraPosBuffered;     // 0x1a7
    bool bZeroOutPitch;          // 0x1a8
    bool bAdjustFOV;             // 0x1a9
    bool bTrailerCameraMode;     // 0x1aa
    bool bPipboyMode;            // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};

class BSFixedString;
namespace InterfaceStrings { const BSFixedString& QPipboyMenu(); }

class UI {
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

class TaskQueueInterface {
public:
    void QueueCullPlayerGeometry(bool abCull, bool abImmediate);
};

class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerCharacter* pPlayer_f;    // PlayerCharacter singleton
extern UI* DAT_1458d0898;                  // UI::pinstanceS
extern TaskQueueInterface* TaskQueueInterface_pInstance;  // TaskQueueInterface singleton

// src: PC_PDB_2019 0x14124a520
void PlayerCamera::Force3rdPerson()
{
    if (!IsInThirdPerson() && !pPlayer_f->TryDialogueCamera(true, false)) {
        if (!bPipboyMode) {
            UI* pUI = DAT_1458d0898;
            if (pUI->GetMenuOpen(InterfaceStrings::QPipboyMenu())) {
                bPipboyMode = true;
                TaskQueueInterface_pInstance->QueueCullPlayerGeometry(true, false);
                return;
            }
        }
        if (pPlayer_f->IsOnMount())
            hCameraTarget = pPlayer_f->GetMountHandle();
        ThirdPersonState* pThirdPersonState = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(CameraStatesA[8]));
        pThirdPersonState->InitTransition(false);
        SetCameraState(pThirdPersonState);
    }
}
}   // namespace f4m_14124a520

// @f4 0x14124a660
// PlayerCamera::QFreeRotationMode   playercamera.cpp:580
namespace f4m_14124a670 {
// The node's vtable; the ready query is at +0x90.  src: reasoned name
struct ReadyVtbl {
    void* m_pad000[18];
    bool (*IsReady)(void* self);   // +0x90
};

// The node being tested.  src: reasoned name
struct ReadyNode {
    ReadyVtbl* m_pVTable;   // +0x00
    uint8_t m_pad08[0x18];
    uint32_t m_uField20;   // +0x20
};

// The object holding the node.  src: reasoned name
struct ReadyOwner {
    uint8_t m_pad00[0x28];
    ReadyNode* m_pField28;   // +0x28
};

// Tells whether the node is usable.  src: reasoned name
uint8_t PlayerCamera_QFreeRotationMode(ReadyOwner* self)
{
    ReadyNode* pNode = self->m_pField28;

    if (pNode) {
        int nReady = pNode->m_uField20 >= 8;

        if ((uint8_t)nReady == 0)
            return (uint8_t)nReady;

        if (pNode->m_pVTable->IsReady(pNode))
            return 1;
    }

    return 0;
}
}   // namespace f4m_14124a670

// @f4 0x14124a720
// PlayerCamera::ModFreeRotation   playercamera.cpp:588
namespace f4m_14124a730 {
// src: PC_PDB_2019 0x14124a730

struct NiPoint2
{
	float x;
	float y;
};

class TESCameraState
{
public:
	virtual ~TESCameraState();
	virtual void _vt08();
	virtual void _vt10();
	virtual void _vt18();
	virtual void _vt20();
	virtual void _vt28();
	virtual void _vt30();
	virtual void _vt38();
	virtual void _vt40();
	virtual void _vt48();
	virtual void _vt50();
	virtual void _vt58();
	virtual void _vt60();
	virtual void _vt68();
	virtual void _vt70();
	virtual void _vt78();
	virtual void _vt80();
	virtual void _vt88();
	virtual bool CanModifyFreeRotation();

	TESCameraState* kParentState;
	TESCameraState* kChildState;
	void* kCamera;
	unsigned int eStateType;
	float fMinTimeToLive;
	float fMaxTimeToLive;
	float fBlendInTime;
	float fBlendOutTime;
	float fCurrentBlend;
	float fCurrentTimeInState;
	float fCurrentTimeInStateNormalized;
	float fCurrentTimeOutStateNormalized;
	float fCurrentTimeInStateLast;
	float fCurrentTimeInStateNormalizedLast;
	float fCurrentTimeOutStateNormalizedLast;
	float fCurrentTimeInStateLastLast;
	float fCurrentTimeInStateNormalizedLastLast;
	float fCurrentTimeOutStateNormalizedLastLast;
	float fCurrentTimeInStateLastLastLast;
	float fUnk60;
	float fUnk64;
	float fUnk68;
	float fUnk6C;
	float fUnk70;
	float fUnk74;
	float fUnk78;
	float fUnk7C;
	float fUnk80;
	float fUnk84;
	float fUnk88;
	float fUnk8C;
	float fUnk90;
	float fUnk94;
	float fUnk98;
	float fUnk9C;
	float fUnkA0;
	float fUnkA4;
	float fUnkA8;
	float fUnkAC;
	float fUnkB0;
	float fUnkB4;
	float fUnkB8;
	float fUnkBC;
	NiPoint2 mPosition;
};

class TESCamera
{
public:
	virtual ~TESCamera();

	void* kCameraStates;
	void* kCameraStateList;
	void* kCameraShots;
	void* kCurrentCameraShot;
	TESCameraState* pCameraState;
	void* unk30;
};

struct BSInputEventReceiver
{
	virtual ~BSInputEventReceiver();
	void* unk08;
};

template<class TEvent>
struct BSTEventSink
{
	virtual ~BSTEventSink();
	virtual void Notify(const TEvent* apEvent, void* apSource);
};

struct IdleInputEvent {};
struct UserEventEnabledEvent {};
struct OtherEventEnabledEvent {};

struct BSTSingletonSDMOpStaticBuffer
{
	unsigned int buffer;
};

template<class T, class TOperation>
struct BSTSingletonSDM
{
	TOperation kBuffer;
};

struct BSPointerHandle
{
	unsigned int uiHandle;
};

class PlayerCamera :
	public TESCamera,
	public BSInputEventReceiver,
	public BSTEventSink<IdleInputEvent>,
	public BSTEventSink<UserEventEnabledEvent>,
	public BSTEventSink<OtherEventEnabledEvent>,
	public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>
{
public:
	void ModFreeRotation(const NiPoint2& arMod);

	BSPointerHandle hCameraTarget;
};

void PlayerCamera::ModFreeRotation(const NiPoint2& arMod)
{
	TESCameraState* pState = pCameraState;
	if (pState != NULL) {
		if (pState->eStateType >= 8) {
			if (pState->CanModifyFreeRotation()) {
				TESCameraState* pPos = pCameraState;
				pCameraState->mPosition.x = arMod.x + pCameraState->mPosition.x;
				pPos->mPosition.y = arMod.y + pPos->mPosition.y;
			}
		}
	}
}
}   // namespace f4m_14124a730

// @f4 0x14124a790
// PlayerCamera::ToggleAnimatorMode   playercamera.cpp:596
namespace f4m_14124a7a0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PlayerCamera_ToggleAnimatorMode(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x120));
    uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x12C));
    bool value3 = value2 == 0;
    *reinterpret_cast<uint8_t*>((value1 + 0x12C)) = value3;
}
}   // namespace f4m_14124a7a0

// @f4 0x14124a7f0
// PlayerCamera::GetCameraNode   playercamera.cpp:612
namespace f4m_14124a800 {
class Actor;
class NiAVObject;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    void InitTransition(bool abToThirdPerson);

    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
    float fFreeRotationY;   // 0xc4
    uint64_t uiUnkC8;    // 0xc8
    NiAVObject* pCameraNode;   // 0xd0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    NiAVObject* GetCameraNode() const;
    void Set3rdPerson();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void Force3rdPerson();
    void StopPipboyMode();
    TESCameraState* PopState();

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    uint64_t TempReturnStatesData[14];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>: buffer)
    unsigned int uiTempReturnStatesSize;   // 0xd8
    unsigned int uiUnkDC;   // 0xdc
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;           // 0x1a5
    bool bFreeRotationReady;     // 0x1a6
    bool bCameraPosBuffered;     // 0x1a7
    bool bZeroOutPitch;          // 0x1a8
    bool bAdjustFOV;             // 0x1a9
    bool bTrailerCameraMode;     // 0x1aa
    bool bPipboyMode;            // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};

class PlayerControls {
public:
    bool QAllowChangePOV() const;
};

class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerControls* DAT_1459da218;     // PlayerControls singleton
extern PlayerCharacter* pPlayer_f;    // PlayerCharacter singleton

// src: PC_PDB_2019 0x14124a800
NiAVObject* PlayerCamera::GetCameraNode() const
{
    NiAVObject* pNode = 0;
    if (IsInThirdPerson())
        pNode = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(spCurrentState))->pCameraNode;
    return pNode;
}
}   // namespace f4m_14124a800

// @f4 0x14124a890
// PlayerCamera::StartPipboyMode   playercamera.cpp:1369
namespace f4m_14124a8a0 {
// CameraStates: the PlayerCamera camera-state slots.  src: PDB 1.10.155
enum CameraStates
{
    CS_FIRSTPERSON = 0,
    CS_AUTOVANITY,
    CS_VATS,
    CS_FREE,
    CS_IRONSIGHTS,
    CS_PCTRANSITION,
    CS_TWEEN,
    CS_ANIMATED,
    CS_THIRDPERSON,
    CS_FURNITURE,
    CS_MOUNT,
    CS_BLEEDOUT,
    CS_DIALOGUE,
    CS_COUNT
};

struct TESCamera;

// A camera state object.  src: PDB 1.10.155
class TESCameraState
{
public:
    char pad0[0x18];
    TESCamera* rCamera;          // 0x18
    unsigned int uiID;           // 0x20
};

// src: PDB 1.10.155 BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>
template <typename T>
struct BSTSmartPointer
{
    T* pPtr;
};

// src: PDB 1.10.155
struct TESCamera
{
    void* vftable;                                        // 0x00 TESCamera_vtbl
    float RotationInput[2];                               // 0x08 BSTPoint2<float>
    float TranslationInput[3];                            // 0x10 BSTPoint3<float>
    float fZoomInput;                                     // 0x1C
    void* spCameraRoot;                                   // 0x20 NiPointer<NiNode>
    BSTSmartPointer<TESCameraState> spCurrentState;       // 0x28
    bool bEnabled;                                        // 0x30
    char pad31[7];                                        // 0x31

    void SetCameraState(TESCameraState* cameraState);     // ?SetCameraState@TESCamera@@QEAAXPEAVTESCameraState@@@Z
};

// A 4-byte typed reference handle.  src: PDB 1.10.155 BSPointerHandle
struct ActorHandle
{
    unsigned int iBits;
};

// src: PDB 1.10.155
struct FirstPersonState : TESCameraState
{
    NiPoint3 LastPosition;               // 0x28
    NiPoint3 LastFrameSpringVelocity;    // 0x34
    NiPoint3 DampeningOffset;            // 0x40
    char pad4C[4];                       // 0x4C
    void* p1stPersonCameraObj;           // 0x50
    void* p1stPersonFOVControl;          // 0x58
    float fSittingRotation;              // 0x60
    float fSittingPitch;                 // 0x64
};

struct PlayerCharacter
{
    char pad0[0xe01];
    unsigned __int8 bUnused0 : 1;
    unsigned __int8 bUnused1 : 1;
    unsigned __int8 bUnused2 : 1;
    unsigned __int8 bUnused3 : 1;
    unsigned __int8 bUnused4 : 1;
    unsigned __int8 bUnused5 : 1;
    unsigned __int8 bDialogueCameraConsiderResume : 1;  // 0xE01, bit 6
    unsigned __int8 bUnused7 : 1;
};

// src: PDB 1.10.155
struct PlayerCamera : TESCamera
{
public:
    void StartPipboyMode(bool abForcePipboyModeC);

private:
    TESCameraState* PopState();
    TESCameraState* PushState(CameraStates state);

    char pad38[0x64 - 0x38];                             // 0x38 other bases
    ActorHandle hCameraTarget;                           // 0x64
    char pad68[0xE0 - 0x68];                             // 0x68 TempReturnStatesA
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xE0
    char pad148[0x170 - 0x148];                          // 0x148
    float fFOVAdjustCurrent;                             // 0x170
    float fFOVAdjustTarget;                              // 0x174
    char pad178[0x1AB - 0x178];                          // 0x178
    bool bPipboyMode;                                    // 0x1AB
};

extern PlayerCharacter* pPlayer_f;   // pPlayer.m_pObject  // src: PDB 1.10.155
extern unsigned hPlayer_f;           // hPlayer.iBits  // src: PDB 1.10.155
extern unsigned char ThirdPersonState_bSkipDialogueCamera;      // ThirdPersonState::bSkipDialogueCamera  // src: PDB 1.10.155

extern ActorHandle* Actor_GetMountHandle(PlayerCharacter* self, ActorHandle* out); // Actor::GetMountHandle  // src: PDB 1.10.155

// src: PC_PDB_2019 0x14124a8a0
void PlayerCamera::StartPipboyMode(bool abForcePipboyModeC)
{
    ThirdPersonState_bSkipDialogueCamera = 1;

    fFOVAdjustCurrent = fFOVAdjustTarget = 0.0f;

    if (spCurrentState.pPtr != nullptr && spCurrentState.pPtr == CameraStatesA[CS_DIALOGUE].pPtr)
    {
        SetCameraState(PopState());
        pPlayer_f->bDialogueCameraConsiderResume = true;
    }

    if (spCurrentState.pPtr != nullptr && spCurrentState.pPtr == CameraStatesA[CS_FIRSTPERSON].pPtr)
    {
        FirstPersonState* pFirstPerson = (FirstPersonState*)CameraStatesA[CS_FIRSTPERSON].pPtr;
        pFirstPerson->fSittingRotation = pFirstPerson->fSittingPitch = 0.0f;
    }

    bool bThirdPersonOrAbove = false;
    if (spCurrentState.pPtr != nullptr)
        bThirdPersonOrAbove = spCurrentState.pPtr->uiID >= CS_THIRDPERSON;

    unsigned int iBits = hPlayer_f;
    if (hCameraTarget.iBits != iBits)
    {
        ActorHandle mountHandle;
        if (hCameraTarget.iBits != Actor_GetMountHandle(pPlayer_f, &mountHandle)->iBits)
            return;
        iBits = hPlayer_f;
    }

    if (!bThirdPersonOrAbove && !abForcePipboyModeC)
        return;

    if (bThirdPersonOrAbove)
    {
        hCameraTarget.iBits = iBits;
        PushState(CS_FIRSTPERSON);
    }
    bPipboyMode = true;
}
}   // namespace f4m_14124a8a0

// @f4 0x14124a970
// PlayerCamera::StopPipboyMode   playercamera.cpp:1402
namespace f4m_14124a980 {
class Actor;
class NiAVObject;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    void InitTransition(bool abToThirdPerson);

    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
    float fFreeRotationY;   // 0xc4
    uint64_t uiUnkC8;    // 0xc8
    NiAVObject* pCameraNode;   // 0xd0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    NiAVObject* GetCameraNode() const;
    void Set3rdPerson();
    void Force3rdPerson();
    void StopPipboyMode();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    bool QCameraEquals(unsigned int auiState) const { return spCurrentState ? spCurrentState == CameraStatesA[auiState] : false; }
private:
    TESCameraState* PopState();
public:

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    uint64_t TempReturnStatesData[14];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>: buffer)
    unsigned int uiTempReturnStatesSize;   // 0xd8
    unsigned int uiUnkDC;   // 0xdc
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;           // 0x1a5
    bool bFreeRotationReady;     // 0x1a6
    bool bCameraPosBuffered;     // 0x1a7
    bool bZeroOutPitch;          // 0x1a8
    bool bAdjustFOV;             // 0x1a9
    bool bTrailerCameraMode;     // 0x1aa
    bool bPipboyMode;            // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};

class PlayerControls {
public:
    bool QAllowChangePOV() const;
};

class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerControls* DAT_1459da218;     // PlayerControls singleton
extern PlayerCharacter* pPlayer_f;    // PlayerCharacter singleton
extern bool ThirdPersonState_bSkipDialogueCamera;

// src: PC_PDB_2019 0x14124a980
void PlayerCamera::StopPipboyMode()
{
    ThirdPersonState_bSkipDialogueCamera = false;
    if (bPipboyMode) {
        if (!uiTempReturnStatesSize)
            Force3rdPerson();
        else
            SetCameraState(PopState());
        if (!QCameraEquals(0)) {
            if (IsInThirdPerson() && pPlayer_f->IsOnMount())
                hCameraTarget = pPlayer_f->GetMountHandle();
            TESCamera::Update();
        }
    }
    bPipboyMode = false;
}
}   // namespace f4m_14124a980

// @f4 0x14124abd0
// PlayerCamera::SetSpecialCameraRotation   playercamera.cpp:726
namespace f4m_14124abe0 {
uint32_t VATSCameraState_SetCameraRotation(char*, char*);
uint32_t DialogueCameraState_SetCameraRotation(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PlayerCamera_SetSpecialCameraRotation(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x140));
        if (value1 == value2) {
            return DialogueCameraState_SetCameraRotation(value2, value1);
        }
        char* value3 = *reinterpret_cast<char**>((arg0 + 0xF0));
        return VATSCameraState_SetCameraRotation(value3, value1);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0xF0));
    return VATSCameraState_SetCameraRotation(value4, value1);
}
}   // namespace f4m_14124abe0

// @f4 0x14124ac50
// PlayerCamera::StartDialogueMode   playercamera.cpp:742
namespace f4m_14124ac60 {
class NiNode;
class ProcessLists {
public:
    void UpdateFollowersPackages();
};

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator+=(const NiPoint3& offset)
    {
        x += offset.x;
        y += offset.y;
        z += offset.z;
        return *this;
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
    T* get() const { return object; }

private:
    T* object;
};

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
    unsigned int capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& value);
    template <class U> unsigned int Add(U value);
};

enum CameraStateID : unsigned int { kTweenMenu = 6, kThirdPerson = 8, kDialogue = 12, kStateCount = 13 };

class TESCameraState {
public:
    virtual ~TESCameraState();
    virtual void Begin();
    virtual void End();
    virtual void Update();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Revert();
    virtual void SetCamera();
    virtual void OnStateTransition();
    virtual void OnAnimationEvent();
    virtual void OnCameraCollision();
    virtual void OnCameraTargetChanged();
    virtual void GetRotation() const;
    virtual void GetTranslation(NiPoint3& position) const;

    char stateData[0x20 - sizeof(void*)];
    CameraStateID stateID;
};

class DialogueCameraState : public TESCameraState {
public:
    void SetCameraTranslation(const NiPoint3& position);
    void SetPlayOpening(bool playOpening);
};

extern "C" void DialogueCameraState_SetEnteredFrom1stP(DialogueCameraState* state, bool allowFirstPerson); // src: PC_PDB_2019 DialogueCameraState::SetAllow1stP
extern "C" void BSPrecomputedVisibility_EnableCameraBufferZone(bool enabled); // src: PC_PDB_2019 BSPrecomputedVisibility::EnableCameraZShift
extern "C" ProcessLists* DAT_1458cee98;
extern "C" unsigned int hPlayer_f;
extern "C" const NiPoint3 NiTransform_PlayerAdjust;

class TESCamera {
public:
    virtual ~TESCamera();
    void SetCameraState(TESCameraState* state);

protected:
    typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> StatePtr;
    float rotationZ, rotationX;
    NiPoint3 position;
    float zoom;
    NiNode* cameraRoot;
    StatePtr currentState;
    bool enabled;
};

class PlayerCamera : public TESCamera {
public:
    void StartDialogueMode(bool abIsResume);

private:
    bool IsInThirdPerson() const
    {
        TESCameraState* state = currentState.get();
        return state ? state->stateID >= kThirdPerson : false;
    }

    char inputAndEventBases[0x64 - sizeof(TESCamera)];
    unsigned int hCameraTarget;
    BSTArray<StatePtr, BSTSmallArrayHeapAllocator<104> > TempReturnStatesA;
    StatePtr CameraStatesA[kStateCount];
    char cameraControlData[0x1a4 - 0x148];
    bool bAllowAutoVanityMode;
};

// src: PC_PDB_2019 0x14124ac60
void PlayerCamera::StartDialogueMode(bool abIsResume)
{
    if (hCameraTarget == hPlayer_f) {
        bAllowAutoVanityMode = false;
        NiPoint3 currentCameraPos;
        currentState.get()->GetTranslation(currentCameraPos);
        DialogueCameraState* dialogueState = static_cast<DialogueCameraState*>(CameraStatesA[kDialogue].get());
        currentCameraPos += NiTransform_PlayerAdjust;
        dialogueState->SetCameraTranslation(currentCameraPos);
        BSPrecomputedVisibility_EnableCameraBufferZone(false);
        dialogueState->SetPlayOpening(!abIsResume);
        DialogueCameraState_SetEnteredFrom1stP(dialogueState, !IsInThirdPerson());

        TESCameraState* state = currentState.get();
        TESCameraState* next = CameraStatesA[kDialogue].get();
        if (state && state == CameraStatesA[kTweenMenu].get()) {
            TempReturnStatesA.Add<TESCameraState*>(next);
        } else {
            TempReturnStatesA.Add(currentState);
            SetCameraState(next);
        }
        DAT_1458cee98->UpdateFollowersPackages();
    }
}
}   // namespace f4m_14124ac60

// @f4 0x14124ad80
// PlayerCamera::StopDialogueMode   playercamera.cpp:766
namespace f4m_14124ad90 {
class TESCameraState;
class BSSceneGraph;
class NiCamera;
class ProcessLists;
class hknpShape;
class hknpBSWorld;

class DialogueCameraState {
public:
    uint64_t stateFields[67];
    uint8_t stateFlag0;
    uint8_t stateFlag1;
    uint8_t stateFlag2;
    bool bForceThirdPerson;
};

extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

class TESCamera {
public:
    void* pVtable;
    float fRotationInputX;
    float fRotationInputY;
    float fTranslationInputX;
    float fTranslationInputY;
    float fTranslationInputZ;
    float fZoomInput;
    void* pCameraRoot;
    TESCameraState* pCurrentState;
    bool bEnabled;
    uint8_t bPad31[7];
};

class BSInputEventReceiver {
public:
    void* pInputVtable;
    uint64_t uiInputFlags;
};

class PlayerCamera : public TESCamera {
public:
    BSInputEventReceiver kInputReceiver;
    void* pIdleInputSink;
    void* pUserEventSink;
    void* pOtherEventSink;
    uint32_t uiSingletonPad;
    uint32_t hCameraTarget;
    uint64_t aTempReturnStates[15];
    TESCameraState* CameraStatesA[12];
    DialogueCameraState* pDialogueCameraState;
    uint64_t uiCameraBodyId;
    hknpShape* spCameraShape;
    hknpBSWorld* spPhysicsWorld;
    uint32_t hSavedCollidedActor;
    uint32_t hCollisionIgnoredReference;
    float fWorldFOV;
    float f1stPersonFOV;
    float fFOVAdjustCurrent;
    float fFOVAdjustTarget;
    float fFOVAdjustPerSec;
    float fFOVAnimatorAdjust;
    float fCollisionDistPercent;
    float fCurPlayerVisible;
    NiPoint3 bufferedCameraPos;
    float fHeading;
    float fTimeInPitchZero;
    float fOriginalPitchToZero;
    uint32_t uiFurnitureCollisionGroup;
    bool bAllowAutoVanityMode;

    void SetAllowAutoVanityMode(bool abAllow) {
        bAllowAutoVanityMode = !bDisableAutoVanityMode_G.uValue.b && abAllow;
    }

    void StopDialogueMode(bool abSwitchingTo1stP);
};

extern uint32_t hPlayer_f;
extern PlayerCamera* DAT_1458ceb28;
extern BSSceneGraph* Main_spWorldRoot;
extern Setting BSSceneGraph_fDefault1stPersonFOV;
extern Setting BSSceneGraph_fDefaultWorldFOV;
extern ProcessLists* DAT_1458cee98;

extern "C" void BSPrecomputedVisibility_EnableCameraBufferZone(bool abEnable);
extern "C" void ProcessLists_UpdateFollowersPackages(ProcessLists* apLists);
extern "C" TESCameraState* PlayerCamera_PopState(PlayerCamera* apCamera);
extern "C" void PlayerCamera_Set1stPerson(PlayerCamera* apCamera);
extern "C" void TESCamera_SetState(TESCamera* apCamera, TESCameraState* apState);
extern "C" void BSShaderUtil_SetCameraFOV(BSSceneGraph* apSceneGraph, float afFOV, bool abUpdate, NiCamera* apCamera, bool abIgnore);

// src: PC_PDB_2019 0x14124ad90
void PlayerCamera::StopDialogueMode(bool abSwitchingTo1stP)
{
    if (hCameraTarget == hPlayer_f) {
        if (!abSwitchingTo1stP || (pDialogueCameraState && pDialogueCameraState->bForceThirdPerson)) {
            TESCamera_SetState(this, PlayerCamera_PopState(this));
        } else {
            PlayerCamera_PopState(this);
            PlayerCamera_Set1stPerson(DAT_1458ceb28);
        }

        float fFOV = (pCurrentState && pCurrentState == CameraStatesA[0])
            ? BSSceneGraph_fDefault1stPersonFOV.uValue.f
            : BSSceneGraph_fDefaultWorldFOV.uValue.f;
        BSShaderUtil_SetCameraFOV(Main_spWorldRoot, fFOV, true, 0, false);

        SetAllowAutoVanityMode(true);
        BSPrecomputedVisibility_EnableCameraBufferZone(!abSwitchingTo1stP);
        ProcessLists_UpdateFollowersPackages(DAT_1458cee98);
    }
}
}   // namespace f4m_14124ad90

// @f4 0x14124ae50
// PlayerCamera::ToggleFreeCameraMode   playercamera.cpp:867
namespace f4m_14124ae60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x38];
    unsigned char m68;
    uint8_t pad69[0x8f];
    void* mf8;
    uint8_t pad100[0x10];
    void* m110;
};

struct Object2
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
    virtual void* vf12(void*);
};

struct Object3
{
    uint8_t pad0[0x28];
    float m28;
    float m2c;
    float m30;
};

struct Object4
{
    uint8_t pad0[0x2a];
    unsigned char m2a;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

extern "C" Object4* appMain;
extern "C" void* TESCamera_SetState(void*, void*);
extern "C" void* FreeCameraState_SetRotation(void*, void*);
extern "C" bool PlayerCamera_GetCameraPosition(void*, StackObj20*, bool);
extern "C" void* PlayerCamera_PopState(void*);
extern "C" uint32_t BSTArray_Add_2(void*, void*);
extern "C" uint32_t BSTArray_Add(void*, void*);

void PlayerCamera_ToggleFreeCameraMode(Object* apArg1, bool apArg2)
{
    unsigned char tmp[16];
    StackObj20 tmp2;
    if (apArg1->m28 != 0 && (void*)apArg1->m28 == (void*)apArg1->mf8)
    {
        void* result = PlayerCamera_PopState(apArg1);
        TESCamera_SetState(apArg1, result);
    }
    else
    {
        apArg1->m28->vf12(tmp);
        PlayerCamera_GetCameraPosition(apArg1, &tmp2, true);
        Object3* value11;
        void* value5 = apArg1->mf8;
        if (apArg1->m28 != 0 && (void*)apArg1->m28 == (void*)apArg1->m110)
        {
            BSTArray_Add_2(&apArg1->m68, value5);
            value11 = (Object3*)value5;
        }
        else
        {
            BSTArray_Add(&apArg1->m68, &apArg1->m28);
            TESCamera_SetState(apArg1, value5);
            value11 = (Object3*)value5;
        }
        value11->m28 = tmp2.m0;
        value11->m2c = tmp2.m4;
        value11->m30 = tmp2.m8;
        FreeCameraState_SetRotation(value11, tmp);
    }
    if (apArg1->m28 != 0 && (void*)apArg1->m28 == (void*)apArg1->mf8 && apArg2)
    {
        appMain->m2a = 1;
        return;
    }
    appMain->m2a = 0;
}
}   // namespace f4m_14124ae60

// @f4 0x14124af70
// PlayerCamera::ToggleTrailerCameraMode   playercamera.cpp:891
namespace f4m_14124af80 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct Rotation
{
    float x;
    float y;
    float z;
    float w;
};

struct CameraSource;

struct CameraSourceDispatch
{
    void (*methods[12])();
    void (*readRotation)(CameraSource* source, Rotation* rotation);
};

struct CameraSource
{
    const CameraSourceDispatch* dispatch;
};

struct CameraPose
{
    unsigned char stateBeforePosition[0x28];
    Vector3 position;
};

struct CameraController
{
    unsigned char stateBeforeSource[0x28];
    CameraSource* source;
    unsigned char stateBeforePose[0xc8];
    CameraPose* pose;
    unsigned char stateBeforeCustomPose[0xaa];
    bool customPose;
};

void PlayerCamera_GetCameraPosition(CameraController* controller, Vector3* position, bool update);
void FreeCameraState_SetRotation(CameraPose* pose, const Rotation* rotation);

void PlayerCamera_ToggleTrailerCameraMode(CameraController* controller)
{
    const bool customPose = !controller->customPose;
    controller->customPose = customPose;
    if (customPose)
    {
        Rotation rotation;
        CameraSource* source = controller->source;
        source->dispatch->readRotation(source, &rotation);

        Vector3 position;
        PlayerCamera_GetCameraPosition(controller, &position, true);
        CameraPose* pose = controller->pose;
        pose->position.x = position.x;
        pose->position.y = position.y;
        pose->position.z = position.z;
        FreeCameraState_SetRotation(pose, &rotation);
    }
}
}   // namespace f4m_14124af80

// @f4 0x14124b0e0
// PlayerCamera::IsInFurnitureMode   playercamera.cpp:1496
namespace f4m_14124b0f0 {
class TESCameraState;

// bscore/bstsmallarray.h: BSTSmallArray<T, 13> at PlayerCamera+0x68 (0x78 bytes).
struct CameraStateArray13
{
    uint32_t uiCapacity;          // 0x00: high bit = buffer is inline
    uint32_t unk04;               // 0x04
    TESCameraState* pBuffer[13];  // 0x08
    uint32_t uiSize;              // 0x70

    TESCameraState** QBuffer() const
    {
        return (uiCapacity & 0x80000000u) ? (TESCameraState**)&pBuffer[0]
                                          : *(TESCameraState***)&pBuffer[0];
    }
    uint32_t QSize() const { return uiSize; }
};

class PlayerCamera
{
public:
    char pad00[0x28];
    TESCameraState* pCurrentState;      // 0x28
    char pad30[0x68 - 0x30];
    CameraStateArray13 TempReturnStatesA;   // 0x68
    char padE0[0x128 - 0xE0];
    TESCameraState* pFurnitureState;    // 0x128

    bool IsInFurnitureMode() const;
};

// src: PC_PDB_2019 0x14124b0f0
bool PlayerCamera::IsInFurnitureMode() const
{
    TESCameraState* pState = pFurnitureState;
    bool bResult = (pCurrentState == pState);
    if (!bResult)
    {
        int32_t iFound = -1;
        uint32_t uiCount = TempReturnStatesA.QSize();
        for (uint32_t i = 0; i < uiCount; i++)
        {
            if (iFound != -1)
                break;
            TESCameraState** ppStates = TempReturnStatesA.QBuffer();
            if (ppStates[i] == pState)
                iFound = i;
        }
        if (iFound != -1)
            bResult = true;
    }
    return bResult;
}
}   // namespace f4m_14124b0f0

// @f4 0x14124b5d0
// PlayerCamera::StartTweenMenuMode   playercamera.cpp:1564
namespace f4m_14124b5e0 {
struct NiQuaternion {
    float w;   // 0x0
    float x;   // 0x4
    float y;   // 0x8
    float z;   // 0xc
};

class TESCameraState {
public:
    virtual ~TESCameraState();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void GetRotation(NiQuaternion& arRotation) const;   // slot 12 (+0x60)

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
};

class TweenMenuCameraState : public TESCameraState {
public:
    NiQuaternion kRotation;   // 0x28
};

class ThirdPersonState : public TESCameraState {
public:
    uint64_t uiUnk28[32];   // 0x28
    unsigned char ucUnk128[3];   // 0x128
    bool bPreserveRotation;   // 0x12b
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

struct CameraStateStack {
    unsigned int uiAllocSize;   // 0x0
    unsigned int uiPad04;       // 0x4
    BSTSmartPointer<TESCameraState> aBuffer[13];   // 0x8
    unsigned int uiSize;        // 0x70
    unsigned int uiPad74;       // 0x74
};

class PlayerCamera;
// BSTArray<BSTSmartPointer<TESCameraState>, BSTSmallArrayHeapAllocator<104> >::Add<TESCameraState*>
unsigned int BSTArray_Add_2(CameraStateStack* apArray, TESCameraState* apState);
// BSTArray<BSTSmartPointer<TESCameraState>, BSTSmallArrayHeapAllocator<104> >::Add
unsigned int BSTArray_Add(CameraStateStack* apArray, const BSTSmartPointer<TESCameraState>& arState);

class PlayerCamera : public TESCamera {
public:
    void StartTweenMenuMode();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    bool QCameraEquals(unsigned int auiState) const { return spCurrentState ? spCurrentState == CameraStatesA[auiState] : false; }

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    unsigned int hCameraTarget;   // 0x64
    CameraStateStack TempReturnStatesA;   // 0x68
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148[11];   // 0x148
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
};

extern PlayerCamera* DAT_1458ceb28;   // PlayerCamera singleton

// src: PC_PDB_2019 0x14124b5e0
void PlayerCamera::StartTweenMenuMode()
{
    if (!(spCurrentState && spCurrentState == CameraStatesA[6])) {
        DAT_1458ceb28->bAllowAutoVanityMode = false;
        if (IsInThirdPerson())
            static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(spCurrentState))->bPreserveRotation = true;
        NiQuaternion kRotation;
        spCurrentState->GetRotation(kRotation);
        TESCameraState* pTweenState = CameraStatesA[6];
        if (spCurrentState && spCurrentState == pTweenState)
            BSTArray_Add_2(&TempReturnStatesA, pTweenState);
        else {
            BSTArray_Add(&TempReturnStatesA, spCurrentState);
            SetCameraState(pTweenState);
        }
        static_cast<TweenMenuCameraState*>(pTweenState)->kRotation = kRotation;
    }
}
}   // namespace f4m_14124b5e0

// @f4 0x14124b6e0
// PlayerCamera::StopTweenMenuMode   playercamera.cpp:1602
namespace f4m_14124b6f0 {
class NiNode;
class TESCamera;
class TESCameraState;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* get() const { return object; }

private:
    T* object;
};

template <class T>
class NiPointer {
    T* object;
};

class TESCameraState {
public:
    virtual ~TESCameraState();

private:
    char beforeCamera[0x18 - sizeof(void*)];
    TESCamera* camera;
    unsigned int stateID;
};

class TweenMenuCameraState : public TESCameraState {
public:
    bool BlocksMenuExit() const { return blockMenuExit; }

private:
    char tweenData[0x54 - 0x28];
    bool blockMenuExit;
};

class TESCamera {
public:
    virtual ~TESCamera();
    void SetCameraState(TESCameraState* state);

protected:
    float rotationZ, rotationX;
    NiPoint3 position;
    float zoom;
    NiPointer<NiNode> cameraRoot;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> currentState;
    bool enabled;
};

class PlayerCamera : public TESCamera {
public:
    void StopTweenMenuMode();

private:
    TESCameraState* PopState();
    void SetAllowAutoVanityMode(bool allowed);

    enum { kTweenMenu = 6, kStateCount = 13 };
    typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> StatePtr;

    char beforeStates[0xe0 - sizeof(TESCamera)];
    StatePtr states[kStateCount];
    char beforeVanityMode[0x1a4 - 0xe0 - sizeof(StatePtr) * kStateCount];
    bool allowAutoVanityMode;
};

extern "C" PlayerCamera* DAT_1458ceb28;
extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

inline void PlayerCamera::SetAllowAutoVanityMode(bool allowed)
{
    allowAutoVanityMode = allowed && !bDisableAutoVanityMode_G.uValue.b;
}

// src: PC_PDB_2019 0x14124b6f0
void PlayerCamera::StopTweenMenuMode()
{
    TweenMenuCameraState* tweenMenu = static_cast<TweenMenuCameraState*>(states[kTweenMenu].get());
    TESCameraState* state = currentState.get();
    if (state && state == tweenMenu && !tweenMenu->BlocksMenuExit()) {
        SetCameraState(PopState());
        DAT_1458ceb28->SetAllowAutoVanityMode(true);
    }
}
}   // namespace f4m_14124b6f0

// @f4 0x14124b740
// PlayerCamera::StopTweenMenuModeForced   playercamera.cpp:1616
namespace f4m_14124b750 {
class NiNode;
class TESCameraState;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
    T* get() const { return object; }
private:
    T* object;
};

template <class T> class NiPointer { T* object; };
class TESCamera {
public:
    virtual ~TESCamera();
    void SetCameraState(TESCameraState* state);

protected:
    float rotationZ, rotationX;
    NiPoint3 position;
    float zoom;
    NiPointer<NiNode> cameraRoot;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> currentState;
    bool enabled;
};

class BSInputEventReceiver {
public:
    virtual ~BSInputEventReceiver();
private:
    unsigned int inputEventFilter;
};

struct IdleInputEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Operation> struct BSTSingletonSDM { Operation operation; };

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
    unsigned int capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

class PlayerCamera : public TESCamera, public BSInputEventReceiver, public BSTEventSink<IdleInputEvent>,
    public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>,
    public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer> {
public:
    void StopTweenMenuModeForced();

private:
    TESCameraState* PopState();
    void SetAllowAutoVanityMode(bool allowed);
    bool& AllowAutoVanityMode()
    {
        return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x1a4);
    }

    enum CameraStateID { kTweenMenu = 6, kStateCount = 13 };
    unsigned int stateStackMemoryContext;
    typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> StatePtr;
    BSTArray<StatePtr, BSTSmallArrayHeapAllocator<104> > stateStack;
    StatePtr states[kStateCount];
};
extern "C" PlayerCamera* DAT_1458ceb28;
extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

inline void PlayerCamera::SetAllowAutoVanityMode(bool allowed)
{
    AllowAutoVanityMode() = allowed && !bDisableAutoVanityMode_G.uValue.b;
}

// src: PC_PDB_2019 0x14124b750
void PlayerCamera::StopTweenMenuModeForced()
{
    TESCameraState* state = currentState.get();
    if (state && state == states[kTweenMenu].get()) {
        SetCameraState(PopState());
        DAT_1458ceb28->SetAllowAutoVanityMode(true);
    }
}
}   // namespace f4m_14124b750

// @f4 0x14124b790
// PlayerCamera::StartMountMode   playercamera.cpp:1626
namespace f4m_14124b7a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* m28;
    uint8_t pad30[0x34];
    int m64;
    uint8_t pad68[0xc8];
    void* m130;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x28];
    int m28;
};

extern int BSUntypedPointerHandle_hNull;
int BSPointerHandleManagerInterface_CreateHandle(void*, Object3*);
void HorseCameraState_SetMount(void*, void*);
void HorseCameraState_Init(void*);
void PlayerCamera_PushState(Object*, int);

void PlayerCamera_StartMountMode(Object* apArg1, Object2* apArg2)
{
    int tmp;
    void* mount;
    if ((apArg1->m28 == 0 || (void*)apArg1->m28 != (void*)apArg1->m130) && apArg2->m0 != 0)
    {
        int value2;
        if ((apArg2->m0->m28 & 0x3ff) == 0)
        {
            value2 = BSUntypedPointerHandle_hNull;
        }
        else
        {
            BSPointerHandleManagerInterface_CreateHandle(&tmp, apArg2->m0);
            value2 = tmp;
        }
        (&apArg1->m64)[0] = value2;
        mount = apArg1->m130;
        if (apArg2->m0 != 0 && (apArg2->m0->m28 & 0x3ff) == 0)
        {
            tmp = BSUntypedPointerHandle_hNull;
        }
        else
        {
            BSPointerHandleManagerInterface_CreateHandle(&tmp, apArg2->m0);
        }
        HorseCameraState_SetMount(mount, &tmp);
        HorseCameraState_Init(mount);
        PlayerCamera_PushState(apArg1, 0xa);
    }
}
}   // namespace f4m_14124b7a0

// @f4 0x14124bb40
// PlayerCamera::StopBleedoutMode   playercamera.cpp:1717
namespace f4m_14124bb50 {
// src: PC_PDB_2019 0x14124bb50
class TESCameraState
{
public:
    virtual ~TESCameraState();
    char pad08[8];
    volatile long uiRefCount;   // +0x10
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    bool operator==(const T* p) const { return pPtr == p; }
    T* pPtr;
};

class PlayerCameraTransitionState : public TESCameraState
{
public:
    // PlayerCameraTransitionState::SetTargets
    void PlayerCameraTransitionState_SetTargets(const BSTSmartPointer<TESCameraState>& arFrom, const BSTSmartPointer<TESCameraState>& arTo, unsigned int auiTime, int aeInterp) throw();
};

extern unsigned int DAT_143804d28; // bleedout transition time setting

template <class T, unsigned int N> class CameraStack_14124bb50
{
public:
    __forceinline T* GetData() { return (uiCapacityAndFlag & 0x80000000) ? (T*)cBuffer : (T*)pHeap; }
    __forceinline unsigned int Find(TESCameraState* apState)
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (GetData()[i] == apState)
                uiIndex = i;
        }
        return uiIndex;
    }
    void BSTArray_Remove(unsigned int auiIndex, unsigned int auiCount); // BSTArray<...,BSTSmallArrayHeapAllocator<104> >::Remove
    unsigned int uiCapacityAndFlag;   // +0x00
    unsigned int pad04;
    union
    {
        void* pHeap;
        char cBuffer[N];              // +0x08
    };
    unsigned int uiSize;              // +0x70
    unsigned int pad74;
};

class PlayerCamera
{
public:
    void StopBleedoutMode(bool abWasKnockDown);
private:
    TESCameraState* PopState();
public:
    void TESCamera_SetState(TESCameraState* apState) throw(); // TESCamera::SetState
    char pad00[0x28];
    BSTSmartPointer<TESCameraState> spCurrentState;                      // +0x28
    char pad30[0x38];
    CameraStack_14124bb50<BSTSmartPointer<TESCameraState>, 104> kCameraStates; // +0x68
    TESCameraState* pCameraStates[16];                                  // +0xe0
};

void PlayerCamera::StopBleedoutMode(bool abWasKnockDown)
{
    if (spCurrentState.pPtr && spCurrentState.pPtr == pCameraStates[11])
    {
        BSTSmartPointer<TESCameraState> spLastSaved(PopState());
        PlayerCameraTransitionState* pTransition = (PlayerCameraTransitionState*)pCameraStates[5];
        if (!abWasKnockDown)
            pTransition->PlayerCameraTransitionState_SetTargets(spCurrentState, spLastSaved, DAT_143804d28, 0);
        else
            pTransition->PlayerCameraTransitionState_SetTargets(spCurrentState, spLastSaved, 0, 0);
        TESCamera_SetState(pTransition);
    }
    else
    {
        TESCameraState* pBleedoutState = pCameraStates[11];
        unsigned int uiIndex = kCameraStates.Find(pBleedoutState);
        if (uiIndex != 0xFFFFFFFF)
            kCameraStates.BSTArray_Remove(uiIndex, 1);
    }
}
}   // namespace f4m_14124bb50

// @f4 0x14124bf90
// PlayerCamera::GetDialogueCameraPrimary   playercamera.cpp:786
namespace f4m_14124bfa0 {
// PlayerCamera::GetDialogueCameraPrimary  // src: PDB 1.10.155

struct TESObjectREFR;
struct TESCameraState;

struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct TESObjectREFRHandleObject {
    char pad[0x20];
    NiRefObject handleRefObject;
};

struct DialogueCameraState {
    char pad[0x198];
    NiPointerTESObjectREFR spDialoguePrimary;
};

struct BSTSmartPointerTESCameraState {
    TESCameraState* pPtr;
};

struct PlayerCamera {
    char pad[0xE0];
    BSTSmartPointerTESCameraState CameraStatesA[13];

    void PlayerCamera_GetDialogueCameraPrimary(NiPointerTESObjectREFR* aspPrimary);
};

void PlayerCamera::PlayerCamera_GetDialogueCameraPrimary(NiPointerTESObjectREFR* aspPrimary)
{
    TESCameraState* state = CameraStatesA[12].pPtr;
    if (state == nullptr)
        return;

    TESObjectREFR* previous = aspPrimary->m_pObject;
    TESObjectREFR* primary = ((DialogueCameraState*)state)->spDialoguePrimary.m_pObject;
    if (previous == primary)
        return;

    if (primary != nullptr)
        _InterlockedIncrement(&((TESObjectREFRHandleObject*)primary)->handleRefObject.m_uiRefCount);
    aspPrimary->m_pObject = primary;

    if (previous == nullptr)
        return;

    NiRefObject* refObject = &((TESObjectREFRHandleObject*)previous)->handleRefObject;
    if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3ff) == 0)
        refObject->DeleteThis();
}
}   // namespace f4m_14124bfa0

// @f4 0x14124c0f0
// PlayerCamera::ApplyCameraShake   playercamera.cpp:922
namespace f4m_14124c100 {
// src: PC_PDB_2019 0x14124c100

class NiMatrix3
{
public:
    float m_afEntry[3][3];

    bool ToEulerAnglesXYZ(float& afX, float& afY, float& afZ) const;
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    void FromEulerAnglesXYZ(float fX, float fY, float fZ);
    NiQuaternion& operator*=(NiQuaternion const& arRhs);

    NiQuaternion operator*(NiQuaternion const& arRhs) const
    {
        NiQuaternion kResult = *this;
        return kResult *= arRhs;
    }
};

class PlayerCamera
{
public:
    NiQuaternion ApplyCameraShake(NiQuaternion const& arRotation);
};

extern float GetCameraShake(float fAmount, NiMatrix3& arMatrix);
extern const NiQuaternion NiQuaternion_IDENTITY;
extern float fCellAppTime;

NiQuaternion PlayerCamera::ApplyCameraShake(NiQuaternion const& arRotation)
{
    NiMatrix3 cameraShakeMat;
    float fy, fz, fx;
    NiQuaternion quat = NiQuaternion_IDENTITY;

    float fAmount = GetCameraShake(fCellAppTime, cameraShakeMat);

    if (fAmount > 0.0f)
    {
        cameraShakeMat.ToEulerAnglesXYZ(fx, fy, fz);
        quat.FromEulerAnglesXYZ(fx * fAmount, fy * fAmount, fz * fAmount);
    }

    quat = arRotation * quat;
    return quat;
}
}   // namespace f4m_14124c100

// @f4 0x14124c5c0
// PlayerCamera::CollideAndFadeOutActor   playercamera.cpp:1048
namespace f4m_14124c5d0 {
class NiPoint3;
class AIProcess;
class TESObjectREFR;
class BGSScene;
class Actor;
extern unsigned BSUntypedPointerHandle_hNull;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(unsigned v = BSUntypedPointerHandle_hNull) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
  bool valid() const { return this->value != BSUntypedPointerHandle_hNull; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> Handle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class AIProcess {
public:
  ObjectHandle AIProcess_GetOccupiedFurniture() const;
};
class BGSScene {
public:
  ObjectHandle GetLastSpeaker();
  ObjectHandle GetLastTarget();
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  BGSScene *GetCurrentScene() {
    struct Methods {
      void *formMethods[92];
      BGSScene *(*getScene)(TESForm *);
    };
    return (*reinterpret_cast<Methods **>(this))->getScene(this);
  }
  char formFields[0x12];
  unsigned char formType;
  char remainingForm[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
struct ActorState {
  struct Methods {
    void *movement[36];
    int (*GetSitSleepState)(ActorState *);
  } *vtable;
  int GetSitSleepState() { return vtable->GetSitSleepState(this); }
};
class Actor : public TESObjectREFR {
public:
  char referenceFields[0x128 - sizeof(TESObjectREFR)];
  ActorState actorState;
  char actorFields[0x300 - 0x130];
  AIProcess *currentProcess;
};
class PlayerCharacter : public Actor {
public:
  char playerFields[0xd70 - sizeof(Actor)];
  BGSScene *pScene;
  BGSScene *GetScene() {
    return GetCurrentScene() ? GetCurrentScene() : pScene;
  }
};
extern PlayerCharacter *pPlayer_f;
extern float DAT_143804c68, DAT_143804c50, DAT_143804c80, fBS2HkScaleSC_f;
extern float DAT_143804cc8, DAT_143804cf8, DAT_145b5b6d0;
template <class T> class NiPointer;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  explicit NiPointer(const ObjectHandle &h);
  void Set(T *value) {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
        h.value = 0;
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T> NiPointer<T>::NiPointer(const ObjectHandle &h) : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
extern bool Actor_GetMount(const Actor *, NiPointer<Actor> &);
extern bool PowerArmor_QActorInPowerArmor(const Actor &);
extern float Actor_GetHeight(const Actor *);
extern bool CameraCaster_KeepOutOfCharacter(Actor *, NiPoint3 &, float, float);
extern int AIProcess_GetFadeState(const AIProcess *);
extern void Actor_FadeIn(Actor *);
extern void Actor_FadeOut(Actor *);
extern Handle BSPointerHandleManagerInterface_CreateHandle(Actor *);
inline Handle GetActorHandle(Actor *a) {
  if (a && !(a->refCount & 0x3ff))
    return Handle();
  return BSPointerHandleManagerInterface_CreateHandle(a);
}
class PlayerCamera {
public:
  char cameraFields[0x28];
  void *currentState;
  char cameraBody[0x64 - 0x30];
  Handle hCameraTarget;
  char TempReturnStatesA[0xe0 - 0x68];
  void *CameraStatesA[13];
  char physics[0x160 - 0x148];
  Handle hSavedCollidedActor;
  char fovData[0x184 - 0x164];
  float fCurPlayerVisible;
  char positionData[0x1ac - 0x188];
  bool bSavedFadeOutCloseActors;
  void CollideAndFadeOutActor(NiPoint3 &, Actor *&, bool) throw();
};
extern PlayerCamera *DAT_1458ceb28;
// src: PC_PDB_2019 0x14124c5d0
void PlayerCamera::CollideAndFadeOutActor(NiPoint3 &arCollisionPoint,
                                          Actor *&arCollidedActorP,
                                          bool abFadeOutCloseActors) throw() {
  NiPointer<Actor> sptarget;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      static_cast<const Handle &>(hCameraTarget), sptarget);
  if (currentState && currentState == CameraStatesA[5])
    return;
  NiPointer<Actor> spplayerMount;
  Actor_GetMount(pPlayer_f, spplayerMount);
  if (arCollidedActorP && spplayerMount.ptr == arCollidedActorP)
    arCollidedActorP = 0;
  if (sptarget.ptr) {
    Actor *actor = sptarget.ptr->formType == 0x41 ? sptarget.ptr : 0;
    if (actor && actor->currentProcess) {
      bool occupied = actor->currentProcess->AIProcess_GetOccupiedFurniture().valid();
      if (occupied && actor->actorState.GetSitSleepState() != 3 &&
          actor->actorState.GetSitSleepState() != 7) {
        if (arCollidedActorP != pPlayer_f)
          fCurPlayerVisible = 1.0f;
      } else {
        float radius = occupied                       ? DAT_143804c68
                       : PowerArmor_QActorInPowerArmor(*sptarget.ptr) ? DAT_143804c50
                                                      : DAT_143804c80;
        radius *= fBS2HkScaleSC_f;
        float offset = DAT_143804cc8;
        bool hit = CameraCaster_KeepOutOfCharacter(sptarget.ptr, arCollisionPoint, radius,
                                 Actor_GetHeight(sptarget.ptr) - offset);
        if (hit || fCurPlayerVisible < DAT_143804cf8) {
          if (hit)
            fCurPlayerVisible = 0.0f;
          fCurPlayerVisible += DAT_145b5b6d0;
          if (!arCollidedActorP)
            arCollidedActorP = pPlayer_f;
        }
      }
    }
  }
  NiPointer<Actor> spOldCollidedActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hSavedCollidedActor, spOldCollidedActor);
  BGSScene *scene = pPlayer_f->GetScene();
  if (scene && DAT_1458ceb28->currentState &&
      DAT_1458ceb28->currentState == DAT_1458ceb28->CameraStatesA[12]) {
    NiPointer<TESObjectREFR> spspeak(scene->GetLastSpeaker());
    NiPointer<TESObjectREFR> sptarg(scene->GetLastTarget());
    if ((spspeak.ptr && spspeak.ptr == arCollidedActorP) ||
        (sptarg.ptr && sptarg.ptr == arCollidedActorP))
      arCollidedActorP = 0;
  }
  if (spOldCollidedActor.ptr != arCollidedActorP ||
      bSavedFadeOutCloseActors != abFadeOutCloseActors) {
    if (spOldCollidedActor.ptr && bSavedFadeOutCloseActors &&
        spOldCollidedActor.ptr->currentProcess &&
        AIProcess_GetFadeState(spOldCollidedActor.ptr->currentProcess) == 2)
      Actor_FadeIn(spOldCollidedActor.ptr);
    if (arCollidedActorP && arCollidedActorP->currentProcess &&
        AIProcess_GetFadeState(arCollidedActorP->currentProcess) == 0) {
      if (abFadeOutCloseActors)
        Actor_FadeOut(arCollidedActorP);
      hSavedCollidedActor = GetActorHandle(arCollidedActorP);
    } else if (abFadeOutCloseActors) {
      hSavedCollidedActor.value = BSUntypedPointerHandle_hNull;
    }
    bSavedFadeOutCloseActors = abFadeOutCloseActors;
  }
}
}   // namespace f4m_14124c5d0

// @f4 0x14124ca10
// PlayerCamera::GetBody   playercamera.cpp:1151
namespace f4m_14124ca20 {
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct Body {
    uint8_t data[0x90];
};

struct World {
    uint8_t pad00[0x20];
    Body* bodies;
    uint8_t pad28[0x668];
    hknpThreadSafetyCheck safetyCheck;
};

struct ReadGuard {
    ReadGuard(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
    ~ReadGuard() { check.releaseReadAccess(); }
    hknpThreadSafetyCheck& check;
};

struct Holder {
    uint8_t pad00[0x148];
    int32_t bodyIdx;
    uint8_t pad14c[0x0c];
    World* world;
};

extern "C" Body* PlayerCamera_GetBody(Holder* self) {
    World* w = self->world;
    if (w) {
        int32_t idx = self->bodyIdx;
        if (idx != 0x7fffffff) {
            ReadGuard guard(w->safetyCheck);
            return &w->bodies[idx];
        }
    }
    return 0;
}
}   // namespace f4m_14124ca20

// @f4 0x14124cff0
// PlayerCamera::UpdateCameraRigidBodyPos   playercamera.cpp:1199
#pragma push_macro("g_vectorfConstants")
namespace f4m_14124d000 {
#define g_vectorfConstants g_vectorfConstants_f


extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks; // thread is inside a physics step

class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess() throw();
  void releaseWriteAccess() throw();
  void acquireReadAccess() throw();
  void releaseReadAccess() throw();
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdTag> {
  hknpBodyId() {}
  explicit hknpBodyId(int v) : hkHandle(v) {}
};
class hknpWorld : public hkReferencedObject {
public:
  char bodyManager[0x690 - sizeof(hkReferencedObject)];
  hknpThreadSafetyCheck check;
};
struct hknpActivationBehavior {
  enum Enum { ACTIVATE = 1 };
};
class hknpBSWorld : public hknpWorld {
public:
  void setBodyTransform(hknpBodyId bodyId, const hkTransformf &transform,
                        hknpActivationBehavior::Enum activationBehavior) throw();
  void setBodyLinearVelocity(hknpBodyId bodyId,
                             const hkVector4f &linearVelocity) throw();
};
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *world;
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const *self) throw();
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self) throw();
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self) throw();

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) throw() : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->world : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  WorldLock(hknpBSWorld *p) throw() : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = p;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

class hknpShape : public hkReferencedObject {};
extern __m128 vBS2HkScaleSC_f, DirectX_g_XMMask3;
class TESObjectREFR;
class Actor;
extern unsigned BSUntypedPointerHandle_hNull;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(unsigned v = BSUntypedPointerHandle_hNull) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
  bool valid() const { return this->value != BSUntypedPointerHandle_hNull; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> Handle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();

  char formFields[0x12];
  unsigned char formType;
  char remainingForm[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  char actorData[0xd0 - sizeof(TESObjectREFR)];
  __m128 location;
};
template <class T> class NiPointer;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  void Set(T *value) throw() {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) throw() {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) throw() : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() throw() { etMemContextS = previous; }
};
class PlayerCamera {
public:
  char states[0x64];
  Handle hCameraTarget;
  char remainingStates[0x148 - 0x68];
  hknpBodyId CameraBodyId;
  hkRefPtr<hknpShape> spCameraShape;
  hkRefPtr<hknpBSWorld> spPhysicsWorld;
  void UpdateCameraRigidBodyPos() throw();
};

// src: PC_PDB_2019 0x14124d000
void PlayerCamera::UpdateCameraRigidBodyPos() throw() {
  NiPointer<Actor> sptarget;
  if (CameraBodyId.value() != 0x7fffffff &&
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          hCameraTarget, sptarget) &&
      sptarget.ptr && spPhysicsWorld.val()) {
    WorldLock lock(spPhysicsWorld.val());
    MemoryContext context(0x36);
    __m128 loc = sptarget.ptr->location;
    hkTransformf bodyTransf;
    bodyTransf.getRotation().setIdentity();
    hkVector4f position;
    position.m_quad = _mm_and_ps(_mm_mul_ps(loc, vBS2HkScaleSC_f), DirectX_g_XMMask3);
    bodyTransf.setTranslation(position);
    spPhysicsWorld.val()->setBodyTransform(CameraBodyId, bodyTransf,
                                           hknpActivationBehavior::ACTIVATE);
    spPhysicsWorld.val()->setBodyLinearVelocity(CameraBodyId,
                                                hkVector4f::getZero());
  }
}
}   // namespace f4m_14124d000
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14124d2e0
// PlayerCamera::SetCameraTarget   playercamera.cpp:1809
namespace f4m_14124d2f0 {
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void BSPointerHandleManagerInterface_CreateHandle(void* out);

extern "C" void PlayerCamera_SetCameraTarget(void* self, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    if ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x28) & 0x3FF) == 0) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x64) = BSUntypedPointerHandle_hNull;
        return;
    }
    uint32_t value;
    BSPointerHandleManagerInterface_CreateHandle(&value);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x64) = value;
}
}   // namespace f4m_14124d2f0

// @f4 0x14124d3a0
// PlayerCamera::UpdateTargetLooking   playercamera.cpp:1816
namespace f4m_14124d3b0 {
// The handle-reference base of a reference: a vtable (DeleteThis at slot 1) and the handle/reference count.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class Actor
{
public:
    static Actor* FromHandleRef(BSHandleRefObject* object)
    {
        return reinterpret_cast<Actor*>(reinterpret_cast<uint8_t*>(object) - 0x20);
    }

    void Actor_SetLooking(float pitch);  // SetLooking

    uint8_t formData[0x20];
    BSHandleRefObject handleRef;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// An owning reference pointer; the reference count lives in the handle-reference base.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                _InterlockedIncrement(&object->handleRef.refCount);
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->handleRef.DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// One slot of the global handle table: the age and in-use bits, and the object's handle-reference base.
struct HandleEntry
{
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer)
{
    const uint32_t value = handle.handle;
    if (value == 0) {
        pointer = 0;
        return false;
    }

    const uint32_t index = value & 0x1fffff;
    const HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
    pointer = entry.object ? T::FromHandleRef(entry.object) : 0;
    if ((entry.bits & 0x4000000) != 0 && (entry.bits & 0x3e00000) == (value & 0x3e00000) &&
        (static_cast<uint32_t>(pointer.m_pObject->handleRef.refCount) >> 11) == index) {
        return true;
    }
    pointer = 0;
    return false;
}

struct TESCameraState
{
    uint8_t stateData[0x80];
    bool hasCameraNode;

    float FirstPersonState_GetCameraPitchFromNode() const;  // FirstPersonState::GetCameraPitchFromNode
};

struct VATS
{
    float VATS_GetPlayerUpdateMult() const;  // GetPlayerUpdateMult
};

struct InterfaceFlags
{
    uint8_t data[0xe01];
    uint8_t menuFlags;
};

extern VATS* DAT_1458e2a30;
extern InterfaceFlags* pPlayer_f;
extern float DAT_145b5b6d0;
extern float DAT_143804d88;

float hkbBlendCurveUtils_evaluateBlendCurve(int curveType, float t);                 // hkbBlendCurveUtils::evaluateBlendCurve

class PlayerCamera
{
public:
    void* vtable;
    uint8_t cameraData[0x20];
    TESCameraState* currentState;
    uint8_t baseData[0x64 - 0x30];
    BSPointerHandle<Actor> hCameraTarget;
    uint8_t tempReturnStates[0xe0 - 0x68];
    TESCameraState* cameraStates[13];
    uint8_t physicsData[0x198 - 0x148];
    float fTimeInPitchZero;
    float fOriginalPitchToZero;
    uint32_t uiFurnitureCollisionGroup;
    bool bAllowAutoVanityMode;
    bool bBowZoomedIn;
    bool bFreeRotationReady;
    bool bCameraPosBuffered;
    bool bZeroOutPitch;

    void UpdateTargetLooking();
};

// src: PC_PDB_2019 0x14124d3b0
// Points the camera target's head at the first-person pitch, or eases the pitch back to zero.
void PlayerCamera::UpdateTargetLooking()
{
    NiPointer<Actor> spcameraTarget;
    bool found = BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, spcameraTarget);
    Actor* target = spcameraTarget.m_pObject;
    if (found) {
        TESCameraState* firstPerson = cameraStates[0];
        if (currentState && currentState == firstPerson && firstPerson->hasCameraNode) {
            if (!(pPlayer_f->menuFlags & 0x20))
                target->Actor_SetLooking(firstPerson->FirstPersonState_GetCameraPitchFromNode());
        } else if (bZeroOutPitch) {
            const float pitchZeroRate = DAT_145b5b6d0;
            fTimeInPitchZero += pitchZeroRate * DAT_1458e2a30->VATS_GetPlayerUpdateMult();
            float blend = 1.0f;
            if (fTimeInPitchZero >= DAT_143804d88) {
                bZeroOutPitch = false;
            } else {
                blend = hkbBlendCurveUtils_evaluateBlendCurve(0, fTimeInPitchZero / DAT_143804d88);
            }
            target->Actor_SetLooking((1.0f - blend) * fOriginalPitchToZero);
        }
    }
    if (target)
        target->handleRef.DecRefCount();
}
}   // namespace f4m_14124d3b0

// @f4 0x14124d5b0
// PlayerCamera::SetZeroOutPitch   playercamera.cpp:2112
namespace f4m_14124d5c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x64];
    unsigned char m64; // +0x64
    uint8_t pad65[0x133];
    int m198; // +0x198
    float m19c; // +0x19c
    uint8_t pad1a0[0x8];
    unsigned char m1a8; // +0x1a8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


unsigned char BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
float Actor_GetLooking(void*);

void PlayerCamera_SetZeroOutPitch(Object* apArg1, unsigned char apArg2)
{
    void* tmp;
    apArg1->m1a8 = apArg2;
    tmp = 0;
    if (apArg2 != 0)
    {
        unsigned char result = BSPointerHandleManagerInterface_GetSmartPointer(&apArg1->m64, &tmp);
        Object2* value4 = (Object2*)tmp;
        if (result != 0)
        {
            void* value2 = tmp;
            float result2 = Actor_GetLooking(tmp);
            apArg1->m198 = 0;
            apArg1->m19c = result2;
            value4 = (Object2*)value2;
        }
        if (value4 != 0)
        {
            Object3* sub = (Object3*)&value4->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
}
}   // namespace f4m_14124d5c0

// @f4 0x14124d640
// PlayerCamera::RestoreCollidedActorFade   playercamera.cpp:1140
namespace f4m_14124d650 {
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_2(void* self, void** out);
extern "C" void Actor_FadeIn(void* self);
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct Cls_14124d650 {
    uint8_t unk00[0x160];
    uint32_t unk160;
    uint8_t unk164[0x20];
    uint32_t unk184;
    uint8_t unk188[0x24];
    uint8_t unk1ac;
};

struct RefCounted_14124d650 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void PlayerCamera_RestoreCollidedActorFade(Cls_14124d650* self)
{
    void* result = nullptr;
    bool ok = BSPointerHandleManagerInterface_GetSmartPointer_2(&self->unk160, &result);
    void* ptr = result;
    if (ok) {
        if (self->unk1ac != 0) {
            Actor_FadeIn(ptr);
        }
        uint32_t v = BSUntypedPointerHandle_hNull;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->unk160 = v;
        self->unk184 = 0x3f800000U;
    }
    if (ptr != nullptr) {
        RefCounted_14124d650* rc = reinterpret_cast<RefCounted_14124d650*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_14124d650

// @f4 0x14124e5d0
// PlayerCamera::SetReferenceCollisionGroupToCamera   playercamera.cpp:2262
namespace f4m_14124e5e0 {
extern "C" void* bhkUtilFunctions_FindFirstCollisionObject(void* self);
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);
extern "C" uint32_t CameraCaster_GetCollisionGroup();
extern "C" void TaskQueueInterface_QueueHavokCollisionLayerGroupChange(void* a, void* b, uint32_t c, uint32_t d);
extern "C" void* TaskQueueInterface_pInstance;

extern "C" int PlayerCamera_SetReferenceCollisionGroupToCamera(void* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rsi = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
    uint32_t edi = 0;
    uint32_t ebx = 0xFFFFFFFFU;
    if (rsi != nullptr) {
        void* rax = bhkUtilFunctions_FindFirstCollisionObject(rsi);
        if (rax != nullptr) {
            uint32_t out;
            bhkNPCollisionObject_GetCollisionFilterInfo(rax, &out);
            ebx = out;
            edi = ebx & 0x7f;
            ebx >>= 0x10;
        }
        uint32_t eax = CameraCaster_GetCollisionGroup();
        TaskQueueInterface_QueueHavokCollisionLayerGroupChange(TaskQueueInterface_pInstance, rsi, edi, eax);
    }
    return static_cast<int>(ebx);
}
}   // namespace f4m_14124e5e0

// @f4 0x14124e650
// PlayerCamera::RestoreReferenceCollisionGroup   playercamera.cpp:2291
namespace f4m_14124e660 {
extern "C" void* bhkUtilFunctions_FindFirstCollisionObject(void* self);
extern "C" void* bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);
extern "C" void TaskQueueInterface_QueueHavokCollisionLayerGroupChange(void* a, void* b, uint32_t c, uint32_t d);
extern "C" void* TaskQueueInterface_pInstance;

struct Cls_14124e660 {
    void** vtable;
};

extern "C" void PlayerCamera_RestoreReferenceCollisionGroup(Cls_14124e660* self, uint32_t flags)
{
    void* rax = reinterpret_cast<void*(*)(Cls_14124e660*)>(self->vtable[0x8c])(self);
    void* rdi = rax;
    uint32_t ebx = 0;
    void* r = bhkUtilFunctions_FindFirstCollisionObject(rax);
    if (r != nullptr) {
        void* out;
        uint32_t* p = static_cast<uint32_t*>(bhkNPCollisionObject_GetCollisionFilterInfo(r, &out));
        ebx = *p & 0x7f;
    }
    TaskQueueInterface_QueueHavokCollisionLayerGroupChange(TaskQueueInterface_pInstance, rdi, ebx, flags);
}
}   // namespace f4m_14124e660

// @f4 0x14124e850
// PlayerCamera::PushState   playercamera.cpp:140
namespace f4m_14124e860 {
uint64_t BSTArray_Add(uint64_t, uint64_t);
uint64_t TESCamera_SetState(uint64_t, uint64_t);
uint64_t BSTArray_Add_2(uint64_t, uint64_t);

uint64_t PlayerCamera_PushState(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8) + 0xe0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value2 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x110);
        if (!(value2 != value3)) {
            const uint64_t callResult1 = BSTArray_Add_2((arg1 + 0x68), value1);
            return value1;
        }
        const uint64_t callResult1 = BSTArray_Add((arg1 + 0x68), arg1 + 0x28);
        const uint64_t callResult2 = TESCamera_SetState(arg1, value1);
        return value1;
    }
    const uint64_t callResult1 = BSTArray_Add((arg1 + 0x68), arg1 + 0x28);
    const uint64_t callResult2 = TESCamera_SetState(arg1, value1);
    return value1;
}
}   // namespace f4m_14124e860

// @f4 0x14124e8c0
// PlayerCamera::PushStateQuick   playercamera.cpp:157
namespace f4m_14124e8d0 {
class Counted_14124e8d0
{
public:
    virtual ~Counted_14124e8d0();
    uint32_t pad08;
    uint32_t pad0c;
    volatile long refCount;         // 0x10
};

struct Table_14124e8d0
{
    char pad00[0x78];
    Counted_14124e8d0* items[1];    // 0x78 (from the table at 0x68)

    void BSTArray_Add(Counted_14124e8d0** current);
};

struct Owner_14124e8d0
{
    char pad00[0x28];
    Counted_14124e8d0* current;     // 0x28
    char pad30[0x68 - 0x30];
    Table_14124e8d0 table;          // 0x68

    Counted_14124e8d0* PlayerCamera_PushStateQuick(uint32_t index);
};

Counted_14124e8d0* Owner_14124e8d0::PlayerCamera_PushStateQuick(uint32_t index)
{
    Counted_14124e8d0* item = table.items[index];
    Counted_14124e8d0** slot = &current;
    table.BSTArray_Add(slot);
    Counted_14124e8d0* old = *slot;
    if (item != old)
    {
        if (item)
            _InterlockedIncrement(&item->refCount);
        *slot = item;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return item;
}
}   // namespace f4m_14124e8d0

// @f4 0x14124e920
// PlayerCamera::PopState   playercamera.cpp:165
namespace f4m_14124e930 {
class Actor;
class NiNode;
class TESCameraState;
struct IdleInputEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;

// src: modding community
class TESCamera
{
public:
    virtual ~TESCamera();

private:
    float rotationX;
    float rotationY;
    NiPoint3 translation;
    float zoom;
    NiNode* cameraRoot;
    TESCameraState* currentState;
    bool enabled;
};

// src: RTTI; input time is a reasoned name
class BSInputEventReceiver
{
public:
    virtual ~BSInputEventReceiver();

private:
    uint32_t inputTime;
};

// src: modding community
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

private:
    bool inputEventHandlingEnabled;
};

// src: RTTI; reference count is inferred from intrusive release
struct BSIntrusiveRefCounted
{
    long refCount;
};

// src: PC_PDB_2019 layout
class TESCameraState : public BSInputEventUser, public BSIntrusiveRefCounted
{
private:
    TESCamera& rCamera;
    unsigned int uiID;
};

// src: PC_PDB_2019 type name
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

// src: PC_PDB_2019 type name; pointer access and destruction are inferred
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        RefCountPolicy::Release(pointer);
    }

    T* get() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI; capacity and local storage are inferred from buffer selection
template <size_t ByteCount>
class BSTSmallArrayHeapAllocator
{
public:
    void* data()
    {
        return local ? storage.buffer : storage.heap;
    }

private:
    uint32_t capacity : 31;
    uint32_t local : 1;

    union
    {
        uintptr_t buffer[ByteCount / sizeof(uintptr_t)];
        void* heap;
    } storage;
};

// src: PC_PDB_2019 type name; array operations are inferred from the stack pop
template <class T, size_t InlineCount>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<InlineCount * sizeof(T)>,
                      private BSTArrayBase
{
public:
    bool empty() const { return size == 0; }

    T& back() { return static_cast<T*>(this->data())[size - 1]; }

    void pop_back()
    {
        DestructItems(size - 1, 1);
        --size;
    }

private:
    // src: PC_PDB_2019 member name
    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data()) + index;
        for (uint32_t i = 0; i < count; ++i)
            items[i].~T();
    }
};

// src: PC_PDB_2019 base types
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Storage>
class BSTSingletonSDM {};

// src: PC_PDB_2019 member type; handle value is inferred from its representation
template <unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle
{
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle
{
    Handle handle;
};

// src: PC_PDB_2019 layout through CameraStatesA
class PlayerCamera : public TESCamera,
                     public BSInputEventReceiver,
                     public BSTEventSink<IdleInputEvent>,
                     public BSTEventSink<UserEventEnabledEvent>,
                     public BSTEventSink<OtherEventEnabledEvent>,
                     public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>
{
private:
    TESCameraState* PopState();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;
    BSTSmallArray<BSTSmartPointer<TESCameraState>, 13> TempReturnStatesA;
    BSTSmartPointer<TESCameraState> CameraStatesA[13];
};

// src: PC_PDB_2019 0x14124e930
TESCameraState* PlayerCamera::PopState()
{
    if (!TempReturnStatesA.empty())
    {
        TESCameraState* state = TempReturnStatesA.back().get();
        TempReturnStatesA.pop_back();
        return state;
    }

    return CameraStatesA[0].get();
}
}   // namespace f4m_14124e930

// @f4 0x14124fc30
// PlayerCamera::`scalar deleting destructor'
namespace f4m_14124fc40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PlayerCamera_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PlayerCamera_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PlayerCamera_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14124fc40

// @f4 0x142ac4530
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142ac4540 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac4540()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ac4540

// @f4 0x142ac45c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ac45d0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ac45d0

// @f4 0x142ac45d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac45e0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ac45e0

// @f4 0x142bef360
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bef370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bef370

// @f4 0x142bef370
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bef380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bef380
