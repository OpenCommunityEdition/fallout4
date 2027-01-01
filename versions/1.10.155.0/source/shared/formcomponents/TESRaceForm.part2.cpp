#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x140164c30
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140164c40 {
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
}   // namespace f4m_140164c40

// @f4 0x140164c80
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140164c90 {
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
}   // namespace f4m_140164c90

// @f4 0x140164cd0
// TESRaceForm::TESRaceForm   tesraceform.cpp:29
namespace f4m_140164ce0 {
extern void* DAT_142c5a228[];

void** TESRaceForm_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142c5a228;
	return apThis;
}
}   // namespace f4m_140164ce0

// @f4 0x140164cf0
// TESRaceForm::InitializeDataComponent   tesraceform.cpp:36
namespace f4m_140164d00 {
void TESRaceForm_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140164d00

// @f4 0x140164d00
// TESRaceForm::ClearDataComponent   tesraceform.cpp:44
namespace f4m_140164d10 {
// Does nothing (an empty override or callback).
void TESRaceForm_ClearDataComponent()
{
}
}   // namespace f4m_140164d10

// @f4 0x140164d10
// TESRaceForm::CopyComponent   tesraceform.cpp:65
namespace f4m_140164d20 {
// src: FO4 RTTI identifies BaseFormComponent and TESRaceForm.
class BaseFormComponent{public:virtual ~BaseFormComponent();};class TESRaceForm:public BaseFormComponent{public:void* race;void TESRaceForm_CopyComponent(BaseFormComponent*);};void TESRaceForm::TESRaceForm_CopyComponent(BaseFormComponent* value){TESRaceForm* other=dynamic_cast<TESRaceForm*>(value);if(other)race=other->race;}
}   // namespace f4m_140164d20

// @f4 0x140164d60
// TESRaceForm::InitComponent   tesraceform.cpp:115
namespace f4m_140164d70 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback140164d70_73)(uint64_t);

extern unsigned char DAT_1436d7e80[];
extern unsigned char DAT_1436cb140[];

void TESRaceForm_InitComponent(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value101 == 0)) {
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
        outputValue1 = value231;
        const uint64_t callResult361 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
        TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult361);
        const uint32_t value541 = outputValue1;
        const uint64_t callResult581 = TESForm_GetFormByNumericID(value541);
        const uint64_t callResult901 = RTDynamicCast(callResult581, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d7e80), 0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult901;
        if (!(callResult901 != 0)) {
            if (!(arg2 == 0)) {
                const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg2);
                (*reinterpret_cast<const MemberCallback140164d70_73*>(value1091 + 0x1c8))(arg2);
            }
        }
    }
}
}   // namespace f4m_140164d70

// @f4 0x140164e20
// TESRaceForm::GetFormRace   tesraceform.cpp:146
namespace f4m_140164e30 {
extern "C" void* DAT_1436d62a0;
extern "C" void* DAT_1436cb140;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* dstType, int flag);

extern "C" void* TESRaceForm_GetFormRace(void* obj)
{
    void* result = RTDynamicCast(obj, nullptr, &DAT_1436cb140, &DAT_1436d62a0, 0);
    if (result != nullptr) {
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 8);
    }
    return nullptr;
}
}   // namespace f4m_140164e30

// @f4 0x140164e60
// TESRaceForm::GetFormRaceEditorID   tesraceform.cpp:163
namespace f4m_140164e70 {
extern "C" void* DAT_1436d62a0;
extern "C" void* DAT_1436cb140;
extern "C" void* DAT_142c4bb83;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flag);

extern "C" void* TESRaceForm_GetFormRaceEditorID(void* obj)
{
    void* p = RTDynamicCast(obj, nullptr, &DAT_1436cb140, &DAT_1436d62a0, 0);
    if (p != nullptr) {
        void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (q != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(q);
            return reinterpret_cast<void*(*)(void*)>(vtbl[0x3a])(q);
        }
    }
    return &DAT_142c4bb83;
}
}   // namespace f4m_140164e70

// @f4 0x140164eb0
// TESRaceForm::SwitchRace   tesraceform.cpp:347
namespace f4m_140164ec0 {
struct Record_140164ec0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
};
bool TESRaceForm_SwitchRace(Record_140164ec0* record, unsigned __int64 value)
{
    record->unk08 = value;
    return true;
}
}   // namespace f4m_140164ec0

// @f4 0x140164ec0
// <lambda_5f87a540f774d84bf7e7836074121499>::<lambda_5f87a540f774d84bf7e7836074121499>   bsqueuedresourcecollection.h:216
namespace f4m_140164ed0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_5f87a540_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140164ed0

// @f4 0x140164ed0
// <lambda_5f87a540f774d84bf7e7836074121499>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140164ee0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5f87a540_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140164ee0

// @f4 0x140164f50
// <lambda_fa3fd6e2062ec183e7eca1ab8086d5a7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140164f60 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_fa3fd6e2_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140164f60

// @f4 0x140164fe0
// <lambda_c3fb9ffe99ec73df4f69c89ac0fc1dbe>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140164ff0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_c3fb9ffe_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140164ff0

// @f4 0x140165000
// <lambda_c3fb9ffe99ec73df4f69c89ac0fc1dbe>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140165010 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c3fb9ffe(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140165010

// @f4 0x140165050
// <lambda_e98fecad36539f00e15a31b5a5a473f0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140165060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e98fecad_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140165060

// @f4 0x1401650a0
// <lambda_e98fecad36539f00e15a31b5a5a473f0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401650b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e98fecad(ManagedObject* const& object)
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
}   // namespace f4m_1401650b0

// @f4 0x140165110
// TESRaceForm::`scalar deleting destructor'
namespace f4m_140165120 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bf38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRaceForm_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bf38;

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
}   // namespace f4m_140165120

// @f4 0x1429acc10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429acc20 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429acc20

// @f4 0x1429acc20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429acc30 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429acc30

// @f4 0x1429acc30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429acc40 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429acc40

// @f4 0x1429acc40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429acc50 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429acc50

// @f4 0x1429acc60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429acc70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429acc70

// @f4 0x1429acc80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429acc90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429acc90

// @f4 0x1429acc90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429acca0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429acca0

// @f4 0x1429accb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429accc0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429accc0

// @f4 0x1429accd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429acce0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429acce0

// @f4 0x142b583e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b583f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b583f0

// @f4 0x142b583f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b58400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b58400

// @f4 0x142b58400
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b58410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b58410
