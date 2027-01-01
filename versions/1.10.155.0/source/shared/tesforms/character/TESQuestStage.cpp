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

// @f4 0x1405f8d60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405f8d70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405f8d70

// @f4 0x1405f8db0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405f8dc0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405f8dc0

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

// @f4 0x1405f8e80
// TESQuestStage::AddStageItem   tesqueststage.cpp:121
namespace f4m_1405f8e90 {
// The array object: the heap block and its capacity, followed by the element count.
struct PointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one pointer, growing the array first when it is full.
void TESQuestStage_AddStageItem(PointerArray* array, void* value)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != UINT32_MAX)
    {
        new (static_cast<void**>(array->storage.data) + index) void*(value);
    }
}
}   // namespace f4m_1405f8e90

// @f4 0x1405f8ee0
// TESQuestStage::GetStageItemAt   tesqueststage.cpp:128
namespace f4m_1405f8ef0 {
// An array of pointers with its count at +0x10.  src: reasoned name
struct List {
    void** items;
    char unknown008[8];
    uint32_t count;

    void* TESQuestStage_GetStageItemAt(uint32_t index) const;
};

// The item at the index, or null past the end.
void* List::TESQuestStage_GetStageItemAt(uint32_t index) const
{
    return count > index ? items[index] : 0;
}
}   // namespace f4m_1405f8ef0

// @f4 0x1405f8f00
// TESQuestStage::GetStageItem   tesqueststage.cpp:179
namespace f4m_1405f8f10 {
class TESQuestStageItem
{
public:
    void* objConditions;
    void* m_pNextQuest;
    uint32_t LogEntry;
    unsigned char m_Data;
    unsigned char ucIndex;
    bool m_bHasLogEntry;
    void* m_pOwner;
    void* pOwningStage;
};

struct StageItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TESQuestStageItem** GetData() const { return static_cast<TESQuestStageItem**>(data); }
    uint32_t FindIndex(unsigned char acIndex) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (GetData()[i]->ucIndex == acIndex)
                index = i;
        }
        return index;
    }
};

class TESQuestStage
{
public:
    TESQuestStageItem* GetStageItem(unsigned char acIndex) const;

    StageItemArray ListStageItemsA;
    uint64_t m_Data;
};

// src: PC_PDB_2019 0x1405f8f10
TESQuestStageItem* TESQuestStage::GetStageItem(unsigned char acIndex) const
{
    uint32_t index = ListStageItemsA.FindIndex(acIndex);
    return index != 0xFFFFFFFF ? ListStageItemsA.GetData()[index] : 0;
}
}   // namespace f4m_1405f8f10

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

// @f4 0x1405f9000
// TESQuestStage::InitItem   tesqueststage.cpp:188
namespace f4m_1405f9010 {
extern "C" void BSTArray_ForEach(void* self, void* arg2);

extern "C" void TESQuestStage_InitItem(void* self, void* arg2)
{
    void* args[2];
    args[0] = self;
    args[1] = arg2;
    BSTArray_ForEach(self, args);
}
}   // namespace f4m_1405f9010

// @f4 0x1405f9040
// TESQuestStage::RemoveStageItem   tesqueststage.cpp:208
namespace f4m_1405f9050 {
// Reference: saved FNV ReleaseObject/FindOrAdd wrapper. Target passes its copied node pointer parameter by reference.
struct Node;struct Object {void RemoveFirstEqual_f(Node* const&);void TESQuestStage_RemoveStageItem(Node*);};
void Object::TESQuestStage_RemoveStageItem(Node* node){RemoveFirstEqual_f(node);}
}   // namespace f4m_1405f9050

