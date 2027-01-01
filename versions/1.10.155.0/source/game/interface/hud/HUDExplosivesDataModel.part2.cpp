#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>

// @f4 0x140a30ad0
// HUDExplosivesDataModel::~HUDExplosivesDataModel   hudexplosivesdatamodel.cpp:47
namespace f4m_140a30ae0 {
class BSFixedString {const char* data;public:~BSFixedString();};
typedef BSFixedString HUDModeType;
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
template<class T,class Allocator> class BSTArray {
 Allocator allocator;BSTArrayBase base;
public:~BSTArray() {
  T* p=static_cast<T*>(allocator.data);
  if(p) {unsigned int count=base.size;if(count) {size_t remaining=count;do {p->~T();++p;}while(--remaining);}allocator.Deallocate();base.size=0;}
  BSTArrayBase_dtor(&base);BSTArrayHeapAllocator_dtor(&allocator);
 }
};
class HUDModes {BSTArray<HUDModeType,BSTArrayHeapAllocator> ValidHUDModesA;int ePowerArmorHUDVisibilityRule;bool bCanBeVisible;};
struct HUDModeEvent;
class ExplosiveIndicatorResultEvent;
template<class T> class BSTEventSink {public:virtual ~BSTEventSink(){};};
template<class T> class BSTEventSource {public:void UnregisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {template<class T> class EventSource {unsigned char base[16];public:BSTEventSource<T> source;};}
extern BSTGlobalEvent::EventSource<HUDModeEvent>* DAT_145a60e70;
template<class T> class BSTValueEventSource {unsigned char storage[40];public:virtual ~BSTValueEventSource();};
class HUDExplosivesDataModel:public BSTEventSink<HUDModeEvent> {
 BSTValueEventSource<ExplosiveIndicatorResultEvent> CurrentExplosiveIndicators;
 HUDModes ValidHUDModes;
public:virtual ~HUDExplosivesDataModel();
};
// src: PC_PDB_2019 0x140a30ae0
HUDExplosivesDataModel::~HUDExplosivesDataModel() {
 if(DAT_145a60e70) DAT_145a60e70->source.UnregisterSink(this);
}

}   // namespace f4m_140a30ae0

// @f4 0x140a30b90
// HUDExplosivesDataModel::UpdateHUDModel   hudexplosivesdatamodel.cpp:58
namespace f4m_140a30ba0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);
extern void BSTArrayBase_dtor(BSTArrayBase* array);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HUDExplosiveIndicatorData;  // src: PC_PDB_2019 0x140a318f0

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        explicit const_iterator(const T* item) : item(item) {}
        const T& operator*() const { return *item; }
        bool operator!=(const T* rhs) const { return item != rhs; }
        const_iterator& operator++() {
            ++item;
            return *this;
        }

    private:
        const T* item;
    };

    const_iterator begin() const {
        const T* first = 0;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return const_iterator(first);
    }

    const T* end() const {
        if (!size) {
            return 0;
        }
        return static_cast<const T*>(data) + size;
    }

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& destination) const;
};

typedef BSTArray<HUDExplosiveIndicatorData> IndicatorArray;
extern void BSTArray_ctor(void* value, const IndicatorArray& data);

template <class T, class U>
struct ArrayEqualFunctor {};

template <class T, class Predicate, class Allocator, class OtherAllocator>
bool CompareArrays(const BSTArray<T, Allocator>& lhs, const BSTArray<T, OtherAllocator>& rhs,
                   const Predicate& equal);

struct HUDModeEvent;
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class HUDModeType;
struct HUDModes {
    BSTArray<HUDModeType> modes;
    uint32_t allowedModeFlags;
    bool visible;
};

class ExplosiveIndicatorResultEvent;
template <class Event>
class BSTValueRequestEvent;

// src: PC_PDB_2019 0x140a34570
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return hasValue; }

    bool SetValueIfDifferent(const T& source) {
        const bool hadValue = HasValue();
        const ArrayEqualFunctor<HUDExplosiveIndicatorData, HUDExplosiveIndicatorData> equal;
        const bool different = !Equals(source, hadValue, equal);
        if (different) {
            if (hadValue) {
                source.CopyTo(Value());
            } else {
                BSTArray_ctor(&valueStorage, source);
                hasValue = true;
            }
        }
        return different;
    }

private:
    bool Equals(const T& source, bool hadValue,
                const ArrayEqualFunctor<HUDExplosiveIndicatorData, HUDExplosiveIndicatorData>& equal) {
        return hadValue && CompareArrays(source, Value(), equal);
    }

    T& Value() { return *reinterpret_cast<T*>(&valueStorage); }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type valueStorage;
    bool hasValue;
};

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    void BroadcastEvent();
    void ClearValue();

    bool HasValue() {
        BSSpinLock* lock = &valueLock;
        lock->Lock();
        bool hasValue = currentValue.HasValue();
        if (lock) {
            lock->Unlock();
        }
        return hasValue;
    }

    void SetValueIfDifferent(const IndicatorArray& value) {
        BSSpinLock* lock = &valueLock;
        lock->Lock();
        if (currentValue.SetValueIfDifferent(value)) {
            BroadcastEvent();
        }
        if (lock) {
            lock->Unlock();
        }
    }

