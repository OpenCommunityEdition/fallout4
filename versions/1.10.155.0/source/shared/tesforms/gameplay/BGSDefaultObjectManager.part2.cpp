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
