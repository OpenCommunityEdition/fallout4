#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141b15c90
// BSCoreMessage::RegisterSink   bscoremessage.cpp:95
namespace f4m_141b15ca0 {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_QInstance(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BSCoreMessage_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(BSTSingletonImplicit_QInstance(object), object);
}
}   // namespace f4m_141b15ca0

// @f4 0x141b15cc0
// BSCoreMessage::UnregisterSink   bscoremessage.cpp:96
namespace f4m_141b15cd0 {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_QInstance(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BSCoreMessage_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(BSTSingletonImplicit_QInstance(object), object);
}
}   // namespace f4m_141b15cd0

// @f4 0x141b15d60
// BSCoreMessage::DoWarning   bscoremessage.cpp:281
namespace f4m_141b15d70 {
// Does nothing (an empty override or callback).
void BSCoreMessage_DoWarning()
{
}
}   // namespace f4m_141b15d70

// @f4 0x141b15d70
// BSCoreMessage::Warning   bscoremessage.cpp:351
namespace f4m_141b15d80 {
void BSCoreMessage_Warning(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15d80

// @f4 0x141b15d90
// BSCoreMessage::Warning   bscoremessage.cpp:371
namespace f4m_141b15da0 {
// BSCoreMessage_Warning_2: a variadic function that does nothing with its arguments.  src: reasoned name (placeholder kept)
void BSCoreMessage_Warning_2(void* first, void* second, ...)
{
}
}   // namespace f4m_141b15da0

// @f4 0x141b15db0
// BSCoreMessage::Assert   bscoremessage.cpp:391
namespace f4m_141b15dc0 {
void BSCoreMessage_Assert(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15dc0

// @f4 0x141b15dd0
// BSCoreMessage::Assert   bscoremessage.cpp:412
namespace f4m_141b15de0 {
void BSCoreMessage_Assert_2(int a, int b, int c, ...)
{
}
}   // namespace f4m_141b15de0

// @f4 0x141b15de0
// BSCoreMessage::DoAssert   bscoremessage.cpp:321
namespace f4m_141b15df0 {
// Does nothing (an empty override or callback).
void BSCoreMessage_DoAssert()
{
}
}   // namespace f4m_141b15df0

// @f4 0x141b15df0
// BSCoreMessage::Error   bscoremessage.cpp:433
namespace f4m_141b15e00 {
void BSCoreMessage_Error(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e00

// @f4 0x141b15e10
// BSCoreMessage::MemWarning   bscoremessage.cpp:461
namespace f4m_141b15e20 {
void BSCoreMessage_MemWarning(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e20

// @f4 0x141b15e30
// BSCoreMessage::ProgramFlow   bscoremessage.cpp:480
namespace f4m_141b15e40 {
void BSCoreMessage_ProgramFlow(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e40

// @f4 0x141b15e50
// BSCoreMessage::InitializationFlow   bscoremessage.cpp:541
namespace f4m_141b15e60 {
void BSCoreMessage_InitializationFlow(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e60

// @f4 0x141b15e70
// BSCoreMessage::CrashTrace   bscoremessage.cpp:564
namespace f4m_141b15e80 {
void BSCoreMessage_CrashTrace(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e80

// @f4 0x141b15e90
// BSCoreMessage::DebugString   bscoremessage.cpp:587
namespace f4m_141b15ea0 {
void BSCoreMessage_DebugString(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15ea0

// @f4 0x141b15eb0
// BSCoreMessage::Message   bscoremessage.cpp:517
namespace f4m_141b15ec0 {
// Reasoned: a logging function compiled out (its arguments are ignored).
void BSCoreMessage_Message(void* context, const char* format, ...)
{
}
}   // namespace f4m_141b15ec0

// @f4 0x141b15ed0
// BSCoreMessage::Command   bscoremessage.cpp:612
namespace f4m_141b15ee0 {
// Does nothing (an empty override or callback).
void BSCoreMessage_Command()
{
}
}   // namespace f4m_141b15ee0

// @f4 0x141b15ee0
// BSCoreMessage::SetWarningDisabled   bscoremessage.cpp:102
namespace f4m_141b15ef0 {
// A writable table of bytes, one per slot.
extern unsigned char BSCoreMessage_bWarningDisabledA[];

// Stores a_value in slot a_slot of the table.
void BSCoreMessage_SetWarningDisabled(int a_slot, unsigned char a_value)
{
	BSCoreMessage_bWarningDisabledA[a_slot] = a_value;
}
}   // namespace f4m_141b15ef0

// @f4 0x141b15f00
// BSCoreMessage::QWarningDisabled   bscoremessage.cpp:107
namespace f4m_141b15f10 {
// A writable table of bytes, one per slot.
extern unsigned char BSCoreMessage_bWarningDisabledA[];

// Returns the byte in slot a_slot of the table.
unsigned char BSCoreMessage_QWarningDisabled(int a_slot)
{
	return BSCoreMessage_bWarningDisabledA[a_slot];
}
}   // namespace f4m_141b15f10

// @f4 0x141b15f20
// BSCoreMessage::SetConvertNewlineMessages   bscoremessage.cpp:115
namespace f4m_141b15f30 {
extern uint8_t BSCoreMessage_bConvertMessageNewlines;

// Sets the global value.
void BSCoreMessage_SetConvertNewlineMessages(uint8_t value)
{
    BSCoreMessage_bConvertMessageNewlines = value;
}
}   // namespace f4m_141b15f30

// @f4 0x141b15f30
// BSCoreMessage::SetWarningContext   bscoremessage.cpp:633
namespace f4m_141b15f40 {
extern __declspec(thread) unsigned int BSCoreMessage_sCurrentWarningContext;

// src: reasoned; stores the thread-local value. Name unknown.
void BSCoreMessage_SetWarningContext(unsigned int value)
{
    BSCoreMessage_sCurrentWarningContext = value;
}
}   // namespace f4m_141b15f40

// @f4 0x141b15f60
// BSCoreMessage::QWarningContext   bscoremessage.cpp:641
namespace f4m_141b15f70 {
extern __declspec(thread) unsigned int BSCoreMessage_sCurrentWarningContext;

// src: reasoned; the thread-local value. Name unknown.
unsigned int BSCoreMessage_QWarningContext()
{
    return BSCoreMessage_sCurrentWarningContext;
}
}   // namespace f4m_141b15f70

// @f4 0x141b15f90
// BSCoreMessage::GetWarningContextName   bscoremessage.cpp:650
namespace f4m_141b15fa0 {
extern void* BSCoreMessage_WarningContextStrings[];

void* BSCoreMessage_GetWarningContextName(int32_t index)
{
    return BSCoreMessage_WarningContextStrings[index];
}
}   // namespace f4m_141b15fa0

// @f4 0x141b15fb0
// BSCoreMessage::GetWarningContextFromName   bscoremessage.cpp:249
namespace f4m_141b15fc0 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* s1, const char* s2);
extern "C" char* BSCoreMessage_WarningContextStrings;

extern "C" uint32_t BSCoreMessage_GetWarningContextFromName(const char* name)
{
    uint32_t index = 0;
    char** table = &BSCoreMessage_WarningContextStrings;
    do {
        if (_stricmp(*table, name) == 0) {
            break;
        }
        ++index;
        ++table;
    } while (index < 0x22);
    return index;
}
}   // namespace f4m_141b15fc0

// @f4 0x141b16050
// Find<BSTEventSink<BSCoreMessage::Event> *,ArrayEqualFunctor<BSTEventSink<BSCoreMessage::Event> *,BSTEventSink<BSCoreMessage::Event> *>,BSTArrayHeapAllocator,BSTEventSink<BSCoreMessage::Event> *>   bstarrayalg.h:197
namespace f4m_141b16060 {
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
}   // namespace f4m_141b16060

// @f4 0x141b160a0
// Find<BSTEventSink<BSCoreMessage::Event> *,BSTArrayHeapAllocator,BSTEventSink<BSCoreMessage::Event> *>   bstarrayalg.h:220
namespace f4m_141b160b0 {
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
}   // namespace f4m_141b160b0

// @f4 0x141b160f0
// IsInArray<BSTEventSink<BSCoreMessage::Event> *,ArrayEqualFunctor<BSTEventSink<BSCoreMessage::Event> *,BSTEventSink<BSCoreMessage::Event> *>,BSTArrayHeapAllocator,BSTEventSink<BSCoreMessage::Event> *>   bstarrayalg.h:305
namespace f4m_141b16100 {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSCoreMessage::Event>*, BSTEventSink<BSCoreMessage::Event>*>: tells whether two items are the same.
struct BSTEventSinkBSCoreMessage_EventEqualFunctor {
    bool operator()(const BSTEventSinkBSCoreMessage_Event* a, const BSTEventSinkBSCoreMessage_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSCoreMessage_EventPtrArray& array, BSTEventSinkBSCoreMessage_Event*& key, BSTEventSinkBSCoreMessage_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSCoreMessage_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b16100

// @f4 0x141b16150
// IsInArray<BSTEventSink<BSCoreMessage::Event> *,BSTArrayHeapAllocator,BSTEventSink<BSCoreMessage::Event> *>   bstarrayalg.h:310
namespace f4m_141b16160 {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSCoreMessage_EventPtrArray& array, BSTEventSinkBSCoreMessage_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSCoreMessage_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b16160

// @f4 0x141b161b0
// BSTArray<BSTEventSink<BSCoreMessage::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSCoreMessage::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141b161c0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141b161c0

// @f4 0x141b161d0
// BSTEventSource<BSCoreMessage::Event>::BSTEventSource<BSCoreMessage::Event>   bstevent.h:126
namespace f4m_141b161e0 {
// src: PC_PDB_2019 0x141b161e0

// kernel32 InitializeCriticalSection, through its import slot
extern void (__stdcall* imp_InitializeCriticalSection)(void* pCriticalSection);

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

// A Win32 critical section (40 bytes).
class BSCriticalSection
{
public:
    BSCriticalSection() { imp_InitializeCriticalSection(&kCriticalSection); }

    struct CriticalSection
    {
        void* pDebugInfo;
        long lLockCount;
        long lRecursionCount;
        void* hOwningThread;
        void* hLockSemaphore;
        unsigned __int64 uiSpinCount;
    } kCriticalSection;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

template <class Event>
class BSTEventSink;

namespace BSCoreMessage
{
    struct Event;
}

template <class Event>
class BSTEventSource
{
public:
    BSTEventSource();

    BSCriticalSection mLock;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <>
BSTEventSource<BSCoreMessage::Event>::BSTEventSource() : cNotifying(0)
{
}
}   // namespace f4m_141b161e0

// @f4 0x141b16240
// BSCoreMessage::MessageSource::MessageSource   bscoremessage.cpp:85
namespace f4m_141b16250 {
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

// The message handlers and which kinds are on.  src: reasoned (.data)
extern void* BSCoreMessage_bWarningDisabledA[4];
extern bool DAT_145b5b740[2];
extern bool BSCoreMessage_bMessageEnabledA[10];

namespace BSCoreMessage {
// Sends the engine's core messages.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MessageSource {
public:
    MessageSource();

    BSCriticalSection section;
    BSTArray handlers;
    BSTArray pending;
    BSTArray queued;
    bool sending;
};

// src: modding community (Buffout 4 PDB)
MessageSource::MessageSource() : sending(false)
{
    BSCoreMessage_bWarningDisabledA[0] = 0;
    BSCoreMessage_bWarningDisabledA[1] = 0;
    BSCoreMessage_bWarningDisabledA[2] = 0;
    BSCoreMessage_bWarningDisabledA[3] = 0;
    DAT_145b5b740[0] = false;
    DAT_145b5b740[1] = false;
    for (int i = 0; i < 10; ++i) {
        BSCoreMessage_bMessageEnabledA[i] = true;
    }
}
}
}   // namespace f4m_141b16250

// @f4 0x141b162e0
// BSTArray<BSTEventSink<BSCoreMessage::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSCoreMessage::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b162f0 {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSCoreMessage_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b162f0

// @f4 0x141b16320
// BSTEventSource<BSCoreMessage::Event>::~BSTEventSource<BSCoreMessage::Event>
namespace f4m_141b16330 {
struct HeapArray_141b16330
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedArrays_141b16330
{
    uint8_t unk00[0x28];
    HeapArray_141b16330 first;    
    HeapArray_141b16330 second;   
    HeapArray_141b16330 third;    
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

static inline void ClearArray_141b16330(HeapArray_141b16330* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void BSTEventSource_dtor(LockedArrays_141b16330* object)
{
    ClearArray_141b16330(&object->third);
    ClearArray_141b16330(&object->second);
    ClearArray_141b16330(&object->first);
    DeleteCriticalSection((CRITICAL_SECTION*)object);
}
}   // namespace f4m_141b16330

// @f4 0x141b16400
// BSTArray<BSTEventSink<BSCoreMessage::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141b16410 {
struct BSTHeapPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

// src: reasoned name from adding an uninitialized pointer slot and copying the supplied pointer.
uint32_t AppendBSTHeapPointer(BSTHeapPointerArray* array, void* const& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    const uint32_t index = array->elements.AddUninitialized(allocator, array->allocator.capacity, sizeof(value));
    if (index != UINT32_MAX) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = value;
        }
    }
    return index;
}
}   // namespace f4m_141b16410

// @f4 0x141b16460
// BSTArray<BSTEventSink<BSCoreMessage::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b16470 {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSCoreMessage_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSCoreMessage_Event*));
}
}   // namespace f4m_141b16470

// @f4 0x141b164a0
// BSTArray<BSTEventSink<BSCoreMessage::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b164b0 {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSCoreMessage_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b164b0

// @f4 0x141b164e0
// BSTArray<BSTEventSink<BSCoreMessage::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141b164f0 {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSCoreMessage_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSCoreMessage_Event*));
}
}   // namespace f4m_141b164f0

// @f4 0x141b16510
// BSTSingletonImplicit<BSCoreMessage::MessageSource>::QInstance   bstsingleton.h:412
namespace f4m_141b16520 {
extern "C" {
extern uint32_t DAT_145b5bb60;
extern uint32_t DAT_145b5bbe8;
extern char DAT_145b5bb70[];
extern char QInstance_10_destroy_instance[];
__declspec(dllimport) void __stdcall Sleep(unsigned long ms);
void BSCoreMessage_MessageSource_ctor(void* arg);
void atexit_f(void* arg);
}

// Initializes the global object on first use and returns it.
char* BSTSingletonImplicit_QInstance()
{
    uint32_t prev = DAT_145b5bb60;
    if (prev != 2) {
        prev = static_cast<uint32_t>(_InterlockedCompareExchange(
            reinterpret_cast<long*>(&DAT_145b5bb60), 1, 0));
        if (prev == 1) {
            uint32_t spins = 0;
            do {
                unsigned long ms;
                if (spins < 10000) {
                    ++spins;
                    ms = 0;
                } else {
                    ms = 1;
                }
                Sleep(ms);
                prev = DAT_145b5bb60;
            } while (prev == 1);
        }
    }
    uint32_t flag = DAT_145b5bbe8;
    if (!(flag & 1)) {
        DAT_145b5bbe8 = flag | 1;
        BSCoreMessage_MessageSource_ctor(DAT_145b5bb70);
        atexit_f(&QInstance_10_destroy_instance);
    }
    if (prev == 0) {
        _mm_mfence();
        DAT_145b5bb60 = 2;
    }
    return DAT_145b5bb70;
}
}   // namespace f4m_141b16520

// @f4 0x141b165c0
// BSTEventSource<BSCoreMessage::Event>::RegisterSink   bstevent.h:131
namespace f4m_141b165d0 {
struct Listener;

struct ListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    Listener** Items() { return (Listener**)data; }

    __forceinline uint32_t Find(Listener* item)
    {
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < size; ++i) {
            if (found != 0xffffffff)
                break;
            if (Items()[i] == item)
                found = i;
        }
        return found;
    }

    __forceinline void AddUnique(Listener* item)
    {
        if (Find(item) != 0xffffffff)
            return;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        if (index != 0xffffffff) {
            Listener** slot = &Items()[index];
            if (slot)
                *slot = item;
        }
    }

    __forceinline void Remove(Listener* item)
    {
        uint32_t index = 0xffffffff;
        uint32_t total = size;
        for (uint32_t i = 0; i < total; ++i) {
            if (index != 0xffffffff)
                break;
            if (Items()[i] == item)
                index = i;
        }
        if (index == 0xffffffff)
            return;
        uint32_t count = 1;
        uint32_t remaining = total - index - 1;
        if (remaining < count)
            count = remaining;
        MoveItems(data, index, total - count, count, 8);
        --size;
    }
};

struct ListenerHub {
    CRITICAL_SECTION cs;
    ListenerArray primary;
    ListenerArray pending;
    ListenerArray registered;
    uint8_t usePending;
    char pad[7];

    void BSTEventSource_RegisterSink(Listener* listener);
};

void ListenerHub::BSTEventSource_RegisterSink(Listener* listener)
{
    if (!listener)
        return;
    EnterCriticalSection(&cs);
    if (usePending > 0)
        pending.AddUnique(listener);
    else
        primary.AddUnique(listener);
    registered.Remove(listener);
    LeaveCriticalSection(&cs);
}
}   // namespace f4m_141b165d0

// @f4 0x141b16740
// BSTArray<BSTEventSink<BSCoreMessage::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141b16750 {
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
}   // namespace f4m_141b16750

// @f4 0x141b167a0
// BSTEventSource<BSCoreMessage::Event>::UnregisterSink   bstevent.h:166
namespace f4m_141b167b0 {
struct TrackedPointerArray {  // src: reasoned name from the stored pointer entries
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

struct TrackedPointerLists {  // src: reasoned name from the synchronized pointer arrays
    CRITICAL_SECTION lock;
    TrackedPointerArray active;
    TrackedPointerArray pending;
    TrackedPointerArray deferred;
    uint8_t deferRemoval;
};

void BSTArray_RemoveFast(TrackedPointerArray* entries, uint32_t index, uint32_t count);

// src: reasoned name from the pointer removal and deferral operations
void RemoveTrackedPointer(TrackedPointerLists* lists, void* entry)
{
    if (!entry)
        return;

    EnterCriticalSection(&lists->lock);

    uint32_t index = UINT32_MAX;
    if (lists->deferRemoval > 0) {
        TrackedPointerArray& entries = lists->deferred;
        for (uint32_t i = 0; i < entries.array.size && index == UINT32_MAX; ++i) {
            if (static_cast<void**>(entries.allocator.data)[i] == entry)
                index = i;
        }

        if (index == UINT32_MAX) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&entries.allocator);
            const uint32_t slot = entries.array.AddUninitialized(
                allocator, entries.allocator.capacity, sizeof(entry));
            if (slot != UINT32_MAX)
                new (&static_cast<void**>(entries.allocator.data)[slot]) void*(entry);
        }
    } else {
        TrackedPointerArray& entries = lists->active;
        for (uint32_t i = 0; i < entries.array.size && index == UINT32_MAX; ++i) {
            if (static_cast<void**>(entries.allocator.data)[i] == entry)
                index = i;
        }

        if (index != UINT32_MAX)
            BSTArray_RemoveFast(&entries, index, 1);
    }

    TrackedPointerArray& entries = lists->pending;
    index = UINT32_MAX;
    size_t position = 0;
    for (uint32_t i = 0; i < entries.array.size && index == UINT32_MAX; ++i, ++position) {
        if (static_cast<void**>(entries.allocator.data)[position] == entry)
            index = i;
    }

    if (index != UINT32_MAX) {
        const uint32_t remaining = entries.array.size - index - 1;
        const uint32_t moveCount = remaining < 1 ? remaining : 1;
        entries.array.MoveItems(entries.allocator.data, index, entries.array.size - moveCount,
                               moveCount, sizeof(entry));
        --entries.array.size;
    }

    LeaveCriticalSection(&lists->lock);
}
}   // namespace f4m_141b167b0

// @f4 0x142bfd390
// `BSTSingletonImplicit<BSCoreMessage::MessageSource>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bfd3a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b5bb70;
void BSTEventSource_dtor(void *object);

void QInstance_10_destroy_instance_2() { BSTEventSource_dtor(&DAT_145b5bb70); }
}   // namespace f4m_142bfd3a0
