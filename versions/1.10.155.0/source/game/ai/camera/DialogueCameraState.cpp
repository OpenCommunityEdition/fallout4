#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <string.h>
#include <stdlib.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140838f20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140838f30 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140838f30

// @f4 0x140838f70
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140838f80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140838f80

// @f4 0x140838fc0
// DialogueCameraState::DialogueCameraState   dialoguecamerastate.cpp:140
namespace f4m_140838fd0 {
extern uint8_t DAT_142d07af8;
extern uint8_t DAT_14374d370;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
uint8_t ThirdPersonState_ctor(uint8_t *, uint8_t *, uint32_t);

uint8_t * DialogueCameraState_ctor(uint8_t *self,uint8_t *a1,uint32_t a2)
{
    uint8_t DVar1;

    ThirdPersonState_ctor((uint8_t *)self,a1,a2);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142d07af8);
    *(uint64_t *)(self + 0x138) = 0;
    *(uint64_t *)(self + 0x140) = 0;
    *(uint64_t *)(self + 0x148) = 0;
    *(uint64_t *)(self + 0x170) = 0;
    *(uint64_t *)(self + 0x178) = 0;
    *(uint64_t *)(self + 0x180) = 0;
    *(uint64_t *)(self + 0x188) = 0;
    *(uint64_t *)(self + 400) = 0;
    *(uint64_t *)(self + 0x198) = 0;
    *(uint64_t *)(self + 0x1a0) = 0;
    *(uint64_t *)(self + 0x1a8) = 0;
    *(uint64_t *)(self + 0x1b0) = 0;
    *(uint64_t *)(self + 0x1b8) = 0;
    *(uint64_t *)(self + 0x1c0) = 0;
    *(uint64_t *)(self + 0x1c8) = 0;
    *(uint64_t *)(self + 0x1d0) = 0;
    *(uint32_t *)(self + 0x1d8) = 0;
    *(uint64_t *)(self + 0x1e0) = 0;
    *(uint64_t *)(self + 0x1ec) = 0;
    *(float *)(self + 500) = NiPoint3_ZERO;
    *(float *)(self + 0x1f8) = DAT_145c08da4;
    *(float *)(self + 0x1fc) = DAT_145c08da8;
    *(float *)(self + 0x200) = NiPoint3_ZERO;
    *(float *)(self + 0x204) = DAT_145c08da4;
    *(float *)(self + 0x208) = DAT_145c08da8;
    *(float *)(self + 0x20c) = NiPoint3_ZERO;
    *(float *)(self + 0x210) = DAT_145c08da4;
    *(float *)(self + 0x214) = DAT_145c08da8;
    self[0x218] = (uint8_t)0x0;
    DVar1 = DAT_14374d370;
    *(uint32_t *)(self + 0x21a) = 0x10000;
    self[0x219] = DVar1;
    return self;
}
}   // namespace f4m_140838fd0

