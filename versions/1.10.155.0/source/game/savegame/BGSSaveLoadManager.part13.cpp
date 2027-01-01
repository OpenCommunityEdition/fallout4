#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <io.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <Windows.h>
#include <stdarg.h>
#include "havok_base.h"
#include "NiObject.h"

// @f4 0x140cf4ec0
// BSCRC32::CRC<BGSLocation *>   bscrc32.h:107
namespace f4m_140cf4ed0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140cf4ed0

// @f4 0x140cf4ee0
// BSCRC32::CRC<BGSLocation *>   bscrc32.h:96
namespace f4m_140cf4ef0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140cf4ef0

// @f4 0x140cf5e10
// BSTGlobalEvent::Notify<EndLoadGameEvent>   bstglobalevent.h:86
namespace f4m_140cf5e20 {
struct Manager140cf5e20 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140cf5e20 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140cf5e20* DAT_145a60490;
extern Source140cf5e20* DAT_1458cec18;
extern char DAT_145a604a0[];
Manager140cf5e20* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* source);
void BSTEventSource_Notify_3(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140cf5e20* manager = DAT_145a60490;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_3(DAT_145a604a0, DAT_1458cec18->data);
        DAT_145a60490 = manager;
    }
    BSTEventSource_Notify_3(manager->items, item);
}
}   // namespace f4m_140cf5e20

// @f4 0x140cf5e60
// BSTGlobalEvent::Notify<SaveLoadMessageTypeEvent>   bstglobalevent.h:86
namespace f4m_140cf5e70 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a642f0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64390;
Owner* BSTGlobalEvent_EventSource_ctor(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_2(Item* item)
{
    if (!DAT_145a642f0)
        DAT_145a642f0 = BSTGlobalEvent_EventSource_ctor(&DAT_145a64390, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_145a642f0->part, item);
}
}   // namespace f4m_140cf5e70

// @f4 0x140cf6c70
// BSScrapArray<BSStringT<char,-1,DynamicMemoryManagementPol> >::BSScrapArray<BSStringT<char,-1,DynamicMemoryManagementPol> >   bsscraparray.inl:35
namespace f4m_140cf6c80 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSStringT<char,-1,DynamicMemoryManagementPol>>: a BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>, BSScrapArrayAllocator>.
class BSStringTChar1DynamicMemoryManagementPolScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSStringTChar1DynamicMemoryManagementPolScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSStringTChar1DynamicMemoryManagementPolScrapArray* BSStringTChar1DynamicMemoryManagementPolScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSStringT<char,-1,DynamicMemoryManagementPol>) */);
    return this;
}
}   // namespace f4m_140cf6c80

// @f4 0x140cf6d60
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140cf6d70 {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00();

    uint32_t size;
};

void BSTArrayBase_InitialReserve(ArrayBase_FUN_141b10d00* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

class ScrapArray_140cf6d70 : public BSScrapArrayAllocator
{
public:
    ScrapArray_140cf6d70(uint32_t count);

    ArrayBase_FUN_141b10d00 base;   // 0x18
};

ScrapArray_140cf6d70::ScrapArray_140cf6d70(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, count, 0x10);
}
}   // namespace f4m_140cf6d70

// @f4 0x140cf7b20
// BSTArray<BSScript::MergedBoundScript,BSScrapArrayAllocator>::~BSTArray<BSScript::MergedBoundScript,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140cf7b30 {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScript_MergedBoundScript_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_3(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSScript_MergedBoundScript_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_140cf7b30

