#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140c05000
// PipboyDataGroup::PipboyDataGroup   pipboydatagroup.cpp:26
namespace f4m_140c05010 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// The Windows critical section, as the Windows SDK defines it.  src: public documentation
struct _RTL_CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);

// A critical section owned by an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSCriticalSection {
    BSCriticalSection() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

class PipboyThrottleManager;
class PipboyValue;
// A change to a Pipboy value.  src: modding community (Buffout 4 PDB, name)
struct PipboyValueChangedEvent;

// A group of Pipboy values that sends their changes together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent> {
public:
    PipboyDataGroup(PipboyThrottleManager& throttleManager, PipboyValue& value);
    virtual ~PipboyDataGroup();

    BSCriticalSection section;
    PipboyThrottleManager* throttleManager;
    PipboyValue* value;
};

// src: modding community (Buffout 4 PDB)
PipboyDataGroup::PipboyDataGroup(PipboyThrottleManager& throttleManager, PipboyValue& value)
    : throttleManager(&throttleManager), value(&value)
{
}
}   // namespace f4m_140c05010

// @f4 0x140c050b0
// PipboyDataGroup::Clear   pipboydatagroup.cpp:44
namespace f4m_140c050c0 {
extern void* imp_LeaveCriticalSection;
extern void* imp_EnterCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyDataGroup_Clear(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[3](arg0);
    reinterpret_cast<void (*)(char*)>(imp_EnterCriticalSection)((arg0 + 0x60));
    char* value4 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[2](arg0);
    reinterpret_cast<void (*)(char*)>(imp_LeaveCriticalSection)((arg0 + 0x60));
}
}   // namespace f4m_140c050c0

// @f4 0x140c05100
// PipboyDataGroup::LockDataGroup   pipboydatagroup.cpp:31
namespace f4m_140c05110 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

void PipboyDataGroup_LockDataGroup(Object* apArg1)
{
    EnterCriticalSection(&apArg1->m60);
}
}   // namespace f4m_140c05110

// @f4 0x140c05120
// PipboyDataGroup::UnlockDataGroup   pipboydatagroup.cpp:36
namespace f4m_140c05130 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void PipboyDataGroup_UnlockDataGroup(Object* apArg1)
{
    LeaveCriticalSection(&apArg1->m60);
}
}   // namespace f4m_140c05130

// @f4 0x140c05140
// PipboyDataGroup::DispatchChanges   pipboydatagroup.cpp:55
namespace f4m_140c05150 {
// src: reasoned name
struct Settings {
    char unknown000[0xc];
    bool enabled;
};

struct Part {
    char unknown000[1];
};

struct Tag {};

struct Object {
    void* unknown000;
    Part part;
    char unknown009[0x87];
    Settings* settings;

    void PipboyDataGroup_DispatchChanges();
};

void BSTEventSource_Notify(Part* part, const Tag* tag);

// Updates the part when enabled.
void Object::PipboyDataGroup_DispatchChanges()
{
    if (settings->enabled)
        BSTEventSource_Notify(&part, &Tag());
}
}   // namespace f4m_140c05150

// @f4 0x140c051a0
// Find<BSTEventSink<PipboyValueChangedEvent> *,ArrayEqualFunctor<BSTEventSink<PipboyValueChangedEvent> *,BSTEventSink<PipboyValueChangedEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PipboyValueChangedEve   bstarrayalg.h:197
namespace f4m_140c051b0 {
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
}   // namespace f4m_140c051b0

// @f4 0x140c051f0
// Find<BSTEventSink<PipboyValueChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<PipboyValueChangedEvent> *>   bstarrayalg.h:220
namespace f4m_140c05200 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c05200

