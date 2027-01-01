#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <emmintrin.h>

// @f4 0x141dc6710
// Find<BSTEventSink<bhkNonSupportContactEvent> *,ArrayEqualFunctor<BSTEventSink<bhkNonSupportContactEvent> *,BSTEventSink<bhkNonSupportContactEvent> *>,BSTArrayHeapAllocator,BSTEventSink<bhkNonSupportCo   bstarrayalg.h:197
namespace f4m_141dc6720 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141dc6720

// @f4 0x141dc6760
// Find<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator,BSTEventSink<bhkNonSupportContactEvent> *>   bstarrayalg.h:220
namespace f4m_141dc6770 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBhkNonSupportContactEventPtrArray& array, BSTEventSinkBhkNonSupportContactEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBhkNonSupportContactEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141dc6770

// @f4 0x141dc6810
// IsInArray<BSTEventSink<bhkNonSupportContactEvent> *,ArrayEqualFunctor<BSTEventSink<bhkNonSupportContactEvent> *,BSTEventSink<bhkNonSupportContactEvent> *>,BSTArrayHeapAllocator,BSTEventSink<bhkNonSupp   bstarrayalg.h:305
namespace f4m_141dc6820 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<bhkNonSupportContactEvent>*, BSTEventSink<bhkNonSupportContactEvent>*>: tells whether two items are the same.
struct BSTEventSinkBhkNonSupportContactEventEqualFunctor {
    bool operator()(const BSTEventSinkBhkNonSupportContactEvent* a, const BSTEventSinkBhkNonSupportContactEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBhkNonSupportContactEventPtrArray& array, BSTEventSinkBhkNonSupportContactEvent*& key, BSTEventSinkBhkNonSupportContactEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBhkNonSupportContactEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141dc6820

// @f4 0x141dc6870
// IsInArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator,BSTEventSink<bhkNonSupportContactEvent> *>   bstarrayalg.h:310
namespace f4m_141dc6880 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBhkNonSupportContactEventPtrArray& array, BSTEventSinkBhkNonSupportContactEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBhkNonSupportContactEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141dc6880

// @f4 0x141dc73d0
// BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141dc73e0 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBhkNonSupportContactEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBhkNonSupportContactEventPtrArray::Add(BSTEventSinkBhkNonSupportContactEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBhkNonSupportContactEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBhkNonSupportContactEvent**>(data)[index]) BSTEventSinkBhkNonSupportContactEvent*(item);
    }
    return index;
}
}   // namespace f4m_141dc73e0

// @f4 0x141dc7720
// BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141dc7730 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBhkNonSupportContactEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBhkNonSupportContactEvent*));
}
}   // namespace f4m_141dc7730

// @f4 0x141dc7ae0
// bhkCharacterController::GetUp   bhkcharactercontroller.h:730
namespace f4m_141dc7af0 {
struct Obj { char m_pad[1]; };
Obj* bhkCharacterController_GetUp(Obj* self) { return (Obj*)((char*)self + 0x1d0); }
}   // namespace f4m_141dc7af0

// @f4 0x141dc7cf0
// BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141dc7d00 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBhkNonSupportContactEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBhkNonSupportContactEvent*));
}
}   // namespace f4m_141dc7d00

// @f4 0x141dc7d60
// BSTEventSource<bhkCharacterMoveFinishEvent>::Notify   bstevent.h:207
namespace f4m_141dc7d70 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141dc7d70Functor {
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
        Unknown141dc7d70Functor functor;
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

class UnknownEvent141dc7d70;
class Unknown141dc7d70;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141dc7d70 {
public:
    virtual ~UnknownSink141dc7d70();
    virtual int ProcessEvent(const UnknownEvent141dc7d70* event, Unknown141dc7d70* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141dc7d70 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141dc7d70*> sinks;
    BSTArray<UnknownSink141dc7d70*> pendingRegisters;
    BSTArray<UnknownSink141dc7d70*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent141dc7d70* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141dc7d70::BSTEventSource_Notify(const UnknownEvent141dc7d70* event)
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
}   // namespace f4m_141dc7d70

// @f4 0x141dc8060
// BSTEventSource<bhkNonSupportContactEvent>::Notify   bstevent.h:207
namespace f4m_141dc8070 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141dc8070Functor {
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
        Unknown141dc8070Functor functor;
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

class UnknownEvent141dc8070;
class Unknown141dc8070;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141dc8070 {
public:
    virtual ~UnknownSink141dc8070();
    virtual int ProcessEvent(const UnknownEvent141dc8070* event, Unknown141dc8070* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141dc8070 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141dc8070*> sinks;
    BSTArray<UnknownSink141dc8070*> pendingRegisters;
    BSTArray<UnknownSink141dc8070*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent141dc8070* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141dc8070::BSTEventSource_Notify_2(const UnknownEvent141dc8070* event)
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
}   // namespace f4m_141dc8070

// @f4 0x141dc8470
// BSTEventSource<bhkNonSupportContactEvent>::RegisterSink   bstevent.h:131
namespace f4m_141dc8480 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141dc8480

// @f4 0x141dc8630
// BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141dc8640 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141dc8640

// @f4 0x141dc8990
// BSTEventSource<bhkNonSupportContactEvent>::UnregisterSink   bstevent.h:166
namespace f4m_141dc89a0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141dc89a0
