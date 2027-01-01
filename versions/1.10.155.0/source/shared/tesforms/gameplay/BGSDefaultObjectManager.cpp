#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1404a8e10
// DefaultObjectsReadyEvent::RegisterSink   bgsdefaultobjectmanager.cpp:36
namespace f4m_1404a8e20 {
struct Object;
struct Owner;
Owner* DefaultObjectsReadyEvent_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DefaultObjectsReadyEvent_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(DefaultObjectsReadyEvent_QEventSource(object), object);
}
}   // namespace f4m_1404a8e20

// @f4 0x1404a8e40
// DefaultObjectsReadyEvent::UnregisterSink   bgsdefaultobjectmanager.cpp:41
namespace f4m_1404a8e50 {
struct Object;
struct Owner;
Owner* DefaultObjectsReadyEvent_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DefaultObjectsReadyEvent_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(DefaultObjectsReadyEvent_QEventSource(object), object);
}
}   // namespace f4m_1404a8e50

// @f4 0x1404a8e70
// BGSDefaultObjectManager::BGSDefaultObjectManager   bgsdefaultobjectmanager.cpp:508
namespace f4m_1404a8e80 {
extern "C" void* DAT_142c8ebc8;
extern "C" void TESForm_ctor(void* self);
extern "C" void TESForm_SetFormID(void* self, int a, uint8_t b);
extern "C" void* memset(void* dest, int value, size_t count);

struct BGSDefaultObjectManager_1404a8e80 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    uint8_t unk20[0xc50];
    uint8_t unkc70[0x18a];
};

extern "C" BGSDefaultObjectManager_1404a8e80* BGSDefaultObjectManager_ctor(BGSDefaultObjectManager_1404a8e80* self)
{
    TESForm_ctor(self);
    self->vtable = &DAT_142c8ebc8;
    self->unk1a = 0x6e;
    TESForm_SetFormID(self, 0x31, 1);
    memset(self->unk20, 0, 0xc50);
    memset(self->unkc70, 0, 0x18a);
    return self;
}
}   // namespace f4m_1404a8e80

// @f4 0x1404a8ed0
// BGSDefaultObjectManager::~BGSDefaultObjectManager   bgsdefaultobjectmanager.cpp:522
namespace f4m_1404a8ee0 {
struct DispatchObject1404a8ee0 { const void* dispatch; };
extern const char DAT_142c8ebc8[];
void TESForm_dtor(DispatchObject1404a8ee0* self);

void BGSDefaultObjectManager_dtor(DispatchObject1404a8ee0* self)
{
    self->dispatch = DAT_142c8ebc8;
    TESForm_dtor(self);
}
}   // namespace f4m_1404a8ee0

// @f4 0x1404a8ef0
// BGSDefaultObjectManager::Load   bgsdefaultobjectmanager.cpp:542
namespace f4m_1404a8f00 {
enum ChunkID
{
    CHUNK_DNAM = 0x4D414E44,
};

class ScrapHeap
{
public:
    void* ScrapHeap_Allocate(size_t size, size_t alignment);          // Allocate
    void ScrapHeap_Deallocate(void* memory);                             // Deallocate
};

class MemoryManager
{
public:
    ScrapHeap* MemoryManager_GetThreadScrapHeap();                                   // GetThreadScrapHeap
};

void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b8];
    uint32_t m_chunkSize;   // 2b8
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x20 - 0x08];
};

// src: modding community (CommonLibF4 DEFAULT_OBJECT_DATA)
struct DEFAULT_OBJECT_DATA
{
    const char* name;           // 00
    uint8_t type;               // 08
    uint32_t uniqueID;          // 0c
    uint32_t doType;            // 10
    const char* newObjectName;  // 18
};

extern DEFAULT_OBJECT_DATA pDefaultObjectData[];                       // the default object table (394 entries)

const uint32_t DEFAULT_OBJECT_COUNT = 0x18a;

// One DNAM entry as stored in the file.  src: reasoned name
struct DefaultObjectEntry
{
    uint32_t uniqueID;          // 00
    uint32_t formID;            // 04
};

template <class T>
class BSTSingletonImplicit
{
};

// src: PC_PDB_2019
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    virtual bool Load(TESFile* apFile);

    TESForm* pObjectArray[DEFAULT_OBJECT_COUNT];        // 20
    bool pObjectInitArray[DEFAULT_OBJECT_COUNT];        // c70
};

