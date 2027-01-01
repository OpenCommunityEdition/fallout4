#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14082dad0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14082dae0 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 3).
class AllTestTester {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool Test(AllTestItem* item);  // 03 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitor {
    bool* result;           // 00
    AllTestTester* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t lambda_b4f61d57_op_call(AllTestVisitor* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_14082dae0

// @f4 0x14082db30
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14082db40 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t lambda_8070c6ed_op_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_14082db40

// @f4 0x14082db70
// InitCameraShake   camerashake.cpp:66
namespace f4m_14082db80 {
struct LazyStatic;
struct LazyResult;

LazyResult* ShakeData_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a589f0;   // the static object
extern LazyResult* DAT_145a589e0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void InitCameraShake()
{
    if (!DAT_145a589e0) {
        DAT_145a589e0 = ShakeData_ctor(&DAT_145a589f0);
    }
}
}   // namespace f4m_14082db80

// @f4 0x14082dba0
// FreeCameraShake   camerashake.cpp:72
namespace f4m_14082dbb0 {
extern void* DAT_145a589e0;
void ShakeData_dtor(void*);

void FreeCameraShake()
{
    if (DAT_145a589e0 != 0)
    {
        ShakeData_dtor(DAT_145a589e0);
        DAT_145a589e0 = 0;
    }
}
}   // namespace f4m_14082dbb0

// @f4 0x14082e020
// GetCameraShakeMult   camerashake.cpp:170
namespace f4m_14082e030 {
extern float DAT_145a589d0;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float GetCameraShakeCurrentTime()
{
    return DAT_145a589d0;
}
}   // namespace f4m_14082e030

// @f4 0x14082e030
// GetCameraShakeCurrentTime   camerashake.cpp:174
namespace f4m_14082e040 {
extern float DAT_145a589d4;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float GetCameraShakeCurrentTime()
{
    return DAT_145a589d4;
}
}   // namespace f4m_14082e040

// @f4 0x14082e040
// SetCameraShakeData   camerashake.cpp:179
namespace f4m_14082e050 {
extern float DAT_145a589d0;
extern float DAT_145a589d4;

void SetCameraShakeData(float value, float value2)
{
    DAT_145a589d0 = value;
    DAT_145a589d4 = value2;
}
}   // namespace f4m_14082e050

// @f4 0x14082e060
// <lambda_505546e75363e432d074653390f065d9>::<lambda_505546e75363e432d074653390f065d9>   bsqueuedresourcecollection.h:216
namespace f4m_14082e070 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_505546e7_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_505546e7_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_14082e070

// @f4 0x14082e070
// <lambda_505546e75363e432d074653390f065d9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14082e080 {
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

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_505546e7_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14082e080

// @f4 0x14082e0f0
// <lambda_28fef05b1652d08f531b258806cd92ba>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14082e100 {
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

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_28fef05b_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14082e100

// @f4 0x14082e180
// <lambda_41697575a727328fb86b2a7d8723ad3c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14082e190 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_41697575_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14082e190

// @f4 0x14082e1a0
// <lambda_41697575a727328fb86b2a7d8723ad3c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14082e1b0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_41697575(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14082e1b0

// @f4 0x14082e210
// <lambda_6e1fb29ef2ce3f298a0f35bc3b614ddd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14082e220 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6e1fb29e_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14082e220

// @f4 0x14082e260
// <lambda_6e1fb29ef2ce3f298a0f35bc3b614ddd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14082e270 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6e1fb29e(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14082e270

// @f4 0x14082e4a0
// `anonymous namespace'::ShakeData::`scalar deleting destructor'
namespace f4m_14082e4b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ShakeData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ShakeData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ShakeData_dtor(apArg1, apArg2);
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
}   // namespace f4m_14082e4b0

// @f4 0x14082e520
// BSTSingletonSDM<`anonymous namespace'::ShakeData,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14082e530 {
struct LazyStatic;
struct LazyResult;

LazyResult* ShakeData_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a589f0;   // the static object
extern LazyResult* DAT_145a589e0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145a589e0) {
        DAT_145a589e0 = ShakeData_ctor(&DAT_145a589f0);
    }
}
}   // namespace f4m_14082e530

// @f4 0x14082e550
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::ShakeData,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::ShakeData> > >::InitSDM   bstsingleton.h:101
namespace f4m_14082e560 {
struct LazyStatic;
struct LazyResult;

LazyResult* ShakeData_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a589f0;   // the static object
extern LazyResult* DAT_145a589e0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145a589e0) {
        DAT_145a589e0 = ShakeData_ctor(&DAT_145a589f0);
    }
}
}   // namespace f4m_14082e560

// @f4 0x14082e580
// BSTSingletonSDM<`anonymous namespace'::ShakeData,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14082e590 {
extern void* DAT_145a589e0;
void ShakeData_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_145a589e0 != 0)
    {
        ShakeData_dtor(DAT_145a589e0);
        DAT_145a589e0 = 0;
    }
}
}   // namespace f4m_14082e590

// @f4 0x14082e5b0
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::ShakeData,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::ShakeData> > >::KillSDM   bstsingleton.h:128
namespace f4m_14082e5c0 {
extern void* DAT_145a589e0;
void ShakeData_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145a589e0 != 0)
    {
        ShakeData_dtor(DAT_145a589e0);
        DAT_145a589e0 = 0;
    }
}
}   // namespace f4m_14082e5c0

// @f4 0x142a6d050
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6d060 {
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
}   // namespace f4m_142a6d060

// @f4 0x142a6d080
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6d090 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6d090

// @f4 0x142a6d090
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6d0a0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6d0a0

// @f4 0x142a6d0a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6d0b0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6d0b0

// @f4 0x142a6d0b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a6d0c0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6d0c0

// @f4 0x142a6d0c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6d0d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6d0d0

// @f4 0x142bc2dd0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc2de0 {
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
void DestroyNiPtrArray_142bc2de0() {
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
}   // namespace f4m_142bc2de0

// @f4 0x142bc2e30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc2e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc2e40

// @f4 0x142bc2e40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc2e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc2e50

// @f4 0x142bc2e50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc2e60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc2e60
