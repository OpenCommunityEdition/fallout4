#include "f4_common.h"
#include <string.h>
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <stdlib.h>
#include <emmintrin.h>

// @f4 0x1405f8e00
// TESQuestStage::TESQuestStage   tesqueststage.cpp:108
namespace f4m_1405f8e10 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned short u18;
	unsigned char u1a;
};
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* TESQuestStage_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0;
	apThis->u1a = 0;
	return apThis;
}
}   // namespace f4m_1405f8e10

// @f4 0x1405f8e30
// TESQuestStage::~TESQuestStage   tesqueststage.cpp:115
namespace f4m_1405f8e40 {
extern "C" void ClearArray_f(void* self, uint8_t flag);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);

struct Container_1405f8e40 {
    BSTArrayHeapAllocator allocator;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase base;
};

extern "C" void TESQuestStage_dtor(Container_1405f8e40* self)
{
    ClearArray_f(self, 1);
    if (self->allocator.data != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&self->allocator);
        self->unk10 = 0;
    }
    BSTArrayBase_dtor(&self->unk10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1405f8e40

// @f4 0x1405f8f70
// TESQuestStage::Load   tesqueststage.cpp:153
namespace f4m_1405f8f80 {
struct PluginFile
{
    uint16_t FormatVersion() const
    {
        const size_t versionOffset = 0x2b0;
        return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + versionOffset);
    }
};

struct IndexRecord
{
    uint16_t index;
    uint8_t variation;
    uint8_t flags;
};

struct IndexedForm
{
    void* formDispatch;
    void* formOwner;
    uint32_t formFlags;
    uint32_t formId;
    IndexRecord indexRecord;

    void TESQuestStage_Load(PluginFile* file);
};

uint32_t TESFile_GetTESChunk(PluginFile* file);
bool TESFile_GetChunkData(PluginFile* file, void* data, uint32_t size);

void IndexedForm::TESQuestStage_Load(PluginFile* file)
{
    const uint32_t indexChunk = 0x58444e49; // INDX
    if (file && TESFile_GetTESChunk(file) == indexChunk)
    {
        if (file->FormatVersion() > 23)
            return static_cast<void>(TESFile_GetChunkData(file, &indexRecord, sizeof(indexRecord)));

        {
            struct LegacyIndex
            {
                uint8_t index;
                uint8_t variation;
            };
            LegacyIndex legacy;
            legacy.index = 0;
            legacy.variation = 0;
            TESFile_GetChunkData(file, &legacy, sizeof(legacy));
            indexRecord.index = legacy.index;
            indexRecord.variation = legacy.variation;
        }
    }
}
}   // namespace f4m_1405f8f80

// @f4 0x1405f9040
// TESQuestStage::RemoveStageItem   tesqueststage.cpp:208
namespace f4m_1405f9050 {
// Reference: saved FNV ReleaseObject/FindOrAdd wrapper. Target passes its copied node pointer parameter by reference.
struct Node;struct Object {void RemoveFirstEqual_f(Node* const&);void TESQuestStage_RemoveStageItem(Node*);};
void Object::TESQuestStage_RemoveStageItem(Node* node){RemoveFirstEqual_f(node);}
}   // namespace f4m_1405f9050

// @f4 0x1405f91a0
// TESQuestStageItem::TESQuestStageItem   tesqueststage.cpp:274
namespace f4m_1405f91b0 {
struct TESQuestStageItem
{
    uint64_t objConditions;
    void* m_pNextQuest;
    uint32_t LogEntry;
    uint8_t m_Data;
    uint8_t ucIndex;
    bool m_bHasLogEntry;
    void* __restrict m_pOwner;
    void* pOwningStage;
    void* TESQuestStageItem_ctor() throw();
};

struct ZeroByte
{
    uint8_t value; // +0x0
};

void TESCondition_ctor(void*);
void BGSLocalizedStringDL_ctor(void*);

void* TESQuestStageItem::TESQuestStageItem_ctor()
{
    TESCondition_ctor(this);
    this->m_pNextQuest = 0;
    BGSLocalizedStringDL_ctor((uint8_t*)this + 0x10);
    this->ucIndex = 0;
    this->m_bHasLogEntry = false;
    this->m_pOwner = 0;
    this->pOwningStage = 0;
    ZeroByte zero = {};
    (&this->m_Data)[0] = zero.value;
    return this;
}
}   // namespace f4m_1405f91b0

// @f4 0x1405f9200
// TESQuestStageItem::Load   tesqueststage.cpp:284
namespace f4m_1405f9210 {
struct Object;
struct Local10;

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x4];
	Member14_Object k14;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

