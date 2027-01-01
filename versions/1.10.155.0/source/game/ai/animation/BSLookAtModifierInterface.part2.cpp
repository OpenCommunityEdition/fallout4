#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>

// @f4 0x140834830
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140834840 {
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
}   // namespace f4m_140834840

// @f4 0x140834880
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140834890 {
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
}   // namespace f4m_140834890

// @f4 0x1408348d0
// BSLookAtModifierInterface::BSLookAtModifierInterface   bslookatmodifierinterface.cpp:179
namespace f4m_1408348e0 {
extern "C" void BSILookAtModifierSingleton_ctor(void* self);
extern "C" void* DAT_142d074f8;
extern "C" void* DAT_145a590b0;

struct BSLookAtModifierInterface_1408348e0 {
    void* vtable;
    uint64_t unk08;
};

extern "C" BSLookAtModifierInterface_1408348e0* BSLookAtModifierInterface_ctor(BSLookAtModifierInterface_1408348e0* self)
{
    BSILookAtModifierSingleton_ctor(self);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_145a590b0 = p - 8;
    } else {
        DAT_145a590b0 = nullptr;
    }
    self->vtable = &DAT_142d074f8;
    return self;
}
}   // namespace f4m_1408348e0

// @f4 0x140834950
// BSLookAtModifierInterface::GetTargetInfoImpl   bslookatmodifierinterface.cpp:194
namespace f4m_140834960 {
extern "C" bool Actor_GetLookAt(void* self);
extern "C" float* Actor_GetLookAtLocation(void* self);

struct Cls_140834960_b {
    void* unk00;
    void* unk08;
};

struct Cls_140834960_c {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x300 - 0x1b];
    void* unk300;
    uint8_t unk308[0x380 - 0x308];
    void* unk380;
};

extern "C" void BSLookAtModifierInterface_GetTargetInfoImpl(Cls_140834960_c* self, Cls_140834960_b* b, uint8_t* outFlag, float* outVec)
{
    *outFlag = 0;
    void* rax = b->unk08;
    if (rax == nullptr) {
        rax = b->unk00;
        rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x80);
        if (rax == nullptr) {
            return;
        }
    }
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x30);
    if (rbx == nullptr) {
        return;
    }
    rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x380);
    if (rbx == nullptr) {
        return;
    }
    Cls_140834960_c* c = static_cast<Cls_140834960_c*>(rbx);
    if (c->unk1a != 0x41) {
        return;
    }
    if (c->unk300 == nullptr) {
        return;
    }
    bool r = Actor_GetLookAt(c);
    *outFlag = r;
    float* v = Actor_GetLookAtLocation(c);
    float x = v[0];
    float y = v[1];
    float z = v[2];
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(outVec) + 0xc) = 0;
    outVec[0] = x;
    outVec[1] = y;
    outVec[2] = z;
}
}   // namespace f4m_140834960

// @f4 0x140834a00
// BSLookAtModifierInterface::TransformTargetLocationToCharacterWorldSpaceImpl   bslookatmodifierinterface.cpp:290
namespace f4m_140834a10 {
void BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper(void*, void*, void*);

void BSLookAtModifierInterface_TransformTargetLocationToCharacterWorldSpaceImpl(void* apArg1, void* apArg2, void* apArg3)
{
    BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper(apArg2, apArg3, apArg3);
}
}   // namespace f4m_140834a10

// @f4 0x140834a20
// <lambda_4fe12740137c940dcb6ce751786d0988>::<lambda_4fe12740137c940dcb6ce751786d0988>   bsqueuedresourcecollection.h:216
namespace f4m_140834a30 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_4fe12740_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_4fe12740_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140834a30

// @f4 0x140834a30
// <lambda_4fe12740137c940dcb6ce751786d0988>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140834a40 {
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
bool lambda_4fe12740_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140834a40

// @f4 0x140834ab0
// <lambda_58c3b6b2041d48ae369a86f812d31376>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140834ac0 {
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

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_58c3b6b2_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140834ac0

// @f4 0x140834b40
// <lambda_ed700779d3fcb0101fafe55b80d98164>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140834b50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ed700779_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140834b50

// @f4 0x140834b90
// <lambda_ed700779d3fcb0101fafe55b80d98164>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140834ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ed700779(ManagedObject* const& object)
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
}   // namespace f4m_140834ba0

// @f4 0x140834c10
// <lambda_30aa7e06f69d7c02e4985adc27dce6cd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140834c20 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_30aa7e06_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140834c20

// @f4 0x140834c30
// <lambda_30aa7e06f69d7c02e4985adc27dce6cd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140834c40 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_30aa7e06(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140834c40

// @f4 0x140834d00
// BSLookAtModifierInterface::`scalar deleting destructor'
namespace f4m_140834d10 {
// BSLookAtModifierInterface // src: PDB 1.10.155
struct BSLookAtModifierInterface
{
    const void **__vftable;
};

extern const void *DAT_142d074f8[]; // vtable
extern BSLookAtModifierInterface *DAT_145a590b0; // singleton instance ptr
extern unsigned char DAT_1438cc980[]; // MemoryManager buffer
extern unsigned int DAT_1438cce00; // MemoryManager init fence

// Callees
void BSILookAtModifierSingleton_dtor(BSLookAtModifierInterface *thisPtr); // BSILookAtModifierSingleton::~BSILookAtModifierSingleton
void MemoryManager_UpdateInitState(unsigned char *buffer, unsigned int *fence); // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(unsigned char *buffer, BSLookAtModifierInterface *ptr, int zero); // MemoryManager::Deallocate

// Scalar deleting destructor for BSLookAtModifierInterface // src: PDB 1.10.155
BSLookAtModifierInterface *BSLookAtModifierInterface_scalar_deleting_destructor(BSLookAtModifierInterface *thisPtr, int flags)
{
    thisPtr->__vftable = DAT_142d074f8;
    DAT_145a590b0 = nullptr;
    BSILookAtModifierSingleton_dtor(thisPtr);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace f4m_140834d10

// @f4 0x142a6e2f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6e300 {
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
}   // namespace f4m_142a6e300

// @f4 0x142a6e320
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6e330 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6e330

// @f4 0x142a6e330
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6e340 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6e340

// @f4 0x142a6e340
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6e350 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6e350

// @f4 0x142a6e350
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6e360 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6e360

// @f4 0x142a6e360
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6e370 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6e370

// @f4 0x142a6e380
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6e390 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6e390

// @f4 0x142a6e3a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6e3b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6e3b0

// @f4 0x142a6e3b0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6e3c0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6e3c0

// @f4 0x142a6e3d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6e3e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6e3e0

// @f4 0x142a6e3f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6e400 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6e400

// @f4 0x142a6e410
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6e420 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6e420

// @f4 0x142a6e430
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6e440 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a590a4;
extern float DAT_145a590a8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a590a4 = fBS2HkScaleSC_f;
    DAT_145a590a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6e440

// @f4 0x142a6e460
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6e470 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a59094;
extern float DAT_145a59098;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a59094 = fHk2BSScaleSC;
    DAT_145a59098 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6e470

// @f4 0x142bc3600
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc3610 {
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
void DestroyNiPtrArray_142bc3610() {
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
}   // namespace f4m_142bc3610

// @f4 0x142bc3660
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc3670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc3670

// @f4 0x142bc3670
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc3680 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc3680

// @f4 0x142bc3680
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc3690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc3690
