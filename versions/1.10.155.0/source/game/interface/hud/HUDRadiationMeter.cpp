#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x140aa7580
// HUDRadiationMeter::UpdateDisplayObject   hudradiationmeter.cpp:124
namespace f4m_140aa7590 {
// src: reasoned name. An object shut down in two steps.
class TwoStepObject {
public:
    void HUDRadiationMeter_UpdateRadsCounter();  // first step
    void HUDComponentBase_UpdateDisplayObject();  // second step
    void HUDRadiationMeter_UpdateDisplayObject();
};

// Runs both shutdown steps.
void TwoStepObject::HUDRadiationMeter_UpdateDisplayObject()
{
    HUDRadiationMeter_UpdateRadsCounter();
    HUDComponentBase_UpdateDisplayObject();
}
}   // namespace f4m_140aa7590

// @f4 0x140aa7820
// HUDRadiationMeter::SetRadsNumber   hudradiationmeter.cpp:114
namespace f4m_140aa7830 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);
extern unsigned char DAT_142c4bb83[];

extern "C" bool BSStringT_Set(void*, const char*, unsigned long long);
extern "C" bool BSGFxDisplayObject_SetText(void*, void*);

struct StaticString16
{
    uint8_t pad0[0x10];
    const char* m_data;
    const char* c_str() const { return m_data ? m_data : ""; }
    bool empty() const { return m_data == 0; }
};

struct HUDRadiationMeter
{
    uint8_t pad0[0x308];
    StaticString16 CurrentRadsText;

    void SetRadsNumber(StaticString16 const& nextRadsText);
};

void HUDRadiationMeter::SetRadsNumber(StaticString16 const& nextRadsText)
{
    StaticString16& curText = CurrentRadsText;
    const char* next = nextRadsText.c_str();
    const char* cur = curText.c_str();
    if (next)
    {
        if (_stricmp(cur, next) == 0)
            return;
    }
    else if (curText.empty())
        return;
    BSStringT_Set(&curText, nextRadsText.c_str(), 0);
    BSGFxDisplayObject_SetText((uint8_t*)this + 0xf8, (void*)curText.c_str());
}
}   // namespace f4m_140aa7830

// @f4 0x140aa7940
// <lambda_2377c59ee6e39c230e31d0f952df6745>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140aa7950 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2377c59e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aa7950

// @f4 0x140aa79c0
// <lambda_996ec5d64e34502dfcbb338aaf90c154>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140aa79d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_996ec5d6_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aa79d0

// @f4 0x140aa7a50
// <lambda_4ab58f079bba795fad12eff549590f4e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aa7a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4ab58f07_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140aa7a60

// @f4 0x140aa7aa0
// <lambda_4ab58f079bba795fad12eff549590f4e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aa7ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4ab58f07(ManagedObject* const& object)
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
}   // namespace f4m_140aa7ab0

// @f4 0x140aa7b20
// <lambda_c3b96594d10136a3f66e6a31e97815c1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aa7b30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c3b96594_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140aa7b30

// @f4 0x140aa7b40
// <lambda_c3b96594d10136a3f66e6a31e97815c1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aa7b50 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_c3b96594(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140aa7b50

// @f4 0x140aa7bf0
// Find<BSTEventSink<CurrentRadsDisplayMagnitude> *,ArrayEqualFunctor<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTEventSink<CurrentRadsDisplayMagnitude> *>,BSTArrayHeapAllocator,BSTEventSink<CurrentRa   bstarrayalg.h:197
namespace f4m_140aa7c00 {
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
}   // namespace f4m_140aa7c00

// @f4 0x140aa7c40
// Find<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTArrayHeapAllocator,BSTEventSink<CurrentRadsDisplayMagnitude> *>   bstarrayalg.h:220
namespace f4m_140aa7c50 {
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
}   // namespace f4m_140aa7c50

