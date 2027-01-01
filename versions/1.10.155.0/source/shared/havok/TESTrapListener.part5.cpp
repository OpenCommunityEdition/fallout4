#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include <new>
#include "TESObjectREFR.h"
#include <xmmintrin.h>

// @f4 0x1406407e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406407f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406407f0

// @f4 0x140640830
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140640840 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140640840

// @f4 0x140640880
// TrapEntry::Run   testraplistener.cpp:59
namespace f4m_140640890 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t, uint64_t);

void TrapEntry_Run(int64_t argument1,uint64_t argument2,uint64_t argument3)



{

  int64_t *value1;

  int64_t *value2;

  

  value2 = *(int64_t **)(argument1 + 0x20);

  while (value2 != (int64_t *)0x0) {

    value1 = (int64_t *)value2[2];

    (*reinterpret_cast<const StoredCallback1*>((*value2 + 8)))((uint64_t)(value2), (uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(argument3));

    value2 = value1;

  }

  return;

}
}   // namespace f4m_140640890

// @f4 0x1406408f0
// TrapTargetEntry::Run   testraplistener.cpp:81
namespace f4m_140640900 {
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, void** out);

struct Cls_140640900 {
    uint8_t unk00[0x1c];
    uint32_t unk1c;
};

struct RefCounted_140640900 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void TrapTargetEntry_Run(Cls_140640900* self, void* a2, void* a3, bool* out)
{
    uint32_t handle = self->unk1c;
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[0x71])(ptr, a3, self);
        RefCounted_140640900* rc = reinterpret_cast<RefCounted_140640900*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    } else {
        *out = true;
    }
}
}   // namespace f4m_140640900

// @f4 0x140640d30
// ActiveTriggers::ClearCurrentRefs   testraplistener.cpp:606
namespace f4m_140640d40 {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t flag);
extern "C" void BSTArray_ConditionalRemove(void* self, void* ptr, bool flag);
extern "C" BSSpinLock ActiveTriggers_TriggerDataLock;
extern "C" char ActiveTriggers_ActiveTriggersA;
extern "C" volatile long DAT_1459db87c;

extern "C" void ActiveTriggers_ClearCurrentRefs(void* self)
{
    uint32_t value = *reinterpret_cast<uint32_t*>(self);
    BSSpinLock_Lock(&ActiveTriggers_TriggerDataLock, 0);
    BSTArray_ConditionalRemove(&ActiveTriggers_ActiveTriggersA, &value, false);
    long count = DAT_1459db87c;
    long next = count - 1;
    if (next == 0) {
        ActiveTriggers_TriggerDataLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1459db87c, next, count);
    } else {
        _InterlockedDecrement(&DAT_1459db87c);
    }
}
}   // namespace f4m_140640d40

// @f4 0x140640ee0
// ActiveTriggers::IgnoreActiveTriggerDeletion   testraplistener.cpp:635
namespace f4m_140640ef0 {
extern __declspec(thread) uint64_t ActiveTriggers_pIgnoreTriggerExitRefr;

void ActiveTriggers_IgnoreActiveTriggerDeletion(uint64_t arg1)
{
    ActiveTriggers_pIgnoreTriggerExitRefr = arg1;
}
}   // namespace f4m_140640ef0

// @f4 0x140640f10
// TESTrapListener::TESTrapListener   testraplistener.cpp:666
namespace f4m_140640f20 {
// src: PC_PDB_2019 0x140640f20 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BGSZoneTargetListener
{
public:
    BGSZoneTargetListener();
    virtual ~BGSZoneTargetListener();
    uint8_t pad08[0x8];
};

class bhkTrapListener
{
public:
    bhkTrapListener() : unk08(0) {}
    virtual ~bhkTrapListener();

    uint64_t unk08;   // 08
};

class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener
{
public:
    TESTrapListener();

    bool bForceUpdateAll;   // 20
};

TESTrapListener::TESTrapListener()
    : BGSZoneTargetListener(), bForceUpdateAll(false)
{
}
}   // namespace f4m_140640f20

// @f4 0x140640ff0
// TESTrapListener::GetListener   testraplistener.cpp:820
namespace f4m_140641000 {
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);

struct Cell_140641000 {
    uint8_t unk00[0xB8];
    void* cell;
};

