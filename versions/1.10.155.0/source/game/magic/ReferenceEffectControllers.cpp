#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>
#include <float.h>
#include "TESForm.h"

// @f4 0x140c7ce10
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140c7ce20 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c7ce20

// @f4 0x140c7ce30
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140c7ce40 {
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
}   // namespace f4m_140c7ce40

// @f4 0x140c7ce70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140c7ce80 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c7ce80

// @f4 0x140c7ce80
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7ce90 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7ce90

// @f4 0x140c7ced0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7cee0 {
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
}   // namespace f4m_140c7cee0

// @f4 0x140c7cf20
// ReferenceEffectController::~ReferenceEffectController   referenceeffectcontrollers.cpp:80
namespace f4m_140c7cf30 {
// src: RTTI
class ReferenceEffectController
{
public:
    ReferenceEffectController() {}
    virtual ~ReferenceEffectController();

    void ReferenceEffectController_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void ReferenceEffectController::ReferenceEffectController_dtor()
{
    this->ReferenceEffectController::ReferenceEffectController();
}
}   // namespace f4m_140c7cf30

// @f4 0x140c7cf40
// ReferenceEffectController::HandleEvent   referenceeffectcontrollers.cpp:74
namespace f4m_140c7cf50 {
class ReferenceEffectController;

// src: RTTI (slot 1 of ReferenceEffectController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_HandleEvent(ReferenceEffectController* object)
{
}
}   // namespace f4m_140c7cf50

// @f4 0x140c7cf50
// ReferenceEffectController::GetElapsedTime   referenceeffectcontrollers.cpp:85
namespace f4m_140c7cf60 {
// Returns a zero value.
float ReferenceEffectController_GetElapsedTime()
{
    return 0.0f;
}
}   // namespace f4m_140c7cf60

// @f4 0x140c7cf60
// ReferenceEffectController::GetScale   referenceeffectcontrollers.cpp:91
namespace f4m_140c7cf70 {
extern float DAT_142c48d60;

float ReferenceEffectController_GetScale()
{
    return DAT_142c48d60;
}
}   // namespace f4m_140c7cf70

// @f4 0x140c7cf70
// ReferenceEffectController::SwitchAttachedRoot   referenceeffectcontrollers.cpp:97
namespace f4m_140c7cf80 {
class ReferenceEffectController;

// src: RTTI (slot 4 of ReferenceEffectController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_SwitchAttachedRoot(ReferenceEffectController* object)
{
}
}   // namespace f4m_140c7cf80

// @f4 0x140c7cf80
// ReferenceEffectController::GetSourcePosition   referenceeffectcontrollers.cpp:103
namespace f4m_140c7cf90 {
extern char NiPoint3_ZERO;

class BGSProcedureRangeExecState
{
public:
    const void* ReferenceEffectController_GetSourcePosition() const;
};

const void* BGSProcedureRangeExecState::ReferenceEffectController_GetSourcePosition() const
{
    return &NiPoint3_ZERO;
}
}   // namespace f4m_140c7cf90

// @f4 0x140c7cf90
// ReferenceEffectController::GetUseSourcePosition   referenceeffectcontrollers.cpp:109
namespace f4m_140c7cfa0 {
class ReferenceEffectController;

bool ReferenceEffectController_GetUseSourcePosition(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7cfa0

// @f4 0x140c7cfa0
// ReferenceEffectController::GetNoInitialFlare   referenceeffectcontrollers.cpp:115
namespace f4m_140c7cfb0 {
class ReferenceEffectController;

bool ReferenceEffectController_GetNoInitialFlare(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7cfb0

// @f4 0x140c7cfb0
// ReferenceEffectController::GetEffectPersists   referenceeffectcontrollers.cpp:121
namespace f4m_140c7cfc0 {
class ReferenceEffectController;

bool ReferenceEffectController_GetEffectPersists(const ReferenceEffectController*)
{
    return true;
}
}   // namespace f4m_140c7cfc0

// @f4 0x140c7cfc0
// ReferenceEffectController::GetGoryVisuals   referenceeffectcontrollers.cpp:127
namespace f4m_140c7cfd0 {
class ReferenceEffectController;

bool ReferenceEffectController_GetGoryVisuals(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7cfd0

// @f4 0x140c7cfd0
// ReferenceEffectController::RemoveHitEffect   referenceeffectcontrollers.cpp:133
namespace f4m_140c7cfe0 {
class ReferenceEffectController;

// src: RTTI (slot 10 of ReferenceEffectController's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_RemoveHitEffect(ReferenceEffectController* object)
{
}
}   // namespace f4m_140c7cfe0

// @f4 0x140c7cfe0
// ReferenceEffectController::GetAttachRoot   referenceeffectcontrollers.cpp:55
namespace f4m_140c7cff0 {
class Reference_140c7cff0
{
public:
    virtual void Unknown000();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0A0();
    virtual void Unknown0A8();
    virtual void Unknown0B0();
    virtual void Unknown0B8();
    virtual void Unknown0C0();
    virtual void Unknown0C8();
    virtual void Unknown0D0();
    virtual void Unknown0D8();
    virtual void Unknown0E0();
    virtual void Unknown0E8();
    virtual void Unknown0F0();
    virtual void Unknown0F8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual void Unknown150();
    virtual void Unknown158();
    virtual void Unknown160();
    virtual void Unknown168();
    virtual void Unknown170();
    virtual void Unknown178();
    virtual void Unknown180();
    virtual void Unknown188();
    virtual void Unknown190();
    virtual void Unknown198();
    virtual void Unknown1A0();
    virtual void Unknown1A8();
    virtual void Unknown1B0();
    virtual void Unknown1B8();
    virtual void Unknown1C0();
    virtual void Unknown1C8();
    virtual void Unknown1D0();
    virtual void Unknown1D8();
    virtual void Unknown1E0();
    virtual void Unknown1E8();
    virtual void Unknown1F0();
    virtual void Unknown1F8();
    virtual void Unknown200();
    virtual void Unknown208();
    virtual void Unknown210();
    virtual void Unknown218();
    virtual void Unknown220();
    virtual void Unknown228();
    virtual void Unknown230();
    virtual void Unknown238();
    virtual void Unknown240();
    virtual void Unknown248();
    virtual void Unknown250();
    virtual void Unknown258();
    virtual void Unknown260();
    virtual void Unknown268();
    virtual void Unknown270();
    virtual void Unknown278();
    virtual void Unknown280();
    virtual void Unknown288();
    virtual void Unknown290();
    virtual void Unknown298();
    virtual void Unknown2A0();
    virtual void Unknown2A8();
    virtual void Unknown2B0();
    virtual void Unknown2B8();
    virtual void Unknown2C0();
    virtual void Unknown2C8();
    virtual void Unknown2D0();
    virtual void Unknown2D8();
    virtual void Unknown2E0();
    virtual void Unknown2E8();
    virtual void Unknown2F0();
    virtual void Unknown2F8();
    virtual void Unknown300();
    virtual void Unknown308();
    virtual void Unknown310();
    virtual void Unknown318();
    virtual void Unknown320();
    virtual void Unknown328();
    virtual void Unknown330();
    virtual void Unknown338();
    virtual void Unknown340();
    virtual void Unknown348();
    virtual void Unknown350();
    virtual void Unknown358();
    virtual void Unknown360();
    virtual void Unknown368();
    virtual void Unknown370();
    virtual void Unknown378();
    virtual void Unknown380();
    virtual void Unknown388();
    virtual void Unknown390();
    virtual void Unknown398();
    virtual void Unknown3A0();
    virtual void Unknown3A8();
    virtual void Unknown3B0();
    virtual void Unknown3B8();
    virtual void Unknown3C0();
    virtual void Unknown3C8();
    virtual void Unknown3D0();
    virtual void Unknown3D8();
    virtual void Unknown3E0();
    virtual void Unknown3E8();
    virtual void Unknown3F0();
    virtual void Unknown3F8();
    virtual void Unknown400();
    virtual void Unknown408();
    virtual void Unknown410();
    virtual void Unknown418();
    virtual void Unknown420();
    virtual void Unknown428();
    virtual void Unknown430();
    virtual void Unknown438();
    virtual void Unknown440();
    virtual void Unknown448();
    virtual void Unknown450();
    virtual void Unknown458();
    virtual void* Slot460();   // 0x460
};

// src: RTTI (ReferenceEffectController, virtual slot 15)
class ReferenceEffectController
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual Reference_140c7cff0* GetTargetReference();   // 0x58

    void* ReferenceEffectController_GetAttachRoot();
};

// Forwards to the target reference's slot-140 virtual, or returns null without a target.
void* ReferenceEffectController::ReferenceEffectController_GetAttachRoot()
{
    Reference_140c7cff0* target = GetTargetReference();
    return target ? target->Slot460() : 0;
}
}   // namespace f4m_140c7cff0

// @f4 0x140c7d010
// ReferenceEffectController::GetParticleAttachExtent   referenceeffectcontrollers.cpp:139
namespace f4m_140c7d020 {
// Returns a zero value.
float ReferenceEffectController_GetParticleAttachExtent()
{
    return 0.0f;
}
}   // namespace f4m_140c7d020

// @f4 0x140c7d020
// ReferenceEffectController::GetUseParticleAttachExtent   referenceeffectcontrollers.cpp:145
namespace f4m_140c7d030 {
class ReferenceEffectController;

bool ReferenceEffectController_GetUseParticleAttachExtent(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d030

// @f4 0x140c7d030
// ReferenceEffectController::GetDoParticles   referenceeffectcontrollers.cpp:151
namespace f4m_140c7d040 {
class ReferenceEffectController;

bool ReferenceEffectController_GetDoParticles(const ReferenceEffectController*)
{
    return true;
}
}   // namespace f4m_140c7d040

// @f4 0x140c7d040
// ReferenceEffectController::GetParticlesUseLocalSpace   referenceeffectcontrollers.cpp:157
namespace f4m_140c7d050 {
class ReferenceEffectController;

bool ReferenceEffectController_GetParticlesUseLocalSpace(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d050

// @f4 0x140c7d050
// ReferenceEffectController::GetUseRootWorldRotate   referenceeffectcontrollers.cpp:163
namespace f4m_140c7d060 {
class ReferenceEffectController;

bool ReferenceEffectController_GetUseRootWorldRotate(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d060

// @f4 0x140c7d060
// ReferenceEffectController::GetIsRootActor   referenceeffectcontrollers.cpp:47
namespace f4m_140c7d070 {
// Whether the controller's target reference (its virtual at +0x58) is an actor (ACHR).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x12];
    uint8_t formType;   // 1A (ENUM_FORM_ID: 0x41 is kACHR)
};

class Actor;

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    Actor* AsActor();
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// The reference as an actor (ACHR), or null.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : NULL;
}

// src: RTTI (ReferenceEffectController); virtual slots by their vtable offset
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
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
    virtual TESObjectREFR* unknown058();

    bool ReferenceEffectController_GetIsRootActor();
};

bool ReferenceEffectController::ReferenceEffectController_GetIsRootActor()
{
    TESObjectREFR* reference = unknown058();
    if (reference && reference->AsActor())
        return true;
    return false;
}
}   // namespace f4m_140c7d070

// @f4 0x140c7d0a0
// ReferenceEffectController::GetClearWhenCellIsUnloaded   referenceeffectcontrollers.cpp:169
namespace f4m_140c7d0b0 {
class ReferenceEffectController;

bool ReferenceEffectController_GetClearWhenCellIsUnloaded(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d0b0

// @f4 0x140c7d0b0
// ReferenceEffectController::EffectShouldFaceTarget   referenceeffectcontrollers.cpp:175
namespace f4m_140c7d0c0 {
class ReferenceEffectController;

bool ReferenceEffectController_EffectShouldFaceTarget(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d0c0

// @f4 0x140c7d0c0
// ReferenceEffectController::GetFacingTarget   referenceeffectcontrollers.cpp:181
namespace f4m_140c7d0d0 {
class ReferenceEffectController;

int ReferenceEffectController_GetFacingTarget(const ReferenceEffectController*)
{
    return 0;
}
}   // namespace f4m_140c7d0d0

// @f4 0x140c7d0d0
// ReferenceEffectController::GetShaderUseParentCell   referenceeffectcontrollers.cpp:187
namespace f4m_140c7d0e0 {
class ReferenceEffectController;

bool ReferenceEffectController_GetShaderUseParentCell(const ReferenceEffectController*)
{
    return true;
}
}   // namespace f4m_140c7d0e0

// @f4 0x140c7d0e0
// ReferenceEffectController::EffectAttachesToCamera   referenceeffectcontrollers.cpp:193
namespace f4m_140c7d0f0 {
class ReferenceEffectController;

bool ReferenceEffectController_EffectAttachesToCamera(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d0f0

// @f4 0x140c7d0f0
// ReferenceEffectController::EffectRotatesWithCamera   referenceeffectcontrollers.cpp:199
namespace f4m_140c7d100 {
class ReferenceEffectController;

bool ReferenceEffectController_EffectRotatesWithCamera(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d100

// @f4 0x140c7d100
// ReferenceEffectController::GetAllowTargetRoot   referenceeffectcontrollers.cpp:63
namespace f4m_140c7d110 {
class ReferenceEffectController;

bool ReferenceEffectController_GetAllowTargetRoot(const ReferenceEffectController*)
{
    return true;
}
}   // namespace f4m_140c7d110

// @f4 0x140c7d110
// ReferenceEffectController::IsReadyForAttach   referenceeffectcontrollers.cpp:66
namespace f4m_140c7d120 {
class ReferenceEffectController;

bool ReferenceEffectController_IsReadyForAttach(const ReferenceEffectController*)
{
    return true;
}
}   // namespace f4m_140c7d120

// @f4 0x140c7d120
// ReferenceEffectController::SetWindPoint   referenceeffectcontrollers.cpp:70
namespace f4m_140c7d130 {
class ReferenceEffectController;

// src: RTTI (slot 30 of ReferenceEffectController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_SetWindPoint(ReferenceEffectController* object)
{
}
}   // namespace f4m_140c7d130

// @f4 0x140c7d130
// ReferenceEffectController::GetWindPoint   referenceeffectcontrollers.cpp:69
namespace f4m_140c7d140 {
extern char NiPoint3_ZERO;

class BGSProcedureRangeExecState
{
public:
    const void* ReferenceEffectController_GetWindPoint() const;
};

const void* BGSProcedureRangeExecState::ReferenceEffectController_GetWindPoint() const
{
    return &NiPoint3_ZERO;
}
}   // namespace f4m_140c7d140

// @f4 0x140c7d140
// ReferenceEffectController::GetAllowNo3D   referenceeffectcontrollers.cpp:217
namespace f4m_140c7d150 {
class ReferenceEffectController;

bool ReferenceEffectController_GetAllowNo3D(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d150

// @f4 0x140c7d150
// ReferenceEffectController::SaveGame   referenceeffectcontrollers.cpp:205
namespace f4m_140c7d160 {
class ReferenceEffectController;

// src: RTTI (slot 33 of ReferenceEffectController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_SaveGame(ReferenceEffectController* object)
{
}
}   // namespace f4m_140c7d160

// @f4 0x140c7d160
// ReferenceEffectController::LoadGame   referenceeffectcontrollers.cpp:211
namespace f4m_140c7d170 {
class ReferenceEffectController;

// src: RTTI (slot 34 of ReferenceEffectController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffectController_LoadGame(ReferenceEffectController* object)
{
}
}   // namespace f4m_140c7d170

// @f4 0x140c7d170
// OwnedController::GetTargetReference   referenceeffectcontrollers.cpp:326
namespace f4m_140c7d180 {
class CameraTargetHandle {
public:
    virtual void Reserved();
    virtual void Destroy();
    long referenceCount;
};

struct CameraTarget {
    char base[0x20];
    CameraTargetHandle handle;
};

struct CameraEffectController {
    char base[0x20];
    unsigned int ownerHandle;
};

extern void BSPointerHandleManagerInterface_GetSmartPointer(unsigned int* handle, CameraTarget** target);

CameraTarget* OwnedController_GetTargetReference(CameraEffectController* controller)
{
    CameraTarget* target = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer(&controller->ownerHandle, &target);

    if (target) {
        CameraTargetHandle* handle = &target->handle;
        if (((_InterlockedExchangeAdd(&handle->referenceCount, -1) - 1) & 0x3ff) == 0)
            handle->Destroy();
    }

    return target;
}
}   // namespace f4m_140c7d180

// @f4 0x140c7d1c0
// OwnedController::GetHitEffectArt   referenceeffectcontrollers.cpp:341
namespace f4m_140c7d1d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* OwnedController_GetHitEffectArt(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140c7d1d0

// @f4 0x140c7d1d0
// OwnedController::GetHitEffectShader   referenceeffectcontrollers.cpp:347
namespace f4m_140c7d1e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* OwnedController_GetHitEffectShader(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140c7d1e0

// @f4 0x140c7d1e0
// OwnedController::EffectShouldFaceTarget   referenceeffectcontrollers.cpp:353
namespace f4m_140c7d1f0 {
extern uint32_t BSUntypedPointerHandle_hNull;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool OwnedController_EffectShouldFaceTarget(char* arg0)
{
    uint32_t value1 = BSUntypedPointerHandle_hNull;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x24));
    bool value3 = value2 != value1;
    return value3;
}
}   // namespace f4m_140c7d1f0

// @f4 0x140c7d200
// OwnedController::GetFacingTarget   referenceeffectcontrollers.cpp:359
namespace f4m_140c7d210 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);

struct RefCounted_140c7d210 {
    void* vtable;
    volatile long refCount;
};

extern "C" void* OwnedController_GetFacingTarget(void* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(reinterpret_cast<uint8_t*>(self) + 0x24, &result);
    if (result != nullptr) {
        RefCounted_140c7d210* obj = reinterpret_cast<RefCounted_140c7d210*>(reinterpret_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3FF) {
        } else {
            void** vt = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(RefCounted_140c7d210*)>(vt[1])(obj);
        }
        result = *reinterpret_cast<void**>(&result);
    }
    return result;
}
}   // namespace f4m_140c7d210

// @f4 0x140c7d250
// OwnedController::GetManagerHandlesSaveLoad   referenceeffectcontrollers.cpp:366
namespace f4m_140c7d260 {
class OwnedController;

bool OwnedController_GetManagerHandlesSaveLoad(const OwnedController*)
{
    return true;
}
}   // namespace f4m_140c7d260

// @f4 0x140c7d260
// OwnedController::GetAttachRoot   referenceeffectcontrollers.cpp:314
namespace f4m_140c7d270 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* OwnedController_GetAttachRoot(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 == 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* result3 = (*reinterpret_cast<char* (***)(char*)>(arg0))[11](arg0);
        if (result3 != 0) {
            char* value4 = *reinterpret_cast<char**>(result3);
            return (*reinterpret_cast<char* (***)(char*)>(result3))[140](result3);
        }
        return result3;
    }
    return value1;
}
}   // namespace f4m_140c7d270

// @f4 0x140c7d390
// OwnedController::LoadGame   referenceeffectcontrollers.cpp:250
namespace f4m_140c7d3a0 {
// src: RTTI
class TESEffectShader : public TESForm
{
public:
    virtual ~TESEffectShader();
};

// src: RTTI
class BGSArtObject : public TESForm
{
public:
    virtual ~BGSArtObject();
};

struct Reader;

void BGSLoadGameBuffer_LoadFormID(Reader* reader, void* value);
void BGSLoadGameBuffer_LoadFormID_2(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

inline TESForm* ReadForm_140c7d3a0(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID_2(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct EffectData_140c7d3a0
{
    uint8_t          unk00[8];
    TESEffectShader* effectShader;   
    BGSArtObject*    artObject;      
    uint32_t         unk18;
    uint32_t         unk1c;
    uint32_t         unk20;
    uint32_t         unk24;
};

void OwnedController_LoadGame(EffectData_140c7d3a0* data, Reader* reader)
{
    BGSLoadGameBuffer_LoadFormID(reader, &data->unk20);

    data->effectShader = dynamic_cast<TESEffectShader*>(ReadForm_140c7d3a0(reader));
    data->artObject = dynamic_cast<BGSArtObject*>(ReadForm_140c7d3a0(reader));

    return BGSLoadGameBuffer_LoadFormID(reader, &data->unk24);
}
}   // namespace f4m_140c7d3a0

// @f4 0x140c7d540
// OwnedController::SetTargetReference   referenceeffectcontrollers.cpp:335
namespace f4m_140c7d550 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
};

extern uint32_t BSUntypedPointerHandle_hNull;

void BSPointerHandleManagerInterface_CreateHandle(uint32_t* result);

void OwnedController_SetTargetReference(Object* object, const Source* source)
{
    uint32_t field;
    if (source && (source->unknown028 & 0x3ff) == 0)
        field = BSUntypedPointerHandle_hNull;
    else
        BSPointerHandleManagerInterface_CreateHandle(&field);
    object->unknown020 = field;
}
}   // namespace f4m_140c7d550

// @f4 0x140c7d590
// OwnedCameraEffectController::OwnedCameraEffectController   referenceeffectcontrollers.cpp:283
namespace f4m_140c7d5a0 {
struct BGSArtObject;

extern uint32_t BSUntypedPointerHandle_hNull;

struct RefCountedObject {
    void* vtable;
    volatile long refCount;
    uint8_t pad10[0x18];
    uint8_t pad28[4];
    uint32_t flags;
};

extern RefCountedObject* Main_spWeatherRoot;
extern RefCountedObject* pPlayer;

struct BSPointerHandle {
    uint32_t handle;
};

extern "C" BSPointerHandle BSPointerHandleManagerInterface_CreateHandle(BSPointerHandle* result, void* object);

extern void* DAT_142c5d9b8;
extern void* DAT_142c882e8;

class OwnedController {
public:
    void* vtable;
    uint64_t unk08;
    BGSArtObject* art;
    RefCountedObject* refObject;
    uint64_t handles;
    uint8_t unk28;
};

class OwnedCameraEffectController : public OwnedController {
public:
    OwnedCameraEffectController(BGSArtObject* apArt, bool abInheritRotation);

    bool bInheritRotation;
};

extern "C" void OwnedController_UpdateAttachRootOverride(OwnedController* controller);

// src: PC_PDB_2019 0x140c7d5a0
OwnedCameraEffectController::OwnedCameraEffectController(BGSArtObject* apArt, bool abInheritRotation)
{
    OwnedController* base = this;
    RefCountedObject* ref = Main_spWeatherRoot;
    RefCountedObject* attachRoot = pPlayer;
    uint8_t inherit = abInheritRotation;

    base->vtable = &DAT_142c5d9b8;
    base->art = apArt;
    (&base->unk08)[0] = 0;
    base->refObject = ref;
    if (ref)
        _InterlockedIncrement(&ref->refCount);
    base->handles = 0;

    BSPointerHandle created;
    BSPointerHandleManagerInterface_CreateHandle(&created, 0);
    *(uint32_t*)((uint8_t*)base + 0x24) = created.handle;

    uint32_t value;
    if (attachRoot && !(attachRoot->flags & 0x3ff))
        value = BSUntypedPointerHandle_hNull;
    else {
        BSPointerHandle attachHandle;
        BSPointerHandleManagerInterface_CreateHandle(&attachHandle, attachRoot);
        value = attachHandle.handle;
    }

    *(uint32_t*)((uint8_t*)base + 0x20) = value;
    OwnedController_UpdateAttachRootOverride(base);
    base->vtable = &DAT_142c882e8;
    *(uint8_t*)((uint8_t*)base + 0x28) = inherit;
}
}   // namespace f4m_140c7d5a0

// @f4 0x140c7d650
// OwnedCameraEffectController::EffectAttachesToCamera   referenceeffectcontrollers.cpp:288
namespace f4m_140c7d660 {
class OwnedCameraEffectController;

bool OwnedCameraEffectController_EffectAttachesToCamera(const OwnedCameraEffectController*)
{
    return true;
}
}   // namespace f4m_140c7d660

// @f4 0x140c7d660
// OwnedCameraEffectController::EffectRotatesWithCamera   referenceeffectcontrollers.cpp:294
namespace f4m_140c7d670 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int OwnedCameraEffectController_EffectRotatesWithCamera(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_140c7d670

// @f4 0x140c7d670
// OwnedCameraEffectController::GetClearWhenCellIsUnloaded   referenceeffectcontrollers.cpp:300
namespace f4m_140c7d680 {
class OwnedCameraEffectController;

bool OwnedCameraEffectController_GetClearWhenCellIsUnloaded(const OwnedCameraEffectController*)
{
    return true;
}
}   // namespace f4m_140c7d680

// @f4 0x140c7d680
// OwnedCameraEffectController::SaveGame   referenceeffectcontrollers.cpp:262
namespace f4m_140c7d690 {
struct CameraEffectSaveBuffer {
    char base[8];
    unsigned char* data;
    unsigned int capacity;
    unsigned int used;
};

struct OwnedCameraEffect {
    char base[0x28];
    unsigned char state;
};

extern void BGSSaveGameBuffer_ExpandBuffer(CameraEffectSaveBuffer*, unsigned int);
extern void OwnedController_SaveGame(OwnedCameraEffect*, CameraEffectSaveBuffer*);

void OwnedCameraEffectController_SaveGame(OwnedCameraEffect* effect, CameraEffectSaveBuffer* buffer)
{
    const unsigned char state = effect->state;
    const unsigned int next = buffer->used + 1;
    if (next > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, next);

    buffer->data[buffer->used] = state;
    buffer->used = next;
    OwnedController_SaveGame(effect, buffer);
}
}   // namespace f4m_140c7d690

// @f4 0x140c7d6f0
// OwnedCameraEffectController::LoadGame   referenceeffectcontrollers.cpp:271
namespace f4m_140c7d700 {
void BGSLoadGameBuffer_LoadDataEndian(char*, char*, uint32_t, uint32_t);
void OwnedController_LoadGame(char*, char*);
extern char* Main_spWeatherRoot;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void OwnedCameraEffectController_LoadGame(char* arg0, char* arg1)
{
    BGSLoadGameBuffer_LoadDataEndian(arg1, (arg0 + 0x28), 1, 1);
    OwnedController_LoadGame(arg0, arg1);
    char* value3 = Main_spWeatherRoot;
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value4 != value3) {
        if (value3 != 0) {
            long value5 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>((arg0 + 0x18)) = value3;
        if (value4 != 0) {
            long value6 = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
            if (value6 == 0) {
                char* value7 = *reinterpret_cast<char**>(value4);
                (*reinterpret_cast<void (***)(char*)>(value4))[1](value4);
            }
        }
    }
}
}   // namespace f4m_140c7d700

// @f4 0x140c7d760
// ActiveEffectReferenceEffectController::~ActiveEffectReferenceEffectController   referenceeffectcontrollers.cpp:410
namespace f4m_140c7d770 {
// src: RTTI
class ReferenceEffectController
{
public:
    ReferenceEffectController() {}
    virtual ~ReferenceEffectController();

    void ActiveEffectReferenceEffectController_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void ReferenceEffectController::ActiveEffectReferenceEffectController_dtor()
{
    this->ReferenceEffectController::ReferenceEffectController();
}
}   // namespace f4m_140c7d770

// @f4 0x140c7d780
// ActiveEffectReferenceEffectController::SetTarget   referenceeffectcontrollers.cpp:418
namespace f4m_140c7d790 {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object with flag bits at +0x28.  src: reasoned name
struct Target {
    char unknown000[0x28];
    uint32_t flags;
};

extern Handle BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(Handle* handle, Target* target);

// An object holding a handle at +0x1c.  src: reasoned name
struct HandleHolder {
    char unknown000[0x1c];
    Handle handle;

    void ActiveEffectReferenceEffectController_SetTarget(Target* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void HandleHolder::ActiveEffectReferenceEffectController_SetTarget(Target* target)
{
    HandleHolder* self = this;
    if (target && !(target->flags & 0x3ff)) {
        self->handle = BSUntypedPointerHandle_hNull;
    } else {
        Handle made;
        BSPointerHandleManagerInterface_CreateHandle(&made, target);
        self->handle = made;
    }
}
}   // namespace f4m_140c7d790

// @f4 0x140c7d7d0
// ActiveEffectReferenceEffectController::HandleEvent   referenceeffectcontrollers.cpp:425
namespace f4m_140c7d7e0 {
// ActiveEffectReferenceEffectController_HandleEvent: calls virtual function 16 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner_140c7d7e0 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();  // 80
};

struct Object_140c7d7e0 {
    uint64_t unk00;  // 00
    Inner_140c7d7e0* inner;  // 08

    void ActiveEffectReferenceEffectController_HandleEvent();
};

void Object_140c7d7e0::ActiveEffectReferenceEffectController_HandleEvent()
{
    inner->Unk10();
}
}   // namespace f4m_140c7d7e0

// @f4 0x140c7d7f0
// ActiveEffectReferenceEffectController::GetElapsedTime   referenceeffectcontrollers.cpp:433
namespace f4m_140c7d800 {
struct Inner_140c7d800
{
    uint8_t unk00[0x78];
    float value; // 0x78
};

struct Object_140c7d800
{
    float ActiveEffectReferenceEffectController_GetElapsedTime() const;

    uint8_t unk00[0x8];
    Inner_140c7d800* inner; // 0x08
};

// Returns the inner object's value.
float Object_140c7d800::ActiveEffectReferenceEffectController_GetElapsedTime() const
{
    return inner->value;
}
}   // namespace f4m_140c7d800

// @f4 0x140c7d800
// ActiveEffectReferenceEffectController::GetScale   referenceeffectcontrollers.cpp:440
namespace f4m_140c7d810 {
uint64_t ActiveEffect_QEffectSetting(uint64_t);
uint64_t EffectSetting_IsHitEffectArtScaleOverridden(uint64_t);

extern float DAT_142c48d60;

float ActiveEffectReferenceEffectController_GetScale(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x84);
    if (!((static_cast<uint8_t>((value2 >> 12)) & 1) == 0)) {
        const uint64_t callResult1 = ActiveEffect_QEffectSetting(value1);
        const uint64_t callResult2 = EffectSetting_IsHitEffectArtScaleOverridden(callResult1);
        if (!(static_cast<uint8_t>(callResult2) != 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t callResult3 = ActiveEffect_QEffectSetting(value5);
            const float value7 = *reinterpret_cast<const float*>(callResult3 + 0x128);
            return value7;
        }
        const float value5 = DAT_142c48d60;
        return value5;
    }
    const float value3 = DAT_142c48d60;
    return value3;
}
}   // namespace f4m_140c7d810

// @f4 0x140c7d860
// ActiveEffectReferenceEffectController::SwitchAttachedRoot   referenceeffectcontrollers.cpp:456
namespace f4m_140c7d870 {
// ActiveEffectReferenceEffectController_SwitchAttachedRoot: calls virtual function 17 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner_140c7d870 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();  // 88
};

struct Object_140c7d870 {
    uint64_t unk00;  // 00
    Inner_140c7d870* inner;  // 08

    void ActiveEffectReferenceEffectController_SwitchAttachedRoot();
};

void Object_140c7d870::ActiveEffectReferenceEffectController_SwitchAttachedRoot()
{
    inner->Unk11();
}
}   // namespace f4m_140c7d870

// @f4 0x140c7d880
// ActiveEffectReferenceEffectController::GetSourcePosition   referenceeffectcontrollers.cpp:464
namespace f4m_140c7d890 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ActiveEffectReferenceEffectController_GetSourcePosition(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x40));
    return (value2 + 0xA0);
}
}   // namespace f4m_140c7d890

// @f4 0x140c7d8a0
// ActiveEffectReferenceEffectController::GetUseSourcePosition   referenceeffectcontrollers.cpp:472
namespace f4m_140c7d8b0 {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;           // 0x1A
};

class Actor_140c7d8b0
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
    virtual uint32_t GetState();       // 0x348
};

class ActiveEffect_140c7d8b0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual TESForm* GetBaseObject();   // 0x20

    bool ActiveEffect_IsCaster(TESForm* form);

    char pad08[0x40 - 0x8];
    void* data;                 // 0x40
    Actor_140c7d8b0* target;    // 0x48
};

// src: RTTI (class name)
class ActiveEffectReferenceEffectController
{
public:
    bool ActiveEffectReferenceEffectController_GetUseSourcePosition();

    void* vtable;                       // 0x00
    ActiveEffect_140c7d8b0* effect;     // 0x08
};

// Virtual slot 6: the effect is active for its (form type 0x41) base object, its target is in state 2 and it has data.
bool ActiveEffectReferenceEffectController::ActiveEffectReferenceEffectController_GetUseSourcePosition()
{
    TESForm* form = effect->GetBaseObject();
    TESForm* typed = 0;
    if (form && form->formType == 0x41)
        typed = form;
    if (effect->ActiveEffect_IsCaster(typed) && effect->target->GetState() == 2 && effect->data)
        return true;
    return false;
}
}   // namespace f4m_140c7d8b0

// @f4 0x140c7d910
// ActiveEffectReferenceEffectController::GetNoInitialFlare   referenceeffectcontrollers.cpp:483
namespace f4m_140c7d920 {
// Bit 4 of the owning active effect's flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect); the flags field is named in our own words, with a bit test of our own
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (ReferenceEffectController)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

// src: RTTI (ActiveEffectReferenceEffectController); the owner field is named in our own words
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    bool ActiveEffectReferenceEffectController_GetNoInitialFlare();

    ActiveEffect* effect;   // 008
};

bool ActiveEffectReferenceEffectController::ActiveEffectReferenceEffectController_GetNoInitialFlare()
{
    return effect->IsFlagSet(4);
}
}   // namespace f4m_140c7d920

// @f4 0x140c7d930
// ActiveEffectReferenceEffectController::GetEffectPersists   referenceeffectcontrollers.cpp:491
namespace f4m_140c7d940 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* ActiveEffect_QEffectSetting(unsigned __int64);

unsigned int ActiveEffectReferenceEffectController_GetEffectPersists(Object* apThis)
{
	Result0* r0 = ActiveEffect_QEffectSetting(apThis->u8);
	return (r0->u70 >> 0xc) & 1;
}
}   // namespace f4m_140c7d940

// @f4 0x140c7d960
// ActiveEffectReferenceEffectController::GetGoryVisuals   referenceeffectcontrollers.cpp:507
namespace f4m_140c7d970 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* ActiveEffect_QEffectSetting(unsigned __int64);

unsigned int ActiveEffectReferenceEffectController_GetGoryVisuals(Object* apThis)
{
	Result0* r0 = ActiveEffect_QEffectSetting(apThis->u8);
	return (r0->u70 >> 0xe) & 1;
}
}   // namespace f4m_140c7d970

// @f4 0x140c7d990
// ActiveEffectReferenceEffectController::RemoveHitEffect   referenceeffectcontrollers.cpp:499
namespace f4m_140c7d9a0 {
void BSSimpleList_Remove(char*, uint64_t*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActiveEffectReferenceEffectController_RemoveHitEffect(char* arg0, uint64_t arg1)
{
    uint64_t out1;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1 = arg1;
    char* value2 = *reinterpret_cast<char**>((value1 + 0x68));
    if (value2 != 0) {
        BSSimpleList_Remove(value2, &out1, 0, 0);
    }
}
}   // namespace f4m_140c7d9a0

// @f4 0x140c7d9d0
// ActiveEffectReferenceEffectController::GetTargetReference   referenceeffectcontrollers.cpp:515
namespace f4m_140c7d9e0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);

struct RefCounted_140c7d9e0 {
    void* vtable;
    volatile long refCount;
};

extern "C" void* ActiveEffectReferenceEffectController_GetTargetReference(void* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(static_cast<uint8_t*>(self) + 0x1c, &result);
    if (result != nullptr) {
        RefCounted_140c7d9e0* obj = reinterpret_cast<RefCounted_140c7d9e0*>(static_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3ff) {
        } else {
            void** vt = static_cast<void**>(obj->vtable);
            typedef void (*Fn)(void*);
            Fn fn = reinterpret_cast<Fn>(vt[1]);
            fn(obj);
        }
    }
    return result;
}
}   // namespace f4m_140c7d9e0

// @f4 0x140c7da20
// ActiveEffectReferenceEffectController::GetHitEffectArt   referenceeffectcontrollers.cpp:524
namespace f4m_140c7da30 {
// The hit effect art: none when flag bit 2 is set, otherwise the base effect's art, chosen with flag bit 12.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSArtObject)
class BGSArtObject;

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    BGSArtObject* EffectSetting_GetHitEffectArt(bool option) const;   // the effect's art for a reference
};

// A bit of a flag word.
inline bool IsBitSet(uint32_t flags, uint32_t bit)
{
    return static_cast<bool>((flags >> bit) & 1);
}

// src: RTTI (ActiveEffect); the flags field is named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* ActiveEffect_QEffectSetting() const;   // the effect's base object

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (ReferenceEffectController)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

// src: RTTI (ActiveEffectReferenceEffectController); the owner field is named in our own words
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    BGSArtObject* ActiveEffectReferenceEffectController_GetHitEffectArt();

    ActiveEffect* effect;   // 008
};

BGSArtObject* ActiveEffectReferenceEffectController::ActiveEffectReferenceEffectController_GetHitEffectArt()
{
    ActiveEffect* owner = effect;
    uint32_t flags = owner->flags;
    if (!IsBitSet(flags, 2))
        return owner->ActiveEffect_QEffectSetting()->EffectSetting_GetHitEffectArt(IsBitSet(flags, 12));
    return NULL;
}
}   // namespace f4m_140c7da30

// @f4 0x140c7da70
// ActiveEffectReferenceEffectController::GetHitEffectShader   referenceeffectcontrollers.cpp:538
namespace f4m_140c7da80 {
// The hit effect shader: none when flag bit 1 is set, otherwise the base effect's shader, chosen with flag bit 12.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESEffectShader)
class TESEffectShader;

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    TESEffectShader* EffectSetting_GetEffectShader(bool option) const;   // the effect's shader for a reference
};

// A bit of a flag word.
inline bool IsBitSet(uint32_t flags, uint32_t bit)
{
    return static_cast<bool>((flags >> bit) & 1);
}

// src: RTTI (ActiveEffect); the flags field is named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* ActiveEffect_QEffectSetting() const;   // the effect's base object

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (ReferenceEffectController)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

// src: RTTI (ActiveEffectReferenceEffectController); the owner field is named in our own words
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    TESEffectShader* ActiveEffectReferenceEffectController_GetHitEffectShader();

    ActiveEffect* effect;   // 008
};

TESEffectShader* ActiveEffectReferenceEffectController::ActiveEffectReferenceEffectController_GetHitEffectShader()
{
    ActiveEffect* owner = effect;
    uint32_t flags = owner->flags;
    if (!IsBitSet(flags, 1))
        return owner->ActiveEffect_QEffectSetting()->EffectSetting_GetEffectShader(IsBitSet(flags, 12));
    return NULL;
}
}   // namespace f4m_140c7da80

// @f4 0x140c7dac0
// ActiveEffectReferenceEffectController::GetManagerHandlesSaveLoad   referenceeffectcontrollers.cpp:585
namespace f4m_140c7dad0 {
class ActiveEffectReferenceEffectController;

bool ActiveEffectReferenceEffectController_GetManagerHandlesSaveLoad(const ActiveEffectReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7dad0

// @f4 0x140c7dad0
// ActiveEffectReferenceEffectController::EffectShouldFaceTarget   referenceeffectcontrollers.cpp:551
namespace f4m_140c7dae0 {
struct ActiveEffectReferenceEffectController;
struct Entry;
struct Node;

struct ActiveEffectReferenceEffectController
{
    bool EffectShouldFaceTarget();

    uint8_t unknown000[0x8];
    void* unknown008;
};

struct Entry
{
    uint8_t unknown000[0x138];
    Node* unknown138;
};

struct Node
{
    uint8_t unknown000[0x30];
    uint8_t unknown030;
};

Entry* ActiveEffect_QEffectSetting(void*);  // ActiveEffect::QEffectSetting (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, class names)
bool ActiveEffectReferenceEffectController::EffectShouldFaceTarget()
{
    Entry* entry;

    if (this->unknown008 != NULL)
    {
        entry = ActiveEffect_QEffectSetting(this->unknown008);
        if (entry != NULL)
        {
            entry = ActiveEffect_QEffectSetting(this->unknown008);
            if (entry->unknown138 != 0)
            {
                entry = ActiveEffect_QEffectSetting(this->unknown008);
                if ((entry->unknown138->unknown030 & 1) != 0)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_140c7dae0

// @f4 0x140c7db30
// ActiveEffectReferenceEffectController::GetFacingTarget   referenceeffectcontrollers.cpp:558
namespace f4m_140c7db40 {
class ActiveEffectReferenceEffectController;

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class EffectHandleRefObject {
public:
    virtual ~EffectHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct EffectTargetReference {
    uint8_t unk00[0x20];
    EffectHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct EffectTargetPointer {
    EffectTargetReference* object;

    // src: modding community (the reference's handle reference released without clearing the pointer)
    void Release()
    {
        if (object) {
            EffectHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct EffectRefHandle {
    uint32_t value;

    EffectRefHandle(uint32_t handle) : value(handle) {}
    EffectRefHandle(const EffectRefHandle& other) : value(other.value) {}
};

// src: reasoned layout from this function: the active effect, its target's handle at +0x38
struct ControllerActiveEffectView {
    uint8_t unk00[0x38];
    uint32_t targetHandle;  // 38
};

// src: RTTI (.?AVActiveEffectReferenceEffectController@@); fields from this function
struct ActiveEffectControllerView {
    void* vtable;
    ControllerActiveEffectView* effect;  // 08
};

extern uint32_t BSUntypedPointerHandle_hNull;  // the null reference handle
bool BSPointerHandleManagerInterface_GetSmartPointer_2(const EffectRefHandle& handle, EffectTargetPointer& reference) throw();  // looks the handle up (modding community: LookupREFRByHandle)

// src: RTTI (slot 24 of ActiveEffectReferenceEffectController's vtable); the function's name is not known. Returns
// the reference the effect is on, looked up from the effect's target handle (the null handle without an effect).
EffectTargetReference* ActiveEffectReferenceEffectController_GetFacingTarget(ActiveEffectControllerView* controller)
{
    EffectRefHandle handle = controller->effect ? EffectRefHandle(controller->effect->targetHandle) : EffectRefHandle(BSUntypedPointerHandle_hNull);
    EffectTargetPointer reference;
    reference.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, reference);
    reference.Release();
    return reference.object;
}
}   // namespace f4m_140c7db40

// @f4 0x140c7dbb0
// ActiveEffectReferenceEffectController::SetWindPoint   referenceeffectcontrollers.cpp:567
namespace f4m_140c7dbc0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void ActiveEffectReferenceEffectController_SetWindPoint(TargetStruct* dest, SourceStruct* src)
{
    dest->unk10 = src->unk00;
    dest->unk14 = src->unk04;
    dest->unk18 = src->unk08;
}
}   // namespace f4m_140c7dbc0

// @f4 0x140c7dbd0
// ActiveEffectReferenceEffectController::GetWindPoint   referenceeffectcontrollers.cpp:564
namespace f4m_140c7dbe0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* ActiveEffectReferenceEffectController_GetWindPoint(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140c7dbe0

// @f4 0x140c7dbe0
// ActiveEffectReferenceEffectController::GetAllowNo3D   referenceeffectcontrollers.cpp:596
namespace f4m_140c7dbf0 {
class NiAVObject;
class TESObjectREFR
{
public:
    virtual void vfn000() {} virtual void vfn001() {} virtual void vfn002() {} virtual void vfn003() {}
    virtual void vfn004() {} virtual void vfn005() {} virtual void vfn006() {} virtual void vfn007() {}
    virtual void vfn008() {} virtual void vfn009() {} virtual void vfn010() {} virtual void vfn011() {}
    virtual void vfn012() {} virtual void vfn013() {} virtual void vfn014() {} virtual void vfn015() {}
    virtual void vfn016() {} virtual void vfn017() {} virtual void vfn018() {} virtual void vfn019() {}
    virtual void vfn020() {} virtual void vfn021() {} virtual void vfn022() {} virtual void vfn023() {}
    virtual void vfn024() {} virtual void vfn025() {} virtual void vfn026() {} virtual void vfn027() {}
    virtual void vfn028() {} virtual void vfn029() {} virtual void vfn030() {} virtual void vfn031() {}
    virtual void vfn032() {} virtual void vfn033() {} virtual void vfn034() {} virtual void vfn035() {}
    virtual void vfn036() {} virtual void vfn037() {} virtual void vfn038() {} virtual void vfn039() {}
    virtual void vfn040() {} virtual void vfn041() {} virtual void vfn042() {} virtual void vfn043() {}
    virtual void vfn044() {} virtual void vfn045() {} virtual void vfn046() {} virtual void vfn047() {}
    virtual void vfn048() {} virtual void vfn049() {} virtual void vfn050() {} virtual void vfn051() {}
    virtual void vfn052() {} virtual void vfn053() {} virtual void vfn054() {} virtual void vfn055() {}
    virtual void vfn056() {} virtual void vfn057() {} virtual void vfn058() {} virtual void vfn059() {}
    virtual void vfn060() {} virtual void vfn061() {} virtual void vfn062() {} virtual void vfn063() {}
    virtual void vfn064() {} virtual void vfn065() {} virtual void vfn066() {} virtual void vfn067() {}
    virtual void vfn068() {} virtual void vfn069() {} virtual void vfn070() {} virtual void vfn071() {}
    virtual void vfn072() {} virtual void vfn073() {} virtual void vfn074() {} virtual void vfn075() {}
    virtual void vfn076() {} virtual void vfn077() {} virtual void vfn078() {} virtual void vfn079() {}
    virtual void vfn080() {} virtual void vfn081() {} virtual void vfn082() {} virtual void vfn083() {}
    virtual void vfn084() {} virtual void vfn085() {} virtual void vfn086() {} virtual void vfn087() {}
    virtual void vfn088() {} virtual void vfn089() {} virtual void vfn090() {} virtual void vfn091() {}
    virtual void vfn092() {} virtual void vfn093() {} virtual void vfn094() {} virtual void vfn095() {}
    virtual void vfn096() {} virtual void vfn097() {} virtual void vfn098() {} virtual void vfn099() {}
    virtual void vfn100() {} virtual void vfn101() {} virtual void vfn102() {} virtual void vfn103() {}
    virtual void vfn104() {} virtual void vfn105() {} virtual void vfn106() {} virtual void vfn107() {}
    virtual void vfn108() {} virtual void vfn109() {} virtual void vfn110() {} virtual void vfn111() {}
    virtual void vfn112() {} virtual void vfn113() {} virtual void vfn114() {} virtual void vfn115() {}
    virtual void vfn116() {} virtual void vfn117() {} virtual void vfn118() {} virtual void vfn119() {}
    virtual void vfn120() {} virtual void vfn121() {} virtual void vfn122() {} virtual void vfn123() {}
    virtual void vfn124() {} virtual void vfn125() {} virtual void vfn126() {} virtual void vfn127() {}
    virtual void vfn128() {} virtual void vfn129() {} virtual void vfn130() {} virtual void vfn131() {}
    virtual void vfn132() {} virtual void vfn133() {} virtual void vfn134() {} virtual void vfn135() {}
    virtual void vfn136() {} virtual void vfn137() {} virtual void vfn138() {} virtual void vfn139() {}
    virtual NiAVObject* Get3D() const;
};

class MagicTarget
{
public:
    struct AddTargetData;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
};

class ActiveEffect
{
public:
    MagicTarget* GetTarget() const { return target; }

private:
    char pad[0x58];
    MagicTarget* target;
};

class ActiveEffectReferenceEffectController
{
public:
    virtual bool GetAllowNo3D() const;

private:
    ActiveEffect* effect;
};

// src: PC_PDB_2019 0x140c7dbf0
bool ActiveEffectReferenceEffectController::GetAllowNo3D() const
{
    if (effect && effect->GetTarget())
    {
        TESObjectREFR* target = effect->GetTarget()->GetTargetStatsObject();
        if (!target)
            return false;
        if (target->Get3D())
            return true;
    }
    return false;
}
}   // namespace f4m_140c7dbf0

// @f4 0x140c7dca0
// ActiveEffectReferenceEffectController::LoadGame   referenceeffectcontrollers.cpp:579
namespace f4m_140c7dcb0 {
void BGSLoadGameBuffer_LoadFormID(void* arg, uint32_t* handle);

// src: RTTI (ActiveEffectReferenceEffectController, virtual function slot 34)
struct ActiveEffectReferenceEffectController {
    virtual void ActiveEffectReferenceEffectController_LoadGame(void* arg);

    uint8_t pad08[0x14];
    uint32_t targetHandle;
};

// Passes the argument and this controller's reference handle on to the shared handler.
void ActiveEffectReferenceEffectController::ActiveEffectReferenceEffectController_LoadGame(void* arg)
{
    BGSLoadGameBuffer_LoadFormID(arg, &targetHandle);
}
}   // namespace f4m_140c7dcb0

// @f4 0x140c7dcc0
// WeaponEnchantmentController::WeaponEnchantmentController   referenceeffectcontrollers.cpp:633
namespace f4m_140c7dcd0 {
struct Inner_140c7dcd0
{
    char pad00[0x20];
    void* field20;          // 0x20
    void* field28;          // 0x28
};

struct Object_140c7dcd0
{
    char pad00[0xb0];
    void* fieldB0;          // 0xb0
    char padb8[0x130 - 0xb8];
    void* field130;         // 0x130
    char pad138[8];
    Inner_140c7dcd0* inner; // 0x140
};

class Actor_140c7dcd0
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
    virtual bool IsPlayer();    // 0x470
};

Object_140c7dcd0* MagicItem_GetAVEffect(void* handle) throw();

extern Actor_140c7dcd0* TESObjectREFR_pPlayerRefr;

class WeaponEnchantmentController
{
public:
    WeaponEnchantmentController(void* owner, Actor_140c7dcd0* actor, void* handle);
    virtual ~WeaponEnchantmentController();

    void* owner;            // 0x08
    Actor_140c7dcd0* actor; // 0x10
    void* value18;          // 0x18
    void* value20;          // 0x20
    void* value28;          // 0x28
    void* value30;          // 0x30
    bool flag38;            // 0x38
};

WeaponEnchantmentController::WeaponEnchantmentController(void* ownerArg, Actor_140c7dcd0* actorArg, void* handle)
    : owner(ownerArg), actor(actorArg), value28(0), value30(0)
{
    Object_140c7dcd0* object = MagicItem_GetAVEffect(handle);
    value18 = object ? (object->inner ? object->inner->field28 : object->fieldB0) : 0;
    value20 = object ? (object->inner ? object->inner->field20 : object->field130) : 0;
    flag38 = actorArg && actorArg == TESObjectREFR_pPlayerRefr && actorArg->IsPlayer();
}
}   // namespace f4m_140c7dcd0

// @f4 0x140c7ddb0
// WeaponEnchantmentController::GetTargetReference   referenceeffectcontrollers.cpp:765
namespace f4m_140c7ddc0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* WeaponEnchantmentController_GetTargetReference(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140c7ddc0

// @f4 0x140c7ddc0
// WeaponEnchantmentController::GetHitEffectArt   referenceeffectcontrollers.cpp:771
namespace f4m_140c7ddd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* WeaponEnchantmentController_GetHitEffectArt(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_140c7ddd0

// @f4 0x140c7ddd0
// WeaponEnchantmentController::GetHitEffectShader   referenceeffectcontrollers.cpp:777
namespace f4m_140c7dde0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* WeaponEnchantmentController_GetHitEffectShader(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140c7dde0

// @f4 0x140c7dde0
// WeaponEnchantmentController::GetManagerHandlesSaveLoad   referenceeffectcontrollers.cpp:783
namespace f4m_140c7ddf0 {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetManagerHandlesSaveLoad(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace f4m_140c7ddf0

// @f4 0x140c7ddf0
// WeaponEnchantmentController::GetAttachRoot   referenceeffectcontrollers.cpp:735
namespace f4m_140c7de00 {
// src: PC_PDB_2019 0x140c7de00
// WeaponEnchantmentController::GetAttachRoot -- virtual function slot 15.

class TESObjectWEAP;
class BGSEquipSlot;
class NiAVObject;

namespace MagicSystem { enum CastingSource { kCastingSource_Default = 0 }; }

class BGSEquipIndex { public: unsigned int value; };

class RefObj {
public:
    void** vptr;
    volatile long refCount;
};

template <class T> class BGSObjectInstanceT {
public:
    T*       ptr;      // +0x00
    RefObj*  refObj;   // +0x08
    ~BGSObjectInstanceT()
    {
        RefObj* r = refObj;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            ((void (*)(RefObj*, unsigned int))r->vptr[0])(r, 1);
    }
    operator T*() const { return ptr; }
};

class TESObjectREFR {
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* slot) const;
};

class Actor : public TESObjectREFR {
public:
    const BGSEquipSlot* GetMagicEquipSlot(MagicSystem::CastingSource src) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex idx) const;
};

extern "C" { extern void* const TESObjectREFR_pPlayerRefr; }

class WeaponEnchantmentController {
public:
    virtual NiAVObject* GetAttachRoot() const;
private:
    void SetAttachRoot();
    void*         pCaster;        // +0x08
    Actor*        pTarget;        // +0x10
    void*         pShader;        // +0x18
    void*         pArt;           // +0x20
    NiAVObject*   pAttachRoot;    // +0x28
    void*         pLastWeapon;    // +0x30
    bool          bFirstPerson;   // +0x38
};

NiAVObject* WeaponEnchantmentController::GetAttachRoot() const
{
    void** casterVt = *(void***)pCaster;
    int source = ((int (*)(void*))casterVt[0xb0 / 8])(pCaster);

    Actor* target = pTarget;
    const BGSEquipSlot* slot = target->GetMagicEquipSlot((MagicSystem::CastingSource)source);
    TESObjectWEAP* weapon = target->GetCurrentWeapon(target->GetEquipIndex(slot));

    if (!weapon || weapon != pLastWeapon)
        ((WeaponEnchantmentController*)this)->pAttachRoot = 0;

    bool firstPerson = (pTarget == TESObjectREFR_pPlayerRefr) && !((bool (*)(void*))(*(void***)pTarget)[0x470 / 8])(pTarget);

    if (!pAttachRoot || firstPerson != bFirstPerson)
        ((WeaponEnchantmentController*)this)->SetAttachRoot();

    return pAttachRoot;
}
}   // namespace f4m_140c7de00

// @f4 0x140c7dff0
// WeaponEnchantmentController::GetUseParticleAttachExtent   referenceeffectcontrollers.cpp:789
namespace f4m_140c7e000 {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetUseParticleAttachExtent(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace f4m_140c7e000

// @f4 0x140c7e000
// WeaponEnchantmentController::GetDoParticles   referenceeffectcontrollers.cpp:676
namespace f4m_140c7e010 {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetDoParticles(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace f4m_140c7e010

// @f4 0x140c7e010
// WeaponEnchantmentController::GetParticlesUseLocalSpace   referenceeffectcontrollers.cpp:795
namespace f4m_140c7e020 {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetParticlesUseLocalSpace(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace f4m_140c7e020

// @f4 0x140c7e020
// WeaponEnchantmentController::GetUseRootWorldRotate   referenceeffectcontrollers.cpp:801
namespace f4m_140c7e030 {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetUseRootWorldRotate(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace f4m_140c7e030

// @f4 0x140c7e030
// WeaponEnchantmentController::GetIsRootActor   referenceeffectcontrollers.cpp:813
namespace f4m_140c7e040 {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetIsRootActor(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace f4m_140c7e040

// @f4 0x140c7e040
// WeaponEnchantmentController::GetShaderUseParentCell   referenceeffectcontrollers.cpp:807
namespace f4m_140c7e050 {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetShaderUseParentCell(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace f4m_140c7e050

// @f4 0x140c7e050
// WeaponEnchantmentController::GetAllowTargetRoot   referenceeffectcontrollers.cpp:755
namespace f4m_140c7e060 {
class WeaponEnchantmentController;

bool WeaponEnchantmentController_GetAllowTargetRoot(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace f4m_140c7e060

// @f4 0x140c7e060
// WeaponEnchantmentController::IsReadyForAttach   referenceeffectcontrollers.cpp:759
namespace f4m_140c7e070 {
struct Object;
class Type1_28;
struct Result0;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

class Type1_28
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual Result0* V4();
};

struct Result0
{
	char pad00[0x134];
	unsigned short u134;
};



unsigned char WeaponEnchantmentController_IsReadyForAttach(Object* apThis)
{
	Type1_28* v0 = apThis->p28;
	if (v0)
	{
	Result0* r0 = v0->V4();
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u134)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c7e070

// @f4 0x140c7e0a0
// WeaponEnchantmentController::SetAttachRoot   referenceeffectcontrollers.cpp:687
namespace f4m_140c7e0b0 {
typedef uint64_t code_t(...);

extern void* TESObjectREFR_pPlayerRefr;
extern int BGSEquipIndex_DEFAULT;
extern "C" uint64_t TESObjectREFR_GetEquipIndex(uint64_t, uint64_t, uint64_t);
extern "C" uint64_t Actor_GetCurrentWeapon(uint64_t, uint64_t, uint32_t);
extern "C" uint64_t Actor_GetMagicEquipSlot(uint64_t, uint64_t);
extern "C" uint64_t AIProcess_GetWeaponBone(uint64_t, uint64_t, uint64_t, int);
extern "C" uint64_t AIProcess_GetTorchBone(uint64_t, uint64_t);
extern "C" uint64_t BSShaderUtil_FindBloodDecalGeometry(uint64_t);

void WeaponEnchantmentController_SetAttachRoot(int64_t a1)
{
  uint32_t u4;
  uint64_t u9;
  uint64_t u6;
  uint64_t u8;
  uint64_t *pu7;
  int64_t *pl8;
  int64_t l2;
  int64_t l10;
  int64_t *pl11;
  int iFirstPerson;
  uint64_t *sp;
  uint8_t h8 [8];
  struct { uint8_t m0[8]; uint64_t * m8; } s18;

  u4 = (uint32_t)((**(code_t **)(**(int64_t **)(a1 + 8) + 0xb0))(*(int64_t **)(a1 + 8)));
  u9 = *(uint64_t *)(a1 + 0x10);
  u6 = Actor_GetMagicEquipSlot(u9,u4);
  pu7 = (uint64_t *)TESObjectREFR_GetEquipIndex(u9,(uint64_t)(h8),u6);
  pl8 = (int64_t *)Actor_GetCurrentWeapon(u9,(uint64_t)(s18.m0),*(uint32_t *)pu7);
  iFirstPerson = 1;
  l2 = *pl8;
  sp = s18.m8;
  if (sp != (uint64_t *)0x0) {
    if (_InterlockedDecrement((long *)(sp + 1)) == 0) {
      (**(code_t **)*sp)(sp,iFirstPerson);
    }
  }
  if (l2 == 0) {
    return;
  }
  pl8 = *(int64_t **)(a1 + 0x10);
  l10 = pl8[0x60];
  if ((pl8 != (int64_t *)TESObjectREFR_pPlayerRefr) || ((char)((**(code_t **)(*pl8 + 0x470))(pl8)) != '\0')) {
    iFirstPerson = 0;
  }
  *(uint8_t *)(a1 + 0x38) = (uint8_t)iFirstPerson;
  if ((*(char *)(l2 + 0x2cf) == '\a') || ((int)((**(code_t **)(**(int64_t **)(a1 + 8) + 0xb0))(*(int64_t **)(a1 + 8))) == 0)) {
    u8 = (**(code_t **)(**(int64_t **)(a1 + 0x10) + 0x508))(*(int64_t **)(a1 + 0x10),*(uint8_t *)(a1 + 0x38));
    pl8 = (int64_t *)AIProcess_GetTorchBone(l10,u8);
  }
  else {
    u8 = (**(code_t **)(**(int64_t **)(a1 + 0x10) + 0x508))(*(int64_t **)(a1 + 0x10),*(uint8_t *)(a1 + 0x38));
    pl8 = (int64_t *)AIProcess_GetWeaponBone(l10,*(uint64_t *)(a1 + 0x10),u8,BGSEquipIndex_DEFAULT);
  }
  if (pl8 == (int64_t *)0x0) {
    return;
  }
  l10 = (**(code_t **)(*pl8 + 0x20))(pl8);
  if (l10 == 0) {
    return;
  }
  if (*(short *)(l10 + 0x134) == 0) {
    return;
  }
  if ((*(uint8_t *)(*(int64_t *)(a1 + 0x18) + 0xeb) & 1) != 0) {
    pl11 = (int64_t *)BSShaderUtil_FindBloodDecalGeometry((uint64_t)(pl8));
    if (pl11 != (int64_t *)0x0) {
      pl8 = pl11;
    }
  }
  else {
    pl8 = (int64_t *)(*(int64_t *)(*(int64_t *)(l10 + 0x128)));
  }
  ((int64_t **)a1)[5] = pl8;
  ((int64_t **)a1)[6] = (int64_t *)(l2);
  return;
}
}   // namespace f4m_140c7e0b0

// @f4 0x140c7e210
// SkyEffectController::~SkyEffectController   referenceeffectcontrollers.cpp:848
namespace f4m_140c7e220 {
// The destructor of ReferenceEffectController: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
};

ReferenceEffectController::~ReferenceEffectController()
{
}
}   // namespace f4m_140c7e220

// @f4 0x140c7e230
// SkyEffectController::GetTargetReference   referenceeffectcontrollers.cpp:844
namespace f4m_140c7e240 {
// A global singleton pointer.
extern void* pPlayer;

// Returns the singleton stored at pPlayer.
void* SkyEffectController_GetTargetReference()
{
    return pPlayer;
}
}   // namespace f4m_140c7e240

// @f4 0x140c7e240
// SkyEffectController::GetHitEffectArt   referenceeffectcontrollers.cpp:832
namespace f4m_140c7e250 {
void Sky_GetCurrentEffectArt();

void SkyEffectController_GetHitEffectArt(void)
{
    Sky_GetCurrentEffectArt();
    return;
}
}   // namespace f4m_140c7e250

// @f4 0x140c7e250
// SkyEffectController::GetHitEffectShader   referenceeffectcontrollers.cpp:855
namespace f4m_140c7e260 {
class SkyEffectController;

int SkyEffectController_GetHitEffectShader(const SkyEffectController*)
{
    return 0;
}
}   // namespace f4m_140c7e260

// @f4 0x140c7e260
// SkyEffectController::GetManagerHandlesSaveLoad   referenceeffectcontrollers.cpp:861
namespace f4m_140c7e270 {
class SkyEffectController;

bool SkyEffectController_GetManagerHandlesSaveLoad(const SkyEffectController*)
{
    return false;
}
}   // namespace f4m_140c7e270

// @f4 0x140c7e270
// SkyEffectController::EffectAttachesToCamera   referenceeffectcontrollers.cpp:867
namespace f4m_140c7e280 {
class SkyEffectController;

bool SkyEffectController_EffectAttachesToCamera(const SkyEffectController*)
{
    return true;
}
}   // namespace f4m_140c7e280

// @f4 0x140c7e280
// SkyEffectController::EffectRotatesWithCamera   referenceeffectcontrollers.cpp:836
namespace f4m_140c7e290 {
void Sky_ReferenceEffectRotatesWithCamera();

void SkyEffectController_EffectRotatesWithCamera(void)
{
    Sky_ReferenceEffectRotatesWithCamera();
    return;
}
}   // namespace f4m_140c7e290

// @f4 0x140c7e290
// SkyEffectController::RemoveHitEffect   referenceeffectcontrollers.cpp:840
namespace f4m_140c7e2a0 {
extern void Sky_RemoveReferenceEffect(void* value);

void SkyEffectController_RemoveHitEffect(void*, void* value)
{
    Sky_RemoveReferenceEffect(value);
}
}   // namespace f4m_140c7e2a0

// @f4 0x140c7e2a0
// SkyEffectController::GetAttachRoot   referenceeffectcontrollers.cpp:874
namespace f4m_140c7e2b0 {
extern void* Main_spWeatherRoot;

void* SkyEffectController_GetAttachRoot()
{
    return Main_spWeatherRoot;
}
}   // namespace f4m_140c7e2b0

// @f4 0x140c7e2b0
// <lambda_4378a6d9406f203405bf7e182d769766>::<lambda_4378a6d9406f203405bf7e182d769766>   aiprocess.h:1380
namespace f4m_140c7e2c0 {
void* lambda_4378a6d9_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140c7e2c0

// @f4 0x140c7e2c0
// <lambda_4378a6d9406f203405bf7e182d769766>::operator()   aiprocess.h:1380
namespace f4m_140c7e2d0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_4378a6d9_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140c7e2d0

// @f4 0x140c7e2f0
// <lambda_c95dfff99c0efe56c66f5d5a0f1723d3>::operator()   aiprocess.h:1395
namespace f4m_140c7e300 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_c95dfff9_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140c7e300

// @f4 0x140c7e3a0
// <lambda_1f6f58d3de49e2ea014182caf7dc0b0f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7e3b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1f6f58d3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7e3b0

// @f4 0x140c7e420
// <lambda_97fe5ed8885d7a41333fcc1d9a08173e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7e430 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_97fe5ed8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7e430

// @f4 0x140c7e4a0
// <lambda_185ae8eb9c8071d873aa49edc2905939>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7e4b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_185ae8eb_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7e4b0

// @f4 0x140c7e530
// <lambda_ce1d5d8c02d15b82e8b5d110107085f4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7e540 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ce1d5d8c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c7e540

// @f4 0x140c7e580
// <lambda_ce1d5d8c02d15b82e8b5d110107085f4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7e590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ce1d5d8c(ManagedObject* const& object)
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
}   // namespace f4m_140c7e590

// @f4 0x140c7e600
// <lambda_8960c764f5d75001b6e4a4d6e263a922>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7e610 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8960c764_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c7e610

// @f4 0x140c7e620
// <lambda_8960c764f5d75001b6e4a4d6e263a922>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7e630 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_8960c764(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c7e630

// @f4 0x140c7e670
// <lambda_6c8ebaaf6cfa2f107a17371c18022a56>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7e680 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c7e680 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c7e680 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c7e680* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c7e680* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_6c8ebaaf_op_call(void* context, Entry140c7e680** item)
{
    EntryManager140c7e680* manager = DAT_1458cd0a0;
    Entry140c7e680* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c7e680

// @f4 0x140c7e6c0
// <lambda_6c8ebaaf6cfa2f107a17371c18022a56>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7e6d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6c8ebaaf(ManagedObject* const& object)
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
}   // namespace f4m_140c7e6d0

// @f4 0x140c7e740
// <lambda_292abc07d86aaeee0f97c6f83e6b844b>::operator()   aiprocess.h:1441
namespace f4m_140c7e750 {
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
int lambda_292abc07_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c7e750

// @f4 0x140c7e780
// <lambda_90a6dff4da6b49bf435fafe8d36f0b86>::operator()   aiprocess.h:1453
namespace f4m_140c7e790 {
void BSTArray_Add_2(void* apArg1);

int lambda_90a6dff4_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140c7e790

// @f4 0x140c7e7c0
// <lambda_5c2f1f68b4ae65c2fb22511d09163b3f>::operator()   aiprocess.h:1441
namespace f4m_140c7e7d0 {
struct Form_140c7e7d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140c7e7d0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140c7e7d0** form);

struct Functor_140c7e7d0
{
    const uint8_t* formType;
    Collector_140c7e7d0** collector;

    uint32_t operator()(Form_140c7e7d0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_5c2f1f68_op_call(Functor_140c7e7d0* self, Form_140c7e7d0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140c7e7d0

// @f4 0x140c7e7f0
// BGSLoadGameBuffer::LoadFormID<TESEffectShader>   bgsloadgamebuffer.h:123
namespace f4m_140c7e800 {
// src: RTTI
class TESEffectShader : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESEffectShader; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_3(Reader* reader, TESEffectShader** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID_2(reader, &formID);
    *out = dynamic_cast<TESEffectShader*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140c7e800

// @f4 0x140c7e850
// WeaponEnchantmentController::`scalar deleting destructor'
namespace f4m_140c7e860 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVReferenceEffectController@@)
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController() {}
};

// src: RTTI (.?AVWeaponEnchantmentController@@)
class WeaponEnchantmentController : public ReferenceEffectController {
public:
    virtual ~WeaponEnchantmentController() {}
};

// src: RTTI (slot 0 of WeaponEnchantmentController's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponEnchantmentController* object, unsigned int flags)
{
    object->WeaponEnchantmentController::~WeaponEnchantmentController();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c7e860

// @f4 0x140c7e8e0
// BSSimpleList<ReferenceEffect *>::Remove   bssimplelist.inl:125
namespace f4m_140c7e8f0 {
struct ListNode {
    void* item;
    ListNode* next;
};

void BSSimpleList_dtor(ListNode* node);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void BSSimpleList_Remove(ListNode* list, void** itemPointer, NodeCallback callback, void* context)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (callback) {
                callback(second, context);
                return;
            }
            BSSimpleList_dtor(second);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (callback) {
            callback(node, context);
            return;
        }
        BSSimpleList_dtor(node);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_140c7e8f0

// @f4 0x140c7ea10
// ActiveEffect::RemoveHitEffect   activeeffect.h:231
namespace f4m_140c7ea20 {
struct Object;

struct Object
{
	char pad00[0x68];
	unsigned __int64 u68;
};

void BSSimpleList_Remove(unsigned __int64, void*, unsigned int, unsigned int);

void ActiveEffect_RemoveHitEffect(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u68;
	if (v0)
	{
	BSSimpleList_Remove(v0, &auiArg1, 0, 0);
	}
}
}   // namespace f4m_140c7ea20

// @f4 0x142a97ed0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a97ee0 {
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
}   // namespace f4m_142a97ee0

// @f4 0x142a97f00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a97f10 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a97f10

// @f4 0x142a97f10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a97f20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a97f20

// @f4 0x142a97f20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a97f30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a97f30

// @f4 0x142a97f30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a97f40 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a97f40

// @f4 0x142a97f40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a97f50 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a97f50

// @f4 0x142a97f50
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142a97f60 {
void atexit_f(void (*)());
void BSAttachTechniques_destroy_AttachTechniqueM();

void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142a97f60

// @f4 0x142a97f60
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a97f70 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a97f70

// @f4 0x142a97f80
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a97f90 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a97f90

// @f4 0x142a97fa0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a97fb0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a97fb0

// @f4 0x142a97fb0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a97fc0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a97fc0

// @f4 0x142a97fd0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a97fe0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a97fe0

// @f4 0x142a97ff0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a98000 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a98000

// @f4 0x142a98010
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a98020 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a98020

// @f4 0x142a98030
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a98040 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a98040

// @f4 0x142a98050
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a98060 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6ad14;
extern float DAT_145a6ad18;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6ad14 = fBS2HkScaleSC_f;
	DAT_145a6ad18 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a98060

// @f4 0x142a98080
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a98090 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6ad04;
extern float DAT_145a6ad08;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6ad04 = fHk2BSScaleSC;
	DAT_145a6ad08 = fHk2BSScaleSC;
}
}   // namespace f4m_142a98090

// @f4 0x142bd5dc0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5dd0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd5dd0

// @f4 0x142bd5e20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5e30

// @f4 0x142bd5e30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd5e40

// @f4 0x142bd5e40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd5e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5e50

// @f4 0x142bd5e50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5e60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd5e60

// @f4 0x142bd5e60
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bd5e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143787558;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_143787558); }
}   // namespace f4m_142bd5e70