// @f4 0x140839120
// DialogueCameraState::~DialogueCameraState   dialoguecamerastate.cpp:145
namespace f4m_140839130 {
// Vftables installed at each stage of the destructor chain.  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142d07af8[]; // DialogueCameraState
extern "C" const unsigned char DAT_142d07a38[]; // ThirdPersonState
extern "C" const unsigned char DAT_142c5fba8[]; // BSInputEventUser

// DialogueCameraState::ClearData, BSFixedString::~BSFixedString.  // src: PDB 1.10.155
extern "C" void DialogueCameraState_ClearData(void* self);
extern "C" void BSFixedString_dtor(void* self);

// Refcounted scene object: vftable at +0, refcount at +8, slot 1 deletes it.  // src: PDB 1.10.155
struct NiRefObject
{
    virtual void ReleaseRef();
    virtual void DeleteThis();
    volatile long m_uiRefCount; // +8
};

// TESObjectREFR: its handle-refcount subobject lives at +0x20.  // src: PDB 1.10.155
struct ObjectWithHandleRef
{
    char pad[0x20];
    NiRefObject handleRef;
};

struct BSFixedString // src: PDB 1.10.155
{
    const char* m_pString;
};

// Fields used by this destructor, at their real offsets.  // src: PDB 1.10.155
struct DialogueCameraState
{
    const unsigned char* __vftable;              // 0x000
    char pad008[0x0c8 - 0x008];
    BSFixedString AnimatedBoneName;              // 0x0c8
    char pad0d0[0x0e0 - 0x0d0];
    NiRefObject* spAnimatedBone;                 // 0x0e0
    char pad0e8[0x178 - 0x0e8];
    ObjectWithHandleRef* spDialoguePlayer;       // 0x178
    ObjectWithHandleRef* spDialogueTarget;       // 0x180
    ObjectWithHandleRef* spDialogueSpeaker;      // 0x188
    ObjectWithHandleRef* spDialogueListener;     // 0x190
    ObjectWithHandleRef* spDialoguePrimary;      // 0x198
    ObjectWithHandleRef* spDialogueEventCamRef;  // 0x1a0
    ObjectWithHandleRef* spDialogueEventCamTargetRef; // 0x1a8
    NiRefObject* spDialogueMidLookAt;            // 0x1b0
    NiRefObject* spDialogueMidGround;            // 0x1b8
};

// DialogueCameraState::~DialogueCameraState  // src: PDB 1.10.155
void DialogueCameraState_dtor(DialogueCameraState* self)
{
    self->__vftable = DAT_142d07af8;
    DialogueCameraState_ClearData(self);

    NiRefObject* midGround = self->spDialogueMidGround;
    if (midGround != nullptr)
    {
        long remaining = _InterlockedDecrement(&midGround->m_uiRefCount);
        if (remaining == 0)
            midGround->DeleteThis();
    }

    NiRefObject* midLookAt = self->spDialogueMidLookAt;
    if (midLookAt != nullptr)
    {
        long remaining = _InterlockedDecrement(&midLookAt->m_uiRefCount);
        if (remaining == 0)
            midLookAt->DeleteThis();
    }

    ObjectWithHandleRef* eventCamTarget = self->spDialogueEventCamTargetRef;
    if (eventCamTarget != nullptr)
    {
        NiRefObject* handle = &eventCamTarget->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* eventCam = self->spDialogueEventCamRef;
    if (eventCam != nullptr)
    {
        NiRefObject* handle = &eventCam->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* primary = self->spDialoguePrimary;
    if (primary != nullptr)
    {
        NiRefObject* handle = &primary->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* listener = self->spDialogueListener;
    if (listener != nullptr)
    {
        NiRefObject* handle = &listener->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* speaker = self->spDialogueSpeaker;
    if (speaker != nullptr)
    {
        NiRefObject* handle = &speaker->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* target = self->spDialogueTarget;
    if (target != nullptr)
    {
        NiRefObject* handle = &target->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* player = self->spDialoguePlayer;
    if (player != nullptr)
    {
        NiRefObject* handle = &player->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    NiRefObject* animatedBone = self->spAnimatedBone;
    self->__vftable = DAT_142d07a38;
    if (animatedBone != nullptr)
    {
        long remaining = _InterlockedDecrement(&animatedBone->m_uiRefCount);
        if (remaining == 0)
            animatedBone->DeleteThis();
    }

    BSFixedString_dtor(&self->AnimatedBoneName);
    self->__vftable = DAT_142c5fba8;
}
}   // namespace f4m_140839130

// @f4 0x1408392d0
// DialogueCameraState::Begin   dialoguecamerastate.cpp:151
namespace f4m_1408392e0 {
struct NiPoint2 {
    float x, y;
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x20 - 8];
};
class Actor : public TESObjectREFR {
public:
    const NiPoint3& GetLocationOnActor() const;
};
class NiNode;

template<class T>
class NiPointer {
public:
    T* ptr;
    NiPointer& operator=(T* p) {
        T* old = ptr;
        if (old != p) {
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

class ImageSpaceModifierInstance {
public:
    static void Stop(ImageSpaceModifierInstance* apInstance);
};
class ImageSpaceModifierInstanceForm;
class BGSCameraShot;
template<class T> class BSSimpleList;
class BGSCameraPath;
class HUDModeType;
namespace HUDMode {
const HUDModeType& QDialogueCameraMode();
}
extern void SendHUDMessage_PushHudMode(const HUDModeType& arHUDMode);
extern void BGSCameraShot_ResetContext();
namespace DialogueMenuUtils {
void SetInDialogueCameraMode(bool aFlag);
}

class BSInputEnableLayer {
public:
    unsigned uiLayerID;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefMan>
class BSTSmartPointer {
public:
    T* ptr;
};
typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> InputLayerPtr;
class BSInputEnableManager;
extern bool BSInputEnableManager_GetLayerFromIDAlways(BSInputEnableManager* self, unsigned auiLayerID, InputLayerPtr& arpNewLayer);
extern bool BSInputEnableManager_AllocateNewLayer(BSInputEnableManager* self, InputLayerPtr& arpNewLayer, const char* asDebugName);
extern void BSInputEnableManager_EnableUserEvent(BSInputEnableManager* self, unsigned auiLayer, unsigned auiUserEventFlags, bool abEnable, int aeSenderID);
extern BSInputEnableManager* DAT_1458d0780;
extern InputLayerPtr DAT_145a59198;
extern unsigned DAT_14374d160;

struct PlayerCamera {
    char pad[0x1a9];
    bool bUnk1a9;
};
extern PlayerCamera* DAT_1458ceb28;
extern Actor* pPlayer;
extern NiPoint2 NiPoint2_ZERO;

class ThirdPersonState {
public:
    virtual ~ThirdPersonState();
    char pad08[0xc0 - 8];
    NiPoint2 freeRotation;
    char padc8[0x138 - 0xc8];
};

class DialogueCameraState : public ThirdPersonState {
public:
    virtual void Begin();
    float fCameraTimer;
    float fCameraMinTimer;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    BGSCameraShot* pLastCameraA[4];
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    NiPointer<Actor> spDialoguePlayer;
    NiPointer<TESObjectREFR> spDialogueTarget;
    NiPointer<TESObjectREFR> spDialogueSpeaker;
    NiPointer<TESObjectREFR> spDialogueListener;
    NiPointer<TESObjectREFR> spDialoguePrimary;
    NiPointer<TESObjectREFR> spDialogueEventCamRef;
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;
    NiPointer<NiNode> spDialogueMidLookAt;
    NiPointer<NiNode> spDialogueMidGround;
    float fPlaybackTimer;
    float fNextSceneTimer;
    BGSCameraPath* pCameraPath;
    int eDialogueCameraAction;
    int eDialogueNewCameraAction;
    float fDialoguePathMaxTime;
    BGSCameraPath* pForceCameraPath;
    int eCameraZoom;
    unsigned uiShootActionsAvailable;
    unsigned uiShootActionsPlayed;
    NiPoint3 CamRotation;
    NiPoint3 CamTranslation;
    NiPoint3 PlayerStartingPos;
    bool bPlayerControlsReenabled;
    bool bPlayOpening;
    bool bChangedSpeakerAndListener;
    bool bEnteredFrom1stP;
    bool bAllow1stP;
    bool bPlayingEventCam;
};

// src: PC_PDB_2019 0x1408392e0
void DialogueCameraState::Begin() {
    spDialoguePlayer = pPlayer;
    spDialogueEventCamRef = 0;
    spDialogueEventCamTargetRef = 0;
    fPlaybackTimer = 0.0f;
    fDialoguePathMaxTime = 0.0f;
    if (pImagespaceMod) {
        ImageSpaceModifierInstance::Stop((ImageSpaceModifierInstance*)pImagespaceMod);
        pImagespaceMod = 0;
    }
    DAT_1458ceb28->bUnk1a9 = false;
    PlayerStartingPos = pPlayer->GetLocationOnActor();
    freeRotation = NiPoint2_ZERO;
    BGSCameraShot_ResetContext();
    if (!bPlayOpening) {
        eDialogueCameraAction = 1;
        eDialogueNewCameraAction = 1;
    }
    memset(pLastCameraA, 0, sizeof(pLastCameraA));
    SendHUDMessage_PushHudMode(HUDMode::QDialogueCameraMode());
    DialogueMenuUtils::SetInDialogueCameraMode(true);
    if (DAT_14374d160 != 0x7fffffff)
        BSInputEnableManager_GetLayerFromIDAlways(DAT_1458d0780, DAT_14374d160, DAT_145a59198);
    else
        BSInputEnableManager_AllocateNewLayer(DAT_1458d0780, DAT_145a59198, "DialogueCamera Input Layer");
    if (DAT_145a59198.ptr) {
        DAT_14374d160 = DAT_145a59198.ptr->uiLayerID;
        BSInputEnableManager_EnableUserEvent(DAT_1458d0780, DAT_145a59198.ptr->uiLayerID, 0xd40, false, 2);
    }
}
}   // namespace f4m_1408392e0

// @f4 0x1408394c0
// DialogueCameraState::End   dialoguecamerastate.cpp:205
namespace f4m_1408394d0 {
void  DialogueMenuUtils_SetInDialogueCameraMode(void* unused);
void* HUDMode_QDialogueCameraMode();
void  SendHUDMessage_PopHudMode(void* camera);
void  BSIdleInputWatcher_ResetInputTime(void* menu);

extern void* DAT_145a59238;  // the dialogue menu
extern bool  DAT_145a59161;  // whether the HUD may show

// src: reasoned
struct Settings_1408394d0
{
    uint8_t           unk000[0x360];
    uint32_t flags; // 0x360
    bool IsHidden() const { return (flags >> 1) & 1; }
};

extern Settings_1408394d0* pSaveLoadGame;

// src: RTTI
class DialogueCameraState
{
public:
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
    virtual void DialogueCameraState_End(); // slot 10
};

// Virtual slot 10: resets the dialogue camera, updates the menu and re-enables the HUD unless flag bit 1 is set.
void DialogueCameraState::DialogueCameraState_End()
{
    DialogueMenuUtils_SetInDialogueCameraMode(NULL);
    SendHUDMessage_PopHudMode(HUDMode_QDialogueCameraMode());
    BSIdleInputWatcher_ResetInputTime(DAT_145a59238);
    if (!pSaveLoadGame->IsHidden())
    {
        DAT_145a59161 = true;
    }
}
}   // namespace f4m_1408394d0

// @f4 0x14083a6f0
// DialogueCameraState::ShouldHandleEvent   dialoguecamerastate.cpp:1187
namespace f4m_14083a700 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    void* m0; // +0x0
};

extern int DAT_145a591c8;
extern int DAT_145a591d8;
extern void* DAT_145a591c0;
extern void* DAT_145a591d0;
Object6* UserEvents_QLook(void*);
Object5* UserEvents_QMove(void*);
Object3* UserEvents_QStrafeLeft(void*);
Object4* UserEvents_QStrafeRight(void*);
Object7* UserEvents_QTogglePOV(void*);
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QBack_2_destroy_BackStr();
void QForward_2_destroy_ForwardStr();

bool DialogueCameraState_ShouldHandleEvent(void* apArg1, Object* apArg2)
{
    if ((DAT_145a591d8 & 1) == 0)
    {
        DAT_145a591d8 = DAT_145a591d8 | 1;
        BSFixedString_ctor(&DAT_145a591d0, "Forward");
        atexit_f(QForward_2_destroy_ForwardStr);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)DAT_145a591d0)
    {
        if ((DAT_145a591c8 & 1) == 0)
        {
            DAT_145a591c8 = DAT_145a591c8 | 1;
            BSFixedString_ctor(&DAT_145a591c0, "Back");
            atexit_f(QBack_2_destroy_BackStr);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)DAT_145a591c0)
        {
            Object3* result7 = (Object3*)UserEvents_QStrafeLeft(DAT_145a591c0);
            Object2* result8 = (Object2*)apArg2->vf2();
            Object7* value20 = (Object7*)result7;
            if ((void*)result8->m0 != (void*)result7->m0)
            {
                Object4* result9 = (Object4*)UserEvents_QStrafeRight(result7->m0);
                Object2* result10 = (Object2*)apArg2->vf2();
                Object7* value19 = (Object7*)result9;
                if ((void*)result10->m0 != (void*)result9->m0)
                {
                    Object5* result11 = (Object5*)UserEvents_QMove(result9->m0);
                    Object2* result12 = (Object2*)apArg2->vf2();
                    Object7* value18 = (Object7*)result11;
                    if ((void*)result12->m0 != (void*)result11->m0)
                    {
                        Object6* result13 = (Object6*)UserEvents_QLook(result11->m0);
                        Object2* result14 = (Object2*)apArg2->vf2();
                        Object7* value17 = (Object7*)result13;
                        if ((void*)result14->m0 != (void*)result13->m0)
                        {
                            Object7* result15 = (Object7*)UserEvents_QTogglePOV(result13->m0);
                            Object2* result16 = (Object2*)apArg2->vf2();
                            if ((void*)result16->m0 != (void*)result15->m0)
                            {
                                return false;
                            }
                            value17 = result15;
                        }
                        value18 = value17;
                    }
                    value19 = value18;
                }
                value20 = value19;
            }
        }
    }
    return true;
}
}   // namespace f4m_14083a700

// @f4 0x14083abb0
// DialogueCameraState::HandleEvent   dialoguecamerastate.cpp:1275
namespace f4m_14083abc0 {
struct DialogueCameraInput_14083abc0 {
    char unknown[0x38];
    int horizontal;
    int vertical;
};

struct DialogueCameraManager_14083abc0;

extern float DAT_14374d250;
extern DialogueCameraManager_14083abc0* pPlayer;
void PlayerCharacter_StopDialogueCamera(DialogueCameraManager_14083abc0* camera, bool enabled, bool forced);

struct DialogueCameraState {
    char unknown[0x218];
    bool acceptInput;

    void DialogueCameraState_HandleEvent(const DialogueCameraInput_14083abc0* input);
    void DialogueCameraState_UpdatePlayerInput();
};

void DialogueCameraState::DialogueCameraState_HandleEvent(const DialogueCameraInput_14083abc0* input)
{
    if (input && acceptInput) {
        const float threshold = DAT_14374d250;
        if (static_cast<float>(abs(input->horizontal)) > threshold ||
            static_cast<float>(abs(input->vertical)) > threshold) {
            PlayerCharacter_StopDialogueCamera(pPlayer, true, false);
        } else {
            DialogueCameraState_UpdatePlayerInput();
        }
    }
}
}   // namespace f4m_14083abc0

// @f4 0x14083b030
// DialogueCameraState::GetTranslation   dialoguecamerastate.cpp:1076
namespace f4m_14083b040 {
// src: reasoned name. An object with a position at +0x200.
class PositionedObject {
public:
    void DialogueCameraState_GetTranslation(NiPoint3* out) const;

    char unk000[0x200];
    NiPoint3 position;  // 200
};

// Copies the position out.
void PositionedObject::DialogueCameraState_GetTranslation(NiPoint3* out) const
{
    *out = position;
}
}   // namespace f4m_14083b040

// @f4 0x14083b060
// DialogueCameraState::SetCameraRotation   dialoguecamerastate.cpp:1085
namespace f4m_14083b070 {
// src: reasoned name. The fields this function touches.
struct Record_14083b070 {
    char unk0[0x1f4];
    float x;  // 1f4
    float y;  // 1f8
    float z;  // 1fc
};

// src: reasoned name. Stores the three floats at +0x1f4.
void DialogueCameraState_SetCameraRotation(Record_14083b070* record, float x, float y, float z)
{
    record->x = x;
    record->y = y;
    record->z = z;
}
}   // namespace f4m_14083b070

// @f4 0x14083b080
// DialogueCameraState::SetCameraTranslation   dialoguecamerastate.cpp:1092
namespace f4m_14083b090 {
// src: reasoned name. An object whose position at +0x200 is set from a point.
class PositionedTarget {
public:
    void DialogueCameraState_SetCameraTranslation(const NiPoint3& point);

    char unk000[0x200];
    NiPoint3 position;  // 200
};

// Sets the position.
void PositionedTarget::DialogueCameraState_SetCameraTranslation(const NiPoint3& point)
{
    position = point;
}
}   // namespace f4m_14083b090

// @f4 0x14083b0b0
// DialogueCameraState::SetCameraTarget   dialoguecamerastate.cpp:1099
namespace f4m_14083b0c0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. An object holding a reference at +0x180.
struct ReferenceHolder180 {
    char unk000[0x180];
    HandleTargetReference* reference;  // 180
};

// src: reasoned name (an NiPointer<TESObjectREFR> assignment, written out). Takes a reference to the new object,
// stores it and drops the old one's reference.
void DialogueCameraState_SetCameraTarget(ReferenceHolder180* holder, HandleTargetReference* const* source)
{
    HandleTargetReference* object = *source;
    HandleTargetReference* old = holder->reference;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->handleRef.handleRefCount);
        }
        holder->reference = object;
        if (old) {
            HandleRefObject* ref = &old->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_14083b0c0

// @f4 0x14083b100
// DialogueCameraState::SetPlayOpening   dialoguecamerastate.cpp:1129
namespace f4m_14083b110 {
// src: reasoned name. The fields this function touches.
struct Record_14083b110 {
    char unk0[0x219];
    bool flag;  // 219
};

extern bool DAT_14374d370;  // whether the flag may change

// src: reasoned name. Stores the flag at +0x219 while DAT_14374d370 allows it.
void DialogueCameraState_SetPlayOpening(Record_14083b110* record, bool flag)
{
    if (DAT_14374d370) {
        record->flag = flag;
    }
}
}   // namespace f4m_14083b110

// @f4 0x14083b120
// DialogueCameraState::SetEnteredFrom1stP   dialoguecamerastate.cpp:1137
namespace f4m_14083b130 {
// src: reasoned name. An object with a uint8_t field at +0x21b.
struct FieldHolder_u8_21b {
    char unk00[0x21b];
    uint8_t field;  // 21b
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void DialogueCameraState_SetEnteredFrom1stP(FieldHolder_u8_21b* holder, uint8_t value)
{
    holder->field = value;
}
}   // namespace f4m_14083b130

// @f4 0x14083b130
// DialogueCameraState::SetAllow1stP   dialoguecamerastate.cpp:1144
namespace f4m_14083b140 {
// src: reasoned name. An object with a uint8_t field at +0x21c.
struct FieldHolder_u8_21c {
    char unk00[0x21c];
    uint8_t field;  // 21c
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void DialogueCameraState_SetAllow1stP(FieldHolder_u8_21c* holder, uint8_t value)
{
    holder->field = value;
}
}   // namespace f4m_14083b140

// @f4 0x14083b140
// DialogueCameraState::PlayEventCamera   dialoguecamerastate.cpp:1153
namespace f4m_14083b150 {
class BGSScene;

class BGSCameraShot
{
public:
    char pad00[0x60];
    int eCameraAction;          // 0x60
};

class TESObjectREFR;

class DialogueManager
{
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
    virtual BGSScene* GetCurrentScene();    // 0x2e0

    char pad08[0xd70 - 8];
    BGSScene* pDefaultScene;    // 0xd70
};

extern DialogueManager* pPlayer;

class DialogueCameraState
{
public:
    void PlayEventCamera(BSSimpleList<BGSCameraShot*>* apCameraList, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef);
    void PlayEventCamera(BGSCameraShot* apCameraShot, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef);
    char pad00[0x1d4];
    int eDialogueNewCameraAction;   // 0x1d4

protected:
    void UpdateActorsAndAction(BGSScene* apScene);
};

// src: PC_PDB_2019 0x14083b150
void DialogueCameraState::PlayEventCamera(BSSimpleList<BGSCameraShot*>* apCameraList, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef)
{
    DialogueManager* pManager = pPlayer;
    BGSScene* pScene = pManager->GetCurrentScene() ? pManager->GetCurrentScene() : pManager->pDefaultScene;
    if (pScene)
    {
        UpdateActorsAndAction(pScene);
        for (BSSimpleList<BGSCameraShot*>* node = apCameraList; node; node = node->m_pkNext)
        {
            if (node->m_item->eCameraAction == eDialogueNewCameraAction)
            {
                PlayEventCamera(node->m_item, apLocationRef, apTargetRef);
                break;
            }
        }
    }
}
}   // namespace f4m_14083b150

// @f4 0x14083b200
// DialogueCameraState::PlayEventCamera   dialoguecamerastate.cpp:1174
namespace f4m_14083b210 {
// src: PC_PDB_2019 0x14083b210
// The dialogue camera state starts playing an event camera: it takes the shot,
// remembers the location and target references it plays at, and resets the
// per-shot state.

// Private stand-ins until include/ has these types (Q5).
class TESForm
{
public:
    virtual void Unused00();
    virtual void Unused08();

    uint8_t aucUnk10[0x18];     // 0x10
};

// The engine's reference-counted base for references.
class BSHandleRefObject
{
public:
    virtual void Unused00();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;      // 0x08
};

// A counted pointer to a reference.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* pPrevious = m_pObject;
        if (pPrevious != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class TESModel
{
public:
    uint8_t aucUnk00[0x30];
};

class TESImageSpaceModifiableForm
{
public:
    uint8_t aucUnk00[0x10];
};

class BGSCameraShot : public TESForm, public TESModel, public TESImageSpaceModifiableForm
{
public:
    // The per-shot tuning data the shot carries.
    struct CAMERA_SHOT_DATA
    {
        int iCameraAction;      // 0x00
    };

    void FreeCamera();

    CAMERA_SHOT_DATA Data;      // 0x60
};

class ImageSpaceModifierInstanceForm;
class Actor;
class NiNode;
class BGSCameraPath;

class ThirdPersonState
{
public:
    uint8_t aucUnk00[0x138];
};

// src: PC_PDB_2019 (DialogueCameraState)
class DialogueCameraState : public ThirdPersonState
{
public:
    void PlayEventCamera(BGSCameraShot* apCamera, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef);

    float fCameraTimer;                                         // 0x138
    float fCameraMinTimer;                                      // 0x13C
    BSSimpleList<BGSCameraShot*>* pCameraList;                  // 0x140
    BGSCameraShot* pCamera;                                     // 0x148
    BGSCameraShot* pLastCameraA[4];                             // 0x150
    ImageSpaceModifierInstanceForm* pImagespaceMod;             // 0x170
    NiPointer<Actor> spDialoguePlayer;                          // 0x178
    NiPointer<TESObjectREFR> spDialogueTarget;                  // 0x180
    NiPointer<TESObjectREFR> spDialogueSpeaker;                 // 0x188
    NiPointer<TESObjectREFR> spDialogueListener;                // 0x190
    NiPointer<TESObjectREFR> spDialoguePrimary;                 // 0x198
    NiPointer<TESObjectREFR> spDialogueEventCamRef;             // 0x1A0
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;       // 0x1A8
    NiPointer<NiNode> spDialogueMidLookAt;                      // 0x1B0
    NiPointer<NiNode> spDialogueMidGround;                      // 0x1B8
    float fPlaybackTimer;                                       // 0x1C0
    float fNextSceneTimer;                                      // 0x1C4
    BGSCameraPath* pCameraPath;                                 // 0x1C8
    int eDialogueCameraAction;                                  // 0x1D0
    int eDialogueNewCameraAction;                               // 0x1D4
    float fDialoguePathMaxTime;                                 // 0x1D8
    BGSCameraPath* pForceCameraPath;                            // 0x1E0
    int eCameraZoom;                                            // 0x1E8
    unsigned int uiShootActionsAvailable;                       // 0x1EC
    unsigned int uiShootActionsPlayed;                          // 0x1F0
    NiPoint3 CamRotation;                                       // 0x1F4
    NiPoint3 CamTranslation;                                    // 0x200
    NiPoint3 PlayerStartingPos;                                 // 0x20C
    bool bPlayerControlsReenabled;                              // 0x218
    bool bPlayOpening;                                          // 0x219
    bool bChangedSpeakerAndListener;                            // 0x21A
    bool bEnteredFrom1stP;                                      // 0x21B
    bool bAllow1stP;                                            // 0x21C
    bool bPlayingEventCam;                                      // 0x21D
};

void DialogueCameraState::PlayEventCamera(BGSCameraShot* apCamera, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef)
{
    spDialogueEventCamRef = apLocationRef;
    spDialogueEventCamTargetRef = apTargetRef;

    if (pCamera)
        pCamera->FreeCamera();

    pCamera = apCamera;
    fCameraTimer = 0.0f;
    fCameraMinTimer = 0.0f;
    pCameraPath = NULL;
    pCameraList = NULL;

    eDialogueCameraAction = eDialogueNewCameraAction = apCamera->Data.iCameraAction;
    bChangedSpeakerAndListener = false;
}
}   // namespace f4m_14083b210

// @f4 0x14083b300
// DialogueCameraState::CheckClearData   dialoguecamerastate.cpp:964
namespace f4m_14083b310 {
extern unsigned char DAT_145a59161;
void DialogueCameraState_ClearData();

void DialogueCameraState_CheckClearData()
{
    if (DAT_145a59161 != 0)
    {
        DialogueCameraState_ClearData();
        DAT_145a59161 = 0;
    }
}
}   // namespace f4m_14083b310

// @f4 0x14083b330
// DialogueCameraState::ForceBackToLastSpeaker   dialoguecamerastate.cpp:1598
namespace f4m_14083b340 {
struct ParentedRecord_14058cb40;
char* ParentedRecord_GetRootBlock_14058cb40(ParentedRecord_14058cb40* record) throw();

struct ParentedRecord_14058cb40
{
    char pad00[0xa8];
    void* table;        // 0xa8
};

int TESQuest_GetFormIDAliasID(void* table, uint32_t key) throw();
void BGSScene_SetLastSpeakerID(ParentedRecord_14058cb40* record, uint32_t index) throw();

class Manager_14083b340
{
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
    virtual ParentedRecord_14058cb40* GetCurrent();

    char pad08[0xd70 - 0x08];
    ParentedRecord_14058cb40* fallback;     // 0xd70
};

void BGSScene_SetLastTarget(ParentedRecord_14058cb40* record, Manager_14083b340* manager) throw();

extern Manager_14083b340* pPlayer;

struct Target_14083b340
{
    char pad000[0x13c];
    uint32_t value;         // 0x13c
    char pad140[0x21a - 0x140];
    uint8_t dirty;          // 0x21a
};


void DialogueCameraState_ForceBackToLastSpeaker(Target_14083b340* self, uint32_t key) throw()
{
    Manager_14083b340* manager = pPlayer;
    ParentedRecord_14058cb40* record;
    if (manager->GetCurrent())
        record = manager->GetCurrent();
    else
        record = manager->fallback;
    if (record) {
        uint32_t id = (uint32_t)-1;
        if (key)
            id = TESQuest_GetFormIDAliasID(record->table, key);
        if (id == (uint32_t)-1)
            BGSScene_SetLastSpeakerID(record, **(uint32_t**)ParentedRecord_GetRootBlock_14058cb40(record));
        else
            BGSScene_SetLastSpeakerID(record, id);
        BGSScene_SetLastTarget(record, pPlayer);
    }
    self->value = 0;
    self->dirty = 1;
}
}   // namespace f4m_14083b340

// @f4 0x14083b3e0
// DialogueCameraState::SaveGame   dialoguecamerastate.cpp:1629
namespace f4m_14083b3f0 {
// Forward declarations (not in shared headers yet, flagged Q5)
struct BGSSaveGameBuffer;
struct ThirdPersonState;

// Callees
void ThirdPersonState_SaveGame(ThirdPersonState *pState, BGSSaveGameBuffer *pBuffer);  // ThirdPersonState::SaveGame
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *pBuffer, unsigned int newPosition);   // BGSSaveGameBuffer::ExpandBuffer

// Globals
extern unsigned int DAT_14374d160;  // anonymous namespace::iInputLayerID

// BGSSaveGameBuffer layout (offsets from disassembly)
struct BGSSaveGameBuffer {
    char pad_0[8];              // +0x00
    void *pBuffer;              // +0x08
    unsigned int iBufferSize;   // +0x10
    unsigned int iBufferPosition; // +0x14
};

// DialogueCameraState::SaveGame  // src: PDB 1.10.155
void __fastcall DialogueCameraState_SaveGame(void *pDialogueCameraState, BGSSaveGameBuffer *pBuffer)
{
    ThirdPersonState_SaveGame((ThirdPersonState *)pDialogueCameraState, pBuffer);

    unsigned int iInputLayerID = DAT_14374d160;
    unsigned int newPosition = pBuffer->iBufferPosition + 4;

    if (newPosition > pBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(pBuffer, newPosition);
    }

    ((unsigned int *)((char *)pBuffer->pBuffer + pBuffer->iBufferPosition))[0] = iInputLayerID;
    pBuffer->iBufferPosition = newPosition;
}
}   // namespace f4m_14083b3f0

// @f4 0x14083b440
// DialogueCameraState::LoadGame   dialoguecamerastate.cpp:1637
namespace f4m_14083b450 {
extern "C" void ThirdPersonState_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* a, uint32_t b, uint32_t c);
extern "C" char DAT_14374d160;

struct Cls_14083b450 {
    void* vtable;
};

extern "C" void DialogueCameraState_LoadGame(Cls_14083b450* self, Cls_14083b450* arg)
{
    ThirdPersonState_LoadGame(self);
    void** vtbl = *reinterpret_cast<void***>(arg);
    typedef uint8_t (*Fn)(void*);
    uint8_t result = reinterpret_cast<Fn>(vtbl[1])(arg);
    if (result >= 0x26) {
        BGSLoadGameBuffer_LoadDataEndian(arg, &DAT_14374d160, 4, 4);
    }
}
}   // namespace f4m_14083b450

// @f4 0x14083b490
// DialogueCameraState::Revert   dialoguecamerastate.cpp:1646
namespace f4m_14083b4a0 {
// src: reasoned name. An object torn down in two steps.
class TwoStepObject {
public:
    void ThirdPersonState_Revert();  // first step
    void DialogueCameraState_ClearData();  // second step
    void DialogueCameraState_Revert();
};

// Runs both steps.
void TwoStepObject::DialogueCameraState_Revert()
{
    ThirdPersonState_Revert();
    DialogueCameraState_ClearData();
}
}   // namespace f4m_14083b4a0

// @f4 0x14083b4c0
// DialogueCameraState::SetCameraLocationAndTarget   dialoguecamerastate.cpp:1309
namespace f4m_14083b4d0 {
class NiAVObject;
class BSFixedString;
class TESObjectREFR;
class Actor;
struct ReferenceMethods {
  void *referenceMethods[139];
  NiAVObject *(*get3D)(TESObjectREFR *, bool);
};
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char formState[0x12];
  unsigned char formType;
  Actor *asActor() {
    return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0;
  }
};
enum BodyPart { Torso, Head1, Eye, LookAt, FlyGrab, Head2 };
extern NiAVObject *ActorUtils_GetBodyPart3D(const Actor &arActor, const BodyPart &arePart,
                                 bool abCheckFirst, bool abTarget);
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *apScene,
                                 const BSFixedString &aName,
                                 bool bTestScenegraph, bool abDefer);
extern BSFixedString FixedStrings_strLookAtNode;
class BGSCameraShot {
public:
  char shotForm[0x64];
  int locationMode, targetMode;
};
extern void BGSCameraShot_SetCameraLocation(BGSCameraShot *, NiAVObject *);
extern void BGSCameraShot_SetCameraLocationRef(BGSCameraShot *, TESObjectREFR *);
extern void BGSCameraShot_SetCameraTarget(BGSCameraShot *, NiAVObject *);
extern void BGSCameraShot_SetCameraTargetRef(BGSCameraShot *, TESObjectREFR *);
class DialogueCameraState {
protected:
  void SetCameraLocationAndTarget(BGSCameraShot *, TESObjectREFR *,
                                  TESObjectREFR *);
};
// src: PC_PDB_2019 0x14083b4d0
void DialogueCameraState::SetCameraLocationAndTarget(
    BGSCameraShot *apCamera, TESObjectREFR *apLocationRef,
    TESObjectREFR *apTargetRef) {
  NiAVObject *location =
      apLocationRef ? apLocationRef->methods->get3D(apLocationRef, false) : 0;
  NiAVObject *locationTorso = 0, *locationHead = 0;
  if (location && apLocationRef) {
    Actor *actor = apLocationRef->asActor();
    if (actor) {
      locationTorso = ActorUtils_GetBodyPart3D(*actor, Torso, false, true);
      locationHead = ActorUtils_GetBodyPart3D(*actor, Head1, false, true);
    }
  }
  NiAVObject *target =
      apTargetRef ? apTargetRef->methods->get3D(apTargetRef, false) : 0;
  NiAVObject *targetTorso = 0, *targetHead = 0;
  if (target) {
    Actor *actor = apTargetRef ? apTargetRef->asActor() : 0;
    if (actor) {
      targetTorso = ActorUtils_GetBodyPart3D(*actor, Torso, false, true);
      targetHead = ActorUtils_GetBodyPart3D(*actor, Head1, false, true);
      if (!targetHead)
        targetHead = ActorUtils_GetBodyPart3D(*actor, Eye, false, true);
      if (!targetHead)
        targetHead = ActorUtils_GetBodyPart3D(*actor, Head2, false, true);
      if (!targetHead)
        targetHead = ActorUtils_GetBodyPart3D(*actor, LookAt, false, true);
      if (!targetHead)
        targetHead = targetTorso;
    } else {
      targetHead = targetTorso =
          BSUtilities_GetObjectByName(target, FixedStrings_strLookAtNode, true, true);
    }
  }
  switch (apCamera->locationMode) {
  case 0:
    if (locationTorso)
      BGSCameraShot_SetCameraLocation(apCamera, locationTorso);
    else if (location)
      BGSCameraShot_SetCameraLocation(apCamera, location);
    else
      BGSCameraShot_SetCameraLocationRef(apCamera, apLocationRef);
    break;
  case 2:
    if (targetTorso)
      BGSCameraShot_SetCameraLocation(apCamera, targetTorso);
    else if (target)
      BGSCameraShot_SetCameraLocation(apCamera, target);
    else if (locationHead)
      BGSCameraShot_SetCameraLocation(apCamera, locationHead);
    else if (location)
      BGSCameraShot_SetCameraLocation(apCamera, location);
    else
      BGSCameraShot_SetCameraLocationRef(apCamera, apLocationRef);
    break;
  }
  switch (apCamera->targetMode) {
  case 0:
    if (locationHead)
      BGSCameraShot_SetCameraTarget(apCamera, locationHead);
    else if (location)
      BGSCameraShot_SetCameraTarget(apCamera, location);
    else
      BGSCameraShot_SetCameraLocationRef(apCamera, apLocationRef);
    break;
  case 2:
    if (targetHead)
      BGSCameraShot_SetCameraTarget(apCamera, targetHead);
    else if (target)
      BGSCameraShot_SetCameraTarget(apCamera, target);
    else if (apTargetRef)
      BGSCameraShot_SetCameraTargetRef(apCamera, apTargetRef);
    else
      BGSCameraShot_SetCameraTargetRef(apCamera, apLocationRef);
    break;
  }
}
}   // namespace f4m_14083b4d0

// @f4 0x14083b7f0
// DialogueCameraState::UseNextCamera   dialoguecamerastate.cpp:735
namespace f4m_14083b800 {
class TESObjectREFR;
class TESConditionItem;

class TESCondition {
public:
    bool IsTrue(TESObjectREFR* subject, TESObjectREFR* target) const;

    TESConditionItem* head;
};

enum CameraAction : int32_t {};

class BGSCameraShot {
public:
    bool IsInitialized() const;
    void FreeCamera();

    enum FlagBit {
        kForceFirstPerson = 3
    };

    uint8_t formFields[0x60];
    CameraAction action;
    uint8_t shotFields[0x8];
    uint32_t flags;
    uint8_t timingFields[0x10];
    float minimumDuration;
    uint8_t cameraFields[0x1c];
    TESCondition conditions;
};

typedef BSSimpleList<BGSCameraShot*> CameraShotList;

class BGSCameraPath {
public:
    BGSCameraPath* GetCameraPathToPlay(TESObjectREFR* subject, TESObjectREFR* target);

    uint8_t formFields[0x20];
    TESCondition conditions;
    CameraShotList shots;
};

class PlayerCamera {
public:
    void Force1stPerson();
};

extern PlayerCamera* DAT_1458ceb28;
extern BGSCameraPath* DAT_1459dbbc8;
extern bool btryFailSafe;

class DialogueCameraState {
protected:
    bool UseNextCamera();
    bool FindNewCameraList();

private:
    void ClearCameraPathFields()
    {
        currentShot = nullptr;
        shotTimeRemaining = 0.0f;
        minimumTimeRemaining = 0.0f;
        cameraPath = nullptr;
        cameraList = nullptr;
    }

    uint8_t thirdPersonState[0x138];
    float shotTimeRemaining;
    float minimumTimeRemaining;
    CameraShotList* cameraList;
    BGSCameraShot* currentShot;
    BGSCameraShot* previousShots[4];
    uint8_t cameraTargetFields[0x10];
    TESObjectREFR* conditionTarget;
    uint8_t participantFields[0x10];
    TESObjectREFR* conditionSubject;
    uint8_t dialogueFields[0x28];
    BGSCameraPath* cameraPath;
    CameraAction previousAction;
    CameraAction action;
};

// src: shared symbol map
bool DialogueCameraState::UseNextCamera()
{
    const TESCondition* pathConditions = cameraPath ? &cameraPath->conditions : nullptr;
    if (pathConditions && !pathConditions->IsTrue(conditionSubject, conditionTarget)) {
        FindNewCameraList();
    }

    CameraShotList* head = cameraList;
    const CameraAction shotAction = action;
    BGSCameraShot* lastShot = previousShots[shotAction];
    CameraShotList* entry = head;
    BGSCameraShot* nextShot = nullptr;
    bool switched = false;
    if (lastShot) {
        while (entry) {
            if (entry->m_item == lastShot) {
                entry = entry->m_pkNext;
                if (!entry) {
                    entry = head->m_pkNext;
                }
                if (entry) {
                    nextShot = entry->m_item;
                    if (nextShot && nextShot->action > shotAction) {
                        nextShot = nullptr;
                        entry = head;
                    }
                }
                goto skipUnavailableShots;
            }
            entry = entry->m_pkNext;
        }
        currentShot = nullptr;
    }

skipUnavailableShots:
    while (entry && nextShot &&
           (nextShot->action != action || !nextShot->conditions.IsTrue(conditionSubject, conditionTarget))) {
        entry = entry->m_pkNext;
        if (entry) {
            nextShot = entry->m_item;
        } else {
            entry = cameraList;
            nextShot = nullptr;
        }
    }

    if (!entry) {
        entry = cameraList;
    }
    if (entry) {
        BGSCameraShot* selectedShot;
        do {
            selectedShot = entry->m_item;
            if (selectedShot && selectedShot->action == action &&
                selectedShot->conditions.IsTrue(conditionSubject, conditionTarget)) {
                break;
            }
            entry = entry->m_pkNext;
            selectedShot = nullptr;
        } while (entry);

        if (selectedShot || (nextShot && nextShot->action == action)) {
            if (currentShot) {
                currentShot->FreeCamera();
                currentShot = nullptr;
            }
            currentShot = selectedShot ? selectedShot : nextShot;
            if (currentShot) {
                if (currentShot->minimumDuration > minimumTimeRemaining) {
                    minimumTimeRemaining = currentShot->minimumDuration;
                }
                const uint8_t shotFlags = static_cast<uint8_t>(currentShot->flags >> BGSCameraShot::kForceFirstPerson);
                if (shotFlags & 1) {
                    DAT_1458ceb28->Force1stPerson();
                }
            }
            switched = true;
        }
    } else if (currentShot && !currentShot->IsInitialized()) {
        currentShot->FreeCamera();
        currentShot = nullptr;
    }

    if (!currentShot || currentShot->action != action) {
        BGSCameraPath* defaultPath = DAT_1459dbbc8;
        BGSCameraPath* savedPath = cameraPath;
        CameraShotList* savedList = cameraList;
        if (currentShot) {
            currentShot->FreeCamera();
        }
        if (btryFailSafe) {
            ClearCameraPathFields();
            if (!defaultPath) {
                goto rememberShot;
            }
            TESObjectREFR* target = conditionTarget;
            TESObjectREFR* subject = conditionSubject;
            btryFailSafe = false;
            cameraPath = defaultPath->GetCameraPathToPlay(subject, target);
            cameraList = &cameraPath->shots;
            if (UseNextCamera()) {
                currentShot->FreeCamera();
                cameraPath = savedPath;
                cameraList = savedList;
                switched = true;
            }
            btryFailSafe = true;
        } else {
            ClearCameraPathFields();
        }
    }

rememberShot:
    previousShots[action] = currentShot;
    return switched;
}
}   // namespace f4m_14083b800

// @f4 0x14083baf0
// DialogueCameraState::FindNewCameraList   dialoguecamerastate.cpp:911
namespace f4m_14083bb00 {
class Actor;
class BGSCameraShot;
class ImageSpaceModifierInstanceForm;
class NiNode;
class TESObjectREFR;

// src: PC_PDB_2019 0x14083bb00
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }

private:
    T* object; // src: reasoned name for the stored pointer
};

// src: reasoned name for the path's embedded camera-shot list
class BGSCameraPath {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;

public:
    BSSimpleList<BGSCameraShot*> cameraShots;
};

// src: PC_PDB_2019 0x1404a21f0
class BGSCameraPathManager {
public:
    BGSCameraPath* GetCameraPathToPlay(TESObjectREFR* primary, TESObjectREFR* target, float& maxTime);
};

// src: PC_PDB_2019 0x14124a520
class PlayerCamera {
public:
    void Force3rdPerson();
};

// src: reasoned name for the player object consulted before switching the camera
class PlayerCharacter {
public:
    virtual void Unk_000();
    virtual void Unk_008();
    virtual void Unk_010();
    virtual void Unk_018();
    virtual void Unk_020();
    virtual void Unk_028();
    virtual void Unk_030();
    virtual void Unk_038();
    virtual void Unk_040();
    virtual void Unk_048();
    virtual void Unk_050();
    virtual void Unk_058();
    virtual void Unk_060();
    virtual void Unk_068();
    virtual void Unk_070();
    virtual void Unk_078();
    virtual void Unk_080();
    virtual void Unk_088();
    virtual void Unk_090();
    virtual void Unk_098();
    virtual void Unk_0A0();
    virtual void Unk_0A8();
    virtual void Unk_0B0();
    virtual void Unk_0B8();
    virtual void Unk_0C0();
    virtual void Unk_0C8();
    virtual void Unk_0D0();
    virtual void Unk_0D8();
    virtual void Unk_0E0();
    virtual void Unk_0E8();
    virtual void Unk_0F0();
    virtual void Unk_0F8();
    virtual void Unk_100();
    virtual void Unk_108();
    virtual void Unk_110();
    virtual void Unk_118();
    virtual void Unk_120();
    virtual void Unk_128();
    virtual void Unk_130();
    virtual void Unk_138();
    virtual void Unk_140();
    virtual void Unk_148();
    virtual void Unk_150();
    virtual void Unk_158();
    virtual void Unk_160();
    virtual void Unk_168();
    virtual void Unk_170();
    virtual void Unk_178();
    virtual void Unk_180();
    virtual void Unk_188();
    virtual void Unk_190();
    virtual void Unk_198();
    virtual void Unk_1A0();
    virtual void Unk_1A8();
    virtual void Unk_1B0();
    virtual void Unk_1B8();
    virtual void Unk_1C0();
    virtual void Unk_1C8();
    virtual void Unk_1D0();
    virtual void Unk_1D8();
    virtual void Unk_1E0();
    virtual void Unk_1E8();
    virtual void Unk_1F0();
    virtual void Unk_1F8();
    virtual void Unk_200();
    virtual void Unk_208();
    virtual void Unk_210();
    virtual void Unk_218();
    virtual void Unk_220();
    virtual void Unk_228();
    virtual void Unk_230();
    virtual void Unk_238();
    virtual void Unk_240();
    virtual void Unk_248();
    virtual void Unk_250();
    virtual void Unk_258();
    virtual void Unk_260();
    virtual void Unk_268();
    virtual void Unk_270();
    virtual void Unk_278();
    virtual void Unk_280();
    virtual void Unk_288();
    virtual void Unk_290();
    virtual void Unk_298();
    virtual void Unk_2A0();
    virtual void Unk_2A8();
    virtual void Unk_2B0();
    virtual void Unk_2B8();
    virtual void Unk_2C0();
    virtual void Unk_2C8();
    virtual void Unk_2D0();
    virtual void Unk_2D8();
    virtual void Unk_2E0();
    virtual void Unk_2E8();
    virtual void Unk_2F0();
    virtual void Unk_2F8();
    virtual void Unk_300();
    virtual void Unk_308();
    virtual void Unk_310();
    virtual void Unk_318();
    virtual void Unk_320();
    virtual void Unk_328();
    virtual void Unk_330();
    virtual void Unk_338();
    virtual void Unk_340();
    virtual void Unk_348();
    virtual void Unk_350();
    virtual void Unk_358();
    virtual void Unk_360();
    virtual void Unk_368();
    virtual void Unk_370();
    virtual void Unk_378();
    virtual void Unk_380();
    virtual void Unk_388();
    virtual void Unk_390();
    virtual void Unk_398();
    virtual void Unk_3A0();
    virtual void Unk_3A8();
    virtual void Unk_3B0();
    virtual void Unk_3B8();
    virtual void Unk_3C0();
    virtual void Unk_3C8();
    virtual void Unk_3D0();
    virtual void Unk_3D8();
    virtual void Unk_3E0();
    virtual void Unk_3E8();
    virtual void Unk_3F0();
    virtual void Unk_3F8();
    virtual void Unk_400();
    virtual void Unk_408();
    virtual void Unk_410();
    virtual void Unk_418();
    virtual void Unk_420();
    virtual void Unk_428();
    virtual void Unk_430();
    virtual void Unk_438();
    virtual void Unk_440();
    virtual void Unk_448();
    virtual void Unk_450();
    virtual void Unk_458();
    virtual void Unk_460();
    virtual void Unk_468();
    virtual bool Unk_470();
};

extern "C" BGSCameraPathManager* pCameraPathManager;
extern "C" PlayerCharacter* pPlayer;
extern "C" PlayerCamera* DAT_1458ceb28;

// src: PC_PDB_2019 0x14083bb00
class ThirdPersonState {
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
};

// src: PC_PDB_2019 0x14083bb00
class DialogueCameraState : public ThirdPersonState {
protected:
    bool FindNewCameraList();

private:
    float fCameraTimer;
    float fCameraMinTimer;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    BGSCameraShot* pLastCameraA[4];
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    NiPointer<Actor> spDialoguePlayer;
    NiPointer<TESObjectREFR> spDialogueTarget;
    NiPointer<TESObjectREFR> spDialogueSpeaker;
    NiPointer<TESObjectREFR> spDialogueListener;
    NiPointer<TESObjectREFR> spDialoguePrimary;
    NiPointer<TESObjectREFR> spDialogueEventCamRef;
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;
    NiPointer<NiNode> spDialogueMidLookAt;
    NiPointer<NiNode> spDialogueMidGround;
    float fPlaybackTimer;
    float fNextSceneTimer;
    BGSCameraPath* pCameraPath;
    int eDialogueCameraAction;
    int eDialogueNewCameraAction;
    float fDialoguePathMaxTime;
    BGSCameraPath* pForceCameraPath;
};

// src: PC_PDB_2019 0x14083bb00
bool DialogueCameraState::FindNewCameraList()
{
    if (pForceCameraPath) {
        pCameraPath = pForceCameraPath;
    } else {
        pCameraPath = pCameraPathManager->GetCameraPathToPlay(spDialoguePrimary, spDialogueTarget, fDialoguePathMaxTime);
    }

    if (!pCameraPath && !pPlayer->Unk_470()) {
        DAT_1458ceb28->Force3rdPerson();
    }

    if (pCameraPath) {
        pCameraList = &pCameraPath->cameraShots;
    } else {
        pCameraList = nullptr;
    }
    return pCameraList != nullptr;
}
}   // namespace f4m_14083bb00

// @f4 0x14083be70
// DialogueCameraState::ClearCurrentCamera   dialoguecamerastate.cpp:947
namespace f4m_14083be80 {
class ReleasedTarget;

// src: reasoned name. An object with a target at +0x148 and the fields cleared with it.
struct TargetCarrier {
    char unk000[0x138];
    void* targetData;          // 138
    void* targetExtra;         // 140
    ReleasedTarget* target;    // 148
    char unk150[0x78];
    void* cachedTarget;        // 1C8
};

void BGSCameraShot_FreeCamera(ReleasedTarget* target);  // lets the target go

// src: reasoned name. Lets the target go and clears it with its data; a full reset also clears the extra fields.
void DialogueCameraState_ClearCurrentCamera(TargetCarrier* carrier, bool full)
{
    if (carrier->target) {
        BGSCameraShot_FreeCamera(carrier->target);
    }
    carrier->target = 0;
    carrier->targetData = 0;
    if (full) {
        carrier->cachedTarget = 0;
        carrier->targetExtra = 0;
    }
}
}   // namespace f4m_14083be80

// @f4 0x14083bed0
// DialogueCameraState::ClearData   dialoguecamerastate.cpp:974
namespace f4m_14083bee0 {
struct CameraRef {
  virtual ~CameraRef();
  virtual void deleteThis();
  long refs;
  void retain() { _InterlockedIncrement(&refs); }
  long release() {
    const long remaining = _InterlockedDecrement(&refs);
    if (!remaining)
      deleteThis();
    return remaining;
  }
};
struct HandleRef : CameraRef {
  void release() {
    if ((_InterlockedDecrement(&refs) & 0x3ff) == 0)
      deleteThis();
  }
};
struct CameraTarget {
  unsigned char form[32];
  HandleRef handle;
  void retain() { handle.retain(); }
  void release() { handle.release(); }
};
template <class T> struct CameraPointer {
  T *ptr;
  void set(T *value) {
    T *previous = ptr;
    if (previous != value) {
      if (value)
        value->retain();
      ptr = value;
      if (previous)
        previous->release();
    }
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct DialogueCameraState {
  void DialogueCameraState_ClearData();
  char cameraState[0x138];
  void *previousTarget, *currentTarget, *activeShot;
  char shotState[0x20];
  void *animation;
  CameraPointer<CameraTarget> actors[6];
  void *scene;
  CameraPointer<CameraRef> nodes[2];
  void *focus, *target, *subject, *transition, *speaker;
  unsigned shotIndex;
  float time, duration;
  NiPoint3 from, to;
  char tracking[12];
  bool active, enabled, pending;
  char modes[2];
  bool transitioning;
};
struct PlayerCamera {
  char state[0x1a9];
  bool refresh;
};
extern PlayerCamera *DAT_1458ceb28;
extern void *DAT_145a59198;
extern int DAT_1438cce00, DAT_14374d160;
extern bool DAT_145a59160, DAT_14374d370;
extern float DAT_145a59164;
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  void MemoryManager_Deallocate(void *, bool);
};
extern MemoryManager DAT_1438cc980;
extern void BGSCameraShot_FreeCamera(void *);
extern int BSInputEnableLayer_DecRef(void *);
extern void ImageSpaceModifierInstance_Stop(void *);
void DialogueCameraState::DialogueCameraState_ClearData() {
  this->speaker = 0;
  this->subject = 0;
  if (this->activeShot)
    BGSCameraShot_FreeCamera(this->activeShot);
  this->actors[0].set(0);
  this->actors[1].set(0);
  this->actors[2].set(0);
  this->actors[3].set(0);
  this->actors[4].set(0);
  this->actors[5].set(0);
  this->nodes[0].set(0);
  this->nodes[1].set(0);
  this->target = 0;
  this->currentTarget = 0;
  this->activeShot = 0;
  this->previousTarget = 0;
  this->focus = 0;
  this->from = NiPoint3_ZERO;
  this->to = NiPoint3_ZERO;
  void *shot = DAT_145a59198;
  if (shot) {
    DAT_145a59198 = 0;
    if (!BSInputEnableLayer_DecRef(shot)) {
      if (DAT_1438cce00 != 2)
        DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
      DAT_1438cc980.MemoryManager_Deallocate(shot, false);
    }
  }
  DAT_14374d160 = 0x7fffffff;
  DAT_145a59160 = false;
  DAT_145a59164 = 0;
  if (this->animation) {
    ImageSpaceModifierInstance_Stop(this->animation);
    this->animation = 0;
  }
  this->time = 0;
  this->duration = 0;
  this->active = false;
  this->enabled = DAT_14374d370;
  this->pending = false;
  this->transitioning = false;
  DAT_1458ceb28->refresh = true;
}
}   // namespace f4m_14083bee0

// @f4 0x14083c1b0
// DialogueCameraState::StartCameraImagespaceMod   dialoguecamerastate.cpp:1027
namespace f4m_14083c1c0 {
struct Node_14083c1c0 { char pad[0x24]; uint32_t flags; };
struct Inner_14083c1c0 { char pad[0x58]; void* handle; };

struct Owner_14083c1c0 {
    char pad0[0x148];
    Inner_14083c1c0* inner;
    char pad1[0x170 - 0x150];
    Node_14083c1c0* node;

    void DialogueCameraState_StartCameraImagespaceMod(void* arg);
};


extern float DAT_143726a50;

void ImageSpaceModifierInstanceForm_StartTransition(Node_14083c1c0* node, void* handle, float a, float b, void* arg);
Node_14083c1c0* ImageSpaceModifierInstanceForm_Trigger(void* handle, float a, void* arg);

static Node_14083c1c0* CreateNode(void* handle, void* arg)
{
    return ImageSpaceModifierInstanceForm_Trigger(handle, 1.0f, arg);
}
void Owner_14083c1c0::DialogueCameraState_StartCameraImagespaceMod(void* arg)
{
    if (node) {
        ImageSpaceModifierInstanceForm_StartTransition(node, inner->handle, DAT_143726a50, 1.0f, arg);
    } else {
        node = CreateNode(inner->handle, arg);
        if (node)
            node->flags |= 1;
    }
}
}   // namespace f4m_14083c1c0

// @f4 0x14083c370
// DialogueCameraState::UpdatePlayerInput   dialoguecamerastate.cpp:1290
namespace f4m_14083c380 {
// src: reasoned name
struct Vec3 {
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
};

// src: reasoned name
struct Actor {
    unsigned char pad00[0xc0];
    float pitch;      // 0xc0
    float yaw;        // 0xc4
    unsigned char padC8[0x20c - 0xc8];
    float x;          // 0x20c
    float y;          // 0x210
    float z;          // 0x214
};

extern "C" Vec3* Actor_GetLocationOnActor(void* apObject);
extern "C" void PlayerCharacter_StopDialogueCamera(void* apObject, bool aFirst, bool aSecond);
extern "C" void* pPlayer;
extern "C" unsigned char DAT_145a59160;
extern float DAT_14374d238;
extern float DAT_14374d268;
extern float DEG_TO_RAD;

// src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// src: reasoned name
void DialogueCameraState_UpdatePlayerInput(Actor* self)
{
    Vec3* pTarget = Actor_GetLocationOnActor(pPlayer);
    float dx = self->x - pTarget->x;
    float dy = self->y - pTarget->y;
    float dz = self->z - pTarget->z;
    float limit = DAT_14374d238 * DAT_14374d238;

    if (dx * dx + dy * dy + dz * dz > limit)
        PlayerCharacter_StopDialogueCamera(pPlayer, false, false);

    float angle = DEG_TO_RAD * DAT_14374d268;
    if (Abs(self->yaw) > angle || Abs(self->pitch) > angle)
        PlayerCharacter_StopDialogueCamera(pPlayer, DAT_145a59160 == 0, false);
}
}   // namespace f4m_14083c380

// @f4 0x14083ce60
// <lambda_e590331101804d36420888a4e9995a19>::operator()   aiprocess.h:1380
namespace f4m_14083ce70 {
class VisitedItem;

void BSTArray_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_e5903311_op_call(VisitedItem* const& item)
{
    BSTArray_Add(item);
    return 1;
}
}   // namespace f4m_14083ce70

// @f4 0x14083ce90
// <lambda_c6182fc820d89d57969ce1157fac4f89>::operator()   aiprocess.h:1395
namespace f4m_14083cea0 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_c6182fc8_op_call(VisitedItem* const& item)
{
    BSTArray_Add_2(item);
    return 1;
}
}   // namespace f4m_14083cea0

// @f4 0x14083ceb0
// <lambda_d4b35411feb7da5901a91fa2aec15a38>::operator()   bgsbasealias.h:166
namespace f4m_14083cec0 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t lambda_d4b35411_op_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::lambda_d4b35411_op_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_14083cec0

// @f4 0x14083cee0
// <lambda_d4b35411feb7da5901a91fa2aec15a38>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14083cef0 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t lambda_d4b35411(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_14083cef0

// @f4 0x14083cf20
// <lambda_254be112faea3df247110f0014c12e9f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14083cf30 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_254be112_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14083cf30

// @f4 0x14083cfa0
// <lambda_1daed4a8349011a8eeb323b052a54159>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14083cfb0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_1daed4a8_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14083cfb0

// @f4 0x14083d050
// <lambda_18948491a63950f37e4923dec8b24217>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14083d060 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_18948491_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14083d060

// @f4 0x14083d070
// <lambda_18948491a63950f37e4923dec8b24217>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14083d080 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_18948491(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14083d080

// @f4 0x14083d0c0
// <lambda_6ba8fdd5212d1cbf3921e0939a3975de>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14083d0d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6ba8fdd5_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14083d0d0

// @f4 0x14083d110
// <lambda_6ba8fdd5212d1cbf3921e0939a3975de>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14083d120 {
// lambda_6ba8fdd5: visitor body. Queues the visited object with the manager when its state bits
// (28-30) say state 1 or 2. Returns true to keep visiting.

struct StatefulObject
{
    unsigned char pad00[0xc];
    volatile unsigned int stateFlags;
};

struct ObjectQueue
{
    void BSResource_EntryDBBase_ForceLoadEntry_2(StatefulObject* a_object);
};

struct ObjectManager
{
    unsigned char pad000[0x100];
    ObjectQueue queue;
};

extern ObjectManager* DAT_1438ccfd0;

inline void QueueIfPending(StatefulObject* a_object, ObjectManager* a_manager)
{
    unsigned int state = a_object->stateFlags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        a_manager->queue.BSResource_EntryDBBase_ForceLoadEntry_2(a_object);
        state = a_object->stateFlags;
    }
}

bool lambda_6ba8fdd5(StatefulObject** a_object)
{
    QueueIfPending(*a_object, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_14083d120

// @f4 0x14083d1d0
// <lambda_aa89d41466f81955c5de68dc616916d3>::operator()   aiprocess.h:1441
namespace f4m_14083d1e0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_aa89d414_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_14083d1e0

// @f4 0x14083d210
// <lambda_ff38ce6281fa7b92aba12c050419dca4>::operator()   aiprocess.h:1453
namespace f4m_14083d220 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_ff38ce62_op_call(VisitedItem* const* const& holder)
{
    BSTArray_Add_2(*holder);
    return 1;
}
}   // namespace f4m_14083d220

// @f4 0x14083d250
// <lambda_85c25bac4056c63baf6280591e3caead>::operator()   aiprocess.h:1441
namespace f4m_14083d260 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_85c25bac_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14083d260

// @f4 0x14083d290
// ThirdPersonState::~ThirdPersonState   thirdpersonstate.h:28
namespace f4m_14083d2a0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_142d07a38;
extern "C" void* DAT_142c5fba8;

struct RefCounted_14083d2a0 {
    void** vtable;
    volatile long refCount;
};

struct ThirdPersonState_14083d2a0 {
    void* vtable;
    uint8_t unk08[0xC0];
    void* unkC8;
    uint8_t unkD0[0x10];
    RefCounted_14083d2a0* unkE0;
};

extern "C" void ThirdPersonState_dtor(ThirdPersonState_14083d2a0* self)
{
    self->vtable = &DAT_142d07a38;
    RefCounted_14083d2a0* ref = self->unkE0;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted_14083d2a0*)>(ref->vtable[1])(ref);
        }
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0xC8);
    self->vtable = &DAT_142c5fba8;
}
}   // namespace f4m_14083d2a0

