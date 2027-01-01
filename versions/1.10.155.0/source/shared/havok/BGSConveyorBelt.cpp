#include "f4_common.h"
#include <typeinfo>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSExtraData.h"

// @f4 0x140056dc0
// BGSConveyorBelt::ContainsConveyorBelt   bgsconveyorbelt.cpp:427
namespace f4m_140056dc0 {
extern "C" void* BSUtilities_GetObjectByName(void* a, void* b, bool c, bool d);
extern "C" char ConveyorBeltsNodeNameSC_f;
bool BGSConveyorBelt_ContainsConveyorBelt(void* a)
{
    void* r = BSUtilities_GetObjectByName(a, &ConveyorBeltsNodeNameSC_f, true, true);
    return r != nullptr;
}
}   // namespace f4m_140056dc0

// @f4 0x140056df0
// BGSConveyorBelt::Add   bgsconveyorbelt.cpp:449
namespace f4m_140056df0 {
class BSFixedString { public: const char* p; };
class NiAVObject { public: char unk00[0x60]; float tx, ty, tz; };
class hkVector4f { public: __m128 v; };
class InitActionI;
class ExtraInitActions
{
public:
    static ExtraInitActions* GetOrCreate(TESObjectREFR& r);
    InitActionI* Find(unsigned int id) const;
};
class BSUtilities { public: static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool a, bool b); };
extern BSFixedString ConveyorBeltsNodeNameSC_f;
extern BSFixedString ConveyorBeltVelocityNodeNameSC_f;
extern float fBS2HkScaleSC_f;
extern hkVector4f DAT_143828470;
namespace BGSConveyorBelt
{
enum Errors { E0 };
Errors Add(TESObjectREFR& r, const BSFixedString& n, const hkVector4f& v, bool a, bool b);
// src: PC_PDB_2019 0x140056df0
Errors BGSConveyorBelt_Add(TESObjectREFR& arReference, NiAVObject& ar3d)
{
    NiAVObject* belt = BSUtilities::GetObjectByName(&ar3d, ConveyorBeltsNodeNameSC_f, true, true);
    NiAVObject* dir = BSUtilities::GetObjectByName(&ar3d, ConveyorBeltVelocityNodeNameSC_f, true, true);
    if (belt)
    {
        hkVector4f linVel; linVel.v = _mm_load_ps((const float*)&DAT_143828470);
        if (dir)
        {
            float* f = (float*)&linVel;
            f[0] = fBS2HkScaleSC_f * dir->tx;
            f[1] = fBS2HkScaleSC_f * dir->ty;
            f[2] = fBS2HkScaleSC_f * dir->tz;
            f[3] = 0.0f;
        }
        if (!ExtraInitActions::GetOrCreate(arReference)->Find(2))
            return Add(arReference, ConveyorBeltsNodeNameSC_f, linVel, true, false);
    }
    return (Errors)0;
}
}
}   // namespace f4m_140056df0

// @f4 0x1400571a0
// BGSConveyorBelt::GetLinVelLocalSpace   bgsconveyorbelt.cpp:530
namespace f4m_1400571a0 {
struct ReadWriteLock
{
    uint32_t writer;
    uint32_t state;
};

struct ExtraDataList;
struct ExtraValueList;
struct ExtraValue;

struct AlignedExtraValue
{
    void** dispatch;
    ExtraValue* next;
    uint64_t valueType;
    uint64_t valueFlags;
    __m128 value;
};

struct LockedExtraData
{
    void** dispatch;

    ExtraDataList& GetList()
    {
        return *reinterpret_cast<ExtraDataList*>(reinterpret_cast<char*>(this) + sizeof(dispatch));
    }

    ReadWriteLock& GetLock()
    {
        const size_t lockOffset = 0x20;
        return *reinterpret_cast<ReadWriteLock*>(reinterpret_cast<char*>(this) + lockOffset);
    }
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
ExtraValueList* BaseExtraList_GetExtraData(ExtraDataList* extras, uint8_t type);
AlignedExtraValue* ExtraInitActions_Find(ExtraValueList* values, uint32_t type);

struct ReadLockScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct ObjectReference
{
    LockedExtraData* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<LockedExtraData* const*>(reinterpret_cast<const char*>(this) + extraDataOffset);
    }

