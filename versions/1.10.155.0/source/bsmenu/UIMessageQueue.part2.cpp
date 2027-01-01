#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <memory>
#include <new>

// @f4 0x14204cd10
// UIMessageQueue::HasMessage   uimessagequeue.cpp:72
namespace f4m_14204cd20 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};


struct VisitKey;
struct RegistryOwner;

struct VisitContext {
    bool* result;
    VisitKey* key;
    uint32_t* value;
    RegistryOwner* owner;
};

void BSTArray_ForEach(VisitKey* key, VisitContext* context);

struct RegistryOwner {
    bool UIMessageQueue_HasMessage(VisitKey* key, uint32_t value);

    uint8_t unk000[0x218];
    BSSpinLock lock;
};

// Visits the key under the lock; returns what the visitor reported.
bool RegistryOwner::UIMessageQueue_HasMessage(VisitKey* key, uint32_t value) {
    BSAutoLock guard(&lock);
    bool result = false;
    VisitContext context;
    context.result = &result;
    context.key = key;
    context.value = &value;
    context.owner = this;
    BSTArray_ForEach(key, &context);
    return result;
}
}   // namespace f4m_14204cd20

// @f4 0x14204cdc0
// UIMessageQueue::CopyOutCurrentMessages   uimessagequeue.cpp:89
namespace f4m_14204cdd0 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c894f8[];
extern const void* DAT_142c496c8[];

// The small-buffer allocator of a BSTSmallArray: the capacity, its top bit set while the items sit in the local buffer,
// then the heap block or the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData()
    {
        void* items;
        if (local) {
            items = buffer;
        } else {
            items = heap;
        }
        return items;
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char buffer[BufferSize];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> >, its vtable set by hand.
struct Unknown14204cdd0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<512>* allocator;
};

// A position in the array.
template <class T>
class Unknown14204cdd0Iterator {
public:
    explicit Unknown14204cdd0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14204cdd0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14204cdd0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray whose first N items sit in a local buffer.  src: PC_PDB_2019 0x14204cdd0 (parameter type)
template <class T, uint32_t N>
class BSTSmallArray {
public:
    T* GetData() { return static_cast<T*>(allocator.GetData()); }

    Unknown14204cdd0Iterator<T> begin()
    {
        T* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown14204cdd0Iterator<T>(first);
    }
    Unknown14204cdd0Iterator<T> end()
    {
        T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown14204cdd0Iterator<T>(last);
    }

    void push_back(T&& item)
    {
        Unknown14204cdd0Functor functor;
        functor.vtable = DAT_142c894f8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        new (GetData() + index) T(std::move(item));
    }

    void clear()
    {
        if (GetData()) {
            uint32_t count = base.size;
            T* item = GetData();
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            base.size = 0;
        }
    }

    BSTSmallArrayHeapAllocator<sizeof(T) * N> allocator;
    BSTArrayBase base;
};

// A message to a menu.  src: RTTI
class UIMessage {
public:
    virtual ~UIMessage();
};

// The empty singleton base of UIMessageQueue.  src: PC_PDB_2019 UIMessageQueue (base)
template <class T, class Storage>
struct BSTSingletonSDM {
    uint8_t unk00;
};
struct BSTSingletonSDMOpStaticBuffer;

// The queue of messages waiting for the menus.  src: PC_PDB_2019 UIMessageQueue
class UIMessageQueue : public BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer> {
public:
    void CopyOutCurrentMessages(BSTSmallArray<std::unique_ptr<UIMessage>, 64>& arOutArray);

    BSTSmallArray<std::unique_ptr<UIMessage>, 64> MessagesA;
    BSSpinLock UIMessagesLock;
};

// Moves every queued message into the array and empties the queue.  src: PC_PDB_2019 0x14204cdd0
void UIMessageQueue::CopyOutCurrentMessages(BSTSmallArray<std::unique_ptr<UIMessage>, 64>& arOutArray)
{
    BSAutoLock<BSSpinLock> lock(UIMessagesLock);
    for (auto& message : MessagesA) {
        arOutArray.push_back(std::move(message));
    }
    MessagesA.clear();
}
}   // namespace f4m_14204cdd0