// @f4 0x14083d2e0
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >::operator=   bspointerhandlesmartpointer.h:94
namespace f4m_14083d2f0 {
class Counted_14083d2f0
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target_14083d2f0
{
    char pad00[0x20];
    Counted_14083d2f0 counted;  // 0x20
};

struct Ref_14083d2f0
{
    Ref_14083d2f0* BSPointerHandleSmartPointer_op_assign(Ref_14083d2f0* source);

    Target_14083d2f0* ptr;
};

Ref_14083d2f0* Ref_14083d2f0::BSPointerHandleSmartPointer_op_assign(Ref_14083d2f0* source)
{
    Target_14083d2f0* newObj = source->ptr;
    Target_14083d2f0* old = ptr;
    if (old != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->counted.refCount);
        ptr = newObj;
        if (old)
        {
            Counted_14083d2f0* c = &old->counted;
            if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }
    return this;
}
}   // namespace f4m_14083d2f0

// @f4 0x14083d330
// DialogueCameraState::`scalar deleting destructor'
namespace f4m_14083d340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void DialogueCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DialogueCameraState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DialogueCameraState_dtor(apArg1, apArg2);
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
}   // namespace f4m_14083d340

// @f4 0x14083d390
// ThirdPersonState::`scalar deleting destructor'
namespace f4m_14083d3a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xc0];
    unsigned char mc8; // +0xc8
    uint8_t padc9[0x17];
    Object2* me0; // +0xe0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c5fba8[];
