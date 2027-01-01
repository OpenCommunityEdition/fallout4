#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1401dc730
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1401dc740 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1401dc740

// @f4 0x1401dc770
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1401dc780 {
struct FormHandle {
    uint32_t id;

    FormHandle* lambda_3917b636_ctor(const FormHandle& source);
};

FormHandle* FormHandle::lambda_3917b636_ctor(const FormHandle& source)
{
    id = source.id;
    return this;
}
}   // namespace f4m_1401dc780

// @f4 0x1401dc780
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401dc790 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401dc790

// @f4 0x1401dc7d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401dc7e0 {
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
}   // namespace f4m_1401dc7e0

// @f4 0x1401e00a0
// BSInputEventUser::`scalar deleting destructor'
namespace f4m_1401e00b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5fba8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSInputEventUser_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5fba8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401e00b0

// @f4 0x1401e01e0
// TESCameraState::`scalar deleting destructor'
namespace f4m_1401e01f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5fba8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESCameraState_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5fba8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401e01f0

// @f4 0x1401e0360
// TESCameraState::Begin   tescamerastate.h:36
namespace f4m_1401e0370 {
// Does nothing (an empty override or callback).
void TESCameraState_Begin()
{
}
}   // namespace f4m_1401e0370

// @f4 0x1401e0610
// BSDistantObjectInstanceRenderer::Enable   bsdistantobjectinstancerenderer.h:43
namespace f4m_1401e0620 {
struct ByteHolder
{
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
    uint8_t unk70;
};

void BSDistantObjectInstanceRenderer_Enable(ByteHolder *self, uint8_t value)
{
    self->unk70 = value;
}
}   // namespace f4m_1401e0620

// @f4 0x1401e0620
// TESCameraState::End   tescamerastate.h:37
namespace f4m_1401e0630 {
class TESCameraState;

// src: RTTI and CommonLibF4, TESCameraState::End, slot 0x0A.
extern "C" void TESCameraState_End(TESCameraState*)
{
}
}   // namespace f4m_1401e0630

// @f4 0x1401e0660
// BSFadeNode::GetFadeEnabled   bsfadenode.h:172
namespace f4m_1401e0670 {
extern uint8_t BSFadeNode_bFadeEnabled;

uint32_t BSFadeNode_GetFadeEnabled()
{
    return BSFadeNode_bFadeEnabled;
}
}   // namespace f4m_1401e0670

// @f4 0x1401e06b0
// TESCameraState::GetRotation   tescamerastate.h:40
namespace f4m_1401e06c0 {
struct CameraRotation {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t w;
};

extern uint32_t NiQuaternion_ZERO;
extern uint32_t DAT_145c0a03c;
extern uint32_t DAT_145c0a040;
extern uint32_t DAT_145c0a044;

void TESCameraState_GetRotation(const void*, CameraRotation* rotation)
{
    rotation->x = NiQuaternion_ZERO;
    rotation->y = DAT_145c0a03c;
    rotation->z = DAT_145c0a040;
    rotation->w = DAT_145c0a044;
}
}   // namespace f4m_1401e06c0

// @f4 0x1401e06e0
// TESCameraState::GetTranslation   tescamerastate.h:41
namespace f4m_1401e06f0 {
// A camera state's translation: the zero point.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern NiPoint3 NiPoint3_ZERO;           // the zero point

// src: RTTI (TESCameraState); the target is its GetTranslation (src: CommonLibF4 TESCamera.h, slot 0D).
class TESCameraState
{
public:
    void TESCameraState_GetTranslation(NiPoint3& translation) const;
};

void TESCameraState::TESCameraState_GetTranslation(NiPoint3& translation) const
{
    translation.x = NiPoint3_ZERO.x;
    translation.y = NiPoint3_ZERO.y;
    translation.z = NiPoint3_ZERO.z;
}
}   // namespace f4m_1401e06f0

// @f4 0x1401e0710
// BSInputEventUser::HandleEvent   bsinputevent.h:403
namespace f4m_1401e0720 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 8 of BSInputEventUser
void BSInputEventUser::OnButtonEvent(const ButtonEvent*)
{
}
}   // namespace f4m_1401e0720

// @f4 0x1401e0720
// BSInputEventUser::HandleEvent   bsinputevent.h:404
namespace f4m_1401e0730 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 07: character (text input) events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 7 of BSInputEventUser
void BSInputEventUser::OnCharacterEvent(const CharacterEvent*)
{
}
}   // namespace f4m_1401e0730

// @f4 0x1401e0730
// BSInputEventUser::HandleEvent   bsinputevent.h:406
namespace f4m_1401e0740 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 05: cursor move events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 5 of BSInputEventUser
void BSInputEventUser::OnCursorMoveEvent(const CursorMoveEvent*)
{
}
}   // namespace f4m_1401e0740

// @f4 0x1401e0740
// BSInputEventUser::HandleEvent   bsinputevent.h:408
namespace f4m_1401e0750 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.

// Vtable slot 03: device connect events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 3 of BSInputEventUser
void BSInputEventUser::OnDeviceConnectEvent(const DeviceConnectEvent*)
{
}
}   // namespace f4m_1401e0750

// @f4 0x1401e0750
// BSInputEventUser::HandleEvent   bsinputevent.h:409
namespace f4m_1401e0760 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.

// Vtable slot 02: Kinect events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 2 of BSInputEventUser
void BSInputEventUser::OnKinectEvent(const KinectEvent*)
{
}
}   // namespace f4m_1401e0760