// @f4 0x1405f9060
// TESQuestStage::HasJournalEntry   tesqueststage.cpp:216
namespace f4m_1405f9070 {
// The checked object: its flag byte sits at 0x16.  src: reasoned name
struct FlaggedObject {
    uint8_t pad00[0x16];
    uint8_t flag;  // 0x16
};

// The heap-backed array of object pointers.  src: reasoned name
struct ObjectArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Tells whether any stored object has the flag set.
// src: reasoned name
bool ObjectArray_AnyFlagged(ObjectArray* self)
{
    FlaggedObject** end = NULL;
    FlaggedObject** begin = NULL;

    if (self->base.size != 0)
        begin = (FlaggedObject**)self->allocator.data;
    if (self->base.size != 0)
        end = (FlaggedObject**)self->allocator.data + self->base.size;

    for (FlaggedObject** p = begin; p != end; ++p) {
        if ((*p)->flag != 0)
            return true;
    }

    return false;
}
}   // namespace f4m_1405f9070

// @f4 0x1405f90a0
// TESQuestStage::SetDone   tesqueststage.cpp:232
namespace f4m_1405f90b0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data) + size);
    }

    bool empty() const { return size == 0; }
};

// The part of a form every form type starts with.
class TESForm
{
public:
    void* pVtable;
    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
    uint8_t cFormPad;
    uint32_t uiFormPad;
};

struct QUEST_DATA
{
    enum
    {
        kAllowRepeatedStagesBit = 3
    };

    float fQuestDelayTime;
    uint16_t usFlags;
    int8_t cPriority;
    int8_t cType;
};

class TESQuest : public TESForm
{
public:
    void SetKeepInstance(bool abKeep);

    bool QAllowRepeatedStages() const { return (static_cast<uint8_t>(data.usFlags >> QUEST_DATA::kAllowRepeatedStagesBit) & 1) != 0; }

    uint64_t uiLastVisitorIndex;
    void* pFullNameVtable;
    void* pFullName;
    BSTArray<void*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<void*> FileOffsetA;
    BSTArray<void*> pAliasesA;
    void* pAliasedLocMap[6];
    BSTArray<void*> hAliasedHandlesA;
    uint64_t AliasAccessLock;
    void* pNonDormantLocation;
    void* pQuestCompleteXPGlobal;
    void* cSWFFile;
    QUEST_DATA data;
};

// One log entry of a quest stage.
class TESQuestStageItem
{
public:
    void Resolve(bool abAllItems);

    void* pConditions;
    void* pNextQuest;
    uint32_t uiLogEntryOffset;
    uint8_t cFlags;
    uint8_t cItemIndex;
};

class BGSStoryTeller
{
public:
    void AddWaitingStageForQuest(uint32_t auiQuestID, uint32_t auiStage, uint32_t auiItem);
};

// BGSStoryTeller::pinstanceS
extern BGSStoryTeller* DAT_1458d0778;

struct QUEST_STAGE_DATA
{
    uint16_t sIndex;
    uint8_t bDone : 1;
    uint8_t bStartUpStage : 1;
    uint8_t bShutDownStage : 1;
    uint8_t bKeepInstance : 1;

    bool IsDone() const { return bDone; }
    void SetDone(bool abDone) { bDone = abDone; }
};

class TESQuestStage
{
public:
    bool SetDone(TESQuest* apQuest, bool abAllItems);

    BSTArray<TESQuestStageItem*> ListStageItemsA;
    QUEST_STAGE_DATA m_Data;
};

// src: PC_PDB_2019 0x1405f90b0
// Marks the stage done and resolves its log entries; a stage already done runs again only when the quest allows it.
bool TESQuestStage::SetDone(TESQuest* apQuest, bool abAllItems)
{
    bool bResult = false;
    if (!m_Data.IsDone() || (apQuest && apQuest->QAllowRepeatedStages()))
    {
        m_Data.SetDone(true);
        const bool bNotifyStoryTeller = m_Data.bStartUpStage || m_Data.bShutDownStage;
        if (m_Data.bKeepInstance)
        {
            apQuest->SetKeepInstance(true);
        }

        for (TESQuestStageItem* pItem : ListStageItemsA)
        {
            if (bNotifyStoryTeller)
            {
                DAT_1458d0778->AddWaitingStageForQuest(apQuest->uiFormID, m_Data.sIndex, pItem->cItemIndex);
            }
            pItem->Resolve(abAllItems);
        }
        bResult = ListStageItemsA.size ? true : false;
    }
    return bResult;
}
}   // namespace f4m_1405f90b0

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