extern "C" void* TESTrapListener_GetListener(Cell_140641000* self)
{
    if (self != nullptr) {
        void* cell = self->cell;
        if (cell != nullptr) {
            void* world = TESObjectCELL_GetbhkWorld(cell);
            if (world != nullptr) {
                void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(world) + 0x160);
                if (p != nullptr) {
                    return reinterpret_cast<uint8_t*>(p) - 0x10;
                }
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_140641000

// @f4 0x140641040
// TESTrapListener::CheckTargetValid   testraplistener.cpp:899
namespace f4m_140641050 {
// The state object reached through the owner's slot at 0xe0.  src: reasoned name
struct TargetState {
    char pad00[0x1a];
    uint8_t kind;  // 0x1a
};

// The owner of one target state.  src: reasoned name
struct TargetOwner {
    char pad00[0xe0];
    TargetState* target;  // 0xe0
};

extern "C" bool TESObjectACTI_GetCanInteract(void* arg, TargetOwner* owner);

// Hands the check to the target's own handler for the interactive kind, otherwise succeeds.  src: reasoned name
bool TargetOwner_Check(TargetOwner* owner, void* arg)
{
    if (owner->target->kind == 0x1b)
        return TESObjectACTI_GetCanInteract(arg, owner);
    return true;
}
}   // namespace f4m_140641050

// @f4 0x1406411c0
// TESTrapListener::Revert   testraplistener.cpp:921
namespace f4m_1406411d0 {
// src: PC_PDB_2019 0x1406411d0
// static void TESTrapListener::Revert() (Shared/Havok/TESTrapListener.cpp): under the active-trigger lock, forgets
// every active trap trigger.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class ActiveTriggers
{
public:
    // src: PC_PDB_2019 (ActiveTriggers::TrapTriggerInfo, reduced)
    struct TrapTriggerInfo
    {
        void* pTrap;                       // 00
        BSTSmallArray<void*, 1> TargetsA;  // 08
        char unk20[0x28 - 0x20];
    };
};

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> ActiveTriggers_ActiveTriggersA;   // the active trap triggers
extern BSSpinLock ActiveTriggers_TriggerDataLock;                                                         // their lock

// src: PC_PDB_2019 (TESTrapListener, reduced)
class TESTrapListener
{
public:
    static void Revert();
};

void TESTrapListener::Revert()
{
    ActiveTriggers_TriggerDataLock.Lock();
    ActiveTriggers_ActiveTriggersA.Clear(true);
    ActiveTriggers_TriggerDataLock.Unlock();
}
}   // namespace f4m_1406411d0

// @f4 0x140641290
// TESTrapListener::contactPointAddedCallback   testraplistener.cpp:682
namespace f4m_1406412a0 {
class TESObjectREFR;
class hknpBSWorld;
class ZoneEntry;

struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H
{
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;                    // +0x00
        uint32_t m_shapeKey;                    // +0x04
        uint16_t m_shapeMaterialId;             // +0x08
        uint32_t m_shapeCollisionFilterInfo;    // +0x0c
        uint64_t m_shapeUserData;               // +0x10
    };

    char m_position[0x10];              // 0x00 hkVector4f
    char m_normal[0x10];                // 0x10 hkVector4f
    float m_fraction;                   // 0x20 hkPadSpu<float>
    BodyInfo m_queryBodyInfo;           // 0x28
    BodyInfo m_hitBodyInfo;             // 0x40
    uint32_t m_queryType;               // 0x58
    uint32_t m_hitResult;               // 0x5c
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;                   // 0x1a
};

class TESObjectREFR : public TESForm
{
public:
    ObjectRefHandle GetHandle();

    char pad1b[0xe0 - 0x1b];
    TESForm* pObjectReference;          // 0xe0 (data.objectReference)
};

class TESObjectACTI
{
public:
    static bool GetCanInteract(TESObjectREFR& arActivator, TESObjectREFR& arActionRef);
};

namespace TESHavokUtilities
{
TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

class bhkWorld
{
public:
    char pad00[0x60];
    hknpBSWorld* pWorld;                // 0x60
};

class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener();
    ZoneEntry* AddZoneTargetPair(const hknpBSWorld& arWorld, const hknpCollisionResult& arCollision, ObjectRefHandle aZone, ObjectRefHandle aTarget, unsigned int auiFlags, bool abAdded);

    void* pad08;
};

class bhkTrapListener
{
public:
    virtual ~bhkTrapListener();
protected:
    virtual bool contactPointAddedCallback(const hknpCollisionResult& arCollision) = 0;
public:
    bhkWorld* pWorld;                   // 0x08
};

class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener
{
protected:
    virtual bool contactPointAddedCallback(const hknpCollisionResult& arCollision);
public:
    bool bForceUpdateAll;               // 0x20
};

// src: PC_PDB_2019 0x1406412a0
bool TESTrapListener::contactPointAddedCallback(const hknpCollisionResult& arCollision)
{
    const hknpBSWorld& world = *pWorld->pWorld;
    TESObjectREFR* pTrap = TESHavokUtilities::FindBodyIdRef(world, arCollision.m_hitBodyInfo.m_bodyId);
    TESObjectREFR* pTarget = TESHavokUtilities::FindBodyIdRef(world, arCollision.m_queryBodyInfo.m_bodyId);
    bool bResult = false;
    if (pTrap && pTarget) {
        TESObjectREFR* pActor = pTarget->formType == 0x41 ? pTarget : 0;
        if (pActor && (pTrap->pObjectReference->formType != 0x1b || TESObjectACTI::GetCanInteract(*pTarget, *pTrap)))
            bResult = AddZoneTargetPair(world, arCollision, pTrap->GetHandle(), pTarget->GetHandle(), 0, true) != 0;
    }
    return bResult;
}
}   // namespace f4m_1406412a0

// @f4 0x140641500
// TESTrapListener::onBodyRemovedSignalImpl   testraplistener.cpp:751
namespace f4m_140641510 {
// src: PC_PDB_2019 0x140641510
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};

// src: Havok body and material layouts
class hknpBody {
public:
    hkTransformf m_transform;
    std::aligned_storage<48, 16>::type m_collisionState;
    uint16_t m_materialId;
    std::aligned_storage<16, 16>::type m_motionState;
};

class hknpMaterial {
public:
    std::aligned_storage<16, 8>::type m_surfaceProperties;
    uint8_t m_triggerType;
    std::aligned_storage<56, 8>::type m_responseProperties;
};

class hknpMaterialLibrary {
public:
    const hknpMaterial& getEntry(uint16_t id) const { return m_entries[id]; }

    std::aligned_storage<40, 8>::type m_libraryState;
    const hknpMaterial* m_entries;
};

// src: PC_PDB_2019 0x1414b2500, 0x1414b2640
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: PC_PDB_2019 0x1416a52e0
class hkSignal {
public:
    hkBool unsubscribeInternal(void* object, const void* callback, int callbackSize);
};

template <class Arg1, class Arg2>
class hkSignal2 : public hkSignal {
public:
    template <class Object, class Callback>
    bool hasSubscription(Object* object, Callback callback);

    void unsubscribe(void* object, void (*callback)(Arg1, Arg2)) {
        unsubscribeInternal(object, &callback, sizeof(callback));
    }
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

// src: PC_PDB_2019 0x1414c1bb0
struct hknpEventType {
    enum Enum { CONTACT };
};

class hknpWorld {
public:
    const hknpBody& getBody(hknpBodyId id) const {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& body = m_bodies[static_cast<int>(id.value())];
        m_threadSafetyCheck.releaseReadAccess();
        return body;
    }

    const hknpMaterialLibrary* getMaterialLibrary() const {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpMaterialLibrary* library = m_materialLibrary;
        m_threadSafetyCheck.releaseReadAccess();
        return library;
    }

    hknpEventSignal& getEventSignal(hknpEventType::Enum eventType, hknpBodyId id);

    std::aligned_storage<32, 8>::type m_worldObjectState;
    hknpBody* m_bodies;
    std::aligned_storage<1440, 8>::type m_simulationState;
    const hknpMaterialLibrary* m_materialLibrary;
    std::aligned_storage<192, 8>::type m_libraryAndDispatchState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld {};

// src: PC_PDB_2019 0x140640ae0, 0x140641850, 0x1406426a0
class TESObjectREFR;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

namespace ActiveTriggers {
void ContactEvent(const hknpEventHandlerInput& input, const hknpEvent& event);

struct TrapBodiesStorage {
    uint32_t capacity;
    union {
        hknpBodyId* heapBodies;
        uint32_t inlineBodies[2];
    };
};

struct TrapTriggerInfo {
    BSPointerHandle<TESObjectREFR> trigger;
    TrapBodiesStorage bodiesStorage;
    uint32_t bodyCount;
    uint64_t triggerState;

    int FindBody(hknpBodyId id) const {
        int found = -1;
        for (uint32_t index = 0; index < bodyCount && found == -1; ++index) {
            const uint32_t* bodies = bodiesStorage.inlineBodies;
            if ((bodiesStorage.capacity & 0x80000000) == 0)
                bodies = reinterpret_cast<const uint32_t*>(bodiesStorage.heapBodies);
            if (bodies[index] == id.value())
                found = index;
        }
        return found;
    }
};

class TrapTriggerInfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const TrapTriggerInfo* begin() const {
        const auto* first = static_cast<const TrapTriggerInfo*>(data);
        if (!size)
            first = nullptr;
        return first;
    }

    const TrapTriggerInfo* end() const {
        if (!size)
            return nullptr;
        return static_cast<const TrapTriggerInfo*>(data) + size;
    }
};
}

extern ActiveTriggers::TrapTriggerInfoArray ActiveTriggers_ActiveTriggersA;
extern BSSpinLock ActiveTriggers_TriggerDataLock;

// src: PC_PDB_2019 0x141b13830, 0x141b138a0
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    void* scrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    explicit BSTObjectArenaScrapAlloc(uint32_t alignment) : allocationCount(0), alignment(alignment) {}

    void* Allocate(unsigned int bytes) const;

    uint32_t allocationCount;
    uint32_t alignment;
};

// src: PC_PDB_2019 0x1400ab100, 0x1403dded0
template <class T>
class BSTScrapSet {
public:
    struct Entry;
};

template <class Key, class Value, class Entry, class Allocator, int NodeSize, int Flags>
class BSTBTreePolicy : public Allocator {
public:
    struct Node {
        std::aligned_storage<32, 8>::type keys;
        Node* child;
        std::aligned_storage<64, 8>::type entries;
        uint32_t count;
    };

    BSTBTreePolicy() : Allocator(8), root(0), lastNode(0) {
        Node* node = static_cast<Node*>(this->Allocate(NodeSize));
        node->count = 0;
        node->child = 0;
        root = node;
    }

    bool SetAtImpl(const Key& key, const Value& value);

    Node* root;
    Node* lastNode;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSTBTreePolicy<ObjectRefHandle, ObjectRefHandle, BSTScrapSet<ObjectRefHandle>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> TriggerSet;

// src: PC_PDB_2019 0x140642cc0
struct RemoveBodyFromTrigger {
    const hknpBody& body;
};

template <class Callback>
struct TriggerVisitor {
    const Callback& callback;
};

void BSTBTreePolicy_IterateNode(TriggerSet::Node* node, const void* visitor);
void BSTBTreePolicy_dtor(TriggerSet* set);

// src: PC_PDB_2019 0x140641510
class TESTrapListener {
protected:
    virtual void onBodyRemovedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID);
};

// src: PC_PDB_2019 0x140641510
void TESTrapListener::onBodyRemovedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID) {
    const hknpBody& body = apWorld->getBody(aBodyID);
    const hknpMaterialLibrary* materials = apWorld->getMaterialLibrary();
    if (materials->getEntry(body.m_materialId).m_triggerType != 0) {
        hknpEventSignal& signal = apWorld->getEventSignal(hknpEventType::CONTACT, aBodyID);
        if (signal.hasSubscription(static_cast<void*>(0), ActiveTriggers::ContactEvent))
            signal.unsubscribe(0, ActiveTriggers::ContactEvent);
    }

    ActiveTriggers_TriggerDataLock.Lock();
    TriggerSet triggerSet;
    auto entry = ActiveTriggers_ActiveTriggersA.begin();
    const auto end = ActiveTriggers_ActiveTriggersA.end();
    for (; entry != end; ++entry) {
        if (entry->FindBody(aBodyID) != -1)
            triggerSet.SetAtImpl(entry->trigger, entry->trigger);
    }

    const RemoveBodyFromTrigger removeBody = {body};
    TriggerVisitor<RemoveBodyFromTrigger> visitor = {removeBody};
    if (triggerSet.root)
        BSTBTreePolicy_IterateNode(triggerSet.root, &visitor);
    BSTBTreePolicy_dtor(&triggerSet);
    ActiveTriggers_TriggerDataLock.Unlock();
}
}   // namespace f4m_140641510