// src: PC_PDB_2019 (BGSDefaultObjectManager::Load)
bool BGSDefaultObjectManager::Load(TESFile* apFile)
{
    if (apFile->TESFile_GetTESForm() != 0x6e)
        return false;
    TESForm_LoadForm(apFile);
    TESForm_SetInitialized(false);
    ChunkID chunk = apFile->TESFile_GetTESChunk();
    while (chunk) {
        if (chunk == CHUNK_DNAM) {
            const uint32_t size = apFile->m_chunkSize;
            const uint32_t count = size / sizeof(DefaultObjectEntry);
            DefaultObjectEntry* pEntries = (DefaultObjectEntry*)GetMemoryManager().MemoryManager_GetThreadScrapHeap()->ScrapHeap_Allocate(size, 8);
            apFile->TESFile_GetChunkData(pEntries, size);
            for (uint32_t i = 0; i < count; ++i) {
                const uint32_t key = pEntries[i].uniqueID;
                uint32_t index = i;
                if (key) {
                    if (pDefaultObjectData[index].uniqueID != key) {
                        index = DEFAULT_OBJECT_COUNT;
            const DEFAULT_OBJECT_DATA* pData = pDefaultObjectData;
                        uint32_t j = 0;
                        do {
                            if (index != DEFAULT_OBJECT_COUNT)
                                break;
                            if (pData->uniqueID == key)
                                index = j;
                            ++j;
                            ++pData;
                        } while (j < DEFAULT_OBJECT_COUNT);
                    }
                    if (index != DEFAULT_OBJECT_COUNT) {
                        TESForm::AddCompileIndex(pEntries[i].formID, apFile);
                        pObjectArray[index] = (TESForm*)(uintptr_t)pEntries[i].formID;
                        pObjectInitArray[index] = false;
                    }
                }
            }
            GetMemoryManager().MemoryManager_GetThreadScrapHeap()->ScrapHeap_Deallocate(pEntries);
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->TESFile_GetTESChunk();
    }
    TESForm_SetInitialized(false);
    return true;
}
}   // namespace f4m_1404a8f00

// @f4 0x1404a90d0
// BGSDefaultObjectManager::ClearAllData   bgsdefaultobjectmanager.cpp:528
namespace f4m_1404a90e0 {
extern "C" void* memset(void* dest, int value, size_t count);

extern "C" void BGSDefaultObjectManager_ClearAllData(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    memset(p + 0x20, 0, 0xC50);
    memset(p + 0xC70, 0, 0x18A);
}
}   // namespace f4m_1404a90e0

// @f4 0x1404a9110
// BGSDefaultObjectManager::InitItemImpl   bgsdefaultobjectmanager.cpp:648
namespace f4m_1404a9120 {
struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t type;

    bool IsLinked() const { return ((flags >> 3) & 1) != 0; }
};

struct DefaultObject : Form
{
    Form* object;
};

union DefaultObjectLink
{
    uint32_t formId;
    Form* form;
};

const uint32_t defaultObjectCount = 394;

struct DefaultObjectDescription
{
    uint8_t type;
    uint32_t category;
    const char* description;
    const char* editorId;
    const char* displayName;
};

struct DefaultObjectManager : Form
{
    DefaultObjectLink objects[defaultObjectCount];
    bool resolved[defaultObjectCount];

    void BGSDefaultObjectManager_InitItemImpl();
};

struct DefaultObjectBindings;

extern DefaultObjectDescription DAT_1436ebc58[defaultObjectCount];
Form* TESForm_GetFormByNumericID(uint32_t formId);
Form* TESForm_GetFormByEditorID(const char* editorId);
Form* BGSAudio_GetSoundDescriptor(uint32_t formId);
void TESForm_SetInitialized(Form* form, bool linked);
DefaultObjectBindings* DefaultObjectsReadyEvent_QEventSource();
struct BindingChanges
{
    bool changed;
};

void BSTEventSource_Notify(DefaultObjectBindings* bindings, BindingChanges* changes);

void DefaultObjectManager::BGSDefaultObjectManager_InitItemImpl()
{
    if (!IsLinked())
    {
        const DefaultObjectDescription* descriptions = DAT_1436ebc58;
        for (size_t index = 0; index < defaultObjectCount; ++index, ++descriptions)
        {
            if (!resolved[index])
            {
                DefaultObjectLink& object = objects[index];
                const DefaultObjectDescription& description = *descriptions;
                Form* form = object.form = TESForm_GetFormByNumericID(object.formId);
                if (form && form->type != description.type)
                {
                    if (form->type == 0x12)
                        object.form = BGSAudio_GetSoundDescriptor(form->formId);
                    else
                        object.form = 0;
                }

                resolved[index] = true;
                if (description.editorId)
                {
                    Form* binding = TESForm_GetFormByEditorID(description.editorId);
                    if (binding && binding->type == 0x6f && binding->formId == 0)
                        static_cast<DefaultObject*>(binding)->object = object.form;
                }
            }
        }

        TESForm_SetInitialized(this, true);
        BindingChanges changes = {};
        BSTEventSource_Notify(DefaultObjectsReadyEvent_QEventSource(), &changes);
    }
}
}   // namespace f4m_1404a9120