// @f4 0x1405f92a0
// TESQuestStageItem::LoadLogEntry   tesqueststage.cpp:310
namespace f4m_1405f92b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BGSLocalizedStringDL_LoadChunk(void*);

void TESQuestStageItem_LoadLogEntry(Object* apArg1)
{
    BGSLocalizedStringDL_LoadChunk(&apArg1->m10);
}
}   // namespace f4m_1405f92b0

// @f4 0x1405f92b0
// TESQuestStageItem::InitItem   tesqueststage.cpp:332
namespace f4m_1405f92c0 {
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d1598[];
extern uint64_t TESForm_GetFormByNumericID(uint32_t);
extern uint64_t TESForm_GetFile(uint64_t, uint32_t);
extern void TESForm_AddCompileIndex(uint64_t, uint64_t);
extern void TESCondition_InitItem(void);

void TESQuestStageItem_InitItem(int64_t argument1,int64_t argument2,uint64_t argument3)
{
  uint64_t value1;
  int buffer8 [2];

  if (argument1 != 0) {
    TESCondition_InitItem();
  }
  buffer8[0] = *(int *)(argument1 + 8);
  *(int64_t *)(argument1 + 0x18) = argument2;
  *(uint64_t *)(argument1 + 0x20) = argument3;
  if ((buffer8[0] != 0) && (argument2 != 0)) {
    value1 = TESForm_GetFile((uint64_t)(argument2), (uint32_t)(0xffffffff));
    TESForm_AddCompileIndex((uint64_t)(buffer8), (uint64_t)(value1));
    value1 = TESForm_GetFormByNumericID((uint32_t)(buffer8[0]));
    value1 = (uint64_t)__RTDynamicCast((void *)(value1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436d1598), (int)(0));
    *(uint64_t *)(argument1 + 8) = value1;
  }
  return;
}
}   // namespace f4m_1405f92c0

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

// @f4 0x1405f9870
// <lambda_e2870bf5767b4efb5b3bc62b1398f450>::operator()   bgsbasealias.h:166
namespace f4m_1405f9880 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_e2870bf5_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405f9880

// @f4 0x1405f98a0
// <lambda_e2870bf5767b4efb5b3bc62b1398f450>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1405f98b0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_e2870bf5(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405f98b0

// @f4 0x1405f9920
// <lambda_aaceff5c3a17c5c7c31aa66c42fb436e>::operator()   tesqueststage.cpp:189
namespace f4m_1405f9930 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void TESQuestStageItem_InitItem(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int lambda_aaceff5c_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	TESQuestStageItem_InitItem(auiArg1, apThis->u8, apThis->u0);
	return 1;
}
}   // namespace f4m_1405f9930

// @f4 0x1405f99b0
// <lambda_fd7e2e767cd17f078928110f8c15b89f>::operator()   tesqueststage.cpp:249
namespace f4m_1405f99c0 {
extern "C" void BGSStoryTeller_AddWaitingStageForQuest(void* a, uint32_t b, uint32_t c, uint32_t d);
extern "C" void TESQuestStageItem_Resolve(void* self, uint32_t value);
extern "C" void* DAT_1458d0778;

struct Cls_1405f99c0 {
    void* ptr00;
    void* ptr08;
    uint8_t unk10;
    uint8_t unk11;
};

struct Cls_1405f99c0_arg {
    uint8_t unk00[0x15];
    uint8_t unk15;
};

extern "C" int lambda_fd7e2e76_op_call(Cls_1405f99c0* self, Cls_1405f99c0_arg* arg)
{
    if (self->unk10 != 0) {
        void* p = self->ptr00;
        uint32_t r9 = arg->unk15;
        uint32_t r8 = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
        void* p2 = self->ptr08;
        uint32_t edx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p2) + 0x14);
        BGSStoryTeller_AddWaitingStageForQuest(DAT_1458d0778, edx, r8, r9);
    }
    TESQuestStageItem_Resolve(arg, self->unk11);
    return 1;
}
}   // namespace f4m_1405f99c0

// @f4 0x1405f9a20
// <lambda_f11da5dae9b59812835748bf085abb2e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405f9a30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_f11da5da_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405f9a30