    bool BGSConveyorBelt_GetLinVelLocalSpace(__m128& result) const;
};

bool ObjectReference::BGSConveyorBelt_GetLinVelLocalSpace(__m128& result) const
{
    LockedExtraData* extras = GetExtraData();
    ReadLockScope scope;
    scope.Enter(&extras->GetLock());
    ExtraValueList* values = BaseExtraList_GetExtraData(&extras->GetList(), 0x16);
    scope.Leave();

    if (values)
    {
        AlignedExtraValue* entry = ExtraInitActions_Find(values, 2);
        if (entry)
        {
            result = entry->value;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1400571a0

// @f4 0x140057230
// BGSConveyorBelt::SetLinVelLocalSpace   bgsconveyorbelt.cpp:543
namespace f4m_140057230 {
class BSExtraData;
class TESObjectCELL;
class BGSInventoryList;
struct LOADED_REF_DATA;

// src: PC_PDB_2019, read-lock methods and policy.
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019, extra-data lookup.
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();

private:
    BSExtraData* head;
    BSExtraData** tail;
    const void* presenceBits;
};

// src: reasoned names from the reference count, list lookup, and read lock.
class ExtraDataList
{
public:
    uint32_t refCount;
    BaseExtraList extraData;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019, reference layout with opaque subobjects.
class TESObjectREFR
{
    std::aligned_storage<32, 8>::type form;
    std::aligned_storage<16, 8>::type handle;
    std::aligned_storage<8, 8>::type activeGraphEventSink;
    std::aligned_storage<8, 8>::type animationGraphEventSink;
    std::aligned_storage<8, 8>::type inventoryListEventSink;
    std::aligned_storage<8, 8>::type animationGraphManagerHolder;
    std::aligned_storage<8, 8>::type keywordForm;
    std::aligned_storage<8, 8>::type actorValueOwner;
    std::aligned_storage<88, 8>::type actorValueEventSource;
    TESObjectCELL* pParentCell;
    std::aligned_storage<48, 8>::type data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;

public:
    ExtraDataList* spExtraList;
};

// src: RTTI and reasoned names from the action chain and surface-velocity update.
class InitActionI
{
public:
    virtual ~InitActionI();

private:
    InitActionI* next;
};

class ExtraInitActions
{
public:
    InitActionI* Find(unsigned int type) const throw();
};

class hknpLinearSurfaceVelocity : public hkReferencedObject
{
    std::aligned_storage<32, 8>::type surfaceVelocitySettings;

public:
    hkVector4f linearVelocity;
};

namespace BGSConveyorBelt
{
    class ConveyorBelt : public InitActionI
    {
    public:
        hknpLinearSurfaceVelocity* surfaceVelocity;
        const void* nodeName;
        hkVector4f linearVelocityLS;
        bool startsEnabled;
        bool reversed;
    };

    enum
    {
        kExtraInitActions = 0x16,
        kConveyorBeltAction = 2
    };

    bool SetLinVelLocalSpace(TESObjectREFR& arReference, const hkVector4f& arLinearVelocityLS);
}

// src: PC_PDB_2019 0x140057230
bool BGSConveyorBelt::SetLinVelLocalSpace(
    TESObjectREFR& arReference, const hkVector4f& arLinearVelocityLS)
{
    ExtraDataList* extraList = arReference.spExtraList;
    ExtraInitActions* actions;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraList->lock);
        actions = reinterpret_cast<ExtraInitActions*>(extraList->extraData.GetExtraData(kExtraInitActions));
    }

    if (actions)
    {
        InitActionI* action = actions->Find(kConveyorBeltAction);
        if (!action)
            return false;

        ConveyorBelt& belt = static_cast<ConveyorBelt&>(*action);
        const hkVector4f linearVelocityLS = arLinearVelocityLS;
        belt.linearVelocityLS = linearVelocityLS;
        if (hknpLinearSurfaceVelocity* surfaceVelocity = belt.surfaceVelocity)
        {
            const hkVector4f& direction = belt.reversed
                ? hkVector4f::getConstant<HK_QUADREAL_MINUS1>()
                : hkVector4f::getConstant<HK_QUADREAL_1>();
            surfaceVelocity->linearVelocity.setMul(direction, linearVelocityLS);
        }
        return true;
    }

    return false;
}
}   // namespace f4m_140057230

// @f4 0x1400572f0
// BGSConveyorBelt::SetOn   bgsconveyorbelt.cpp:556
namespace f4m_1400572f0 {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct ExtraOwner;

struct ExtraEntry
{
    void BGSConveyorBelt_ConveyorBelt_SetOn(ExtraOwner* owner, bool flag);
};

struct ExtraData
{
    ExtraEntry* ExtraInitActions_Find(uint32_t index);
};

struct ExtraList
{
    ExtraData* BaseExtraList_GetExtraData(uint8_t type);
};

struct ExtraContainer
{
    uint64_t unk00;
    ExtraList list;
    uint64_t unk10;
    uint64_t unk18;
    BSReadWriteLock lock;
};

struct ExtraOwner
{
    ExtraContainer* GetContainer() const { return *reinterpret_cast<ExtraContainer* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100); }

    bool BGSConveyorBelt_SetOn(bool flag);
};

bool ExtraOwner::BGSConveyorBelt_SetOn(bool flag)
{
    ExtraContainer* container = GetContainer();
    ReadLockScope scope = { &container->lock };
    scope.lock->BSReadWriteLock_LockForRead();
    ExtraData* data = container->list.BaseExtraList_GetExtraData(0x16);
    if (scope.lock)
        scope.lock->BSReadWriteLock_UnlockRead();
    if (data)
    {
        ExtraEntry* entry = data->ExtraInitActions_Find(2);
        if (entry)
        {
            entry->BGSConveyorBelt_ConveyorBelt_SetOn(this, flag);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1400572f0

// @f4 0x140057400
// BGSConveyorBelt::SetReverse   bgsconveyorbelt.cpp:576
namespace f4m_140057400 {
// BGSConveyorBelt::SetReverse  // src: PDB 1.10.155

struct ReadLock
{
    uint32_t writerThread;
    uint32_t state;
};

struct ExtraDataRecord;

struct ExtraDataList
{
    ExtraDataRecord* first;
    void* lastLink;
    const uint8_t* presence;
};

struct LockedExtraData
{
    uint64_t reserved00;
    ExtraDataList list;
    ReadLock lock;
};

struct ObjectReference
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    uint64_t reservedd8;
    uint64_t reservede0;
    uint64_t reservede8;
    uint64_t reservedf0;
    uint64_t reservedf8;
    LockedExtraData* extraData;
};

extern __m128 DAT_143828460;
extern __m128 DAT_143828480;

void BSReadWriteLock_LockForRead(ReadLock* lock);
void BSReadWriteLock_UnlockRead(ReadLock* lock);
ExtraDataRecord* BaseExtraList_GetExtraData(ExtraDataList* list, uint8_t type);
__m128* ExtraInitActions_Find(ExtraDataRecord* extra, uint32_t propertyType);

struct ReadGuard
{
    ReadLock* lock;

    void Enter(ReadLock& readLock)
    {
        lock = &readLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock != nullptr)
            BSReadWriteLock_UnlockRead(lock);
    }
};

bool BGSConveyorBelt_SetReverse(ObjectReference* reference, bool enabled)
{
    LockedExtraData* extraData = reference->extraData;
    ReadGuard guard;
    guard.Enter(extraData->lock);
    ExtraDataRecord* extra = BaseExtraList_GetExtraData(&extraData->list, 0x16);
    guard.Leave();

    if (extra != nullptr)
    {
        __m128* action = ExtraInitActions_Find(extra, 2);
        __m128* colorSource = action;
        if (action == nullptr)
            return false;

        if (action[3].m128_u8[1] != (uint8_t)enabled)
        {
            __m128* state = (__m128*)action[1].m128_u64[0];
            action[3].m128_i8[1] = enabled;
            if (state != nullptr)
            {
                const __m128* scale;
                if (enabled)
                    scale = &DAT_143828460;
                else
                    scale = &DAT_143828480;
                state[3] = _mm_mul_ps(colorSource[2], *scale);
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140057400

// @f4 0x1400574d0
// <lambda_378a527e35f7a6443586be663a80c380>::operator()   extrainitactions.h:136
namespace f4m_1400574d0 {
bool lambda_378a527e_op_call(void** a, void* b)
{
    void** vt = *(void***)b;
    ((bool (*)(void*, void*))vt[1])(b, *a);
    return true;
}
}   // namespace f4m_1400574d0

// @f4 0x140057500
// <lambda_583494ea1f0bef33b88a316bcf1e22ad>::operator()   extrainitactions.h:139
namespace f4m_140057500 {
struct Visitor
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Visit(void* object);
};

struct ObjectHolder
{
    void* object;
};

// Hands the held object to the visitor; always reports success.
bool lambda_583494ea_op_call(ObjectHolder* holder, Visitor* visitor)
{
    visitor->Visit(holder->object);
    return true;
}
}   // namespace f4m_140057500

// @f4 0x140057530
// <lambda_352a25d8d761b7cea1dadf458ddf5311>::operator()   extrainitactions.h:150
namespace f4m_140057530 {
bool lambda_352a25d8_op_call(void** a, void* b)
{
    void** vt = *(void***)b;
    ((bool (*)(void*, void*))vt[5])(b, *a);
    return true;
}
}   // namespace f4m_140057530

// @f4 0x1400577d0
// <lambda_9ecf11c3dcddbc5a925bb21a0e6b71da>::operator()   bgsconveyorbelt.cpp:196
namespace f4m_1400577d0 {
class Shared_1400577d0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct Holder_1400577d0
{
    char pad[0x10];
    Shared_1400577d0* ref;
};

struct Ctx_1400577d0
{
    Holder_1400577d0* holder;
    int* status;
};

struct Arg_1400577d0;
void* bhkNPCollisionObject_AccessWorld(Arg_1400577d0* arg);
void BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(Holder_1400577d0* holder, void* obj, Arg_1400577d0* arg, int flag);

int lambda_9ecf11c3_op_call(Ctx_1400577d0* ctx, Arg_1400577d0* arg)
{
    void* obj = bhkNPCollisionObject_AccessWorld(arg);
    if (obj)
    {
        BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(ctx->holder, obj, arg, 0);
        Holder_1400577d0* h = ctx->holder;
        Shared_1400577d0* r = h->ref;
        if (r)
            r->Release();
        h->ref = 0;
        *ctx->status = 0;
        return 0;
    }
    *ctx->status = 3;
    return 0;
}
}   // namespace f4m_1400577d0

// @f4 0x140057890
// <lambda_1365669b757acdebbbc096e80f1525b0>::operator()   bgsconveyorbelt.cpp:250
namespace f4m_140057890 {
uint64_t bhkNPCollisionObject_AccessWorld(uint64_t);
uint64_t BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t lambda_1365669b_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = bhkNPCollisionObject_AccessWorld(arg2);
    if (callResult1 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(value2, callResult1, arg2, 0);
    return 0;
}
}   // namespace f4m_140057890

// @f4 0x140057a30
// <lambda_36ad81089a2d7634b7637bc6fcb3ea88>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140057a30 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_36ad8108_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140057a30

// @f4 0x140057ab0
// <lambda_9d2ebbad3fa8c59f44a5bd074c33e858>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140057ab0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_9d2ebbad_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140057ab0

// @f4 0x140057b40
// <lambda_d1f26e28755bab01c5e0351c6307ba6a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140057b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1f26e28_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140057b40

// @f4 0x140057b90
// <lambda_d1f26e28755bab01c5e0351c6307ba6a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140057b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1f26e28(ManagedObject* const& object)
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
}   // namespace f4m_140057b90

// @f4 0x140057c10
// <lambda_92d99a07c3bc78983147c7ac0e9dd471>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140057c10 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_92d99a07_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140057c10

// @f4 0x140057c30
// <lambda_92d99a07c3bc78983147c7ac0e9dd471>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140057c30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_92d99a07(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140057c30

// @f4 0x140057c60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:438
namespace f4m_140057c60 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140057c60

// @f4 0x140057dd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int   bstscattertable.h:1058
namespace f4m_140057dd0 {
extern "C" void BSCRC32_GenerateCRC(int* out, uint32_t key, int zero);
extern "C" bool BSTScatterTableKernel_SetAt(void* self, void* array, int value, void* a4, void* a5, void* a6);
extern "C" void BSTScatterTableBase_Rehash(void* self);

struct Owner {
    char pad00[8];
    uint32_t field08;
    char pad0c[0x18c];
    void* array;
};

bool BSTScatterTableBase_SetAtImpl(Owner* self, uint32_t* name, void* a3, void* a4)
{
    int value;
    BSCRC32_GenerateCRC(&value, *name, 0);
    int parsed = value;
    bool found = BSTScatterTableKernel_SetAt(self, self->array, parsed, name, a3, a4);
    while (!found) {
        BSTScatterTableBase_Rehash(self);
        found = BSTScatterTableKernel_SetAt(self, self->array, parsed, name, a3, a4);
    }
    return found;
}
}   // namespace f4m_140057dd0

// @f4 0x140057e70
// BSVisit::TraverseScenegraphNPCollision<<lambda_1365669b757acdebbbc096e80f1525b0> >   bsnodevisitation.h:241
namespace f4m_140057e70 {
class hknpBSWorld;
class hknpSurfaceVelocity;
struct NiAVObject;
struct NiNode;

class bhkNPCollisionObject
{
};

struct NiCollisionObject
{
    virtual void Unknown00() = 0;
    virtual void Unknown01() = 0;
    virtual void Unknown02() = 0;
    virtual void Unknown03() = 0;
    virtual void Unknown04() = 0;
    virtual void Unknown05() = 0;
    virtual void Unknown06() = 0;
    virtual void Unknown07() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown09() = 0;
    virtual void Unknown0A() = 0;
    virtual void Unknown0B() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown0D() = 0;
    virtual void Unknown0E() = 0;
    virtual void Unknown0F() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown11() = 0;
    virtual void Unknown12() = 0;
    virtual void Unknown13() = 0;
    virtual void Unknown14() = 0;
    virtual void Unknown15() = 0;
    virtual void Unknown16() = 0;
    virtual void Unknown17() = 0;
    virtual void Unknown18() = 0;
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject() = 0;
};

struct NiAVObject
{
    virtual void Unknown00() = 0;
    virtual void Unknown01() = 0;
    virtual void Unknown02() = 0;
    virtual void Unknown03() = 0;
    virtual NiNode* IsNode_2() = 0;

    char pad08[0xF8];
    NiCollisionObject* m_spCollisionObject; // 0x100
    char pad108[0x18];
};

struct NiNode : NiAVObject
{
    char pad120[8];
    NiAVObject** m_pChildren;       // 0x128
    unsigned short m_usCapacity;    // 0x130
    unsigned short m_usSize;        // 0x132
};

namespace BGSConveyorBelt
{
    class ConveyorBelt
    {
    public:
        void SetSurfaceVelocity(hknpBSWorld& world, const bhkNPCollisionObject& object, hknpSurfaceVelocity* velocity);
    };
}

struct TraverseVisitor
{
    BGSConveyorBelt::ConveyorBelt* m_pBelt;

    void operator()(hknpBSWorld& world, const bhkNPCollisionObject& object, hknpSurfaceVelocity* velocity) const
    {
        m_pBelt->SetSurfaceVelocity(world, object, velocity);
    }
};

extern "C" hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* object);

enum BSVisitControl
{
    VisitContinue = 0,
    VisitStop = 1
};

BSVisitControl BSVisit_TraverseScenegraphNPCollision(NiAVObject* apAVObject, const TraverseVisitor& visitor)
{
    unsigned int visited = 0;
    BSVisitControl control = VisitContinue;
    if (apAVObject != nullptr)
    {
        NiCollisionObject* collision = apAVObject->m_spCollisionObject;
        if (collision != nullptr && collision->IsbhkNPCollisionObject() != nullptr)
        {
            bhkNPCollisionObject* npObject = reinterpret_cast<bhkNPCollisionObject*>(collision);
            hknpBSWorld* world = bhkNPCollisionObject_AccessWorld(npObject);
            if (world != nullptr)
                visitor(*world, *npObject, nullptr);
        }

        NiNode* node = apAVObject->IsNode_2();
        if (node != nullptr)
        {
            unsigned int childCount = node->m_usSize;
            if (childCount != 0)
            {
                unsigned __int64 childIndex = 0;
                do
                {
                    if (control == VisitStop)
                        break;
                    NiAVObject* child = node->m_pChildren[childIndex];
                    control = BSVisit_TraverseScenegraphNPCollision(child, visitor);
                    ++visited;
                    ++childIndex;
                } while (visited < childCount);
            }
        }
    }
    return control;
}
}   // namespace f4m_140057e70

// @f4 0x140057f50
// BSVisit::TraverseScenegraphNPCollision<<lambda_35216c8d724d3d94cbef3f88da84fd32> >   bsnodevisitation.h:241
namespace f4m_140057f50 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_35216c8d_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_2(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_35216c8d_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_2(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140057f50

// @f4 0x140058030
// BSVisit::TraverseScenegraphNPCollision<<lambda_9ecf11c3dcddbc5a925bb21a0e6b71da> >   bsnodevisitation.h:241
namespace f4m_140058030 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_9ecf11c3_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_3(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_9ecf11c3_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_3(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140058030

// @f4 0x140058110
// BSVisit::TraverseScenegraphNPCollision<<lambda_fc2cdbda2343a14322f8d468ceb70acb> >   bsnodevisitation.h:241
namespace f4m_140058110 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_fc2cdbda_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_4(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_fc2cdbda_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_4(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140058110

// @f4 0x140058260
// hknpThreadSafetyCheck::Accessor<1>::Accessor<1>   hknpthreadsafetycheck.h:51
namespace f4m_140058260 {
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(void*);
struct S { void* field0; };
S* hknpThreadSafetyCheck_Accessor_ctor(S* self, void* p)
{
    self->field0 = p;
    hknpThreadSafetyCheck_acquireWriteAccess(p);
    return self;
}
}   // namespace f4m_140058260

// @f4 0x140058280
// hknpThreadSafetyCheck::Accessor<0>::Accessor<0>   hknpthreadsafetycheck.h:51
namespace f4m_140058280 {
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void*);
struct S { void* field0; };
S* hknpThreadSafetyCheck_Accessor_ctor_2(S* self, void* p)
{
    self->field0 = p;
    hknpThreadSafetyCheck_acquireReadAccess(p);
    return self;
}
}   // namespace f4m_140058280

// @f4 0x1400582a0
// AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt,BSTCreateFactoryManager<unsigned int,InitActionI,16> >::AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt,BSTCreateFactoryManager<unsigned int,InitAct   bstcreatefactory.h:124
namespace f4m_1400582a0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const DAT_142c4c768;
// vtable of AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const DAT_142c4c788;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the InitActionI
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSConveyorBeltConveyorBelt(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c4c768;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142c4c788;
    return creator;
}
}   // namespace f4m_1400582a0

// @f4 0x1400582f0
// AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt,InitActionI>,BSTCreateFactoryManager<unsigned int,InitActionI,16> >::AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::Conveyor   bstfactory.h:205
namespace f4m_1400582f0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const DAT_142c4c768;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): registers the creator under its key with the InitActionI factory manager.
const void** AutoRegisterFactory_BGSConveyorBeltConveyorBelt(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c4c768;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1400582f0

// @f4 0x140058430
// BGSConveyorBelt::ConveyorBelt::ConveyorBelt   bgsconveyorbelt.cpp:61
namespace f4m_140058430 {
// src: PC_PDB_2019 0x140058430 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142c4c6e8[];

extern __m128 DAT_142c4c7e0;
void* BSFixedString_ctor(void* self);

namespace BGSConveyorBelt {
class ConveyorBelt
{
public:
    ConveyorBelt();

    void* vtable00;
    uint64_t unk08;   // 08
    struct { uint64_t unk00; } spSurfVel;   // 10 hkRefPtr<hknpLinearSurfaceVelocity>
    uint8_t Target[0x8];   // 18 BSFixedString
    struct { __m128 unk00; } LinVelLS;   // 20 hkVector4f
    bool On;   // 30
    bool Reverse;   // 31
};
}


BGSConveyorBelt::ConveyorBelt::ConveyorBelt()
{
    unk08 = 0;
    ((void**)this)[0] = (void*)DAT_142c4c6e8;
    spSurfVel.unk00 = 0;
    BSFixedString_ctor(&Target);
    (&LinVelLS.unk00)[0] = DAT_142c4c7e0;
    On = false;
    Reverse = false;
}
}   // namespace f4m_140058430

// @f4 0x140058490
// bhkAutoWorldMark::bhkAutoWorldMark   bhkautoworldmark.h:65
namespace f4m_140058490 {
uint64_t hknpBSWorld_markForWrite(uint64_t);
uint64_t hknpBSWorld_markForRead(uint64_t);

extern __declspec(thread) uint8_t bhkAutoWorldMark_UseEmptyMarks;

uint64_t bhkAutoWorldMark_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(arg3);
    const uint8_t value411 = bhkAutoWorldMark_UseEmptyMarks;
    if (!(value411 != 0)) {
        if (!(arg2 == 0)) {
            if (!(static_cast<uint32_t>(arg3) != 0)) {
                hknpBSWorld_markForRead(arg2);
            } else {
                hknpBSWorld_markForWrite(arg2);
            }
        }
    } else {
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 2;
    }
    return arg1;
}
}   // namespace f4m_140058490

// @f4 0x140058590
// hkRefPtr<hknpLinearSurfaceVelocity>::~hkRefPtr<hknpLinearSurfaceVelocity>   hkrefptr.inl:61
namespace f4m_140058590 {
class hkClass;

class hkReferencedObject140058590 {
public:
    virtual ~hkReferencedObject140058590();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140058590 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140058590 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140058590(hkReferencedObject140058590*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140058590* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_140058590

// @f4 0x140058610
// BGSConveyorBelt::ConveyorBelt::~ConveyorBelt
namespace f4m_140058610 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0(int);
};


extern unsigned char DAT_142c4c6a8[];
void* BSFixedString_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BGSConveyorBelt_ConveyorBelt_dtor(Object* apArg1)
{
    BSFixedString_dtor(&apArg1->m18);
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    (&apArg1->m0)[0] = DAT_142c4c6a8;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf0(1);
        return;
    }
}
}   // namespace f4m_140058610

// @f4 0x1400586c0
// bhkAutoWorldMark::~bhkAutoWorldMark   bhkautoworldmark.h:101
namespace f4m_1400586c0 {
extern "C" void hknpBSWorld_unmarkForRead(void*);
extern "C" void hknpBSWorld_unmarkForWrite(void*);
struct S { void* field0; uint32_t field8; };
void bhkAutoWorldMark_dtor(S* self)
{
    void* p = self->field0;
    if (p) {
        if (self->field8 == 0) hknpBSWorld_unmarkForRead(p);
        else hknpBSWorld_unmarkForWrite(p);
        self->field0 = nullptr;
        self->field8 = 2;
    }
}
}   // namespace f4m_1400586c0

// @f4 0x140058710
// BGSConveyorBelt::ConveyorBelt::operator new   bgsconveyorbelt.cpp:53
namespace f4m_140058710 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BGSConveyorBelt_ConveyorBelt_op_new(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_140058710

// @f4 0x140058760
// hknpLinearSurfaceVelocity::operator new   hknplinearsurfacevelocity.h:29
namespace f4m_140058760 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpLinearSurfaceVelocity_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_140058760

// @f4 0x140058790
// BGSConveyorBelt::ConveyorBelt::operator delete   bgsconveyorbelt.cpp:53
namespace f4m_140058790 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag set.
void FreeAlignedAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, true);
}
}   // namespace f4m_140058790

// @f4 0x1400587e0
// hkRefPtr<hknpLinearSurfaceVelocity>::operator=   hkrefptr.inl:109
namespace f4m_1400587e0 {
struct RefObj {
    void** vt;
    volatile long ref;
};

struct Holder {
    RefObj* ptr;
};

void hkRefPtr_op_assign(Holder* self, RefObj* obj)
{
    if (obj && *(uint16_t*)((char*)obj + 0xa) != 0) {
        long old, nv;
        for (;;) {
            old = obj->ref;
            nv = (long)(((((uint32_t)old + 1u) ^ (uint32_t)old) & 0xffffu) ^ (uint32_t)old);
            if (_InterlockedCompareExchange(&obj->ref, nv, old) == old)
                break;
        }
    }
    RefObj* old = self->ptr;
    if (old && *(uint16_t*)((char*)old + 0xa) != 0) {
        long o, nv;
        for (;;) {
            o = old->ref;
            nv = (long)(((((uint32_t)o - 1u) ^ (uint32_t)o) & 0xffffu) ^ (uint32_t)o);
            if (_InterlockedCompareExchange(&old->ref, nv, o) == o)
                break;
        }
        if ((uint16_t)nv == 0) {
            void** vt = old->vt;
            ((void(*)(RefObj*))vt[3])(old);
        }
    }
    self->ptr = obj;
}
}   // namespace f4m_1400587e0

// @f4 0x1400588f0
// AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt,BSTCreateFactoryManager<unsigned int,InitActionI,16> >::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400588f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* AutoRegisterCreator_scalar_deleting_destructor(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400588f0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140058940
// AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt,InitActionI>,BSTCreateFactoryManager<unsigned int,InitActionI,16> >::`scalar deleting destructor'
namespace f4m_140058940 {
class InitActionI;

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

struct ConveyorBeltActionRegistrar : IBSTCreator<InitActionI>
{
    ConveyorBeltActionRegistrar* AutoRegisterFactory_scalar_deleting_destructor(uint32_t deletionFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ConveyorBeltActionRegistrar* ConveyorBeltActionRegistrar::AutoRegisterFactory_scalar_deleting_destructor(uint32_t deletionFlags)
{
    IBSTCreator<InitActionI>::~IBSTCreator();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140058940

// @f4 0x140058990
// BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt,InitActionI>::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_140058990 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* BSTDerivedCreator_scalar_deleting_destructor(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140058990
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x1400589e0
// IBSTCreator<InitActionI>::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400589e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* IBSTCreator_scalar_deleting_destructor(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400589e0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140058a30
// BGSConveyorBelt::ConveyorBelt::`scalar deleting destructor'
namespace f4m_140058a30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSConveyorBelt_ConveyorBelt_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSConveyorBelt_ConveyorBelt_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSConveyorBelt_ConveyorBelt_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140058a30

// @f4 0x140058a90
// InitActionI::`scalar deleting destructor'
namespace f4m_140058a90 {
// InitActionI_scalar_deleting_destructor: InitActionI, virtual function slot 0 (the deleting destructor). Deletes the
// owned action, then returns the object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class OwnedAction
{
public:
    virtual ~OwnedAction();
};

class InitActionI
{
public:
    virtual ~InitActionI()
    {
        delete action;
    }

    InitActionI* InitActionI_scalar_deleting_destructor(unsigned int a_flags);

    OwnedAction* action;
};

InitActionI* InitActionI::InitActionI_scalar_deleting_destructor(unsigned int a_flags)
{
    this->InitActionI::~InitActionI();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140058a90

// @f4 0x140058bd0
// BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt,InitActionI>::Destroy   bstcreatefactory.h:111
#pragma push_macro("InitActionI_DESTRUCTOR_DECLARED")
namespace f4m_140058bd0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef InitActionI_DESTRUCTOR_DECLARED
#define InitActionI_DESTRUCTOR_DECLARED
class InitActionI {
public:
    virtual ~InitActionI();
};
#endif

void BSTDerivedCreator_Destroy(void*, InitActionI* product)
{
    delete product;
}
}   // namespace f4m_140058bd0
#pragma pop_macro("InitActionI_DESTRUCTOR_DECLARED")

// @f4 0x140058bf0
// NiAVObject::GetCollisionObject   niavobject.inl:448
namespace f4m_140058bf0 {
// An object holding a pointer member at offset 0x100.
struct Object140058bf0 {
    uint8_t unk000[0x100];
    void* unk100;

    void* NiAVObject_GetCollisionObject();
};

// Returns the pointer stored at 0x100.
void* Object140058bf0::NiAVObject_GetCollisionObject()
{
    return unk100;
}
}   // namespace f4m_140058bf0

// @f4 0x140058c00
// LOADED_REF_DATA::GetFlag   tesobjectrefr.h:330
namespace f4m_140058c00 {
struct Obj_140058c00 {
    char pad[0x20];
    uint16_t flags;
};

bool LOADED_REF_DATA_GetFlag(const Obj_140058c00* self, uint32_t mask)
{
    return (mask & self->flags) != 0;
}
}   // namespace f4m_140058c00

// @f4 0x140058c10
// TESObjectREFR::GetLoadedDataFlag   tesobjectrefr.h:1526
namespace f4m_140058c10 {
struct Sub58c10 {
    char pad[0x20];
    uint16_t flags;
};
struct T58c10 {
    char pad[0xf0];
    Sub58c10* sub;
};

bool TESObjectREFR_GetLoadedDataFlag(T58c10* self, uint32_t mask) {
    Sub58c10* s = self->sub;
    bool result = false;
    if (s)
        result = (mask & s->flags) != 0;
    return result;
}
}   // namespace f4m_140058c10

// @f4 0x140058c30
// NiAVObject::GetLocalTransform   niavobject.inl:361
namespace f4m_140058c30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* NiAVObject_GetLocalTransform(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_140058c30

// @f4 0x140058c40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:236
namespace f4m_140058c40 {
// BSTScatterTableEntry<uint, IBSTCreator<InitActionI>*>: one slot of the hash table.
struct UintIBSTCreatorInitActionIEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorInitActionIEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<InitActionI>*: the counts of a hash table.
struct UintIBSTCreatorInitActionIEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorInitActionIEntry* BSTScatterTableKernel_GetNewEntry(UintIBSTCreatorInitActionIEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorInitActionIEntry* UintIBSTCreatorInitActionIEntryKernel::BSTScatterTableKernel_GetNewEntry(UintIBSTCreatorInitActionIEntry* entries)
{
    UintIBSTCreatorInitActionIEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140058c40

// @f4 0x140058cb0
// BGSConveyorBelt::ConveyorBelt::GetType   bgsconveyorbelt.cpp:403
namespace f4m_140058cb0 {
// BGSConveyorBelt_ConveyorBelt_GetType: returns the constant 2.
// src: reasoned â€” immediate-return shape.
int BGSConveyorBelt_ConveyorBelt_GetType(void* self) { return 2; }
}   // namespace f4m_140058cb0

// @f4 0x140058cc0
// InitActionI::GetType   extrainitactions.h:70
namespace f4m_140058cc0 {
class InitActionI {
public:
    uint32_t InitActionI_GetType() const;
};

uint32_t InitActionI::InitActionI_GetType() const
{
    return 0;
}
}   // namespace f4m_140058cc0

// @f4 0x140058cd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:217
namespace f4m_140058cd0 {
struct T58cd0 {
    char pad[4];
    uint32_t count;
};

void* BSTScatterTableKernel_HashToEntry(T58cd0* self, void* base, uint32_t arg) {
    uint64_t idx = (uint64_t)(self->count - 1) & (uint64_t)arg;
    return (char*)base + idx * 24;
}
}   // namespace f4m_140058cd0

// @f4 0x140058cf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:701
namespace f4m_140058cf0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_140058cf0

// @f4 0x140058d10
// BGSConveyorBelt::ConveyorBelt::LoadGame   bgsconveyorbelt.cpp:370
namespace f4m_140058d10 {
// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    uint8_t pad28[0x50 - 0x28];
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }

    __m128 m_quad;
};

class ExtraInitActions;

// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void vf01();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);   // slot 2

    uint8_t pad08[0x10 - 0x08];
};

// src: PC_PDB_2019 (ExtraInitActions)
class ExtraInitActions
{
public:
    InitActionI* Find(uint32_t type) const;
    bool Remove(InitActionI* action);

    uint8_t pad00[0x18];
    InitActionI* upHead;    // 18
};

namespace BGSConveyorBelt
{
    // src: PC_PDB_2019 (BGSConveyorBelt::ConveyorBelt)
    class ConveyorBelt : public InitActionI
    {
    public:
        virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);

        void* spSurfVel;        // 10
        BSFixedString Target;   // 18
        hkVector4f LinVelLS;    // 20
        bool On;                // 30
        bool Reverse;           // 31
    };
}

// src: PC_PDB_2019 0x140058d10
void BGSConveyorBelt::ConveyorBelt::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions)
{
    while (InitActionI* action = arActions.Find(2))
        arActions.Remove(action);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(Target);
    float z, x, y, w;
    apLoadGameBuffer->LoadDataEndian(&x, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&y, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&z, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&w, 4, 4);
    LinVelLS.set(x, y, z, w);
    apLoadGameBuffer->LoadDataEndian(&On, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&Reverse, 1, 1);
}
}   // namespace f4m_140058d10

// @f4 0x140058e20
// InitActionI::LoadGame   extrainitactions.h:66
namespace f4m_140058e20 {
// Does nothing (an empty override or callback).
void InitActionI_LoadGame()
{
}
}   // namespace f4m_140058e20

// @f4 0x140058e30
// bhkAutoWorldMark::MarkWorld   bhkautoworldmark.h:111
namespace f4m_140058e30 {
void hknpBSWorld_markForRead(void* p);
void hknpBSWorld_markForWrite(void* p);

struct T58e30 {
    void* ptr;
    uint32_t flag;
};

void bhkAutoWorldMark_MarkWorld(T58e30* self) {
    void* p = self->ptr;
    if (!p)
        return;
    if (self->flag == 0)
        return hknpBSWorld_markForRead(p);
    return hknpBSWorld_markForWrite(p);
}
}   // namespace f4m_140058e30

// @f4 0x140058e50
// BGSConveyorBelt::ConveyorBelt::OnDetach   bgsconveyorbelt.cpp:180
namespace f4m_140058e50 {
// addr: 0x140058e50
// src: public PC_PDB_2019 0x140058e50

class BSFixedString_140058e50 {
public:
    void* pData;
};

class NiAVObject_140058e50 {
public:
    virtual void unk00();
    virtual void DeleteThis() throw();
    volatile long m_refCount;  // 0x08
};

class BSFlattenedBoneRef_140058e50 {
public:
    BSFlattenedBoneRef_140058e50() : spNode(0), unk08(-1) {}
    ~BSFlattenedBoneRef_140058e50() throw()
    {
        NiAVObject_140058e50* pObject = spNode;
        if (pObject && _InterlockedDecrement(&pObject->m_refCount) == 0)
            pObject->DeleteThis();
    }

    NiAVObject_140058e50* spNode;  // 0x00
    int unk08;                     // 0x08
};

class TESObjectREFR_140058e50 {
public:
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void unk2D();
    virtual void unk2E();
    virtual void unk2F();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk3A();
    virtual void unk3B();
    virtual void unk3C();
    virtual void unk3D();
    virtual void unk3E();
    virtual void unk3F();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk4A();
    virtual void unk4B();
    virtual void unk4C();
    virtual void unk4D();
    virtual void unk4E();
    virtual void unk4F();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk5A();
    virtual void unk5B();
    virtual void unk5C();
    virtual void unk5D();
    virtual void unk5E();
    virtual void unk5F();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68();
    virtual void unk69();
    virtual void unk6A();
    virtual void unk6B();
    virtual void unk6C();
    virtual void unk6D();
    virtual void unk6E();
    virtual void unk6F();
    virtual void unk70();
    virtual void unk71();
    virtual void unk72();
    virtual void unk73();
    virtual void unk74();
    virtual void unk75();
    virtual void unk76();
    virtual void unk77();
    virtual void unk78();
    virtual void unk79();
    virtual void unk7A();
    virtual void unk7B();
    virtual void unk7C();
    virtual void unk7D();
    virtual void unk7E();
    virtual void unk7F();
    virtual void unk80();
    virtual void unk81();
    virtual void unk82();
    virtual void unk83();
    virtual void unk84();
    virtual void unk85();
    virtual void unk86();
    virtual void unk87();
    virtual void unk88();
    virtual void unk89();
    virtual void unk8A();
    virtual void unk8B();
    virtual NiAVObject_140058e50* Get3D() throw();
};

class ConveyorBelt_140058e50 {
public:
    unsigned int BGSConveyorBelt_ConveyorBelt_OnDetach(TESObjectREFR_140058e50& arReference);
    virtual void unk00();
    virtual void unk08();
    void* unk08_pad;                       // 0x08
    void* spSurfVel;                       // 0x10
    BSFixedString_140058e50 Target;        // 0x18
    __m128 LinVelLS;                       // 0x20
    bool On;                               // 0x30
    bool Reverse;                          // 0x31
};

struct CollisionFunctor_140058e50 {
    ConveyorBelt_140058e50* pBelt;
    unsigned int* pResult;

    CollisionFunctor_140058e50(ConveyorBelt_140058e50* apBelt, unsigned int* apResult)
        : pBelt(apBelt), pResult(apResult) {}
    void operator()(NiAVObject_140058e50* apObject) const;
};

extern "C" bool BSFlattenedBoneTree_GetBoneByName(NiAVObject_140058e50* apRoot, BSFixedString_140058e50 const& arName, BSFlattenedBoneRef_140058e50& arRef) throw();
extern "C" void BSVisit_TraverseScenegraphNPCollision_3(NiAVObject_140058e50* apRoot, CollisionFunctor_140058e50& arFunctor) throw();

unsigned int ConveyorBelt_140058e50::BGSConveyorBelt_ConveyorBelt_OnDetach(TESObjectREFR_140058e50& arReference)
{
    unsigned int res = 5;
    if (spSurfVel)
    {
        NiAVObject_140058e50* pRoot = arReference.Get3D();
        if (pRoot)
        {
            BSFlattenedBoneRef_140058e50 refData;
            if (BSFlattenedBoneTree_GetBoneByName(pRoot, Target, refData))
            {
                CollisionFunctor_140058e50 functor(this, &res);
                BSVisit_TraverseScenegraphNPCollision_3(refData.spNode, functor);
            }
            else
            {
                res = 2;
            }
        }
        else
        {
            res = 1;
        }
    }
    return res;
}
}   // namespace f4m_140058e50

// @f4 0x140058f10
// BGSConveyorBelt::ConveyorBelt::OnFinishLoadGame   bgsconveyorbelt.cpp:396
namespace f4m_140058f10 {
struct SubData {
    uint8_t pad0[0x20];
    uint8_t flags;
};

struct Target {
    uint8_t pad0[0xf0];
    SubData* subData;
};

class Handler {
public:
    virtual void VFunc0();
    virtual void Process(Target* target);
};

static inline bool HasFlag(Target* target)
{
    SubData* sub = target->subData;
    if (sub) {
        return sub->flags & 1;
    }
    return false;
}

void BGSConveyorBelt_ConveyorBelt_OnFinishLoadGame(Handler* handler, Target* target)
{
    if (HasFlag(target)) {
        handler->Process(target);
    }
}
}   // namespace f4m_140058f10

// @f4 0x140059010
// BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_140059010 {
// BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit>::RegisterFactory  // src: PDB 1.10.155

struct BSTFactoryManagerInitAction // src: PDB 1.10.155
{
    char header[8];
    char factories; // scatter table begins at offset 8  // src: PDB 1.10.155
};

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
extern void BSTScatterTableBase_SetAtImpl_2(void* aTable, const unsigned int* aKey, const void** aCreator);

char BSTFactoryManager_RegisterFactory(BSTFactoryManagerInitAction* aThis, const unsigned int* arName, const void* apFactory)
{
    BSTScatterTableBase_SetAtImpl_2(&aThis->factories, arName, &apFactory);
    return 1;
}
}   // namespace f4m_140059010

// @f4 0x140059030
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int   bstscattertable.h:916
namespace f4m_140059030 {
void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

struct ScatterEntry {
    uint32_t key;
    uint32_t unk04;
    void* value;
    ScatterEntry* next;
};

// Scatter table with a fixed inline buffer of 16 entries.
struct FixedScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;
    ScatterEntry storage[16];
    ScatterEntry* entries;

    bool BSTScatterTableKernel_SetAt_2(ScatterEntry* table, uint32_t hash, const ScatterEntry& entry);
    void BSTScatterTableBase_Rehash();
};

// Rebuilds the table in its buffer at the next capacity and re-inserts the old entries.
void FixedScatterTable::BSTScatterTableBase_Rehash()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 16;
    ScatterEntry* newEntries = storage;
    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    good = newCapacity;
    if (newEntries) {
        ScatterEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        while (remaining) {
            --remaining;
            entry->next = 0;
            ++entry;
        }
    }
    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(entries, hash, *entry);
            }
            ++entry;
        }
    }
}
}   // namespace f4m_140059030

// @f4 0x1400591c0
// BGSConveyorBelt::ConveyorBelt::SaveGame   bgsconveyorbelt.cpp:346
namespace f4m_1400591c0 {
class TESForm;

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    template <int I>
    float getComponent() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I, I, I, I))); }
    float operator()(int i) const { return m_quad.m128_f32[i]; }

