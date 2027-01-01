#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409b3b30
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409b3b40 {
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
}   // namespace f4m_1409b3b40

// @f4 0x1409b3b80
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409b3b90 {
// lambda_4b841932_op_call: no real name for this routine is known from the available
// symbols. Its second argument is a handle to an object whose 32-bit state
// word begins at offset 0x0c.

static const size_t kManagerChildOffset = 0x100;

struct FlagsObject {
    uint32_t reserved0, reserved1, reserved2;
    volatile uint32_t flags;
};

extern "C" {
extern void* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(void* manager, FlagsObject* object);
}

bool lambda_4b841932_op_call(void* self, FlagsObject** objectHandle)
{
    FlagsObject* object = *objectHandle;
    void* manager = DAT_1458cd0a0;
    uint32_t group = object->flags & 0x70000000u;
    if (group == 0x10000000u || group == 0x20000000u) {
        BSResource_EntryDBBase_ForceLoadEntry((uint8_t*)manager + kManagerChildOffset, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace f4m_1409b3b90

// @f4 0x1409b3bd0
// CombatPtr::CombatPtr   combatptr.cpp:20
namespace f4m_1409b3be0 {
// src: reasoned name. The fields this function touches.
struct Record_1409b3be0 {
    void* pointer;  // 0
    uint32_t index;  // 8
};

// src: reasoned name. Takes the pointer with no index (-1) and returns the record (a constructor, written out).
Record_1409b3be0* CombatPtr_ctor(Record_1409b3be0* record, void* pointer)
{
    record->pointer = pointer;
    record->index = 0xFFFFFFFF;
    return record;
}
}   // namespace f4m_1409b3be0

// @f4 0x1409b3bf0
// CombatPtr::CombatPtr   combatptr.cpp:27
namespace f4m_1409b3c00 {
// src: reasoned name. The fields this function touches.
struct Record_1409b3c00 {
    const uint32_t* base;  // 0
    uint32_t offset;  // 8
};

// src: reasoned name. Keeps the base and the value relative to it; returns the record (a constructor, written out).
Record_1409b3c00* CombatPtr_ctor_2(Record_1409b3c00* record, const uint32_t* base, uint32_t value)
{
    record->base = base;
    record->offset = value - *base;
    return record;
}
}   // namespace f4m_1409b3c00

// @f4 0x1409b3c10
// CombatPtr::GetObjectA   combatptr.cpp:34
namespace f4m_1409b3c20 {
// src: reasoned name. A position: a pointer to a base and an offset from it (-1 when the base itself is meant).
struct BasedPosition {
    char* const* base;  // 00
    uint32_t offset;    // 08
};

// src: reasoned name. Resolves the position to an address.
char* CombatPtr_GetObjectA(const BasedPosition* position)
{
    uint32_t offset = position->offset;
    if (offset == 0xFFFFFFFF) {
        return reinterpret_cast<char*>(const_cast<char**>(position->base));
    }
    return *position->base + offset;
}
}   // namespace f4m_1409b3c20

// @f4 0x1409b3c30
// AutoSetCurrentCombatBehaviorThread::AutoSetCurrentCombatBehaviorThread   combatptr.cpp:42
namespace f4m_1409b3c40 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. A guard that swaps the thread's state object for its lifetime.
struct ThreadStateGuard {
    ThreadState* saved;  // 00
};

// src: reasoned name (the guard's constructor, written out as a free function). Saves the current state object,
// installs the given one and returns the guard.
ThreadStateGuard* AutoSetCurrentCombatBehaviorThread_ctor(ThreadStateGuard* guard, ThreadState* state)
{
    ThreadState* saved = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = state;
    guard->saved = saved;
    return guard;
}
}   // namespace f4m_1409b3c40

// @f4 0x1409b3c60
// AutoSetCurrentCombatBehaviorThread::~AutoSetCurrentCombatBehaviorThread   combatptr.cpp:48
namespace f4m_1409b3c70 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. A guard that swaps the thread's state object for its lifetime.
struct ThreadStateGuard {
    ThreadState* saved;  // 00
};

// src: reasoned name (the guard's destructor, written out as a free function). Puts the saved state object back.
void AutoSetCurrentCombatBehaviorThread_dtor(ThreadStateGuard* guard)
{
    CombatBehaviorController_pCurrentThread = guard->saved;
}
}   // namespace f4m_1409b3c70

// @f4 0x1409b3c90
// <lambda_13c8b9a4dc96cde9323c931986c3c9d8>::<lambda_13c8b9a4dc96cde9323c931986c3c9d8>   bsqueuedresourcecollection.h:216
namespace f4m_1409b3ca0 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_13c8b9a4_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_13c8b9a4_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1409b3ca0

// @f4 0x1409b3ca0
// <lambda_13c8b9a4dc96cde9323c931986c3c9d8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409b3cb0 {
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
bool lambda_13c8b9a4_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b3cb0

// @f4 0x1409b3d20
// <lambda_759e7201917ee4e5e51ecf996fc09eb1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409b3d30 {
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
bool lambda_759e7201_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b3d30

// @f4 0x1409b3db0
// <lambda_2790066025efed0140fc3a92b5ccb915>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409b3dc0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_27900660_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1409b3dc0

// @f4 0x1409b3dd0
// <lambda_2790066025efed0140fc3a92b5ccb915>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409b3de0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_27900660(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409b3de0

// @f4 0x1409b3e20
// <lambda_d395b7c4deefc9529529ec188cc7d21e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409b3e30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d395b7c4_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409b3e30

// @f4 0x1409b3e70
// <lambda_d395b7c4deefc9529529ec188cc7d21e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409b3e80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d395b7c4(ManagedObject* const& object)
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
}   // namespace f4m_1409b3e80

// @f4 0x142a72f00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a72f10 {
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
}   // namespace f4m_142a72f10

// @f4 0x142a72f30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a72f40 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a72f40

// @f4 0x142a72f40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a72f50 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a72f50

// @f4 0x142a72f50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a72f60 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a72f60

// @f4 0x142a72f60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a72f70 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a72f70

// @f4 0x142a72f70
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a72f80 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a72f80

// @f4 0x142a72f90
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a72fa0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a72fa0

// @f4 0x142a72fb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a72fc0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a72fc0

// @f4 0x142a72fc0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a72fd0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a72fd0

// @f4 0x142a72fe0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a72ff0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a72ff0

// @f4 0x142a73000
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a73010 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a73010

// @f4 0x142a73020
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a73030 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a73030

// @f4 0x142a73040
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a73050 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5d044;
extern float DAT_145a5d048;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5d044 = fBS2HkScaleSC_f;
	DAT_145a5d048 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a73050

// @f4 0x142a73070
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a73080 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5d034;
extern float DAT_145a5d038;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5d034 = fHk2BSScaleSC;
	DAT_145a5d038 = fHk2BSScaleSC;
}
}   // namespace f4m_142a73080

// @f4 0x142bc5c90
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc5ca0 {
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
}   // namespace f4m_142bc5ca0

// @f4 0x142bc5cf0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc5d00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc5d00

// @f4 0x142bc5d00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc5d10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc5d10

// @f4 0x142bc5d10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc5d20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc5d20