// @f4 0x140aa7c90
// Find<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTEventSink<BSTValueRequestEvent<CurrentRa   bstarrayalg.h:197
namespace f4m_140aa7ca0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aa7ca0

// @f4 0x140aa7ce0
// Find<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *>   bstarrayalg.h:220
namespace f4m_140aa7cf0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aa7cf0

// @f4 0x140aa7d30
// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140aa7d40 {
extern unsigned char DAT_145a65f50[];
extern void* DAT_145a65ed8;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145a65ed8 == 0)
    {
        DAT_145a65ed8 = BSTGlobalEvent_EventSource_ctor(DAT_145a65f50, apArg1);
    }
}
}   // namespace f4m_140aa7d40

// @f4 0x140aa7d60
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140aa7d70 {
extern unsigned char DAT_145a65ee0[];
extern void* DAT_145a65ed0;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_145a65ed0 == 0)
    {
        DAT_145a65ed0 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65ee0, apArg1);
    }
}
}   // namespace f4m_140aa7d70

// @f4 0x140aa7d90
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude> > > >::InitSDM<BSTGloba   bstsingleton.h:111
namespace f4m_140aa7da0 {
extern unsigned char DAT_145a65f50[];
extern void* DAT_145a65ed8;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a65ed8 == 0)
    {
        DAT_145a65ed8 = BSTGlobalEvent_EventSource_ctor(DAT_145a65f50, apArg1);
    }
}
}   // namespace f4m_140aa7da0

// @f4 0x140aa7dc0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentR   bstsingleton.h:111
namespace f4m_140aa7dd0 {
extern void* DAT_145a65ed0;
extern uint8_t DAT_145a65ee0[];

void* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* arg);

void BSTSingletonSDMBase_InitSDM_2(void* arg)
{
    if (DAT_145a65ed0 == nullptr) {
        DAT_145a65ed0 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65ee0, arg);
    }
}
}   // namespace f4m_140aa7dd0

// @f4 0x140aa7df0
// IsInArray<BSTEventSink<CurrentRadsDisplayMagnitude> *,ArrayEqualFunctor<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTEventSink<CurrentRadsDisplayMagnitude> *>,BSTArrayHeapAllocator,BSTEventSink<Curr   bstarrayalg.h:305
namespace f4m_140aa7e00 {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTEventSink<CurrentRadsDisplayMagnitude>*>: tells whether two items are the same.
struct BSTEventSinkCurrentRadsDisplayMagnitudeEqualFunctor {
    bool operator()(const BSTEventSinkCurrentRadsDisplayMagnitude* a, const BSTEventSinkCurrentRadsDisplayMagnitude* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCurrentRadsDisplayMagnitudePtrArray& array, BSTEventSinkCurrentRadsDisplayMagnitude*& key, BSTEventSinkCurrentRadsDisplayMagnitudeEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCurrentRadsDisplayMagnitude**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140aa7e00

// @f4 0x140aa7e50
// IsInArray<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTArrayHeapAllocator,BSTEventSink<CurrentRadsDisplayMagnitude> *>   bstarrayalg.h:310
namespace f4m_140aa7e60 {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkCurrentRadsDisplayMagnitudePtrArray& array, BSTEventSinkCurrentRadsDisplayMagnitude*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCurrentRadsDisplayMagnitude**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140aa7e60

// @f4 0x140aa7eb0
// IsInArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTEventSink<BSTValueRequestEvent<Curr   bstarrayalg.h:305
namespace f4m_140aa7ec0 {
// Private type for IsInArray_f (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_f(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140aa7ec0

// @f4 0x140aa7f10
// IsInArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *>   bstarrayalg.h:310
namespace f4m_140aa7f20 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray& array, BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140aa7f20

// @f4 0x140aa7f70
// BSTGlobalEvent::Notify<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >   bstglobalevent.h:86
namespace f4m_140aa7f80 {
struct Manager140aa7f80 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140aa7f80 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140aa7f80* DAT_145a65ed0;
extern Source140aa7f80* DAT_1458cec18;
extern char DAT_145a65ee0[];
Manager140aa7f80* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140aa7f80* manager = DAT_145a65ed0;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65ee0, DAT_1458cec18->data);
        DAT_145a65ed0 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140aa7f80

// @f4 0x140aa7fc0
// BSTGlobalEvent::RegisterSink<CurrentRadsDisplayMagnitude>   bstglobalevent.h:58
namespace f4m_140aa7fd0 {
struct Manager140aa7fd0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140aa7fd0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140aa7fd0* DAT_145a65ed8;
extern Source140aa7fd0* DAT_1458cec18;
extern char DAT_145a65f50[];
Manager140aa7fd0* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink(void* item)
{
    Manager140aa7fd0* manager = DAT_145a65ed8;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a65f50, DAT_1458cec18->data);
        DAT_145a65ed8 = manager;
    }
    BSTEventSource_RegisterSink(manager->items, item);
}
}   // namespace f4m_140aa7fd0

// @f4 0x140aa8050
// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140aa8060 {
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
}   // namespace f4m_140aa8060

// @f4 0x140aa8070
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140aa8080 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140aa8080

// @f4 0x140aa80c0
// BSTEventSource<CurrentRadsDisplayMagnitude>::BSTEventSource<CurrentRadsDisplayMagnitude>   bstevent.h:126
namespace f4m_140aa80d0 {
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
struct LockedLists140AA80D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AA80D0();
};

// Starts unlocked with empty lists.
LockedLists140AA80D0::LockedLists140AA80D0() : flag(false)
{
}
}   // namespace f4m_140aa80d0

// @f4 0x140aa8130
// BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >   bstevent.h:126
namespace f4m_140aa8140 {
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
struct LockedLists140AA8140 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AA8140();
};

// Starts unlocked with empty lists.
LockedLists140AA8140::LockedLists140AA8140() : flag(false)
{
}
}   // namespace f4m_140aa8140