// @f4 0x140c05240
// IsInArray<BSTEventSink<PipboyValueChangedEvent> *,ArrayEqualFunctor<BSTEventSink<PipboyValueChangedEvent> *,BSTEventSink<PipboyValueChangedEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PipboyValueChang   bstarrayalg.h:305
namespace f4m_140c05250 {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PipboyValueChangedEvent>*, BSTEventSink<PipboyValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPipboyValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPipboyValueChangedEvent* a, const BSTEventSinkPipboyValueChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPipboyValueChangedEventPtrArray& array, BSTEventSinkPipboyValueChangedEvent*& key, BSTEventSinkPipboyValueChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPipboyValueChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c05250

// @f4 0x140c052a0
// IsInArray<BSTEventSink<PipboyValueChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<PipboyValueChangedEvent> *>   bstarrayalg.h:310
namespace f4m_140c052b0 {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPipboyValueChangedEventPtrArray& array, BSTEventSinkPipboyValueChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPipboyValueChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c052b0

// @f4 0x140c05300
// BSTArray<BSTEventSink<PipboyValueChangedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PipboyValueChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140c05310 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140c05310

// @f4 0x140c05340
// BSTEventSource<PipboyValueChangedEvent>::BSTEventSource<PipboyValueChangedEvent>   bstevent.h:126
namespace f4m_140c05350 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140C05350 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140C05350();
};

// Starts unlocked with empty lists.
LockedLists140C05350::LockedLists140C05350() : flag(false)
{
}
}   // namespace f4m_140c05350

// @f4 0x140c053b0
// BSTArray<BSTEventSink<PipboyValueChangedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PipboyValueChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140c053c0 {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPipboyValueChangedEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140c053c0

// @f4 0x140c05410
// BSTEventSource<PipboyValueChangedEvent>::~BSTEventSource<PipboyValueChangedEvent>
namespace f4m_140c05420 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140c05420

// @f4 0x140c054b0
// PipboyDataGroup::~PipboyDataGroup   pipboydatagroup.h:41
namespace f4m_140c054c0 {
uint64_t BSTEventSource_dtor(uint64_t);

extern unsigned char DAT_142d2a038[];

uint64_t PipboyDataGroup_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x60) - 0x60) = reinterpret_cast<uintptr_t>(DAT_142d2a038);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>((arg1 + 0x60)));
    return BSTEventSource_dtor(arg1 + 0x8);
}
}   // namespace f4m_140c054c0

// @f4 0x140c05530
// PipboyDataGroup::`scalar deleting destructor'
namespace f4m_140c05540 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2a038[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* BSTEventSource_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyDataGroup_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d2a038;
    DeleteCriticalSection(&apArg1->m60);
    BSTEventSource_dtor(&apArg1->m8);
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
}   // namespace f4m_140c05540

// @f4 0x140c055a0
// BSTArray<BSTEventSink<PipboyValueChangedEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c055b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140c055b0

// @f4 0x140c05600
// BSTArray<BSTEventSink<PipboyValueChangedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c05610 {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPipboyValueChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPipboyValueChangedEvent*));
}
}   // namespace f4m_140c05610

// @f4 0x140c05640
// BSTArray<BSTEventSink<PipboyValueChangedEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c05650 {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPipboyValueChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c05650

// @f4 0x140c05680
// BSTArray<BSTEventSink<PipboyValueChangedEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c05690 {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPipboyValueChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPipboyValueChangedEvent*));
}
}   // namespace f4m_140c05690

// @f4 0x140c056b0
// BSTEventSource<PipboyValueChangedEvent>::Notify   bstevent.h:207
namespace f4m_140c056c0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c056c0Functor {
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
        Unknown140c056c0Functor functor;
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

class UnknownEvent140c056c0;
class Unknown140c056c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140c056c0 {
public:
    virtual ~UnknownSink140c056c0();
    virtual int ProcessEvent(const UnknownEvent140c056c0* event, Unknown140c056c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140c056c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140c056c0*> sinks;
    BSTArray<UnknownSink140c056c0*> pendingRegisters;
    BSTArray<UnknownSink140c056c0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140c056c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140c056c0::BSTEventSource_Notify(const UnknownEvent140c056c0* event)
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
}   // namespace f4m_140c056c0

// @f4 0x140c059b0
// BSTArray<BSTEventSink<PipboyValueChangedEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c059c0 {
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
}   // namespace f4m_140c059c0