// @f4 0x140641730
// TESTrapListener::onBodyAddedSignalImpl   testraplistener.cpp:786
namespace f4m_140641740 {
struct hknpBodyId
{
    int m_serialAndIndex;
};

struct hknpEventHandlerInput;
struct hknpEvent;

namespace hknpEventType
{
    enum Enum
    {
        kContactImpulse = 0
    };
}

namespace ActiveTriggers
{
    void ContactEvent(const hknpEventHandlerInput& input, const hknpEvent& event);
}

template <class A, class B>
class hkSignal2
{
public:
    struct Slot;

    template <class T, class Fn>
    bool hasSubscription(T* object, Fn func);

    template <class Fn>
    Slot* subscribe(Fn func, const char* name);
};

struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>
{
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int unk40;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned short m_materialId;
    unsigned short unk72;
    unsigned int unk74;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

struct hknpMaterial
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned char m_triggerType;
    unsigned char unk11;
    unsigned short unk12;
    unsigned int unk14;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
};

struct hknpMaterialPalette
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    hknpMaterial* m_entries;
};

struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    unsigned long long unk5c0;
    hknpMaterialPalette* m_materialPalette;
    unsigned long long unk5d0;
    unsigned long long unk5d8;
    unsigned long long unk5e0;
    unsigned long long unk5e8;
    unsigned long long unk5f0;
    unsigned long long unk5f8;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId bodyId)
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[bodyId.m_serialAndIndex];
    }

    const hknpMaterialPalette* getMaterialPalette()
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_materialPalette;
    }
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