// @f4 0x1404a9290
// DefaultObjectsReadyEvent::`anonymous namespace'::QEventSource   bgsdefaultobjectmanager.cpp:29
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404a92a0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_f;
extern uint32_t DAT_1459d9a48;
extern void QEventSource_2_destroy_evtSource();
extern int atexit_f(void (*cleanup)());

EventSourceState* DefaultObjectsReadyEvent_QEventSource()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9a48 & initialized) == 0) {
        DAT_1459d9a48 |= initialized;
        evtSource_f.Initialize();
        atexit_f(&QEventSource_2_destroy_evtSource);
    }
    return &evtSource_f;
}
}   // namespace f4m_1404a92a0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404a9360
// Find<BSTEventSink<DefaultObjectsReadyEvent::Event> *,ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTEventSink<DefaultObjectsReadyEvent::Event> *>,BSTArrayHeapAllocator,BSTEventSi   bstarrayalg.h:197
namespace f4m_1404a9370 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTEventSink<DefaultObjectsReadyEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkDefaultObjectsReadyEvent_Event* a, const BSTEventSinkDefaultObjectsReadyEvent_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& array, BSTEventSinkDefaultObjectsReadyEvent_Event*& key, uint32_t start, BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1404a9370

// @f4 0x1404a93b0
// Find<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTArrayHeapAllocator,BSTEventSink<DefaultObjectsReadyEvent::Event> *>   bstarrayalg.h:220
namespace f4m_1404a93c0 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& array, BSTEventSinkDefaultObjectsReadyEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1404a93c0

// @f4 0x1404a9400
// IsInArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *,ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTEventSink<DefaultObjectsReadyEvent::Event> *>,BSTArrayHeapAllocator,BSTEv   bstarrayalg.h:305
namespace f4m_1404a9410 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTEventSink<DefaultObjectsReadyEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkDefaultObjectsReadyEvent_Event* a, const BSTEventSinkDefaultObjectsReadyEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& array, BSTEventSinkDefaultObjectsReadyEvent_Event*& key, BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404a9410

// @f4 0x1404a9460
// IsInArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTArrayHeapAllocator,BSTEventSink<DefaultObjectsReadyEvent::Event> *>   bstarrayalg.h:310
namespace f4m_1404a9470 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& array, BSTEventSinkDefaultObjectsReadyEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404a9470

// @f4 0x1404a94c0
// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1404a94d0 {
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
}   // namespace f4m_1404a94d0

// @f4 0x1404a9500
// BSTEventSource<DefaultObjectsReadyEvent::Event>::BSTEventSource<DefaultObjectsReadyEvent::Event>   bstevent.h:126
namespace f4m_1404a9510 {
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
struct LockedLists1404A9510 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404A9510();
};

// Starts unlocked with empty lists.
LockedLists1404A9510::LockedLists1404A9510() : flag(false)
{
}
}   // namespace f4m_1404a9510

// @f4 0x1404a9580
// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1404a9590 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1404a9590