// @f4 0x140aa8280
// BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTValueEventSink<CurrentRadsDisplayMagnitude>   bstvalueevent.h:192
namespace f4m_140aa8290 {
// Value event CurrentRadsDisplayMagnitude.  src: RTTI
struct CurrentRadsDisplayMagnitude {
    int value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    bool requested;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65ed8;
extern GlobalEventSourceHolder* DAT_145a65ed0;
extern char DAT_145a65f50[];
extern char DAT_145a65ee0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_2(void* buffer, void* manager);
void BSTEventSource_RegisterSink(void* source, BSTEventSink<CurrentRadsDisplayMagnitude>* sink);
void BSTEventSource_Notify(void* source, BSTValueRequestEvent<CurrentRadsDisplayMagnitude>* event);

template <>
BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a65ed8;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor(DAT_145a65f50, DAT_1458cec18 + 0x10);
        DAT_145a65ed8 = holder;
    }
    BSTEventSource_RegisterSink(holder->source, this);

    BSTValueRequestEvent<CurrentRadsDisplayMagnitude> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65ed0;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65ee0, DAT_1458cec18 + 0x10);
        DAT_145a65ed0 = requestHolder;
    }
    BSTEventSource_Notify(requestHolder->source, &request);
}
}   // namespace f4m_140aa8290

// @f4 0x140aa8520
// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140aa8530 {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCurrentRadsDisplayMagnitudePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140aa8530

// @f4 0x140aa8560
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140aa8570 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140aa8570

// @f4 0x140aa85d0
// BSTEventSource<CurrentRadsDisplayMagnitude>::~BSTEventSource<CurrentRadsDisplayMagnitude>
namespace f4m_140aa85e0 {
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
}   // namespace f4m_140aa85e0