// @f4 0x1405f9aa0
// <lambda_28a45d4a76a7b4afce4d7afe6d59b60d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405f9ab0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_28a45d4a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405f9ab0

// @f4 0x1405f9b30
// <lambda_c4500a115375906c552182cec6e098b1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405f9b40 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_c4500a11_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405f9b40

// @f4 0x1405f9b80
// <lambda_c4500a115375906c552182cec6e098b1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405f9b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c4500a11(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1405f9b90

// @f4 0x1405f9c00
// <lambda_fcf00974730d86d624cf8e3a61b92b10>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405f9c10 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_fcf00974_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405f9c10

// @f4 0x1405f9c20
// <lambda_fcf00974730d86d624cf8e3a61b92b10>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405f9c30 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_fcf00974(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405f9c30

// @f4 0x1405f9c70
// ClearArray<TESQuestStageItem,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1405f9c80 {
struct Record;
struct RecordArray;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void TESCondition_dtor(Record* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSTArrayHeapAllocator_Deallocate(RecordArray* array);

struct RecordArray
{
    Record** records;
    uint32_t capacity;
    uint32_t allocationState;
    uint32_t count;

    Record** Begin()
    {
        Record** iterator;
        if (count == 0)
            iterator = 0;
        else
            iterator = records;
        return iterator;
    }

    Record** End()
    {
        Record** iterator;
        if (count == 0)
            iterator = 0;
        else
            iterator = records + count;
        return iterator;
    }

    void ClearArray_f(bool releaseStorage);
};

void RecordArray::ClearArray_f(bool releaseStorage)
{
    Record** entry = Begin();
    Record** end = End();
    for (; entry != end; ++entry)
    {
        Record* record = *entry;
        if (record)
        {
            TESCondition_dtor(record);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, record, false);
        }
    }

    if (records)
    {
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(this);
        count = 0;
    }
}
}   // namespace f4m_1405f9c80

// @f4 0x1405f9d70
// Find<TESQuestStageItem *,ArrayEqualFunctor<TESQuestStageItem *,TESQuestStageItem *>,BSTArrayHeapAllocator,TESQuestStageItem *>   bstarrayalg.h:197
namespace f4m_1405f9d80 {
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
}   // namespace f4m_1405f9d80