    __m128 m_quad;
};

// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;    // slot 3

    uint8_t pad08[0x10 - 0x08];
};

namespace BGSConveyorBelt
{
    // src: PC_PDB_2019 (BGSConveyorBelt::ConveyorBelt)
    class ConveyorBelt : public InitActionI
    {
    public:
        virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

        void* spSurfVel;        // 10
        BSFixedString Target;   // 18
        hkVector4f LinVelLS;    // 20
        bool On;                // 30
        bool Reverse;           // 31
    };
}

// src: PC_PDB_2019 0x1400591c0
void BGSConveyorBelt::ConveyorBelt::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    InitActionI::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveString(Target.QString(), 0);
    float x = LinVelLS.getComponent<0>();
    float y = LinVelLS.getComponent<1>();
    float z = LinVelLS.getComponent<2>();
    float w = LinVelLS.getComponent<3>();
    apSaveGameBuffer->Write(x);
    apSaveGameBuffer->Write(y);
    apSaveGameBuffer->Write(z);
    apSaveGameBuffer->Write(w);
    apSaveGameBuffer->Write(On);
    apSaveGameBuffer->Write(Reverse);
}
}   // namespace f4m_1400591c0

// @f4 0x140059330
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:370
namespace f4m_140059330 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140059330

// @f4 0x140059480
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int   bstscattertable.h:1077
namespace f4m_140059480 {
// addr: 0x140df2ed0
// src: public symbol PC_PDB_2019 0x140df2ed0
// BSTScatterTableBase<...ActorMovementMessageMap<16>...>::SetAtImpl(aKey, aValue)

struct RawMessageHandlerElem_140df2ed0;
struct BSTScatterTableEntry_140df2ed0;
struct NoOpPreviousValueFunctor_140df2ed0 {};

class BSTScatterTableBase_140df2ed0;

// BSCRC32::GenerateCRC
extern void BSCRC32_GenerateCRC(uint32_t& result, uint32_t value, uint32_t seed);

inline uint32_t CalculateHash_140df2ed0(const uint32_t& aKey)
{
    uint32_t result;
    BSCRC32_GenerateCRC(result, aKey, 0);
    return result;
}

// BSTScatterTableKernel::SetAt, BSTScatterTableBase::Rehash
extern bool BSTScatterTableKernel_SetAt(BSTScatterTableBase_140df2ed0* self, BSTScatterTableEntry_140df2ed0* entries, uint32_t hash, const uint32_t& key, RawMessageHandlerElem_140df2ed0* const& value, NoOpPreviousValueFunctor_140df2ed0& functor);
extern void BSTScatterTableBase_Rehash(BSTScatterTableBase_140df2ed0* self);

class BSTScatterTableBase_140df2ed0 {
public:
    void BSTScatterTableBase_SetAtImpl_2(const uint32_t& aKey, RawMessageHandlerElem_140df2ed0* const& aValue);