// @f4 0x140aa8670
// BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::~BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >
namespace f4m_140aa8680 {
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
void BSTEventSource_dtor_2(Object* object) {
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
}   // namespace f4m_140aa8680

// @f4 0x140aa8770
// BSTValueEventSink<CurrentRadsDisplayMagnitude>::~BSTValueEventSink<CurrentRadsDisplayMagnitude>   bstvalueevent.h:201
namespace f4m_140aa8780 {
// The current-radiation-magnitude value event sink.  src: RTTI
struct CurrentRadsSink {
    void* volatile vfptr;  // 0x00
    int unk08;             // 0x08
    bool flag;             // 0x0c
};

// The two vftables this sink switches between.  src: RTTI
extern "C" char DAT_142d18d80[];  // BSTValueEventSink<CurrentRadsDisplayMagnitude> vftable
extern "C" char DAT_142d18d68[];  // BSTEventSink<CurrentRadsDisplayMagnitude> vftable

// The global dispatcher that owns the registered sink array.  src: sibling registration routine
extern CurrentRadsSink* DAT_145a65ed8;

// Removes a sink from a dispatcher's sink array.  src: this function's call site
extern "C" void BSTEventSource_UnregisterSink(void* dispatcher, CurrentRadsSink* sink);

// Destroys the value event sink: detaches it from the global dispatcher,
// clears its registration flag and restores the base vftable.
void BSTValueEventSink_dtor(CurrentRadsSink* sink)
{
    sink->vfptr = DAT_142d18d80;
    CurrentRadsSink* dispatcher = DAT_145a65ed8;
    if (dispatcher) {
        BSTEventSource_UnregisterSink((char*)dispatcher + 0x10, sink);
    }
    if (sink->flag) {
        sink->flag = false;
    }
    sink->vfptr = DAT_142d18d68;
}
}   // namespace f4m_140aa8780

// @f4 0x140aa87c0
// BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>::~EventSource<CurrentRadsDisplayMagnitude>
namespace f4m_140aa87d0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65ed8;

struct EventSource140aa87d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140aa87d0::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a65ed8 = NULL;
}
}   // namespace f4m_140aa87d0

// @f4 0x140aa87f0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::~EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >
namespace f4m_140aa8800 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65ed0;

struct EventSource140aa8800 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_2();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140aa8800::BSTGlobalEvent_EventSource_dtor_2()
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_145a65ed0 = NULL;
}
}   // namespace f4m_140aa8800

// @f4 0x140aa8840
// HUDRadiationMeter::~HUDRadiationMeter
namespace f4m_140aa8850 {
// addr: 0x140aa8850
// src: PC_PDB_2019 0x140aa8850
// src: RTTI HUDRadiationMeter::~HUDRadiationMeter


// Types not in shared headers (flagged Q5, accepted) // src: PC_PDB_2019 0x140aa8850

struct HUDComponentBase_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    void* vtable;
    char pad_8[0xf0];
};

struct BSGFxShaderFXTarget_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    void* vtable;
    char pad_8[0xa8];
};

struct BSTEventSink_ShowingWideSubtitleEvent_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    void* __vftable;
};

struct BSTValueEventSink_ShowingWideSubtitleEvent_140aa8850 : BSTEventSink_ShowingWideSubtitleEvent_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    struct {
        struct {
            char AlignedBuffer;
            bool hasValue;
        } OptionalValue;
        bool EventReceived;
    } EventDataStruct;
    BSSpinLock DataLock;
};

struct BSTEventSink_CurrentRadsDisplayMagnitude_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    void* __vftable;
};

struct BSTValueEventSink_CurrentRadsDisplayMagnitude_140aa8850 : BSTEventSink_CurrentRadsDisplayMagnitude_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    struct __declspec(align(4)) {
        struct __declspec(align(4)) {
            char AlignedBuffer[4];
            bool hasValue;
        } OptionalValue;
        bool EventReceived;
    } EventDataStruct;
    BSSpinLock DataLock;
};

struct BSStaticStringT_16_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    char pMemberString[16];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