// @f4 0x1405f9dc0
// Find<TESQuestStageItem *,<lambda_97a20c0629a722a4673ce1df2a3b7716>,BSTArrayHeapAllocator,unsigned char>   bstarrayalg.h:197
namespace f4m_1405f9dd0 {
struct Entry
{
    uint8_t unknown000[0x15];
    uint8_t unknown015;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_2(SearchArray* object, const uint8_t* key, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (result != -1)
            break;
        Entry* entry = object->entries[index];
        if (entry->unknown015 == *key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_1405f9dd0

// @f4 0x1405f9e10
// BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<TESQuestStageItem> >   bstarray.h:676
namespace f4m_1405f9e20 {
// BSTArray_ForEach_2: destroys every item an array points to with TESCondition_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void TESCondition_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach_2(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            TESCondition_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_1405f9e20

// @f4 0x1405f9f00
// BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>::ForEach<<lambda_aaceff5c3a17c5c7c31aa66c42fb436e> >   bstarray.h:712
namespace f4m_1405f9f10 {
class TESFile;

// src: PC_PDB_2019 0x140153690
class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formID);
};

// src: RTTI
class TESQuest : public TESForm {};

class TESQuestStage;

// src: PC_PDB_2019 0x14072aae0
class TESCondition {
public:
    void InitItem(TESForm* owner);

    struct Item;
    Item* head;
};

// src: reasoned from the traversal result
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 0x1405f92c0
class TESQuestStageItem {
public:
    void InitItem(TESForm* parent, TESQuestStage* parentStage)
    {
        if (TESCondition* condition = &conditions) {
            condition->InitItem(parent);
        }
        owner = parent;
        stage = parentStage;
        uint32_t formID = target.formID;
        if (formID && parent) {
            TESForm::AddCompileIndex(formID, parent->GetFile(-1));
            target.quest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(formID));
        }
    }

    TESCondition conditions;
    union {
        uint32_t formID;
        TESQuest* quest;
    } target;
    const char* logEntry;
    TESForm* owner;
    TESQuestStage* stage;
};

// src: reasoned from the references captured during stage item initialization
struct StageItemInitializer {
    TESQuestStage* stage;
    TESForm* owner;

    BSContainer::ForEachResult operator()(TESQuestStageItem* item) const
    {
        item->InitItem(owner, stage);
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1405f9f10
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSContainer::ForEachResult BSTArray_ForEach(const StageItemInitializer& functor) const;

    // src: PC_PDB_2019 0x140026fa0
    class const_iterator {
    public:
        const_iterator() : current(nullptr) {}
        explicit const_iterator(const T* value) : current(value) {}

        const T& operator*() const { return *current; }
        bool operator!=(const const_iterator& other) const { return current != other.current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }

    private:
        const T* current;
    };

    const_iterator begin() const
    {
        if (!size) { return const_iterator(); }
        return const_iterator(static_cast<const T*>(this->data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? nullptr : static_cast<const T*>(this->data) + size);
    }
};

// src: PC_PDB_2019 0x1405f9f10
template <>
BSContainer::ForEachResult BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator>::BSTArray_ForEach(
    const StageItemInitializer& functor) const
{
    for (auto item : *this) {
        if (functor(item) == BSContainer::Stop) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1405f9f10

// @f4 0x1405fa000
// BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>::ForEach<<lambda_fd7e2e767cd17f078928110f8c15b89f> >   bstarray.h:712
namespace f4m_1405fa010 {
struct Inner18 { char pad[0x18]; unsigned short v; };
struct Inner14 { char pad[0x14]; unsigned int v; };
struct Item15 { char pad[0x15]; unsigned char b; };

struct Args {
    Inner18* a;
    Inner14* b;
    unsigned char flag;
    unsigned char arg;
};

struct Arr {
    Item15** data;
    unsigned int cap;
    unsigned int pad;
    unsigned int count;
    Item15** begin() { return count == 0 ? 0 : data; }
    Item15** end() { return count == 0 ? 0 : data + count; }
};

extern void* DAT_1458d0778;
extern void BGSStoryTeller_AddWaitingStageForQuest(void* g, unsigned int a, unsigned int b, unsigned int c);
extern void TESQuestStageItem_Resolve(Item15* item, unsigned int arg);

int BSTArray_ForEach_3(Arr* arr, Args* args)
{
    Item15** it = arr->begin();
    Item15** end = arr->end();
    for (; it != end; ++it) {
        Item15* item = *it;
        if (args->flag)
            BGSStoryTeller_AddWaitingStageForQuest(DAT_1458d0778, args->b->v, args->a->v, item->b);
        TESQuestStageItem_Resolve(item, args->arg);
    }
    return 1;
}
}   // namespace f4m_1405fa010

// @f4 0x1405fa110
// BSStorage::Read<unsigned char>   bsstorage.h:177
namespace f4m_1405fa120 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSStorage_Read(char* arg0, char* arg1)
{
    uint8_t out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*, uint32_t, uint8_t*)>(arg0))[4](arg0, 1, &out1);
    if (result2 == 0) {
        uint8_t value3 = out1;
        *reinterpret_cast<uint8_t*>(arg1) = value3;
    }
    return result2;
}
}   // namespace f4m_1405fa120

// @f4 0x1405fa140
// RemoveFirstEqual<TESQuestStageItem *,ArrayEqualFunctor<TESQuestStageItem *,TESQuestStageItem *>,BSTArrayHeapAllocator,TESQuestStageItem *>   bstarrayalg.h:409
namespace f4m_1405fa150 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_2(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1405fa150

// @f4 0x1405fa1e0
// RemoveFirstEqual<TESQuestStageItem *,BSTArrayHeapAllocator,TESQuestStageItem *>   bstarrayalg.h:417
namespace f4m_1405fa1f0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_f(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1405fa1f0

// @f4 0x1405fa280
// BSStorage::Write<unsigned char>   bsstorage.h:244
namespace f4m_1405fa290 {
// src: PDB 1.10.155
struct BSStorageDefs_StreamBuffer
{
    char pad0[0x10];
    unsigned char* pHead;
};

// src: PDB 1.10.155
struct BSStorage
{
    void** vftable;
    unsigned int refCount;
    BSStorageDefs_StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

typedef int (*WriteBytesFn)(BSStorage*, unsigned int, void*);

// src: PDB 1.10.155 -- BSStorage::PrepareStreamBuffer
extern "C" int BSStorage_PrepareStreamBuffer(BSStorage*, unsigned int);

// src: PDB 1.10.155 -- BSStorage::Write<unsigned char>
int BSStorage_Write(BSStorage* self, unsigned char akValue)
{
    if (!self->UseStreamBuffer || self->upStreamBuffer == nullptr)
        return ((WriteBytesFn)self->vftable[5])(self, 1u, &akValue);

    int result = BSStorage_PrepareStreamBuffer(self, 1u);
    if (result == 0)
    {
        BSStorageDefs_StreamBuffer* buffer = self->upStreamBuffer;
        *buffer->pHead++ = akValue;
    }
    return result;
}
}   // namespace f4m_1405fa290

// @f4 0x1405fa300
// BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>::BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405fa310 {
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
}   // namespace f4m_1405fa310

// @f4 0x1405fa330
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>   tesobjectrefr_events.h:92
namespace f4m_1405fa340 {
uint64_t REFREventCallbacks_IEventCallbackFactory_RegisterFactory(uint64_t);

extern unsigned char DAT_142cbbd30[];

uint64_t REFREventCallbacks_ConcreteEventCallbackFactory_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbbd30);
    static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>((arg1 + 8)), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x4f) + 0x1)), reinterpret_cast<const char*>(arg2), static_cast<size_t>(0x4f)));
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(arg1);
    return arg1;
}
}   // namespace f4m_1405fa340

