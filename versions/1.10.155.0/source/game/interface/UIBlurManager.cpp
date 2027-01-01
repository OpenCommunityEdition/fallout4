#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1412b82d0
// UIBlurManager::~UIBlurManager   uiblurmanager.cpp:28
namespace f4m_1412b82e0 {
uint64_t DefaultObjectsReadyEvent_UnregisterSink();
uint64_t BSTEventSource_UnregisterSink(uint64_t, uint64_t);

extern unsigned char DAT_142d8d2f8[];
extern unsigned char DAT_142d8d310[];
extern uint64_t DAT_145adc510;
extern unsigned char DAT_142d8d2e0[];
extern unsigned char DAT_142d8d2c8[];
extern uint64_t DAT_145a73648;

uint64_t UIBlurManager_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8d2f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8d310);
    DefaultObjectsReadyEvent_UnregisterSink();
    const uint64_t value4 = DAT_145adc510;
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8d2e0);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8d2c8);
        DAT_145a73648 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d8d2c8);
    }
    BSTEventSource_UnregisterSink((value4 + 16), arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8d2e0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8d2c8);
    DAT_145a73648 = 0;
    return reinterpret_cast<uintptr_t>(DAT_142d8d2c8);
}
}   // namespace f4m_1412b82e0

// @f4 0x1412b8350
// UIBlurManager::ProcessEvent   uiblurmanager.cpp:36
namespace f4m_1412b8360 {
char* BSTSingletonImplicit_QInstance(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t UIBlurManager_ProcessEvent(char* p0)
{
    char* r1 = BSTSingletonImplicit_QInstance(p0);
    char* v2 = *reinterpret_cast<char**>((r1 + 0x6C8));
    *reinterpret_cast<char**>((p0 + 0x18)) = v2;
    return 0;
}
}   // namespace f4m_1412b8360

// @f4 0x1412b8380
// UIBlurManager::ProcessEvent   uiblurmanager.cpp:44
namespace f4m_1412b8390 {
struct BlurEvent {
    enum BlurEventType : int {
        kStart = 0,
        kStop = 1,
    };

    BlurEventType eEventType;
};

enum BSEventNotifyControl : int {
    kBSEventNotifyControl_Continue = 0,
    kBSEventNotifyControl_Stop = 1,
};

template <class T>
class BSTEventSource;

class TESImageSpaceModifier;
class NiAVObject;

class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier*, float, NiAVObject*);  // 0x140396840
    static void Stop(TESImageSpaceModifier*);  // 0x140396c50
};

extern float DAT_142c48d60;

class UIBlurManager {
public:
    virtual BSEventNotifyControl ProcessEvent(const BlurEvent& arEvent, BSTEventSource<BlurEvent>*);

private:
    char reserved0[8];
    TESImageSpaceModifier* pBlurEffect;
    unsigned int uiBlurCount;
    char reserved1[12];
};

// src: PC_PDB_2019 0x1412b8390
BSEventNotifyControl UIBlurManager::ProcessEvent(const BlurEvent& arEvent, BSTEventSource<BlurEvent>*)
{
    switch (arEvent.eEventType) {
    case BlurEvent::kStart:
        if (uiBlurCount == 0)
            ImageSpaceModifierInstanceForm::Trigger(pBlurEffect, DAT_142c48d60, nullptr);
        ++uiBlurCount;
        break;
    case BlurEvent::kStop:
        if (uiBlurCount != 0 && --uiBlurCount == 0)
            ImageSpaceModifierInstanceForm::Stop(pBlurEffect);
        break;
    }

    return kBSEventNotifyControl_Continue;
}
}   // namespace f4m_1412b8390

// @f4 0x1412b83e0
// UIBlurManager::StartSaveGame   uiblurmanager.cpp:82
namespace f4m_1412b83f0 {
extern "C" void ImageSpaceModifierInstanceForm_Stop(void*);

struct Self1412b83f0 {
    long long f0;
    long long f1;
    long long f2;
    void* ptr;
};

void UIBlurManager_StartSaveGame(Self1412b83f0* self)
{
    ImageSpaceModifierInstanceForm_Stop(self->ptr);
}
}   // namespace f4m_1412b83f0

// @f4 0x1412b83f0
// UIBlurManager::EndSaveGame   uiblurmanager.cpp:89
namespace f4m_1412b8400 {
struct Source {
    char prefix[0x18];
    void* handle;
    uint32_t count;
};

struct Node;
Node* ImageSpaceModifierInstanceForm_Trigger(void* handle, float scale, void* argument);

void UIBlurManager_EndSaveGame(const Source* source)
{
    if (source->count > 0)
        ImageSpaceModifierInstanceForm_Trigger(source->handle, 1.0f, 0);
}
}   // namespace f4m_1412b8400