extern unsigned char DAT_142d07a38[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* ThirdPersonState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d07a38;
    if (apArg1->me0 != 0)
    {
        Object2* value = apArg1->me0;
        if (_InterlockedDecrement((long*)&apArg1->me0->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    BSFixedString_dtor(&apArg1->mc8);
    apArg1->m0 = DAT_142c5fba8;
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
}   // namespace f4m_14083d3a0

// @f4 0x14083d470
// UserEvents::QBack   usereventdefines.h:105
namespace f4m_14083d480 {
extern int DAT_145a591c8;
extern unsigned char DAT_145a591c0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QBack_2_destroy_BackStr();

void* UserEvents_QBack()
{
    if ((DAT_145a591c8 & 1) == 0)
    {
        DAT_145a591c8 = DAT_145a591c8 | 1;
        BSFixedString_ctor(DAT_145a591c0, "Back");
        atexit_f(QBack_2_destroy_BackStr);
    }
    return DAT_145a591c0;
}
}   // namespace f4m_14083d480

// @f4 0x14083d4e0
// UserEvents::QForward   usereventdefines.h:124
namespace f4m_14083d4f0 {
extern int DAT_145a591d8;
extern unsigned char DAT_145a591d0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QForward_2_destroy_ForwardStr();

void* UserEvents_QForward()
{
    if ((DAT_145a591d8 & 1) == 0)
    {
        DAT_145a591d8 = DAT_145a591d8 | 1;
        BSFixedString_ctor(DAT_145a591d0, "Forward");
        atexit_f(QForward_2_destroy_ForwardStr);
    }
    return DAT_145a591d0;
}
}   // namespace f4m_14083d4f0

// @f4 0x14083d590
// UserEvents::QLook   usereventdefines.h:130
namespace f4m_14083d5a0 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145a591e0;
extern uint32_t DAT_145a591e8;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());
void QLook_2_destroy_LookStr();

const FixedString* UserEvents_QLook()
{
    if ((DAT_145a591e8 & 1) == 0)
    {
        DAT_145a591e8 |= 1;
        BSFixedString_ctor(&DAT_145a591e0, "Look");
        atexit_f(QLook_2_destroy_LookStr);
    }
    return &DAT_145a591e0;
}
}   // namespace f4m_14083d5a0

// @f4 0x14083d620
// UserEvents::QMove   usereventdefines.h:136
namespace f4m_14083d630 {
extern int DAT_145a591f8;
extern unsigned char DAT_145a591f0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMove_2_destroy_MoveStr();

void* UserEvents_QMove()
{
    if ((DAT_145a591f8 & 1) == 0)
    {
        DAT_145a591f8 = DAT_145a591f8 | 1;
        BSFixedString_ctor(DAT_145a591f0, "Move");
        atexit_f(QMove_2_destroy_MoveStr);
    }
    return DAT_145a591f0;
}
}   // namespace f4m_14083d630

// @f4 0x14083d6a0
// UserEvents::QStrafeLeft   usereventdefines.h:207
namespace f4m_14083d6b0 {
extern int DAT_145a59208;
extern unsigned char DAT_145a59200[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QStrafeLeft_2_destroy_StrafeLeftStr();

void* UserEvents_QStrafeLeft()
{
    if ((DAT_145a59208 & 1) == 0)
    {
        DAT_145a59208 = DAT_145a59208 | 1;
        BSFixedString_ctor(DAT_145a59200, "StrafeLeft");
        atexit_f(QStrafeLeft_2_destroy_StrafeLeftStr);
    }
    return DAT_145a59200;
}
}   // namespace f4m_14083d6b0

// @f4 0x14083d700
// UserEvents::QStrafeRight   usereventdefines.h:208
namespace f4m_14083d710 {
extern int DAT_145a59218;
extern unsigned char DAT_145a59210[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QStrafeRight_2_destroy_StrafeRightStr();

void* UserEvents_QStrafeRight()
{
    if ((DAT_145a59218 & 1) == 0)
    {
        DAT_145a59218 = DAT_145a59218 | 1;
        BSFixedString_ctor(DAT_145a59210, "StrafeRight");
        atexit_f(QStrafeRight_2_destroy_StrafeRightStr);
    }
    return DAT_145a59210;
}
}   // namespace f4m_14083d710

// @f4 0x14083d770
// UserEvents::QTogglePOV   usereventdefines.h:210
namespace f4m_14083d780 {
extern int DAT_145a59228;
extern unsigned char DAT_145a59220[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTogglePOV_2_destroy_TogglePOVStr();

void* UserEvents_QTogglePOV()
{
    if ((DAT_145a59228 & 1) == 0)
    {
        DAT_145a59228 = DAT_145a59228 | 1;
        BSFixedString_ctor(DAT_145a59220, "TogglePOV");
        atexit_f(QTogglePOV_2_destroy_TogglePOVStr);
    }
    return DAT_145a59220;
}
}   // namespace f4m_14083d780

// @f4 0x142a6eb30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6eb40 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a6eb40

// @f4 0x142a6eb60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6eb70 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6eb70

// @f4 0x142a6eb70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a6eb80 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a6eb80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a6eb80

// @f4 0x142a6ebc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6ebd0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a6ebd0

// @f4 0x142a6ebd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a6ebe0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6ebe0

// @f4 0x142a6ebe0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6ebf0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6ebf0

// @f4 0x142a6ebf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a6ec00 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a6ec00

// @f4 0x142a6ec00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a6ec10 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a6ec10

// @f4 0x142a6ec10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6ec20 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a6ec20

// @f4 0x142a6ec20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6ec30 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6ec30

// @f4 0x142a6ec40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6ec50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6ec50

// @f4 0x142a6ec60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6ec70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6ec70

// @f4 0x142a6edf0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6ee00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6ee00

// @f4 0x142a6f580
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6f590 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6f590

// @f4 0x142a6f5a0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a6f5b0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a6f5b0

// @f4 0x142a6f5c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6f5d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6f5d0

// @f4 0x142a6f5e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6f5f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6f5f0

// @f4 0x142a6f600
// `anonymous namespace'::`dynamic initializer for 'spInputLayer''   dialoguecamerastate.cpp:89
namespace f4m_142a6f610 {
void destroy_spInputLayer();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spInputLayer()
{
    atexit_f(destroy_spInputLayer);
}
}   // namespace f4m_142a6f610

// @f4 0x142a6f610
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6f620 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a591b4;
extern float DAT_145a591b8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a591b4 = fBS2HkScaleSC_f;
    DAT_145a591b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6f620

// @f4 0x142a6f640
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6f650 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a591a4;
extern float DAT_145a591a8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a591a4 = fHk2BSScaleSC;
    DAT_145a591a8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6f650

// @f4 0x142bc39b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc39c0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc39c0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc39c0

// @f4 0x142bc3a10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc3a20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bc3a20

// @f4 0x142bc3a20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bc3a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc3a30

// @f4 0x142bc3a30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc3a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc3a40

// @f4 0x142bc3a40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc3a50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc3a50

// @f4 0x142bc3a50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc3a60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc3a60

// @f4 0x142bc3a60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc3a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc3a70

// @f4 0x142bc3a70
// `UserEvents::QBack'::`2'::`dynamic atexit destructor for 'BackStr''
namespace f4m_142bc3a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a591c0;
void BSFixedString_dtor(void *object);

void QBack_2_destroy_BackStr() { BSFixedString_dtor(&DAT_145a591c0); }
}   // namespace f4m_142bc3a80

// @f4 0x142bc3a80
// `UserEvents::QForward'::`2'::`dynamic atexit destructor for 'ForwardStr''
namespace f4m_142bc3a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a591d0;
void BSFixedString_dtor(void *object);

void QForward_2_destroy_ForwardStr() { BSFixedString_dtor(&DAT_145a591d0); }
}   // namespace f4m_142bc3a90

// @f4 0x142bc3a90
// `UserEvents::QLook'::`2'::`dynamic atexit destructor for 'LookStr''
namespace f4m_142bc3aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a591e0;
void BSFixedString_dtor(void *object);

void QLook_2_destroy_LookStr() { BSFixedString_dtor(&DAT_145a591e0); }
}   // namespace f4m_142bc3aa0

// @f4 0x142bc3aa0
// `UserEvents::QMove'::`2'::`dynamic atexit destructor for 'MoveStr''
namespace f4m_142bc3ab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a591f0;
void BSFixedString_dtor(void *object);

void QMove_2_destroy_MoveStr() { BSFixedString_dtor(&DAT_145a591f0); }
}   // namespace f4m_142bc3ab0