// @f4 0x1405fa3f0
// BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>::~BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405fa400 {
struct TESQuestStageItem;  // TESQuestStageItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator>
struct TESQuestStageItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestStageItemPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405fa400

// @f4 0x1405fa440
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>::~ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>   tesobjectrefr_events.h:96
namespace f4m_1405fa450 {
extern void* DAT_142cbbd30[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor(void** apThis)
{
	*apThis = DAT_142cbbd30;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace f4m_1405fa450

// @f4 0x1405fa4b0
// BSContainer::ArrayElementDeleter<TESQuestStageItem>::operator()   bstarrayalg.h:114
namespace f4m_1405fa4c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TESCondition_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        TESCondition_dtor(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_1405fa4c0

// @f4 0x1405fa510
// `anonymous namespace'::StageItemFinishedCallback::operator()   tesqueststage.cpp:45
namespace f4m_1405fa520 {
// Finishes one quest stage item; called with the stage data the callback carries.
void TESObjectREFR_Events_SendQuestStageItemDone(uint32_t unk1, uint16_t unk2, uint8_t unk3);

// src: RTTI .?AVStageItemFinishedCallback@@; slot 1 of its vtable runs the callback. Its real name is not known yet.
class StageItemFinishedCallback {
public:
    virtual void StageItemFinishedCallback_op_call();  // vtable slot 1

    uint64_t unk08;
    uint32_t unk10;  // 10
    uint16_t unk14;  // 14
    uint8_t unk16;   // 16
};

// Passes the stored stage data on.
void StageItemFinishedCallback::StageItemFinishedCallback_op_call()
{
    TESObjectREFR_Events_SendQuestStageItemDone(unk10, unk14, unk16);
}
}   // namespace f4m_1405fa520

// @f4 0x1405fa530
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>::`scalar deleting destructor'
namespace f4m_1405fa540 {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const DAT_142cbbd30[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfStageItemFinishedCallback; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfStageItemFinishedCallback(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbbd30;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(object);
    REFREventCallbacks_IEventCallbackFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405fa540

// @f4 0x1405fa5a0
// `anonymous namespace'::StageItemFinishedCallback::`scalar deleting destructor'
namespace f4m_1405fa5b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void REFREventCallbacks_IEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* StageItemFinishedCallback_scalar_deleting_destructor(void* object, uint32_t flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405fa5b0

// @f4 0x1405fa600
// TESQuestStageItem::`scalar deleting destructor'
namespace f4m_1405fa610 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESCondition_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESQuestStageItem_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESCondition_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405fa610

// @f4 0x1405fa670
// BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405fa680 {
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
}   // namespace f4m_1405fa680

// @f4 0x1405fa6d0
// BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405fa6e0 {
struct TESQuestStageItem;  // TESQuestStageItem

// BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator>
struct TESQuestStageItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestStageItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestStageItem*));
}
}   // namespace f4m_1405fa6e0