// @f4 0x1412b8420
// UIBlurManager::IncrementBlurCount   uiblurmanager.cpp:60
namespace f4m_1412b8430 {
extern float DAT_142c48d60;

void ImageSpaceModifierInstanceForm_Trigger(void* target, float a, bool b);

struct NestedCounterOwner_1412b8430
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* target;
    uint32_t depth;
};

void UIBlurManager_IncrementBlurCount(NestedCounterOwner_1412b8430* owner)
{
    if (owner->depth == 0)
    {
        ImageSpaceModifierInstanceForm_Trigger(owner->target, DAT_142c48d60, false);
    }
    owner->depth++;
}
}   // namespace f4m_1412b8430

// @f4 0x1412b84c0
// Find<BSTEventSink<BlurEvent> *,ArrayEqualFunctor<BSTEventSink<BlurEvent> *,BSTEventSink<BlurEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BlurEvent> *>   bstarrayalg.h:197
namespace f4m_1412b84d0 {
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
}   // namespace f4m_1412b84d0

// @f4 0x1412b8510
// Find<BSTEventSink<BlurEvent> *,BSTArrayHeapAllocator,BSTEventSink<BlurEvent> *>   bstarrayalg.h:220
namespace f4m_1412b8520 {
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
}   // namespace f4m_1412b8520

// @f4 0x1412b8560
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BlurEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_1412b8570 {
extern unsigned char DAT_145adc520[];
extern void* DAT_145adc510;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145adc510 == 0)
    {
        DAT_145adc510 = BSTGlobalEvent_EventSource_ctor(DAT_145adc520, apArg1);
    }
}
}   // namespace f4m_1412b8570

// @f4 0x1412b8590
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent> > > >::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:111
namespace f4m_1412b85a0 {
extern unsigned char DAT_145adc520[];
extern void* DAT_145adc510;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145adc510 == 0)
    {
        DAT_145adc510 = BSTGlobalEvent_EventSource_ctor(DAT_145adc520, apArg1);
    }
}
}   // namespace f4m_1412b85a0

// @f4 0x1412b85c0
// IsInArray<BSTEventSink<BlurEvent> *,ArrayEqualFunctor<BSTEventSink<BlurEvent> *,BSTEventSink<BlurEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BlurEvent> *>   bstarrayalg.h:305
namespace f4m_1412b85d0 {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BlurEvent>*, BSTEventSink<BlurEvent>*>: tells whether two items are the same.
struct BSTEventSinkBlurEventEqualFunctor {
    bool operator()(const BSTEventSinkBlurEvent* a, const BSTEventSinkBlurEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBlurEventPtrArray& array, BSTEventSinkBlurEvent*& key, BSTEventSinkBlurEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBlurEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412b85d0

// @f4 0x1412b8620
// IsInArray<BSTEventSink<BlurEvent> *,BSTArrayHeapAllocator,BSTEventSink<BlurEvent> *>   bstarrayalg.h:310
namespace f4m_1412b8630 {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBlurEventPtrArray& array, BSTEventSinkBlurEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBlurEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412b8630

// @f4 0x1412b86f0
// BSTArray<BSTEventSink<BlurEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BlurEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1412b8700 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412b8700

// @f4 0x1412b8730
// BSTEventSource<BlurEvent>::BSTEventSource<BlurEvent>   bstevent.h:126
namespace f4m_1412b8740 {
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
struct LockedLists1412B8740 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1412B8740();
};

// Starts unlocked with empty lists.
LockedLists1412B8740::LockedLists1412B8740() : flag(false)
{
}
}   // namespace f4m_1412b8740

// @f4 0x1412b8930
// BSTArray<BSTEventSink<BlurEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BlurEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1412b8940 {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBlurEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1412b8940

// @f4 0x1412b8990
// BSTEventSource<BlurEvent>::~BSTEventSource<BlurEvent>
namespace f4m_1412b89a0 {
// BSTEventSource_dtor: destructor body of a record holding three simple arrays; destroys them from
// last to first.

void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

struct SimpleArray
{
    ~SimpleArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ArrayRecord
{
    void BSTEventSource_dtor();

    void* unk00;
    SimpleArray first;
    SimpleArray second;
    SimpleArray third;
};

void ArrayRecord::BSTEventSource_dtor()
{
    third.~SimpleArray();
    second.~SimpleArray();
    first.~SimpleArray();
}
}   // namespace f4m_1412b89a0

// @f4 0x1412b8a90
// BSTGlobalEvent::EventSource<BlurEvent>::~EventSource<BlurEvent>
namespace f4m_1412b8aa0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145adc510;

struct EventSource1412b8aa0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource1412b8aa0::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145adc510 = NULL;
}
}   // namespace f4m_1412b8aa0

// @f4 0x1412b8af0
// BSTEventSink<BlurEvent>::`scalar deleting destructor'
namespace f4m_1412b8b00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BlurEvent;

// src: RTTI (BSTEventSink<BlurEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<BlurEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412b8b00

// @f4 0x1412b8b40
// BSTEventSink<DefaultObjectsReadyEvent::Event>::`scalar deleting destructor'
namespace f4m_1412b8b50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace DefaultObjectsReadyEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@DefaultObjectsReadyEvent@@@@)
template <>
class BSTEventSink<DefaultObjectsReadyEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<DefaultObjectsReadyEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<DefaultObjectsReadyEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<DefaultObjectsReadyEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1412b8b50

// @f4 0x1412b8b90
// BSTGlobalEvent::EventSource<BlurEvent>::`scalar deleting destructor'
namespace f4m_1412b8ba0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145adc510;

struct EventSource1412b8ba0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource1412b8ba0* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource1412b8ba0* EventSource1412b8ba0::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145adc510 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412b8ba0

// @f4 0x1412b8c00
// UIBlurManager::`scalar deleting destructor'
namespace f4m_1412b8c10 {
class UIBlurManager;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void UIBlurManager_dtor(UIBlurManager* manager);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

UIBlurManager* UIBlurManager_scalar_deleting_destructor(UIBlurManager* manager, uint32_t deleteFlags)
{
    UIBlurManager_dtor(manager);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, manager, false);
    }
    return manager;
}
}   // namespace f4m_1412b8c10