unsigned int TESFile_GetTESChunk(unsigned __int64);
void TESFile_GetChunkData(unsigned __int64, void*, unsigned int);
unsigned char TESFile_NextChunk(unsigned __int64);

unsigned char TESQuestStageItem_Load(Object* apThis, unsigned __int64 auiArg1)
{
	Local10 kLocal10;
	if (!auiArg1)
	{
	return 0;
	}
	unsigned int r0 = TESFile_GetTESChunk(auiArg1);
	if ((unsigned int)r0 == 0x54445351)
	{
	TESFile_GetChunkData(auiArg1, &apThis->k14, 1);
	}
	unsigned char r2 = TESFile_NextChunk(auiArg1);
	if (!(unsigned char)r2)
	{
	return 0;
	}
	unsigned int r3 = TESFile_GetTESChunk(auiArg1);
	unsigned __int64 v0;
	v0 = r3;
	if ((unsigned int)r3 == 0x304d414e)
	{
	TESFile_GetChunkData(auiArg1, &kLocal10, 4);
	apThis->u8 = (unsigned __int64)kLocal10.u0;
	unsigned char r5 = TESFile_NextChunk(auiArg1);
	if (!(unsigned char)r5)
	{
	return 0;
	}
	v0 = r5;
	}
	return 1;
}
}   // namespace f4m_1405f9210

// @f4 0x1405f9350
// TESQuestStageItem::SetConditions   tesqueststage.cpp:320
namespace f4m_1405f9360 {
// Initializes the value.  src: reasoned name
extern "C" void TESCondition_ctor(void* aOut);

// Assigns the value.  src: reasoned name
extern "C" void TESCondition_Copy(void* aOut, const void* aIn, int aFlags);

// Releases the value.  src: reasoned name
extern "C" void TESCondition_dtor(void* aValue);

// The 8-byte value.  src: reasoned name
struct Local
{
    void* m_p0;   // 0x00
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x50];
};

// Assigns the value, defaulting it when absent.
// src: reasoned name
void TESQuestStageItem_SetConditions(Self* self, const Local* a2)
{
    if (a2 != NULL)
    {
        TESCondition_Copy(self, a2, 0);
    }
    else
    {
        Local local;
        TESCondition_ctor(&local);
        TESCondition_Copy(self, &local, 0);
        TESCondition_dtor(&local);
    }
}
}   // namespace f4m_1405f9360

// @f4 0x1405f96a0
// TESQuestStageItem::Resolve   tesqueststage.cpp:367
namespace f4m_1405f96b0 {
// src: PC_PDB_2019 0x1405f96b0

class TESObjectREFR;
class TESForm;
class TESQuest;
class TESQuestStage;
class TESQuestStageItem;
struct ConditionCheckParams;

extern "C" {
extern void* pPlayer;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern char DAT_1405f97d7[];
extern char DAT_142cbbcf0[];
}

struct BSTSmartPointerIntrusiveRefCount {};
namespace REFREventCallbacks {
class IEventCallback {
public:
    void* m_vtable;
    volatile long m_uiRefCount;
};
}

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* m_pObject;
    BSTSmartPointer() throw() : m_pObject(0) {}
    BSTSmartPointer(T* p) throw() : m_pObject(p) { if (p) _InterlockedIncrement(&p->m_uiRefCount); }
    ~BSTSmartPointer() throw() {
        T* p = m_pObject;
        if (p && !_InterlockedDecrement(&p->m_uiRefCount))
            ((void (*)(T*, int))*(void**)p->m_vtable)(p, 1);
    }
};

class TESCondition {
public:
    bool IsTrue(ConditionCheckParams& arParams) const;
    char pad[8];
};

class TESQuest {
public:
    char pad[0x14];
    void SetCompleted(bool abSet) throw();
    void SetFailed(bool abSet) throw();
    void SetCurrentJournalText(unsigned short auiText, unsigned char aucIndex) throw();
    unsigned int uiStage;   // +0x14
};

namespace TESObjectREFR_Events {
void SendQuestStage(unsigned int auiStage, unsigned short auiText, unsigned char aucIndex,
                    BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> const& arCallback) throw();
void SendQuestStageItemDone(unsigned int auiStage, unsigned short auiText, unsigned char aucIndex) throw();
}

class PlayerCharacter {
public:
    bool AddQuestStageItem(TESQuestStageItem* apItem) throw();
    void RemoveQuestTargets(TESQuest* apQuest) throw();
};