struct __declspec(novtable) HUDRadiationMeter_140aa8850 : HUDComponentBase_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    BSGFxShaderFXTarget_140aa8850 RadsNumber_tf;
    BSGFxShaderFXTarget_140aa8850 RADS_tf;
    BSGFxShaderFXTarget_140aa8850 RadsIcon_mc;
    BSStaticStringT_16_140aa8850 CurrentRadsText;
    BSTValueEventSink_CurrentRadsDisplayMagnitude_140aa8850 RadsCount;
    BSTValueEventSink_ShowingWideSubtitleEvent_140aa8850 ShowingWideSubtitle;

    ~HUDRadiationMeter_140aa8850();
};

extern "C" {
    void HUDComponentBase_dtor(HUDRadiationMeter_140aa8850* thisPtr);
    void BSTEventSource_UnregisterSink_2(void* a, void* b);
    void BSTEventSource_UnregisterSink(void* a, void* b);
    void BSGFxShaderFXTarget_dtor(void* thisPtr);
}

extern const unsigned char DAT_142d136a0[];
extern const unsigned char DAT_142d136b8[];
extern const unsigned char DAT_142d18d68[];
extern const unsigned char DAT_142d18d80[];
extern unsigned __int64 DAT_145a601c0;
extern unsigned __int64 DAT_145a65ed8;

HUDRadiationMeter_140aa8850::~HUDRadiationMeter_140aa8850() // src: PC_PDB_2019 0x140aa8850
{
    this->ShowingWideSubtitle.__vftable = (void*)DAT_142d136b8;
    if (DAT_145a601c0 != 0) {
        BSTEventSource_UnregisterSink_2((void*)(DAT_145a601c0 + 0x10), &this->ShowingWideSubtitle);
    }
    if (this->ShowingWideSubtitle.EventDataStruct.OptionalValue.hasValue) {
        this->ShowingWideSubtitle.EventDataStruct.OptionalValue.hasValue = false;
    }
    this->ShowingWideSubtitle.__vftable = (void*)DAT_142d136a0;
    this->RadsCount.__vftable = (void*)DAT_142d18d80;
    if (DAT_145a65ed8 != 0) {
        BSTEventSource_UnregisterSink((void*)(DAT_145a65ed8 + 0x10), &this->RadsCount);
    }
    if (this->RadsCount.EventDataStruct.OptionalValue.hasValue) {
        this->RadsCount.EventDataStruct.OptionalValue.hasValue = false;
    }
    this->RadsCount.__vftable = (void*)DAT_142d18d68;
    char** ppString = &this->CurrentRadsText.pString;
    if (*ppString != nullptr) {
        *ppString = nullptr;
    }
    BSGFxShaderFXTarget_dtor(&this->RadsIcon_mc);
    BSGFxShaderFXTarget_dtor(&this->RADS_tf);
    BSGFxShaderFXTarget_dtor(&this->RadsNumber_tf);
    HUDComponentBase_dtor(this);
}
}   // namespace f4m_140aa8850

// @f4 0x140aa8930
// BSStaticStringT<16>::operator=   bsstring.h:972
namespace f4m_140aa8940 {
extern const char DAT_142c4bb83[];  // the empty text

void BSStringT_Set(void* object, const char* text, uint32_t flags);  // sets the text

// src: reasoned name. A source with an optional text at +0x10.
struct TextSource940 {
    char unk00[0x10];
    const char* text;  // 10
};

// src: reasoned name (a constructor, written out). Sets the object up from the source's text (or the empty text)
// and returns it.
void* BSStaticStringT_op_assign(void* object, const TextSource940* source)
{
    const char* text = source->text;
    const char* used = DAT_142c4bb83;
    if (text) {
        used = text;
    }
    BSStringT_Set(object, used, 0);
    return object;
}
}   // namespace f4m_140aa8940