    char pad000[0x198];
    BSTScatterTableEntry_140df2ed0* entries;
};

void BSTScatterTableBase_140df2ed0::BSTScatterTableBase_SetAtImpl_2(const uint32_t& aKey, RawMessageHandlerElem_140df2ed0* const& aValue)
{
    const uint32_t hash = CalculateHash_140df2ed0(aKey);
    NoOpPreviousValueFunctor_140df2ed0 functor;
    while (!BSTScatterTableKernel_SetAt(this, entries, hash, aKey, aValue, functor)) {
        BSTScatterTableBase_Rehash(this);
    }
}
}   // namespace f4m_140059480

// @f4 0x140059550
// BGSConveyorBelt::ConveyorBelt::SetOn   bgsconveyorbelt.cpp:286
namespace f4m_140059550 {
struct RefCountedHandle_140059550
{
    virtual void unk00();
    virtual void unk08();

    long refCount;      
};

struct SmartPointer_140059550
{
    RefCountedHandle_140059550* ptr;   
    int unk08;                         
};

struct SourceObject_140059550
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void* unk460();
};

struct TargetObject_140059550
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t flag30;     
};

bool BSFlattenedBoneTree_GetBoneByName(void* object, void* out, SmartPointer_140059550* result);
void BSVisit_TraverseScenegraphNPCollision_2(RefCountedHandle_140059550* handle, TargetObject_140059550** arg);