// @f4 0x142bc3ab0
// `UserEvents::QStrafeLeft'::`2'::`dynamic atexit destructor for 'StrafeLeftStr''
namespace f4m_142bc3ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59200;
void BSFixedString_dtor(void *object);

void QStrafeLeft_2_destroy_StrafeLeftStr() { BSFixedString_dtor(&DAT_145a59200); }
}   // namespace f4m_142bc3ac0

// @f4 0x142bc3ac0
// `UserEvents::QStrafeRight'::`2'::`dynamic atexit destructor for 'StrafeRightStr''
namespace f4m_142bc3ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59210;
void BSFixedString_dtor(void *object);

void QStrafeRight_2_destroy_StrafeRightStr() { BSFixedString_dtor(&DAT_145a59210); }
}   // namespace f4m_142bc3ad0

// @f4 0x142bc3ad0
// `UserEvents::QTogglePOV'::`2'::`dynamic atexit destructor for 'TogglePOVStr''
namespace f4m_142bc3ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59220;
void BSFixedString_dtor(void *object);

void QTogglePOV_2_destroy_TogglePOVStr() { BSFixedString_dtor(&DAT_145a59220); }
}   // namespace f4m_142bc3ae0

// @f4 0x142bc4020
// `anonymous namespace'::`dynamic atexit destructor for 'spInputLayer''
namespace f4m_142bc4030 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_145a59198;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
uint32_t BSInputEnableLayer_DecRef(void*);

void destroy_spInputLayer()
{
    void* value = DAT_145a59198;
    if (value != 0) {
        if (BSInputEnableLayer_DecRef(value) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
    }
}
}   // namespace f4m_142bc4030