// @f4 0x140aa8960
// BSStringT<char,16,FixedLengthMemoryManagementPol>::operator==   bsstring.h:563
namespace f4m_140aa8970 {
// src: PC_PDB_2019 0x140aa8970
// BSStringT<char,16,FixedLengthMemoryManagementPol>::operator==

struct FixedLengthMemoryManagementPol;

extern const char DAT_142c4bb83;

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

template <class T, int N, class P>
class BSStringT {
public:
    char inlineBuf[16];      // base FixedLengthMemoryManagementPol<char,16> storage, +0x00
    char* pString;           // +0x10
    unsigned short sLen;     // +0x18
    unsigned short sMaxLen;  // +0x1A


    bool operator==(BSStringT const& arString) const;
};

bool BSStringT<char, 16, FixedLengthMemoryManagementPol>::operator==(BSStringT const& arString) const {
    const char* rhs = arString.pString ? arString.pString : &DAT_142c4bb83;
    const char* lhs = pString ? pString : &DAT_142c4bb83;
    int result;
    if (rhs)
        result = _stricmp(lhs, rhs);
    else
        result = pString != 0;
    return result == 0;
}
}   // namespace f4m_140aa8970

// @f4 0x140aa89c0
// BSStringT<char,16,FixedLengthMemoryManagementPol>::operator!=   bsstring.h:569
namespace f4m_140aa89d0 {
struct NamedObject_140aa89d0
{
    char pad00[0x10];
    const char* name;       // 0x10

    int Compare(const char* other) const
    {
        const char* mine = name ? name : "";
        if (other)
            return _stricmp(mine, other);
        return name != 0;
    }

    bool BSStringT_op_differs(const NamedObject_140aa89d0* other) const;
};

bool NamedObject_140aa89d0::BSStringT_op_differs(const NamedObject_140aa89d0* other) const
{
    const char* theirs = other->name ? other->name : "";
    return Compare(theirs) != 0;
}
}   // namespace f4m_140aa89d0

// @f4 0x140aa8aa0
// BSTEventSink<CurrentRadsDisplayMagnitude>::`scalar deleting destructor'
namespace f4m_140aa8ab0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct CurrentRadsDisplayMagnitude;

// src: RTTI (BSTEventSink<CurrentRadsDisplayMagnitude>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<CurrentRadsDisplayMagnitude>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140aa8ab0

// @f4 0x140aa8af0
// BSTValueEventSink<CurrentRadsDisplayMagnitude>::`scalar deleting destructor'
namespace f4m_140aa8b00 {
struct MemoryManager;
struct RadDisplaySink;

struct RadDisplayDispatcher
{
    const void* vtable;
    void* cachedValue;
    struct List
    {
        void* entries;
    } sinks;
};

struct RadDisplaySink
{
    const void* vtable;
    float magnitude;
    bool hasValue;
};

extern const void* DAT_142d18d80;
extern const void* DAT_142d18d68;
extern RadDisplayDispatcher* DAT_145a65ed8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTEventSource_UnregisterSink(RadDisplayDispatcher::List* listeners, RadDisplaySink* sink);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

RadDisplaySink* BSTValueEventSink_scalar_deleting_destructor(RadDisplaySink* sink, uint32_t flags)
{
    sink->vtable = &DAT_142d18d80;
    if (DAT_145a65ed8)
        BSTEventSource_UnregisterSink(&DAT_145a65ed8->sinks, sink);
    if (sink->hasValue)
        sink->hasValue = false;
    sink->vtable = &DAT_142d18d68;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_140aa8b00

// @f4 0x140aa8b80
// BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>::`scalar deleting destructor'
namespace f4m_140aa8b90 {
extern void* DAT_145a65ed8;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfCurrentRadsDisplayMagnitude; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfCurrentRadsDisplayMagnitude(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65ed8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aa8b90

// @f4 0x140aa8bf0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::`scalar deleting destructor'
namespace f4m_140aa8c00 {
extern void* DAT_145a65ed0;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65ed0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aa8c00

// @f4 0x140aa8c60
// HUDRadiationMeter::`scalar deleting destructor'
namespace f4m_140aa8c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDRadiationMeter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDRadiationMeter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDRadiationMeter_dtor(apArg1, apArg2);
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
}   // namespace f4m_140aa8c70

// @f4 0x140aa8cc0
// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aa8cd0 {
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
}   // namespace f4m_140aa8cd0

// @f4 0x140aa8d20
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aa8d30 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140aa8d30

// @f4 0x140aa8d80
// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa8d90 {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCurrentRadsDisplayMagnitudePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCurrentRadsDisplayMagnitude*));
}
}   // namespace f4m_140aa8d90

// @f4 0x140aa8dc0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa8dd0 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude*));
}
}   // namespace f4m_140aa8dd0