void BGSConveyorBelt_ConveyorBelt_SetOn(TargetObject_140059550* target, SourceObject_140059550* source, uint8_t value)
{
    if (target->flag30 == value)
        return;

    target->flag30 = value;

    if (target->unk10 == 0)
        return;

    void* found = source->unk460();
    if (found == 0)
        return;

    SmartPointer_140059550 sp;
    sp.ptr = 0;
    sp.unk08 = -1;

    if (BSFlattenedBoneTree_GetBoneByName(found, &target->unk18, &sp))
    {
        TargetObject_140059550* arg = target;
        BSVisit_TraverseScenegraphNPCollision_2(sp.ptr, &arg);
    }

    RefCountedHandle_140059550* handle = sp.ptr;
    if (handle != 0)
    {
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->unk08();
    }
}
}   // namespace f4m_140059550

// @f4 0x140059620
// BGSConveyorBelt::ConveyorBelt::SetSurfaceVelocity   bgsconveyorbelt.cpp:84
namespace f4m_140059620 {
// addr: 0x140059620
// src: PC_PDB_2019 0x140059620
// src: public symbol name, PC_PDB_2019 0x140059620

// hkStringPtr
struct hkStringPtr_140059620
{
    const char* m_stringAndFlag;

    ~hkStringPtr_140059620() { hkStringPtr_dtor(); }