// @f4 0x1404a95e0
// BSTEventSource<DefaultObjectsReadyEvent::Event>::~BSTEventSource<DefaultObjectsReadyEvent::Event>
namespace f4m_1404a95f0 {
struct DefaultObjectsReadyEvent_EventSink;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct DefaultObjectsReadyEvent_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<DefaultObjectsReadyEvent::Event>
struct DefaultObjectsReadyEvent_EventSource {
    BSSpinLock lock;
    DefaultObjectsReadyEvent_EventSinkPtrArray sinks;
    DefaultObjectsReadyEvent_EventSinkPtrArray pendingRegisters;
    DefaultObjectsReadyEvent_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void DefaultObjectsReadyEvent_EventSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1404a95f0

// @f4 0x1404a96e0
// BGSDefaultObjectManager::`scalar deleting destructor'
namespace f4m_1404a96f0 {
extern const void* const DAT_142c8ebc8[];
void TESForm_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSDefaultObjectManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSDefaultObjectManager(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c8ebc8;
    TESForm_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a96f0

// @f4 0x1404a9740
// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1404a9750 {
struct Item;

// A BSTArray of item pointers: the heap block, its capacity and the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a pointer to the array; returns its index, or UINT32_MAX when no slot could be added.
uint32_t BSTArray_Add(ItemArray* array, Item* const& item)
{
    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity,
                                             sizeof(Item*));
    if (index != UINT32_MAX)
    {
        Item** slot = static_cast<Item**>(array->data) + index;
        if (slot)
        {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1404a9750

// @f4 0x1404a97a0
// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1404a97b0 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDefaultObjectsReadyEvent_Event*));
}
}   // namespace f4m_1404a97b0

// @f4 0x1404a97e0
// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1404a97f0 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1404a97f0

// @f4 0x1404a9810
// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1404a9820 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1404a9820

// @f4 0x1404a9820
// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1404a9830 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDefaultObjectsReadyEvent_Event*));
}
}   // namespace f4m_1404a9830

// @f4 0x1404a9850
// BSTEventSource<DefaultObjectsReadyEvent::Event>::Notify   bstevent.h:207
namespace f4m_1404a9860 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1404a9860Functor {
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
        Unknown1404a9860Functor functor;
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

class UnknownEvent1404a9860;
class Unknown1404a9860;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1404a9860 {
public:
    virtual ~UnknownSink1404a9860();
    virtual int ProcessEvent(const UnknownEvent1404a9860* event, Unknown1404a9860* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1404a9860 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1404a9860*> sinks;
    BSTArray<UnknownSink1404a9860*> pendingRegisters;
    BSTArray<UnknownSink1404a9860*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent1404a9860* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1404a9860::BSTEventSource_Notify(const UnknownEvent1404a9860* event)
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
}   // namespace f4m_1404a9860

// @f4 0x1404a9b50
// BSTEventSource<DefaultObjectsReadyEvent::Event>::RegisterSink   bstevent.h:131
namespace f4m_1404a9b60 {
struct TrackedObject;

struct TrackedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TrackedObjectSets {
    BSSpinLock lock;
    TrackedObjectArray primaryObjects;
    TrackedObjectArray secondaryObjects;
    TrackedObjectArray removalObjects;
    uint8_t useSecondary;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

void BSTEventSource_RegisterSink(TrackedObjectSets* sets, TrackedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&sets->lock, NULL);

    if (sets->useSecondary > 0) {
        TrackedObjectArray& secondary = sets->secondaryObjects;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < secondary.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<TrackedObject**>(secondary.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&secondary.allocator);
            uint32_t slot = secondary.base.AddUninitialized(functor, secondary.allocator.capacity, sizeof(TrackedObject*));
            if (slot != 0xFFFFFFFF) {
                TrackedObject** entry = &static_cast<TrackedObject**>(secondary.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        TrackedObjectArray& primary = sets->primaryObjects;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < primary.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<TrackedObject**>(primary.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&primary.allocator);
            uint32_t slot = primary.base.AddUninitialized(functor, primary.allocator.capacity, sizeof(TrackedObject*));
            if (slot != 0xFFFFFFFF) {
                TrackedObject** entry = &static_cast<TrackedObject**>(primary.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    }
    TrackedObjectArray& removal = sets->removalObjects;
    uint32_t removeIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < removal.base.size && removeIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<TrackedObject**>(removal.allocator.data)[j] == object) {
            removeIndex = j;
        }
    }
    if (removeIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = removal.base.size - removeIndex - 1;
        if (tail < count) {
            count = tail;
        }
        removal.base.MoveItems(removal.allocator.data, removeIndex, removal.base.size - count, count, sizeof(TrackedObject*));
        --removal.base.size;
    }

    uint32_t lockCount = sets->lock.lockCount;
    if (lockCount - 1 == 0) {
        sets->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&sets->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&sets->lock.lockCount);
    }
}
}   // namespace f4m_1404a9b60

// @f4 0x1404a9d00
// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1404a9d10 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkDefaultObjectsReadyEvent_Event*));
    size -= count;
}
}   // namespace f4m_1404a9d10

// @f4 0x1404a9d60
// BSTEventSource<DefaultObjectsReadyEvent::Event>::UnregisterSink   bstevent.h:166
namespace f4m_1404a9d70 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_1404a9d70

// @f4 0x142b6b890
// `DefaultObjectsReadyEvent::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142b6b8a0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459d9a28;
extern ElementArray DAT_1459d9a10;
extern ElementArray DAT_1459d99f8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_1459d9a28);
    DestroyArray(&DAT_1459d9a10);
    DestroyArray(&DAT_1459d99f8);
}
}   // namespace f4m_142b6b8a0
