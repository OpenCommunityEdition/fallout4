#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <atomic>

// @f4 0x140a34b70
// HUDFatigueWarning::UpdateDisplayObject   hudfatiguewarning.cpp:45
namespace f4m_140a34b80 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);
extern "C" void HUDComponentBase_UpdateDisplayObject(void* self);
extern "C" void HUDComponentBase_EnableWidgetDisplayMS(void* self, uint32_t time);
extern "C" uint32_t DAT_143762e78;

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the lock for the length of the enclosing scope.  src: reasoned name
struct ScopedLock {
    explicit ScopedLock(BSSpinLock* lock) : m_pLock(lock) { BSSpinLock_Lock(lock, 0); }
    ~ScopedLock() throw() { if (m_pLock) Unlock(m_pLock); }
    BSSpinLock* m_pLock;
};

// The three state bytes: the value, the enable flag and the pending change.
// src: reasoned name
struct FlagSet {
    uint8_t m_bValue;    // 0x00
    uint8_t m_bEnabled;  // 0x01
    uint8_t m_bPending;  // 0x02
    uint8_t m_pad;       // 0x03
};

// The animation state block the flags and the lock live in.  src: reasoned name
struct AnimationState {
    uint8_t m_pad000[0x260];
    FlagSet m_flags;        // 0x260
    BSSpinLock m_lock;      // 0x264
};

// Applies the pending state change under the lock and restarts the timer.
// src: reasoned name
void HUDFatigueWarning_UpdateDisplayObject(AnimationState* self)
{
    uint8_t saved[3];
    {
        ScopedLock guard(&self->m_lock);
        // The flag block is also written and read as plain bytes.
        uint8_t* flags = (uint8_t*)&self->m_flags;
        if (self->m_flags.m_bEnabled)
            saved[0] = self->m_flags.m_bValue;
        saved[2] = flags[2];
        flags[2] = 0;
        if (self->m_flags.m_bEnabled)
            self->m_flags.m_bEnabled = 0;
    }

    if (saved[2] != 0 && saved[0] != 0)
        HUDComponentBase_EnableWidgetDisplayMS(self, DAT_143762e78);

    HUDComponentBase_UpdateDisplayObject(self);
}
}   // namespace f4m_140a34b80

// @f4 0x140a34c20
// HUDFatigueWarning::CanBeVisible   hudfatiguewarning.cpp:62
namespace f4m_140a34c30 {
// Holds a spin lock for the lifetime of a scope.
struct BSAutoLock {
    BSAutoLock(BSSpinLock& arLock) : pLock(&arLock) { arLock.Lock(); }
    ~BSAutoLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }

    BSSpinLock* pLock;
};

class HUDComponentBase {
public:
    virtual bool CanBeVisible() const;

    bool Impl_IsVisible();
};

class HUDFatigueWarning : public HUDComponentBase {
private:
    virtual bool CanBeVisible() const;
    __forceinline bool IsWarningShown() const {
        BSAutoLock lock(kLock);
        bool bShown = false;
        if (bWarningActive) {
            bShown = eWarningState == 1;
        }
        return bShown;
    }

    uint8_t ucPad08[0x270];
    uint8_t eWarningState;      // +0x278
    bool bWarningActive;        // +0x279
    mutable BSSpinLock kLock;   // +0x27c
};

// src: PC_PDB_2019 0x140a34c30
bool HUDFatigueWarning::CanBeVisible() const {
    return const_cast<HUDFatigueWarning*>(this)->Impl_IsVisible() && !IsWarningShown();
}
}   // namespace f4m_140a34c30

// @f4 0x140a34cc0
// <lambda_d7100306b232f44b9bffcbc885bbd6f7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a34cd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d7100306_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a34cd0

// @f4 0x140a34d40
// <lambda_b72ab3b81f838b959eef855ef15d9702>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a34d50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b72ab3b8_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a34d50

// @f4 0x140a34dd0
// <lambda_fd22ce1c190e6945c599b373c24ed1ef>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a34de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fd22ce1c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a34de0

// @f4 0x140a34e20
// <lambda_fd22ce1c190e6945c599b373c24ed1ef>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a34e30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fd22ce1c(ManagedObject* const& object)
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
}   // namespace f4m_140a34e30

// @f4 0x140a34ea0
// <lambda_410b7ab8ef07810e683e481cc44bce00>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a34eb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_410b7ab8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a34eb0

// @f4 0x140a34ec0
// <lambda_410b7ab8ef07810e683e481cc44bce00>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a34ed0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_410b7ab8(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a34ed0

// @f4 0x140a35e50
// HUDFatigueWarning::`scalar deleting destructor'
namespace f4m_140a35e60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDFatigueWarning_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDFatigueWarning_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDFatigueWarning_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a35e60

// @f4 0x140a36050
// BSTValueEventSink<DisplayFatigueWarningEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a36060 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink_140a36060<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink_140a36060 {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink_140a36060::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    BSSpinLock_Lock(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a36060

// @f4 0x142a7a310
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a7a320 {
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
}   // namespace f4m_142a7a320

// @f4 0x142a7a340
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a7a350 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a7a350

// @f4 0x142a7a350
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a7a360 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7a360()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a7a360

// @f4 0x142a7a3a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a7a3b0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a7a3b0

// @f4 0x142a7a3b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a7a3c0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a7a3c0

// @f4 0x142a7a3c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a7a3d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a7a3d0

// @f4 0x142bc8c40
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8c50 {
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
}   // namespace f4m_142bc8c50

// @f4 0x142bc8ca0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc8cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc8cb0

// @f4 0x142bc8cb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc8cc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc8cc0