class hknpBSWorld : public hknpWorld
{
};

class bhkCollisionFilter
{
public:
    Block64 blk000;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    unsigned long long unk380;
    unsigned long long unk388;
    unsigned long long unk390;
    unsigned long long unk398;
    unsigned long long m_trapLayerMask;
};

extern bhkCollisionFilter* DAT_1458e0ad8;

class TESTrapListener
{
protected:
    virtual void onBodyAddedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID);
};

// src: PC_PDB_2019 0x140641740
void TESTrapListener::onBodyAddedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID)
{
    const hknpBody& body = apWorld->getBody(aBodyID);
    const hknpMaterialPalette* palette = apWorld->getMaterialPalette();
    if (palette->m_entries[body.m_materialId].m_triggerType != 0)
    {
        unsigned int filterInfo = body.m_collisionFilterInfo;
        hknpEventSignal& signal = apWorld->getEventSignal(hknpEventType::kContactImpulse, aBodyID);
        unsigned int layer = filterInfo & 0x7f;
        if ((DAT_1458e0ad8->m_trapLayerMask & (1ULL << layer)) != 0)
        {
            if (!signal.hasSubscription<void>(0, &ActiveTriggers::ContactEvent))
            {
                signal.subscribe(&ActiveTriggers::ContactEvent, "TrapListener");
            }
        }
    }
}
}   // namespace f4m_140641740

// @f4 0x140641840
// ActiveTriggers::CompareTrapTriggerInfo   testraplistener.cpp:298
namespace f4m_140641850 {
struct Value
{
    uint32_t component1;
    uint32_t component2;
};

bool ActiveTriggers_CompareTrapTriggerInfo(const Value& left, const Value& right)
{
    return (left.component2 == right.component2)
        && (left.component1 == right.component1);
}
}   // namespace f4m_140641850

// @f4 0x1406421f0
// <lambda_aa2890f44ce8eb7bedd92e704bef1e71>::operator()   testraplistener.cpp:528
namespace f4m_140642200 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object8* m0;
    Object3* m8;
};

struct Object2
{
    int m0;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(unsigned char, int);
};

struct Object4
{
    int m0;
};

struct Object5
{
    uint8_t pad0[0x44];
    int m44;
    void* m48;
    uint8_t pad50[0x20];
    unsigned short m70;
    uint8_t pad72[0x16];
    void* m88;
};

struct Object6
{
    uint8_t pad0[0x150];
    Object7* m150;
    uint8_t pad158[0x538];
    unsigned char m690;
};

struct Object7
{
    uint8_t pad0[0x5e8];
    void* m5e8;
};

struct Object8
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual unsigned char vf4();
};

struct Object9
{
    uint8_t pad0[0x1a0];
    uint64_t m1a0[128];
};

struct StackObj20
{
    void* m0;
    unsigned short m8;
    uint8_t pada[0x2];
    int mc;
    void* m10;
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
    float m28;
    uint8_t pad2c[0x4];
    void* m30;
};

extern Object9* DAT_1458e0ad8;
unsigned char hkSignal2_hasSubscription(void*, int, void (*)());
void ActiveTriggers_ContactEvent();
void hknpThreadSafetyCheck_acquireReadAccess(void*) throw();
void hknpThreadSafetyCheck_releaseReadAccess(void*) throw();
void* hknpWorld_getEventSignal(Object6*, int, int);
void hknpWorld_getClosestPoints(Object6*, void*, Object5*, void*);
Object5* bhkNPCollisionObject_GetBody(void*);
Object4* bhkNPCollisionObject_GetBodyId(void*, void*);
Object6* bhkNPCollisionObject_AccessWorld(void*);
Object2* bhkNPCollisionObject_GetCollisionFilterInfo(void*, void*);
unsigned char bhkNPCollisionObject_HasInstance(void*);

struct ReadAccessGuard
{
    void* m0;
    ReadAccessGuard(void* p) : m0(p) { hknpThreadSafetyCheck_acquireReadAccess(m0); }
    ~ReadAccessGuard() { hknpThreadSafetyCheck_releaseReadAccess(m0); }
};

