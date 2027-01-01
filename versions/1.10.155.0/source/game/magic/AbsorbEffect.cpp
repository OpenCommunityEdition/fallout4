#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140c4c770
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140c4c780 {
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
}   // namespace f4m_140c4c780

// @f4 0x140c4c790
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140c4c7a0 {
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
}   // namespace f4m_140c4c7a0

// @f4 0x140c4c7d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140c4c7e0 {
// mov eax, dword ptr [rdx]. // src: reasoned name

void* lambda_3917b636_ctor(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)self + 0) = *(int*)((char*)a2 + 0);
    return self;
}
}   // namespace f4m_140c4c7e0

// @f4 0x140c4c7e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c4c7f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4c7f0

// @f4 0x140c4c830
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c4c840 {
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
}   // namespace f4m_140c4c840

// @f4 0x140c4c880
// AbsorbEffect::AbsorbEffect   absorbeffect.cpp:47
namespace f4m_140c4c890 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void ValueModifierEffect_ctor(ConstructedObject* object);

extern const char DAT_142d2cd88;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* AbsorbEffect_ctor(ConstructedObject* object)
{
    ValueModifierEffect_ctor(object);
    object->vtable = &DAT_142d2cd88;
    return object;
}
}   // namespace f4m_140c4c890

// @f4 0x140c4c8b0
// AbsorbEffect::Instantiate   absorbeffect.cpp:56
namespace f4m_140c4c8c0 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2cd88[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c4c8c0_Tls {
    uint32_t prev;
    _140c4c8c0_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c4c8c0_Tls() { etMemContextS = prev; }
};

struct _140c4c8c0_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c4c8c0(void* a, void* b, void* c) {
    _140c4c8c0_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c4c8c0_Obj* obj = (_140c4c8c0_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2cd88;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c4c8c0

// @f4 0x140c4c970
// AbsorbEffect::ModifyOnStart   absorbeffect.cpp:64
namespace f4m_140c4c980 {
class AbsorbEffect;
class ActiveEffect;
class ValueModifierEffect;
class AbsorbEffect {
protected:
    virtual void ModifyOnStart();
};
class ActiveEffect {
public:
    float GetMagnitude() const;
};
class ValueModifierEffect {
    friend class AbsorbEffect;
protected:
    virtual void ModifyOnStart();
};

bool BSPointerHandleManagerInterface_GetSmartPointer(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

// src: PC_PDB_2019 0x140c4c980
void AbsorbEffect::ModifyOnStart()
{
    uint8_t *self = (uint8_t *)this;
    int64_t v3;
    struct { int64_t v; } w_v4;
    float v5;
    uint32_t home_8;
    int64_t home_10;

    ((ValueModifierEffect *)((uint8_t *)self))->ValueModifierEffect::ModifyOnStart();
    home_8 = *(uint32_t *)(self + 0x38);
    home_10 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer((uint8_t *)&home_8, (uint8_t *)&home_10);
    v3 = *(int64_t *)self;
    v5 = ((ActiveEffect *)((uint8_t *)self))->GetMagnitude();
    w_v4.v = home_10;
    (*(void (**)(uint8_t *, int64_t, float, uint64_t))(v3 + 0x108))(self,home_10,-v5,0);
    if (w_v4.v != 0) {
        DecRefCount((uint8_t *)(w_v4.v + 0x20));
    }
    return;
}
}   // namespace f4m_140c4c980

// @f4 0x140c4cac0
// AbsorbEffect::ModifyOnFinish   absorbeffect.cpp:83
namespace f4m_140c4cad0 {
extern const uint32_t DAT_142c49190[4];

void ValueModifierEffect_ModifyOnFinish(void* self, void* a, void* b, float c);

void AbsorbEffect_ModifyOnFinish(void* self, void* a, void* b, float c)
{
    ValueModifierEffect_ModifyOnFinish(self, a, b, c);
    ValueModifierEffect_ModifyOnFinish(self, b, a, -c);
}
}   // namespace f4m_140c4cad0

// @f4 0x140c4cb30
// <lambda_f6aa70bc118b5cb479e611eb436ceb02>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c4cb40 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f6aa70bc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4cb40

// @f4 0x140c4cbb0
// <lambda_db35ed891be2112cb89df827c190b7cc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c4cbc0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_db35ed89_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4cbc0

// @f4 0x140c4cc30
// <lambda_8630411dede7109be70e9b59df28a4d7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c4cc40 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8630411d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4cc40

// @f4 0x140c4ccc0
// <lambda_7215c7f320e130cc83ed8ddfdd567060>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c4ccd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7215c7f3_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c4ccd0

// @f4 0x140c4cd10
// <lambda_7215c7f320e130cc83ed8ddfdd567060>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c4cd20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7215c7f3(ManagedObject* const& object)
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
}   // namespace f4m_140c4cd20

// @f4 0x140c4cd90
// <lambda_0f10c3a0b11216a8527b328d46109f9f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c4cda0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0f10c3a0_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c4cda0

// @f4 0x140c4cdb0
// <lambda_0f10c3a0b11216a8527b328d46109f9f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c4cdc0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_0f10c3a0(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c4cdc0

// @f4 0x140c4cde0
// <lambda_5bf39951dae4a53c650d48bb6a35356c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c4cdf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5bf39951_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c4cdf0

// @f4 0x140c4ce30
// <lambda_5bf39951dae4a53c650d48bb6a35356c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c4ce40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5bf39951(ManagedObject* const& object)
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
}   // namespace f4m_140c4ce40

// @f4 0x140c4cef0
// AbsorbEffect::`scalar deleting destructor'
namespace f4m_140c4cf00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AbsorbEffect;

void ActiveEffect_dtor(AbsorbEffect* object);  // AbsorbEffect's destructor

// src: RTTI (slot 0 of AbsorbEffect's vtable, .?AVAbsorbEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AbsorbEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c4cf00

// @f4 0x140c4cf50
// ActiveEffect::HandleEvent   activeeffect.h:276
namespace f4m_140c4cf60 {
class AbsorbEffect;

// src: RTTI (slot 16 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_HandleEvent(AbsorbEffect* object)
{
}
}   // namespace f4m_140c4cf60

// @f4 0x140c4cf60
// ActiveEffect::HandleQueuedStart   activeeffect.h:300
namespace f4m_140c4cf70 {
class AbsorbEffect;

// src: RTTI (slot 18 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_HandleQueuedStart(AbsorbEffect* object)
{
}
}   // namespace f4m_140c4cf70

// @f4 0x140c4cf70
// ActiveEffect::OnRemove   activeeffect.h:117
namespace f4m_140c4cf80 {
class AbsorbEffect;

// src: RTTI (slot 3 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_OnRemove(AbsorbEffect* object)
{
}
}   // namespace f4m_140c4cf80

// @f4 0x140c4cf80
// ActiveEffect::QCaster   activeeffect.h:131
namespace f4m_140c4cf90 {
// ActiveEffect_QCaster: returns the 32-bit handle at +0x38 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140c4cf90 {
    Handle_140c4cf90(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140c4cf90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint32_t handle;  // 38

    Handle_140c4cf90 ActiveEffect_QCaster();
};

Handle_140c4cf90 Object_140c4cf90::ActiveEffect_QCaster()
{
    return Handle_140c4cf90(handle);
}
}   // namespace f4m_140c4cf90

// @f4 0x140c4cf90
// ActiveEffect::SetLocation   activeeffect.h:258
namespace f4m_140c4cfa0 {
class AbsorbEffect;

// src: RTTI (slot 10 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_SetLocation(AbsorbEffect* object)
{
}
}   // namespace f4m_140c4cfa0

// @f4 0x140c4cfa0
// ActiveEffect::SwitchAttachedRoot   activeeffect.h:296
namespace f4m_140c4cfb0 {
class AbsorbEffect;

// src: RTTI (slot 17 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_SwitchAttachedRoot(AbsorbEffect* object)
{
}
}   // namespace f4m_140c4cfb0

// @f4 0x142a93f70
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a93f80 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a93f80

// @f4 0x142a93f90
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a93fa0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a93fa0

// @f4 0x142a93fb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a93fc0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a93fc0

// @f4 0x142a93fc0
// `anonymous namespace'::`dynamic initializer for 'absorbRegistrar''   absorbeffect.cpp:39
namespace f4m_142a93fd0 {
// Registrar instance for the ABSORB active effect. // src: PDB 1.10.155
extern unsigned char DAT_145a69e40[];

// AbsorbEffect::Instantiate // src: PDB 1.10.155
extern void AbsorbEffect_Instantiate();

// ValueModifierEffect::CheckTarget // src: PDB 1.10.155
extern void ValueModifierEffect_CheckTarget();

typedef void (*EffectCallback)();

// ActiveEffectFactory::AutoAERegistrar::AutoAERegistrar // src: PDB 1.10.155
extern void* ActiveEffectFactory_AutoAERegistrar_ctor(void* registrar, int effectId,
                           EffectCallback instantiate, void* unused,
                           EffectCallback checkTarget);

// Dynamic initializer for the ABSORB effect registrar. // src: PDB 1.10.155
void* init_absorbRegistrar()
{
    return ActiveEffectFactory_AutoAERegistrar_ctor(&DAT_145a69e40, 4, AbsorbEffect_Instantiate, nullptr,
                         ValueModifierEffect_CheckTarget);
}
}   // namespace f4m_142a93fd0

// @f4 0x142a93ff0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a94000 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a94000

// @f4 0x142a94010
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a94020 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a94020

// @f4 0x142a94030
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a94040 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a94040

// @f4 0x142a94050
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a94060 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a94060

// @f4 0x142a94070
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a94080 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69e64;
extern float DAT_145a69e68;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a69e64 = fBS2HkScaleSC_f;
	DAT_145a69e68 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a94080

// @f4 0x142a940a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a940b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69e54;
extern float DAT_145a69e58;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69e54 = fHk2BSScaleSC;
	DAT_145a69e58 = fHk2BSScaleSC;
}
}   // namespace f4m_142a940b0

// @f4 0x142bd4650
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4660 {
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
void DestroyNiPtrArray_142bd4660() {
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
}   // namespace f4m_142bd4660