// @f4 0x140aa8e10
// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa8e20 {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCurrentRadsDisplayMagnitudePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa8e20

// @f4 0x140aa8e40
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa8e50 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa8e50

// @f4 0x140aa8e70
// BSTValueEventSink<CurrentRadsDisplayMagnitude>::CopyEventData   bstvalueevent.h:238
namespace f4m_140aa8e80 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

struct CurrentRadsDisplayMagnitude : public BSTValueEvent<float> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<float> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140aa8e80
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTEventValueData
BSTValueEventSink<CurrentRadsDisplayMagnitude>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140aa8e80

// @f4 0x140aa8fb0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140aa8fc0 {
extern unsigned __int64 DAT_145a65ed8;

// The static instance pointer holds an event sink whose lifetime is managed
// through its polymorphic interface; slot 0 of its vtable is the scalar
// deleting destructor.
class SinkDtorVTable // src: reasoned (private stand-in for BSTEventSink<KillSDMEvent>, not in include/)
{
public:
	virtual ~SinkDtorVTable();
};

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>,
//                 BSTSingletonSDMOpStaticBuffer>::KillSDM // src: PDB 1.10.155
void BSTSingletonSDM_KillSDM()
{
	if (DAT_145a65ed8) {
		SinkDtorVTable* instance = (SinkDtorVTable*)DAT_145a65ed8;
		instance->~SinkDtorVTable();
		DAT_145a65ed8 = 0;
	}
}
}   // namespace f4m_140aa8fc0

// @f4 0x140aa8fe0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140aa8ff0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude* g_145a65ed0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitudeSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitudeSDM::KillSDM()
{
    if (g_145a65ed0) {
        g_145a65ed0->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude();
        g_145a65ed0 = nullptr;
    }
}
}   // namespace f4m_140aa8ff0

// @f4 0x140aa9010
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140aa9020 {
// BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadsDisplayMagnitude {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadsDisplayMagnitude();
};

extern BSTGlobalEvent_EventSourceCurrentRadsDisplayMagnitude* g_145a65ed8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>>>
struct BSTGlobalEvent_EventSourceCurrentRadsDisplayMagnitudeSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadsDisplayMagnitudeSDMBase::KillSDM()
{
    if (g_145a65ed8) {
        g_145a65ed8->~BSTGlobalEvent_EventSourceCurrentRadsDisplayMagnitude();
        g_145a65ed8 = nullptr;
    }
}
}   // namespace f4m_140aa9020

// @f4 0x140aa9040
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentR   bstsingleton.h:128
namespace f4m_140aa9050 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude* g_145a65ed0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitudeSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitudeSDMBase::KillSDM()
{
    if (g_145a65ed0) {
        g_145a65ed0->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude();
        g_145a65ed0 = nullptr;
    }
}
}   // namespace f4m_140aa9050

// @f4 0x140aa9070
// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aa9080 {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCurrentRadsDisplayMagnitudePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkCurrentRadsDisplayMagnitude*));
}
}   // namespace f4m_140aa9080

// @f4 0x140aa90a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aa90b0 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude*));
}
}   // namespace f4m_140aa90b0