int lambda_aa2890f4_op_call(Object* apArg1, void* apArg2)
{
    __int64 tmp;
    StackObj20 tmp2;
    unsigned char result;
    Object2* result2;
    uint64_t value3;
    unsigned char result3;
    Object6* result4;
    Object4* result5;
    void* result6;
    unsigned char result7;
    Object5* result8;
    void* value10;
    void* value12;
    void* value14;
    unsigned char result12;
    result = bhkNPCollisionObject_HasInstance(apArg2);
    if (result != 0)
    {
        result2 = bhkNPCollisionObject_GetCollisionFilterInfo(apArg2, &tmp);
        uint32_t layer = result2->m0 & 0x7f;
        value3 = DAT_1458e0ad8->m1a0[layer];
        result3 = apArg1->m8->vf192(1, layer);
        if ((result3 != 0 && (0x100000000 & value3) != 0) || (value3 & 0x100) != 0)
        {
            result4 = bhkNPCollisionObject_AccessWorld(apArg2);
            result5 = bhkNPCollisionObject_GetBodyId(apArg2, &tmp);
            result6 = hknpWorld_getEventSignal(result4, 0, result5->m0);
            result7 = hkSignal2_hasSubscription(result6, 0, ActiveTriggers_ContactEvent);
            if (result7 != 0)
            {
                result8 = bhkNPCollisionObject_GetBody(apArg2);
                tmp2.mc = 0;
                tmp2.m10 = 0;
                tmp2.m0 = 0;
                tmp2.m18 = 0;
                tmp2.m8 = 0xffff;
                tmp2.m8 = result8->m70;
                tmp2.mc = result8->m44;
                tmp2.m10 = result8->m88;
                value10 = result8->m48;
                tmp2.m30 = result8;
                tmp2.m28 = 0.0f;
                tmp2.m20 = value10;
                {
                    ReadAccessGuard guard(&result4->m690);
                    value12 = result4->m150->m5e8;
                }
                value14 = apArg1->m0;
                tmp2.m0 = value12;
                hknpWorld_getClosestPoints(result4, &tmp2, result8, value14);
            }
        }
    }
    result12 = apArg1->m0->vf4();
    return (result12 != 0);
}
}   // namespace f4m_140642200

// @f4 0x140642420
// <lambda_ab145ef47508c12c55f9f20a01619693>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140642430 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ab145ef4_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140642430

// @f4 0x1406424a0
// <lambda_6557c2b73f92eb3f9f839f7a7ea8c021>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406424b0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_6557c2b7_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1406424b0

// @f4 0x140642530
// <lambda_aaeaa437735b7c295b3a772126203321>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140642540 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_aaeaa437_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140642540

// @f4 0x140642580
// <lambda_aaeaa437735b7c295b3a772126203321>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140642590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_aaeaa437(ManagedObject* const& object)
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
}   // namespace f4m_140642590

// @f4 0x140642600
// <lambda_637d7fad95134be0a214a895e9b3acce>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140642610 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_637d7fad_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140642610

// @f4 0x140642620
// <lambda_637d7fad95134be0a214a895e9b3acce>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140642630 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_637d7fad(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140642630

// @f4 0x140642a60
// Find<hknpBody const *,<lambda_3510f43ec189217e95a56f97d03c3a13>,BSTObjectArenaScrapAlloc,hknpBodyId,32>   bstarrayalg.h:226
namespace f4m_140642a70 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140642a70 {
    void* items[32];
    PointerBlock140642a70* next;
};

struct SegmentIterator140642a70 {
    void** current;
    PointerBlock140642a70* block;

