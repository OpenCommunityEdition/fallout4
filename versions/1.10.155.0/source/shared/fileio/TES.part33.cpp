#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14010a180
// BSTSingletonSDM<TESDataHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14010a190 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cf080;
extern SingletonSource DAT_1458d0b00;
Singleton* TESDataHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_3()
{
    if (!DAT_1458cf080)
        DAT_1458cf080 = TESDataHandler_ctor(&DAT_1458d0b00);
}
}   // namespace f4m_14010a190

// @f4 0x14010a270
// BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler,BSTSingletonSDMOpStaticBuffer<TESDataHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_14010a280 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cf080;
extern SingletonSource DAT_1458d0b00;
Singleton* TESDataHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_3()
{
    if (!DAT_1458cf080)
        DAT_1458cf080 = TESDataHandler_ctor(&DAT_1458d0b00);
}
}   // namespace f4m_14010a280

// @f4 0x14010a300
// BSTArray<TESObjectCELL *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14010a310 {
struct DispatchView14010a310 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView14010a310* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView14010a310 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_14010a310

// @f4 0x14010a380
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::Insert   bstarray.inl:763
namespace f4m_14010a390 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_14010a390

// @f4 0x14010a5e0
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_14010a5f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_14010a5f0

// @f4 0x14010a6b0
// BSTSingletonSDM<TESDataHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14010a6c0 {
extern void* DAT_1458cf080;
void TESDataHandler_dtor(void*);

void BSTSingletonSDM_KillSDM_3()
{
    if (DAT_1458cf080 != 0)
    {
        TESDataHandler_dtor(DAT_1458cf080);
        DAT_1458cf080 = 0;
    }
}
}   // namespace f4m_14010a6c0

// @f4 0x14010a7a0
// BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler,BSTSingletonSDMOpStaticBuffer<TESDataHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_14010a7b0 {
extern void* DAT_1458cf080;
void TESDataHandler_dtor(void*);

void BSTSingletonSDMBase_KillSDM_3()
{
    if (DAT_1458cf080 != 0)
    {
        TESDataHandler_dtor(DAT_1458cf080);
        DAT_1458cf080 = 0;
    }
}
}   // namespace f4m_14010a7b0

// @f4 0x14010aab0
// BSTArray<BSTEventSink<CellAttachDetachEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14010aac0 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCellAttachDetachEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkCellAttachDetachEvent*));
}
}   // namespace f4m_14010aac0

// @f4 0x14010ab10
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14010ab20 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESObjectCELLPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESObjectCELL*));
}
}   // namespace f4m_14010ab20

// @f4 0x14010ac30
// BSTEventSource<CellAttachDetachEvent>::Notify   bstevent.h:207
namespace f4m_14010ac40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14010ac40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14010ac40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14010ac40;
class Unknown14010ac40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14010ac40 {
public:
    virtual ~UnknownSink14010ac40();
    virtual int ProcessEvent(const UnknownEvent14010ac40* event, Unknown14010ac40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14010ac40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14010ac40*> sinks;
    BSTArray<UnknownSink14010ac40*> pendingRegisters;
    BSTArray<UnknownSink14010ac40*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent14010ac40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14010ac40::BSTEventSource_Notify(const UnknownEvent14010ac40* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14010ac40
