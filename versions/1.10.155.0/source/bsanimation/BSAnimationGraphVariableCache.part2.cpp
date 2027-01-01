#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <utility>
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>

// @f4 0x1417213e0
// BSAnimationGraphVariableCache::SetAnimationGraph   bsanimationgraphvariablecache.cpp:90
namespace f4m_1417213f0 {
class BSFixedString {
public:
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const char* entry;
};

class hkbVariableValue;

class BShkbAnimationGraph {
public:
    virtual ~BShkbAnimationGraph();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    const BSFixedString& BShkbAnimationGraph_GetGraphTypeImpl() const;
    hkbVariableValue* GetVariableSlot(const BSFixedString& name) const;

private:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* item) { item->IncRef(); }

    template <class T>
    static void Release(T* item) { item->DecRef(); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* replacement = other.ptr;
        T* previous = ptr;
        if (replacement != previous) {
            if (replacement) {
                RefCount::Acquire(replacement);
            }
            ptr = replacement;
            if (previous) {
                RefCount::Release(previous);
            }
        }
        return *this;
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

// The graph must report the slot-lookup tag before either cache can use its slots.
extern const BSFixedString BShkbAnimationGraph_GraphTypeName;

// Names registered by BSAnimationGraphVariableCacheNS::InitSDM.
extern const BSFixedString* AnimationVariableIDNames;
extern uint32_t NumVarIds;

// The thread's active allocation context.
extern __declspec(thread) uint32_t etMemContextS;

class AutoMemoryContext {
public:
    explicit AutoMemoryContext(uint32_t context) : previous(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemoryContext() { etMemContextS = previous; }

private:
    uint32_t previous;
};

// The shared array bases expose their storage but not these member declarations.
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t capacity, uint32_t itemSize);
extern void BSTArrayBase_dtor(BSTArrayBase* array);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    explicit BSTArray(uint32_t initialCapacity) {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        BSTArrayBase_InitialReserve(this, allocator, initialCapacity, sizeof(T));
    }

    ~BSTArray() {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    bool SetSize(uint32_t newSize);

    template <class Name, class Value>
    uint32_t Add(Name name, Value value);

    uint32_t GetSize() const { return size; }
    uint32_t GetCapacity() const { return capacity; }
    T* GetData() const { return static_cast<T*>(data); }
    T& operator[](uint32_t index) { return GetData()[index]; }

    void Clear(bool releaseStorage) {
        T* items = static_cast<T*>(data);
        if (items) {
            const uint32_t itemCount = size;
            if (itemCount != 0) {
                size_t remaining = itemCount;
                do {
                    items->~T();
                    ++items;
                } while (--remaining != 0);
            }
            if (releaseStorage) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    void Swap(BSTArray& other) {
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
        std::swap(data, other.data);
    }
};

struct AnimVariableCacheInfo {
    BSFixedString name;
    hkbVariableValue* slot;
};

class BSAnimationGraphVariableCache {
public:
    void SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph>& newGraph);

private:
    BSTArray<AnimVariableCacheInfo> cachedVariables;
    BSTArray<hkbVariableValue*> indexedSlots;
    BSSpinLock* updateLock;
    BSTSmartPointer<BShkbAnimationGraph> graph;
};

// src: shared 1.10.163 symbol map
void BSAnimationGraphVariableCache::SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph>& newGraph) {
    AutoMemoryContext memoryContext(0x73);
    BSAutoLock<BSSpinLock> lock(*updateLock);
    graph = newGraph;
    indexedSlots.SetSize(NumVarIds);

    if (!graph.get()) {
        cachedVariables.Clear(false);
        for (uint32_t i = 0; i < NumVarIds; ++i) {
            indexedSlots[i] = nullptr;
        }
    } else {
        BSTArray<AnimVariableCacheInfo> previous(cachedVariables.GetCapacity());
        cachedVariables.Swap(previous);
        for (uint32_t i = 0; i < previous.GetSize(); ++i) {
            const AnimVariableCacheInfo* previousEntries = previous.GetData();
            BShkbAnimationGraph* activeGraph = graph.get();
            hkbVariableValue* slot = activeGraph->BShkbAnimationGraph_GetGraphTypeImpl() == BShkbAnimationGraph_GraphTypeName
                ? activeGraph->GetVariableSlot(previousEntries[i].name)
                : nullptr;
            cachedVariables.Add<const BSFixedString&, hkbVariableValue*>(previous[i].name, slot);
        }
        for (uint32_t i = 0; i < NumVarIds; ++i) {
            BShkbAnimationGraph* activeGraph = graph.get();
            const BSFixedString& name = AnimationVariableIDNames[i];
            indexedSlots[i] = activeGraph->BShkbAnimationGraph_GetGraphTypeImpl() == BShkbAnimationGraph_GraphTypeName
                ? activeGraph->GetVariableSlot(name)
                : nullptr;
        }
    }
}
}   // namespace f4m_1417213f0

// @f4 0x141721cd0
// GetGraphVariableFromCacheHelper<float>   bsanimationgraphvariablecache.cpp:129
namespace f4m_141721ce0 {
class hkbVariableValue {
public:
    int m_value;
};
struct AnimVariableCacheInfo {
    BSFixedString VariableName;
    hkbVariableValue* pVariable;
};
class BShkbAnimationGraph;
// The final tail call passes the graph as its object and writes the float by reference.
extern bool BShkbAnimationGraph_GetVariableImpl(const BShkbAnimationGraph*, const BSFixedString&, float&);
template<> class BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> {
public:
    BShkbAnimationGraph* pPtr;
};
typedef BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCache;
extern bool DAT_14382f3c8;
extern bool AnimVariableCacheInfoFindFunctor(const AnimVariableCacheInfo&, const char*);
extern hkbVariableValue* GetVariableSlotFromGraph(const BSFixedString&, BShkbAnimationGraph&);
extern unsigned BSTArray_Add(VariableCache*, const BSFixedString&, hkbVariableValue*);

static __forceinline AnimVariableCacheInfo* FindEntry(VariableCache& cache, const char* name) {
    unsigned found = ~0u;
    const unsigned count = cache.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
        if (AnimVariableCacheInfoFindFunctor(static_cast<AnimVariableCacheInfo*>(cache.data)[i], name))
            found = i;
    }
    return found == ~0u ? 0 : &static_cast<AnimVariableCacheInfo*>(cache.data)[found];
}

template<class T> bool GetGraphVariableFromCacheHelper(const BSFixedString& name, T& result,
    VariableCache& cache, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph, BSSpinLock& lock);

// src: shared symbol map 0x141721ce0
template<> bool GetGraphVariableFromCacheHelper<float>(const BSFixedString& name, float& result,
    VariableCache& cache, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph, BSSpinLock& lock) {
    bool foundValue = false;
    if (graph.pPtr) {
        bool queryGraph = !DAT_14382f3c8;
        if (cache.capacity > 0 && !queryGraph) {
            const char* key = name.QString();
            AnimVariableCacheInfo* entry = FindEntry(cache, key);
            if (!entry && cache.size < cache.capacity) {
                BSAutoLock<BSSpinLock> guard(lock);
                entry = FindEntry(cache, key);
                if (!entry && cache.size < cache.capacity) {
                    hkbVariableValue* slot = GetVariableSlotFromGraph(name, *graph.pPtr);
                    unsigned index = BSTArray_Add(&cache, name, slot);
                    entry = &static_cast<AnimVariableCacheInfo*>(cache.data)[index];
                }
            }
            queryGraph = !entry;
            if (entry && entry->pVariable) {
                memcpy(&result, &entry->pVariable->m_value, sizeof(result));
                foundValue = true;
            }
        }
        if (!foundValue && queryGraph)
            foundValue = BShkbAnimationGraph_GetVariableImpl(graph.pPtr, name, result);
    }
    return foundValue;
}
}   // namespace f4m_141721ce0