class MemoryManager {
public:
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bDebug) throw();
protected:
    static void UpdateInitState(char* pData, unsigned int* pState) throw();
    friend class TESQuestStageItem;
};

struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apForm);
    char pad[0x68];
};

namespace {
class StageItemFinishedCallback {
public:
    void* m_vtable;              // +0
    volatile long m_uiRefCount;  // +8
    char pad[4];                 // +0x0c
    unsigned int uiQuestStage;   // +0x10
    unsigned short usLogText;    // +0x14
    unsigned char ucIndex;       // +0x16
};
}

class TESQuestStageItem {
public:
    void Resolve(bool abAlwaysPass); // src: PC_PDB_2019 0x1405f96b0
    TESCondition objConditions;
    TESQuest* m_pNextQuest;
    unsigned int LogEntry;
    unsigned char m_Data;
    unsigned char ucIndex;
    bool m_bHasLogEntry;
    TESQuest* m_pOwner;
    TESQuestStage* pOwningStage;
};

void TESQuestStageItem::Resolve(bool abAlwaysPass)
{
    if (!abAlwaysPass) {
        ConditionCheckParams paramdata((TESObjectREFR*)pPlayer, 0, (const TESForm*)m_pOwner);
        if (!objConditions.IsTrue(paramdata))
            goto done;
    }

    if ((m_Data & 1) != 0 && m_pOwner) {
        m_pOwner->SetCompleted(true);
        ((PlayerCharacter*)pPlayer)->RemoveQuestTargets(m_pOwner);
    }
    if ((m_Data & 2) != 0 && m_pOwner) {
        m_pOwner->SetFailed(true);
        ((PlayerCharacter*)pPlayer)->RemoveQuestTargets(m_pOwner);
    }
    if (m_bHasLogEntry) {
        ((PlayerCharacter*)pPlayer)->AddQuestStageItem(this);
        m_pOwner->SetCurrentJournalText(*(unsigned short*)((char*)pOwningStage + 0x18), ucIndex);
    }

    if (m_pOwner && pOwningStage) {
        unsigned int stage = m_pOwner->uiStage;
        unsigned short text = *(unsigned short*)((char*)pOwningStage + 0x18);
        unsigned char index = ucIndex;

        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        StageItemFinishedCallback* raw = (StageItemFinishedCallback*)((MemoryManager*)DAT_1438cc980)->Allocate(0x18, 0, false);
        if (raw) {
            void* vt = (void*)DAT_142cbbcf0;
            long* prc = (long*)&raw->m_uiRefCount;
            *prc = 0;
            raw->uiQuestStage = stage;
            raw->usLogText = text;
            raw->ucIndex = index;
            raw->m_vtable = vt;
        }
        BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> pcallback((REFREventCallbacks::IEventCallback*)raw);
        TESObjectREFR_Events::SendQuestStage(stage, text, index, pcallback);
    } else {
done:
        if (m_pOwner && pOwningStage)
            TESObjectREFR_Events::SendQuestStageItemDone(m_pOwner->uiStage,
                *(unsigned short*)((char*)pOwningStage + 0x18), ucIndex);
    }
}
}   // namespace f4m_1405f96b0

// @f4 0x1405fa740
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>::Create   tesobjectrefr_events.h:100
namespace f4m_1405fa750 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern const void* const DAT_142cbbcf0[];

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiInitFence);
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAlignmentRequired);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

namespace REFREventCallbacks {

class IEventCallback {
public:
    const void* const* pVftable;
    volatile long uiRefCount;

    void IncRef() {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            reinterpret_cast<void (*)(IEventCallback*, unsigned int)>(const_cast<void*>(pVftable[0]))(this, 1);
        }
    }
};

struct StageItemFinishedCallback : public IEventCallback {
    uint64_t unk10;

    static void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    StageItemFinishedCallback() {
        uiRefCount = 0;
        pVftable = DAT_142cbbcf0;
    }
};

} // namespace REFREventCallbacks

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) {
        if (apPtr) {
            apPtr->IncRef();
        }
    }
    static void Release(T* apPtr) {
        if (apPtr) {
            apPtr->DecRef();
        }
    }
};

template <class T, template <class> class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apPtr = 0) : pPtr(apPtr) {
        TRefCount<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer() {
        TRefCount<T>::Release(pPtr);
    }

    BSTSmartPointer& operator=(T* apNew) {
        BSTSmartPointer spTemp(apNew);
        if (pPtr != spTemp.pPtr) {
            T* pOld = pPtr;
            pPtr = spTemp.pPtr;
            spTemp.pPtr = pOld;
        }
        return *this;
    }

    T* pPtr;
};