private:
    BSTOptional<IndicatorArray> currentValue;
    BSSpinLock valueLock;
};

class HUDExplosivesDataModel : public BSTEventSink<HUDModeEvent> {
public:
    void UpdateHUDModel();

    BSTValueEventSource<ExplosiveIndicatorResultEvent> CurrentExplosiveIndicators;
    HUDModes ValidHUDModes;
};

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
class NiAVObject;
class NiNode;
class NiPoint3;
class IAnimationGraphManagerHolder;
class IKeywordFormBase;
class ActorValueOwner;

// src: reasoned from the reference interfaces and the aligned world position.
struct PlayerReference {
    void* formInterface;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    void* editorData;
    void* handleInterface;
    uint64_t handleRefCount;
    void* activeGraphSink;
    void* animationGraphSink;
    void* inventorySink;
    IAnimationGraphManagerHolder* graphHolder;
    IKeywordFormBase* keywordInterface;
    ActorValueOwner* actorValues;
    TESObjectCELL* parentCell;
    TESBoundObject* baseObject;
    ExtraDataList* extraData;
    BGSInventoryList* inventory;
    NiNode* root;
    NiAVObject* thirdPersonModel;
    NiAVObject* firstPersonModel;
    void* animationData;
    void* loadedData;
    void* movementData;
    void* currentProcess;
    NiAVObject* collisionRoot;
    float rotationX;
    float rotationY;
    float rotationZ;
    __m128 location;
};

extern PlayerReference* pPlayer;

class HandleManager;
template <class Object, class Manager>
class BSPointerHandleManagerInterface;
template <class Interface>
class BSPointerHandleSmartPointer {
public:
    void* pointer;
};

class Projectile {
public:
    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >
        SmartPointer;

    struct Manager {
        static bool IsProjectileCellAttached(const SmartPointer& projectile);

        void* singletonInterface;
        BSTArray<SmartPointer> activeProjectiles;
        BSTArray<SmartPointer> pendingProjectiles;
        BSTArray<SmartPointer> inactiveProjectiles;
        BSSpinLock projectileLock;
    };
};

extern Projectile::Manager* DAT_1458d32f0;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    unsigned int writerThread;
    unsigned int lockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct LoadedReferenceEntry;
struct LoadedReferenceTable {
    unsigned int capacity;
    unsigned int freeEntries;
    unsigned int freeIndex;
    unsigned int entryCount;
    LoadedReferenceEntry* sentinel;
    LoadedReferenceEntry* entries;
    void* allocator;
};

struct LoadedReferenceMap {
    BSReadWriteLock lock;
    BSSpinLock updateLock;
    LoadedReferenceTable references;
};

// src: reasoned from the loaded reference maps indexed by form type.
struct BGSLoadedReferenceCollection {
    enum FormMapIndex { kExplosiveReferences = 12 };
    LoadedReferenceMap formMaps[kExplosiveReferences + 1];
};

extern BGSLoadedReferenceCollection* pLoadedReferenceCollection;
extern SettingT<GameSettingCollection> fExplosiveIndicatorRadiusBuffer;
extern SettingT<GameSettingCollection> fExplosiveIndicatorEvalRange;
extern SettingT<GameSettingCollection> fExplosiveIndicatorMinDamage;

// src: reasoned from the projectile and loaded-reference visitors.
struct ProjectileIndicatorVisitor {
    const __m128& playerLocation;
    const float& radiusBuffer;
    const float& playerTheta;
    IndicatorArray& data;
};

struct ReferenceIndicatorVisitor {
    const __m128& playerLocation;
    const float& evalRangeSquared;
    const float& radiusBuffer;
    const float& minDamage;
    const float& playerTheta;
    IndicatorArray& data;
};

struct ReferenceVisitorAdapter {
    ReferenceIndicatorVisitor& visitor;
};

// src: reasoned from the distance comparator passed to the sort routines.
struct IndicatorDistanceLess {
    unsigned char closureStorage;
};

extern unsigned int lambda_e0dea8c4_op_call(const ProjectileIndicatorVisitor* visitor,
                                  const Projectile::SmartPointer& projectile);
struct ProjectileCursor {
    const BSTArray<Projectile::SmartPointer>::const_iterator& cursor;

    const Projectile::SmartPointer& Get() const { return *cursor; }
};

extern void BSTScatterTableBase_ForEachImpl(const LoadedReferenceTable* references, ReferenceVisitorAdapter& visitor);
extern unsigned int ArrayPartitionRecursive(IndicatorArray& data, const IndicatorDistanceLess& less,
                                  unsigned int first, unsigned int last);
extern void ArrayQuickSortRecursive(IndicatorArray& data, const IndicatorDistanceLess& less,
                         unsigned int first, unsigned int last);