// @f4 0x1405fa710
// BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405fa720 {
struct TESQuestStageItem;  // TESQuestStageItem

// BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator>
struct TESQuestStageItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestStageItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405fa720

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

// @f4 0x1405fa7f0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>::GetCallbackType   tesobjectrefr_events.h:104
namespace f4m_1405fa800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405fa800

// @f4 0x1405fa800
// TESQuestStageItem::GetFailQuest   tesqueststage.h:170
namespace f4m_1405fa810 {
struct Object_1405fa810
{
    uint32_t TESQuestStageItem_GetFailQuest() const;

    uint8_t unk00[0x14];
    uint8_t unkBits : 1; // 0x14
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_1405fa810::TESQuestStageItem_GetFailQuest() const
{
    return flag;
}
}   // namespace f4m_1405fa810

// @f4 0x1405fa810
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>::GetNext   tesobjectrefr_events.h:108
namespace f4m_1405fa820 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetNext(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1405fa820

// @f4 0x1405fa820
// `anonymous namespace'::StageItemFinishedCallback::GetType   tesqueststage.cpp:69
namespace f4m_1405fa830 {
extern void* DAT_1459db198;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459db198.
void* StageItemFinishedCallback_GetType()
{
    return &DAT_1459db198;
}
}   // namespace f4m_1405fa830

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

// @f4 0x1405fa8f0
// BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1405fa900 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_1405fa900

// @f4 0x1405fa920
// BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1405fa930 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1405fa930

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

// @f4 0x1405faac0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>::SetNext   tesobjectrefr_events.h:115
namespace f4m_1405faad0 {
struct StateNode;

struct StateNodeDispatch
{
    void (*stateMethods[4])();
    void (*InheritState)(StateNode* replacement, StateNode* previous);
};

struct StateNode
{
    const StateNodeDispatch* dispatch;
};

struct StateOwner
{
    uint8_t ownerState[0x58];
    StateNode* current;

    void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(StateNode* replacement);
};

void StateOwner::REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(StateNode* replacement)
{
    StateNode* previous = current;
    if (previous)
        replacement->dispatch->InheritState(replacement, previous);
    current = replacement;
}
}   // namespace f4m_1405faad0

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

// @f4 0x1429d7570
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d7580 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d7580

// @f4 0x1429d7580
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d7590 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d7590

// @f4 0x1429d7590
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d75a0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d75a0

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

// @f4 0x1429d75d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d75e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d75e0

// @f4 0x1429d75f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d7600 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d7600

// @f4 0x1429d7610
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d7620 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d7620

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

// @f4 0x1429d7630
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d7640 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d7640

// @f4 0x1429d7650
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d7660 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d7660

// @f4 0x1429d7670
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d7680 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d7680

// @f4 0x1429d7690
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d76a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d76a0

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

// @f4 0x1429d7710
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d7720 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db214;
extern float DAT_1459db218;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db214 = fBS2HkScaleSC_f;
	DAT_1459db218 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d7720

// @f4 0x1429d7740
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d7750 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db204;
extern float DAT_1459db208;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459db204 = fHk2BSScaleSC;
	DAT_1459db208 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d7750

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

// @f4 0x142b6f290
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6f2a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b6f2a0

// @f4 0x142b6f2a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6f2b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b6f2b0

// @f4 0x142b6f2b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6f2c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6f2c0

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