// @f4 0x141721ea0
// GetGraphVariableFromCacheHelper<bool>   bsanimationgraphvariablecache.cpp:129
namespace f4m_141721eb0 {
class hkbVariableValue {
public:
    int m_value;
};
struct AnimVariableCacheInfo {
    BSFixedString VariableName;
    hkbVariableValue* pVariable;
};
class BShkbAnimationGraph;
// The final tail call passes the graph as its object and writes the bool by reference.
extern bool BShkbAnimationGraph_GetVariableImpl_2(const BShkbAnimationGraph*, const BSFixedString&, bool&);
template<> class BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> {
public:
    BShkbAnimationGraph* pPtr;
};
typedef BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCache;
extern bool DAT_14382f3c8;
extern bool AnimVariableCacheInfoFindFunctor(const AnimVariableCacheInfo&, const char*);
extern hkbVariableValue* GetVariableSlotFromGraph(const BSFixedString&, BShkbAnimationGraph&);
extern unsigned BSTArray_Add(VariableCache*, const BSFixedString&, hkbVariableValue*);

static __forceinline AnimVariableCacheInfo* FindEntry(VariableCache& cache, const char* name) {
    unsigned found = ~0u;
    const unsigned count = cache.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
        if (AnimVariableCacheInfoFindFunctor(static_cast<AnimVariableCacheInfo*>(cache.data)[i], name))
            found = i;
    }
    return found == ~0u ? 0 : &static_cast<AnimVariableCacheInfo*>(cache.data)[found];
}

template<class T> bool GetGraphVariableFromCacheHelper(const BSFixedString& name, T& result,
    VariableCache& cache, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph, BSSpinLock& lock);

// src: shared symbol map 0x141721eb0
template<> bool GetGraphVariableFromCacheHelper<bool>(const BSFixedString& name, bool& result,
    VariableCache& cache, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph, BSSpinLock& lock) {
    bool foundValue = false;
    if (graph.pPtr) {
        bool queryGraph = !DAT_14382f3c8;
        if (cache.capacity > 0 && !queryGraph) {
            const char* key = name.QString();
            AnimVariableCacheInfo* entry = FindEntry(cache, key);
            if (!entry && cache.size < cache.capacity) {
                BSAutoLock<BSSpinLock> guard(lock);
                entry = FindEntry(cache, key);
                if (!entry && cache.size < cache.capacity) {
                    hkbVariableValue* slot = GetVariableSlotFromGraph(name, *graph.pPtr);
                    unsigned index = BSTArray_Add(&cache, name, slot);
                    entry = &static_cast<AnimVariableCacheInfo*>(cache.data)[index];
                }
            }
            queryGraph = !entry;
            if (entry && entry->pVariable) {
                result = entry->pVariable->m_value != 0;
                foundValue = true;
            }
        }
        if (!foundValue && queryGraph)
            foundValue = BShkbAnimationGraph_GetVariableImpl_2(graph.pPtr, name, result);
    }
    return foundValue;
}
}   // namespace f4m_141721eb0