// @f4 0x140aa90d0
// BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::Notify   bstevent.h:207
namespace f4m_140aa90e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aa90e0Functor {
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
        Unknown140aa90e0Functor functor;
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

class UnknownEvent140aa90e0;
class Unknown140aa90e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aa90e0 {
public:
    virtual ~UnknownSink140aa90e0();
    virtual int ProcessEvent(const UnknownEvent140aa90e0* event, Unknown140aa90e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aa90e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aa90e0*> sinks;
    BSTArray<UnknownSink140aa90e0*> pendingRegisters;
    BSTArray<UnknownSink140aa90e0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140aa90e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aa90e0::BSTEventSource_Notify(const UnknownEvent140aa90e0* event)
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
}   // namespace f4m_140aa90e0

// @f4 0x140aa93d0
// BSTValueEventSink<CurrentRadsDisplayMagnitude>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140aa93e0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (CurrentRadsDisplayMagnitude): the event; its value is four bytes.
struct CurrentRadsDisplayMagnitude {
    uint32_t value;
};

// src: reasoned name (BSTValueEventSink<CurrentRadsDisplayMagnitude>, called from its ProcessEvent at 0x140aa9480). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived(ValueEventSinkFields<CurrentRadsDisplayMagnitude>* sink, const OptionalEventValue<CurrentRadsDisplayMagnitude>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140aa93e0

// @f4 0x140aa9470
// BSTValueEventSink<CurrentRadsDisplayMagnitude>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140aa9480 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140aa9480

// @f4 0x140aa9480
// BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140aa9490 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a65ed8;
void BSTEventSource_UnregisterSink_3(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_UnregisterSink_3(target, source);
    if (DAT_145a65ed8) {
        DAT_145a65ed8->Destroy(false);
        DAT_145a65ed8 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140aa9490

// @f4 0x140aa94c0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140aa94d0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
struct CurrentRadsDisplayMagnitude;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_3(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude > >* g_145a65ed0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a65ed0) {
        g_145a65ed0->~EventSource();
        g_145a65ed0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140aa94d0

// @f4 0x140aa9600
// BSTEventSource<CurrentRadsDisplayMagnitude>::RegisterSink   bstevent.h:131
namespace f4m_140aa9610 {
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
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140aa9610

// @f4 0x140aa97b0
// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140aa97c0 {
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
}   // namespace f4m_140aa97c0

// @f4 0x140aa9810
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140aa9820 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140aa9820

// @f4 0x140aa9870
// BSStringT<char,16,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_140aa9880 {
void BSStringT_VSPrintF(void* target, const char* format, va_list arguments);  // the va_list form

// src: reasoned name (one instance of a variadic forwarder). Collects the arguments after the format and hands
// them to 0x140aa9c90.
void BSStringT_SPrintF(void* target, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    BSStringT_VSPrintF(target, format, arguments);
}
}   // namespace f4m_140aa9880

// @f4 0x140aa98c0
// BSStringT<char,16,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_140aa98d0 {
struct _140aa98d0_StaticString {
    char buf[0x10];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_140aa98d0(const char* src, size_t maxLen);
};


bool _140aa98d0_StaticString::Set_140aa98d0(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x10;
        if (maxLen > 0x10) {
            maxLen = 0x10;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_140aa98d0

// @f4 0x140aa9ae0
// BSTEventSource<CurrentRadsDisplayMagnitude>::UnregisterSink   bstevent.h:166
namespace f4m_140aa9af0 {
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
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140aa9af0

// @f4 0x140aa9c80
// BSStringT<char,16,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_140aa9c90 {
struct FixedString_140aa9c90 {
    uint64_t b000;
    uint64_t b008;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int BSStringT_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString_140aa9c90::BSStringT_VSPrintF(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 16;
        if (needed > 16) {
            needed = 16;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace f4m_140aa9c90

// @f4 0x142a80ec0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a80ed0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a80ed0

// @f4 0x142bcac30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcac40 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bcac40() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bcac40