// @f4 0x1401e0760
// BSInputEventUser::HandleEvent   bsinputevent.h:405
namespace f4m_1401e0770 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 06: mouse move events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 6 of BSInputEventUser
void BSInputEventUser::OnMouseMoveEvent(const MouseMoveEvent*)
{
}
}   // namespace f4m_1401e0770

// @f4 0x1401e0770
// BSInputEventUser::HandleEvent   bsinputevent.h:407
namespace f4m_1401e0780 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 04: thumbstick events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 4 of BSInputEventUser
void BSInputEventUser::OnThumbstickEvent(const ThumbstickEvent*)
{
}
}   // namespace f4m_1401e0780

// @f4 0x1401e0830
// TESCameraState::LoadGame   tescamerastate.h:44
namespace f4m_1401e0840 {
// Does nothing (an empty override or callback).
void TESCameraState_LoadGame()
{
}
}   // namespace f4m_1401e0840

// @f4 0x1401e0840
// NiMatrix3::MultiplyTranspose   nimatrix3.inl:419
namespace f4m_1401e0850 {
// src: PC_PDB_2019 0x1401e0850 (NiMatrix3)
class NiMatrix3
{
public:
    float m_pEntry[12];

    void NiMatrix3_MultiplyTranspose(const NiPoint3& arSrc, NiPoint3& arDest) const;
};

// NiMatrix3::MultiplyTranspose  // src: PC_PDB_2019 0x1401e0850
void NiMatrix3::NiMatrix3_MultiplyTranspose(const NiPoint3& arSrc, NiPoint3& arDest) const
{
    float fResX = arSrc.x * m_pEntry[0] + arSrc.y * m_pEntry[1] + arSrc.z * m_pEntry[2];
    float fResY = arSrc.x * m_pEntry[4] + arSrc.y * m_pEntry[5] + arSrc.z * m_pEntry[6];
    float fResZ = arSrc.x * m_pEntry[8] + arSrc.y * m_pEntry[9] + arSrc.z * m_pEntry[10];

    arDest.x = fResX;
    arDest.y = fResY;
    arDest.z = fResZ;
}
}   // namespace f4m_1401e0850

// @f4 0x1401e0df0
// TESCameraState::Revert   tescamerastate.h:45
namespace f4m_1401e0e00 {
// Does nothing (an empty override or callback).
void TESCameraState_Revert()
{
}
}   // namespace f4m_1401e0e00

// @f4 0x1401e0e00
// TESCameraState::SaveGame   tescamerastate.h:43
namespace f4m_1401e0e10 {
class TESCameraState;
class BGSSaveFormBuffer;

// src: RTTI and CommonLibF4, TESCameraState::SaveGame, slot 0x0E.
extern "C" void TESCameraState_SaveGame(TESCameraState*, BGSSaveFormBuffer*)
{
}
}   // namespace f4m_1401e0e10

// @f4 0x1401e0e30
// NiCullingProcess::SetCamera   nicullingprocess.h:116
namespace f4m_1401e0e40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void NiCullingProcess_SetCamera(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1401e0e40

// @f4 0x1401e0e40
// NiCullingProcess::SetCameraRelatedUpdates   nicullingprocess.h:125
namespace f4m_1401e0e50 {
struct Obj {
    char m_pad[0x11c];
    unsigned char m_value;
};

void NiCullingProcess_SetCameraRelatedUpdates(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e0e50

// @f4 0x1401e0e90
// ImageSpaceEffect::SetDynamicResolution   imagespaceeffect.h:105
namespace f4m_1401e0ea0 {
struct Obj {
    char m_pad[0xa8];
    unsigned char m_value;
};

void ImageSpaceEffect_SetDynamicResolution(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e0ea0

// @f4 0x1401e0ef0
// BSFadeNode::SetFadeEnabled   bsfadenode.h:167
namespace f4m_1401e0f00 {
// Stores the byte argument into two global flags and clears a third global.
extern uint8_t BSFadeNode_bFadeEnabled;
extern uint8_t BSFadeNode_bDrawFadingEnabled;
extern uint32_t BSFadeNode_iFadeEnableCounter;

void BSFadeNode_SetFadeEnabled(uint8_t value)
{
    BSFadeNode_bFadeEnabled = value;
    BSFadeNode_bDrawFadingEnabled = value;
    BSFadeNode_iFadeEnableCounter = 0;
}
}   // namespace f4m_1401e0f00

// @f4 0x1401e0f60
// NiTexture::SetRendererTexture   nitexture.h:138
namespace f4m_1401e0f70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void NiTexture_SetRendererTexture(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace f4m_1401e0f70

// @f4 0x1401e1020
// BSInputEventUser::ShouldHandleEvent   bsinputevent.h:401
namespace f4m_1401e1030 {
// BSInputEventUser_ShouldHandleEvent: virtual function slot 1 of BSInputEventUser (RTTI).
class BSInputEventUser {
public:
    virtual bool BSInputEventUser_ShouldHandleEvent();
};

bool BSInputEventUser::BSInputEventUser_ShouldHandleEvent()
{
    return false;
}
}   // namespace f4m_1401e1030

// @f4 0x1401e1060
// TESCameraState::Update   tescamerastate.h:38
namespace f4m_1401e1070 {
struct CameraState
{
    virtual ~CameraState();

    void* owningCamera;
    long referenceCount;
};

void TESCameraState_Update(CameraState*, CameraState** stateSlot)
{
    CameraState* state = *stateSlot;
    if (state)
    {
        *stateSlot = 0;
        if (_InterlockedDecrement(&state->referenceCount) == 0)
            delete state;
    }
}
}   // namespace f4m_1401e1070
