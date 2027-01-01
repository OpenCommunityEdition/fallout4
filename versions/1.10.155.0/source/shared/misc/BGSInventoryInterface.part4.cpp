#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include "BSTArray.h"
#include <Windows.h>
#include <new>
#include "BSSpinLock.h"

// @f4 0x1401a4750
// Find<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>,BSTAr   bstarrayalg.h:197
namespace f4m_1401a4760 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTEventSink<InventoryInterface::FavoriteChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_FavoriteChangedEvent* a, const BSTEventSinkInventoryInterface_FavoriteChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key, uint32_t start, BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401a4760

// @f4 0x1401a47a0
// Find<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>   bstarrayalg.h:220
namespace f4m_1401a47b0 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401a47b0

// @f4 0x1401a4a30
// IsInArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>,   bstarrayalg.h:305
namespace f4m_1401a4a40 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTEventSink<InventoryInterface::FavoriteChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_FavoriteChangedEvent* a, const BSTEventSinkInventoryInterface_FavoriteChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key, BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401a4a40

// @f4 0x1401a4a90
// IsInArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>   bstarrayalg.h:310
namespace f4m_1401a4aa0 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401a4aa0

// @f4 0x1401a4da0
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401a4db0 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSTEventSinkInventoryInterface_FavoriteChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::BSTArray_Add(BSTEventSinkInventoryInterface_FavoriteChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(data)[index]) BSTEventSinkInventoryInterface_FavoriteChangedEvent*(item);
    }
    return index;
}
}   // namespace f4m_1401a4db0

// @f4 0x1401a4e00
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a4e10 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
}
}   // namespace f4m_1401a4e10

// @f4 0x1401a4e40
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a4e50 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSInventoryInterface_AgentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BGSInventoryInterface::Agent) */);
}
}   // namespace f4m_1401a4e50

// @f4 0x1401a4e80
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a4e90 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401a4e90

// @f4 0x1401a4eb0
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a4ec0 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSInventoryInterface_AgentArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401a4ec0

// @f4 0x1401a4f40
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401a4f50 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
}
}   // namespace f4m_1401a4f50

// @f4 0x1401a4f70
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401a4f80 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSInventoryInterface_AgentArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(BGSInventoryInterface::Agent) */);
}
}   // namespace f4m_1401a4f80

// @f4 0x1401a4fc0
// BSTEventSource<InventoryInterface::FavoriteChangedEvent>::Notify   bstevent.h:207
namespace f4m_1401a4fd0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401a4fd0Functor {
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
        Unknown1401a4fd0Functor functor;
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

class UnknownEvent1401a4fd0;
class Unknown1401a4fd0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1401a4fd0 {
public:
    virtual ~UnknownSink1401a4fd0();
    virtual int ProcessEvent(const UnknownEvent1401a4fd0* event, Unknown1401a4fd0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1401a4fd0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1401a4fd0*> sinks;
    BSTArray<UnknownSink1401a4fd0*> pendingRegisters;
    BSTArray<UnknownSink1401a4fd0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent1401a4fd0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1401a4fd0::BSTEventSource_Notify(const UnknownEvent1401a4fd0* event)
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
}   // namespace f4m_1401a4fd0

// @f4 0x1401a5340
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1401a5350 {
void BSTArrayBase_MoveItems( void* base, void* data, uint32_t dstIndex, uint32_t srcIndex, uint32_t count, uint32_t elemSize );

struct Entry12 // src: reasoned
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct BSTArrayBase // src: RTTI
{
    uint32_t size;
};

struct BSTArrayHeapAllocator12 // src: reasoned
{
    Entry12* data;
    uint32_t capacity;
};

struct Array12 : BSTArrayHeapAllocator12 // src: reasoned
{
    BSTArrayBase base;

    void BSTArray_Remove( uint32_t pos, uint32_t count );
};

void Array12::BSTArray_Remove( uint32_t pos, uint32_t count )
{
    if ( count == base.size )
    {
        if ( data != nullptr )
        {
            base.size = 0;
        }
    }
    else
    {
        BSTArrayBase_MoveItems( &base, data, pos, pos + count, base.size - pos - count, sizeof( Entry12 ) );
        base.size -= count;
    }
}
}   // namespace f4m_1401a5350

// @f4 0x1401a53a0
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1401a53b0 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
    size -= count;
}
}   // namespace f4m_1401a53b0

// @f4 0x1401a5480
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_1401a5490 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401a5490 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_1401a5490* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401a5490

// @f4 0x1401a54a0
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_1401a54b0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401a54b0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_2(Owner_1401a54b0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401a54b0

// @f4 0x1401a54c0
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1401a54d0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1401a54d0

// @f4 0x1401a54f0
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1401a5500 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
};

struct Arg1
{
	unsigned __int64 u0;
};



Arg1* BSTArray_end_2(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u10)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = apThis->u0 + (((unsigned __int64)apThis->u10 * 3) * 4);
	return apArg1;
}
}   // namespace f4m_1401a5500