    SegmentIterator140642a70(void** position, PointerBlock140642a70* owner) : current(position), block(owner) {}
    SegmentIterator140642a70(const SegmentIterator140642a70& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140642a70 {
    void* unk00;
    PointerBlock140642a70* readBlock;
    void* unk10;
    PointerBlock140642a70* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140642a70* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140642a70 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140642a70(Normalize(writeCursor), 0)
                                         : SegmentIterator140642a70(readBlock ? readCursor : 0, readBlock);
    }
};

// Element type: only the dword key at +0x60 is read.  src: reasoned layout
struct KeyedObject140642a70 {
    uint8_t unk00[0x60];
    uint32_t key;
};

// src: reasoned name (index of the element whose key at +0x60 equals *key, in read order; -1 when absent)
int SegmentedPointerArray_IndexOfKey_140642a70(SegmentedPointerArray140642a70* array, const uint32_t* key)
{
    int index = 0;
    SegmentIterator140642a70 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140642a70* block = it.block;
    while (current != end) {
        if (((KeyedObject140642a70*)*current)->key == *key)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_140642a70

// @f4 0x140642c60
// BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::ForEach<<lambda_fcd86065518896d613a06576ac24d166> >   bstscrapset.h:82
namespace f4m_140642c70 {
extern "C" {
    void BSTBTreePolicy_IterateNode(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_ForEach(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace f4m_140642c70

// @f4 0x140642cb0
// BSTBTreePolicy<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandl   bstbtree.h:1018
namespace f4m_140642cc0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class hknpBody;

class RefCounted_140642cc0
{
public:
    virtual ~RefCounted_140642cc0();
    virtual void DeleteThis();

    long DecRefCount()
    {
        long c = _InterlockedDecrement(&refCount);
        if ((c & 0x3ff) == 0)
            DeleteThis();
        return c;
    }

    long refCount;
};

class TESObjectREFR
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    RefCounted_140642cc0 refCounted;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <unsigned int Index, unsigned int Age>
class BSUntypedPointerHandle
{
public:
    unsigned int m_handleEntryIndex;
};

template <class T, class U>
class BSPointerHandle : public U
{
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

namespace ActiveTriggers
{
    void BodyLeftTrigger(const hknpBody& arBody, NiPointer<TESObjectREFR>& arRefr);
}

struct Lambda_140642cc0
{
    const hknpBody* body;
};

struct Shim_140642cc0
{
    const Lambda_140642cc0* lambda;
};

struct SetNode_140642cc0
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > entries[8];
    SetNode_140642cc0* children[9];
    unsigned int count;
};

// src: PC_PDB_2019 0x140642cc0
BSContainer::ForEachResult BSTBTreePolicy_IterateNode(const SetNode_140642cc0* apNode, const Shim_140642cc0& arFunctor)
{
    unsigned int count = apNode->count;
    if (count != 0)
    {
        SetNode_140642cc0* const* child = apNode->children;
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            const Lambda_140642cc0& lam = *arFunctor.lambda;
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle = *entry;
            NiPointer<TESObjectREFR> refr;
            refr.m_pObject = 0;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, refr);
            ActiveTriggers::BodyLeftTrigger(*lam.body, refr);
            if (refr.m_pObject)
                refr.m_pObject->refCounted.DecRefCount();
            ++entry;
            ++child;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140642cc0

// @f4 0x140642d90
// BSVisit::TraverseScenegraphNPCollision<<lambda_aa2890f44ce8eb7bedd92e704bef1e71> >   bsnodevisitation.h:241
namespace f4m_140642da0 {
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

int lambda_aa2890f4_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_aa2890f4_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140642da0

// @f4 0x140643100
// TrapEntry::TrapEntry   testraplistener.h:140
namespace f4m_140643110 {
uint64_t ZoneEntry_ctor(uint64_t, uint64_t);

extern unsigned char DAT_142cbf3a8[];

uint64_t TrapEntry_ctor(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value1;
    ZoneEntry_ctor(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbf3a8);
    return arg1;
}
}   // namespace f4m_140643110

// @f4 0x140643170
// ActiveTriggers::TrapTriggerInfo::TrapTriggerInfo   testraplistener.cpp:243
namespace f4m_140643180 {
uint64_t BSPrecisionTimer_GetTimer();
void BSTArrayBase_ctor(BSTArrayBase* base);

// Small-buffer allocator of a BSTSmallArray with 8 bytes of inline storage (bit 31 of capacity: inline in use).
struct SmallArrayAllocator
{
    uint32_t capacity;
    union
    {
        void* heap;
        char local[8];
    };

    void Init() { capacity = 0x80000000; }
};

struct SmallArray
{
    SmallArrayAllocator allocator;
    BSTArrayBase base;
};

struct TimedEntry
{
    uint32_t key;
    uint32_t value;
    SmallArray items;
    uint64_t start;

    TimedEntry* ActiveTriggers_TrapTriggerInfo_ctor_2(const uint32_t& entryKey, const uint32_t& entryValue);
};

TimedEntry* TimedEntry::ActiveTriggers_TrapTriggerInfo_ctor_2(const uint32_t& entryKey, const uint32_t& entryValue)
{
    key = entryKey;
    value = entryValue;
    uint32_t* slot = &items.allocator.capacity;
    *slot = 0x80000000;
    BSTArrayBase_ctor(&items.base);
    start = BSPrecisionTimer_GetTimer();
    start = BSPrecisionTimer_GetTimer();
    return this;
}
}   // namespace f4m_140643180

// @f4 0x1406435d0
// ActiveTriggers::`anonymous namespace'::hknpBSSpecificBodiesCollector::operator delete   testraplistener.cpp:426
namespace f4m_1406435e0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void ActiveTriggers_hknpBSSpecificBodiesCollector_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace f4m_1406435e0

// @f4 0x140643700
// BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::SetForEachConstShimFunctor<<lambda_fcd86065518896d613a06576ac24d166> >::operator()   bstscrapset.h:125
namespace f4m_140643710 {
// src: PC_PDB_2019 0x140643710
// BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>::SetForEachConstShimFunctor<<lambda_fcd86065518896d613a06576ac24d166>>::operator()

namespace BSContainer { enum ForEachResult { kContinue = 1, kBreak = 0 }; }

struct hknpBody {};

struct RefrHandle { unsigned int m_bits; };

struct SmartPtr;

extern "C" {
    bool BSPointerHandleManagerInterface_GetSmartPointer_2(RefrHandle& aHandle, SmartPtr& aOut);
    void ActiveTriggers_BodyLeftTrigger(hknpBody const& aBody, SmartPtr& aRef);
}

struct RefCounted
{
    void** m_vtable;
    volatile long m_refCount;
};
struct TESObjectREFR_impl
{
    char m_pad[0x20];
    RefCounted m_refCounted;
};
struct SmartPtr
{
    TESObjectREFR_impl* m_p;
    SmartPtr() : m_p(0) {}
    ~SmartPtr();
};
inline SmartPtr::~SmartPtr()
{
    if (m_p)
    {
        RefCounted* rc = &m_p->m_refCounted;
        long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
        if (((prev - 1) & 0x3ff) == 0)
            ((void (*)(RefCounted*))rc->m_vtable[1])(rc);
    }
}

struct BodyHolder { hknpBody* m_pBody; };

// Named functor type carrying the lambda tag in its decorated name.
template<class Lambda> struct SetForEachConstShimFunctor
{
    BodyHolder* m_pHolder;
    BSContainer::ForEachResult operator()(RefrHandle const& akKey, RefrHandle const&) const;
};

struct lambda_fcd86065518896d613a06576ac24d166 {};

template<class Lambda>
BSContainer::ForEachResult SetForEachConstShimFunctor<Lambda>::operator()(RefrHandle const& akKey, RefrHandle const&) const
{
    BodyHolder* holder = m_pHolder;
    RefrHandle key;
    key.m_bits = *(unsigned int const*)&akKey;
    SmartPtr sp;
    BSPointerHandleManagerInterface_GetSmartPointer_2(key, sp);
    ActiveTriggers_BodyLeftTrigger(*holder->m_pBody, sp);
    return BSContainer::kContinue;
}

// Force instantiation so the decorated name is emitted.
template struct SetForEachConstShimFunctor<lambda_fcd86065518896d613a06576ac24d166>;
}   // namespace f4m_140643710

// @f4 0x140643770
// ActiveTriggers::RemoveFoundTrigger::operator()   testraplistener.cpp:316
namespace f4m_140643780 {
struct SmartPtr_14000ac90 {
    void* ptr;
};

struct TrapTriggerInfo_140643780 {
    uint32_t hTriggerRef;
    uint32_t hHitRef;
    uint8_t pad08[24];
    uint32_t timer;
};

struct RefTarget_140643780 {
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* key, SmartPtr_14000ac90* result);
void TESObjectREFR_Events_SendTriggerLeave(const SmartPtr_14000ac90& hit, const SmartPtr_14000ac90& trigger);

namespace ActiveTriggers {
struct RemoveFoundTrigger {
    uint32_t hRemoveTrigger;

    // src: PC_PDB_2019 0x140643780
    int operator()(const TrapTriggerInfo_140643780& arOne, bool& arbDelete);
};
}

int ActiveTriggers::RemoveFoundTrigger::operator()(const TrapTriggerInfo_140643780& arOne, bool& arbDelete)
{
    SmartPtr_14000ac90 sphitref;
    SmartPtr_14000ac90 sptrigger;
    bool equal = (arOne.hTriggerRef == hRemoveTrigger);
    arbDelete = equal;
    if (equal == true) {
        sphitref.ptr = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&arOne.hTriggerRef, &sphitref);
        sptrigger.ptr = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&arOne.hHitRef, &sptrigger);

        if (sphitref.ptr != 0 && sptrigger.ptr != 0)
            TESObjectREFR_Events_SendTriggerLeave(sphitref, sptrigger);

        if (sptrigger.ptr != 0) {
            RefTarget_140643780* target = (RefTarget_140643780*)((uint8_t*)sptrigger.ptr + 0x20);
            if ((_InterlockedExchangeAdd(&target->refCount, (long)-1) - 1) & 0x3ff)
                ;
            else
                target->unk08();
        }

        if (sphitref.ptr != 0) {
            RefTarget_140643780* target = (RefTarget_140643780*)((uint8_t*)sphitref.ptr + 0x20);
            if ((_InterlockedExchangeAdd(&target->refCount, (long)-1) - 1) & 0x3ff)
                ;
            else
                target->unk08();
        }
    }
    return 1;
}
}   // namespace f4m_140643780

// @f4 0x140643830
// TESTrapListener::`scalar deleting destructor'
namespace f4m_140643840 {
struct MemoryManager;
struct ZoneTarget;

struct TESTrapListener
{
    const void* zoneListenerVtable;
    ZoneTarget* activeTargets;
    const void* trapListenerVtable;
};

extern const void* DAT_142cbf3c8[];
extern const void* DAT_142cbf3e8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BGSZoneTargetListener_dtor(TESTrapListener* listener);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

TESTrapListener* TESTrapListener_scalar_deleting_destructor(TESTrapListener* listener, uint32_t flags)
{
    listener->zoneListenerVtable = DAT_142cbf3c8;
    listener->trapListenerVtable = DAT_142cbf3e8;
    BGSZoneTargetListener_dtor(listener);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, listener, false);
    }
    return listener;
}
}   // namespace f4m_140643840

// @f4 0x1406438a0
// TrapEntry::`scalar deleting destructor'
namespace f4m_1406438b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void ZoneEntry_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TrapEntry_scalar_deleting_destructor(void* object, uint32_t flags)
{
    ZoneEntry_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406438b0

// @f4 0x140643990
// ActiveTriggers::`anonymous namespace'::hknpBSSpecificBodiesCollector::`scalar deleting destructor'
namespace f4m_1406439a0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * ActiveTriggers_hknpBSSpecificBodiesCollector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xa0));
  }
  return argument1;
}
}   // namespace f4m_1406439a0

// @f4 0x140643e10
// BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140643e20 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140643e20

// @f4 0x140643ea0
// TESTrapListener::CreateZoneEntry   testraplistener.h:201
namespace f4m_140643eb0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Flags_140643eb0 { uint32_t value; };

struct Handle_140643eb0 {
    uint32_t value;
    Handle_140643eb0(const Handle_140643eb0& o) : value(o.value) {}
};

class TrapBase_FUN_14062f710 {
public:
    TrapBase_FUN_14062f710(Handle_140643eb0 handle, Flags_140643eb0 flags) throw();
    virtual ~TrapBase_FUN_14062f710();
    char pad08[0x28 - 0x8];
};

class TrapEntry : public TrapBase_FUN_14062f710 {
public:
    TrapEntry(Handle_140643eb0 handle, Flags_140643eb0 flags) throw() : TrapBase_FUN_14062f710(handle, flags) {}
    virtual ~TrapEntry();
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
};

// src: RTTI (TESTrapListener, virtual slot 1)
class TESTrapListener {
public:
    virtual void Unknown000();
    TrapEntry* TESTrapListener_CreateZoneEntry(const Handle_140643eb0* handle, Flags_140643eb0 flags);
};

TrapEntry* TESTrapListener::TESTrapListener_CreateZoneEntry(const Handle_140643eb0* handle, Flags_140643eb0 flags)
{
    return new TrapEntry(*handle, flags);
}
}   // namespace f4m_140643eb0