namespace REFREventCallbacks {

class IEventCallbackFactory {
public:
    virtual ~IEventCallbackFactory();
    virtual void Create(BSTSmartPointer<IEventCallback, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <class T>
class ConcreteEventCallbackFactory : public IEventCallbackFactory {
public:
    virtual void Create(BSTSmartPointer<IEventCallback, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x1405fa750
template <>
void ConcreteEventCallbackFactory<StageItemFinishedCallback>::Create(
    BSTSmartPointer<IEventCallback, BSTSmartPointerIntrusiveRefCount>& apNewObj) const {
    apNewObj = new StageItemFinishedCallback();
}

} // namespace REFREventCallbacks
}   // namespace f4m_1405fa750

// @f4 0x1405fa830
// `anonymous namespace'::StageItemFinishedCallback::Load   tesqueststage.cpp:72
namespace f4m_1405fa840 {
struct Object;
struct StageItemFinishedCallback;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

struct StageItemFinishedCallback
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    unsigned short m14; // +0x14
    unsigned char m16; // +0x16
};

struct StackObj40
{
    uint8_t m0;
    uint8_t m0_hi; // +0x0
    unsigned char m2; // +0x2
};

unsigned char REFREventCallbacks_IEventCallback_Load(void*, void*);
int BGSNumericIDIndex_GetNumericID(void*);

bool StageItemFinishedCallback_Load(StageItemFinishedCallback* apThis, Object* akStorage)
{
    StackObj40 tmp;
    unsigned short tmp2;
    int value3;
    unsigned char result;
    int result2;
    int result3;
    int result4;
    int result5;
    result = REFREventCallbacks_IEventCallback_Load(apThis, akStorage);
    tmp.m0 = 0x0; tmp.m0_hi = 0x0;
    tmp.m2 = 0;
    unsigned char value5;
    if (result != 0)
    {
        result2 = akStorage->vf4(3, &tmp);
        if (result2 != 0)
        {
            value3 = result2;
            goto L_46;
        }
        value5 = 1;
    }
    else
    {
        value3 = result;
        L_46: ;
        value5 = 0;
    }
    result3 = BGSNumericIDIndex_GetNumericID(&tmp);
    apThis->m10 = result3;
    if (value5 != 0)
    {
        result4 = akStorage->vf4(2, &tmp2);
        if (result4 == 0)
        {
            apThis->m14 = tmp2;
            result5 = akStorage->vf4(1, &tmp2);
            if (result5 == 0)
            {
                apThis->m16 = (*(unsigned char*)&tmp2);
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1405fa840

// @f4 0x1405fa980
// `anonymous namespace'::StageItemFinishedCallback::Save   tesqueststage.cpp:50
namespace f4m_1405fa990 {
struct SourcePacket_1405fa990 {
    uint64_t unk00;       
    uint64_t unk08;       
    uint32_t count;       
    uint16_t shortValue;  
    uint8_t byteValue;    
};

struct HeaderBuffer_1405fa990 {
    uint16_t unk00;  
    uint8_t unk02;   
};

struct WriteBuffer_1405fa990 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint8_t* current; 
};

struct StreamWriter_1405fa990 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int write(uint32_t size, void* data);

    uint64_t unk08Pad;               
    WriteBuffer_1405fa990* buffer;   
    uint8_t directWrite;             
};

union ValueLocal_1405fa990 {
    uint16_t shortValue;  
    uint8_t byteValue;    
};

extern "C" bool REFREventCallbacks_IEventCallback_Save(SourcePacket_1405fa990* source, StreamWriter_1405fa990* writer);
extern "C" void BGSNumericIDIndex_SetNumericID(HeaderBuffer_1405fa990* header, uint32_t count);
extern "C" int BSStorage_PrepareStreamBuffer(StreamWriter_1405fa990* writer, uint32_t size);

template <class T>
static inline bool writeInline_1405fa990(StreamWriter_1405fa990* writer, T& value)
{
    const uint32_t size = (uint32_t)sizeof(T);
    if (writer->directWrite && writer->buffer != 0) {
        if (BSStorage_PrepareStreamBuffer(writer, size) != 0)
            return false;
        WriteBuffer_1405fa990* buffer = writer->buffer;
        *(T*)buffer->current = value;
        buffer->current += size;
    } else {
        if (writer->write(size, &value) != 0)
            return false;
    }
    return true;
}

bool StageItemFinishedCallback_Save(SourcePacket_1405fa990* source, StreamWriter_1405fa990* writer)
{
    bool valid = REFREventCallbacks_IEventCallback_Save(source, writer);
    HeaderBuffer_1405fa990 header;
    *(uint8_t*)&header = 0;
    *(uint8_t*)((char*)&header + 1) = 0;
    *(uint8_t*)((char*)&header + 2) = 0;
    BGSNumericIDIndex_SetNumericID(&header, source->count);

    if (valid) {
        if (writer->write(3, &header) != 0)
            return false;

        ValueLocal_1405fa990 value;
        value.shortValue = source->shortValue;
        if (!writeInline_1405fa990(writer, value.shortValue))
            return false;

        value.byteValue = source->byteValue;
        if (!writeInline_1405fa990(writer, value.byteValue))
            return false;

        return true;
    }
    return false;
}
}   // namespace f4m_1405fa990

// @f4 0x1429d7530
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d7540 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429d7540

// @f4 0x1429d7560
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d7570 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d7570

// @f4 0x1429d75a0
// `dynamic initializer for '`anonymous namespace'::StageItemFinishedCallback::sCallbackTypeC''   tesqueststage.cpp:98
namespace f4m_1429d75b0 {
class BSFixedString;

extern BSFixedString DAT_1459db198;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_sCallbackTypeC();
extern int atexit_f(void (*cleanup)());

void init_sCallbackTypeC()
{
    BSFixedString_ctor(&DAT_1459db198, "QuestStage");
    atexit_f(destroy_sCallbackTypeC);
}
}   // namespace f4m_1429d75b0

// @f4 0x1429d7620
// `anonymous namespace'::`dynamic initializer for 'LogEntryS''   tesqueststage.cpp:28
namespace f4m_1429d7630 {
void destroy_LogEntryS();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LogEntryS()
{
    atexit_f(destroy_LogEntryS);
}
}   // namespace f4m_1429d7630

// @f4 0x1429d76b0
// `anonymous namespace'::`dynamic initializer for 'sQuestStageCallbackFactory''   tesqueststage.cpp:99
namespace f4m_1429d76c0 {
const char* BSFixedString_QString(void* name);
void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* factory);
int atexit_f(void (*handler)());
void destroy_sQuestStageCallbackFactory();

extern char DAT_1459db198;
extern void* sQuestStageCallbackFactory_f;
extern char DAT_1459db1a8[0x50];
extern void* DAT_1459db1f8;
extern void* DAT_142cbbd30[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void init_sQuestStageCallbackFactory()
{
    const char* name = BSFixedString_QString(&DAT_1459db198);
    sQuestStageCallbackFactory_f = DAT_142cbbd30;
    DAT_1459db1f8 = 0;
    strncpy_s(DAT_1459db1a8, 0x50, name, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(&sQuestStageCallbackFactory_f);
    atexit_f(destroy_sQuestStageCallbackFactory);
}
}   // namespace f4m_1429d76c0

// @f4 0x142b6f230
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6f240 {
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
void DestroyNiPtrArray_142b6f240() {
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
}   // namespace f4m_142b6f240

// @f4 0x142b6f2c0
// `dynamic atexit destructor for '`anonymous namespace'::StageItemFinishedCallback::sCallbackTypeC''
namespace f4m_142b6f2d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db198;
void BSFixedString_dtor(void *object);

void destroy_sCallbackTypeC() { BSFixedString_dtor(&DAT_1459db198); }
}   // namespace f4m_142b6f2d0

// @f4 0x142b6f2d0
// `anonymous namespace'::`dynamic atexit destructor for 'LogEntryS''
namespace f4m_142b6f2e0 {
struct MemoryPool;

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_1459db188;

void destroy_LogEntryS()
{
    void* object = DAT_1459db188;
    if (object != NULL)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        DAT_1459db188 = NULL;
    }
}
}   // namespace f4m_142b6f2e0

// @f4 0x142b6f330
// `anonymous namespace'::`dynamic atexit destructor for 'sQuestStageCallbackFactory''
namespace f4m_142b6f340 {
extern unsigned char DAT_142cbbd30[];
extern void* sQuestStageCallbackFactory_f;

void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);

void destroy_sQuestStageCallbackFactory()
{
    sQuestStageCallbackFactory_f = DAT_142cbbd30;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(&sQuestStageCallbackFactory_f);
    REFREventCallbacks_IEventCallbackFactory_dtor(&sQuestStageCallbackFactory_f);
}
}   // namespace f4m_142b6f340