    // destructor body
    void hkStringPtr_dtor() throw();
};

// hknpMaterialId
struct hknpMaterialId_140059620
{
    unsigned short m_value;
};

struct hknpSurfaceVelocity_140059620;

// hknpMaterial
struct hknpMaterial_140059620
{
    hkStringPtr_140059620 m_name;                       // 0x00
    char pad08[0x28];
    hknpSurfaceVelocity_140059620* m_surfaceVelocity;   // 0x30
    char pad38[0x18];

    hknpMaterial_140059620(const hknpMaterial_140059620& other) { hknpMaterial_ctor(other); }

    // copy constructor body
    void hknpMaterial_ctor(const hknpMaterial_140059620& other) throw();
};

// hknpMaterialLibrary
struct hknpMaterialLibrary_140059620
{
    char pad00[0x28];
    hknpMaterial_140059620* m_entries;                  // 0x28

    hknpMaterial_140059620& getEntry(hknpMaterialId_140059620 id) { return m_entries[id.m_value]; }

    // updateEntry
    void hknpMaterialLibrary_updateEntry(hknpMaterialId_140059620 id, const hknpMaterial_140059620& material) throw();
};

// hknpThreadSafetyCheck
struct hknpThreadSafetyCheck_140059620
{
    // acquireReadAccess
    void hknpThreadSafetyCheck_acquireReadAccess() throw();
    // releaseReadAccess
    void hknpThreadSafetyCheck_releaseReadAccess() throw();
    // acquireWriteAccess
    void hknpThreadSafetyCheck_acquireWriteAccess() throw();
    // releaseWriteAccess
    void hknpThreadSafetyCheck_releaseWriteAccess() throw();
};

// hknpBodyId
struct hknpBodyId_140059620
{
    hknpBodyId_140059620() throw() {}
    unsigned int m_value;
};

// hknpCollisionFlags
struct hknpCollisionFlags_140059620
{
    unsigned int m_value;
};

// hknpBody
struct hknpBody_140059620
{
    char pad00[0x70];
    hknpMaterialId_140059620 m_materialId;              // 0x70
};

// scoped read access
struct hknpReadLock_140059620
{
    hknpThreadSafetyCheck_140059620& m_check;