// @f4 0x140644550
// ActiveTriggers::`anonymous namespace'::hknpBSSpecificBodiesCollector::addHit   testraplistener.cpp:431
namespace f4m_140644560 {
struct FormatState_140644560 {
    uint8_t unk00[0x90];
    void* formatter;
};

struct FormatArg_140644560 {
    uint8_t unk00[0x40];
    uint32_t data;
};

extern "C" int Find_3(void* formatter, void* arg, uint32_t* outCode);
extern "C" void hknpAnyHitCollector_addHit(FormatState_140644560* state, void* arg);

void ActiveTriggers_hknpBSSpecificBodiesCollector_addHit(FormatState_140644560* state, void* arg)
{
    uint32_t code;
    if (Find_3(state->formatter, (uint8_t*)arg + 0x40, &code) != -1)
        hknpAnyHitCollector_addHit(state, arg);
}
}   // namespace f4m_140644560

// @f4 0x140644650
// bhkTrapListener::contactPointAddedCallback   bhkworld.h:868
namespace f4m_140644660 {
class bhkTrapListener;

bool bhkTrapListener_contactPointAddedCallback(const bhkTrapListener*)
{
    return false;
}
}   // namespace f4m_140644660

// @f4 0x140644660
// bhkTrapListener::contactPointRemovedCallback   bhkworld.h:869
namespace f4m_140644670 {
class bhkTrapListener;

bool bhkTrapListener_contactPointRemovedCallback(const bhkTrapListener*)
{
    return false;
}
}   // namespace f4m_140644670