// @f4 0x140cf8160
// BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_140cf8170 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSScript_BoundScript_ClearProperties(char*);
void BSFixedString_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSScript_BoundScript_ClearProperties(value1);
            BSFixedString_dtor((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140cf8170

// @f4 0x140cf82a0
// BSScript::BoundScript::~BoundScript   bsscriptboundscript.h:144
namespace f4m_140cf82b0 {
// Runs the cleanup hook, then destroys the owned member at offset 8.
// src: reasoned name (call pattern: a hook on this followed by a destructor on this+8).
extern void BSScript_BoundScript_ClearProperties();
extern void BSFixedString_dtor(void* owned);

struct CleanupOwner {
    uint64_t unk00;
    uint64_t owned08;
};

void BSScript_BoundScript_dtor(CleanupOwner* self) {
    BSScript_BoundScript_ClearProperties();
    BSFixedString_dtor(&self->owned08);
}
}   // namespace f4m_140cf82b0

// @f4 0x140cf8350
// BSScript::MergedBoundScript::~MergedBoundScript
namespace f4m_140cf8360 {
// Releasing one reference of the two intrusive reference-counted members of a
// resource object.  The pointed-to object holds a reference count, a string at
// +8 and another sub-object whose destructor is BSScript_BoundScript_ClearProperties.

extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void BSScript_BoundScript_ClearProperties(void* object);
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
}

class BSFixedString {
public:
    ~BSFixedString();
};

struct RefCounted {
    volatile long refCount;
    uint32_t pad;
    BSFixedString name;
};

struct Owner {
    RefCounted* first;
    RefCounted* second;
};

extern "C" long _InterlockedDecrement(volatile long*);

void BSScript_MergedBoundScript_dtor(Owner* self)
{
    RefCounted* p = self->second;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
        BSScript_BoundScript_ClearProperties(p);
        p->name.~BSFixedString();
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
    p = self->first;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
        BSScript_BoundScript_ClearProperties(p);
        p->name.~BSFixedString();
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
}
}   // namespace f4m_140cf8360

// @f4 0x140cf8550
// BSScript::BoundScript::operator delete   bsscriptboundscript.h:147
namespace f4m_140cf8560 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSScript_BoundScript_op_delete(void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_140cf8560

// @f4 0x140cf8d30
// BSScript::BoundScript::`scalar deleting destructor'
namespace f4m_140cf8d40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSScript_BoundScript_ClearProperties(void*, int);

void* BSScript_BoundScript_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSScript_BoundScript_ClearProperties(apArg1, apArg2);
    BSFixedString_dtor(&apArg1->m8);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140cf8d40

// @f4 0x140cf8e80
// BSScript::MergedBoundScript::`scalar deleting destructor'
namespace f4m_140cf8e90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSScript_MergedBoundScript_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScript_MergedBoundScript_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_MergedBoundScript_dtor(apArg1, apArg2);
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
}   // namespace f4m_140cf8e90

// @f4 0x140cf9340
// BSTArray<BSScript::MergedBoundScript,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cf9350 {
extern "C" void BSScript_MergedBoundScript_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSScript_MergedBoundScript_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140cf9350

// @f4 0x140cf9750
// BSTArray<BSScript::MergedBoundScript,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140cf9760 {
// The same machine code as BSTArray<BSScript::Variable,BSScrapArrayAllocator>::DestructItems(uint,uint) (0x14054ea20); the declarations below are named after that copy's types.

// BSScript::Variable (16 bytes)
struct BSScript_Variable {
    // BSScript::Variable::~Variable  // src: modding community (Buffout 4 PDB)
    void BSScript_MergedBoundScript_dtor();

    uint8_t bytes[16];
};
class ScrapHeap;

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSScript_VariableArrayScrap::BSTArray_DestructItems(uint32_t start, uint32_t count)
{
    BSScript_Variable* item = &static_cast<BSScript_Variable*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSScript_MergedBoundScript_dtor();
        ++item;
    }
}
}   // namespace f4m_140cf9760

// @f4 0x140cfa8a0
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140cfa8b0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_140cfa8b0

// @f4 0x140cfaa90
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140cfaaa0 {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_2(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace f4m_140cfaaa0

// @f4 0x140cfacd0
// BSTEventSource<EndLoadGameEvent>::Notify   bstevent.h:207
namespace f4m_140cface0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140cface0Functor {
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
        Unknown140cface0Functor functor;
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

class UnknownEvent140cface0;
class Unknown140cface0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140cface0 {
public:
    virtual ~UnknownSink140cface0();
    virtual int ProcessEvent(const UnknownEvent140cface0* event, Unknown140cface0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140cface0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140cface0*> sinks;
    BSTArray<UnknownSink140cface0*> pendingRegisters;
    BSTArray<UnknownSink140cface0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140cface0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140cface0::BSTEventSource_Notify_3(const UnknownEvent140cface0* event)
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
}   // namespace f4m_140cface0

// @f4 0x140cfafd0
// BSTEventSource<SaveLoadMessageTypeEvent>::Notify   bstevent.h:207
namespace f4m_140cfafe0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140cfafe0Functor {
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
        Unknown140cfafe0Functor functor;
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

class UnknownEvent140cfafe0;
class Unknown140cfafe0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140cfafe0 {
public:
    virtual ~UnknownSink140cfafe0();
    virtual int ProcessEvent(const UnknownEvent140cfafe0* event, Unknown140cfafe0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140cfafe0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140cfafe0*> sinks;
    BSTArray<UnknownSink140cfafe0*> pendingRegisters;
    BSTArray<UnknownSink140cfafe0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140cfafe0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140cfafe0::BSTEventSource_Notify(const UnknownEvent140cfafe0* event)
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
}   // namespace f4m_140cfafe0

// @f4 0x140cfba50
// BSTSmartPointerIntrusiveRefCount<BSScript::BoundScript>::Release   bstsmartpointer.h:428
namespace f4m_140cfba60 {
extern "C" void BSScript_BoundScript_ClearProperties();
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140cfba60 {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[0x10];
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release(Cls_140cfba60* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        BSScript_BoundScript_ClearProperties();
        BSFixedString_dtor(&self->unk08);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_140cfba60