// src: PC_PDB_2019 0x140a30ba0
void HUDExplosivesDataModel::UpdateHUDModel() {
    if (ValidHUDModes.visible) {
        IndicatorArray data;
        BSTArrayHeapAllocator_ctor(&data);
        BSTArrayBase_ctor(&data);
        float playerTheta = pPlayer->rotationZ;
        __m128 playerLocation = pPlayer->location;
        float radiusBuffer = fExplosiveIndicatorRadiusBuffer.uValue.f;
        float minDamage = fExplosiveIndicatorMinDamage.uValue.f;
        {
            ProjectileIndicatorVisitor visitor = {playerLocation, radiusBuffer, playerTheta, data};
            Projectile::Manager* manager = DAT_1458d32f0;
            const BSTArray<Projectile::SmartPointer>& projectiles = manager->activeProjectiles;
            BSAutoLock<BSSpinLock> lock(manager->projectileLock);
            auto cursor = projectiles.begin();
            const ProjectileCursor current = {cursor};
            const auto end = projectiles.end();
            while (cursor != end) {
                if (Projectile::Manager::IsProjectileCellAttached(current.Get()) &&
                    lambda_e0dea8c4_op_call(&visitor, current.Get()) != 1) {
                    break;
                }
                ++cursor;
            }
        }
        float evalRangeSquared = fExplosiveIndicatorEvalRange.uValue.f * fExplosiveIndicatorEvalRange.uValue.f;
        {
            ReferenceIndicatorVisitor visitor = {playerLocation, evalRangeSquared, radiusBuffer,
                                                 minDamage, playerTheta, data};
            LoadedReferenceMap& explosives = pLoadedReferenceCollection->formMaps[BGSLoadedReferenceCollection::kExplosiveReferences];
            BSReadWriteLock* lock = &explosives.lock;
            lock->LockForRead();
            ReferenceVisitorAdapter adapter = {visitor};
            BSTScatterTableBase_ForEachImpl(&explosives.references, adapter);
            if (lock) {
                lock->UnlockRead();
            }
        }

        const IndicatorDistanceLess less = {};
        if (data.size > 1) {
            const unsigned int last = data.size - 1;
            if (last != 0) {
                const unsigned int pivot = ArrayPartitionRecursive(data, less, 0, last);
                if (pivot > 0) {
                    ArrayQuickSortRecursive(data, less, 0, pivot - 1);
                }
                if (pivot < data.size - 1) {
                    ArrayQuickSortRecursive(data, less, pivot + 1, last);
                }
            }
        }

        CurrentExplosiveIndicators.SetValueIfDifferent(data);
        if (data.data) {
            data.Deallocate();
            data.size = 0;
        }
        BSTArrayBase_dtor(&data);
        BSTArrayHeapAllocator_dtor(&data);
    } else if (CurrentExplosiveIndicators.HasValue()) {
        CurrentExplosiveIndicators.ClearValue();
    }
}
}   // namespace f4m_140a30ba0

// @f4 0x140a315b0
// <lambda_261214bc07aec0dd83c3c702702184c0>::operator()   bgsloadedreferencecollection.h:59
namespace f4m_140a315c0 {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct BSHandleRefObject_14070dfe0 {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR_14070dfe0 {
    char pad00[0x20];
    BSHandleRefObject_14070dfe0 handleRef;
};

template <class T>
struct NiPointer_14070dfe0 {
    T* m_pObject;

    ~NiPointer_14070dfe0() throw() {
        if (m_pObject) {
            BSHandleRefObject_14070dfe0* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure_14070dfe0 {
    void* pOwner;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& ahRef, TESObjectREFR_14070dfe0*& aspOut);
int lambda_28899d4a_op_call(void* apOwner, TESObjectREFR_14070dfe0* apRef);

int lambda_261214bc_op_call(Closure_14070dfe0* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR_14070dfe0* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(ahRef, raw);
    NiPointer_14070dfe0<TESObjectREFR_14070dfe0> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return lambda_28899d4a_op_call(apThis->pOwner, spref.m_pObject);
    }
    return 1;
}
}   // namespace f4m_140a315c0

// @f4 0x140a31ed0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1505
namespace f4m_140a31ee0 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;  // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class HandleManager;
// Struct name is a guess: one slot of the handle table.
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// Name is a guess: the inner lambda's closure type; lambda_28899d4a_op_call is its operator().
class ExplosiveVisitor;
BSContainer::ForEachResult lambda_28899d4a_op_call(const ExplosiveVisitor&, TESObjectREFR*);

// Name is ours: the original is the anonymous <lambda_261214bc07aec0dd83c3c702702184c0>.
struct VisitExplosiveHandle
{
    const ExplosiveVisitor& visitor;
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> handle) const
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, ref);
        return ref ? lambda_28899d4a_op_call(visitor, ref) : BSContainer::kContinue;
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    // src: PC_PDB_2019 0x140a31ee0
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it(*this);
        const Entry* end = pTable ? pTable + this->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it.current != end && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<unsigned, RefHandle, BSTScatterTableDefaultKVStorage> RefEntry;
typedef BSTScatterTableTraits<unsigned, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<RefEntry>, 8> RefTraits;

template void BSTScatterTableBase<RefTraits>::ForEachImpl(const VisitExplosiveHandle&) const;
}   // namespace f4m_140a31ee0
