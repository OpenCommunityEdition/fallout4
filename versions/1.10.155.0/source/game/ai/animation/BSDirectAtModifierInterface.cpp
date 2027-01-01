#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdlib>
#include <cstring>

// @f4 0x140f9ab20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f9ab30 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f9ab30

// @f4 0x140f9ab70
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f9ab80 {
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
}   // namespace f4m_140f9ab80

// @f4 0x140f9abc0
// BSDirectAtModifierInterface::BSDirectAtModifierInterface   bsdirectatmodifierinterface.cpp:41
namespace f4m_140f9abd0 {
extern "C" void BSIDirectAtModifierSingleton_ctor(void* self);
extern "C" void* DAT_142d51998;
extern "C" void* DAT_145ad6900;

struct BSDirectAtModifierInterface_140f9abd0 {
    void* vtable;
    uint64_t unk08;
};

extern "C" BSDirectAtModifierInterface_140f9abd0* BSDirectAtModifierInterface_ctor(BSDirectAtModifierInterface_140f9abd0* self)
{
    BSIDirectAtModifierSingleton_ctor(self);
    void* p = &self->unk08;
    if (p != nullptr) {
        DAT_145ad6900 = static_cast<uint8_t*>(p) - 8;
    } else {
        DAT_145ad6900 = nullptr;
    }
    self->vtable = &DAT_142d51998;
    return self;
}
}   // namespace f4m_140f9abd0

// @f4 0x140f9b050
// BSDirectAtModifierInterface::TransformTargetLocationToCharacterWorldSpaceImpl   bsdirectatmodifierinterface.cpp:162
namespace f4m_140f9b060 {
void BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper(void*, void*, void*);

void BSDirectAtModifierInterface_TransformTargetLocationToCharacterWorldSpaceImpl(void* apArg1, void* apArg2, void* apArg3)
{
    BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper(apArg2, apArg3, apArg3);
}
}   // namespace f4m_140f9b060

// @f4 0x140f9b070
// <lambda_34bd34e5afd0691acdc56d65ad79d087>::<lambda_34bd34e5afd0691acdc56d65ad79d087>   aiprocess.h:1380
namespace f4m_140f9b080 {
void* lambda_34bd34e5_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140f9b080

// @f4 0x140f9b080
// <lambda_34bd34e5afd0691acdc56d65ad79d087>::operator()   aiprocess.h:1380
namespace f4m_140f9b090 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_34bd34e5_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140f9b090

// @f4 0x140f9b0b0
// <lambda_df370d3ea9d944aa8fd4401cfd05b55b>::operator()   aiprocess.h:1395
namespace f4m_140f9b0c0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_df370d3e_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140f9b0c0

// @f4 0x140f9b0e0
// <lambda_8db186164a8562a3821f882997f714a2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f9b0f0 {
extern "C" {

void BSResource_Streamer_RescheduleEntry_2(void* a1, void* a2, uint32_t a3);

extern void* DAT_1438ccfd0;

}

// Owner of the lookup key used by the handler dispatch.
struct RequestKey {
    uint32_t key;
};

// Holds the value handed to the handler when it is present.
struct RequestValue {
    void* value;
};

// Dispatches a request to the registered handler table when a value is present.
// Always reports that it did not handle the request itself.
bool lambda_8db18616_op_call(RequestKey* self, RequestValue* arg) {
    void* value = arg->value;
    if (value != nullptr) {
        BSResource_Streamer_RescheduleEntry_2((uint8_t*)DAT_1438ccfd0 + 0x200, value, self->key);
    }
    return false;
}
}   // namespace f4m_140f9b0f0

// @f4 0x140f9b160
// <lambda_8d76c7aefbd55a74fdd89c21ee2121da>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f9b170 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8d76c7ae_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f9b170

// @f4 0x140f9b1f0
// <lambda_fd84e153d6f2051b4a07e44c5d6975ff>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f9b200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fd84e153_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f9b200

// @f4 0x140f9b240
// <lambda_fd84e153d6f2051b4a07e44c5d6975ff>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f9b250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fd84e153(ManagedObject* const& object)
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
}   // namespace f4m_140f9b250

// @f4 0x140f9b2c0
// <lambda_258f163d4134fed839b2998e45bac421>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f9b2d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_258f163d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f9b2d0

// @f4 0x140f9b2e0
// <lambda_258f163d4134fed839b2998e45bac421>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f9b2f0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_258f163d(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f9b2f0

// @f4 0x140f9b350
// <lambda_061922b9239f82dc39939a8630c78ad8>::operator()   aiprocess.h:1441
namespace f4m_140f9b360 {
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
int lambda_061922b9_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f9b360

// @f4 0x140f9b390
// <lambda_98b78308d752207a2976164734ff8903>::operator()   aiprocess.h:1453
namespace f4m_140f9b3a0 {
void BSTArray_Add_2(void* apArg1);

int lambda_98b78308_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140f9b3a0

// @f4 0x140f9b3d0
// <lambda_ed34933f272408d0729f8ecdbdab0f20>::operator()   aiprocess.h:1441
namespace f4m_140f9b3e0 {
struct Form_140f9b3e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f9b3e0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140f9b3e0** form);

struct Functor_140f9b3e0
{
    const uint8_t* formType;
    Collector_140f9b3e0** collector;

    uint32_t operator()(Form_140f9b3e0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_ed34933f_op_call(Functor_140f9b3e0* self, Form_140f9b3e0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f9b3e0

// @f4 0x140f9b4a0
// BSDirectAtModifierInterface::`scalar deleting destructor'
namespace f4m_140f9b4b0 {
extern void* DAT_145ad6900;
extern const void* const DAT_142d51998[];
void BSIDirectAtModifierSingleton_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSDirectAtModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSDirectAtModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d51998;
    DAT_145ad6900 = nullptr;
    BSIDirectAtModifierSingleton_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140f9b4b0

// @f4 0x142ab3ee0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab3ef0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab3ef0

// @f4 0x142ab3f00
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab3f10 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab3f10

// @f4 0x142ab3f20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab3f30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab3f30

// @f4 0x142ab3f30
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab3f40 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab3f40

// @f4 0x142ab3f50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab3f60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab3f60

// @f4 0x142ab3f70
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab3f80 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab3f80

// @f4 0x142ab3f90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab3fa0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab3fa0

// @f4 0x142ab3fb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab3fc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab3fc0

// @f4 0x142ab3fd0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab3fe0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6a94;
extern float DAT_145ad6a98;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6a94 = fBS2HkScaleSC_f;
    DAT_145ad6a98 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab3fe0

// @f4 0x142ab4000
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab4010 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6a84;
extern float DAT_145ad6a88;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6a84 = fHk2BSScaleSC;
    DAT_145ad6a88 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab4010

// @f4 0x142be7f60
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be7f70 {
// A handle-table slot: the object it points at; slots are 16 bytes apart.
struct HandleEntry {
    void* object;
    uint64_t pad08;
};

// A reference-counted object with a virtual "delete this" at vtable slot 1.
struct RefObject {
    virtual void Unused00();
    virtual void DeleteThis();
    uint32_t refCount;
};

extern HandleEntry DAT_1458cd038[];

// Releases every object still held by the global handle table.
void destroy_HandleEntries()
{
    int i = 0x1FFFFF;
    HandleEntry* slot = DAT_1458cd038;
    for (; i >= 0; --i)
    {
        --slot;
        RefObject* object = (RefObject*)slot->object;
        if (object && ((uint32_t)_InterlockedDecrement((long*)&object->refCount) & 0x3FF) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_142be7f70