    hknpReadLock_140059620(hknpThreadSafetyCheck_140059620& check) : m_check(check) { m_check.hknpThreadSafetyCheck_acquireReadAccess(); }
    ~hknpReadLock_140059620() { m_check.hknpThreadSafetyCheck_releaseReadAccess(); }
};

// hknpWorld::RebuildCachesMode
enum RebuildCachesMode_140059620
{
    REBUILD_BROAD_PHASE_CACHES_140059620,
    DONT_REBUILD_CACHES_140059620
};

// hknpBSWorld
struct hknpBSWorld_140059620
{
    char pad0[0x5c8];
    hknpMaterialLibrary_140059620* m_materialLibrary;   // 0x5c8
    char pad1[0x690 - 0x5d0];
    hknpThreadSafetyCheck_140059620 m_threadSafetyCheck; // 0x690

    hknpMaterialLibrary_140059620* getMaterialLibrary()
    {
        hknpReadLock_140059620 lock(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    hknpMaterialLibrary_140059620* accessMaterialLibrary()
    {
        m_threadSafetyCheck.hknpThreadSafetyCheck_acquireWriteAccess();
        m_threadSafetyCheck.hknpThreadSafetyCheck_acquireReadAccess();
        m_threadSafetyCheck.hknpThreadSafetyCheck_releaseReadAccess();
        hknpMaterialLibrary_140059620* lib = m_materialLibrary;
        m_threadSafetyCheck.hknpThreadSafetyCheck_releaseWriteAccess();
        return lib;
    }

    // enableBodyFlags
    void hknpWorld_enableBodyFlags(hknpBodyId_140059620 id, hknpCollisionFlags_140059620 flags, RebuildCachesMode_140059620 mode) throw();
    // disableBodyFlags
    void hknpWorld_disableBodyFlags(hknpBodyId_140059620 id, hknpCollisionFlags_140059620 flags, RebuildCachesMode_140059620 mode) throw();
};

// bhkNPCollisionObject
struct bhkNPCollisionObject_140059620
{
    // GetBody
    const hknpBody_140059620* bhkNPCollisionObject_GetBody() const throw();
    // GetBodyId
    hknpBodyId_140059620 bhkNPCollisionObject_GetBodyId() const throw();
};

// BGSConveyorBelt::ConveyorBelt
struct ConveyorBelt_140059620
{
    // SetSurfaceVelocity
    void BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(hknpBSWorld_140059620& arWorld, const bhkNPCollisionObject_140059620& arColObj, hknpSurfaceVelocity_140059620* apSurfaceVel);
};

void ConveyorBelt_140059620::BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(hknpBSWorld_140059620& arWorld, const bhkNPCollisionObject_140059620& arColObj, hknpSurfaceVelocity_140059620* apSurfaceVel)
{
    hknpMaterialId_140059620 id = arColObj.bhkNPCollisionObject_GetBody()->m_materialId;
    hknpMaterial_140059620 material(arWorld.getMaterialLibrary()->getEntry(id));
    material.m_surfaceVelocity = apSurfaceVel;
    arWorld.accessMaterialLibrary()->hknpMaterialLibrary_updateEntry(id, material);
    hknpCollisionFlags_140059620 flags;
    flags.m_value = 0x2000000;
    if (apSurfaceVel)
        arWorld.hknpWorld_enableBodyFlags(arColObj.bhkNPCollisionObject_GetBodyId(), flags, REBUILD_BROAD_PHASE_CACHES_140059620);
    else
        arWorld.hknpWorld_disableBodyFlags(arColObj.bhkNPCollisionObject_GetBodyId(), flags, REBUILD_BROAD_PHASE_CACHES_140059620);
}
}   // namespace f4m_140059620

// @f4 0x140059740
// bhkAutoWorldMark::UnmarkWorld   bhkautoworldmark.h:126
namespace f4m_140059740 {
extern "C" void hknpBSWorld_unmarkForRead(void*);
extern "C" void hknpBSWorld_unmarkForWrite(void*);

struct S_140059740 { void* f0; int f8; };

void bhkAutoWorldMark_UnmarkWorld(S_140059740* self)
{
    void* p = self->f0;
    if (!p)
        return;
    if (self->f8 == 0)
        hknpBSWorld_unmarkForRead(p);
    else
        hknpBSWorld_unmarkForWrite(p);
    self->f0 = 0;
    self->f8 = 2;
}
}   // namespace f4m_140059740

// @f4 0x140059780
// hknpWorld::accessMaterialLibrary   hknpworld.inl:298
namespace f4m_140059780 {
// The first sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(void* sub);

// The second sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* sub);

// The third sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* sub);

// The fourth sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_releaseWriteAccess(void* sub);

// The sub-object reset four times in turn.  src: reasoned name
struct Sub {
    uint8_t m_pad000[0x30];
};

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x5c8];
    void* m_pField5c8;   // +0x5c8
    uint8_t m_pad5d0[0xc0];
    Sub m_sub690;        // +0x690
};

// A handle to the sub-object; the struct wrapper pins the register colouring.
// src: reasoned name
struct SubHandle {
    Sub* m_pSub;
};

// Resets the four sub-systems and returns the saved field.  src: reasoned name
void* hknpWorld_accessMaterialLibrary(Self* self)
{
    SubHandle handle;
    handle.m_pSub = &self->m_sub690;

    hknpThreadSafetyCheck_acquireWriteAccess(handle.m_pSub);
    hknpThreadSafetyCheck_acquireReadAccess(handle.m_pSub);
    hknpThreadSafetyCheck_releaseReadAccess(handle.m_pSub);

    void* r = self->m_pField5c8;

    hknpThreadSafetyCheck_releaseWriteAccess(handle.m_pSub);
    return r;
}
}   // namespace f4m_140059780

// @f4 0x1400597d0
// hkReferencedObject::addReference   hkreferencedobject.inl:118
namespace f4m_1400597d0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
};