// @f4 0x1412b8c60
// BSTArray<BSTEventSink<BlurEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1412b8c70 {
// BSTArray<void*, BSTArrayHeapAllocator>
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a pointer and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(PtrArray* array, void* const& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1412b8c70

// @f4 0x1412b8cc0
// BSTArray<BSTEventSink<BlurEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412b8cd0 {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBlurEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBlurEvent*));
}
}   // namespace f4m_1412b8cd0

// @f4 0x1412b8d00
// BSTArray<BSTEventSink<BlurEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1412b8d10 {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBlurEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412b8d10

// @f4 0x1412b8d50
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BlurEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1412b8d60 {
// BSTGlobalEvent::EventSource<BlurEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBlurEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBlurEvent();
};

extern BSTGlobalEvent_EventSourceBlurEvent* g_145adc510;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BlurEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBlurEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBlurEventSDM::KillSDM()
{
    if (g_145adc510) {
        g_145adc510->~BSTGlobalEvent_EventSourceBlurEvent();
        g_145adc510 = nullptr;
    }
}
}   // namespace f4m_1412b8d60

// @f4 0x1412b8d80
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_1412b8d90 {
// BSTGlobalEvent::EventSource<BlurEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBlurEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBlurEvent();
};

extern BSTGlobalEvent_EventSourceBlurEvent* g_145adc510;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>>>
struct BSTGlobalEvent_EventSourceBlurEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBlurEventSDMBase::KillSDM()
{
    if (g_145adc510) {
        g_145adc510->~BSTGlobalEvent_EventSourceBlurEvent();
        g_145adc510 = nullptr;
    }
}
}   // namespace f4m_1412b8d90

// @f4 0x1412b8db0
// BSTArray<BSTEventSink<BlurEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1412b8dc0 {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBlurEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBlurEvent*));
}
}   // namespace f4m_1412b8dc0

// @f4 0x1412b8de0
// BSTGlobalEvent::EventSource<BlurEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_1412b8df0 {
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

struct BlurEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<BlurEvent >* g_145adc510;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BlurEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_145adc510) {
        g_145adc510->~EventSource();
        g_145adc510 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_1412b8df0

// @f4 0x1412b8e70
// BSTEventSource<BlurEvent>::RegisterSink   bstevent.h:131
namespace f4m_1412b8e80 {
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
}   // namespace f4m_1412b8e80

// @f4 0x1412b9020
// BSTArray<BSTEventSink<BlurEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1412b9030 {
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
}   // namespace f4m_1412b9030

// @f4 0x1412b9080
// BSTEventSource<BlurEvent>::UnregisterSink   bstevent.h:166
namespace f4m_1412b9090 {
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
}   // namespace f4m_1412b9090