// @f4 0x140644720
// hknpQueryFilterData::setFromBody   hknpcollisionquery.inl:52
namespace f4m_140644730 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x44];
	unsigned int u44;
	char pad48[0x28];
	unsigned short u70;
	char pad72[0x16];
	unsigned __int64 u88;
};

struct Object
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};



void hknpQueryFilterData_setFromBody(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned short)apArg1->u70;
	apThis->u4 = apArg1->u44;
	unsigned __int64 v0 = apArg1->u88;
	apThis->u8 = v0;
}
}   // namespace f4m_140644730

// @f4 0x1429d9d70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d9d80 {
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
}   // namespace f4m_1429d9d80

// @f4 0x1429d9da0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d9db0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d9db0

// @f4 0x1429d9db0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d9dc0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d9dc0

// @f4 0x1429d9dc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429d9dd0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d9dd0

// @f4 0x1429d9dd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d9de0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d9de0

// @f4 0x1429d9de0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d9df0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d9df0

// @f4 0x1429d9df0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d9e00 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429d9e00

// @f4 0x1429d9e00
// ActiveTriggers::`dynamic initializer for 'ActiveTriggersA''   testraplistener.cpp:264
namespace f4m_1429d9e10 {
extern unsigned char ActiveTriggers_ActiveTriggersA[];
extern unsigned char DAT_1459db870[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void ActiveTriggers_destroy_ActiveTriggersA();

void ActiveTriggers_init_ActiveTriggersA()
{
    BSTArrayHeapAllocator_ctor(ActiveTriggers_ActiveTriggersA);
    BSTArrayBase_ctor(DAT_1459db870);
    atexit_f(ActiveTriggers_destroy_ActiveTriggersA);
}
}   // namespace f4m_1429d9e10

// @f4 0x1429d9e30
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_1429d9e40 {
extern uint8_t BSAttachTechniques_destroy_AttachTechniqueM;
void* atexit_f(void*);

void* BSAttachTechniques_init_AttachTechniqueM(void) {
    return atexit_f(&BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_1429d9e40

// @f4 0x1429d9e80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d9e90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d9e90

// @f4 0x1429d9e90
// ActiveTriggers::`dynamic initializer for 'TriggerDataLock''   testraplistener.cpp:267
namespace f4m_1429d9ea0 {
extern int DAT_1459db87c;

void ActiveTriggers_init_TriggerDataLock()
{
    DAT_1459db87c = 0;
}
}   // namespace f4m_1429d9ea0

// @f4 0x1429d9ea0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d9eb0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d9eb0

// @f4 0x1429d9ec0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d9ed0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d9ed0

// @f4 0x1429d9ee0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d9ef0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d9ef0

// @f4 0x1429d9f00
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d9f10 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d9f10

// @f4 0x1429da000
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429da010 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db894;
extern float DAT_1459db898;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db894 = fBS2HkScaleSC_f;
	DAT_1459db898 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429da010

// @f4 0x1429da030
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429da040 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db884;
extern float DAT_1459db888;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459db884 = fHk2BSScaleSC;
	DAT_1459db888 = fHk2BSScaleSC;
}
}   // namespace f4m_1429da040

// @f4 0x142b70680
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b70690 {
// A refcounted entry: dispatch table in front, the shared count behind it.
struct TheType {
    virtual void v0();
    virtual void Destroy();
    long field08;
};

// One slot of the global entry table: the entry pointer plus its padding.
struct Slot {
    TheType* node;
    void* pad08;
};

// The global entry table; the sweep walks it from the last slot down to the first.
extern Slot DAT_1458cd038;

// Teardown sweep: drops one reference from every table entry and destroys the entries
// whose reference count's low ten bits just reached zero.
void destroy_HandleEntries() {
    int i = 0x1fffff;
    Slot* it = (Slot*)&DAT_1458cd038;
    for (; i >= 0; --i) {
        TheType* node = (--it)->node;
        if (node != 0) {
            if ((_InterlockedDecrement(&node->field08) & 0x3ff) == 0) {
                node->Destroy();
            }
        }
    }
}
}   // namespace f4m_142b70690

// @f4 0x142b706e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b706f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b706f0

// @f4 0x142b706f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b70700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b70700

// @f4 0x142b70700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b70710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b70710

// @f4 0x142b70710
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b70720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b70720

// @f4 0x142b70720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b70730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b70730

// @f4 0x142b70730
// ActiveTriggers::`dynamic atexit destructor for 'ActiveTriggersA''
namespace f4m_142b70740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActiveTriggers_ActiveTriggersA;
void BSTArray_dtor_2(void *object);

void ActiveTriggers_destroy_ActiveTriggersA() { BSTArray_dtor_2(&ActiveTriggers_ActiveTriggersA); }
}   // namespace f4m_142b70740

// @f4 0x142b70740
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142b70750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143718958;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM_2() { BSTScatterTableBase_dtor(&DAT_143718958); }
}   // namespace f4m_142b70750