void hkReferencedObject_addReference(Object* object)
{
    if (((object->unknown008 >> 16) & 0xFFFF) != 0)
    {
        _m_prefetchw(&object->unknown008);
        long* address = reinterpret_cast<long*>(&object->unknown008);
        uint32_t previous;
        uint32_t updated;
        do
        {
            previous = object->unknown008;
            updated = previous ^ ((previous ^ (previous + 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(address, updated, previous) != static_cast<long>(previous));
    }
}
}   // namespace f4m_1400597d0

// @f4 0x140059800
// hknpWorld::checkNotInSimulation   hknpworld.inl:402
namespace f4m_140059800 {
extern "C" {
    void hknpThreadSafetyCheck_acquireReadAccess(void* p);
    void hknpThreadSafetyCheck_releaseReadAccess(void* p);
}

void hknpWorld_checkNotInSimulation(char* self)
{
    char* p = self + 0x690;
    hknpThreadSafetyCheck_acquireReadAccess(p);
    hknpThreadSafetyCheck_releaseReadAccess(p);
}
}   // namespace f4m_140059800

// @f4 0x140059840
// hknpWorld::getMaterialLibrary   hknpworld.inl:289
namespace f4m_140059840 {
struct hknpThreadSafetyCheck {
  void acquireReadAccess();
  void releaseReadAccess();
};

struct ReadAccessGuard {
  hknpThreadSafetyCheck* check;

  ReadAccessGuard(hknpThreadSafetyCheck* value) : check(value) {
    check->acquireReadAccess();
  }
  ~ReadAccessGuard() {
    check->releaseReadAccess();
  }
};

uint64_t hknpWorld_getMaterialLibrary(int64_t argument1)
{
  ReadAccessGuard guard((hknpThreadSafetyCheck*)(argument1 + 0x690));
  return *(uint64_t*)(argument1 + 0x5c8);
}
}   // namespace f4m_140059840

// @f4 0x140059890
// hkRefPtr<hknpLinearSurfaceVelocity>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_140059890 {
struct VT_140059890 { char pad[0x18]; void (*dtor)(void*); };
struct Obj_140059890 { VT_140059890* vt; uint32_t ref; };

void hkRefPtr_setAndDontIncrementRefCount(Obj_140059890** self, Obj_140059890* p)
{
    Obj_140059890* old = *self;
    if (old && old != p && (uint16_t)(old->ref >> 16) != 0) {
        uint32_t o, n;
        do {
            o = old->ref;
            n = (o & 0xffff0000u) | ((o - 1) & 0xffffu);
        } while (_InterlockedCompareExchange((long*)&old->ref, n, o) != o);
        if ((uint16_t)n == 0)
            old->vt->dtor(old);
    }
    *self = p;
}
}   // namespace f4m_140059890

// @f4 0x1429a2a60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a2a70 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a2a70

// @f4 0x1429a2a70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a2a80 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a2a80

// @f4 0x1429a2a80
// BGSConveyorBelt::`dynamic initializer for 'ConveyorBeltVelocityNodeNameSC''   bgsconveyorbelt.cpp:419
namespace f4m_1429a2a90 {
struct BSFixedString;
extern BSFixedString ConveyorBeltVelocityNodeNameSC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void BGSConveyorBelt_destroy_ConveyorBeltVelocityNodeNameSC();
int atexit_f(void (*function)());

// Builds the global "ConveyorBeltVelocityNode" string and schedules its release.  src: STRING "ConveyorBeltVelocityNode"
int BGSConveyorBelt_init_ConveyorBeltVelocityNodeNameSC()
{
    BSFixedString_ctor_2(&ConveyorBeltVelocityNodeNameSC_f, "ConveyorBeltVelocityNode");
    return atexit_f(BGSConveyorBelt_destroy_ConveyorBeltVelocityNodeNameSC);
}
}   // namespace f4m_1429a2a90

// @f4 0x1429a2ab0
// BGSConveyorBelt::`dynamic initializer for 'ConveyorBeltsNodeNameSC''   bgsconveyorbelt.cpp:418
namespace f4m_1429a2ac0 {
struct BSFixedString;
extern BSFixedString ConveyorBeltsNodeNameSC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void BGSConveyorBelt_destroy_ConveyorBeltsNodeNameSC();
int atexit_f(void (*function)());

// Builds the global "ConveyorBeltsNode" string and schedules its release.  src: STRING "ConveyorBeltsNode"
int BGSConveyorBelt_init_ConveyorBeltsNodeNameSC()
{
    BSFixedString_ctor_2(&ConveyorBeltsNodeNameSC_f, "ConveyorBeltsNode");
    return atexit_f(BGSConveyorBelt_destroy_ConveyorBeltsNodeNameSC);
}
}   // namespace f4m_1429a2ac0

// @f4 0x1429a2ae0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a2af0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a2af0

// @f4 0x1429a2af0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a2b00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a2b00

// @f4 0x1429a2b10
// BGSConveyorBelt::`dynamic initializer for 'registerConveyorBelt''   bgsconveyorbelt.cpp:416
namespace f4m_1429a2b20 {
struct BSTScatterTable_1429a2b20 {
    uint8_t pad[0x198];
    void* entries;
};

struct BSTFactoryManager_1429a2b20 {
    uint64_t pad;
    BSTScatterTable_1429a2b20 table;
};

struct NoOpPreviousValueFunctor_1429a2b20 {};

extern "C" {
    extern void* BGSConveyorBelt_registerConveyorBelt;
    extern const uint32_t BGSConveyorBelt_ConveyorBelt_TypeC;
    extern const void* DAT_142c4c788[];
    void BGSConveyorBelt_destroy_registerConveyorBelt();
    int atexit(void (*func)(void));
    BSTFactoryManager_1429a2b20& BSTSingletonImplicit_QInstance();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_1429a2b20* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor_1429a2b20& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_1429a2b20* tbl);
}

static inline void InsertEntry_1429a2b20(BSTScatterTable_1429a2b20* table, uint32_t keyVal, const uint32_t& keyRef, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, keyVal, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_1429a2b20 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, keyRef, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, keyRef, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x1429a2b20
int InitCreator_1429a2b20() {
    {
        void* creator = &BGSConveyorBelt_registerConveyorBelt;
        BSTFactoryManager_1429a2b20& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry_1429a2b20(&mgr.table, 2, BGSConveyorBelt_ConveyorBelt_TypeC, creator);
        BGSConveyorBelt_registerConveyorBelt = const_cast<void*>(static_cast<const void*>(DAT_142c4c788));
    }
    return atexit(BGSConveyorBelt_destroy_registerConveyorBelt);
}
}   // namespace f4m_1429a2b20

// @f4 0x1429a2be0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a2bf0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458cf104;
extern "C" float DAT_1458cf108;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458cf104 = v;
    DAT_1458cf108 = v;
}
}   // namespace f4m_1429a2bf0

// @f4 0x1429a2c10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a2c20 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458cf0f4;
extern "C" float DAT_1458cf0f8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458cf0f4 = v;
    DAT_1458cf0f8 = v;
}
}   // namespace f4m_1429a2c20

// @f4 0x142b52980
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b52990 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b52990

// @f4 0x142b52990
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b529a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b529a0

// @f4 0x142b529a0
// BGSConveyorBelt::`dynamic atexit destructor for 'ConveyorBeltVelocityNodeNameSC''
namespace f4m_142b529b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ConveyorBeltVelocityNodeNameSC_f;
void BSFixedString_dtor(void *object);

void BGSConveyorBelt_destroy_ConveyorBeltVelocityNodeNameSC() { BSFixedString_dtor(&ConveyorBeltVelocityNodeNameSC_f); }
}   // namespace f4m_142b529b0

// @f4 0x142b529b0
// BGSConveyorBelt::`dynamic atexit destructor for 'ConveyorBeltsNodeNameSC''
namespace f4m_142b529c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ConveyorBeltsNodeNameSC_f;
void BSFixedString_dtor(void *object);

void BGSConveyorBelt_destroy_ConveyorBeltsNodeNameSC() { BSFixedString_dtor(&ConveyorBeltsNodeNameSC_f); }
}   // namespace f4m_142b529c0

// @f4 0x142b529c0
// BGSConveyorBelt::`dynamic atexit destructor for 'registerConveyorBelt''
namespace f4m_142b529d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4c728;
extern void* BGSConveyorBelt_registerConveyorBelt;

void BGSConveyorBelt_destroy_registerConveyorBelt()
{
    BGSConveyorBelt_registerConveyorBelt = &DAT_142c4c728;
}
}   // namespace f4m_142b529d0
