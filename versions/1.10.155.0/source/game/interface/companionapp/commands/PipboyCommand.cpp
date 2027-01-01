#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409f9460
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409f9470 {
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
}   // namespace f4m_1409f9470

// @f4 0x1409f94b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409f94c0 {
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
}   // namespace f4m_1409f94c0

// @f4 0x1409f9500
// PipboyCommand::PipboyCommand   pipboycommand.cpp:32
namespace f4m_1409f9510 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
};

extern void* DAT_142d124b8[];

Object* PipboyCommand_ctor(Object* apThis, unsigned int auiArg1)
{
	apThis->u8 = (unsigned int)auiArg1;
	apThis->pVtable = DAT_142d124b8;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_1409f9510

// @f4 0x1409f9530
// PipboyCommand::~PipboyCommand   pipboycommand.cpp:38
namespace f4m_1409f9540 {
extern "C" void* DAT_142d124b8;

struct PipboyCommand_1409f9540 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    void* unk18;
};

extern "C" void PipboyCommand_dtor(PipboyCommand_1409f9540* self)
{
    self->vtable = &DAT_142d124b8;
    void* p10 = self->unk10;
    if (p10 != nullptr) {
        void** vt = *reinterpret_cast<void***>(p10);
        reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p10, 1);
    }
    void* p18 = self->unk18;
    if (p18 != nullptr) {
        void** vt = *reinterpret_cast<void***>(p18);
        reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p18, 1);
    }
}
}   // namespace f4m_1409f9540

// @f4 0x1409f9580
// PipboyCommand::Validate   pipboycommand.cpp:46
namespace f4m_1409f9590 {
// src: reasoned name unknown; kept as the placeholder.

extern void* DAT_1458d0af0;
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

bool PipboyDataManager_IsReadOnly(void* obj);
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, bool aligned);
void* PipboyCommandResult_ctor(void* mem, uint32_t count, uint64_t a, uint64_t b);

struct Owner1409f9590 {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
    uint32_t unk08val;
    uint32_t pad0c;
    void* unk10ptr;
    uint64_t unk18;
    uint8_t unk20;

    void PipboyCommand_Validate();
};

// Creates the backing object: a fresh heap object when allowed, otherwise the virtual default.
void Owner1409f9590::PipboyCommand_Validate()
{
    if (!unk20 && PipboyDataManager_IsReadOnly(DAT_1458d0af0)) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false);
        unk10ptr = mem ? PipboyCommandResult_ctor(mem, unk08val, 0, 0) : mem;
    } else {
        unk10ptr = unk10();
    }
}
}   // namespace f4m_1409f9590

// @f4 0x1409f9620
// PipboyCommand::Execute   pipboycommand.cpp:66
namespace f4m_1409f9630 {
// src: reasoned name. An object that caches the answer of its virtual slot 3 at +0x18.
class CachesSlot3 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void* Compute();  // 03 (reasoned name)

    char unk08[0x10];  // 08
    void* cached;      // 18
};

// src: reasoned name. Asks virtual slot 3 and keeps the answer.
void PipboyCommand_Execute(CachesSlot3* object)
{
    object->cached = object->Compute();
}
}   // namespace f4m_1409f9630

// @f4 0x1409f9640
// PipboyCommand::DoValidate   pipboycommand.cpp:77
namespace f4m_1409f9650 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void PipboyCommandResult_ctor(void* self, uint32_t a, bool b, uint32_t c);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1409f9650 {
    uint8_t unk00[8];
    uint32_t f08;
};

extern "C" void PipboyCommand_DoValidate(Cls_1409f9650* self)
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(&DAT_1438cc980, 0x10U, 0U, 0U);
    if (result != nullptr) {
        PipboyCommandResult_ctor(result, self->f08, true, 0U);
    }
}
}   // namespace f4m_1409f9650

// @f4 0x1409f96c0
// <lambda_c231b5c0f0e8c5632a89411b4a9d6e45>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409f96d0 {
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
bool lambda_c231b5c0_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f96d0

// @f4 0x1409f9740
// <lambda_eea5222416430c3c9068881eec898070>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409f9750 {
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
bool lambda_eea52224_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f9750

// @f4 0x1409f97d0
// <lambda_4b6a5454857860a4ed14a8c51a65c4ea>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409f97e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4b6a5454_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409f97e0

// @f4 0x1409f97f0
// <lambda_4b6a5454857860a4ed14a8c51a65c4ea>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409f9800 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_4b6a5454(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_1409f9800

// @f4 0x1409f9840
// <lambda_58035552b0e5ccc416b544e8e1c16701>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409f9850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_58035552_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409f9850

// @f4 0x1409f9890
// <lambda_58035552b0e5ccc416b544e8e1c16701>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409f98a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_58035552(ManagedObject* const& object)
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
}   // namespace f4m_1409f98a0

// @f4 0x1409f98f0
// PipboyCommand::`scalar deleting destructor'
namespace f4m_1409f9900 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    Object3* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d124b8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyCommand_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d124b8;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    if (apArg1->m18 != 0)
    {
        apArg1->m18->vf0(1);
    }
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
}   // namespace f4m_1409f9900

// @f4 0x142a76310
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a76320 {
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
}   // namespace f4m_142a76320

// @f4 0x142a76340
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a76350 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a76350

// @f4 0x142a76350
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a76360 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a76360

// @f4 0x142a76360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a76370 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a76370

// @f4 0x142a76370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a76380 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a76380

// @f4 0x142a76380
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a76390 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a76390

// @f4 0x142a763a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a763b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a763b0

// @f4 0x142a763c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a763d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a763d0

// @f4 0x142a763d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a763e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a763e0

// @f4 0x142a763f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a76400 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a76400

// @f4 0x142a76410
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a76420 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a76420

// @f4 0x142a76430
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a76440 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a76440

// @f4 0x142a76450
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a76460 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5fbb4;
extern float DAT_145a5fbb8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5fbb4 = fBS2HkScaleSC_f;
	DAT_145a5fbb8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a76460

// @f4 0x142a76480
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a76490 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5fba4;
extern float DAT_145a5fba8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5fba4 = fHk2BSScaleSC;
	DAT_145a5fba8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a76490

// @f4 0x142bc7440
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7450 {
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
void DestroyNiPtrArray_142bc7450() {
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
}   // namespace f4m_142bc7450

// @f4 0x142bc74a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc74b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc74b0

// @f4 0x142bc74b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc74c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc74c0

// @f4 0x142bc74c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc74d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc74d0
