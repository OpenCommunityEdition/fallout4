#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <type_traits>
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <cstdint>
#include <atomic>
#include "BSTSmallArrayHeapAllocator_16.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSFixedString.h"
#include <emmintrin.h>

// @f4 0x14007fdc0
// BaseExtraList::SetHasExtra   extradatalist.cpp:549
namespace f4m_14007fdc0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_14007fdc0
{
    explicit ScopedMemoryContext_14007fdc0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14007fdc0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData;

struct ExtraFlags_14007fdc0
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint16_t d;
    uint8_t e;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;         // 0x00
    BSExtraData** ppTail;       // 0x08
    uint8_t* pFlags;            // 0x10

    void SetHasExtra(unsigned char acType);
};

// src: PC_PDB_2019 0x14007fdc0
void BaseExtraList::SetHasExtra(unsigned char acType)
{
    ScopedMemoryContext_14007fdc0 scope(0x5e);
    uint32_t index = acType >> 3;
    if (index < 0x1b)
    {
        if (!pFlags)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x1b, 0, false);
            ExtraFlags_14007fdc0* flags = (ExtraFlags_14007fdc0*)memory;
            pFlags = (uint8_t*)flags;
            flags->a = 0;
            flags->b = 0;
            flags->c = 0;
            flags->d = 0;
            flags->e = 0;
        }
        pFlags[index] |= (uint8_t)(1 << (acType & 7));
    }
}
}   // namespace f4m_14007fdc0

// @f4 0x14007fed0
// BaseExtraList::GetLastExtra   extradatalist.cpp:371
namespace f4m_14007fed0 {
// src: PC_PDB_2019 0x14007fed0
// One change from v3: name the TLS slots g_<address> (standards data names).

enum EXTRA_DATA_TYPE : int {};

class BSExtraData;

class BaseExtraList {
public:
	BSExtraData* pHead;
	BSExtraData** ppTail;
	unsigned char* pFlags;

protected:
	static BSExtraData* GetLastExtra(const BaseExtraList* apList, EXTRA_DATA_TYPE aeType);
	static void CheckDirty();
};

extern __declspec(thread) const BaseExtraList* g_146a8c018;
extern __declspec(thread) BSExtraData* g_146a8c020[0xd6];

BSExtraData* BaseExtraList::GetLastExtra(const BaseExtraList* apList, EXTRA_DATA_TYPE aeType)
{
	BSExtraData* pretval = 0;
	if (apList == g_146a8c018) {
		CheckDirty();
		if ((unsigned int)aeType <= 0xd5) {
			pretval = g_146a8c020[aeType];
		}
	}
	return pretval;
}
}   // namespace f4m_14007fed0

// @f4 0x14007ff40
// BaseExtraList::SetLastExtra   extradatalist.cpp:396
namespace f4m_14007ff40 {
struct ExtraDataList;

struct ExtraData
{
    void* vtable;
    ExtraData* next;
    uint16_t flags;
    uint8_t type;
};

const size_t extraTypeCount = 214;
extern __declspec(thread) ExtraDataList* BaseExtraList_pLastExtraList;
extern __declspec(thread) ExtraData* BaseExtraList_ppLastExtraData[extraTypeCount];

void BaseExtraList_SetLastExtra(ExtraDataList* list, ExtraData* record)
{
    if (!list)
        return;

    if (record)
    {
        if (list != BaseExtraList_pLastExtraList)
        {
            memset(BaseExtraList_ppLastExtraData, 0, sizeof(BaseExtraList_ppLastExtraData));
            BaseExtraList_pLastExtraList = list;
        }
        BaseExtraList_ppLastExtraData[record->type] = record;
    }
}
}   // namespace f4m_14007ff40

// @f4 0x140080040
// BaseExtraList::ClearLastExtraAll   extradatalist.cpp:325
namespace f4m_140080040 {
struct CachedForm;
extern int32_t BaseExtraList_iDirty;
extern __declspec(thread) int32_t BaseExtraList_iThreadDirty;
extern __declspec(thread) CachedForm* BaseExtraList_pLastExtraList;
extern __declspec(thread) unsigned char BaseExtraList_ppLastExtraData[0x6b0];

void BaseExtraList_ClearLastExtraAll(CachedForm* form)
{
    ++BaseExtraList_iDirty;
    ++BaseExtraList_iThreadDirty;
    CachedForm*& cachedForm = BaseExtraList_pLastExtraList;
    if (form == cachedForm)
    {
        memset(BaseExtraList_ppLastExtraData, 0, sizeof(BaseExtraList_ppLastExtraData));
        cachedForm = 0;
    }
}
}   // namespace f4m_140080040

// @f4 0x1400800a0
// BaseExtraList::CheckDirty   extradatalist.cpp:338
namespace f4m_1400800a0 {
typedef unsigned int code_t(...);


extern __declspec(thread) uint32_t BaseExtraList_iThreadDirty;
extern __declspec(thread) int64_t BaseExtraList_pLastExtraList;
extern __declspec(thread) unsigned int BaseExtraList_ppLastExtraData;
extern uint32_t BaseExtraList_iDirty;

void BaseExtraList_CheckDirty(void)
{
  int i2;
  
  i2 = (uint32_t)(BaseExtraList_iDirty);
  if (BaseExtraList_iThreadDirty != BaseExtraList_iDirty) {
    BaseExtraList_pLastExtraList = 0;
    memset((void *)((int64_t)&BaseExtraList_ppLastExtraData),0,1712);
    BaseExtraList_iThreadDirty = i2;
  }
  return;
}
}   // namespace f4m_1400800a0

// @f4 0x140080410
// BaseExtraList::AddExtra   extradatalist.cpp:605
namespace f4m_140080410 {
struct ExtraData
{
    const void* vtable;
    ExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct ExtraDataRecords
{
    ExtraData* head;
    ExtraData** tail;
    uint8_t* presenceBits;
};

void BaseExtraList_SetHasExtra(ExtraDataRecords* records, uint8_t type);

ExtraData* BaseExtraList_AddExtra(ExtraDataRecords* records, ExtraData* record)
{
    ExtraData* first = records->head;
    if (first)
    {
        const uint32_t type = record->type;
        switch (type)
        {
        case 0x0b:
        case 0x0d:
        case 0x2b:
            record->next = first;
            records->head = record;
            BaseExtraList_SetHasExtra(records, record->type);
            return record;
        }
    }

    *records->tail = record;
    records->tail = &record->next;
    record->next = 0;
    BaseExtraList_SetHasExtra(records, record->type);
    return record;
}
}   // namespace f4m_140080410

// @f4 0x1400804c0
// BaseExtraList::RemoveExtra   extradatalist.cpp:697
namespace f4m_1400804c0 {




// The list of extra data of an object, with one bit per kind that is present.
class BaseExtraList {
public:
    // One bit for every kind of extra data.
    struct PresenceBitfield {
        bool HasType(unsigned int auiType) const
        {
            const unsigned int uiIndex = auiType >> 3;
            if (uiIndex >= 0x1B) {
                return false;
            }
            return (m_aucBits[uiIndex] & (1 << (auiType % 8))) != 0;
        }

        unsigned char m_aucBits[0x1B];
    };

    bool HasType(unsigned char acType) const
    {
        return m_pPresence ? m_pPresence->HasType(acType) : false;
    }

    bool RemoveExtra(unsigned char acType);
    BSExtraData* UnlinkExtra(unsigned char acType);

    BSExtraData* m_pHead;
    BSExtraData** m_ppTail;
    PresenceBitfield* m_pPresence;
};

// src: PC_PDB_2019 0x1400804c0
bool BaseExtraList::RemoveExtra(unsigned char acType)
{
    bool bRemoved = false;
    if (HasType(acType)) {
        delete UnlinkExtra(acType);
        bRemoved = true;
    }
    return bRemoved;
}
}   // namespace f4m_1400804c0

// @f4 0x140080530
// BaseExtraList::UnlinkExtra   extradatalist.cpp:648
namespace f4m_140080530 {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct ExtraRecord
{
    void* vtable;
    ExtraRecord* next;
    uint16_t flags;
    uint8_t type;
};

struct ExtraData
{
    ExtraRecord* head;
    ExtraRecord** tailLink;
    uint8_t* presence;

    void ClearType(uint8_t type)
    {
        uint8_t* group = presence;
        if (group)
        {
            uint32_t byteIndex = type >> 3;
            if (byteIndex < 27)
            {
                group += byteIndex;
                *group &= static_cast<uint8_t>(~(1 << (type & 7)));
            }
        }
    }

    ExtraRecord* BaseExtraList_UnlinkExtra(uint8_t type);
};

ExtraRecord* ExtraData::BaseExtraList_UnlinkExtra(uint8_t type)
{
    AllocationContext context;
    context.Enter(0x5e);
    ExtraRecord* removed = 0;
    ExtraRecord** link = &head;
    for (ExtraRecord* record = *link; record && !removed; record = *link)
    {
        if (record->type == type)
        {
            if (&record->next == tailLink)
            {
                tailLink = link;
            }
            *link = record->next;
            removed = record;
            record->next = 0;
            ClearType(type);
        }
        else
        {
            link = &record->next;
        }
    }
    context.Leave();
    return removed;
}
}   // namespace f4m_140080530

// @f4 0x140080600
// BaseExtraList::MoveExtraToList   extradatalist.cpp:723
namespace f4m_140080600 {
extern "C" {
void BaseExtraList_UnlinkExtra(void* owner, uint32_t type);
void BaseExtraList_SetHasExtra(void* list, uint32_t type);
}

// src: reasoned name
void InsertNodeByType(void* owner, uint8_t* node, void** list)
{
    if (node) {
        if (list) {
            BaseExtraList_UnlinkExtra(owner, node[0x12]);

            void* head = list[0];
            if (head) {
                const uint32_t type = node[0x12];
                if (((type - 0x0B) & 0xFFFFFFDDu) == 0 && type != 0x2D) {
                    *reinterpret_cast<void**>(node + 8) = head;
                    list[0] = node;
                    BaseExtraList_SetHasExtra(list, node[0x12]);
                    return;
                }
            }

            *static_cast<void**>(list[1]) = node;
            void** next = reinterpret_cast<void**>(node + 8);
            list[1] = next;
            *next = 0;
            BaseExtraList_SetHasExtra(list, node[0x12]);
        }
    }
}
}   // namespace f4m_140080600

// @f4 0x140080680
// BaseExtraList::GetExtraData   extradatalist.cpp:739
namespace f4m_140080680 {
struct ExtraListNode {
    virtual ~ExtraListNode() {}
    ExtraListNode* next;
    uint16_t unk10;
    uint8_t type;
};

struct ExtraListHolder {
    ExtraListNode* head;
    char pad08[8];
    uint8_t* bits;
};

ExtraListNode* BaseExtraList_GetExtraData(ExtraListHolder* self, uint8_t type)
{
    uint8_t* bits = self->bits;
    ExtraListNode* found = nullptr;
    uint8_t wanted = type;
    ExtraListHolder* holder = self;
    if (!bits) return found;
    uint32_t idx = type;
    uint32_t byte = idx >> 3;
    if (byte >= 0x1b) return found;
    bool present = (bits[byte] & (1u << (idx & 7))) != 0;
    bool* p = &present;
    if (!*p) return found;
    ExtraListNode* node = holder->head;
    for (; node; node = node->next) {
        if (found) break;
        if (node->type == wanted) found = node;
    }
    return found;
}
}   // namespace f4m_140080680

// @f4 0x1400806e0
// BaseExtraList::ItemsInList   extradatalist.cpp:492
namespace f4m_1400806e0 {
struct ListNode {
    char pad08[8];
    ListNode* next;
};

struct ListHolder {
    ListNode* head;
};

uint32_t BaseExtraList_ItemsInList(ListHolder* self)
{
    ListNode* p = self->head;
    uint32_t n = 0;
    while (p) {
        p = p->next;
        n++;
    }
    return n;
}
}   // namespace f4m_1400806e0

// @f4 0x140080750
// ExtraDataList::ExtraDataList   extradatalist.cpp:780
namespace f4m_140080750 {
class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

class BaseExtraList
{
public:
    BaseExtraList() throw() : m_head(0), m_tail(&m_head), m_presence(0) {}

    void* m_head;           // 0x00
    void** m_tail;          // 0x08
    void* m_presence;       // 0x10
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraDataList() throw();

    BaseExtraList ExtraData;        // 0x08
    BSReadWriteLock ExtraRWLock;    // 0x20
};

// src: PC_PDB_2019 0x140080750
ExtraDataList::ExtraDataList() throw()
{
}
}   // namespace f4m_140080750

// @f4 0x140080790
// ExtraDataList::~ExtraDataList   extradatalist.cpp:786
namespace f4m_140080790 {
struct List_140080790;
struct Record_140080790
{
    unsigned __int64 field00;
    List_140080790* first;
};
extern void BaseExtraList_RemoveAll(void* list, bool destroyElements);

// src: reasoned - clears the embedded list while destroying its elements.
void ClearEmbeddedList(Record_140080790* record)
{
    BaseExtraList_RemoveAll(&record->first, true);
}
}   // namespace f4m_140080790

// @f4 0x1400807b0
// ExtraDataList::IsCopyableExtra   extradatalist.cpp:2277
namespace f4m_1400807b0 {
uint8_t ExtraDataList_IsCopyableExtra(int64_t argument1)



{

  uint8_t value1;

  

  value1 = 1;

  if (argument1 != 0) {

    switch(*(uint8_t *)(argument1 + 0x12)) {

    case 1:

    case 2:

    case 4:

    case 0xb:

    case 0xe:

    case 0xf:

    case 0x10:

    case 0x11:

    case 0x15:

    case 0x16:

    case 0x17:

    case 0x29:

    case 0x33:

    case 0x37:

    case 0x3f:

    case 0x4a:

    case 0x51:

    case 0x53:

    case 0x54:

    case 0x8a:

    case 0xa2:

    case 0xa7:

    case 0xad:

    case 0xae:

    case 0xbd:

    case 0xc3:

    case 0xc5:

    case 0xc6:

    case 0xd4:

      value1 = 0;

    }

  }

  return value1;

}
}   // namespace f4m_1400807b0

// @f4 0x1400824e0
// ExtraDataList::ShouldClearFor   extradatalist.cpp:2417
namespace f4m_1400824e0 {
enum EXTRA_DATA_TYPE
{
    EXTRA_DATA_TYPE_FIRST = 0
};

class ExtraDataList
{
public:
    enum CLEAR_FOR
    {
        CLEAR_FOR_FIRST = 0
    };

    // src: PC_PDB_2019 0x1400824e0
    static bool ShouldClearFor(EXTRA_DATA_TYPE aeType, CLEAR_FOR aeFor);
};

// src: PC_PDB_2019 0x1400824e0
bool ExtraDataList::ShouldClearFor(EXTRA_DATA_TYPE aeType, CLEAR_FOR aeFor)
{
    bool result = false;
    switch (aeType) {
    case 11:
    case 12:
    case 14:
    case 33:
    case 34:
    case 35:
    case 37:
    case 39:
    case 40:
    case 46:
    case 53:
    case 62:
    case 72:
    case 136:
    case 140:
    case 142:
    case 150:
    case 153:
    case 155:
    case 159:
    case 160:
    case 186:
    case 201:
        break;
    case 28:
    case 47:
    case 61:
    case 70:
    case 73:
    case 149:
        result = aeFor != 0;
        break;
    case 145:
        result = aeFor != 1;
        break;
    default:
        result = true;
        break;
    }
    return result;
}
}   // namespace f4m_1400824e0

// @f4 0x140085bb0
// ExtraDataList::SetAnimationGraphManager   extradatalist.cpp:6423
namespace f4m_140085bb0 {
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);

static inline void* HeapAllocate(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};


class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type);
    void ExtraDataList_AddExtra(BSExtraData* data) throw();
};

void ExtraAnimGraphManager_SetAnimationGraphManager(BSExtraData* data, void* source);
BSExtraData* ExtraAnimGraphManager_ctor(void* memory, void* source);

BSExtraData* ExtraDataList_SetAnimationGraphManager(ExtraDataList* list, void* source)
{
    ContextSave context(0x5e);
    BSExtraData* data = list->GetByType(0x10);
    if (data) {
        ExtraAnimGraphManager_SetAnimationGraphManager(data, source);
    } else {
        void* block = HeapAllocate(0x28);
        if (block)
            data = ExtraAnimGraphManager_ctor(block, source);
        else
            data = 0;
        list->ExtraDataList_AddExtra(data);
    }
    context.Restore();
    return data;
}
}   // namespace f4m_140085bb0

// @f4 0x140085c90
// ExtraDataList::AddScriptedAnimDependentRefr   extradatalist.cpp:6440
namespace f4m_140085c90 {
// src: PC_PDB_2019 0x140085c90 (Shared/ExtraData/ExtraDataList.cpp)
// ExtraDataList::AddScriptedAnimDependentRefr: in the extra-data memory context, finds or adds the
// ExtraScriptedAnimDependence entry and records the reference's handle in it.

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

extern char DAT_1438cc980;            // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its init fence

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned) throw();

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

class BSUntypedPointerHandleBase {};
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle : public BSUntypedPointerHandleBase {};

// src: PC_PDB_2019 (BSPointerHandle, reduced)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();
};

// src: PC_PDB_2019 (ExtraScriptedAnimDependence, extra data type 0xAF, 0x30 bytes)
class ExtraScriptedAnimDependence : public BSExtraData
{
public:
    ExtraScriptedAnimDependence() throw();
    void AddScriptedDependentManager(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) throw();

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void*) {}

    BSTArrayHeapAllocator kDependentRefsAllocator;   // 18 (BSTArray<BSPointerHandle<TESObjectREFR>>)
    BSTArrayBase kDependentRefs;                     // 28
};

class ExtraDataList;
// ExtraDataList::GetByType (its symbol spells BSExtraData as a struct, unlike AddExtra's)
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, uint8_t aeType) throw();

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();

    void AddScriptedAnimDependentRefr(TESObjectREFR& arRefr);
};

void ExtraDataList::AddScriptedAnimDependentRefr(TESObjectREFR& arRefr)
{
    MemoryContextScope kScope(0x5e);
    ExtraScriptedAnimDependence* pExtra = static_cast<ExtraScriptedAnimDependence*>(ExtraDataList_GetExtraData(this, 0xaf));
    if (!pExtra)
    {
        pExtra = new ExtraScriptedAnimDependence();
        AddExtra(pExtra);
    }
    if (pExtra)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr = arRefr.GetHandle();
        pExtra->AddScriptedDependentManager(hRefr);
    }
}
}   // namespace f4m_140085c90

// @f4 0x140085e90
// ExtraDataList::AddCulledBone   extradatalist.cpp:6481
namespace f4m_140085e90 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140085e90
{
    explicit ScopedMemoryContext_140085e90(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140085e90() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};


class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

struct Param_140085e90;

BSExtraData* ExtraCulledBone_ctor(void* memory, void* a, Param_140085e90* b) throw();
void ExtraCulledBone_AddCulledBone(BSExtraData* extra, void* a, Param_140085e90* b) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList_AddCulledBone(ExtraDataList* list, void* a, Param_140085e90* b)
{
    ScopedMemoryContext_140085e90 scope(0x5e);
    BSExtraData* extra = list->GetByType(0xc1);
    if (extra)
    {
        ExtraCulledBone_AddCulledBone(extra, a, b);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
        extra = memory ? ExtraCulledBone_ctor(memory, a, b) : 0;
        ExtraDataList_AddExtra(list, extra);
    }
}
}   // namespace f4m_140085e90

// @f4 0x140085f70
// ExtraDataList::RemoveCulledBone   extradatalist.cpp:6498
namespace f4m_140085f70 {
extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext
{
    uint32_t value;
};

class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite();
    void UnlockWrite();

    uint32_t owningThread;
    uint32_t lockCount;
};

struct WriteLockScope
{
    BSReadWriteLock* lock;

    void Unlock()
    {
        if (lock)
            lock->UnlockWrite();
    }
};

class TypeEntry
{
public:
    virtual void* Destroy(uint32_t flags);
};

struct ItemList
{
    void ExtraCulledBone_RemoveCulledBone(void* item);

    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t count;
};

struct TypeMap
{
    TypeEntry* BaseExtraList_UnlinkExtra(uint8_t type);
};

struct ItemRegistry
{
    ItemList* ExtraDataList_GetExtraData(uint8_t type);
    void ExtraDataList_RemoveCulledBone(void* item);

    const void* const* vtable;
    TypeMap map;
    uint64_t unk10;
    uint64_t unk18;
    BSReadWriteLock lock;
};

void ItemRegistry::ExtraDataList_RemoveCulledBone(void* item)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x5e;
    ItemList* list = ExtraDataList_GetExtraData(0xc1);
    if (list)
    {
        list->ExtraCulledBone_RemoveCulledBone(item);
        if (list->count == 0)
        {
            WriteLockScope scope = { &lock };
            scope.lock->BSReadWriteLock_LockForWrite();
            TypeEntry* removed = map.BaseExtraList_UnlinkExtra(list->type);
            if (removed)
                removed->Destroy(1);
            scope.Unlock();
        }
    }
    etMemContextS = saved.value;
}
}   // namespace f4m_140085f70

// @f4 0x140086040
// ExtraDataList::RemoveCulledBonesForParent   extradatalist.cpp:6514
namespace f4m_140086040 {
typedef uint64_t vfunc_t(...);

class BSExtraData;
class BSFixedString;
class BSReadWriteLock;
class BaseExtraList;
class ExtraCulledBone;
class ExtraDataList;
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
class BaseExtraList {
public:
    BSExtraData * UnlinkExtra(unsigned char);
};
class ExtraCulledBone {
public:
    void RemoveCulledBonesForParent(BSFixedString const &);
};
class ExtraDataList {
public:
    bool HasExtra(unsigned char) const;
    BSExtraData * GetExtraData(unsigned char) const;
    void RemoveCulledBonesForParent(BSFixedString const & arParentBoneC);
};

// src: PC_PDB_2019 0x140086040
void ExtraDataList::RemoveCulledBonesForParent(BSFixedString const & arParentBoneC)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arParentBoneC;
    struct { uint8_t *v; } w_this_00;
    bool v1;
    uint8_t *v2;

    v1 = ((ExtraDataList *)(self))->HasExtra(0xc1);
    if (((v1) && (v2 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData(0xc1))), v2 != (uint8_t *)0x0)) && (((ExtraCulledBone *)((uint8_t *)v2))->RemoveCulledBonesForParent(*(BSFixedString const *)(a1)), *(int *)(v2 + 0x28) == 0)) {
        w_this_00.v = (uint8_t *)(self + 0x20);
        ((BSReadWriteLock *)(w_this_00.v))->LockForWrite();
        v2 = ((uint8_t *)(((BaseExtraList *)((uint8_t *)(self + 8)))->UnlinkExtra((uint8_t)v2[0x12])));
        if (v2 != (uint8_t *)0x0) {
            ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)v2))(v2,1);
        }
        if (w_this_00.v != (uint8_t *)0x0) {
            ((BSReadWriteLock *)(w_this_00.v))->UnlockWrite();
        }
    }
    return;
}
}   // namespace f4m_140086040

// @f4 0x1400861c0
// ExtraDataList::SetLight   extradatalist.cpp:6550
namespace f4m_1400861c0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1400861c0
{
    explicit ScopedMemoryContext_1400861c0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1400861c0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData;
struct REFR_LIGHT;

struct ExtraLight
{
    char header[0x18];
    char LightData[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    ExtraLight* SetLight(const REFR_LIGHT& arLightData);
};

ExtraLight* ExtraLight_ctor(void* memory, const REFR_LIGHT* light) throw();
void REFR_LIGHT_op_assign(void* dest, const REFR_LIGHT* src) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraLight* extra) throw();

// src: PC_PDB_2019 0x1400861c0
ExtraLight* ExtraDataList::SetLight(const REFR_LIGHT& arLightData)
{
    ScopedMemoryContext_1400861c0 scope(0x5e);
    ExtraLight* extra = (ExtraLight*)GetByType(0x29);
    if (extra)
    {
        REFR_LIGHT_op_assign(extra->LightData, &arLightData);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
        extra = memory ? ExtraLight_ctor(memory, &arLightData) : 0;
        ExtraDataList_AddExtra(this, extra);
    }
    return extra;
}
}   // namespace f4m_1400861c0

// @f4 0x140086890
// ExtraDataList::SetOwnershipFormID   extradatalist.cpp:6699
namespace f4m_140086890 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140086890
{
    explicit ScopedMemoryContext_140086890(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140086890() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};
class BSExtraData
{
public:
    BSExtraData(uint8_t t) throw() : pNext(0), flags(0), type(t) {}
    virtual ~BSExtraData() throw();
    BSExtraData* pNext;
    uint16_t flags;
    uint8_t type;
};
// ownership payload of ExtraOwnership (neutral stand-in name)
struct OwnershipData
{
    OwnershipData() throw() : pOwner(0), uiOwner(0), bNoCrime(false) {}

    void* pOwner;       // 0x18
    uint32_t uiOwner;   // 0x20
    bool bNoCrime;      // 0x24
};
class ExtraOwnership : public BSExtraData
{
public:
    ExtraOwnership() throw() : BSExtraData(0x21) {}
    virtual ~ExtraOwnership() throw();
    void SetOwnerFormID(uint32_t auiOwner) throw();
    OwnershipData d;
};
class ExtraDataList
{
public:
    void SetOwnershipFormID(uint32_t auiOwner, bool abNoCrime);
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    bool RemoveExtra(uint8_t type) throw();
};

// src: PC_PDB_2019 0x140086890
void ExtraDataList::SetOwnershipFormID(uint32_t auiOwner, bool abNoCrime)
{
    ScopedMemoryContext_140086890 scope(0x5e);
    if (auiOwner)
    {
        ExtraOwnership* extra = (ExtraOwnership*)GetExtraData(0x21);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
            extra = memory ? new (memory) ExtraOwnership() : 0;
            AddExtra(extra);
        }
        extra->SetOwnerFormID(auiOwner);
        extra->d.bNoCrime = abNoCrime;
    }
    else
    {
        RemoveExtra(0x21);
    }
}
}   // namespace f4m_140086890

// @f4 0x1400869a0
// ExtraDataList::SetOwnedNoCrime   extradatalist.cpp:6721
namespace f4m_1400869a0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t k);

struct S { char pad[0x24]; uint8_t f24; };

void ExtraDataList_SetOwnedNoCrime(void* unused, uint8_t a)
{
    uint8_t v = a;
    void* p = ExtraDataList_GetExtraData(unused, 0x21);
    if (p)
        ((S*)p)->f24 = v;
}
}   // namespace f4m_1400869a0

// @f4 0x1400869d0
// ExtraDataList::SetGlobal   extradatalist.cpp:6747
namespace f4m_1400869d0 {
struct MemoryManager;
class TESGlobal;

// Extra-data record of type 0x22 holding a TESGlobal pointer.
struct ExtraGlobal
{
    void* vtable;
    ExtraGlobal* next;
    uint8_t type;
    uint32_t flags;
    TESGlobal* global;
};

class ExtraDataList
{
public:
    void SetGlobal(TESGlobal* apGlobal);
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraGlobal* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraGlobal* extra);
ExtraGlobal* ExtraGlobal_ctor(void* memory, TESGlobal* global);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Saves and restores the thread's active allocation context.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x1400869d0
void ExtraDataList::SetGlobal(TESGlobal* apGlobal)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (apGlobal)
    {
        ExtraGlobal* extra = ExtraDataList_GetExtraData(this, 0x22);
        if (extra)
        {
            extra->global = apGlobal;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraGlobal));
            ExtraDataList_AddExtra(this, memory ? ExtraGlobal_ctor(memory, apGlobal) : 0);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra(this, 0x22);
    }
    scope.Leave();
}
}   // namespace f4m_1400869d0

// @f4 0x140086ab0
// ExtraDataList::SetRank   extradatalist.cpp:6763
namespace f4m_140086ab0 {
struct MemoryManager;
struct ExtraDataList;

// An extra-data record of type 0x23 that carries one 32-bit value.
struct ExtraValue
{
    void* vtable;
    ExtraValue* next;
    uint8_t type;
    uint32_t flags;
    int32_t value;
};

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

ExtraValue* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraValue* extra);
ExtraValue* ExtraRank_ctor(void* memory, int32_t value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Stores the value in the list's type-0x23 record, creating the record when it is missing; -1 removes it.
// The thread's allocation context is switched for the duration of the call.
void ExtraDataList_SetRank(ExtraDataList* list, int32_t value)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (value != -1)
    {
        ExtraValue* extra = ExtraDataList_GetExtraData(list, 0x23);
        if (extra)
        {
            extra->value = value;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraValue));
            ExtraDataList_AddExtra(list, memory ? ExtraRank_ctor(memory, value) : 0);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra(list, 0x23);
    }
    scope.Leave();
}
}   // namespace f4m_140086ab0

// @f4 0x140087160
// ExtraDataList::SetCurrentCharge   extradatalist.cpp:6838
namespace f4m_140087160 {
struct MemoryManager;
struct ExtraDataList;

struct ExtraCharge
{
    void* pVtable;
    ExtraCharge* pNext;
    uint8_t ucType;
    uint32_t uiFlags;
    float fCharge;
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraCharge* ExtraDataList_GetExtraData(ExtraDataList* apList, uint8_t aucType);
ExtraCharge* ExtraDataList_AddExtra(ExtraDataList* apList, ExtraCharge* apExtra);
ExtraCharge* ExtraCharge_ctor(void* apMemory, float afCharge);
void MemoryManager_UpdateInitState(MemoryManager* apManager, int32_t* apState);
void* MemoryManager_Allocate(MemoryManager* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* AllocateExtra(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, auiSize, 0, false);
}

struct AllocationContextScope
{
    int32_t iPrevious;

    void Enter(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }

    void Leave()
    {
        etMemContextS = iPrevious;
    }
};

// src: PC_PDB_2019 0x140087160
struct ExtraDataList
{
    void SetCurrentCharge(float afCharge);
};

void ExtraDataList::SetCurrentCharge(float afCharge)
{
    AllocationContextScope kScope;
    kScope.Enter(0x5e);
    ExtraCharge* pExtra = ExtraDataList_GetExtraData(this, 0x28);
    if (pExtra)
    {
        pExtra->fCharge = afCharge;
    }
    else
    {
        void* pMemory = AllocateExtra(sizeof(ExtraCharge));
        ExtraDataList_AddExtra(this, pMemory ? ExtraCharge_ctor(pMemory, afCharge) : 0);
    }
    kScope.Leave();
}
}   // namespace f4m_140087160

// @f4 0x140087510
// ExtraDataList::SetSound   extradatalist.cpp:7021
namespace f4m_140087510 {
struct TagEntry_14008d350;

extern __declspec(thread) int32_t etMemContextS;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// The pair stored with the entry; the first word is -1 when there is nothing to keep.
struct Pair_140087510 {
    uint32_t first;
    uint32_t second;
};

// The 0x20-byte entry kept for the tag: its pair sits at 0x18.
struct TagEntry_140087510 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Pair_140087510 pair;
};

TagEntry_140087510* ExtraSound_ctor(void* memory, Pair_140087510 pair);
void ExtraDataList_AddExtra(void*,TagEntry_14008d350*);
void ExtraDataList_RemoveExtra(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_140087510 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetSound(void* owner, const Pair_140087510* pair)
{
    AllocationContext_140087510 scope;
    scope.Enter(0x5e);
    if (pair->first != 0xffffffff) {
        TagEntry_140087510* entry = (TagEntry_140087510*)ExtraDataList_GetExtraData(owner, (char)0x4e);
        if (entry) {
            entry->pair = *pair;
        } else {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
            TagEntry_140087510* created = memory ? ExtraSound_ctor(memory, *pair) : 0;
            ExtraDataList_AddExtra(owner, (TagEntry_14008d350*)created);
        }
    } else {
        ExtraDataList_RemoveExtra(owner, (char)0x4e);
    }
    scope.Leave();
}
}   // namespace f4m_140087510

// @f4 0x140087810
// ExtraDataList::SetCreatureMovementSound   extradatalist.cpp:6985
namespace f4m_140087810 {
struct MemoryManager;
struct ExtraDataList;

struct SoundHandle
{
    uint32_t id;
    uint16_t state;
};

struct ExtraDataHeader
{
    void* dispatch;
    ExtraDataHeader* next;
    uint16_t linkFlags;
    uint8_t type;
};

struct ExtraCreatureMovementSound : ExtraDataHeader
{
    SoundHandle sound;
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraCreatureMovementSound* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraCreatureMovementSound* extra);
ExtraCreatureMovementSound* ExtraCreatureMovementSound_ctor(void* memory, SoundHandle sound);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint32_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void ExtraDataList_SetCreatureMovementSound(ExtraDataList* list, const SoundHandle& sound)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    const uint8_t type = 0x86;
    if (sound.id != uint32_t(-1))
    {
        ExtraCreatureMovementSound* extra = ExtraDataList_GetExtraData(list, type);
        if (extra)
        {
            extra->sound = sound;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraCreatureMovementSound));
            ExtraDataList_AddExtra(list, memory ? ExtraCreatureMovementSound_ctor(memory, sound) : 0);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra(list, type);
    }
    scope.Leave();
}
}   // namespace f4m_140087810

// @f4 0x1400878f0
// ExtraDataList::SetActivateLoopSound   extradatalist.cpp:7003
namespace f4m_1400878f0 {
struct TagEntry_14008d350;

extern __declspec(thread) int32_t etMemContextS;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// The pair stored with the entry; the first word is -1 when there is nothing to keep.
struct Pair_1400878f0 {
    uint32_t first;
    uint32_t second;
};

// The 0x20-byte entry kept for the tag: its pair sits at 0x18.
struct TagEntry_1400878f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Pair_1400878f0 pair;
};

TagEntry_1400878f0* ExtraActivateLoopSound_ctor(void* memory, Pair_1400878f0 pair);
void ExtraDataList_AddExtra(void*,TagEntry_14008d350*);
void ExtraDataList_RemoveExtra(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_1400878f0 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetActivateLoopSound(void* owner, const Pair_1400878f0* pair)
{
    AllocationContext_1400878f0 scope;
    scope.Enter(0x5e);
    if (pair->first != 0xffffffff) {
        TagEntry_1400878f0* entry = (TagEntry_1400878f0*)ExtraDataList_GetExtraData(owner, (char)0x83);
        if (entry) {
            entry->pair = *pair;
        } else {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
            TagEntry_1400878f0* created = memory ? ExtraActivateLoopSound_ctor(memory, *pair) : 0;
            ExtraDataList_AddExtra(owner, (TagEntry_14008d350*)created);
        }
    } else {
        ExtraDataList_RemoveExtra(owner, (char)0x83);
    }
    scope.Leave();
}
}   // namespace f4m_1400878f0

// @f4 0x1400879d0
// ExtraDataList::SetSeedIndex   extradatalist.cpp:7076
namespace f4m_1400879d0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1400879d0
{
    explicit ScopedMemoryContext_1400879d0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1400879d0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData
{
    char pad00[0x18];
    uint8_t value;          // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

BSExtraData* ExtraSeed_ctor(void* memory, uint8_t value) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type) throw();

void ExtraDataList_SetSeedIndex(ExtraDataList* list, uint8_t value)
{
    ScopedMemoryContext_1400879d0 scope(0x5e);
    if (value != 0xff)
    {
        BSExtraData* extra = list->GetByType(0x30);
        if (extra)
        {
            extra->value = value;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? ExtraSeed_ctor(memory, value) : 0;
            ExtraDataList_AddExtra(list, extra);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra(list, 0x30);
    }
}
}   // namespace f4m_1400879d0

// @f4 0x140087cd0
// ExtraDataList::SetOriginalReferenceHandle   extradatalist.cpp:7845
namespace f4m_140087cd0 {
struct MemoryManager;
struct ExtraDataList;

struct ReferenceHandle
{
    uint32_t value;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual bool Differs(const BSExtraData* other) const;
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;

    BSExtraData(uint8_t recordType) : next(0), flags(0), type(recordType) {}
};

class ExtraReferenceHandles : public BSExtraData
{
public:
    virtual ~ExtraReferenceHandles();
    virtual bool Differs(const BSExtraData* other) const;

    union
    {
        uint64_t bothHandles;
        struct
        {
            ReferenceHandle handle;
            ReferenceHandle auxiliaryHandle;
        };
    };

    ExtraReferenceHandles() : BSExtraData(0x1c), bothHandles(0) {}
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

bool CheckOKtoStoreHandle_f(ReferenceHandle* handle);
ExtraReferenceHandles* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraReferenceHandles* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint32_t size, uint32_t alignment, bool aligned);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

inline void* AllocateExtra(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

void ExtraDataList_SetOriginalReferenceHandle(ExtraDataList* list, const ReferenceHandle& handle)
{
    ReferenceHandle candidate = handle;
    if (CheckOKtoStoreHandle_f(&candidate))
    {
        AllocationContext context;
        context.Enter(0x5e);

        ExtraReferenceHandles* extra = ExtraDataList_GetExtraData(list, 0x1c);
        if (!extra && handle.value)
        {
            void* memory = AllocateExtra(sizeof(ExtraReferenceHandles));
            extra = memory ? new (memory) ExtraReferenceHandles : 0;
            ExtraDataList_AddExtra(list, extra);
        }
        if (extra)
            extra->handle = handle;

        context.Leave();
    }
}
}   // namespace f4m_140087cd0

// @f4 0x140087dd0
// ExtraDataList::SetContainerReferenceHandle   extradatalist.cpp:7866
namespace f4m_140087dd0 {
class TESObjectREFR;

template <uint32_t Bits, uint32_t GenBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;

    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class BSExtraData
{
public:
    BSExtraData(uint8_t aType) : next(0), flags(0), type(aType) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class ExtraReferenceHandles : public BSExtraData
{
public:
    uint32_t refHandle;
    uint32_t containerHandle;

    ExtraReferenceHandles() : BSExtraData(0x1c), refHandle(0), containerHandle(0) {}
};

class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* extra);
    void SetContainerReferenceHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContRef);
};

extern __declspec(thread) int32_t etMemContextS;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

bool CheckOKtoStoreHandle_f(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle);
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

// src: PC_PDB_2019 0x140087dd0
void ExtraDataList::SetContainerReferenceHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContRef)
{
    if (!CheckOKtoStoreHandle_f(ahContRef))
    {
        return;
    }

    AllocationContextScope scope;
    scope.Enter(0x5e);

    ExtraReferenceHandles* extra = static_cast<ExtraReferenceHandles*>(ExtraDataList_GetExtraData(this, 0x1c));
    if (!extra && ahContRef.handle != 0)
    {
        void* memory = AllocateExtra(sizeof(ExtraReferenceHandles));
        extra = memory ? new (memory) ExtraReferenceHandles() : 0;
        AddExtra(extra);
    }

    if (extra)
    {
        extra->containerHandle = ahContRef.handle;
    }

    scope.Leave();
}
}   // namespace f4m_140087dd0

// @f4 0x140088060
// ExtraDataList::SetPackageExtraTarget   extradatalist.cpp:7942
namespace f4m_140088060 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t x);
void ExtraDataList_SetPackageExtraTarget(void* a, int* b)
{
    void* r = ExtraDataList_GetExtraData(a, 0x19);
    if (r) *(int*)((char*)r + 0x24) = *b;
}
}   // namespace f4m_140088060

// @f4 0x140088090
// ExtraDataList::SetPackageExtraIndex   extradatalist.cpp:7951
namespace f4m_140088090 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t x);
void ExtraDataList_SetPackageExtraIndex(void* a, uint32_t v)
{
    uint32_t t = v;
    void* r = ExtraDataList_GetExtraData(a, 0x19);
    if (r) *(uint32_t*)((char*)r + 0x20) = t;
}
}   // namespace f4m_140088090

// @f4 0x140088300
// ExtraDataList::SetLevelItemExtra   extradatalist.cpp:8145
namespace f4m_140088300 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool alignedBlock) throw();

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSExtraData;
class ExtraLeveledItem;
class ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();
ExtraLeveledItem* ExtraLeveledItem_ctor(ExtraLeveledItem* extra, uint32_t levItemFormID) throw();

class BSExtraData
{
public:
    void*        vtable;    // 00
    BSExtraData* next;      // 08
    uint16_t     flags;     // 10
    uint8_t      type;      // 12
};

// src: RTTI (ExtraLeveledItem, extra data type 0x2E).
class ExtraLeveledItem : public BSExtraData
{
public:
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    uint32_t levItemFormID;  // 18
};

class ExtraDataList
{
public:
    void SetLeveledItem(uint32_t levItemFormID);
};

// Reasoned name: updates or adds the ExtraLeveledItem entry of the list.
void ExtraDataList::SetLeveledItem(uint32_t levItemFormID)
{
    MemoryContextScope scope(0x5e);
    ExtraLeveledItem* extra = (ExtraLeveledItem*)ExtraDataList_GetExtraData(this, 0x2e);
    if (!extra)
    {
        ExtraLeveledItem* memory = (ExtraLeveledItem*)ExtraLeveledItem::operator new(sizeof(ExtraLeveledItem));
        ExtraDataList_AddExtra(this, memory ? ExtraLeveledItem_ctor(memory, levItemFormID) : 0);
    }
    else
        extra->levItemFormID = levItemFormID;
}
}   // namespace f4m_140088300

// @f4 0x1400883d0
// ExtraDataList::SetPersistentCell   extradatalist.cpp:8184
namespace f4m_1400883d0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct BSExtraData {
    void* vtable;
    BSExtraData* next;
    uint8_t type;
    void* owner;       // +0x18
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type);
};

class ExtraOwner_FUN_1400b8ef0 : public BSExtraData {
public:
    ExtraOwner_FUN_1400b8ef0(void* owner) throw();
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
};
extern void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
extern void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type);

void ExtraDataList_SetPersistentCell(ExtraDataList* list, void* owner)
{
    ContextSave context(0x5e);
    if (owner) {
        BSExtraData* existing = list->GetByType(0xb);
        if (!existing) {
            ExtraOwner_FUN_1400b8ef0* created = new ExtraOwner_FUN_1400b8ef0(owner);
            ExtraDataList_AddExtra(list, created);
        } else {
            existing->owner = owner;
        }
    } else {
        ExtraDataList_RemoveExtra(list, 0xb);
    }
    context.Restore();
}
}   // namespace f4m_1400883d0

// @f4 0x140088830
// ExtraDataList::SetRagDollDataFromCopy   extradatalist.cpp:8262
namespace f4m_140088830 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern "C" unsigned tls_index;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void ExtraDataList_AddExtra(void* aList, void* aExtra);
// ExtraDataList::RemoveExtra  // src: PDB 1.10.155
extern void ExtraDataList_RemoveExtra(void* aList, unsigned char aType);
// ExtraRagDollData::ExtraRagDollData  // src: PDB 1.10.155
extern void* ExtraRagDollData_ctor(void* aMemory);
// RagDollData::RagDollData  // src: PDB 1.10.155
extern void* RagDollData_ctor(void* aMemory);
// RagDollData::Copy  // src: PDB 1.10.155
extern void RagDollData_Copy(void* aThis, void* apRagData);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

struct ExtraRagDollData
{
    char pad[0x18];
    void* pRagDollData; // src: PDB 1.10.155
};

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// ExtraDataList_SetRagDollDataFromCopy - ExtraDataList::SetRagDollDataFromCopy  // src: PC_PDB_2019 0x140088830
void ExtraDataList_SetRagDollDataFromCopy(void* aList, void* apRagData)
{
    Marker marker;

    if (apRagData != nullptr)
    {
        void* found = ExtraDataList_GetExtraData(aList, 0x14);
        ExtraRagDollData* extra;
        if (found == nullptr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
            void* ragData = nullptr;
            if (memory)
                extra = (ExtraRagDollData*)ExtraRagDollData_ctor(memory);
            else
                extra = nullptr;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* ragMemory = MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
            if (ragMemory)
                ragData = RagDollData_ctor(ragMemory);
            extra->pRagDollData = ragData;
            ExtraDataList_AddExtra(aList, extra);
        }
        else
        {
            extra = (ExtraRagDollData*)found;
        }
        RagDollData_Copy(extra->pRagDollData, apRagData);
        etMemContextS = marker.saved;
    }
    else
    {
        ExtraDataList_RemoveExtra(aList, 0x14);
        etMemContextS = marker.saved;
    }
}
}   // namespace f4m_140088830

// @f4 0x140088a50
// ExtraDataList::GetPackageExtraDoneOnce   extradatalist.cpp:8003
namespace f4m_140088a50 {
uint64_t ExtraDataList_GetExtraData(uint64_t, uint8_t);

uint64_t ExtraDataList_GetPackageExtraDoneOnce(uint64_t arg1)
{
    const uint64_t callResult1 = ExtraDataList_GetExtraData(arg1, 0x19);
    if (!(callResult1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x2a);
        return static_cast<uint64_t>(static_cast<uint32_t>(value2));
    }
    return callResult1;
}
}   // namespace f4m_140088a50

// @f4 0x140088a80
// ExtraDataList::SetPackageExtraActionComplete   extradatalist.cpp:7987
namespace f4m_140088a80 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void ExtraDataList_SetPackageExtraActionComplete(void* self, uint8_t value)
{
    uint8_t v = value;
    void* p = ExtraDataList_GetExtraData(self, 0x19);
    if (p)
        *(uint8_t*)((char*)p + 0x28) = v;
}
}   // namespace f4m_140088a80

// @f4 0x140088ab0
// ExtraDataList::SetDistantDataNormal   extradatalist.cpp:8405
namespace f4m_140088ab0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140088ab0
{
    explicit ScopedMemoryContext_140088ab0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140088ab0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BSExtraData
{
public:
    virtual ~BSExtraData() throw();
    BSExtraData* pNext;
    uint16_t flags;
    uint8_t type;
};

class ExtraDistantData : public BSExtraData
{
public:
    ExtraDistantData() throw();
    NiPoint3 vNormal;       // 0x18
};

class ExtraDataList
{
public:
    void SetDistantDataNormal(const NiPoint3& aNormal);
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
};

// src: PC_PDB_2019 0x140088ab0
void ExtraDataList::SetDistantDataNormal(const NiPoint3& aNormal)
{
    ScopedMemoryContext_140088ab0 scope(0x5e);
    ExtraDistantData* extra = (ExtraDistantData*)GetExtraData(0x13);
    if (!extra)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
        extra = memory ? new (memory) ExtraDistantData() : 0;
        AddExtra(extra);
    }
    extra->vNormal.x = aNormal.x;
    extra->vNormal.y = aNormal.y;
    extra->vNormal.z = aNormal.z;
}
}   // namespace f4m_140088ab0

// @f4 0x140088b90
// ExtraDataList::UpdateDistantData   extradatalist.cpp:8422
namespace f4m_140088b90 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned tls_index;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void ExtraDataList_AddExtra(void* aList, void* aExtra);
// ExtraDataList::RemoveExtra  // src: PDB 1.10.155
extern void ExtraDataList_RemoveExtra(void* aList, unsigned char aType);
// ExtraDistantData::ExtraDistantData  // src: PDB 1.10.155
extern void* ExtraDistantData_ctor(void* aMemory);
// ExtraDistantData::UpdateFromLand  // src: PDB 1.10.155
extern void ExtraDistantData_UpdateFromLand(void* aExtra, void* apLand, const void* aCoord);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// ExtraDataList_UpdateDistantData - ExtraDataList::UpdateDistantData  // src: PDB 1.10.155
void ExtraDataList_UpdateDistantData(void* aList, void* apLand, const void* aCoord)
{
    Marker marker;

    if (apLand != nullptr)
    {
        void* extra = ExtraDataList_GetExtraData(aList, 0x13);
        if (extra == nullptr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, false);
            if (memory)
                extra = ExtraDistantData_ctor(memory);
            else
                extra = nullptr;
            ExtraDataList_AddExtra(aList, extra);
        }
        ExtraDistantData_UpdateFromLand(extra, apLand, aCoord);
    }
    else
    {
        ExtraDataList_RemoveExtra(aList, 0x13);
    }

    etMemContextS = marker.saved;
}
}   // namespace f4m_140088b90

// @f4 0x140088d60
// ExtraDataList::SetOutfitItemExtra   extradatalist.cpp:8169
namespace f4m_140088d60 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140088d60
{
    explicit ScopedMemoryContext_140088d60(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140088d60() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData
{
    char pad00[0x18];
    uint32_t value;         // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

class ExtraOutfitItem : public BSExtraData
{
public:
    ExtraOutfitItem(uint32_t item) throw();
};

struct Source_140088d60
{
    char pad00[0x14];
    uint32_t item;          // 0x14
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList_SetOutfitItemExtra(ExtraDataList* list, Source_140088d60* source)
{
    ScopedMemoryContext_140088d60 scope(0x5e);
    BSExtraData* extra = list->GetByType(0x8e);
    if (!extra)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraOutfitItem(source->item) : 0;
        ExtraDataList_AddExtra(list, extra);
    }
    else
    {
        extra->value = source->item;
    }
}
}   // namespace f4m_140088d60

// @f4 0x140089110
// ExtraDataList::HasFollower   extradatalist.cpp:11540
namespace f4m_140089110 {
class Actor;

template <int Bits, int Shift>
class BSUntypedPointerHandle
{
public:
	uint32_t iBits;	// 00
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

// src: F4SE
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	volatile int32_t threadID;	// 00
	volatile int32_t lockValue;	// 04
};

// Takes the read lock and keeps its address for the matching unlock.  src: reasoned
struct ReadLockScope
{
	explicit ReadLockScope(BSReadWriteLock* pLock_) : pLock(pLock_) { pLock->LockForRead(); }

	BSReadWriteLock* pLock;
};

class BSIntrusiveRefCounted
{
public:
	uint32_t refCount;	// 00
	uint32_t pad04;		// 04
};

// One entry of an extra data block's handle array: 8 bytes, the handle in the low half.
struct ExtraFollowerHandle
{
	uint32_t iBits;	// 00
	uint32_t pad04;	// 04
};

class BSExtraData
{
public:
	char pad00[0x18];
};

// The extra data block that holds the follower handles of an extra data list.
class ExtraFollower : public BSExtraData
{
public:
	ExtraFollowerHandle* pHandles;	// 18
	uint32_t uiCapacity;		// 20
	uint32_t pad24;			// 24
	uint32_t uiCount;		// 28
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
	char pad08[0x18];			// the extra data chain
	mutable BSReadWriteLock ExtraRWLock;	// 20

	BSExtraData* GetExtraData(uint8_t ucType) const;
	bool HasFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > const& ahActor) const;
};

// src: PC_PDB_2019 0x140089110
bool ExtraDataList::HasFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > const& ahActor) const
{
	bool bHasFollower;

	ReadLockScope scope(&ExtraRWLock);

	ExtraFollower* pFollowers = static_cast<ExtraFollower*>(GetExtraData(0x1D));
	if (pFollowers != nullptr)
	{
		uint32_t uiCount = pFollowers->uiCount;
		uint32_t uiIndex = (uint32_t)-1;
		for (uint32_t i = 0; i < uiCount; ++i)
		{
			if (uiIndex != (uint32_t)-1)
				break;
			if (pFollowers->pHandles[i].iBits == ahActor.iBits)
				uiIndex = i;
		}
		if (uiIndex != (uint32_t)-1)
			bHasFollower = true;
		else
			bHasFollower = false;
	}
	else
	{
		bHasFollower = false;
	}

	if (scope.pLock != nullptr)
		scope.pLock->UnlockRead();

	return bHasFollower;
}
}   // namespace f4m_140089110

// @f4 0x1400891b0
// ExtraDataList::GetFollowerExtra   extradatalist.cpp:11569
namespace f4m_1400891b0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFollower and the locked ExtraDataList lookup.
BSExtraData* GetFollowerExtraData(const ExtraDataList* list)
{
    const unsigned char followerType = 0x1d;
    return ExtraDataList_GetExtraData(list, followerType);
}
}   // namespace f4m_1400891b0

// @f4 0x1400891c0
// ExtraDataList::RemoveFollowerExtra   extradatalist.cpp:11575
namespace f4m_1400891c0 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFollower type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveFollowerExtraData(ExtraDataList* list)
{
    const unsigned char followerType = 0x1d;
    return ExtraDataList_RemoveExtra(list, followerType);
}
}   // namespace f4m_1400891c0

// @f4 0x1400891d0
// ExtraDataList::RemoveFollower   extradatalist.cpp:11550
namespace f4m_1400891d0 {
// src: PC_PDB_2019 0x1400891d0

extern __declspec(thread) uint32_t etMemContextS;

class BSIntrusiveRefCounted {
public:
    uint32_t refCount;
};

struct BSReadWriteLock {
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t threadID;
    uint32_t lockCount;
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

struct BSExtraData {
    virtual ~BSExtraData() throw();
    BSExtraData* next;    // +0x08
    uint16_t flags;       // +0x10
    uint8_t type;         // +0x12
    uint8_t pad13[5];     // +0x13
};

class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType) throw();
    BSExtraData* pData;   // +0x08
    char pad[0x10];       // +0x10
};

template <unsigned BITS, unsigned SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t value;
    BSUntypedPointerHandle() throw() : value(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) throw() : value(o.value) {}
};

template <class T, class H>
class BSPointerHandle {
public:
    H handle;
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& o) throw() : handle(o.handle) {}
};

class Actor;

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetByType(uint8_t aeType) throw();
    void RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) throw();

    BaseExtraList ExtraData;      // +0x08
    BSReadWriteLock ExtraRWLock;  // +0x20
};

struct AutoAllocContext {
    uint32_t prev;
    explicit AutoAllocContext(uint32_t ctx) : prev(etMemContextS) { etMemContextS = ctx; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

void ExtraDataList::RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) throw()
{
    AutoAllocContext ctx(0x5e);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(ExtraRWLock);

    BSExtraData* extra = GetByType(0x1d);
    if (extra) {
        uint32_t found = 0xffffffff;
        uint32_t i = 0;
        uint32_t count = *(uint32_t*)((char*)extra + 0x28);
        if (count != 0) do {
            if (found != 0xffffffff) break;
            if (*(uint32_t*)(*(char**)((char*)extra + 0x18) + (size_t)i * 8) == ahActor.handle.value) found = i;
            ++i;
        } while (i < count);
        if (found != 0xffffffff) {
            uint32_t remaining = count - found - 1;
            uint32_t toMove = remaining < 1 ? remaining : 1;
            BSTArrayBase* array = (BSTArrayBase*)((char*)extra + 0x28);
            array->MoveItems(*(void**)((char*)extra + 0x18), found, count - toMove, toMove, 8);
            --*(uint32_t*)((char*)extra + 0x28);
        }
    }
}
}   // namespace f4m_1400891d0

// @f4 0x1400892e0
// ExtraDataList::GetTextData   extradatalist.cpp:11381
namespace f4m_1400892e0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTextDisplayData and the locked ExtraDataList lookup.
BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list)
{
    const unsigned char textDisplayDataType = 0x99;
    return ExtraDataList_GetExtraData(list, textDisplayDataType);
}
}   // namespace f4m_1400892e0

// @f4 0x1400892f0
// ExtraDataList::UnlinkTextData   extradatalist.cpp:11388
namespace f4m_1400892f0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_UnlinkExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTextDisplayData and the list unlink operation.
BSExtraData* DetachTextDisplayData(ExtraDataList* list)
{
    const unsigned char textDisplayDataType = 0x99;
    return ExtraDataList_UnlinkExtra(list, textDisplayDataType);
}
}   // namespace f4m_1400892f0

// @f4 0x140089300
// ExtraDataList::SetTextData   extradatalist.cpp:11397
namespace f4m_140089300 {
// src: PC_PDB_2019 0x140089300
// ExtraDataList::SetTextData

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern unsigned int DAT_1458d0688;
    extern char DAT_142c4bb83[];
    void QEmptyString_2_destroy_empty();
    int atexit(void (*fn)());
    void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
    void* MemoryManager_Allocate(void* self, size_t size, unsigned int align, bool debug);
    void* ExtraDataList_GetExtraData(void* self, unsigned char type);
    void* ExtraDataList_AddExtra(void* self, void* extra);
    void* ExtraTextDisplayData_ctor(void* mem, void* msg, void* quest, unsigned int inst);
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* text) throw();
    BSFixedStringCS& operator=(const BSFixedStringCS& other) throw();
    char data[8];
};
extern "C" BSFixedStringCS DAT_1458d0680;

class TESQuest;
class BGSMessage;

struct BSIntrusiveRefCounted { unsigned int refCount; };
struct BaseExtraList { void* pData; char pad[0x10]; };
struct BSReadWriteLock { char data[0x18]; };

struct ExtraTextDisplayData {
    void* vtable;
    char pad[0x10];
    BSFixedStringCS name;   // +0x18
    void* message;          // +0x20
    void* quest;            // +0x28
    unsigned int instance;  // +0x30
};

struct ExtraDataList {
    BSIntrusiveRefCounted refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
    void SetTextData(BGSMessage* apDisplayNameText, TESQuest* apOwnerQuest, unsigned int auiOwnerInstance) throw();
};

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = etMemContextS; etMemContextS = 0x5e; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

void ExtraDataList::SetTextData(BGSMessage* apDisplayNameText, TESQuest* apOwnerQuest, unsigned int auiOwnerInstance) throw()
{
    AutoAllocContext ctx;

    void* existing = ExtraDataList_GetExtraData(this, 0x99);
    if (!existing) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, false);
        void* data = mem ? ExtraTextDisplayData_ctor(mem, apDisplayNameText, apOwnerQuest, auiOwnerInstance) : mem;
        ExtraDataList_AddExtra(this, data);
    } else {
        if (!(DAT_1458d0688 & 1)) {
            DAT_1458d0688 |= 1;
            DAT_1458d0680.BSFixedStringCS::BSFixedStringCS(DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
        ExtraTextDisplayData* p = (ExtraTextDisplayData*)existing;
        p->name = DAT_1458d0680;
        p->message = apDisplayNameText;
        p->quest = apOwnerQuest;
        p->instance = auiOwnerInstance;
    }
}
}   // namespace f4m_140089300

// @f4 0x140089440
// ExtraDataList::SetOverrideName   extradatalist.cpp:11418
namespace f4m_140089440 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct BSExtraData
{
    char pad00[0x10];
    uint16_t flags;         // 0x10
    char pad12[0x06];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

class ExtraTextDisplayData : public BSExtraData
{
public:
    ExtraTextDisplayData() throw();
};

void InitializeTextIfEmpty(void* extra, const char* text) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList_SetOverrideName(ExtraDataList* list, const char* text)
{
    if (text && *text)
    {
        BSExtraData* extra = list->GetByType(0x99);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x48, 0, false);
            extra = memory ? new (memory) ExtraTextDisplayData() : 0;
            ExtraDataList_AddExtra(list, extra);
        }
        InitializeTextIfEmpty(extra, text);
        extra->flags |= 1;
    }
}
}   // namespace f4m_140089440

// @f4 0x140089600
// ExtraDataList::GetModRank   extradatalist.cpp:11351
namespace f4m_140089600 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

uint32_t ExtraDataList_GetModRank(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0xc9);
    uint32_t result = 0xffffffff;
    if (p)
        result = *(uint32_t*)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_140089600

// @f4 0x140089630
// ExtraDataList::SetModRank   extradatalist.cpp:11362
namespace f4m_140089630 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct BSExtraData
{
    BSExtraData() throw() : next(0), pad10(0) {}
    virtual void v0();
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
};

class ExtraModRank : public BSExtraData
{
public:
    ExtraModRank() throw() : rank(0) { type = 0xc9; }
    virtual void v0();
    uint32_t rank;              // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void ExtraDataList_AddExtra(BSExtraData* node) throw();
    void ExtraDataList_RemoveExtra(uint8_t type) throw();

    void ExtraDataList_SetModRank(uint32_t value) throw();
};

void ExtraDataList::ExtraDataList_SetModRank(uint32_t value) throw()
{
    if (value == 0xffffffff)
    {
        ExtraDataList_RemoveExtra(0xc9);
        return;
    }
    ExtraModRank* extra = (ExtraModRank*)GetByType(0xc9);
    if (!extra)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraModRank() : 0;
        ExtraDataList_AddExtra(extra);
    }
    extra->rank = value;
}
}   // namespace f4m_140089630

// @f4 0x1400896f0
// ExtraDataList::SetActivateText   extradatalist.cpp:11461
namespace f4m_1400896f0 {
class BGSMessage;

// src: reasoned names for the extra-data kind and its allocation context
enum : unsigned char
{
    kActivateText = 0xC4
};

enum : unsigned int
{
    kExtraDataAllocationContext = 0x5E,
    kMemoryManagerInitialized = 2
};

// src: PC_PDB_2019 0x141b0efd0, 0x141b0f450
class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();

    static MemoryManager& GetSingleton() throw()
    {
        if (DAT_1438cce00 != kMemoryManagerInitialized)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence) throw();

private:
    static char DAT_1438cc980[];
    static unsigned int DAT_1438cce00;
};

// src: RTTI for BSExtraData and ExtraActivateText, reasoned field names
class BSExtraData
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);
    explicit BSExtraData(unsigned char type) throw() : next(nullptr), flags(0), type(type) {}
    virtual ~BSExtraData();

private:
    BSExtraData* next;
    unsigned short flags;
    unsigned char type;
};

class ExtraActivateText : public BSExtraData
{
public:
    ExtraActivateText() throw() : BSExtraData(kActivateText), text(nullptr) {}
    ~ExtraActivateText() override;

    BGSMessage* text;
};

// src: PC_PDB_2019 0x1400436a0, 0x140042fa0, 0x140043ea0
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    bool RemoveExtra(unsigned char type) throw();
    void SetActivateText(BGSMessage* apText);
};

// src: reasoned name for the active thread-local allocation context
extern __declspec(thread) unsigned int etMemContextS;

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext
{
public:
    explicit AutoMemContext(unsigned int context) throw() : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() throw() { etMemContextS = previous; }

private:
    unsigned int previous;
};

// src: PC_PDB_2019 0x1400896f0
void ExtraDataList::SetActivateText(BGSMessage* apText)
{
    AutoMemContext context(kExtraDataAllocationContext);

    if (apText)
    {
        ExtraActivateText* extra = static_cast<ExtraActivateText*>(GetExtraData(kActivateText));
        if (!extra)
        {
            extra = new ExtraActivateText;
            AddExtra(extra);
        }
        extra->text = apText;
    }
    else
    {
        RemoveExtra(kActivateText);
    }
}
}   // namespace f4m_1400896f0

// @f4 0x1400897f0
// ExtraDataList::AddLargeRefOwnerCell   extradatalist.cpp:11616
namespace f4m_1400897f0 {
class TESObjectCELL : public TESForm {};
class ExtraDataList;

struct BSExtraData
{
    BSExtraData(unsigned char aType);
    virtual ~BSExtraData();

    void* unk08;
    uint16_t unk10;
    unsigned char type;
    uint8_t unk13;
    uint32_t unk14;
};

template <class T, class Allocator>
class BSTArray
{
public:
    T* data;
    uint32_t size;
    uint32_t capacity;
};

struct ExtraLargeRefOwnerCells
{
    char pad[0x18];
    BSTArray<TESForm*, BSTArrayHeapAllocator> cells;
};

extern "C" ExtraLargeRefOwnerCells* ExtraLargeRefOwnerCells_ctor(ExtraLargeRefOwnerCells* pThis);

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 aSize, unsigned int aAlignment, bool aAligned);
protected:
    friend class ExtraDataList;
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

extern "C" BSExtraData* ExtraDataList_AddExtra(ExtraDataList* pList, BSExtraData* apData);

extern __declspec(thread) uint32_t etMemContextS;
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern BSSpinLock ExtraLargeRefOwnerCells_Lock;

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aType);

    // src: PC_PDB_2019 0x1400897f0
    void AddLargeRefOwnerCell(TESObjectCELL* apCell);
};

void ExtraDataList::AddLargeRefOwnerCell(TESObjectCELL* apCell)
{
    struct Locals { uint32_t saved; } locals;
    locals.saved = etMemContextS;
    etMemContextS = 0x5e;
    if (apCell) {
        BSExtraData* data = (BSExtraData*)GetByType(0xa5);
        if (!data) {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* fresh = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
            ExtraLargeRefOwnerCells* made = fresh ? ExtraLargeRefOwnerCells_ctor((ExtraLargeRefOwnerCells*)fresh) : 0;
            ExtraDataList_AddExtra(this, (BSExtraData*)made);
            data = (BSExtraData*)made;
        }
        TESForm* const cell = apCell;
        ExtraLargeRefOwnerCells_Lock.Lock();
        AddUnique<TESForm*, BSTArrayHeapAllocator>(((ExtraLargeRefOwnerCells*)data)->cells, cell);
        ExtraLargeRefOwnerCells_Lock.Unlock();
    }
    etMemContextS = locals.saved;
}
}   // namespace f4m_1400897f0

// @f4 0x140089d30
// ExtraDataList::ApplyKeywordOverrides   extradatalist.cpp:17050
namespace f4m_140089d30 {
class BGSKeyword;
template <class T> class BSScrapArray { public: T* pData; unsigned uCount; unsigned uCapacity; };
class BSReadWriteLock { public: void LockForRead() throw(); void UnlockRead() throw(); };
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};
class BSIntrusiveRefCounted { public: unsigned uiRefCount; };
class BSExtraData
{
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};
class ExtraKeywords : public BSExtraData { public: void ApplyOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const throw(); };
struct PresenceBitfield
{
    unsigned char bits[0x18];
    bool HasType(unsigned t) const { return (bool)((bits[t >> 3] >> (t & 7)) & 1); }
};
class BaseExtraList
{
public:
    BSExtraData* pHead;
    BSExtraData** ppTail;
    PresenceBitfield* pPresence;
    bool HasType(unsigned t) const { if (pPresence) return pPresence->HasType(t); return false; }
    BSExtraData* GetByType(unsigned t) const
    {
        BSExtraData* pFound = 0;
        if (HasType(t))
        {
            for (BSExtraData* p = pHead; p && !pFound; p = p->pNext)
                if (p->ucType == t)
                    pFound = p;
        }
        return pFound;
    }
};
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    void ExtraDataList_ApplyKeywordOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};
// src: PC_PDB_2019 0x140089d30
void ExtraDataList::ExtraDataList_ApplyKeywordOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const
{
    BSAutoReadLock lock(&ExtraRWLock);
    const ExtraKeywords* pKeywords = (const ExtraKeywords*)ExtraData.GetByType(0xC);
    if (pKeywords)
        pKeywords->ApplyOverrides(arOutKeywords);
}
}   // namespace f4m_140089d30

// @f4 0x140089f10
// ExtraDataList::GetLegendaryMod   extradatalist.cpp:17491
namespace f4m_140089f10 {
extern "C" {
void* ExtraDataList_GetExtraData(void* object, uint8_t type);
void BGSObjectInstanceExtra_ForEachModIndexData(void* collection, void* visitor);
}

// src: reasoned name from the type lookup and visitor result.
void* FindEntryInType35Collection(void* object)
{
    void* result = 0;
    void* collection = ExtraDataList_GetExtraData(object, 0x35);
    if (collection) {
        bool active = true;
        void** output = &result;
        void* state[] = { &active, &output };
        void** visitor = state;
        BGSObjectInstanceExtra_ForEachModIndexData(collection, &visitor);
    }
    return result;
}
}   // namespace f4m_140089f10

// @f4 0x14008a080
// ExtraDataList::DecTransCellCount   extradatalist.cpp:17528
namespace f4m_14008a080 {
class BSReadWriteLock {
public:
    void UnlockWrite();
};

class FUN_14008a080_Handler {
public:
    virtual void Release(uint32_t flags);
};

struct FUN_14008a080_Entry {
    char unknown0[0x12];
    uint8_t kind;
    char unknown13[5];
    uint32_t count;
};

struct FUN_14008a080_Owner {
    char unknown0[8];
    char registry[0x18];
    BSReadWriteLock lock;

    uint32_t ExtraDataList_DecTransCellCount();
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
FUN_14008a080_Entry* ExtraDataList_GetExtraData(FUN_14008a080_Owner* owner, uint8_t kind);
FUN_14008a080_Handler* BaseExtraList_UnlinkExtra(void* registry, uint32_t kind);

// Drops one count from the entry registered under kind 0x7f and, when it reaches zero, releases its handler, under the write lock.
uint32_t FUN_14008a080_Owner::ExtraDataList_DecTransCellCount()
{
    BSReadWriteLock* outer = &lock;
    BSReadWriteLock_LockForWrite(outer);
    FUN_14008a080_Entry* entry = ExtraDataList_GetExtraData(this, 0x7f);
    uint32_t remaining = 0;
    if (entry) {
        uint32_t count = entry->count;
        if (count) {
            remaining = count - 1;
            entry->count = remaining;
        }
        if (!count || remaining == 0) {
            BSReadWriteLock* inner = &lock;
            BSReadWriteLock_LockForWrite(inner);
            FUN_14008a080_Handler* handler = BaseExtraList_UnlinkExtra(registry, entry->kind);
            if (handler) {
                handler->Release(1);
            }
            if (inner) {
                inner->UnlockWrite();
            }
        }
    }
    if (outer) {
        outer->UnlockWrite();
    }
    return remaining;
}
}   // namespace f4m_14008a080

// @f4 0x14008a130
// ExtraDataList::GetTransCellCount   extradatalist.cpp:17550
namespace f4m_14008a130 {
// The object holding the lock at +0x20.  src: reasoned name
struct Object
{
    uint8_t    pad000[0x20];
    BSSpinLock lock;   // +0x20
};

// The record returned by the lookup.  src: reasoned name
struct Record
{
    uint8_t  pad000[0x18];
    uint32_t field18;   // +0x18
};

extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern "C" Record* ExtraDataList_GetExtraData(Object* self, uint8_t kind);

// Holds the lock for the length of the enclosing scope.  src: reasoned name
class LockGuard
{
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// Returns the lookup record's value under the object's lock.  src: reasoned name
uint32_t ExtraDataList_GetTransCellCount(Object* self)
{
    LockGuard guard(self->lock);

    Record* record = ExtraDataList_GetExtraData(self, 0x7f);
    uint32_t value = record != NULL ? record->field18 : 0;
    return value;
}
}   // namespace f4m_14008a130

// @f4 0x14008a180
// ExtraDataList::SetLockList   extradatalist.cpp:6730
namespace f4m_14008a180 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
struct MemoryScope {
    explicit MemoryScope(uint32_t value) throw() : saved(etMemContextS) { etMemContextS = value; }
    ~MemoryScope() throw() { etMemContextS = saved; }
    uint32_t saved;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
	void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Child_14008a180
{
	char pad[0x18];
	void* value;
};

struct Owner_14008a180;

Child_14008a180* ExtraDataList_GetExtraData(Owner_14008a180* self, uint8_t kind) throw();
Child_14008a180* ExtraLockList_ctor(void* memory, void* value) throw();
void ExtraDataList_AddExtra(Owner_14008a180* self, Child_14008a180* child) throw();
void ExtraDataList_RemoveExtra(Owner_14008a180* self, uint8_t kind) throw();

void ExtraDataList_SetLockList(Owner_14008a180* self, void* value)
{
	MemoryScope scope(0x5e);

	if (value) {
		Child_14008a180* child = ExtraDataList_GetExtraData(self, 0xa3);
		if (child) {
			child->value = value;
		} else {
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
			child = memory ? ExtraLockList_ctor(memory, value) : 0;
			ExtraDataList_AddExtra(self, child);
		}
	} else {
		ExtraDataList_RemoveExtra(self, 0xa3);
	}

}
}   // namespace f4m_14008a180

// @f4 0x14008a430
// ExtraDataList::GetInstanceData   extradatalist.cpp:17200
namespace f4m_14008a430 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* pLock) : pLock(pLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

class TBO_InstanceData;

class ExtraInstanceData : public BSExtraData
{
public:
    void* pad18;
    TBO_InstanceData* pData;
};

class BaseExtraList
{
public:
    struct PresenceBitfield
    {
        bool HasType(unsigned char ucType) const
        {
            unsigned int uiIndex = ucType >> 3;
            if (uiIndex < 0x1b)
                return (ucBits[uiIndex] & (1 << (ucType & 7))) != 0;
            return false;
        }

        unsigned char ucBits[0x1b];
    };

    BSExtraData* GetExtraData(unsigned char ucType) const
    {
        BSExtraData* pFound = 0;
        if (pPresence && pPresence->HasType(ucType))
        {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext)
            {
                if (pExtra->ucType == ucType)
                    pFound = pExtra;
            }
        }
        return pFound;
    }

    BSExtraData* pHead;
    BSExtraData** ppTail;
    PresenceBitfield* pPresence;
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;

    void* vtbl;
    BaseExtraList kExtraData;
    mutable BSReadWriteLock kExtraRWLock;
};

// src: PC_PDB_2019 0x14008a430
TBO_InstanceData* ExtraDataList::GetInstanceData() const
{
    BSAutoReadLock kLock(&kExtraRWLock);
    TBO_InstanceData* pData = 0;
    ExtraInstanceData* pExtra = static_cast<ExtraInstanceData*>(kExtraData.GetExtraData(0xba));
    if (pExtra)
        pData = pExtra->pData;
    return pData;
}
}   // namespace f4m_14008a430

// @f4 0x14008a5e0
// ExtraDataList::SetFavorite   extradatalist.cpp:14314
namespace f4m_14008a5e0 {
struct MemoryManager;

struct BSExtraData
{
    const void* vtable;
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
    uint8_t pad13;
    uint32_t pad14;
    char quickkeyIndex;
    uint8_t pad19[7];
};

class ExtraDataList
{
public:
    void SetFavorite(char acQuickkeyIndex);
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142c52288;

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
bool ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type);
BSExtraData* ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

inline BSExtraData* InitExtraFavorite(BSExtraData* extra, char quickkeyIndex)
{
    extra->next = 0;
    extra->flags = 0;
    extra->vtable = &DAT_142c52288;
    extra->type = 0x49;
    extra->quickkeyIndex = quickkeyIndex;
    return extra;
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

// src: PC_PDB_2019 0x14008a5e0
void ExtraDataList::SetFavorite(char acQuickkeyIndex)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);

    BSExtraData* extra = ExtraDataList_GetExtraData(this, 0x49);
    if (acQuickkeyIndex == -2)
    {
        ExtraDataList_RemoveExtra(this, 0x49);
    }
    else if (!extra)
    {
        BSExtraData* memory = static_cast<BSExtraData*>(AllocateExtra(sizeof(BSExtraData)));
        ExtraDataList_AddExtra(this, memory ? InitExtraFavorite(memory, acQuickkeyIndex) : 0);
    }
    else
    {
        extra->quickkeyIndex = acQuickkeyIndex;
    }

    scope.Leave();
}
}   // namespace f4m_14008a5e0

// @f4 0x14008a6d0
// ExtraDataList::IsFavorite   extradatalist.cpp:14345
namespace f4m_14008a6d0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
bool ExtraDataList_IsFavorite(void* a)
{
    uint8_t v = 0xfe;
    void* r = ExtraDataList_GetExtraData(a, 0x49);
    if (r) v = *(uint8_t*)((char*)r + 0x18);
    return v != 0xfe;
}
}   // namespace f4m_14008a6d0

// @f4 0x14008a700
// ExtraDataList::GetQuickkeyIndex   extradatalist.cpp:14333
namespace f4m_14008a700 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
uint8_t ExtraDataList_GetQuickkeyIndex(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x49);
    if (r) return *(uint8_t*)((char*)r + 0x18);
    return 0xfe;
}
}   // namespace f4m_14008a700

// @f4 0x14008a730
// ExtraDataList::ClearFavorite   extradatalist.cpp:14350
namespace f4m_14008a730 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFavorite type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveFavoriteExtraData(ExtraDataList* list)
{
    const unsigned char favoriteType = 0x49;
    return ExtraDataList_RemoveExtra(list, favoriteType);
}
}   // namespace f4m_14008a730

// @f4 0x14008a750
// ExtraDataList::SetFromAlias   extradatalist.cpp:14367
namespace f4m_14008a750 {
extern __declspec(thread) int32_t etMemContextS;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

class MemoryManager  // src: RTTI
{
public:
	void MemoryManager_UpdateInitState(int32_t* a_state);  // initialize
	void* Allocate(size_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct BSExtraData  // src: RTTI
{
public:
	BSExtraData(uint8_t a_type) : next(0), flags(0), type(a_type) {}

	virtual void Unk00();

	static void* operator new(size_t a_size)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		return DAT_1438cc980.Allocate(a_size, 0, false);
	}
	static void operator delete(void* a_memory);

	BSExtraData* next;   // 08
	uint16_t     flags;  // 10
	uint8_t      type;   // 12
};

class ExtraFromAlias : public BSExtraData  // src: RTTI
{
public:
	ExtraFromAlias() : BSExtraData(0x95), alias(0), aliasID(static_cast<uint32_t>(-1)) {}

	virtual void Unk00();

	void*    alias;    // 18
	uint32_t aliasID;  // 20
};

class ExtraDataList  // src: RTTI
{
public:
	BSExtraData* GetByType(uint8_t a_type);
	void ExtraDataList_AddExtra(BSExtraData* a_extra);  // add
	void ExtraDataList_RemoveExtra(uint8_t a_type);  // remove by type
	void ExtraDataList_SetFromAlias(void* a_alias, uint32_t a_aliasID);
};

void ExtraDataList::ExtraDataList_SetFromAlias(void* a_alias, uint32_t a_aliasID)
{
	AllocContext context(0x5E);
	if (a_alias) {
		ExtraFromAlias* extra = static_cast<ExtraFromAlias*>(GetByType(0x95));
		if (!extra) {
			extra = new ExtraFromAlias();
			ExtraDataList_AddExtra(extra);
		}
		extra->alias = a_alias;
		extra->aliasID = a_aliasID;
	} else {
		ExtraDataList_RemoveExtra(0x95);
	}
	context.Restore();
}
}   // namespace f4m_14008a750

// @f4 0x14008a850
// ExtraDataList::AddFriendHit   extradatalist.cpp:11582
namespace f4m_14008a850 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_14008a850
{
    explicit ScopedMemoryContext_14008a850(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14008a850() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData
{
    char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

class ExtraFriendHits : public BSExtraData
{
public:
    ExtraFriendHits() throw();
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();
void ExtraFriendHits_AddHit(BSExtraData* extra) throw();
void ExtraFriendHits_GetHitCount(BSExtraData* extra) throw();

void ExtraDataList_AddFriendHit(ExtraDataList* list)
{
    ScopedMemoryContext_14008a850 scope(0x5e);
    BSExtraData* extra = list->GetByType(0x44);
    if (!extra)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
        extra = memory ? new (memory) ExtraFriendHits() : 0;
        ExtraDataList_AddExtra(list, extra);
    }
    ExtraFriendHits_AddHit(extra);
    ExtraFriendHits_GetHitCount(extra);
}
}   // namespace f4m_14008a850

// @f4 0x14008a920
// ExtraDataList::GetFriendHitCount   extradatalist.cpp:11600
namespace f4m_14008a920 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
unsigned int ExtraFriendHits_GetHitCount(BSExtraData* hits);

// src: CommonLibF4 kFriendHits and the count after expired hit times are removed.
unsigned int CountRecentFriendHits(const ExtraDataList* list)
{
    const unsigned char friendHitsType = 0x44;
    BSExtraData* hits = ExtraDataList_GetExtraData(list, friendHitsType);
    return hits ? ExtraFriendHits_GetHitCount(hits) : 0;
}
}   // namespace f4m_14008a920

// @f4 0x14008a950
// ExtraDataList::RemoveFriendHitsExtra   extradatalist.cpp:11607
namespace f4m_14008a950 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFriendHits type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveFriendHitsExtraData(ExtraDataList* list)
{
    const unsigned char friendHitsType = 0x44;
    return ExtraDataList_RemoveExtra(list, friendHitsType);
}
}   // namespace f4m_14008a950

// @f4 0x14008aa90
// ExtraDataList::GetHeadTrackTargetExtra   extradatalist.cpp:6909
namespace f4m_14008aa90 {
// src: RTTI (class key)
class TESObjectREFR;

// src: modding community (Buffout 4 PDB)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of type T.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    Handle untyped;
};

// The handle that points at nothing.  src: reasoned (returned when the entry is missing)
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

// One entry of an object's extra data.  src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint8_t pad010[0x8];
};

// An extra-data entry that holds the head-tracking target handle (type 0x45).  src: reasoned (class name unknown)
class ExtraReferenceHandleEntry : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> handle;  // src: reasoned (read at +0x18)
};

// The extra data of a form or reference.  src: modding community (Buffout 4 PDB)
class ExtraDataList {
public:
    // ExtraDataList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type) const;

    BSPointerHandle<TESObjectREFR> GetHeadTrackTargetExtra() const;
};

// The head-tracking target, or the null handle.  src: modding community (Buffout 4 PDB)
BSPointerHandle<TESObjectREFR> ExtraDataList::GetHeadTrackTargetExtra() const
{
    ExtraReferenceHandleEntry* extra = static_cast<ExtraReferenceHandleEntry*>(ExtraDataList_GetExtraData(0x45));
    return extra ? BSPointerHandle<TESObjectREFR>(extra->handle) : BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_14008aa90

// @f4 0x14008aad0
// ExtraDataList::SetRefractionPropertyExtra   extradatalist.cpp:11658
namespace f4m_14008aad0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned tls_index;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void ExtraDataList_AddExtra(void* aList, void* aExtra);
// ExtraDataList::RemoveExtra  // src: PDB 1.10.155
extern void ExtraDataList_RemoveExtra(void* aList, unsigned char aType);
// ExtraRefractionProperty::ExtraRefractionProperty  // src: PDB 1.10.155
extern void* ExtraRefractionProperty_ctor(void* aMemory, float aRefractionPower);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

struct ExtraRefractionProperty
{
    char pad[0x18];
    float fRefractionPower; // src: PDB 1.10.155
};

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// ExtraDataList_SetRefractionPropertyExtra - ExtraDataList::SetRefractionPropertyExtra  // src: PDB 1.10.155
void ExtraDataList_SetRefractionPropertyExtra(void* aList, bool abFlag, float afRefractionPower)
{
    Marker marker;

    if (abFlag)
    {
        void* extra = ExtraDataList_GetExtraData(aList, 0x47);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
            if (memory)
                extra = ExtraRefractionProperty_ctor(memory, afRefractionPower);
            else
                extra = nullptr;
            ExtraDataList_AddExtra(aList, extra);
        }
        ((ExtraRefractionProperty*)extra)->fRefractionPower = afRefractionPower;
    }
    else
    {
        ExtraDataList_RemoveExtra(aList, 0x47);
    }

    etMemContextS = marker.saved;
}
}   // namespace f4m_14008aad0

// @f4 0x14008abc0
// ExtraDataList::GetRefractionPropertyExtra   extradatalist.cpp:11680
namespace f4m_14008abc0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kRefractionProperty and the locked ExtraDataList lookup.
BSExtraData* GetRefractionPropertyExtraData(const ExtraDataList* list)
{
    const unsigned char refractionPropertyType = 0x47;
    return ExtraDataList_GetExtraData(list, refractionPropertyType);
}
}   // namespace f4m_14008abc0

// @f4 0x14008acc0
// ExtraDataList::GetOriginalReference   extradatalist.cpp:6065
namespace f4m_14008acc0 {
// src: RTTI (class key)
class TESObjectREFR;

// src: modding community (Buffout 4 PDB)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of type T.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    Handle untyped;
};

// The handle that points at nothing.  src: reasoned (returned when the entry is missing)
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

// One entry of an object's extra data.  src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint8_t pad010[0x8];
};

// The extra data that records the reference an object was made from.  src: RTTI
class ExtraOriginalReference : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> originalRef;  // src: reasoned (read at +0x18)
};

// The extra data of a form or reference.  src: modding community (Buffout 4 PDB)
class ExtraDataList {
public:
    // ExtraDataList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type) const;

    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};

// The reference this object was made from, or the null handle.  src: modding community (Buffout 4 PDB)
BSPointerHandle<TESObjectREFR> ExtraDataList::GetOriginalReference() const
{
    ExtraOriginalReference* extra = static_cast<ExtraOriginalReference*>(ExtraDataList_GetExtraData(0x20));
    return extra ? BSPointerHandle<TESObjectREFR>(extra->originalRef) : BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_14008acc0

// @f4 0x14008ad00
// ExtraDataList::GetAnimationGraphManager   extradatalist.cpp:5892
namespace f4m_14008ad00 {
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

extern "C" RefCounted* ExtraDataList_GetExtraData(void* owner, unsigned char size);
extern "C" bool ExtraAnimGraphManager_QAnimationGraphManager(RefCounted* obj, RefCounted** result);

static RefCounted* AddRef(RefCounted* p)
{
    if (p)
        _InterlockedIncrement(&p->refCount);
    return p;
}

bool ExtraDataList_GetAnimationGraphManager(void* owner, RefCounted** out)
{
    RefCounted* obj = ExtraDataList_GetExtraData(owner, 0x10);
    RefCounted* local = nullptr;
    if (obj)
        ExtraAnimGraphManager_QAnimationGraphManager(obj, &local);

    RefCounted* old = *out;
    if (local != old)
    {
        *out = AddRef(local);
        if (old)
        {
            if (_InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0)
                ((void (*)(RefCounted*, int))old->vtable[0])(old, 1);
        }
    }

    bool result = (*out != nullptr);
    RefCounted* dying = local;
    if (dying)
    {
        if (_InterlockedDecrement(&dying->refCount) == 0)
            ((void (*)(RefCounted*, int))dying->vtable[0])(dying, 1);
    }
    return result;
}
}   // namespace f4m_14008ad00

// @f4 0x14008adb0
// ExtraDataList::GetStartingPosition   extradatalist.cpp:5879
namespace f4m_14008adb0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetStartingPosition(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0xe);
    if (r) return (char*)r + 0x18;
    return nullptr;
}
}   // namespace f4m_14008adb0

// @f4 0x14008ade0
// ExtraDataList::GetBiped   extradatalist.cpp:5906
namespace f4m_14008ade0 {
extern "C" {
uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t type);
void GetBiped_2_destroy_spanim();
int atexit_f(void (*callback)());
extern uint64_t spanim_f;
extern uint32_t DAT_1458d06a8;
}

// src: reasoned name from the type ID and shared fallback slot.
uint64_t* GetType17ExtraDataSlot(void* owner)
{
    uint8_t* extra = ExtraDataList_GetExtraData(owner, 0x11);
    uint32_t flags = DAT_1458d06a8;
    if (!(flags & 1)) {
        flags |= 1;
        spanim_f = 0;
        DAT_1458d06a8 = flags;
        atexit_f(GetBiped_2_destroy_spanim);
    }

    return extra ? reinterpret_cast<uint64_t*>(extra + 0x18) : &spanim_f;
}
}   // namespace f4m_14008ade0

// @f4 0x14008ae40
// ExtraDataList::GetLight   extradatalist.cpp:5916
namespace f4m_14008ae40 {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t type);
void REFR_LIGHT_op_assign(void* output, const void* value);
}

// src: reasoned name
bool TryCopyExtraDataValue(void* owner, void* output)
{
    const uint8_t* extraData = ExtraDataList_GetExtraData(owner, 0x29);
    if (extraData)
        REFR_LIGHT_op_assign(output, extraData + 0x18);

    return extraData != nullptr;
}
}   // namespace f4m_14008ae40

// @f4 0x14008ae80
// ExtraDataList::GetLock   extradatalist.cpp:5941
namespace f4m_14008ae80 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* ExtraDataList_GetLock(void* a) { R* r = (R*)ExtraDataList_GetExtraData(a, 0x2a); return r ? r->v : nullptr; }
}   // namespace f4m_14008ae80

// @f4 0x14008aeb0
// ExtraDataList::GetRadioData   extradatalist.cpp:5949
namespace f4m_14008aeb0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetRadioData(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x64); return r ? (char*)r + 0x18 : nullptr; }
}   // namespace f4m_14008aeb0

// @f4 0x14008aee0
// ExtraDataList::GetTeleport   extradatalist.cpp:5976
namespace f4m_14008aee0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* ExtraDataList_GetTeleport(void* a) { R* r = (R*)ExtraDataList_GetExtraData(a, 0x2b); return r ? r->v : nullptr; }
}   // namespace f4m_14008aee0

// @f4 0x14008af10
// ExtraDataList::GetMapMarkerData   extradatalist.cpp:6020
namespace f4m_14008af10 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* ExtraDataList_GetMapMarkerData(void* a) { R* r = (R*)ExtraDataList_GetExtraData(a, 0x2c); return r ? r->v : nullptr; }
}   // namespace f4m_14008af10

// @f4 0x14008af40
// ExtraDataList::GetOwnerNPC   extradatalist.cpp:6029
namespace f4m_14008af40 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetOwnerNPC(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x21); if (r) { void* p = *(void**)((char*)r + 0x18); if (p) { if (*(uint8_t*)((char*)p + 0x1a) == 0x2d) return p; } } return nullptr; }
}   // namespace f4m_14008af40

// @f4 0x14008af70
// ExtraDataList::GetOwnerFaction   extradatalist.cpp:6073
namespace f4m_14008af70 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetOwnerFaction(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x21); if (r) { void* p = *(void**)((char*)r + 0x18); if (p) { if (*(uint8_t*)((char*)p + 0x1a) == 0xe) return p; } } return nullptr; }
}   // namespace f4m_14008af70

// @f4 0x14008afa0
// ExtraDataList::GetOwner   extradatalist.cpp:6085
namespace f4m_14008afa0 {
class BSExtraData;
class TESNPC;

// Partial form layout. src: PC_PDB_2019 0x14008afa0
class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t aiSearchID);
    unsigned char baseAndSourceFiles[16];
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESNPC : public TESForm {};
class Actor : public TESForm {
public:
    TESNPC* GetNPC() const;
};

// Only ownership fields are accessed here; the extra-data base is opaque.
class ExtraOwnership {
public:
    unsigned char extraDataBase[24];
    TESForm* owner;
    uint32_t ownerReferenceID;

    TESForm* ResolveOwner() const
    {
        Actor* actor = 0;
        TESForm* reference = TESForm::GetFormByNumericID(ownerReferenceID);
        if (reference)
            actor = reference->cFormType == 0x41 ? static_cast<Actor*>(reference) : 0;
        if (actor)
            return actor->GetNPC();
        return owner;
    }
};

class ExtraDataList {
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    TESForm* GetOwner() const;
};

// src: PC_PDB_2019 0x14008afa0
TESForm* ExtraDataList::GetOwner() const
{
    TESForm* owner = 0;
    ExtraOwnership* ownership = reinterpret_cast<ExtraOwnership*>(GetExtraData(0x21));
    if (ownership)
        owner = ownership->ResolveOwner();
    return owner;
}
}   // namespace f4m_14008afa0

// @f4 0x14008b090
// ExtraDataList::GetOwnerAsRef   extradatalist.cpp:6137
namespace f4m_14008b090 {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(const void* owner, uint8_t type);
void* TESForm_GetFormByNumericID(uint32_t formID);
}

// src: reasoned name
void* ResolveType41FormFromExtraData(const void* owner)
{
    void* result = 0;
    const uint8_t* extra = ExtraDataList_GetExtraData(owner, 0x21);
    if (extra) {
        const uint32_t formID = *reinterpret_cast<const uint32_t*>(extra + 0x20);
        if (formID) {
            void* form = TESForm_GetFormByNumericID(formID);
            if (form && static_cast<const uint8_t*>(form)[0x1a] == 0x41)
                result = form;
        }
    }
    return result;
}
}   // namespace f4m_14008b090

// @f4 0x14008b0d0
// ExtraDataList::HasOwnerRef   extradatalist.cpp:6158
namespace f4m_14008b0d0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
bool ExtraDataList_HasOwnerRef(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x21); return r && *(uint32_t*)((char*)r + 0x20) != 0; }
}   // namespace f4m_14008b0d0

// @f4 0x14008b100
// ExtraDataList::GetOwnedNoCrime   extradatalist.cpp:6170
namespace f4m_14008b100 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
struct R { char pad[0x18]; uint8_t v; };
bool ExtraDataList_GetOwnedNoCrime(void* a) { R* r = (R*)ExtraDataList_GetExtraData(a, 0x21); return r && *(uint8_t*)((char*)r + 0x24) != 0; }
}   // namespace f4m_14008b100

// @f4 0x14008b130
// ExtraDataList::GetLockList   extradatalist.cpp:6179
namespace f4m_14008b130 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* ExtraDataList_GetLockList(void* a) { R* r = (R*)ExtraDataList_GetExtraData(a, 0xa3); return r ? r->v : nullptr; }
}   // namespace f4m_14008b130

// @f4 0x14008b160
// ExtraDataList::GetGlobal   extradatalist.cpp:6187
namespace f4m_14008b160 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* ExtraDataList_GetGlobal(void* a) { R* r = (R*)ExtraDataList_GetExtraData(a, 0x22); return r ? r->v : nullptr; }
}   // namespace f4m_14008b160

// @f4 0x14008b190
// ExtraDataList::GetRank   extradatalist.cpp:6194
namespace f4m_14008b190 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
int32_t ExtraDataList_GetRank(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x23); if (r) return *(int32_t*)((char*)r + 0x18); else return -1; }
}   // namespace f4m_14008b190

// @f4 0x14008b1d0
// ExtraDataList::GetGhost   extradatalist.cpp:6387
namespace f4m_14008b1d0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
uint8_t ExtraDataList_GetGhost(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x1f); if (r) return *(uint8_t*)((char*)r + 0x18); else return 0; }
}   // namespace f4m_14008b1d0

// @f4 0x14008b230
// ExtraDataList::GetOutfitItem   extradatalist.cpp:6247
namespace f4m_14008b230 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kOutfitItem and the locked ExtraDataList lookup.
BSExtraData* GetOutfitItemExtraData(const ExtraDataList* list)
{
    const unsigned char outfitItemType = 0x8e;
    return ExtraDataList_GetExtraData(list, outfitItemType);
}
}   // namespace f4m_14008b230

// @f4 0x14008b240
// ExtraDataList::IsBroken   extradatalist.cpp:6201
namespace f4m_14008b240 {
extern "C" void* ExtraDataList_GetExtraData(void* self, uint8_t type);

// src: reasoned name
uint32_t HasNonpositiveType25Value(void* self)
{
    void* entry = ExtraDataList_GetExtraData(self, 0x25);
    if (entry)
        return 0.0f >= *reinterpret_cast<const float*>(static_cast<const char*>(entry) + 0x18);
    return 0;
}
}   // namespace f4m_14008b240

// @f4 0x14008b270
// ExtraDataList::IsDamaged   extradatalist.cpp:6208
namespace f4m_14008b270 {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t id);
extern float DAT_142c48d60;
}

// src: reasoned name
bool IsEntry25ValueBelowThreshold(void* owner)
{
    const uint8_t* entry = ExtraDataList_GetExtraData(owner, 0x25);
    if (entry)
        return DAT_142c48d60 > *reinterpret_cast<const float*>(entry + 0x18);
    return false;
}
}   // namespace f4m_14008b270

// @f4 0x14008b2b0
// ExtraDataList::GetHealth   extradatalist.cpp:6217
namespace f4m_14008b2b0 {
extern "C" {
void* ExtraDataList_GetInstanceData(void* owner);
uint32_t TESHealthForm_GetFormHealth(void* context, void* object);
const void* ExtraDataList_GetExtraData(void* owner, uint8_t type);
extern const float DAT_142c4b1f0;
}

// src: reasoned name
float GetScaledCount(void* owner, void* context)
{
    uint32_t count = TESHealthForm_GetFormHealth(context, ExtraDataList_GetInstanceData(owner));
    if (count != 0) {
        const void* modifier = ExtraDataList_GetExtraData(owner, 0x25);
        float value = static_cast<float>(static_cast<int64_t>(count));
        if (modifier)
            return value * *reinterpret_cast<const float*>(
                static_cast<const uint8_t*>(modifier) + 0x18);
        return value;
    }
    return DAT_142c4b1f0;
}
}   // namespace f4m_14008b2b0

// @f4 0x14008b320
// ExtraDataList::GetHealthPerc   extradatalist.cpp:6233
namespace f4m_14008b320 {
extern float DAT_142c4b1f0;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
float ExtraDataList_GetHealthPerc(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x25); if (r) return *(float*)((char*)r + 0x18); else return DAT_142c4b1f0; }
}   // namespace f4m_14008b320

// @f4 0x14008b350
// ExtraDataList::GetCount   extradatalist.cpp:6260
namespace f4m_14008b350 {
extern "C" const uint8_t* ExtraDataList_GetExtraData(const void* extraDataList, uint8_t type);

// src: reasoned name from the ExtraCount lookup and default stack count.
int32_t GetExtraDataStackCount(const void* extraDataList)
{
    const uint8_t* extraCount = ExtraDataList_GetExtraData(extraDataList, 0x24);
    if (extraCount)
        return *reinterpret_cast<const int16_t*>(extraCount + 0x18);
    return 1;
}
}   // namespace f4m_14008b350

// @f4 0x14008b380
// ExtraDataList::GetTimeLeft   extradatalist.cpp:6268
namespace f4m_14008b380 {
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float DAT_142c4b1f0; }
float ExtraDataList_GetTimeLeft(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x27);
    return p ? *(float*)((char*)p + 0x18) : DAT_142c4b1f0;
}
}   // namespace f4m_14008b380

// @f4 0x14008b3b0
// ExtraDataList::GetCurrentCharge   extradatalist.cpp:6275
namespace f4m_14008b3b0 {
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float DAT_142c4b1f0; }
float ExtraDataList_GetCurrentCharge(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x28);
    return p ? *(float*)((char*)p + 0x18) : DAT_142c4b1f0;
}
}   // namespace f4m_14008b3b0

// @f4 0x14008b3e0
// ExtraDataList::GetSoul   extradatalist.cpp:6283
namespace f4m_14008b3e0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
int ExtraDataList_GetSoul(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x9c);
    return p ? *(int8_t*)((char*)p + 0x18) : 0;
}
}   // namespace f4m_14008b3e0

// @f4 0x14008b410
// ExtraDataList::GetCached3DScale   extradatalist.cpp:6323
namespace f4m_14008b410 {
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float DAT_142c48d60; }
float ExtraDataList_GetCached3DScale(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xb0);
    return p ? *(float*)((char*)p + 0x18) : DAT_142c48d60;
}
}   // namespace f4m_14008b410

// @f4 0x14008b440
// ExtraDataList::GetCachedRefScale   extradatalist.cpp:6331
namespace f4m_14008b440 {
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float DAT_142c48d60; }
float ExtraDataList_GetCachedRefScale(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xb0);
    return p ? *(float*)((char*)p + 0x1c) : DAT_142c48d60;
}
}   // namespace f4m_14008b440

// @f4 0x14008b470
// ExtraDataList::GetScale   extradatalist.cpp:6315
namespace f4m_14008b470 {
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float DAT_142c48d60; }
float ExtraDataList_GetScale(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x2f);
    return p ? *(float*)((char*)p + 0x18) : DAT_142c48d60;
}
}   // namespace f4m_14008b470

// @f4 0x14008b4a0
// ExtraDataList::GetSound   extradatalist.cpp:6340
namespace f4m_14008b4a0 {
struct Handle_14008b4a0
{
    uint32_t id;
    uint8_t flags0;             // 0x04
    uint8_t flags1;             // 0x05
};

struct BSExtraData
{
    char pad00[0x18];
};

struct ExtraHandle_14008b4a0 : public BSExtraData
{
    Handle_14008b4a0 handle;    // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

bool ExtraDataList_GetSound(ExtraDataList* list, Handle_14008b4a0* out)
{
    BSExtraData* extra = list->GetByType(0x4e);
    if (extra)
        *out = static_cast<ExtraHandle_14008b4a0*>(extra)->handle;
    else
    {
        out->id = 0xffffffff;
        out->flags0 = 0;
        out->flags1 = 0;
    }
    return extra != 0;
}
}   // namespace f4m_14008b4a0

// @f4 0x14008b4f0
// ExtraDataList::GetCreatureAwakeSound   extradatalist.cpp:6353
namespace f4m_14008b4f0 {
// Stand-in for the record looked up by tag: only the five dwords copied out matter here.
struct TaggedRecord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    int32_t unk18;
    int32_t unk1C;
    int32_t unk20;
    int32_t unk24;
    int32_t unk28;
};

// Stand-in for the small result block the caller receives.
struct RecordSummary
{
    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    int32_t unk0C;
    int32_t unk10;
};

TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// Copies the five values of the record tagged 'y' into out; true when such a record exists.
bool ExtraDataList_GetCreatureAwakeSound(void* owner, RecordSummary* out)
{
    TaggedRecord* record = ExtraDataList_GetExtraData(owner, 'y');
    if (record)
    {
        out->unk00 = record->unk18;
        out->unk04 = record->unk1C;
        out->unk08 = record->unk20;
        out->unk0C = record->unk24;
        out->unk10 = record->unk28;
    }
    return record != 0;
}
}   // namespace f4m_14008b4f0

// @f4 0x14008b540
// ExtraDataList::GetCreatureMovementSound   extradatalist.cpp:6363
namespace f4m_14008b540 {
// The value produced by a lookup: a 32-bit id followed by a 16-bit qualifier.
// A failed lookup is reported with the id set to -1 and the qualifier cleared.
struct RecordHandle {
    uint32_t id;
    uint8_t qualifierLow;
    uint8_t qualifierHigh;
    uint16_t reserved;
};

extern "C" void* ExtraDataList_GetExtraData(void* arg, char code);

// ResolveRecordHandle: src: reasoned name (looks up a record by code and copies its stored handle).
void ResolveRecordHandle(void* arg, RecordHandle* out) {
    void* record = ExtraDataList_GetExtraData(arg, (char)0x86);
    if (record) {
        *out = *(const RecordHandle*)((const char*)record + 0x18);
        return;
    }
    out->id = 0xffffffffu;
    out->qualifierLow = 0;
    out->qualifierHigh = 0;
}
}   // namespace f4m_14008b540

// @f4 0x14008b580
// ExtraDataList::GetActivateLoopSound   extradatalist.cpp:6375
namespace f4m_14008b580 {
struct T
{
    uint8_t m_auGap00[0x18];
    void*   m_pField18;
};

struct Result
{
    uint32_t m_uField0;
    uint8_t  m_uField4;
    uint8_t  m_uField5;
};

extern "C" T* ExtraDataList_GetExtraData(void* self, uint8_t c);

void ExtraDataList_GetActivateLoopSound(void* self, Result* out)
{
    T* p = ExtraDataList_GetExtraData(self, 0x83);
    if (p)
    {
        *(void**)out = p->m_pField18;
    }
    else
    {
        out->m_uField0 = 0xffffffff;
        out->m_uField4 = 0;
        out->m_uField5 = 0;
    }
}
}   // namespace f4m_14008b580

// @f4 0x14008b5c0
// ExtraDataList::GetSeedIndex   extradatalist.cpp:6406
namespace f4m_14008b5c0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
uint8_t ExtraDataList_GetSeedIndex(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x30);
    return p ? *(uint8_t*)((char*)p + 0x18) : 0xff;
}
}   // namespace f4m_14008b5c0

// @f4 0x14008b5f0
// ExtraDataList::GetPackageStartLocation   extradatalist.cpp:6413
namespace f4m_14008b5f0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetPackageStartLocation(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x18);
    return p ? (char*)p + 0x18 : nullptr;
}
}   // namespace f4m_14008b5f0

// @f4 0x14008b620
// ExtraDataList::GetOriginalReferenceHandle   extradatalist.cpp:7887
namespace f4m_14008b620 {
// src: RTTI (class key)
class TESObjectREFR;

// src: modding community (Buffout 4 PDB)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of type T.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    Handle untyped;
};

// The handle that points at nothing.  src: reasoned (returned when the entry is missing)
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

// One entry of an object's extra data.  src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint8_t pad010[0x8];
};

// The extra-data entry of type 0x1C: the original reference and the container reference.  src: reasoned (class name unknown)
class ExtraReferenceHandleEntry : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> originalRef;   // src: reasoned (read at +0x18)
    BSPointerHandle<TESObjectREFR> containerRef;  // src: reasoned (read at +0x1C)
};

// The extra data of a form or reference.  src: modding community (Buffout 4 PDB)
class ExtraDataList {
public:
    // ExtraDataList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type) const;

    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

// The original reference handle, or the null handle.  src: modding community (Buffout 4 PDB)
BSPointerHandle<TESObjectREFR> ExtraDataList::GetOriginalReferenceHandle() const
{
    ExtraReferenceHandleEntry* extra = static_cast<ExtraReferenceHandleEntry*>(ExtraDataList_GetExtraData(0x1C));
    return extra ? BSPointerHandle<TESObjectREFR>(extra->originalRef) : BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_14008b620

// @f4 0x14008b660
// ExtraDataList::GetContainerReferenceHandle   extradatalist.cpp:7896
namespace f4m_14008b660 {
// src: RTTI (class key)
class TESObjectREFR;

// src: modding community (Buffout 4 PDB)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of type T.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    Handle untyped;
};

// The handle that points at nothing.  src: reasoned (returned when the entry is missing)
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

// One entry of an object's extra data.  src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint8_t pad010[0x8];
};

// The extra-data entry of type 0x1C: the original reference and the container reference.  src: reasoned (class name unknown)
class ExtraReferenceHandleEntry : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> originalRef;   // src: reasoned (read at +0x18)
    BSPointerHandle<TESObjectREFR> containerRef;  // src: reasoned (read at +0x1C)
};

// The extra data of a form or reference.  src: modding community (Buffout 4 PDB)
class ExtraDataList {
public:
    // ExtraDataList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type) const;

    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

// The container reference, or the null handle.  src: modding community (Buffout 4 PDB)
BSPointerHandle<TESObjectREFR> ExtraDataList::GetContainerReferenceHandle() const
{
    ExtraReferenceHandleEntry* extra = static_cast<ExtraReferenceHandleEntry*>(ExtraDataList_GetExtraData(0x1C));
    return extra ? BSPointerHandle<TESObjectREFR>(extra->containerRef) : BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_14008b660

// @f4 0x14008b6a0
// ExtraDataList::GetPackageExtra   extradatalist.cpp:7960
namespace f4m_14008b6a0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetPackageExtra(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x19);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace f4m_14008b6a0

// @f4 0x14008b6d0
// ExtraDataList::GetPackageExtraComplete   extradatalist.cpp:7981
namespace f4m_14008b6d0 {
// ExtraDataList_GetPackageExtraComplete: returns the byte value of the type-0x19 extra data, or 0 when there is none.

struct ExtraData19
{
    unsigned char pad00[0x28];
    uint8_t value;
};

struct ExtraDataList
{
    uint8_t ExtraDataList_GetPackageExtraComplete();
    ExtraData19* ExtraDataList_GetExtraData(uint8_t a_type);
};

uint8_t ExtraDataList::ExtraDataList_GetPackageExtraComplete()
{
    ExtraData19* extra = ExtraDataList_GetExtraData(0x19);
    if (extra) {
        return extra->value;
    }
    return 0;
}
}   // namespace f4m_14008b6d0

// @f4 0x14008b700
// ExtraDataList::GetPackageExtraActivate   extradatalist.cpp:7996
namespace f4m_14008b700 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
uint32_t ExtraDataList_GetPackageExtraActivate(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x19);
    return p ? *(uint8_t*)((char*)p + 0x29) : 0;
}
}   // namespace f4m_14008b700

// @f4 0x14008b730
// ExtraDataList::GetTrespassPackage   extradatalist.cpp:8037
namespace f4m_14008b730 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetTrespassPackage(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x1a);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace f4m_14008b730

// @f4 0x14008b760
// ExtraDataList::GetPackageExtraIndex   extradatalist.cpp:7967
namespace f4m_14008b760 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
uint32_t ExtraDataList_GetPackageExtraIndex(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x19);
    return p ? *(uint32_t*)((char*)p + 0x20) : 0;
}
}   // namespace f4m_14008b760

// @f4 0x14008b790
// ExtraDataList::GetPackageExtraTarget   extradatalist.cpp:7974
namespace f4m_14008b790 {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(void* object, uint8_t type);
extern const uint32_t BSUntypedPointerHandle_hNull;
}

// src: reasoned name based on the type 0x19 lookup and fallback value
uint32_t* CopyType19Value(void* object, uint32_t* result)
{
    const uint8_t* entry = ExtraDataList_GetExtraData(object, 0x19);
    const uint32_t* value = entry
        ? reinterpret_cast<const uint32_t*>(entry + 0x24)
        : &BSUntypedPointerHandle_hNull;
    *result = *value;
    return result;
}
}   // namespace f4m_14008b790

// @f4 0x14008b7d0
// ExtraDataList::GetPlayerCrimeList   extradatalist.cpp:8093
namespace f4m_14008b7d0 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetPlayerCrimeList(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 52);
    void* result = 0;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_14008b7d0

// @f4 0x14008b800
// ExtraDataList::GetExtraLevelItemFormID   extradatalist.cpp:8161
namespace f4m_14008b800 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

uint32_t ExtraDataList_GetExtraLevelItemFormID(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 46);
    uint32_t result = 0;
    if (p)
        result = *(uint32_t*)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_14008b800

// @f4 0x14008b830
// ExtraDataList::GetPersistentCell   extradatalist.cpp:8201
namespace f4m_14008b830 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetPersistentCell(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 11);
    void* result = 0;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_14008b830

// @f4 0x14008b860
// ExtraDataList::GetRagDollData   extradatalist.cpp:8283
namespace f4m_14008b860 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetRagDollData(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 20);
    void* result = 0;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_14008b860

// @f4 0x14008b890
// ExtraDataList::GetLastFinishedSequence   extradatalist.cpp:11707
namespace f4m_14008b890 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

extern void BSFixedString_QString(void*);

void ExtraDataList_GetLastFinishedSequence(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x40);
    if (p)
        BSFixedString_QString((char*)p + 0x18);
}
}   // namespace f4m_14008b890

// @f4 0x14008b8c0
// ExtraDataList::GetTeleportName   extradatalist.cpp:5984
namespace f4m_14008b8c0 {
extern "C" {
void* ExtraDataList_GetExtraData(void* form, uint8_t type);
void BGSLocalizedString_ctor(void* string, const char* text);
int atexit_f(void (*callback)());
void QEmptyString_2_destroy_empty_2();

extern const char DAT_142c4bb83[];
extern const char* DAT_1458d0690;
extern uint32_t DAT_1458d0698;
}

// src: reasoned name
const char* const* GetFormStringOrDefault(void* form)
{
    const unsigned char* typedForm =
        static_cast<const unsigned char*>(ExtraDataList_GetExtraData(form, 0xA8));
    if (typedForm) {
        const unsigned char* data =
            *reinterpret_cast<const unsigned char* const*>(typedForm + 0x18);
        if (data)
            return reinterpret_cast<const char* const*>(data + 0x28);
    }

    if ((DAT_1458d0698 & 1) == 0) {
        DAT_1458d0698 |= 1;
        BGSLocalizedString_ctor(&DAT_1458d0690, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    return &DAT_1458d0690;
}
}   // namespace f4m_14008b8c0

// @f4 0x14008b930
// ExtraDataList::GetTeleportNameMessage   extradatalist.cpp:5991
namespace f4m_14008b930 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetTeleportNameMessage(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 168);
    void* result = 0;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_14008b930

// @f4 0x14008b960
// ExtraDataList::SetTeleportNameMessage   extradatalist.cpp:6002
namespace f4m_14008b960 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BGSMessage;

class BSExtraData
{
public:
    BSExtraData() throw() : next(0), flags(0) {}
    virtual ~BSExtraData();
    virtual uint8_t GetType() const;

    BSExtraData* next;              // 0x08
    uint16_t flags;                 // 0x10
    uint8_t type;                   // 0x12
};

class ExtraTeleportName : public BSExtraData
{
public:
    ExtraTeleportName() throw() : message(0) { type = 0xa8; }
    virtual ~ExtraTeleportName();
    virtual uint8_t GetType() const;

    BGSMessage* message;            // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    bool RemoveExtra(uint8_t type) throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();

    // src: PC_PDB_2019 0x14008b960
    void SetTeleportNameMessage(BGSMessage* apName);
};

void ExtraDataList::SetTeleportNameMessage(BGSMessage* apName)
{
    if (apName)
    {
        ExtraTeleportName* extra = (ExtraTeleportName*)GetExtraData(0xa8);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraTeleportName() : 0;
            AddExtra(extra);
        }
        extra->message = apName;
    }
    else
    {
        RemoveExtra(0xa8);
    }
}
}   // namespace f4m_14008b960

// @f4 0x14008ba20
// ExtraDataList::GetExtraRunOnceDay   extradatalist.cpp:8356
namespace f4m_14008ba20 {
extern "C" void* ExtraDataList_GetExtraData(void* form, uint8_t type);

// One keyed entry: the key pointer and a byte payload.
// src: reasoned name
struct Entry {
    void* key;      // +0x00
    uint8_t value;  // +0x08
};

// A node of the bucket's chain.
// src: reasoned name
struct Node {
    Entry* entry;  // +0x00
    Node* next;    // +0x08
};

// The per-type lookup table hangs its first chain at +0x18.
// src: reasoned name
struct LookupTable {
    char pad0[0x18];
    Node* head;  // +0x18
};

// Finds the payload recorded for the key in the table of the given type.
// src: reasoned name
uint8_t LookupByKey(void* form, void* key)
{
    LookupTable* table = reinterpret_cast<LookupTable*>(ExtraDataList_GetExtraData(form, 0x1b));
    if (!table)
        return 0xff;
    for (Node* node = table->head; node != NULL; node = node->next) {
        Entry* entry = node->entry;
        if (!entry)
            return 0xff;
        if (entry->key == key)
            return entry->value;
    }
    return 0xff;
}
}   // namespace f4m_14008ba20

// @f4 0x14008bc20
// ExtraDataList::CheckRemoveRunOnceDayPackage   extradatalist.cpp:8305
namespace f4m_14008bc20 {
// src: PC_PDB_2019 0x14008bc20

class MemoryManager
{
public:
    static void MemoryManager_UpdateInitState(char* manager, uint32_t* initFence);
    void MemoryManager_Deallocate(void* memory, bool aligned);
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(DAT_1438cc980), &DAT_1438cce00);
    }
    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->MemoryManager_Deallocate(memory, false);
}

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

class PackageSchedule
{
public:
    float PackageSchedule_GetPackageStartTime();

    uint8_t unknown00[8];
    int32_t hour;
};

class TESPackage
{
public:
    uint8_t unknown00[0x50];
    PackageSchedule schedule;
};

// A package that runs once on a given day.
struct RunOncePackage
{
    TESPackage* package;
    char day;
};

typedef BSSimpleList<RunOncePackage*> RunOnceList;

void BSSimpleList_dtor(RunOnceList* list);

inline void DeleteNode(RunOnceList* node)
{
    BSSimpleList_dtor(node);
    FreeMemory(node);
}

struct BSExtraData
{
    void* vtable;
    BSExtraData* next;
    uint8_t type;
};

struct ExtraRunOncePacks : BSExtraData
{
    RunOnceList* packs;
};

class ExtraDataList
{
public:
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type);

    void CheckRemoveRunOnceDayPackage(char acday);
};

void ExtraDataList::CheckRemoveRunOnceDayPackage(char acday)
{
    ExtraRunOncePacks* extra = static_cast<ExtraRunOncePacks*>(ExtraDataList_GetExtraData(0x1b));
    if (!extra)
    {
        return;
    }

    AllocationContextScope scope;
    scope.Enter(0x5e);
    RunOnceList* node = extra->packs;
    while (node)
    {
        RunOncePackage* runOnce = node->m_item;
        if (!runOnce)
        {
            break;
        }
        bool bpastDay = false;
        TESPackage* package = runOnce->package;
        if (package)
        {
            const int32_t hour = package->schedule.hour;
            if (package->schedule.PackageSchedule_GetPackageStartTime() + static_cast<float>(hour) >= 21.0f)
            {
                bpastDay = true;
            }
        }
        if (runOnce->day == acday && !bpastDay)
        {
            node = node->m_pkNext;
        }
        else
        {
            RunOnceList* list = extra->packs;
            RunOnceList* next = list->m_pkNext;
            if (next || list->m_item)
            {
                RunOnceList* found = list;
                RunOnceList* previous = list;
                while (found && found->m_item != runOnce)
                {
                    previous = found;
                    found = found->m_pkNext;
                }
                if (found)
                {
                    if (found == list)
                    {
                        if (next)
                        {
                            list->m_pkNext = next->m_pkNext;
                            list->m_item = next->m_item;
                            next->m_pkNext = 0;
                            DeleteNode(next);
                        }
                        else
                        {
                            list->m_item = 0;
                        }
                    }
                    else
                    {
                        previous->m_pkNext = found->m_pkNext;
                        found->m_pkNext = 0;
                        DeleteNode(found);
                    }
                }
            }
            FreeMemory(runOnce);
            node = extra->packs;
        }
    }
    scope.Leave();
}
}   // namespace f4m_14008bc20

// @f4 0x14008be50
// ExtraDataList::IsInRunOnceDayPackageList   extradatalist.cpp:8337
namespace f4m_14008be50 {
struct ListItem {
    void* target;
};

struct ListItemNode {
    ListItem* item;
    ListItemNode* next;
};

struct TaggedRecord {
    uint8_t unk00[0x18];
    ListItemNode* items;
};

TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// Whether the owner's tag-0x1b record lists the target.
bool ExtraDataList_IsInRunOnceDayPackageList(void* owner, void* target) {
    TaggedRecord* record = ExtraDataList_GetExtraData(owner, 0x1b);
    if (record) {
        for (ListItemNode* node = record->items; node; node = node->next) {
            ListItem* item = node->item;
            if (!item) {
                break;
            }
            if (item->target == target) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_14008be50

// @f4 0x14008bea0
// ExtraDataList::GetDistantDataNormal   extradatalist.cpp:8442
namespace f4m_14008bea0 {
struct ExtraDataList;
struct BSExtraData;

extern "C" BSExtraData* ExtraDataList_GetExtraData(ExtraDataList*, uint8_t);

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    NiPoint3(float aX, float aY, float aZ)
    {
        x = aX;
        y = aY;
        z = aZ;
    }
};

struct ExtraDistantData
{
    void* vftable;
    uint64_t typeAndRefCount;
    uint64_t flags;
    NiPoint3 normal;
};

struct ExtraDataList
{
    NiPoint3 ExtraDataList_GetDistantDataNormal();
};

NiPoint3 ExtraDataList::ExtraDataList_GetDistantDataNormal()
{
    ExtraDistantData* pDistantData = reinterpret_cast<ExtraDistantData*>(ExtraDataList_GetExtraData(this, static_cast<uint8_t>(0x13)));
    if (pDistantData != 0)
    {
        return pDistantData->normal;
    }
    return NiPoint3(0.0f, 0.0f, 0.97f);
}
}   // namespace f4m_14008bea0

// @f4 0x14008bef0
// ExtraDataList::GetEnableStateParent   extradatalist.cpp:8458
namespace f4m_14008bef0 {
extern "C" {
extern uint32_t BSUntypedPointerHandle_hNull;
}

// A game form: the fields this routine reads and writes.
struct GameForm {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t formId;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t sourceId;
};

// Dispatch table of the resolver returned by the id lookup: the dispatch
// entry for the reference conversion sits at its published offset.
typedef void* VTableSlot;
struct ResolverVTable {
    VTableSlot slot00, slot01, slot02, slot03, slot04, slot05, slot06, slot07;
    VTableSlot slot08, slot09, slot0a, slot0b, slot0c, slot0d, slot0e, slot0f;
    VTableSlot slot10, slot11, slot12, slot13, slot14, slot15, slot16, slot17;
    VTableSlot slot18, slot19, slot1a, slot1b, slot1c, slot1d, slot1e, slot1f;
    VTableSlot slot20, slot21, slot22, slot23, slot24, slot25, slot26, slot27;
    VTableSlot slot28, slot29, slot2a, slot2b, slot2c, slot2d, slot2e, slot2f;
    VTableSlot slot30, slot31, slot32;
    void* (*resolveReference)(void* self);
};

struct ReferenceResolver {
    ResolverVTable* vtable;
};

extern "C" {
GameForm* ExtraDataList_GetExtraData(GameForm* form, uint8_t code);
bool ExtraDataList_HasExtra(GameForm* form, uint8_t code);
ReferenceResolver* TESForm_GetFormByNumericID(uint32_t id);
uint32_t* TESObjectREFR_GetHandle(void* reference, uint32_t* out);
}

// Resolves the form id held by a form, following a secondary lookup when the
// primary id is still the default, and writes the resolved id to the caller.
uint32_t* ExtraDataList_GetEnableStateParent(GameForm* form, uint32_t* __restrict out)
{
    *out = BSUntypedPointerHandle_hNull;
    GameForm* primary = ExtraDataList_GetExtraData(form, 0x36);
    if (primary) {
        uint32_t id = primary->formId;
        *out = id;
        if (id == BSUntypedPointerHandle_hNull) {
            if (ExtraDataList_HasExtra(form, 0xb3)) {
                GameForm* secondary = ExtraDataList_GetExtraData(form, 0xb3);
                ReferenceResolver* resolver = TESForm_GetFormByNumericID(secondary->sourceId);
                if (resolver) {
                    void* reference = resolver->vtable->resolveReference(resolver);
                    if (reference) {
                        uint32_t resolved;
                        uint32_t* result = TESObjectREFR_GetHandle(reference, &resolved);
                        uint32_t value = *result;
                        *out = value;
                        primary->formId = value;
                    }
                }
            }
        }
    }
    return out;
}
}   // namespace f4m_14008bef0

// @f4 0x14008c080
// ExtraDataList::IsEnableStateInverse   extradatalist.cpp:8510
namespace f4m_14008c080 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

uint8_t ExtraDataList_IsEnableStateInverse(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    uint8_t result = 0;
    if (p) {
        uint8_t v = *(uint8_t*)((char*)p + 0x18);
        result = (v >> 0) & 1;
    }
    return result;
}
}   // namespace f4m_14008c080

// @f4 0x14008c0b0
// ExtraDataList::SetEnableStateInverse   extradatalist.cpp:8517
namespace f4m_14008c0b0 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void ExtraDataList_SetEnableStateInverse(void* self, uint8_t value)
{    uint8_t v = value;
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    if (p) {
        if (v)
            *(uint8_t*)((char*)p + 0x18) |= 0x1;
        else
            *(uint8_t*)((char*)p + 0x18) &= 0xfe;
    }
}
}   // namespace f4m_14008c0b0

// @f4 0x14008c0f0
// ExtraDataList::ShouldPopInWhenEnabledByParent   extradatalist.cpp:8526
namespace f4m_14008c0f0 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

uint8_t ExtraDataList_ShouldPopInWhenEnabledByParent(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    uint8_t result = 0;
    if (p) {
        uint8_t v = *(uint8_t*)((char*)p + 0x18);
        result = (v >> 1) & 1;
    }
    return result;
}
}   // namespace f4m_14008c0f0

// @f4 0x14008c120
// ExtraDataList::SetPopInWhenEnabledByParent   extradatalist.cpp:8534
namespace f4m_14008c120 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void ExtraDataList_SetPopInWhenEnabledByParent(void* self, uint8_t value)
{    uint8_t v = value;
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    if (p) {
        if (v)
            *(uint8_t*)((char*)p + 0x18) |= 0x2;
        else
            *(uint8_t*)((char*)p + 0x18) &= 0xfd;
    }
}
}   // namespace f4m_14008c120

// @f4 0x14008c160
// ExtraDataList::ShouldPopOutWhenDisabledByParent   extradatalist.cpp:8543
namespace f4m_14008c160 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

uint8_t ExtraDataList_ShouldPopOutWhenDisabledByParent(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    uint8_t result = 0;
    if (p) {
        uint8_t v = *(uint8_t*)((char*)p + 0x18);
        result = (v >> 2) & 1;
    }
    return result;
}
}   // namespace f4m_14008c160

// @f4 0x14008c190
// ExtraDataList::SetPopOutWhenDisabledByParent   extradatalist.cpp:8551
namespace f4m_14008c190 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void ExtraDataList_SetPopOutWhenDisabledByParent(void* self, uint8_t value)
{    uint8_t v = value;
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    if (p) {
        if (v)
            *(uint8_t*)((char*)p + 0x18) |= 0x4;
        else
            *(uint8_t*)((char*)p + 0x18) &= 0xfb;
    }
}
}   // namespace f4m_14008c190

// @f4 0x14008c1d0
// ExtraDataList::SetEnableStateParentFlags   extradatalist.cpp:8560
namespace f4m_14008c1d0 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void ExtraDataList_SetEnableStateParentFlags(void* self, uint8_t value)
{    uint8_t v = value;
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    if (p)
        *(uint8_t*)((char*)p + 0x18) = v;
}
}   // namespace f4m_14008c1d0

// @f4 0x14008c200
// ExtraDataList::GetEnableStateChildren   extradatalist.cpp:8569
namespace f4m_14008c200 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetEnableStateChildren(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x37);
    if (p)
        return (char*)p + 0x18;
    return nullptr;
}
}   // namespace f4m_14008c200

// @f4 0x14008c480
// ExtraDataList::GetAttachRef   extradatalist.cpp:8616
namespace f4m_14008c480 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(Object*);
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x1b];
    int m34; // +0x34
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void* vf51();
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    int m0; // +0x0
};


void* NiPointer_op_assign(Object*, void*);
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, Object*);
unsigned char ExtraDataList_HasExtra(void*, unsigned char);
Object4* ExtraDataList_GetExtraData(void*, unsigned char);
Object5* TESForm_GetFormByNumericID(int);
Object6* TESObjectREFR_GetHandle(void*, void*);

void ExtraDataList_GetAttachRef(void* apThis, Object* arspOutRef)
{
    int tmp;
    if (arspOutRef->m0 != 0)
    {
        Object3* value = (Object3*)&arspOutRef->m0->m20;
        arspOutRef->m0 = 0;
        long result = _InterlockedExchangeAdd((long*)&value->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            value->vf1(arspOutRef);
        }
    }
    Object4* result3 = (Object4*)(ExtraDataList_GetExtraData(apThis, 0xac));
    void* value19 = 0;
    if (result3 != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(&result3->m18, arspOutRef);
        void* value17 = 0;
        Object7* value18 = (Object7*)&result3->m18;
        if (arspOutRef->m0 == 0)
        {
            unsigned char result5 = ExtraDataList_HasExtra(apThis, 0xb3);
            void* value15 = 0;
            Object7* value16 = (Object7*)&result3->m18;
            if (result5 != 0)
            {
                Object4* result6 = (Object4*)(ExtraDataList_GetExtraData(apThis, 0xb3));
                Object5* result7 = (Object5*)TESForm_GetFormByNumericID(result6->m34);
                void* value10 = 0;
                if (result7 != 0)
                {
                    void* result8 = result7->vf51();
                    value10 = result8;
                }
                NiPointer_op_assign(arspOutRef, value10);
                Object7* value14 = (Object7*)&result3->m18;
                if (arspOutRef->m0 != 0)
                {
                    Object6* result10 = (Object6*)(TESObjectREFR_GetHandle(arspOutRef->m0, &tmp));
                    Object7* sub = (Object7*)&result3->m18;
                    sub->m0 = result10->m0;
                    value14 = sub;
                }
                value15 = value10;
                value16 = value14;
            }
            value17 = value15;
            value18 = value16;
        }
        value19 = value17;
    }
}
}   // namespace f4m_14008c480

// @f4 0x14008c660
// ExtraDataList::GetAttachRefChildren   extradatalist.cpp:8657
namespace f4m_14008c660 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetAttachRefChildren(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0xad);
    if (p)
        return (char*)p + 0x60;
    return nullptr;
}
}   // namespace f4m_14008c660

// @f4 0x14008c690
// ExtraDataList::GetAttachNodeInitialTransform   extradatalist.cpp:8671
namespace f4m_14008c690 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// Extra data type 0xAD: the initial transform of an attach node. Its class name is not known; it holds one transform.
class ExtraAttachNodeTransform : public BSExtraData
{
public:
    NiTransform kTransform;
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const;
    bool GetAttachNodeInitialTransform(NiTransform& arOutTrans) const;
};

// src: PC_PDB_2019 0x14008c690
bool ExtraDataList::GetAttachNodeInitialTransform(NiTransform& arOutTrans) const
{
    ExtraAttachNodeTransform* pExtra = static_cast<ExtraAttachNodeTransform*>(GetExtraData(0xad));
    if (pExtra)
    {
        if (pExtra->kTransform.m_fScale <= 0.0f)
            return false;
        arOutTrans = pExtra->kTransform;
        return true;
    }
    return false;
}
}   // namespace f4m_14008c690

// @f4 0x14008ca60
// ExtraDataList::RemoveAttachRefChild   extradatalist.cpp:8718
namespace f4m_14008ca60 {
extern unsigned tls_index;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::Remove  // src: PDB 1.10.155
extern void BSSimpleList_Remove(void* aList, void* aItem, void* aPos, void* aBefore);

struct BSUntypedPointerHandle_21_5
{
    unsigned int iBits;
};

struct BSPointerHandle_TESObjectREFR : BSUntypedPointerHandle_21_5
{
};

// Saves the thread-local marker on construction.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// ExtraDataList::RemoveAttachRefChild  // src: PC_PDB_2019 0x14008ca60
void ExtraDataList_RemoveAttachRefChild(void* aThis, BSPointerHandle_TESObjectREFR* ahChild)
{
    Marker marker;

    if (ahChild->iBits != 0)
    {
        void* extra = ExtraDataList_GetExtraData(aThis, 0xAD);
        if (extra != nullptr)
            BSSimpleList_Remove((char*)extra + 0x60, ahChild, nullptr, nullptr);
    }

    etMemContextS = marker.saved;
}
}   // namespace f4m_14008ca60

// @f4 0x14008cae0
// ExtraDataList::GetItemDropper   extradatalist.cpp:8738
namespace f4m_14008cae0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

struct Out { uint32_t v; };

Out* ExtraDataList_GetItemDropper(void* a, Out* out)
{
    out->v = 0;
    void* p = ExtraDataList_GetExtraData(a, 0x38);
    if (p)
        out->v = *(uint32_t*)((char*)p + 0x18);
    return out;
}
}   // namespace f4m_14008cae0

// @f4 0x14008cc40
// ExtraDataList::GetDroppedItemList   extradatalist.cpp:8859
namespace f4m_14008cc40 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetDroppedItemList(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x39);
    if (p)
        return (char*)p + 0x18;
    return nullptr;
}
}   // namespace f4m_14008cc40

// @f4 0x14008cc70
// ExtraDataList::RemoveDroppedItemList   extradatalist.cpp:8871
namespace f4m_14008cc70 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kDroppedItemList type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveDroppedItemListExtraData(ExtraDataList* list)
{
    const unsigned char droppedItemListType = 0x39;
    return ExtraDataList_RemoveExtra(list, droppedItemListType);
}
}   // namespace f4m_14008cc70

// @f4 0x14008cc80
// ExtraDataList::AddDroppedItem   extradatalist.cpp:8878
namespace f4m_14008cc80 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned tls_index;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

struct BSUntypedPointerHandle {
    unsigned int iBits;
};

template <class T>
struct BSSimpleList {
    T m_item;
    BSSimpleList<T>* m_pkNext;
};

// Extra data record 0x39: the list of items this reference has dropped.  // src: PDB 1.10.155
struct ExtraDroppedItemList : BSExtraData {
    BSSimpleList<BSUntypedPointerHandle> DroppedItemList;
};

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void ExtraDataList_AddExtra(void* aList, void* aExtra);
// ExtraDroppedItemList::ExtraDroppedItemList  // src: PDB 1.10.155
extern void* ExtraDroppedItemList_ctor(void* aMemory);
// TESObjectREFR::GetHandle  // src: PDB 1.10.155
extern BSUntypedPointerHandle* TESObjectREFR_GetHandle(void* aRef, BSUntypedPointerHandle* aResult);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker {
    int saved;
    Marker()
        : saved(etMemContextS)
    {
        etMemContextS = 0x5e;
    }
};

// ExtraDataList_AddDroppedItem - ExtraDataList::AddDroppedItem  // src: PDB 1.10.155
void ExtraDataList_AddDroppedItem(void* aList, void* apItem)
{
    Marker marker;

    if (apItem != nullptr) {
        ExtraDroppedItemList* extra = (ExtraDroppedItemList*)ExtraDataList_GetExtraData(aList, 0x39);
        if (extra == nullptr) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, false);
            if (memory)
                extra = (ExtraDroppedItemList*)ExtraDroppedItemList_ctor(memory);
            else
                extra = nullptr;
            ExtraDataList_AddExtra(aList, extra);
        }

        BSUntypedPointerHandle handle;
        BSUntypedPointerHandle* pHandle = TESObjectREFR_GetHandle(apItem, &handle);
        BSSimpleList<BSUntypedPointerHandle>* pList = &extra->DroppedItemList;

        for (BSSimpleList<BSUntypedPointerHandle>* pNode = pList; pNode != nullptr; pNode = pNode->m_pkNext) {
            if (pNode->m_item.iBits == pHandle->iBits)
                goto done;
        }

        pHandle = TESObjectREFR_GetHandle(apItem, &handle);
        if (pHandle->iBits != 0) {
            if (pList->m_item.iBits != 0) {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                void* memory10 = MemoryManager_Allocate(DAT_1438cc980, 0x10, 0, false);
                BSSimpleList<BSUntypedPointerHandle>* pNew;
                if (memory10 != nullptr) {
                    // The new node takes over the old head item; the link below sets its next pointer.
                    pNew = (BSSimpleList<BSUntypedPointerHandle>*)memory10;
                    BSUntypedPointerHandle& newItem = pNew->m_item;
                    BSSimpleList<BSUntypedPointerHandle>*& newNext = pNew->m_pkNext;
                    newItem = pList->m_item;
                    newNext = nullptr;
                } else {
                    pNew = nullptr;
                }
                pNew->m_pkNext = pList->m_pkNext;
                pList->m_pkNext = pNew;
                pList->m_item.iBits = pHandle->iBits;
            } else {
                pList->m_item.iBits = pHandle->iBits;
            }
        }
    }

done:
    etMemContextS = marker.saved;
}
}   // namespace f4m_14008cc80

// @f4 0x14008d170
// ExtraDataList::GetDroppedShieldTorchStaff   extradatalist.cpp:8817
namespace f4m_14008d170 {
// src: PC_PDB_2019 (memory manager and singleton state)
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() throw()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* block, bool aligned) throw();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence) throw();
};

// src: PC_PDB_2019 (reference, form, and pointer types)
class TESFile;
class TESObjectREFR;

enum FormType {
    kArmor = 0x1d,
    kLight = 0x22,
    kWeapon = 0x2b
};

enum WeaponType {
    kStaff = 8
};

class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {
};

// src: reasoned partial layout of the weapon's form components and instance data.
class TESObjectWEAP : public TESBoundObject {
public:
    std::aligned_storage<0x2af, 1>::type weaponDataPrefix;
    uint8_t weaponType;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

private:
    volatile long refCount;
};

struct OBJ_REFR {
    float angles[3];
    float position[3];
    TESBoundObject* objectReference;
};

// src: reasoned partial layout of the reference's secondary interfaces and state.
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    std::aligned_storage<0x98, 8>::type referenceState;
    OBJ_REFR data;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}

    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& other) throw()
    {
        T* oldObject = m_pObject;
        if (oldObject != other.m_pObject) {
            if (other.m_pObject) {
                other.m_pObject->IncRefCount();
            }
            m_pObject = other.m_pObject;
            if (oldObject) {
                oldObject->DecRefCount();
            }
        }
        return *this;
    }

    void Acquire(T* const& other) throw()
    {
        other->IncRefCount();
        m_pObject = other;
    }

    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }

private:
    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& result) throw();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSSimpleList<ObjectRefHandle> DroppedItemList;
bool BSPointerHandleManagerInterface_GetSmartPointer_2(const ObjectRefHandle& handle, TESObjectREFR*& result) throw();

typedef void (*RemoveHandleCallback)(DroppedItemList*, void*);

void BSSimpleList_RemoveAll(DroppedItemList* list, RemoveHandleCallback callback, void* context) throw();

// src: reasoned name for the extra data that holds dropped item handles.
enum ExtraDataType {
    kDroppedItemList = 0x39
};

struct BSExtraData {
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class ExtraDroppedItemList : public BSExtraData {
public:
    DroppedItemList items;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void GetDroppedShieldTorchStaff(NiPointer<TESObjectREFR>& aspDroppedShieldTorchStaffOut);
};

// src: PC_PDB_2019 0x14008d170
void ExtraDataList::GetDroppedShieldTorchStaff(NiPointer<TESObjectREFR>& aspDroppedShieldTorchStaffOut)
{
    NiPointer<TESObjectREFR> sptemp;
    ExtraDroppedItemList* extra = static_cast<ExtraDroppedItemList*>(GetByType(kDroppedItemList));
    if (extra) {
        DroppedItemList* item = &extra->items;
        while (!sptemp && item && (item->m_pkNext || item->m_item.handle)) {
            TESObjectREFR* reference = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_2(item->m_item, reference);
            if (reference) {
                TESBoundObject* base = reference->data.objectReference;
                unsigned int formType = base->formType;
                if (formType == kArmor || formType == kLight ||
                    (formType == kWeapon && static_cast<TESObjectWEAP*>(base)->weaponType == kStaff)) {
                    sptemp.Acquire(reference);
                }
                item = item->m_pkNext;
                reference->DecRefCount();
            } else {
                DroppedItemList* next = item->m_pkNext;
                if (next) {
                    item->m_pkNext = next->m_pkNext;
                    item->m_item = next->m_item;
                    next->m_pkNext = nullptr;
                    BSSimpleList_RemoveAll(next, nullptr, nullptr);
                    MemoryManager::GetSingleton().Deallocate(next, false);
                } else {
                    item->m_item.handle = 0;
                }
                continue;
            }
            if (sptemp) {
                break;
            }
        }
    }
    aspDroppedShieldTorchStaffOut = sptemp;
}
}   // namespace f4m_14008d170

// @f4 0x14008d320
// ExtraDataList::GetWaterType   extradatalist.cpp:8916
namespace f4m_14008d320 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetWaterType(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 3);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_14008d320

// @f4 0x14008d350
// ExtraDataList::SetWaterType   extradatalist.cpp:8924
namespace f4m_14008d350 {
extern __declspec(thread) int32_t etMemContextS;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// The 0x20-byte entry kept for the tag: its payload pointer sits at 0x18.
struct TagEntry_14008d350 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

TagEntry_14008d350* ExtraCellWaterType_ctor(void* memory);
void ExtraDataList_AddExtra(void* owner, TagEntry_14008d350* entry);
void ExtraDataList_RemoveExtra(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_14008d350 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetWaterType(void* owner, void* payload)
{
    AllocationContext_14008d350 scope;
    scope.Enter(0x5e);
    if (payload) {
        TagEntry_14008d350* entry = (TagEntry_14008d350*)ExtraDataList_GetExtraData(owner, 3);
        if (entry) {
            entry->payload = payload;
        } else {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
            TagEntry_14008d350* created = memory ? ExtraCellWaterType_ctor(memory) : 0;
            created->payload = payload;
            ExtraDataList_AddExtra(owner, created);
        }
    } else {
        ExtraDataList_RemoveExtra(owner, 3);
    }
    scope.Leave();
}
}   // namespace f4m_14008d350

// @f4 0x14008d430
// ExtraDataList::GetDecalGroup   extradatalist.cpp:8948
namespace f4m_14008d430 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetDecalGroup(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0xa2);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_14008d430

// @f4 0x14008d600
// ExtraDataList::AddLocationRefType   extradatalist.cpp:9104
namespace f4m_14008d600 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) uint32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct ContextSave
{
    void Enter(uint32_t context)
    {
        old = etMemContextS;
        etMemContextS = context;
    }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct BSExtraData
{
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// Extra data holding a list of pointers.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ExtraPointerList : BSExtraData
{
    PointerArray array;
};

struct ExtraDataList
{
    BSExtraData* GetByType(uint8_t type);
};

void AddUnique_f(PointerArray* list, void** item);
ExtraPointerList* ExtraLocationRefType_ctor(void* memory);
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* data);

void ExtraDataList_AddLocationRefType(ExtraDataList* list, void* item)
{
    if (!item)
        return;
    void* value = item;
    ContextSave save;
    save.Enter(0x5e);
    ExtraPointerList* extra = static_cast<ExtraPointerList*>(list->GetByType(0x8b));
    if (extra)
    {
        AddUnique_f(&extra->array, &item);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = DAT_1438cc980.Allocate(0x30, 0, false);
        if (memory)
            extra = ExtraLocationRefType_ctor(memory);
        else
            extra = 0;
        PointerArray* array = &extra->array;
        uint32_t capacity = extra->array.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
        uint32_t index = array->AddUninitialized(functor, capacity, sizeof(void*));
        if (index != 0xFFFFFFFF)
        {
            void** slot = &static_cast<void**>(array->data)[index];
            if (slot)
                *slot = value;
        }
        ExtraDataList_AddExtra(list, extra);
    }
    save.Restore();
}
}   // namespace f4m_14008d600

// @f4 0x14008d730
// ExtraDataList::RemoveLocationRefType   extradatalist.cpp:9127
namespace f4m_14008d730 {
class BGSLocationRefType;

struct BSExtraData
{
    void* vtable;
    BSExtraData* next;
    uint8_t type;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    uint32_t GetSize() const { return size; }
    void Remove(uint32_t index, uint32_t count);

    uint32_t Find(const BGSLocationRefType* value) const
    {
        uint32_t count = size;
        uint32_t found = static_cast<uint32_t>(-1);
        for (uint32_t i = 0; i < count && found == static_cast<uint32_t>(-1); ++i)
        {
            if (static_cast<T*>(data)[i] == value)
            {
                found = i;
            }
        }
        return found;
    }
};

struct ExtraLocationRefType : BSExtraData
{
    BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator> locRefTypes;
};

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

class ExtraDataList;
void ExtraDataList_RemoveExtra_2(ExtraDataList* list, BSExtraData* extra, bool freeExtra);

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type);
    void RemoveLocationRefType(BGSLocationRefType const* apType);
};

// src: PC_PDB_2019 0x14008d730
void ExtraDataList::RemoveLocationRefType(BGSLocationRefType const* apType)
{
    if (!apType)
    {
        return;
    }

    AllocationContextScope scope;
    scope.Enter(0x5e);

    ExtraLocationRefType* extra = static_cast<ExtraLocationRefType*>(GetByType(0x8b));
    if (extra)
    {
        uint32_t found = extra->locRefTypes.Find(apType);
        if (found != static_cast<uint32_t>(-1))
        {
            extra->locRefTypes.Remove(found, 1);
            if (extra->locRefTypes.GetSize() == 0)
            {
                ExtraDataList_RemoveExtra_2(this, extra, true);
            }
        }
    }

    scope.Leave();
}
}   // namespace f4m_14008d730

// @f4 0x14008d810
// ExtraDataList::GetRandomTeleportMarker   extradatalist.cpp:9181
namespace f4m_14008d810 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetRandomTeleportMarker(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x3a);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_14008d810

// @f4 0x14008d840
// ExtraDataList::SetRandomTeleportMarker   extradatalist.cpp:9189
namespace f4m_14008d840 {
struct TagEntry_14008d350;

extern __declspec(thread) int32_t etMemContextS;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// The 0x20-byte entry kept for the tag: its payload pointer sits at 0x18.
struct TagEntry_14008d840 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

TagEntry_14008d840* ExtraRandomTeleportMarker_ctor(void* memory);
void ExtraDataList_AddExtra(void*,TagEntry_14008d350*);
void ExtraDataList_RemoveExtra(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_14008d840 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetRandomTeleportMarker(void* owner, void* payload)
{
    AllocationContext_14008d840 scope;
    scope.Enter(0x5e);
    if (payload) {
        TagEntry_14008d840* entry = (TagEntry_14008d840*)ExtraDataList_GetExtraData(owner, 0x3a);
        if (entry) {
            entry->payload = payload;
        } else {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
            TagEntry_14008d840* created = memory ? ExtraRandomTeleportMarker_ctor(memory) : 0;
            created->payload = payload;
            ExtraDataList_AddExtra(owner, (TagEntry_14008d350*)created);
        }
    } else {
        ExtraDataList_RemoveExtra(owner, 0x3a);
    }
    scope.Leave();
}
}   // namespace f4m_14008d840

// @f4 0x14008d920
// ExtraDataList::GetLeveledItemBase   extradatalist.cpp:9149
namespace f4m_14008d920 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetLeveledItemBase(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x90);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_14008d920

// @f4 0x14008d950
// ExtraDataList::SetLeveledItemBase   extradatalist.cpp:9157
namespace f4m_14008d950 {
struct TagEntry_14008d350;

extern __declspec(thread) int32_t etMemContextS;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// The 0x20-byte entry kept for the tag: its payload pointer sits at 0x18.
struct TagEntry_14008d950 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

TagEntry_14008d950* ExtraLeveledItemBase_ctor(void* memory);
void ExtraDataList_AddExtra(void*,TagEntry_14008d350*);
void ExtraDataList_RemoveExtra(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_14008d950 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetLeveledItemBase(void* owner, void* payload)
{
    AllocationContext_14008d950 scope;
    scope.Enter(0x5e);
    if (payload) {
        TagEntry_14008d950* entry = (TagEntry_14008d950*)ExtraDataList_GetExtraData(owner, (char)0x90);
        if (entry) {
            entry->payload = payload;
        } else {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
            TagEntry_14008d950* created = memory ? ExtraLeveledItemBase_ctor(memory) : 0;
            created->payload = payload;
            ExtraDataList_AddExtra(owner, (TagEntry_14008d350*)created);
        }
    } else {
        ExtraDataList_RemoveExtra(owner, (char)0x90);
    }
    scope.Leave();
}
}   // namespace f4m_14008d950

// @f4 0x14008da30
// ExtraDataList::GetOrCreateMissingIDExtra   extradatalist.cpp:9212
namespace f4m_14008da30 {
struct MemoryManager;

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c52748[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

class BSExtraData
{
public:
    const void* const* vtable;
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

struct ActivateParentArray
{
    uint32_t uiCapacity;
    uint64_t ullLocalOrHeap;
    BSTArrayBase base;

    inline void Construct()
    {
        uiCapacity = 0x80000000u;
        BSTArrayBase_ctor(&base);
    }
};

class ExtraMissingRefIDs : public BSExtraData
{
public:
    ActivateParentArray ActivateParentA;
    uint32_t uiEnableParentID;
    uint32_t uiAttachRefID;

    inline ExtraMissingRefIDs* Construct()
    {
        pNext = 0;
        usFlags = 0;
        ucType = 0xb3;
        vtable = DAT_142c52748;
        ActivateParentA.Construct();
        uiEnableParentID = 0;
        uiAttachRefID = 0;
        return this;
    }
};

class ExtraDataList
{
public:
    ExtraMissingRefIDs* GetOrCreateMissingIDExtra();
};

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
BSExtraData* ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);

// src: PC_PDB_2019 0x14008da30
ExtraMissingRefIDs* ExtraDataList::GetOrCreateMissingIDExtra()
{
    AllocationContextScope scope;
    scope.Enter(0x5e);

    ExtraMissingRefIDs* extra = static_cast<ExtraMissingRefIDs*>(ExtraDataList_GetExtraData(this, 0xb3));
    if (!extra)
    {
        ExtraMissingRefIDs* memory = static_cast<ExtraMissingRefIDs*>(AllocateExtra(sizeof(ExtraMissingRefIDs)));
        extra = memory ? memory->Construct() : 0;
        ExtraDataList_AddExtra(this, extra);
    }

    scope.Leave();
    return extra;
}
}   // namespace f4m_14008da30

// @f4 0x14008db30
// ExtraDataList::GetAshPileRef   extradatalist.cpp:9228
namespace f4m_14008db30 {
extern "C" {
    void* ExtraDataList_GetExtraData(void* a1, uint8_t type);
}

uint32_t* ExtraDataList_GetAshPileRef(void* a1, uint32_t* out)
{
    *out = 0;
    void* p = ExtraDataList_GetExtraData(a1, 0x85);
    if (p) *out = *(uint32_t*)((char*)p + 0x18);
    return out;
}
}   // namespace f4m_14008db30

// @f4 0x14008db60
// ExtraDataList::SetAshPileRef   extradatalist.cpp:9241
namespace f4m_14008db60 {
// src: PC_PDB_2019 0x14008db60

extern "C" {
    extern unsigned int _tls_index;
    extern char         DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    bool   BSPointerHandleManagerInterface_GetSmartPointer(void* handle, void* out);
    void*  ExtraDataList_GetExtraData(void* self, unsigned char type);
    void*  ExtraDataList_AddExtra(void* self, void* extra);
    bool   ExtraDataList_RemoveExtra(void* self, unsigned char type);
    void   MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
    void*  MemoryManager_Allocate(char* manager, size_t size, int align, bool init);
    void*  ExtraAshPileRef_ctor(void* extra);
}

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};
class TESObjectREFR {
public:
    char pad0[0x20];
    BSHandleRefObject m_refObject;
};

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle { public: unsigned int m_handle; };

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(BSPointerHandle const& other) : H(other) {}
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }
};

struct BSExtraData {
    void* vtbl;
    BSExtraData* next;
    unsigned short flags;
    unsigned char type;
    char pad13[5];
};

class ExtraAshPileRef {
public:
    char pad0[0x18];
    unsigned int ref;
};

class ExtraDataList {
public:
    char pad0[8];
    void* ExtraData;
    char pad10[0x18];
    void SetAshPileRef(BSPointerHandle<TESObjectREFR> ahRef) throw();
};

extern __declspec(thread) unsigned int etMemContextS;

struct AutoAllocContext {
    unsigned int prev;
    explicit AutoAllocContext(unsigned int ctx) : prev(etMemContextS) { etMemContextS = ctx; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

static inline void releaseRef(TESObjectREFR* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

void ExtraDataList::SetAshPileRef(BSPointerHandle<TESObjectREFR> ahRef) throw() // src: PC_PDB_2019 0x14008db60
{
    AutoAllocContext ctx(0x5e);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer(&ahRef, &spref);
    struct RefW { TESObjectREFR* p; };
    RefW refw = { spref };
    if (refw.p) {
        BSExtraData* extra = (BSExtraData*)ExtraDataList_GetExtraData(this, 0x85);
        if (!extra) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
            if (mem) {
                extra = (BSExtraData*)ExtraAshPileRef_ctor(mem);
            } else {
                extra = 0;
            }
            ExtraDataList_AddExtra(this, extra);
        }
        ((ExtraAshPileRef*)extra)->ref = *(unsigned int*)&ahRef;
        releaseRef(refw.p);
    } else {
        ExtraDataList_RemoveExtra(this, 0x85);
    }
}
}   // namespace f4m_14008db60

// @f4 0x14008dc80
// ExtraDataList::GetLinkedRef   extradatalist.cpp:9294
namespace f4m_14008dc80 {
struct Ref;
struct Obj;

extern void* DAT_142c52c80;

Obj* ExtraDataList_GetExtraData(Ref* self, uint8_t type);
void ExtraAliasInstanceArray_ForEachAlias(Obj* obj, void* finder);
Ref* ExtraLinkedRef_GetLinkedRef(Obj* obj, Ref* key, uint8_t flag);

struct LinkedRefFinder
{
    void* vtable;
    Ref* found;
    Ref* key;
};

Ref* ExtraDataList_GetLinkedRef(Ref* self, Ref* key, bool flag)
{
    Ref* result = nullptr;
    Obj* a = ExtraDataList_GetExtraData(self, 0x88);
    if (a)
    {
        LinkedRefFinder finder;
        finder.vtable = &DAT_142c52c80;
        finder.found = nullptr;
        finder.key = key;
        ExtraAliasInstanceArray_ForEachAlias(a, &finder);
        result = finder.found;
        if (result)
        {
            return result;
        }
    }
    Obj* b = ExtraDataList_GetExtraData(self, 0x50);
    if (b)
    {
        return ExtraLinkedRef_GetLinkedRef(b, key, flag);
    }
    return result;
}
}   // namespace f4m_14008dc80

// @f4 0x14008dd20
// ExtraDataList::GetIsLinkedTo   extradatalist.cpp:9379
namespace f4m_14008dd20 {
uint64_t ExtraDataList_GetExtraData(uint64_t, uint8_t);
uint64_t BSTArray_ForEach(uint64_t, uint64_t);

uint32_t ExtraDataList_GetIsLinkedTo(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint8_t localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState2 localState2;
    struct LocalHelperState3 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState3 localState3;
    uint8_t localState4;
    localState4 = 0;
    const uint64_t callResult1 = ExtraDataList_GetExtraData(arg1, 0x50);
    if (callResult1 == 0) {
        const uint8_t value3 = localState4;
        return static_cast<uint32_t>(value3);
    }
    localState2.value2 = arg2;
    localState2.value1 = reinterpret_cast<uintptr_t>(&localState4);
    localState2.value3 = arg3;
    localState3.value1 = reinterpret_cast<uintptr_t>(&localState2);
    localState1 = 1;
    localState3.value3 = reinterpret_cast<uintptr_t>(&localState1);
    localState3.value2 = callResult1;
    BSTArray_ForEach(callResult1 + 0x18, reinterpret_cast<uintptr_t>(&localState3));
    const uint8_t value11 = localState4;
    return static_cast<uint32_t>(value11);
}
}   // namespace f4m_14008dd20

// @f4 0x14008df50
// ExtraDataList::RemoveLinkedRefChild   extradatalist.cpp:9432
namespace f4m_14008df50 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H> class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    bool operator==(const BSPointerHandle& o) const throw() { return this->uiHandle == o.uiHandle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BGSKeyword;

template <uint32_t Bytes> class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;
    uint32_t bLocal : 1;
    union {
        void* heap;
        char local[Bytes];
    };

    void* GetData() const throw() { return bLocal ? (void*)local : heap; }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline T* GetData() const throw() { return (T*)Allocator::GetData(); }

    T& operator[](uint32_t i) const throw() { return GetData()[i]; }

    void RemoveAtSwap(uint32_t index) throw()
    {
        uint32_t count = 1;
        if (size - index - 1 < count)
            count = size - index - 1;
        uint32_t src = size - count;
        MoveItems(GetData(), index, src, count, sizeof(T));
        --size;
    }
};

struct BSExtraData
{
    virtual ~BSExtraData() throw();
    void DeleteThis() throw() { delete this; }
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class ExtraLinkedRefChildren : public BSExtraData
{
public:
    struct LinkedRefChild
    {
        BGSKeyword* pKeyword;
        ObjectRefHandle hChild;
    };

    BSTArray<LinkedRefChild, BSTSmallArrayHeapAllocator<16> > LinkedChildren;   // 0x18
};

class BaseExtraList
{
public:
    BSExtraData* pHead;
    void* pTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    void RemoveLinkedRefChild(ObjectRefHandle ahChild, BGSKeyword* apKeyword);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra

// src: PC_PDB_2019 0x14008df50
void ExtraDataList::RemoveLinkedRefChild(ObjectRefHandle ahChild, BGSKeyword* apKeyword)
{
    if (!ahChild.uiHandle)
        return;
    ScopedMemoryContext scope(0x5e);
    ExtraLinkedRefChildren* pExtra = (ExtraLinkedRefChildren*)GetByType(0x51);
    if (!pExtra)
        return;
    for (uint32_t i = 0; i < pExtra->LinkedChildren.size;)
    {
        if (pExtra->LinkedChildren[i].hChild == ahChild && (!apKeyword || pExtra->LinkedChildren[i].pKeyword == apKeyword))
            pExtra->LinkedChildren.RemoveAtSwap(i);
        else
            ++i;
    }
    if (!pExtra->LinkedChildren.size)
    {
        BSAutoWriteLock lock(&kExtraRWLock);
        BSExtraData* pOld = BaseExtraList_UnlinkExtra(&kExtraData, pExtra->ucType);
        if (pOld)
            pOld->DeleteThis();
    }
}
}   // namespace f4m_14008df50

// @f4 0x14008e0d0
// ExtraDataList::SetLinkedRefData   extradatalist.cpp:9327
namespace f4m_14008e0d0 {
// The thread-local allocation tag.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// The engine memory manager and its one-time-init state.  src: reasoned name
extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// Ensures the memory manager is initialised.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* memoryManager, uint32_t* state);

// Allocates a block from the memory manager.  src: reasoned name
extern "C" void* MemoryManager_Allocate(void* memoryManager, uint32_t size, uint32_t alignment, bool aligned);

// Looks an object up through the parent's lock.  src: reasoned name
extern "C" void* ExtraDataList_GetExtraData(void* self, uint8_t type);

// Builds a linked-reference object in the allocated block.  src: reasoned name
extern "C" void* ExtraLinkedRef_ctor(void* memory);

// Installs a linked reference on the parent.  src: reasoned name
extern "C" void ExtraDataList_AddExtra(void* self, void* object);

// Attaches data to the object.  src: reasoned name
extern "C" void ExtraLinkedRef_SetLinkedRef(void* object, void* data, void* source, bool flag);

// Saves the thread's allocation tag while the object is built.  src: reasoned name
struct TagScope {
    int32_t savedTag;
};

// Finds or creates the linked reference and attaches the payload.  src: reasoned name
void AttachLinkedReference(void* self, void* source, void* data, bool flag)
{
    TagScope scope;
    scope.savedTag = etMemContextS;
    etMemContextS = 0x5e;

    void* object = ExtraDataList_GetExtraData(self, 0x50);

    if (source != NULL) {
        if (object == NULL) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

            void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x40, 0, false);
            if (memory != NULL)
                object = ExtraLinkedRef_ctor(memory);
            else
                object = NULL;

            ExtraDataList_AddExtra(self, object);
        }

        ExtraLinkedRef_SetLinkedRef(object, data, source, flag);
    } else if (object != NULL) {
        ExtraLinkedRef_SetLinkedRef(object, data, NULL, flag);
    }

    etMemContextS = scope.savedTag;
}
}   // namespace f4m_14008e0d0

// @f4 0x14008e1d0
// ExtraDataList::SetLinkedRefsTransient   extradatalist.cpp:9354
namespace f4m_14008e1d0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_14008e1d0
{
    explicit ScopedMemoryContext_14008e1d0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14008e1d0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void SetLinkedRefsTransient(bool abVal);
};

class ExtraLinkedRef : public BSExtraData
{
public:
    ExtraLinkedRef() throw();
    char pad18[0x38 - 0x18];
    bool transient;     // 0x38
    char pad39[7];
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

// src: PC_PDB_2019 0x14008e1d0
void ExtraDataList::SetLinkedRefsTransient(bool abVal)
{
    ScopedMemoryContext_14008e1d0 scope(0x5e);
    ExtraLinkedRef* extra = (ExtraLinkedRef*)GetByType(0x50);
    if (abVal)
    {
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x40, 0, false);
            extra = memory ? new (memory) ExtraLinkedRef() : 0;
            ExtraDataList_AddExtra(this, extra);
        }
        extra->transient = true;
    }
    else if (extra)
    {
        extra->transient = false;
    }
}
}   // namespace f4m_14008e1d0

// @f4 0x14008e2c0
// ExtraDataList::CleanUpLinkedRefs   extradatalist.cpp:15939
namespace f4m_14008e2c0 {
struct RSSBaseExtraList
{
    uint8_t pad00[0x18];
};

struct RSSReadWriteLock
{
};

class ExtraDataList
{
public:
    uint8_t pad00[8];
    RSSBaseExtraList ExtraData;
    RSSReadWriteLock ExtraRWLock;
    void CleanUpLinkedRefs(TESObjectREFR* apOwner, bool abRemoveFromChildren);
};

struct RSSExtraData
{
    uint8_t pad00[0x12];
    uint8_t type;
    uint8_t pad13[5];
    uint32_t flags;
    uint8_t pad1c[4];
    void* data;
    uint8_t pad28[8];
    uint32_t count;
    uint8_t pad34[4];
};

// Small-array layout at child+0x18: flags word, inline/heap data pointer, count.
struct RefArray
{
    uint32_t flags;
    uint8_t pad0[4];
    void* data;
    uint8_t pad1[8];
    uint32_t count;
    uint8_t pad2[4];

    uint8_t* first() throw()
    {
        uint32_t n = count;
        if (!n) return 0;
        if (flags & 0x80000000) return (uint8_t*)&data;
        return (uint8_t*)data;
    }
    uint8_t* last() throw()
    {
        uint32_t n = count;
        if (!n) return 0;
        uint8_t* base = (flags & 0x80000000) ? (uint8_t*)&data : (uint8_t*)data;
        return base + ((uint64_t)n << 4);
    }
};

extern "C" {
    RSSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type) throw();
    void BSTArray_ForEach_2(void* array, void* functor) throw();
    uint32_t lambda_64c9473d_op_call(void* context, void* element) throw();
    void* BaseExtraList_UnlinkExtra(RSSBaseExtraList* list, uint8_t type) throw();
    void BSReadWriteLock_LockForWrite(RSSReadWriteLock* lock) throw();
    void BSReadWriteLock_UnlockWrite(RSSReadWriteLock* lock) throw();
}

struct IterSteps
{
    TESObjectREFR** owner;
    RSSExtraData* extra;
    bool* removed;
};

struct RSSGuard
{
    RSSReadWriteLock* pLock;
    explicit RSSGuard(RSSReadWriteLock& lock) throw() : pLock(&lock) { BSReadWriteLock_LockForWrite(pLock); }
    ~RSSGuard() throw() { if (pLock) BSReadWriteLock_UnlockWrite(pLock); }
};

// src: PC_PDB_2019 0x14008e2c0
void ExtraDataList::CleanUpLinkedRefs(TESObjectREFR* apOwner, bool abRemoveFromChildren) throw()
{
    RSSExtraData* linked = ExtraDataList_GetExtraData(this, 0x50);
    if (linked && apOwner)
    {
        TESObjectREFR* owner = apOwner;
        bool removed = false;
        IterSteps steps = { &owner, linked, &removed };
        BSTArray_ForEach_2(&linked->flags, &steps);

        RSSGuard guard(ExtraRWLock);
        void* extra = BaseExtraList_UnlinkExtra(&ExtraData, linked->type);
        if (extra)
        {
            void** vtbl = *(void***)extra;
            ((void (__fastcall*)(void*, int))vtbl[0])(extra, 1);
        }
    }

    if (abRemoveFromChildren)
    {
        RSSExtraData* child = ExtraDataList_GetExtraData(this, 0x51);
        if (child)
        {
            TESObjectREFR** ctx = &apOwner;
            RefArray* refs = (RefArray*)((uint8_t*)child + 0x18);
            uint8_t* begin = refs->first();
            uint8_t* end = refs->last();
            while (begin != end)
            {
                if (lambda_64c9473d_op_call(&ctx, begin) != 1)
                    break;
                begin += 0x10;
            }

            RSSGuard guard2(ExtraRWLock);
            void* extra = BaseExtraList_UnlinkExtra(&ExtraData, child->type);
            if (extra)
            {
                void** vtbl = *(void***)extra;
                ((void (__fastcall*)(void*, int))vtbl[0])(extra, 1);
            }
        }
    }
}
}   // namespace f4m_14008e2c0

// @f4 0x14008e440
// ExtraDataList::ForEachLinkedRefChild   extradatalist.cpp:16003
namespace f4m_14008e440 {
extern "C" void* ExtraDataList_GetExtraData(void* self, uint8_t id);
extern "C" void BSTArray_ForEach_3(void* p, void* arg);

void ExtraDataList_ForEachLinkedRefChild(void* self, void* arg)
{
    void* p = ExtraDataList_GetExtraData(self, 0x51);
    if (p) {
        void* copy = arg;
        BSTArray_ForEach_3((char*)p + 0x18, &copy);
    }
}
}   // namespace f4m_14008e440

// @f4 0x14008e480
// ExtraDataList::GetLinkedRefChild   extradatalist.cpp:9496
namespace f4m_14008e480 {
extern "C" void* ExtraDataList_GetExtraData(void* self, uint8_t id);
extern "C" void BSTArray_ForEach_3(void* p, void** arg);
extern "C" char DAT_142c52c98[];

struct Functor {
    void* vtbl;
    void* f8;
    void* f10;
    void* result;
};

void* ExtraDataList_GetLinkedRefChild(void* self, void* a, void* b)
{
    Functor f;
    f.vtbl = DAT_142c52c98;
    f.f8 = a;
    f.f10 = b;
    f.result = nullptr;
    void* p = ExtraDataList_GetExtraData(self, 0x51);
    if (p) {
        Functor* pf = &f;
        BSTArray_ForEach_3((char*)p + 0x18, (void**)&pf);
    }
    return f.result;
}
}   // namespace f4m_14008e480

// @f4 0x14008e780
// ExtraDataList::IsPowerLink   extradatalist.cpp:9546
namespace f4m_14008e780 {
struct Element { uint32_t formID; uint32_t linkType; };

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {
    Element* GetData() { return static_cast<Element*>(data); }
    uint32_t Size() const { return size; }
    Element* begin() { return !size ? 0 : GetData(); }
    Element* end() { return !size ? 0 : GetData() + size; }
};

struct ExtraPowerLinks : BSExtraData { Arr connections; };

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t aType);
    bool IsPowerLink(uint32_t aFormID) const;
};

// src: PC_PDB_2019 0x14008e780
bool ExtraDataList::IsPowerLink(uint32_t aFormID) const {
    ExtraPowerLinks* links = static_cast<ExtraPowerLinks*>(const_cast<ExtraDataList*>(this)->GetByType(0xD0));
    if (!links) return false;
    Element* first = links->connections.begin();
    Element* last = links->connections.end();
    for (; first != last; ++first) if (first->formID == aFormID) return true;
    return false;
}
}   // namespace f4m_14008e780

// @f4 0x14008e7f0
// ExtraDataList::GetActivateParentList   extradatalist.cpp:9624
namespace f4m_14008e7f0 {
extern "C" {
    void* ExtraDataList_GetExtraData(void* a1, uint8_t type);
}

void* ExtraDataList_GetActivateParentList(void* a1)
{
    void* p = ExtraDataList_GetExtraData(a1, 0x52);
    if (p) return (char*)p + 0x20;
    return 0;
}
}   // namespace f4m_14008e7f0

// @f4 0x14008e820
// ExtraDataList::GetActivateData   extradatalist.cpp:9631
namespace f4m_14008e820 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
extern void* op_new(unsigned __int64 aSize) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H> class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; return *this; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR
{
public:
    void* vfptr;
    char pad08[0xc];
    uint32_t formID;    // 0x14
    ObjectRefHandle GetHandle() throw();
};

struct REF_ACTIVATE_DATA
{
    ObjectRefHandle hActivateRef;
    float fDelay;
    REF_ACTIVATE_DATA() throw() : fDelay(0.0f) {}
    static void* operator new(size_t size) throw() { return op_new(size); }
};

class ExtraActivateRef : public BSExtraData
{
public:
    ExtraActivateRef() throw();
    REF_ACTIVATE_DATA* GetData(TESObjectREFR* apRef) throw();
    static void* operator new(size_t size) throw() { return op_new(size); }

    void* pad18;
    BSSimpleList<REF_ACTIVATE_DATA*> ParentList;    // 0x20
};

struct ActivateChild
{
    uint32_t uiFormID;
    float fDelay;
};

class ExtraActivateRefChildren : public BSExtraData
{
public:
    uint32_t uiCapacity : 31;    // 0x18
    uint32_t bLocal : 1;
    uint32_t pad1c;
    union {
        ActivateChild* pHeap;
        ActivateChild kLocal[1];
    };                           // 0x20
    uint32_t uiSize;             // 0x28

    __forceinline ActivateChild* GetData() throw() { return bLocal ? kLocal : pHeap; }
    ActivateChild& operator[](uint32_t i) throw() { return GetData()[i]; }
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    bool HasExtra(unsigned char acType) const throw();
    REF_ACTIVATE_DATA* GetActivateData(TESObjectREFR* apRef);
};

extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

static __forceinline BSSimpleList<REF_ACTIVATE_DATA*>* MakeNode(void* memory, REF_ACTIVATE_DATA* item) throw()
{
    BSSimpleList<REF_ACTIVATE_DATA*>* node = (BSSimpleList<REF_ACTIVATE_DATA*>*)memory;
    node->m_pkNext = 0;
    node->m_item = item;
    return node;
}

// src: PC_PDB_2019 0x14008e820
REF_ACTIVATE_DATA* ExtraDataList::GetActivateData(TESObjectREFR* apRef)
{
    REF_ACTIVATE_DATA* pData = 0;
    if (apRef)
    {
        ExtraActivateRef* pExtra = (ExtraActivateRef*)GetByType(0x52);
        if (pExtra)
            pData = pExtra->GetData(apRef);
        if (!pData && HasExtra(0xb3))
        {
            ScopedMemoryContext scope(0x5e);
            float fDelay = 0.0f;
            ExtraActivateRefChildren* pChildren = (ExtraActivateRefChildren*)GetByType(0xb3);
            uint32_t uiFormID = apRef->formID;
            bool bFound = false;
            for (uint32_t i = 0; i < pChildren->uiSize; ++i)
            {
                ActivateChild& rChild = pChildren->GetData()[i];
                if (rChild.uiFormID == uiFormID)
                {
                    i = pChildren->uiSize;
                    fDelay = rChild.fDelay;
                    bFound = true;
                }
            }
            if (bFound)
            {
                pData = new REF_ACTIVATE_DATA;
                pData->hActivateRef = apRef->GetHandle();
                pData->fDelay = fDelay;
                if (!pExtra)
                {
                    pExtra = new ExtraActivateRef;
                    ExtraDataList_AddExtra(this, pExtra);
                }
                BSSimpleList<REF_ACTIVATE_DATA*>* head = &pExtra->ParentList;
                if (head->m_item)
                {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x10, 0, false);
                    BSSimpleList<REF_ACTIVATE_DATA*>* node = memory ? MakeNode(memory, head->m_item) : 0;
                    node->m_pkNext = head->m_pkNext;
                    head->m_pkNext = node;
                }
                head->m_item = pData;
            }
        }
    }
    return pData;
}
}   // namespace f4m_14008e820

// @f4 0x14008ed20
// ExtraDataList::GetActivateDelay   extradatalist.cpp:9726
namespace f4m_14008ed20 {
extern "C" void* ExtraDataList_GetExtraData(void* self, uint8_t id);
extern "C" void* ExtraActivateRef_GetData(void* p, void* arg);

float ExtraDataList_GetActivateDelay(void* self, void* arg)
{
    float r = 0.0f;
    void* p = ExtraDataList_GetExtraData(self, 0x52);
    if (p) {
        void* q = ExtraActivateRef_GetData(p, arg);
        if (q) r = *(float*)((char*)q + 4);
    }
    return r;
}
}   // namespace f4m_14008ed20

// @f4 0x14008ef30
// ExtraDataList::IsActivateParentOnly   extradatalist.cpp:9772
namespace f4m_14008ef30 {
extern "C" const uint8_t* ExtraDataList_GetExtraData(const void* form, uint8_t type);

// src: reasoned name from the type 0x52 lookup and low-bit flag test.
bool HasType52Flag(const void* form)
{
    const uint8_t* data = ExtraDataList_GetExtraData(form, 0x52);
    if (data && (data[0x18] & 1))
        return true;
    return false;
}
}   // namespace f4m_14008ef30

// @f4 0x14008f050
// ExtraDataList::GetActivateRefChildren   extradatalist.cpp:9802
namespace f4m_14008f050 {
struct Extra14008f050 {
    uint8_t pad00[0x18];
    uint8_t data[8];   // 18
};
// Find the extra data of a type.
Extra14008f050* ExtraDataList_GetExtraData(void* list, uint8_t type);

// The data of the list's extra of type 0x53, or null.
void* ExtraDataList_GetActivateRefChildren(void* list)
{
    Extra14008f050* extra = ExtraDataList_GetExtraData(list, 0x53);
    return extra != NULL ? extra->data : NULL;
}
}   // namespace f4m_14008f050

// @f4 0x14008f080
// ExtraDataList::AddActivateRefChild   extradatalist.cpp:9810
namespace f4m_14008f080 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

template <int A, int B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H> class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; return *this; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle() throw();
};

struct ActivateRefChild
{
    ObjectRefHandle hChild;
    float fDelay;
    ActivateRefChild() throw() : fDelay(0.0f) {}
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }
};

class BSExtraData
{
public:
    void* vfptr;
    BSExtraData* next;
    uint32_t pad10;
    uint32_t pad14;
};

class ExtraActivateRefChildren : public BSExtraData
{
public:
    ExtraActivateRefChildren() throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }

    BSSimpleList<ActivateRefChild*> ChildList;    // 0x18
    void* pad28;
};

class ExtraDataList;
extern BSExtraData* ExtraDataList_GetExtraData(ExtraDataList const* self, unsigned char acType) throw();  // ExtraDataList::GetExtraData

class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    void AddActivateRefChild(TESObjectREFR* apChild);
};

static __forceinline BSSimpleList<ActivateRefChild*>* MakeNode(void* memory, ActivateRefChild* item) throw()
{
    BSSimpleList<ActivateRefChild*>* node = (BSSimpleList<ActivateRefChild*>*)memory;
    node->m_pkNext = 0;
    node->m_item = item;
    return node;
}

// src: PC_PDB_2019 0x14008f080
void ExtraDataList::AddActivateRefChild(TESObjectREFR* apChild)
{
    if (apChild)
    {
        ScopedMemoryContext scope(0x5e);
        ExtraActivateRefChildren* pExtra = (ExtraActivateRefChildren*)ExtraDataList_GetExtraData(this, 0x53);
        if (!pExtra)
        {
            pExtra = new ExtraActivateRefChildren;
            AddExtra(pExtra);
        }
        bool bFound = false;
        ObjectRefHandle hchild = apChild->GetHandle();
        BSSimpleList<ActivateRefChild*>* head = &pExtra->ChildList;
        BSSimpleList<ActivateRefChild*>* node = head;
        while (node && (node->m_pkNext || node->m_item) && !bFound)
        {
            if (node->m_item->hChild.uiHandle == hchild.uiHandle)
                bFound = true;
            node = node->m_pkNext;
        }
        if (!bFound)
        {
            ActivateRefChild* pChild = new ActivateRefChild;
            pChild->hChild = hchild;
            if (head->m_item)
            {
                void* memory = MemoryManagerAllocate(0x10);
                BSSimpleList<ActivateRefChild*>* newNode = memory ? MakeNode(memory, head->m_item) : 0;
                newNode->m_pkNext = head->m_pkNext;
                head->m_pkNext = newNode;
            }
            head->m_item = pChild;
        }
    }
}
}   // namespace f4m_14008f080

// @f4 0x14008f400
// ExtraDataList::SetActivateChildrenTimer   extradatalist.cpp:9882
namespace f4m_14008f400 {
extern "C" void* ExtraDataList_GetExtraData(void* owner, uint8_t type);

// src: reasoned name from the type lookup and float assignment
void SetType53ExtraDataValue(void* owner, float value)
{
    void* extraData = ExtraDataList_GetExtraData(owner, 0x53);
    if (extraData)
        *reinterpret_cast<float*>(static_cast<char*>(extraData) + 0x28) = value;
}
}   // namespace f4m_14008f400

// @f4 0x14008f430
// ExtraDataList::GetActivateChildrenTimer   extradatalist.cpp:9890
namespace f4m_14008f430 {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(const void* form, uint8_t type);
extern float DAT_142c4b1f0;
}

// src: reasoned name from the extra-data type and fallback value
float GetExtraData53Float(const void* form)
{
    const uint8_t* extra = ExtraDataList_GetExtraData(form, 0x53);
    if (extra)
        return *reinterpret_cast<const float*>(extra + 0x28);

    return DAT_142c4b1f0;
}
}   // namespace f4m_14008f430

// @f4 0x14008f460
// ExtraDataList::GetOpenCloseActivateRef   extradatalist.cpp:9592
namespace f4m_14008f460 {
extern "C" {
    void* ExtraDataList_GetExtraData(void* a1, uint8_t type);
}

uint32_t* ExtraDataList_GetOpenCloseActivateRef(void* a1, uint32_t* out)
{
    *out = 0;
    void* p = ExtraDataList_GetExtraData(a1, 0x68);
    if (p) *out = *(uint32_t*)((char*)p + 0x18);
    return out;
}
}   // namespace f4m_14008f460

// @f4 0x14008f490
// ExtraDataList::SetOpenCloseActivateRef   extradatalist.cpp:9605
namespace f4m_14008f490 {
// src: PC_PDB_2019 0x14008f490 (Shared/ExtraData/ExtraDataList.cpp)
// ExtraDataList::SetOpenCloseActivateRef: stores the handle of the reference that opens or closes this one in the
// list's ExtraOpenCloseActivateRef (creating it when missing), or removes that extra when the handle is not valid.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther) { uiHandle = arOther.uiHandle; return *this; }

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, Manager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kOpenCloseActivateRef = 0x68
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    BSExtraData(EXTRA_DATA_TYPE aeType) : pNext(0), usFlags(0), eType((uint8_t)aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    BSExtraData* pNext;      // 08
    uint16_t usFlags;        // 10
    uint8_t eType;           // 12
};

// src: PC_PDB_2019 (ExtraOpenCloseActivateRef)
class ExtraOpenCloseActivateRef : public BSExtraData
{
public:
    ExtraOpenCloseActivateRef() : BSExtraData(kOpenCloseActivateRef) {}
    virtual ~ExtraOpenCloseActivateRef();

    BSPointerHandle<TESObjectREFR> hActivateRef;   // 18
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetOpenCloseActivateRef(BSPointerHandle<TESObjectREFR> ahRef) throw();

    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x14008f490
void ExtraDataList::SetOpenCloseActivateRef(BSPointerHandle<TESObjectREFR> ahRef) throw()
{
    MemoryContextScope scope(0x5e);
    TESObjectREFR* pRef;
    {
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
        pRef = spRef;
    }
    if (pRef)
    {
        ExtraOpenCloseActivateRef* pExtra = (ExtraOpenCloseActivateRef*)ExtraDataList_GetExtraData(this, kOpenCloseActivateRef);
        if (!pExtra)
        {
            pExtra = new ExtraOpenCloseActivateRef();
            AddExtra(pExtra);
        }
        pExtra->hActivateRef = ahRef;
    }
    else
    {
        RemoveExtra(kOpenCloseActivateRef);
    }
}
}   // namespace f4m_14008f490

// @f4 0x14008f5c0
// ExtraDataList::GetSayToExtra   extradatalist.cpp:14756
namespace f4m_14008f5c0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kSayToTopicInfo and the locked ExtraDataList lookup.
BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list)
{
    const unsigned char sayToTopicInfoType = 0x71;
    return ExtraDataList_GetExtraData(list, sayToTopicInfoType);
}
}   // namespace f4m_14008f5c0

// @f4 0x14008f5d0
// ExtraDataList::GetLevCreaMultiplier   extradatalist.cpp:10774
namespace f4m_14008f5d0 {
extern "C" {
void* ExtraDataList_GetExtraData(void* owner, uint8_t type);
float ExtraLevCreaModifier_GetMultiplier(void* entry);
uint32_t ExtraLevCreaModifier_GetAllBelowForce(void* entry);
}

// src: reasoned name from the type-specific lookup and default outputs.
void GetType30EntryValues(void* owner, float* value, uint32_t* data)
{
    *value = 1.0f;
    *data = 0;
    void* entry = ExtraDataList_GetExtraData(owner, 0x1e);
    if (entry) {
        *value = ExtraLevCreaModifier_GetMultiplier(entry);
        *data = ExtraLevCreaModifier_GetAllBelowForce(entry);
    }
}
}   // namespace f4m_14008f5d0

// @f4 0x14008f630
// ExtraDataList::GetLevCreaModifier   extradatalist.cpp:10788
namespace f4m_14008f630 {
extern "C" {
    void* ExtraDataList_GetExtraData(void* a1, uint8_t type);
}

uint32_t ExtraDataList_GetLevCreaModifier(void* a1)
{
    void* p = ExtraDataList_GetExtraData(a1, 0x1e);
    if (p) return *(uint32_t*)((char*)p + 0x18);
    return 4;
}
}   // namespace f4m_14008f630

// @f4 0x14008f660
// ExtraDataList::SetLevCreaModifier   extradatalist.cpp:10795
namespace f4m_14008f660 {
// src: PC_PDB_2019 0x14008f660

struct MemoryManager;
class ExtraDataList;

// The level-modifier extra (type 0x1e) of a levelled creature.
struct ExtraLevCreaModifier
{
    void* vtable;
    void* next;
    uint8_t type;
    uint32_t flags;
    int32_t iModifier;
};

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

ExtraLevCreaModifier* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);   // ExtraDataList::GetByType
bool ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type);                    // ExtraDataList::RemoveExtra
void* ExtraDataList_AddExtra(ExtraDataList* list, ExtraLevCreaModifier* extra);    // ExtraDataList::AddExtra
ExtraLevCreaModifier* ExtraLevCreaModifier_ctor(void* memory);                        // ExtraLevCreaModifier::ExtraLevCreaModifier
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

enum { LEV_CREA_MODIFIER_NONE = 4 };

// Stores the levelled-creature modifier in the list, removing the record for the "none" value.
void ExtraDataList_SetLevCreaModifier(ExtraDataList* list, int32_t aiVal)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (aiVal != LEV_CREA_MODIFIER_NONE)
    {
        ExtraLevCreaModifier* extra = ExtraDataList_GetExtraData(list, 0x1e);
        if (extra)
        {
            extra->iModifier = aiVal;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraLevCreaModifier));
            extra = memory ? ExtraLevCreaModifier_ctor(memory) : 0;
            extra->iModifier = aiVal;
            ExtraDataList_AddExtra(list, extra);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra(list, 0x1e);
    }
    scope.Leave();
}
}   // namespace f4m_14008f660

// @f4 0x14008f740
// ExtraDataList::SetNoRumors   extradatalist.cpp:10819
namespace f4m_14008f740 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct Extra_14008f740
{
    Extra_14008f740* ExtraHasNoRumors_ctor(uint8_t value) throw(); // constructor

    uint8_t unk00[0x18];
    uint8_t value; // 0x18
    uint8_t unk19[7];
};

struct Owner_14008f740
{
    Extra_14008f740* ExtraDataList_GetExtraData(uint8_t type) throw();
    void             ExtraDataList_AddExtra(Extra_14008f740* extra) throw();
    void             ExtraDataList_SetNoRumors(uint8_t value);
};

// Sets the value of the owner's type-0x4D extra data, adding the extra data when it is missing.
void Owner_14008f740::ExtraDataList_SetNoRumors(uint8_t value)
{
    MemoryContextScope scope(0x5E);
    Extra_14008f740* extra = ExtraDataList_GetExtraData(0x4D);
    if (extra)
    {
        extra->value = value;
    }
    else
    {
        Extra_14008f740* created = static_cast<Extra_14008f740*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(Extra_14008f740), 0, false));
        ExtraDataList_AddExtra(created ? created->ExtraHasNoRumors_ctor(value) : NULL);
    }
}
}   // namespace f4m_14008f740

// @f4 0x14008f800
// ExtraDataList::ClearRumorsExtra   extradatalist.cpp:10836
namespace f4m_14008f800 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kNoRumors type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveNoRumorsExtraData(ExtraDataList* list)
{
    const unsigned char noRumorsType = 0x4d;
    return ExtraDataList_RemoveExtra(list, noRumorsType);
}
}   // namespace f4m_14008f800

// @f4 0x14008f820
// ExtraDataList::GetLevCreaOriginalBase   extradatalist.cpp:10854
namespace f4m_14008f820 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetLevCreaOriginalBase(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x2d);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_14008f820

// @f4 0x14008f850
// ExtraDataList::GetLevCreaTemplate   extradatalist.cpp:10863
namespace f4m_14008f850 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetLevCreaTemplate(void* a, uint32_t idx)
{
    void* r = ExtraDataList_GetExtraData(a, 0x2d);
    if (r) return *(void**)((char*)r + (uint64_t)idx * 8 + 0x20);
    return nullptr;
}
}   // namespace f4m_14008f850

// @f4 0x14008f990
// ExtraDataList::GetDetachTime   extradatalist.cpp:10897
namespace f4m_14008f990 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
uint32_t ExtraDataList_GetDetachTime(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0xa);
    if (r) return *(uint32_t*)((char*)r + 0x18);
    return 0;
}
}   // namespace f4m_14008f990

// @f4 0x14008f9c0
// ExtraDataList::SetDetachTime   extradatalist.cpp:10905
namespace f4m_14008f9c0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_14008f9c0
{
    explicit ScopedMemoryContext_14008f9c0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14008f9c0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Entry_14008f9c0
{
    char pad00[0x18];
    uint32_t value;         // 0x18
    uint32_t pad1c;
};

struct Table_14008f9c0
{
    Entry_14008f9c0* ExtraDataList_GetExtraData(uint8_t key) throw();
    void ExtraDataList_AddExtra(Entry_14008f9c0* entry) throw();
    void ExtraDataList_RemoveExtra(uint8_t key) throw();

    void ExtraDataList_SetDetachTime(uint32_t value) throw();
};

Entry_14008f9c0* ExtraDetachTime_ctor(Entry_14008f9c0* self) throw();

void Table_14008f9c0::ExtraDataList_SetDetachTime(uint32_t value) throw()
{
    ScopedMemoryContext_14008f9c0 scope(0x5e);
    if (value != 0)
    {
        Entry_14008f9c0* entry = ExtraDataList_GetExtraData(0xa);
        if (entry)
        {
            entry->value = value;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            Entry_14008f9c0* memory = (Entry_14008f9c0*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
            Entry_14008f9c0* node = memory ? ExtraDetachTime_ctor(memory) : 0;
            node->value = value;
            ExtraDataList_AddExtra(node);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra(0xa);
    }
}
}   // namespace f4m_14008f9c0

// @f4 0x14008fb90
// ExtraDataList::GetSceneExtra   extradatalist.cpp:10762
namespace f4m_14008fb90 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetSceneExtra(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x92);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_14008fb90

// @f4 0x14008fbc0
// ExtraDataList::AddBadPositionExtra   extradatalist.cpp:15714
namespace f4m_14008fbc0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_14008fbc0
{
    explicit ScopedMemoryContext_14008fbc0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14008fbc0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSExtraData
{
    BSExtraData() throw() : next(0), pad10(0) {}
    virtual void v0();
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
};

class ExtraBadPosition : public BSExtraData
{
public:
    ExtraBadPosition() throw() { type = 0x93; }
    virtual void v0();
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void ExtraDataList_AddExtra(BSExtraData* node) throw();

    void ExtraDataList_AddBadPositionExtra() throw();
};

void ExtraDataList::ExtraDataList_AddBadPositionExtra() throw()
{
    ScopedMemoryContext_14008fbc0 scope(0x5e);
    if (!GetByType(0x93))
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false);
        BSExtraData* node = memory ? new (memory) ExtraBadPosition() : 0;
        ExtraDataList_AddExtra(node);
    }
}
}   // namespace f4m_14008fbc0

// @f4 0x14008fc80
// ExtraDataList::RemoveBadPositionExtra   extradatalist.cpp:15727
namespace f4m_14008fc80 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kBadPosition type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveBadPositionExtraData(ExtraDataList* list)
{
    const unsigned char badPositionType = 0x93;
    return ExtraDataList_RemoveExtra(list, badPositionType);
}
}   // namespace f4m_14008fc80

// @f4 0x14008fca0
// ExtraDataList::GetPoisonExtra   extradatalist.cpp:6307
namespace f4m_14008fca0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPoison and the locked ExtraDataList lookup.
BSExtraData* GetPoisonExtraData(const ExtraDataList* list)
{
    const unsigned char poisonType = 0x3e;
    return ExtraDataList_GetExtraData(list, poisonType);
}
}   // namespace f4m_14008fca0

// @f4 0x14008fcb0
// ExtraDataList::GetPoison   extradatalist.cpp:6293
namespace f4m_14008fcb0 {
class ExtraDataList;
class BSExtraData;
class AlchemyItem;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
AlchemyItem* ExtraPoison_QPoison(const BSExtraData* poison);

// src: CommonLibF4 kPoison and the caller that caches the applied poison.
AlchemyItem* GetAppliedPoison(const ExtraDataList* list)
{
    const unsigned char poisonType = 0x3e;
    BSExtraData* poison = ExtraDataList_GetExtraData(list, poisonType);
    return poison ? ExtraPoison_QPoison(poison) : 0;
}
}   // namespace f4m_14008fcb0

// @f4 0x14008fdf0
// ExtraDataList::GetPoisonDoses   extradatalist.cpp:6300
namespace f4m_14008fdf0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
uint32_t ExtraDataList_GetPoisonDoses(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x3e);
    if (r) return *(uint32_t*)((char*)r + 0x18);
    return 0;
}
}   // namespace f4m_14008fdf0

// @f4 0x14008fe20
// ExtraDataList::GetSpellEffectLight   extradatalist.cpp:5929
namespace f4m_14008fe20 {
extern "C" {
uint8_t* ExtraDataList_GetExtraData(void* object, uint8_t type);
void REFR_LIGHT_op_assign(void* output, const void* value);
}

// src: reasoned name
bool TryCopyType63Value(void* object, void* output)
{
    uint8_t* entry = ExtraDataList_GetExtraData(object, 0x3f);
    if (entry)
        REFR_LIGHT_op_assign(output, entry + 0x18);
    return entry != 0;
}
}   // namespace f4m_14008fe20

// @f4 0x14008fe60
// ExtraDataList::SetSpellEffectLight   extradatalist.cpp:6568
namespace f4m_14008fe60 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_14008fe60
{
    explicit ScopedMemoryContext_14008fe60(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14008fe60() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct REFR_LIGHT
{
    REFR_LIGHT& operator=(const REFR_LIGHT& other) throw();

    void* spLight;      // 0x00
    void* spBSLight;    // 0x08
    float fWantDimmer;  // 0x10
};

struct BSExtraData
{
    char pad00[0x12];
    uint8_t type;       // 0x12
    char pad13[0x5];
};

class ExtraLight : public BSExtraData
{
public:
    ExtraLight(const REFR_LIGHT& lightData) throw();

    REFR_LIGHT LightData;   // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    ExtraLight* SetSpellEffectLight(const REFR_LIGHT& arLightData);
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

// src: PC_PDB_2019 0x14008fe60
ExtraLight* ExtraDataList::SetSpellEffectLight(const REFR_LIGHT& arLightData)
{
    ScopedMemoryContext_14008fe60 scope(0x5e);
    ExtraLight* extra = (ExtraLight*)GetByType(0x3f);
    if (extra)
    {
        extra->LightData = arLightData;
    }
    else
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
        extra = memory ? new (memory) ExtraLight(arLightData) : 0;
        extra->type = 0x3f;
        ExtraDataList_AddExtra(this, extra);
    }
    return extra;
}
}   // namespace f4m_14008fe60

// @f4 0x14008ff50
// ExtraDataList::GetSpawnContainer   extradatalist.cpp:10997
namespace f4m_14008ff50 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
extern "C" uint32_t BSUntypedPointerHandle_hNull;
void* ExtraDataList_GetSpawnContainer(void* a, uint32_t* out)
{
    *out = BSUntypedPointerHandle_hNull;
    void* r = ExtraDataList_GetExtraData(a, 0x43);
    if (r) *out = *(uint32_t*)((char*)r + 0x18);
    return out;
}
}   // namespace f4m_14008ff50

// @f4 0x14008ff90
// ExtraDataList::SetSpawnContainer   extradatalist.cpp:11010
namespace f4m_14008ff90 {
struct MemoryManager;
struct ExtraDataList;

struct ExtraReference
{
    const void* dispatch;
    ExtraReference* next;
    uint16_t flags;
    uint8_t type;
    uint32_t state;
    uint32_t handle;
};

extern __declspec(thread) int32_t etMemContextS;
extern const uint32_t BSUntypedPointerHandle_hNull;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraReference* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraReference* extra);
ExtraReference* ExtraSpawnContainer_ctor(void* storage);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

inline ExtraReference* SetReferenceHandle(ExtraReference* extra, const uint32_t& handle)
{
    extra->handle = handle;
    return extra;
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetSpawnContainer(ExtraDataList* list, const uint32_t& handle)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    const uint8_t recordType = 0x43;
    if (handle != BSUntypedPointerHandle_hNull)
    {
        ExtraReference* extra = ExtraDataList_GetExtraData(list, recordType);
        if (extra)
        {
            extra->handle = handle;
        }
        else
        {
            void* storage = AllocateExtra(sizeof(ExtraReference));
            ExtraDataList_AddExtra(list, SetReferenceHandle(storage ? ExtraSpawnContainer_ctor(storage) : 0, handle));
        }
    }
    else
    {
        ExtraDataList_RemoveExtra(list, recordType);
    }
    scope.Leave();
}
}   // namespace f4m_14008ff90

// @f4 0x140090080
// ExtraDataList::GetAcousticParent   extradatalist.cpp:11034
namespace f4m_140090080 {
class BSExtraData;
class ExtraDataList;
uint8_t * ExtraDataList_GetAcousticParent(uint8_t *self, uint8_t *a1);
class ExtraDataList {
public:
    BSExtraData * GetExtraData(unsigned char) const;
};

extern uint32_t BSUntypedPointerHandle_hNull;

uint8_t * ExtraDataList_GetAcousticParent(uint8_t *self, uint8_t *a1)
{
    struct { uint32_t v; } w_v1;
    uint8_t *v2;

    w_v1.v = BSUntypedPointerHandle_hNull;
    v2 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData(0xbc)));
    if (v2 != (uint8_t *)0x0) {
        *(uint32_t *)a1 = *(uint32_t *)(v2 + 0x18);
        return a1;
    }
    *(uint32_t *)a1 = w_v1.v;
    return a1;
}
}   // namespace f4m_140090080

// @f4 0x1400901c0
// ExtraDataList::GetEncounterZone   extradatalist.cpp:11069
namespace f4m_1400901c0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetEncounterZone(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x70);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_1400901c0

// @f4 0x140090360
// ExtraDataList::GetLocation   extradatalist.cpp:11105
namespace f4m_140090360 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetLocation(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x89);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_140090360

// @f4 0x140090470
// ExtraDataList::GetEditorLocation   extradatalist.cpp:11132
namespace f4m_140090470 {
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetEditorLocation(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0xe);
    if (p)
        return *(void**)((char*)p + 0x30);
    return 0;
}
}   // namespace f4m_140090470

// @f4 0x1400905d0
// ExtraDataList::GetEmittanceSource   extradatalist.cpp:11159
namespace f4m_1400905d0 {
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetEmittanceSource(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x63);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_1400905d0

// @f4 0x140090600
// ExtraDataList::SetEmittanceSource   extradatalist.cpp:11167
namespace f4m_140090600 {
extern __declspec(thread) int32_t etMemContextS;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// The 0x20-byte entry kept for the tag: its payload pointer sits at 0x18.
struct TagEntry_140090600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

TagEntry_140090600* ExtraEmittanceSource_ctor(void* memory);
void ExtraDataList_AddExtra(void* owner, TagEntry_140090600* entry);
void ExtraDataList_RemoveExtra(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_140090600 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetEmittanceSource(void* owner, void* payload)
{
    AllocationContext_140090600 scope;
    scope.Enter(0x5e);
    if (payload) {
        TagEntry_140090600* entry = (TagEntry_140090600*)ExtraDataList_GetExtraData(owner, 0x63);
        if (entry) {
            entry->payload = payload;
        } else {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
            TagEntry_140090600* created = memory ? ExtraEmittanceSource_ctor(memory) : 0;
            created->payload = payload;
            ExtraDataList_AddExtra(owner, created);
        }
    } else {
        ExtraDataList_RemoveExtra(owner, 0x63);
    }
    scope.Leave();
}
}   // namespace f4m_140090600

// @f4 0x1400906e0
// ExtraDataList::GetMultiBoundRef   extradatalist.cpp:11191
namespace f4m_1400906e0 {
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetMultiBoundRef(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x60);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_1400906e0

// @f4 0x140090710
// ExtraDataList::SetMultiBoundRef   extradatalist.cpp:11199
namespace f4m_140090710 {
extern __declspec(thread) uint32_t etMemContextS;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct BSExtraData
{
    void* vtable;
    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
};

class TESObjectREFR;

// src: RTTI
struct ExtraMultiBoundRef : BSExtraData
{
    TESObjectREFR* multiBoundRef;

    ExtraMultiBoundRef* ExtraMultiBoundRef_ctor();
};

struct SavedContext
{
    uint32_t value;
};

class ExtraDataList
{
public:
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type);
    void ExtraDataList_AddExtra(BSExtraData* data);
    void ExtraDataList_RemoveExtra(uint8_t type);

    void ExtraDataList_SetMultiBoundRef(TESObjectREFR* ref);
};

// Sets the multibound reference extra data, creating it when missing; a null reference removes it.
void ExtraDataList::ExtraDataList_SetMultiBoundRef(TESObjectREFR* ref)
{
    SavedContext saved = {etMemContextS};
    etMemContextS = 0x5e;
    if (ref)
    {
        ExtraMultiBoundRef* extra = static_cast<ExtraMultiBoundRef*>(ExtraDataList_GetExtraData(0x60));
        if (extra)
        {
            extra->multiBoundRef = ref;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = DAT_1438cc980.Allocate(sizeof(ExtraMultiBoundRef), 0, false);
            extra = memory ? static_cast<ExtraMultiBoundRef*>(memory)->ExtraMultiBoundRef_ctor() : 0;
            extra->multiBoundRef = ref;
            ExtraDataList_AddExtra(extra);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra(0x60);
    }
    etMemContextS = saved.value;
}
}   // namespace f4m_140090710

// @f4 0x1400907f0
// ExtraDataList::GetMultiBoundData   extradatalist.cpp:11223
namespace f4m_1400907f0 {
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetMultiBoundData(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x5f);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_1400907f0

// @f4 0x140090820
// ExtraDataList::SetMultiBoundData   extradatalist.cpp:11231
namespace f4m_140090820 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void FreeDefaultAlignedAllocation(void* p) throw();

struct ScopedMemoryContext_140090820
{
    explicit ScopedMemoryContext_140090820(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140090820() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSExtraData
{
    char pad00[0x18];
    void* value;            // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void ExtraDataList_AddExtra(BSExtraData* node) throw();
    void ExtraDataList_RemoveExtra(uint8_t key) throw();

    void ExtraDataList_SetMultiBoundData(void* value) throw();
};

BSExtraData* ExtraMultiBoundData_ctor(void* self) throw();

void ExtraDataList::ExtraDataList_SetMultiBoundData(void* value) throw()
{
    ScopedMemoryContext_140090820 scope(0x5e);
    if (value != 0)
    {
        BSExtraData* extra = GetByType(0x5f);
        if (extra)
        {
            if (extra->value)
                FreeDefaultAlignedAllocation(extra->value);
            extra->value = value;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
            BSExtraData* node = memory ? ExtraMultiBoundData_ctor(memory) : 0;
            node->value = value;
            ExtraDataList_AddExtra(node);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra(0x5f);
    }
}
}   // namespace f4m_140090820

// @f4 0x140090b10
// ExtraDataList::GetOcclusionShape   extradatalist.cpp:11290
namespace f4m_140090b10 {
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetOcclusionShape(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x6d);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_140090b10

// @f4 0x140091060
// ExtraDataList::GetLinkedPlaneRef   extradatalist.cpp:10171
namespace f4m_140091060 {
void* ExtraDataList_GetExtraData(void*, uint8_t);

uint32_t* ExtraDataList_GetLinkedPlaneRef(void* self, uint32_t* out, int idx)
{
    *out = 0;
    void* p = ExtraDataList_GetExtraData(self, 0x72);
    if (p) {
        uint32_t* arr = *(uint32_t**)((char*)p + 0x18);
        if (arr)
            *out = arr[idx];
    }
    return out;
}
}   // namespace f4m_140091060

// @f4 0x1400911f0
// ExtraDataList::GetOcclusionPlaneLinkedRefData   extradatalist.cpp:10165
namespace f4m_1400911f0 {
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetOcclusionPlaneLinkedRefData(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x72);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_1400911f0

// @f4 0x140091330
// ExtraDataList::GetPortalLinkedRoomRef   extradatalist.cpp:10438
namespace f4m_140091330 {
// src: reasoned name (reads the value at an index of a form's value list).

extern "C" void* ExtraDataList_GetExtraData(void* form, char type);

extern "C" int32_t BSUntypedPointerHandle_hNull;

struct ValueList
{
    uint8_t m_auPad00[0x18];
    int32_t* m_pValues;  // 0x18
};

int32_t* ExtraDataList_GetPortalLinkedRoomRef(void* form, int32_t* result, int32_t index)
{
    ValueList* list = (ValueList*)ExtraDataList_GetExtraData(form, 0x73);
    int32_t* value;
    if (list && list->m_pValues)
        value = &list->m_pValues[index];
    else
        value = &BSUntypedPointerHandle_hNull;
    *result = *value;
    return result;
}
}   // namespace f4m_140091330

// @f4 0x140091520
// ExtraDataList::GetRoomLinkedRoomRefList   extradatalist.cpp:10244
namespace f4m_140091520 {
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetRoomLinkedRoomRefList(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        if (q)
            return (char*)q + 0x10;
    }
    return 0;
}
}   // namespace f4m_140091520

// @f4 0x140091680
// ExtraDataList::GetRoomLinkedPortalRefList   extradatalist.cpp:10304
namespace f4m_140091680 {
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetRoomLinkedPortalRefList(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        if (q)
            return q;
    }
    return 0;
}
}   // namespace f4m_140091680

// @f4 0x1400917c0
// ExtraDataList::RemoveRoomLinkedPortalRef   extradatalist.cpp:10502
namespace f4m_1400917c0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1400917c0
{
    explicit ScopedMemoryContext_1400917c0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1400917c0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSExtraData
{
    char pad00[0x18];
    void* value;            // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

void BSSimpleList_Remove(void* value, void* target, uint64_t a, uint64_t b) throw();

void ExtraDataList_RemoveRoomLinkedPortalRef(ExtraDataList* list, void* target)
{
    ScopedMemoryContext_1400917c0 scope(0x5e);
    BSExtraData* extra = list->GetByType(0x77);
    if (extra && extra->value)
        BSSimpleList_Remove(extra->value, target, 0, 0);
}
}   // namespace f4m_1400917c0

// @f4 0x140091920
// ExtraDataList::GetRoomIsLinked   extradatalist.cpp:10514
namespace f4m_140091920 {
class BSExtraData;
class ExtraDataList;
uint8_t ExtraDataList_GetRoomIsLinked(uint8_t *self,int *a2);
class ExtraDataList {
public:
    BSExtraData * GetExtraData(unsigned char) const;
};

uint8_t ExtraDataList_GetRoomIsLinked(uint8_t *self,int *a2)
{
    uint8_t *v1;
    int *v2;

    v1 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData('w')));
    if ((v1 == (uint8_t *)0x0) || (*(int64_t *)(v1 + 0x18) == 0)) {
        return false;
    }
    v2 = (int *)(*(int64_t *)(v1 + 0x18) + 0x10);
    if (v2 != (int *)0x0) {
        do {
            if (*v2 == *a2) break;
            v2 = *(int **)(v2 + 2);
        } while (v2 != (int *)0x0);
    }
    return v2 != (int *)0x0;
}
}   // namespace f4m_140091920

// @f4 0x140091970
// ExtraDataList::GetRoomIsMaster   extradatalist.cpp:10326
namespace f4m_140091970 {
void* ExtraDataList_GetExtraData(void*, uint8_t);

bool ExtraDataList_GetRoomIsMaster(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x77);
    if (p) {
        char* q = (char*)*(void**)((char*)p + 0x18);
        if (*(uint8_t*)(q + 0x20) == 0) {
            if (*(void**)(q + 0x18) != nullptr || *(uint32_t*)(q + 0x10) != 0)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_140091970

// @f4 0x1400919b0
// ExtraDataList::SetRoomIsMaster   extradatalist.cpp:10334
namespace f4m_1400919b0 {
void* ExtraDataList_GetExtraData(void*, uint8_t);

void ExtraDataList_SetRoomIsMaster(void* self, uint8_t b)
{
    void* p = ExtraDataList_GetExtraData(self, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        *(uint8_t*)((char*)q + 0x20) = (b != 0);
    }
}
}   // namespace f4m_1400919b0

// @f4 0x1400919e0
// ExtraDataList::GetMasterRoom   extradatalist.cpp:10400
namespace f4m_1400919e0 {
class ObjectRefHandle {
public:
    ObjectRefHandle() : value(0) {}

    uint32_t value;
};

struct ExtraRefChainData {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t headHandle;
    uint32_t pad14;
    void* nextNode;
    uint8_t isTerminal;
};

struct ExtraRefChain {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ExtraRefChainData* data;
};

struct ScrapBTreeNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* firstChild;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t keyCount;
    uint32_t unk6C;
    uint64_t unk70;
    uint64_t unk78;
};

struct ScrapHandleSet {
    void* scrapHeap;
    uint32_t size;
    uint32_t capacity;
    ScrapBTreeNode* root;
    void* freeList;
};

class ExtraDataList {
public:
    // src: reasoned name
    ObjectRefHandle FindTerminalRefHandle();
};

extern ExtraRefChain* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
extern void BSTObjectArenaScrapAllocBase_ctor(ScrapHandleSet* set);
extern ScrapBTreeNode* BSTObjectArenaScrapAlloc_Allocate(ScrapHandleSet* set, uint32_t bytes);
extern ObjectRefHandle GetMasterRoomRecurse(ExtraDataList* list, ScrapHandleSet* visited);
extern void BSTBTreePolicy_dtor(ScrapHandleSet* set);

// Walks the extra-data 0x77 reference chain with a scrap-allocated visited set
// and returns the first terminal reference handle, or an empty handle if none.
// src: reasoned name
ObjectRefHandle ExtraDataList::FindTerminalRefHandle() {
    ObjectRefHandle result;
    ExtraRefChain* extra = ExtraDataList_GetExtraData(this, 0x77);
    if (extra) {
        ExtraRefChainData* data = extra->data;
        if (!data->isTerminal && (data->nextNode != nullptr || data->headHandle != 0)) {
            ScrapHandleSet visited;
            BSTObjectArenaScrapAllocBase_ctor(&visited);
            visited.size = 0;
            visited.capacity = 8;
            visited.root = nullptr;
            visited.freeList = nullptr;
            ScrapBTreeNode* rootNode = BSTObjectArenaScrapAlloc_Allocate(&visited, 0x80);
            rootNode->keyCount = 0;
            rootNode->firstChild = nullptr;
            visited.root = rootNode;
            result = GetMasterRoomRecurse(this, &visited);
            BSTBTreePolicy_dtor(&visited);
        }
    }
    return result;
}
}   // namespace f4m_1400919e0

// @f4 0x140091a90
// ExtraDataList::GetRoomLightingTemplate   extradatalist.cpp:10289
namespace f4m_140091a90 {
void* ExtraDataList_GetExtraData(void*, uint8_t);
void* ExtraDataList_GetRoomLightingTemplate(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        if (q)
            return *(void**)((char*)q + 0x28);
    }
    return nullptr;
}
}   // namespace f4m_140091a90

// @f4 0x140091ac0
// ExtraDataList::GetRoomImageSpace   extradatalist.cpp:10296
namespace f4m_140091ac0 {
void* ExtraDataList_GetExtraData(void*, uint8_t);
void* ExtraDataList_GetRoomImageSpace(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        if (q)
            return *(void**)((char*)q + 0x30);
    }
    return nullptr;
}
}   // namespace f4m_140091ac0

// @f4 0x140091d70
// ExtraDataList::GetPortalLinkedRefData   extradatalist.cpp:10216
namespace f4m_140091d70 {
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetPortalLinkedRefData(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x73);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140091d70

// @f4 0x140091eb0
// ExtraDataList::GetRoomLinkedRefData   extradatalist.cpp:10312
namespace f4m_140091eb0 {
void* ExtraDataList_GetExtraData(void*, uint8_t);
void* ExtraDataList_GetRoomLinkedRefData(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x77);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140091eb0

// @f4 0x140091fe0
// ExtraDataList::GetCollisionData   extradatalist.cpp:10611
namespace f4m_140091fe0 {
void* ExtraDataList_GetExtraData(void*, uint8_t);
void* ExtraDataList_GetCollisionData(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x6e);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140091fe0

// @f4 0x140092210
// ExtraDataList::GetRadius   extradatalist.cpp:11342
namespace f4m_140092210 {
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetRadius(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x59);
    if (p)
        return *(float*)((char*)p + 0x18);
    return 0.0f;
}
}   // namespace f4m_140092210

// @f4 0x140092430
// ExtraDataList::GetLightFOV   extradatalist.cpp:15549
namespace f4m_140092430 {
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetLightFOV(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x18);
    return 0.0f;
}
}   // namespace f4m_140092430

// @f4 0x140092660
// ExtraDataList::GetLightFade   extradatalist.cpp:15578
namespace f4m_140092660 {
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetLightFade(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x1c);
    return 0.0f;
}
}   // namespace f4m_140092660

// @f4 0x140092890
// ExtraDataList::GetLightEndDistanceCap   extradatalist.cpp:15607
namespace f4m_140092890 {
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetLightEndDistanceCap(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x20);
    return 0.0f;
}
}   // namespace f4m_140092890

// @f4 0x140092ac0
// ExtraDataList::GetLightShadowDepthBias   extradatalist.cpp:15636
namespace f4m_140092ac0 {
extern float DAT_142c48d60;
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetLightShadowDepthBias(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x24);
    return DAT_142c48d60;
}
}   // namespace f4m_140092ac0

// @f4 0x140092cf0
// ExtraDataList::GetLightSpotNearClip   extradatalist.cpp:15669
namespace f4m_140092cf0 {
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetLightSpotNearClip(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x28);
    return 0.0f;
}
}   // namespace f4m_140092cf0

// @f4 0x140092f20
// ExtraDataList::GetLightVolumetricIntensity   extradatalist.cpp:15702
namespace f4m_140092f20 {
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetLightVolumetricIntensity(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x2c);
    return 0.0f;
}
}   // namespace f4m_140092f20

// @f4 0x140092f50
// ExtraDataList::GetReflectedRefs   extradatalist.cpp:9898
namespace f4m_140092f50 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetReflectedRefs(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x61);
    if (r) return (char*)r + 0x18;
    return nullptr;
}
}   // namespace f4m_140092f50

// @f4 0x140092f80
// ExtraDataList::GetReflectorRefs   extradatalist.cpp:9907
namespace f4m_140092f80 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetReflectorRefs(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x62);
    if (r) return (char*)r + 0x18;
    return nullptr;
}
}   // namespace f4m_140092f80

// @f4 0x140093250
// ExtraDataList::RemoveAllReflectedByRefs   extradatalist.cpp:9969
namespace f4m_140093250 {
extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextGuard
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

struct BSExtraData
{
    void* vftable;
    BSExtraData* pNext;
    uint8_t cType;
};

struct ReflectedByArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct ExtraReflectedBy : public BSExtraData
{
    ReflectedByArray aRefs;
};

extern "C" {
BSExtraData* ExtraDataList_GetExtraData(void* list, uint8_t type);
void BSTArrayHeapAllocator_Deallocate(void* alloc);
}

class ExtraDataList
{
public:
    void RemoveAllReflectedByRefs();
};

// src: PC_PDB_2019 0x140093250
void ExtraDataList::RemoveAllReflectedByRefs()
{
    MemoryContextGuard guard;
    guard.Enter(0x5e);

    ExtraReflectedBy* pExtra = static_cast<ExtraReflectedBy*>(ExtraDataList_GetExtraData(this, 0x62));
    if (pExtra)
    {
        ReflectedByArray* pArray = &pExtra->aRefs;
        if (pArray && pArray->data != 0)
        {
            BSTArrayHeapAllocator_Deallocate(pArray);
            pArray->size = 0;
        }
    }

    guard.Leave();
}
}   // namespace f4m_140093250

// @f4 0x1400932e0
// ExtraDataList::GetWaterLightRefs   extradatalist.cpp:9980
namespace f4m_1400932e0 {
// Base of every extra-data entry attached to a reference (0x18 bytes).
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* next;  // 0x08
    uint8_t type;       // 0x10
};

// Interface implemented by the extra-data entry of type 0x80.
class ExtraDataInterface
{
public:
    virtual ~ExtraDataInterface();
};

// The extra-data entry of type 0x80.
class TypedExtraData : public BSExtraData, public ExtraDataInterface
{
};

struct ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);

// Returns the interface of the list's type-0x80 entry, or null.
ExtraDataInterface* ExtraDataList_GetWaterLightRefs(ExtraDataList* list)
{
    return static_cast<TypedExtraData*>(ExtraDataList_GetExtraData(list, 0x80));
}
}   // namespace f4m_1400932e0

// @f4 0x140093310
// ExtraDataList::GetLitWaterRefs   extradatalist.cpp:9989
namespace f4m_140093310 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetLitWaterRefs(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x81);
    if (r) return (char*)r + 0x18;
    return nullptr;
}
}   // namespace f4m_140093310

// @f4 0x140093340
// ExtraDataList::SetWaterLightRef   extradatalist.cpp:9997
namespace f4m_140093340 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool) throw();

static void ensureMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
}

template <class T> struct BSSimpleList {
  T item;
  BSSimpleList *next;
  BSSimpleList(T entry = 0) : item(entry), next(0) {}

  static void *operator new(size_t n) throw() {
    return MemoryManager_Allocate(&DAT_1438cc980, n, 0, false);
  }
  bool contains(T entry) const {
    for (const BSSimpleList *node = this; node; node = node->next)
      if (node->item == entry)
        return true;
    return false;
  }
};
struct TESObjectREFR;
typedef BSSimpleList<TESObjectREFR *> WaterLights;
struct BSExtraData {
  BSExtraData *next;
  unsigned short flags;
  unsigned char type;
  BSExtraData(unsigned char kind) : next(0), flags(0), type(kind) {}
  virtual ~BSExtraData();
};
struct ExtraWaterLightRefs : BSExtraData {
  WaterLights lights;
  ExtraWaterLightRefs() : BSExtraData(128) {}
  virtual ~ExtraWaterLightRefs();
  static void *operator new(size_t n) throw() {
    return MemoryManager_Allocate(&DAT_1438cc980, n, 0, false);
  }
};
struct ExtraDataList {
  BSExtraData *ExtraDataList_GetExtraData(unsigned char kind);
  void ExtraDataList_AddExtra(BSExtraData *item);
};
extern void BSSimpleList_Remove_2(WaterLights *, TESObjectREFR *const &, bool, bool);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned n) : previous(etMemContextS) { etMemContextS = n; }
  void restore() { etMemContextS = previous; }
};
void ExtraDataList_SetWaterLightRef(ExtraDataList *list, TESObjectREFR *light, bool add) {
  TESObjectREFR *entry = light;
  MemoryContext context(94);
  ExtraWaterLightRefs *extra =
      static_cast<ExtraWaterLightRefs *>(list->ExtraDataList_GetExtraData(128));
  if (extra) {
    WaterLights *existing = &extra->lights;
    if (add) {
      if (!existing->contains(entry)) {
        WaterLights *head = existing;
        if (entry) {
          if (head->item) {
            ensureMemoryManager();
            WaterLights *displaced = new WaterLights(head->item);
            displaced->next = head->next;
            head->next = displaced;
            head->item = entry;
          } else {
            head->item = entry;
          }
        }
      }
    } else {
      BSSimpleList_Remove_2(existing, light, false, false);
    }
  } else if (add) {
    ensureMemoryManager();
    extra = new ExtraWaterLightRefs;
    list->ExtraDataList_AddExtra(extra);
    WaterLights *head = &extra->lights;
    if (entry) {
      if (head->item) {
        ensureMemoryManager();
        WaterLights *displaced = new WaterLights(head->item);
        displaced->next = head->next;
        head->next = displaced;
        head->item = entry;
      } else {
        head->item = entry;
      }
    }
  }
  context.restore();
}
}   // namespace f4m_140093340

// @f4 0x1400937e0
// ExtraDataList::RemoveAllLitWaterRefs   extradatalist.cpp:10058
namespace f4m_1400937e0 {
// src: PC_PDB_2019 0x1400937e0
// ExtraDataList::RemoveAllLitWaterRefs -- release every water reference held in
// the extra data of type 0x81, freeing the chained list nodes.

typedef BSSimpleList<TESObjectREFR*> WaterRefList;

struct BSExtraData;

class ExtraDataList {
public:
    BSExtraData* GetByType(unsigned char type);
    void RemoveAllLitWaterRefs();
};

struct BSExtraData {
    char pad[0x18];
    WaterRefList refs;
};

extern __declspec(thread) int etMemContextS;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void BSSimpleList_RemoveAll_2(void* list, void* cb, void* ctx);
void MemoryManager_UpdateInitState(char* manager, unsigned int* fence);
void MemoryManager_Deallocate(char* manager, void* block, bool zero);

struct TlsSavedValue {
    int value;
};

void ExtraDataList::RemoveAllLitWaterRefs()
{
    TlsSavedValue saved;
    saved.value = etMemContextS;
    etMemContextS = 0x5e;

    BSExtraData* const extra = GetByType(0x81);
    if (extra) {
        WaterRefList* const list = &extra->refs;
        if (list) {
            while (list->m_pkNext) {
                WaterRefList* const next = list->m_pkNext->m_pkNext;
                list->m_pkNext->m_pkNext = 0;
                if (WaterRefList* const node = list->m_pkNext) {
                    BSSimpleList_RemoveAll_2(node, 0, 0);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(DAT_1438cc980, node, false);
                }
                list->m_pkNext = next;
            }
            list->m_item = 0;
        }
    }
    etMemContextS = saved.value;
}
}   // namespace f4m_1400937e0

// @f4 0x140093a10
// ExtraDataList::GetPrimitive   extradatalist.cpp:10093
namespace f4m_140093a10 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetPrimitive(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x67);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_140093a10

// @f4 0x140093b50
// ExtraDataList::GetPatrolRefData   extradatalist.cpp:10128
namespace f4m_140093b50 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetPatrolRefData(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x6b);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_140093b50

// @f4 0x140093b90
// ExtraDataList::SetActorPackageData   extradatalist.cpp:10618
namespace f4m_140093b90 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140093b90
{
    explicit ScopedMemoryContext_140093b90(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140093b90() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class ActorPackageData;

class BSExtraData
{
public:
    explicit BSExtraData(uint8_t extraType) throw() : next(0), flags(0), type(extraType) {}
    virtual ~BSExtraData() throw();

    BSExtraData* next;   // 0x08
    uint16_t flags;      // 0x10
    uint8_t type;        // 0x12
};

class ExtraPackageData : public BSExtraData
{
public:
    ExtraPackageData(ActorPackageData* data) throw() : BSExtraData(0x6c), packageData(data) {}
    virtual ~ExtraPackageData() throw();

    ActorPackageData* packageData;   // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    void SetActorPackageData(ActorPackageData* apData) throw();
};

// src: PC_PDB_2019 0x140093b90
void ExtraDataList::SetActorPackageData(ActorPackageData* apData) throw()
{
    ScopedMemoryContext_140093b90 scope(0x5e);
    BSExtraData* extra = GetExtraData(0x6c);
    if (extra)
    {
        ((ExtraPackageData*)extra)->packageData = apData;
    }
    else
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraPackageData(apData) : 0;
        AddExtra(extra);
    }
}
}   // namespace f4m_140093b90

// @f4 0x140093c70
// ExtraDataList::GetActorPackageData   extradatalist.cpp:10634
namespace f4m_140093c70 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetActorPackageData(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x6c);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_140093c70

// @f4 0x140093ca0
// ExtraDataList::RemoveActorPackageData   extradatalist.cpp:10641
namespace f4m_140093ca0 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPackageData type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemovePackageDataExtraData(ExtraDataList* list)
{
    const unsigned char packageDataType = 0x6c;
    return ExtraDataList_RemoveExtra(list, packageDataType);
}
}   // namespace f4m_140093ca0

// @f4 0x140093f60
// ExtraDataList::SetExtraSayToTopicOnExtra   extradatalist.cpp:14779
namespace f4m_140093f60 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140093f60
{
    explicit ScopedMemoryContext_140093f60(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140093f60() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BSExtraData
{
public:
    char pad00[0x18];
};

class TESTopic;

class ExtraSayToTopicInfo : public BSExtraData
{
public:
    ExtraSayToTopicInfo() throw();
    void SetTopic(TESTopic* apTopic) throw();
    char pad18[0x68 - 0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    bool RemoveExtra(uint8_t type) throw();
    void SetExtraSayToTopicOnExtra(TESTopic* apTopic);
};

// src: PC_PDB_2019 0x140093f60
void ExtraDataList::SetExtraSayToTopicOnExtra(TESTopic* apTopic)
{
    ScopedMemoryContext_140093f60 scope(0x5e);
    if (!apTopic)
    {
        RemoveExtra(0x71);
    }
    else
    {
        ExtraSayToTopicInfo* extra = (ExtraSayToTopicInfo*)GetExtraData(0x71);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x68, 0, false);
            extra = memory ? new (memory) ExtraSayToTopicInfo() : 0;
            AddExtra(extra);
        }
        extra->SetTopic(apTopic);
    }
}
}   // namespace f4m_140093f60

// @f4 0x140094050
// ExtraDataList::GetExtraSayToTopic   extradatalist.cpp:14731
namespace f4m_140094050 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetExtraSayToTopic(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x71);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_140094050

// @f4 0x140094080
// ExtraDataList::GetExtraSayToTopicDialogueItem   extradatalist.cpp:14741
namespace f4m_140094080 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetExtraSayToTopicDialogueItem(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x71);
    if (r) return *(void**)((char*)r + 0x20);
    return nullptr;
}
}   // namespace f4m_140094080

// @f4 0x1400940b0
// ExtraDataList::GetExtraSayToTopicInfo   extradatalist.cpp:14797
namespace f4m_1400940b0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetExtraSayToTopicInfo(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x71);
    if (r) {
        void* p = *(void**)((char*)r + 0x20);
        if (p) return *(void**)((char*)p + 0x18);
    }
    return nullptr;
}
}   // namespace f4m_1400940b0

// @f4 0x1400940e0
// ExtraDataList::SetExtraSayToTopicSoundID   extradatalist.cpp:14766
namespace f4m_1400940e0 {
struct MemoryManager;
struct ExtraDataList;

struct DialogueTopic;
struct DialogueTopicInfo;
struct Actor;

struct ExtraSayToTopicInfo {
    const void* dispatch;
    ExtraSayToTopicInfo* next;
    uint16_t extraFlags;
    uint8_t type;
    uint64_t dialogueState;
    DialogueTopic* topic;
    void* response;
    int32_t responseIndex;
    uint16_t responseFlags;
    DialogueTopicInfo* topicInfo;
    Actor* speaker;
    Actor* listener;
    bool started;
    bool enabled;
    uint32_t playbackState;
    void* voice;
    void* subtitle;
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraSayToTopicInfo* ExtraDataList_GetExtraData(ExtraDataList*, uint8_t);
void ExtraDataList_AddExtra(ExtraDataList*, ExtraSayToTopicInfo*);
ExtraSayToTopicInfo* ExtraSayToTopicInfo_ctor(void*);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() const { etMemContextS = previous; }
};

void ExtraDataList_SetExtraSayToTopicSoundID(ExtraDataList* list, uint32_t state)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    ExtraSayToTopicInfo* extra = ExtraDataList_GetExtraData(list, 0x71);
    if (!extra) {
        void* memory = AllocateExtra(sizeof(ExtraSayToTopicInfo));
        ExtraSayToTopicInfo* added = memory ? ExtraSayToTopicInfo_ctor(memory) : nullptr;
        ExtraDataList_AddExtra(list, added);
        added->playbackState = state;
    } else {
        extra->playbackState = state;
    }
    scope.Leave();
}
}   // namespace f4m_1400940e0

// @f4 0x1400943f0
// ExtraDataList::GetOrCreateExtraFollowerSwimBreadcrumbs   extradatalist.cpp:14967
namespace f4m_1400943f0 {
extern uint32_t _tls_index;
extern __declspec(thread) uint32_t etMemContextS;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();

class ExtraDataList;
class BSExtraData;
class ExtraFollowerSwimBreadcrumbs;

extern BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type) throw();
extern ExtraFollowerSwimBreadcrumbs* ExtraFollowerSwimBreadcrumbs_ctor(void* storage) throw();
extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

class ExtraDataList {
public:
    ExtraFollowerSwimBreadcrumbs* GetOrCreateExtraFollowerSwimBreadcrumbs();
};

struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 0x1400943f0
ExtraFollowerSwimBreadcrumbs* ExtraDataList::GetOrCreateExtraFollowerSwimBreadcrumbs()
{
    ScopedMemoryContext context(0x5e);

    BSExtraData* result = ExtraDataList_GetExtraData(this, 0x87);
    if (result == nullptr) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        void* storage = MemoryManager_Allocate(DAT_1438cc980, 0x40, 0, false);
        ExtraFollowerSwimBreadcrumbs* extra;
        if (storage != nullptr)
            extra = ExtraFollowerSwimBreadcrumbs_ctor(storage);
        else
            extra = nullptr;

        ExtraDataList_AddExtra(this, (BSExtraData*)extra);
        result = (BSExtraData*)extra;
    }

    return (ExtraFollowerSwimBreadcrumbs*)result;
}
}   // namespace f4m_1400943f0

// @f4 0x1400944c0
// ExtraDataList::RemoveFollowerSwimBreadcrumbs   extradatalist.cpp:14988
namespace f4m_1400944c0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 follower record types and the conditional removal call.
bool RemoveFollowerIfSwimBreadcrumbsPresent(ExtraDataList* list)
{
    const unsigned char swimBreadcrumbsType = 0x87;
    const unsigned char followerType = 0x1d;
    return ExtraDataList_GetExtraData(list, swimBreadcrumbsType)
        ? ExtraDataList_RemoveExtra(list, followerType)
        : false;
}
}   // namespace f4m_1400944c0

// @f4 0x1400944f0
// ExtraDataList::GetNorthRotation   extradatalist.cpp:10964
namespace f4m_1400944f0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
float ExtraDataList_GetNorthRotation(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x42);
    if (r) return *(float*)((char*)r + 0x18);
    return 0.0f;
}
}   // namespace f4m_1400944f0

// @f4 0x140094600
// ExtraDataList::GetSeenData   extradatalist.cpp:10930
namespace f4m_140094600 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetSeenData(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 5);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140094600

// @f4 0x140094750
// ExtraDataList::RemoveScriptedAnimDependentRefr   extradatalist.cpp:7126
namespace f4m_140094750 {
// src: RTTI / symbols in the executable
extern "C" void*  ExtraDataList_GetExtraData(void* self, uint8_t type);
extern "C" void*  TESObjectREFR_GetHandle(void* self, void* out);
extern "C" bool   ExtraScriptedAnimDependence_RemoveScriptedDependentManager(void* self, void* out);
extern "C" void   BSReadWriteLock_LockForWrite(void* self);
extern "C" void*  BaseExtraList_UnlinkExtra(void* self, uint8_t type);
extern "C" void   BSReadWriteLock_UnlockWrite(void* self);

struct Handle { uint64_t w; };

void ExtraDataList_RemoveScriptedAnimDependentRefr(void* list, void* refr)
{
    void* extra = ExtraDataList_GetExtraData(list, 0xaf);
    if (!extra)
        return;
    Handle handle;
    TESObjectREFR_GetHandle(refr, &handle);
    if (!ExtraScriptedAnimDependence_RemoveScriptedDependentManager(extra, &handle))
        return;
    void* lock = (char*)list + 0x20;
    BSReadWriteLock_LockForWrite(lock);
    uint8_t type = *(uint8_t*)((char*)extra + 0x12);
    void* unlinked = BaseExtraList_UnlinkExtra((char*)list + 8, type);
    if (unlinked) {
        void** vt = *(void***)unlinked;
        ((void(*)(void*, int))vt[0])(unlinked, 1);
    }
    if (lock)
        BSReadWriteLock_UnlockWrite(lock);
}
}   // namespace f4m_140094750

// @f4 0x140094810
// ExtraDataList::RemoveLightPtr   extradatalist.cpp:7148
namespace f4m_140094810 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLight type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveLightExtraData(ExtraDataList* list)
{
    const unsigned char lightType = 0x29;
    return ExtraDataList_RemoveExtra(list, lightType);
}
}   // namespace f4m_140094810

// @f4 0x140094820
// ExtraDataList::RemoveSpellEffectLightPtr   extradatalist.cpp:7153
namespace f4m_140094820 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kMagicLight type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveMagicLightExtraData(ExtraDataList* list)
{
    const unsigned char magicLightType = 0x3f;
    return ExtraDataList_RemoveExtra(list, magicLightType);
}
}   // namespace f4m_140094820

// @f4 0x140094830
// ExtraDataList::RemoveLockPtr   extradatalist.cpp:7158
namespace f4m_140094830 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLock type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveLockExtraData(ExtraDataList* list)
{
    const unsigned char lockType = 0x2a;
    return ExtraDataList_RemoveExtra(list, lockType);
}
}   // namespace f4m_140094830

// @f4 0x140094840
// ExtraDataList::RemoveTeleportPtr   extradatalist.cpp:7163
namespace f4m_140094840 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTeleport type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveTeleportExtraData(ExtraDataList* list)
{
    const unsigned char teleportType = 0x2b;
    return ExtraDataList_RemoveExtra(list, teleportType);
}
}   // namespace f4m_140094840

// @f4 0x140094850
// ExtraDataList::RemoveActionPtr   extradatalist.cpp:7168
namespace f4m_140094850 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kAction type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveActionExtraData(ExtraDataList* list)
{
    const unsigned char actionType = 0xd;
    return ExtraDataList_RemoveExtra(list, actionType);
}
}   // namespace f4m_140094850

// @f4 0x140094860
// ExtraDataList::RemoveOwnership   extradatalist.cpp:7173
namespace f4m_140094860 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 ownership type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveOwnershipExtraData(ExtraDataList* list)
{
    const unsigned char ownershipType = 0x21;
    return ExtraDataList_RemoveExtra(list, ownershipType);
}
}   // namespace f4m_140094860

// @f4 0x140094870
// ExtraDataList::RemoveGlobal   extradatalist.cpp:7178
namespace f4m_140094870 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 global type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveGlobalExtraData(ExtraDataList* list)
{
    const unsigned char globalType = 0x22;
    return ExtraDataList_RemoveExtra(list, globalType);
}
}   // namespace f4m_140094870

// @f4 0x140094880
// ExtraDataList::RemoveRank   extradatalist.cpp:7183
namespace f4m_140094880 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 rank type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveRankExtraData(ExtraDataList* list)
{
    const unsigned char rankType = 0x23;
    return ExtraDataList_RemoveExtra(list, rankType);
}
}   // namespace f4m_140094880

// @f4 0x140094890
// ExtraDataList::RemoveGhost   extradatalist.cpp:7230
namespace f4m_140094890 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kGhost type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveGhostExtraData(ExtraDataList* list)
{
    const unsigned char ghostType = 0x1f;
    return ExtraDataList_RemoveExtra(list, ghostType);
}
}   // namespace f4m_140094890

// @f4 0x1400948a0
// ExtraDataList::RemoveHealth   extradatalist.cpp:7189
namespace f4m_1400948a0 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 health type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveHealthExtraData(ExtraDataList* list)
{
    const unsigned char healthType = 0x25;
    return ExtraDataList_RemoveExtra(list, healthType);
}
}   // namespace f4m_1400948a0

// @f4 0x1400948b0
// ExtraDataList::RemoveCount   extradatalist.cpp:7195
namespace f4m_1400948b0 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kCount type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveCountExtraData(ExtraDataList* list)
{
    const unsigned char countType = 0x24;
    return ExtraDataList_RemoveExtra(list, countType);
}
}   // namespace f4m_1400948b0

// @f4 0x1400948c0
// ExtraDataList::RemoveTimeLeft   extradatalist.cpp:7200
namespace f4m_1400948c0 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTimeLeft type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveTimeLeftExtraData(ExtraDataList* list)
{
    const unsigned char timeLeftType = 0x27;
    return ExtraDataList_RemoveExtra(list, timeLeftType);
}
}   // namespace f4m_1400948c0

// @f4 0x1400948d0
// ExtraDataList::RemoveCharge   extradatalist.cpp:7205
namespace f4m_1400948d0 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kCharge type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveChargeExtraData(ExtraDataList* list)
{
    const unsigned char chargeType = 0x28;
    return ExtraDataList_RemoveExtra(list, chargeType);
}
}   // namespace f4m_1400948d0

// @f4 0x1400948e0
// ExtraDataList::RemovePoison   extradatalist.cpp:7210
namespace f4m_1400948e0 {
struct ExtraData
{
    const void* const* vtable;
    ExtraData* next;
    uint16_t flags;
    uint8_t type;

    void Delete()
    {
        typedef void (*DeletingDestructor)(ExtraData* record, uint32_t flags);
        reinterpret_cast<DeletingDestructor>(vtable[0])(this, 1);
    }
};

struct CountedExtraData : ExtraData
{
    uint32_t count;

    void Decrement()
    {
        if (count)
            --count;
    }
};

struct ExtraDataRecords
{
    ExtraData* head;
    ExtraData** tail;
    const uint8_t* presenceBits;
};

struct ReadWriteLock
{
    uint32_t ownerThread;
    uint32_t state;
};

struct ExtraDataList
{
    uint32_t references;
    ExtraDataRecords records;
    ReadWriteLock lock;
};

extern __declspec(thread) int32_t etMemContextS;

CountedExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
ExtraData* BaseExtraList_UnlinkExtra(ExtraDataRecords* records, uint8_t type);
void BSReadWriteLock_LockForWrite(ReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(ReadWriteLock* lock);

struct WriteScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& resource)
    {
        lock = &resource;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void ExtraDataList_RemovePoison(ExtraDataList* list)
{
    AllocationContextScope allocationScope;
    allocationScope.Enter(0x5e);

    CountedExtraData* record = ExtraDataList_GetExtraData(list, 0x3e);
    if (record)
    {
        record->Decrement();
        if (record->count == 0)
        {
            WriteScope scope;
            scope.Enter(list->lock);
            ExtraData* removed = BaseExtraList_UnlinkExtra(&list->records, record->type);
            if (removed)
                removed->Delete();
            scope.Leave();
        }
    }
    allocationScope.Leave();
}
}   // namespace f4m_1400948e0

// @f4 0x1400949e0
// ExtraDataList::RemovePackageStartLocation   extradatalist.cpp:7247
namespace f4m_1400949e0 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPackagesStartLoc type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemovePackagesStartLocExtraData(ExtraDataList* list)
{
    const unsigned char packagesStartLocType = 0x18;
    return ExtraDataList_RemoveExtra(list, packagesStartLocType);
}
}   // namespace f4m_1400949e0

// @f4 0x1400949f0
// ExtraDataList::RemoveReferenceHandle   extradatalist.cpp:7904
namespace f4m_1400949f0 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kReferenceHandle type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveReferenceHandleExtraData(ExtraDataList* list)
{
    const unsigned char referenceHandleType = 0x1c;
    return ExtraDataList_RemoveExtra(list, referenceHandleType);
}
}   // namespace f4m_1400949f0

// @f4 0x140094a00
// ExtraDataList::RemovePackageExtra   extradatalist.cpp:8009
namespace f4m_140094a00 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPackage type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemovePackageExtraData(ExtraDataList* list)
{
    const unsigned char packageType = 0x19;
    return ExtraDataList_RemoveExtra(list, packageType);
}
}   // namespace f4m_140094a00

// @f4 0x140094a10
// ExtraDataList::RemoveTrespassPackage   extradatalist.cpp:8048
namespace f4m_140094a10 {
struct Owner;

void *ExtraDataList_UnlinkExtra(Owner *owner, char kind);
void TESPackage_SetIsCreated(void *object, char flag);

struct Entry
{
    virtual ~Entry();

    void *unk08;
    void *unk10;
    void *linked;
};

struct Owner
{
    void *unk00;
};

void ExtraDataList_RemoveTrespassPackage(Owner *owner)
{
    Entry *entry = (Entry *)ExtraDataList_UnlinkExtra(owner, 0x1A);
    if (entry)
    {
        TESPackage_SetIsCreated(entry->linked, 1);
        entry->linked = 0;
        delete entry;
    }
}
}   // namespace f4m_140094a10

// @f4 0x140094a60
// ExtraDataList::RemovePlayerCrimeListExtra   extradatalist.cpp:8099
namespace f4m_140094a60 {
struct Owner;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint32_t BSUntypedPointerHandle_hNull;
extern __declspec(thread) int32_t etMemContextS;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, bool aligned);

struct Crime_140094a60;
struct CrimeNode_140094a60;
struct Object_140094a60;
struct AIProcess_140094a60;

struct CrimeNode_140094a60 {
    Crime_140094a60* crime;                
    CrimeNode_140094a60* next;             
};

struct ExtraData_140094a60 {
    virtual void unk00(uint32_t flags);  
    uint8_t unk08[0x10];                   
    CrimeNode_140094a60* crimes;           
};

struct Object2_140094a60 {
    uint8_t unk00[0x28];                   
    uint32_t flags;                        
    uint8_t unk2c[0x2d4];                  
    AIProcess_140094a60* aiProcess;        
};

struct AllocationContextScope_140094a60 {
    int32_t previous;                      

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};
void* ExtraDataList_UnlinkExtra(Owner*, char);
Crime_140094a60* AIProcess_GetCrimeReaction(AIProcess_140094a60* process);
void AIProcess_SetCrimeReaction(AIProcess_140094a60* process, Crime_140094a60* crime);
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, Object2_140094a60* actor);
void Crime_RemoveActorKnowList(Crime_140094a60* crime, const uint32_t* handle);
void BSSimpleList_dtor_2(CrimeNode_140094a60* node);

static inline void FreeCrimeNode_140094a60(CrimeNode_140094a60* node)
{
    if (node)
    {
        BSSimpleList_dtor_2(node);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
}

void ExtraDataList_RemovePlayerCrimeListExtra(Object_140094a60* list, Object2_140094a60* actor)
{
    ExtraData_140094a60* extra = reinterpret_cast<ExtraData_140094a60*>(ExtraDataList_UnlinkExtra(reinterpret_cast<Owner*>(list), 0x34));
    if (extra)
    {
        if (extra->crimes)
        {
            AllocationContextScope_140094a60 scope;
            scope.Enter(0x5e);

            CrimeNode_140094a60* node = extra->crimes;
            while (node)
            {
                Crime_140094a60* crime = node->crime;
                if (!crime)
                    break;
                if (actor)
                {
                    if (actor->aiProcess && AIProcess_GetCrimeReaction(actor->aiProcess) == crime)
                        AIProcess_SetCrimeReaction(actor->aiProcess, 0);
                    uint32_t handle;
                    if ((actor->flags & 0x3ff) == 0)
                        handle = BSUntypedPointerHandle_hNull;
                    else
                        BSPointerHandleManagerInterface_CreateHandle(&handle, actor);
                    Crime_RemoveActorKnowList(crime, &handle);
                }
                node = node->next;
            }

            CrimeNode_140094a60* head = extra->crimes;
            while (head->next != 0)
            {
                CrimeNode_140094a60* after = head->next->next;
                head->next->next = 0;
                FreeCrimeNode_140094a60(head->next);
                head->next = after;
            }
            head->crime = 0;
            FreeCrimeNode_140094a60(extra->crimes);
            extra->crimes = 0;

            scope.Leave();
        }
        extra->unk00(1);
    }
}
}   // namespace f4m_140094a60

// @f4 0x140094c30
// ExtraDataList::RemoveLevelItemExtra   extradatalist.cpp:8133
namespace f4m_140094c30 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLevelItem type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveLevelItemExtraData(ExtraDataList* list)
{
    const unsigned char levelItemType = 0x2e;
    return ExtraDataList_RemoveExtra(list, levelItemType);
}
}   // namespace f4m_140094c30

// @f4 0x140094c40
// ExtraDataList::RemoveOutfitItemExtra   extradatalist.cpp:8138
namespace f4m_140094c40 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kOutfitItem type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveOutfitItemExtraData(ExtraDataList* list)
{
    const unsigned char outfitItemType = 0x8e;
    return ExtraDataList_RemoveExtra(list, outfitItemType);
}
}   // namespace f4m_140094c40

// @f4 0x140094c50
// ExtraDataList::RemoveExtraRunOncePackageList   extradatalist.cpp:8398
namespace f4m_140094c50 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kRunOncePackages type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveRunOncePackagesExtraData(ExtraDataList* list)
{
    const unsigned char runOncePackagesType = 0x1b;
    return ExtraDataList_RemoveExtra(list, runOncePackagesType);
}
}   // namespace f4m_140094c50

// @f4 0x140094c60
// ExtraDataList::RemoveCannotWearExtra   extradatalist.cpp:7236
namespace f4m_140094c60 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kCannotWear type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveCannotWearExtraData(ExtraDataList* list)
{
    const unsigned char cannotWearType = 0x3d;
    return ExtraDataList_RemoveExtra(list, cannotWearType);
}
}   // namespace f4m_140094c60

// @f4 0x140094c70
// ExtraDataList::RemoveLastFinishedSequence   extradatalist.cpp:11713
namespace f4m_140094c70 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLastFinishedSequence type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveLastFinishedSequenceExtraData(ExtraDataList* list)
{
    const unsigned char lastFinishedSequenceType = 0x40;
    return ExtraDataList_RemoveExtra(list, lastFinishedSequenceType);
}
}   // namespace f4m_140094c70

// @f4 0x140094c80
// ExtraDataList::RemoveSayToInfoExtra   extradatalist.cpp:14751
namespace f4m_140094c80 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kSayToTopicInfo type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveSayToTopicInfoExtraData(ExtraDataList* list)
{
    const unsigned char sayToTopicInfoType = 0x71;
    return ExtraDataList_RemoveExtra(list, sayToTopicInfoType);
}
}   // namespace f4m_140094c80

// @f4 0x140094c90
// ExtraDataList::ClearTrespassPackage   extradatalist.cpp:8063
namespace f4m_140094c90 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void ExtraDataList_ClearTrespassPackage(void* a, void* key)
{
    void* p = ExtraDataList_GetExtraData(a, 0x1a);
    if (p && *(void**)((char*)p + 0x18) == key)
        *(void**)((char*)p + 0x18) = nullptr;
}
}   // namespace f4m_140094c90

// @f4 0x1400952f0
// ExtraDataList::GetRegionList   extradatalist.cpp:7634
namespace f4m_1400952f0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetRegionList(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 4);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_1400952f0

// @f4 0x140095320
// ExtraDataList::SetMusicType   extradatalist.cpp:7641
namespace f4m_140095320 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140095320
{
    explicit ScopedMemoryContext_140095320(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140095320() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BGSMusicType;

struct BSExtraData
{
    char pad00[0x18];
    BGSMusicType* musicType;            // 0x18
};

class ExtraCellMusicType : public BSExtraData
{
public:
    ExtraCellMusicType(BGSMusicType* type) throw();
    char pad20[8];
};

class ExtraDataList;
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    bool RemoveExtra(uint8_t type) throw();

    // src: PC_PDB_2019 0x140095320
    void SetMusicType(BGSMusicType* apType);
};

void ExtraDataList::SetMusicType(BGSMusicType* apType)
{
    ScopedMemoryContext_140095320 scope(0x5e);
    if (apType)
    {
        BSExtraData* extra = GetByType(7);
        if (extra)
        {
            extra->musicType = apType;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraCellMusicType(apType) : 0;
            ExtraDataList_AddExtra(this, extra);
        }
    }
    else
    {
        RemoveExtra(7);
    }
}
}   // namespace f4m_140095320

// @f4 0x140095400
// ExtraDataList::GetMusicType   extradatalist.cpp:7657
namespace f4m_140095400 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetMusicType(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 7);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140095400

// @f4 0x140095430
// ExtraDataList::SetAcousticSpace   extradatalist.cpp:7665
namespace f4m_140095430 {
struct MemoryManager;
struct ExtraDataList;
struct BGSAcousticSpace;

struct ExtraCellAcousticSpace
{
    const void* dispatch;
    ExtraCellAcousticSpace* next;
    uint16_t linkFlags;
    uint8_t type;
    BGSAcousticSpace* acousticSpace;
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraCellAcousticSpace* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraCellAcousticSpace* extra);
ExtraCellAcousticSpace* ExtraCellAcousticSpace_ctor(void* storage, BGSAcousticSpace* acousticSpace);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void ExtraDataList_SetAcousticSpace(ExtraDataList* list, BGSAcousticSpace* acousticSpace)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (acousticSpace)
    {
        ExtraCellAcousticSpace* extra = ExtraDataList_GetExtraData(list, 0x7d);
        if (extra)
        {
            extra->acousticSpace = acousticSpace;
        }
        else
        {
            void* storage = AllocateExtra(sizeof(ExtraCellAcousticSpace));
            ExtraDataList_AddExtra(list, storage ? ExtraCellAcousticSpace_ctor(storage, acousticSpace) : 0);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra(list, 0x7d);
    }
    scope.Leave();
}
}   // namespace f4m_140095430

// @f4 0x140095510
// ExtraDataList::GetAcousticSpace   extradatalist.cpp:7681
namespace f4m_140095510 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetAcousticSpace(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x7d);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140095510

// @f4 0x140095620
// ExtraDataList::GetSkyRegion   extradatalist.cpp:7707
namespace f4m_140095620 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetSkyRegion(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 8);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140095620

// @f4 0x140095650
// ExtraDataList::SetImageSpace   extradatalist.cpp:7720
namespace f4m_140095650 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140095650
{
    explicit ScopedMemoryContext_140095650(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140095650() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class TESImageSpace;

struct BSExtraData
{
    char pad00[0x18];
    TESImageSpace* imageSpace;      // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    bool RemoveExtra(uint8_t type) throw();
    void SetImageSpace(TESImageSpace* apImageSpace);
};

class ExtraCellImageSpace : public BSExtraData
{
public:
    ExtraCellImageSpace(TESImageSpace* imageSpace) throw();
};

BSExtraData* ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList::SetImageSpace(TESImageSpace* apImageSpace)
{
    ScopedMemoryContext_140095650 scope(0x5e);
    if (apImageSpace)
    {
        BSExtraData* extra = GetByType(0x56);
        if (extra)
        {
            extra->imageSpace = apImageSpace;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraCellImageSpace(apImageSpace) : 0;
            ExtraDataList_AddExtra(this, extra);
        }
    }
    else
    {
        RemoveExtra(0x56);
    }
}
}   // namespace f4m_140095650

// @f4 0x140095730
// ExtraDataList::GetImageSpace   extradatalist.cpp:7736
namespace f4m_140095730 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetImageSpace(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x56);
    void* result = nullptr;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_140095730

// @f4 0x140095760
// ExtraDataList::SetGodRays   extradatalist.cpp:7744
namespace f4m_140095760 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140095760
{
    explicit ScopedMemoryContext_140095760(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140095760() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Target_140095760;

struct BSExtraData
{
    char pad00[0x18];
    Target_140095760* target;       // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

BSExtraData* ExtraCellGodRays_ctor(void* memory, Target_140095760* target) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type) throw();

void ExtraDataList_SetGodRays(ExtraDataList* list, Target_140095760* target)
{
    ScopedMemoryContext_140095760 scope(0x5e);
    if (target)
    {
        BSExtraData* extra = list->GetByType(0x76);
        if (extra)
        {
            extra->target = target;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? ExtraCellGodRays_ctor(memory, target) : 0;
            ExtraDataList_AddExtra(list, extra);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra(list, 0x76);
    }
}
}   // namespace f4m_140095760

// @f4 0x140095840
// ExtraDataList::GetGodRays   extradatalist.cpp:7760
namespace f4m_140095840 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetGodRays(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x76);
    void* result = nullptr;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_140095840

// @f4 0x140095870
// ExtraDataList::SetModelSwap   extradatalist.cpp:14425
namespace f4m_140095870 {
struct ExtraDataList;
struct MemoryManager;
struct ModelSwapVTable;
struct Model;
struct MaterialSwap;

struct ExtraModelSwap
{
    const ModelSwapVTable* vtable;
    ExtraModelSwap* next;
    uint16_t flags;
    uint8_t type;
    Model* model;
    MaterialSwap* materialSwap;

    void SetModels(Model* replacement, MaterialSwap* materials)
    {
        model = replacement;
        materialSwap = materials;
    }
};

extern const ModelSwapVTable DAT_142c52508;
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraModelSwap* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraModelSwap* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

inline ExtraModelSwap* AllocateModelSwap()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<ExtraModelSwap*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(ExtraModelSwap), 0, false));
}

inline ExtraModelSwap* InitializeModelSwap(ExtraModelSwap* extra, Model* model, MaterialSwap* materials)
{
    extra->next = 0;
    extra->flags = 0;
    extra->vtable = &DAT_142c52508;
    extra->type = 0x58;
    extra->SetModels(model, materials);
    return extra;
}

void ExtraDataList_SetModelSwap(ExtraDataList* list, Model* model, MaterialSwap* materials)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    ExtraModelSwap* extra = ExtraDataList_GetExtraData(list, 0x58);
    if (!extra)
    {
        ExtraModelSwap* memory = AllocateModelSwap();
        ExtraDataList_AddExtra(list, memory ? InitializeModelSwap(memory, model, materials) : 0);
    }
    else
    {
        extra->SetModels(model, materials);
    }
    scope.Leave();
}
}   // namespace f4m_140095870

// @f4 0x140095970
// ExtraDataList::GetModelSwap   extradatalist.cpp:14444
namespace f4m_140095970 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetModelSwap(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x58);
    void* result = nullptr;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_140095970

// @f4 0x1400959a0
// ExtraDataList::RemoveModelSwap   extradatalist.cpp:14450
namespace f4m_1400959a0 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kModelSwap type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveModelSwapExtraData(ExtraDataList* list)
{
    const unsigned char modelSwapType = 0x58;
    return ExtraDataList_RemoveExtra(list, modelSwapType);
}
}   // namespace f4m_1400959a0

// @f4 0x1400959b0
// ExtraDataList::GetNavMeshPortal   extradatalist.cpp:14458
namespace f4m_1400959b0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kNavmeshPortal and the locked ExtraDataList lookup.
BSExtraData* GetNavmeshPortalExtraData(const ExtraDataList* list)
{
    const unsigned char navmeshPortalType = 0x57;
    return ExtraDataList_GetExtraData(list, navmeshPortalType);
}
}   // namespace f4m_1400959b0

// @f4 0x140095aa0
// ExtraDataList::RemoveNavMeshPortal   extradatalist.cpp:14483
namespace f4m_140095aa0 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kNavmeshPortal type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveNavmeshPortalExtraData(ExtraDataList* list)
{
    const unsigned char navmeshPortalType = 0x57;
    return ExtraDataList_RemoveExtra(list, navmeshPortalType);
}
}   // namespace f4m_140095aa0

// @f4 0x140095bb0
// ExtraDataList::GetSavedAnimation   extradatalist.cpp:11744
namespace f4m_140095bb0 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetSavedAnimation(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x41);
    void* result = nullptr;
    if (p)
        result = (char*)p + 0x18;
    return result;
}
}   // namespace f4m_140095bb0

// @f4 0x140095be0
// ExtraDataList::RestoreSavedAnimation   extradatalist.cpp:11750
namespace f4m_140095be0 {
extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

class TESForm;
class TESObjectREFR;

class BGSLoadGameSubBuffer
{
public:
    void* pBuffer;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint8_t ucType;
};

// Extra data holding a saved animation graph state.
class ExtraAnimGraphPreload : public BSExtraData
{
public:
    BGSLoadGameSubBuffer kBuffer;
};

class ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* pList, uint8_t ucType);
bool ExtraDataList_RemoveExtra(ExtraDataList* pList, uint8_t ucType);
void BGSLoadGameSubBuffer_LoadAnimation(BGSLoadGameSubBuffer* pBuffer, TESObjectREFR* pRef);

// Swaps the thread's allocation context while the extra list is edited.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

class ExtraDataList
{
public:
    bool RestoreSavedAnimation(TESObjectREFR* apRef);

    uint32_t uiRefCount;
};

// src: PC_PDB_2019 0x140095be0
bool ExtraDataList::RestoreSavedAnimation(TESObjectREFR* apRef)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    ExtraAnimGraphPreload* pPreload = static_cast<ExtraAnimGraphPreload*>(ExtraDataList_GetExtraData(this, 0x41));
    const bool bFound = pPreload != 0;
    if (bFound)
    {
        BGSLoadGameSubBuffer_LoadAnimation(&pPreload->kBuffer, apRef);
        ExtraDataList_RemoveExtra(this, 0x41);
    }
    scope.Leave();
    return bFound;
}
}   // namespace f4m_140095be0

// @f4 0x140095c80
// ExtraDataList::RemoveSavedAnimation   extradatalist.cpp:11764
namespace f4m_140095c80 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kSavedAnimation type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveSavedAnimationExtraData(ExtraDataList* list)
{
    const unsigned char savedAnimationType = 0x41;
    return ExtraDataList_RemoveExtra(list, savedAnimationType);
}
}   // namespace f4m_140095c80

// @f4 0x140095c90
// ExtraDataList::SetSavedHavokData   extradatalist.cpp:11770
namespace f4m_140095c90 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c52d00;

struct ScopedMemoryContext_140095c90
{
    explicit ScopedMemoryContext_140095c90(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140095c90() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData
{
    char pad00[0x18];
    uint64_t value;             // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

class ExtraSavedHavokData : public BSExtraData
{
public:
    ExtraSavedHavokData() throw();
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type) throw();
void SaveGameWarning(void* arg) throw();
void ExtraSavedHavokData_DeleteBuffer(BSExtraData* extra) throw();

void ExtraDataList_SetSavedHavokData(ExtraDataList* list, const uint64_t* value)
{
    ScopedMemoryContext_140095c90 scope(0x5e);
    if (*value == 0)
    {
        ExtraDataList_RemoveExtra(list, 0x3c);
    }
    else
    {
        BSExtraData* extra = list->GetByType(0x3c);
        if (extra)
        {
            SaveGameWarning(&DAT_142c52d00);
            ExtraSavedHavokData_DeleteBuffer(extra);
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraSavedHavokData() : 0;
            ExtraDataList_AddExtra(list, extra);
        }
        extra->value = *value;
    }
}
}   // namespace f4m_140095c90

// @f4 0x140095d90
// ExtraDataList::GetSavedHavokData   extradatalist.cpp:11796
namespace f4m_140095d90 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

extern char EmptySubBuffer;

void* ExtraDataList_GetSavedHavokData(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x3c);
    void* result = &EmptySubBuffer;
    if (p)
        result = (char*)p + 0x18;
    return result;
}
}   // namespace f4m_140095d90

// @f4 0x140095dc0
// ExtraDataList::RestoreSavedHavokData   extradatalist.cpp:11802
namespace f4m_140095dc0 {
struct Form;
struct FormBuffer { const void* dispatch; };

struct ExtraRecord
{
    virtual ~ExtraRecord();

    ExtraRecord* next;
    uint16_t recordFlags;
    uint8_t type;
};

struct FormBufferRecord : ExtraRecord
{
    FormBuffer buffer;
};

struct ExtraRecordList
{
    ExtraRecord* head;
    ExtraRecord** tailLink;
    uint8_t* presentTypes;
};

struct ExtraListLock
{
    uint32_t writerThread;
    uint32_t lockState;
};

struct ExtraDataList
{
    void* allocator;
    ExtraRecordList records;
    ExtraListLock lock;
    bool ExtraDataList_RestoreSavedHavokData(Form* form);
};

extern __declspec(thread) int32_t etMemContextS;

FormBufferRecord* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void BGSLoadGameSubBuffer_LoadHavokData(FormBuffer* buffer, Form* form);
void BSReadWriteLock_LockForWrite(ExtraListLock* lock);
void BSReadWriteLock_UnlockWrite(ExtraListLock* lock);
ExtraRecord* BaseExtraList_UnlinkExtra(ExtraRecordList* records, uint8_t type);

struct ExclusiveExtraListAccess
{
    ExtraListLock* lock;

    void Enter(ExtraListLock* listLock)
    {
        lock = listLock;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

inline void RemoveRecord(ExtraRecordList& list, ExtraRecord* record)
{
    if (record)
    {
        ExtraRecord* removed = BaseExtraList_UnlinkExtra(&list, record->type);
        if (removed)
        {
            delete removed;
        }
    }
}

struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    void Leave() { etMemContextS = previous; }
};

bool ExtraDataList::ExtraDataList_RestoreSavedHavokData(Form* form)
{
    AllocationContext context;
    context.Enter(0x5e);

    FormBufferRecord* record = ExtraDataList_GetExtraData(this, 0x3c);
    const bool found = record ? true : false;
    if (found)
    {
        BGSLoadGameSubBuffer_LoadHavokData(&record->buffer, form);
        ExclusiveExtraListAccess access;
        access.Enter(&lock);
        RemoveRecord(records, record);
        access.Leave();
    }
    context.Leave();
    return found;
}
}   // namespace f4m_140095dc0

// @f4 0x140095e90
// ExtraDataList::RemoveSavedHavokData   extradatalist.cpp:11816
namespace f4m_140095e90 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kSavedHavokData type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveSavedHavokDataExtraData(ExtraDataList* list)
{
    const unsigned char savedHavokDataType = 0x3c;
    return ExtraDataList_RemoveExtra(list, savedHavokDataType);
}
}   // namespace f4m_140095e90

// @f4 0x140095ea0
// ExtraDataList::SetTalkToPlayer   extradatalist.cpp:14394
namespace f4m_140095ea0 {
// The global memory manager instance.  src: reasoned name
extern "C" MemoryManager DAT_1438cc980;
// Its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
// The one-time initialiser.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* aOnce, void* aState);

// Looks the object up by kind.  src: reasoned name
extern "C" void* ExtraDataList_GetExtraData(void* aSelf, unsigned char aKind);
// Constructs the object in the allocated memory.  src: reasoned name
extern "C" void* ExtraCanTalkToPlayer_ctor(void* aMemory, unsigned char aValue);
// Stores the result on the target.  src: reasoned name
extern "C" void ExtraDataList_AddExtra(void* aTarget, void* aValue);

// The per-thread flag at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) unsigned int etMemContextS;

// The looked-up object.
// src: reasoned name
struct FoundObject
{
    char pad0[0x18];
    unsigned char m_ucField18;  // +0x18
};

// The saved thread flag.
// src: reasoned name
struct TlsState
{
    unsigned int m_saved;  // +0x00
};

// Looks the object up and stores the value on it, creating it when absent.
// src: reasoned name
void ExtraDataList_SetTalkToPlayer(void* self, unsigned char aValue)
{
    TlsState state;
    state.m_saved = etMemContextS;
    etMemContextS = 0x5E;

    FoundObject* found = (FoundObject*)ExtraDataList_GetExtraData(self, 0x54);
    if (found)
    {
        found->m_ucField18 = aValue;
    }
    else
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        void* memory = DAT_1438cc980.Allocate(0x20, 0, false);
        if (memory)
            memory = ExtraCanTalkToPlayer_ctor(memory, aValue);
        ExtraDataList_AddExtra(self, memory);
    }

    etMemContextS = state.m_saved;
}
}   // namespace f4m_140095ea0

// @f4 0x140095f60
// ExtraDataList::GetTalkToPlayer   extradatalist.cpp:14411
namespace f4m_140095f60 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTalkToPlayer and the locked ExtraDataList lookup.
BSExtraData* GetTalkToPlayerExtraData(const ExtraDataList* list)
{
    const unsigned char talkToPlayerType = 0x54;
    return ExtraDataList_GetExtraData(list, talkToPlayerType);
}
}   // namespace f4m_140095f60

// @f4 0x140095f70
// ExtraDataList::RemoveTalkToPlayer   extradatalist.cpp:14416
namespace f4m_140095f70 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTalkToPlayer type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveTalkToPlayerExtraData(ExtraDataList* list)
{
    const unsigned char talkToPlayerType = 0x54;
    return ExtraDataList_RemoveExtra(list, talkToPlayerType);
}
}   // namespace f4m_140095f70

// @f4 0x140095f80
// ExtraDataList::RemoveEditorID   extradatalist.cpp:7774
namespace f4m_140095f80 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kEditorID type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveEditorIDExtraData(ExtraDataList* list)
{
    const unsigned char editorIDType = 0x6;
    return ExtraDataList_RemoveExtra(list, editorIDType);
}
}   // namespace f4m_140095f80

// @f4 0x140095f90
// ExtraDataList::SetEditorID   extradatalist.cpp:7780
namespace f4m_140095f90 {
struct MemoryManager;
struct ExtraDataList;

// Pooled, reference-counted string.
struct BSFixedString
{
    BSFixedString* BSFixedString_ctor(const char* text);
    void BSFixedString_dtor();
    BSFixedString* BSFixedString_op_assign(const BSFixedString& other);

    const char* data;
};

// Common header of every extra-data record.
struct BSExtraData
{
    BSExtraData(uint8_t recordType) : next(0), linkFlags(0), type(recordType) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

// Extra-data record of type 6 holding the editor identifier of a form.
struct ExtraEditorID : BSExtraData
{
    ExtraEditorID() : BSExtraData(6) {}
    virtual ~ExtraEditorID();

    BSFixedString editorID;
};

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

ExtraEditorID* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Builds the record in the given memory and stores the name in it.
__forceinline ExtraEditorID* ConstructEditorID(void* memory, const char* name)
{
    ExtraEditorID* extra = new (memory) ExtraEditorID();
    extra->editorID.BSFixedString_ctor(name);
    return extra;
}

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Stores the editor identifier in the list's type-6 record, creating the record when missing; a null name removes it.
void ExtraDataList_SetEditorID(ExtraDataList* list, const char* name)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (name)
    {
        ExtraEditorID* extra = ExtraDataList_GetExtraData(list, 6);
        if (extra)
        {
            BSFixedString newID;
            extra->editorID.BSFixedString_op_assign(*newID.BSFixedString_ctor(name));
            newID.BSFixedString_dtor();
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraEditorID));
            extra = memory ? ConstructEditorID(memory, name) : 0;
            ExtraDataList_AddExtra(list, extra);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra(list, 6);
    }
    scope.Leave();
}
}   // namespace f4m_140095f90

// @f4 0x1400960c0
// ExtraDataList::GetEditorID   extradatalist.cpp:7796
namespace f4m_1400960c0 {
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

extern void BSFixedString_QString(void*);

void ExtraDataList_GetEditorID(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 6);
    if (p)
        BSFixedString_QString((char*)p + 0x18);
}
}   // namespace f4m_1400960c0

// @f4 0x1400960f0
// ExtraDataList::GetStartingAngle   extradatalist.cpp:7255
namespace f4m_1400960f0 {
extern void* ExtraDataList_SetStartingPositionPtr(void*, void*, void*);

struct Out { uint32_t a, b, c; };

Out* ExtraDataList_GetStartingAngle(void* a, Out* out, void* b)
{
    void* p = ExtraDataList_SetStartingPositionPtr(a, b, b);
    char* q = (char*)p + 0x24;
    out->a = *(uint32_t*)q;
    uint32_t second = *(uint32_t*)(q + 4);
    uint32_t third = *(uint32_t*)(q + 8);
    out->c = third;
    out->b = second;
    return out;
}
}   // namespace f4m_1400960f0

// @f4 0x140096130
// ExtraDataList::GetStartingLocation   extradatalist.cpp:7263
namespace f4m_140096130 {
extern void* ExtraDataList_SetStartingPositionPtr(void*, void*, void*);

struct Out { uint32_t a, b, c; };

Out* ExtraDataList_GetStartingLocation(void* a, Out* out, void* b)
{
    void* p = ExtraDataList_SetStartingPositionPtr(a, b, b);
    char* q = (char*)p + 0x18;
    out->a = *(uint32_t*)q;
    uint32_t second = *(uint32_t*)(q + 4);
    uint32_t third = *(uint32_t*)(q + 8);
    out->c = third;
    out->b = second;
    return out;
}
}   // namespace f4m_140096130

// @f4 0x140096250
// ExtraDataList::SetStartingWorldOrCell   extradatalist.cpp:7302
namespace f4m_140096250 {
extern __declspec(thread) uint32_t etMemContextS;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

class TESForm;
class ExtraStartingWorldOrCell;

extern bool ExtraDataList_RemoveExtra(void* list, uint8_t type) throw();
extern BSExtraData* ExtraDataList_GetExtraData(void* list, uint8_t type) throw();
extern BSExtraData* ExtraDataList_AddExtra(void* list, BSExtraData* extra) throw();
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern ExtraStartingWorldOrCell* ExtraStartingWorldOrCell_ctor(ExtraStartingWorldOrCell* extra) throw();

struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class ExtraStartingWorldOrCell : public BSExtraData {
public:
    TESForm* worldOrCell;
};

class ExtraDataList {
public:
    void SetStartingWorldOrCell(TESForm* apWorldOrCell);
private:
    uint8_t pad08[0x20];
};

// src: PC_PDB_2019 0x140096250
void ExtraDataList::SetStartingWorldOrCell(TESForm* apWorldOrCell)
{
    ScopedMemoryContext context(0x5e);

    if (!apWorldOrCell) {
        ExtraDataList_RemoveExtra(this, 0x48);
        return;
    }

    ExtraStartingWorldOrCell* extra = (ExtraStartingWorldOrCell*)ExtraDataList_GetExtraData(this, 0x48);
    if (!extra) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
        if (memory)
            extra = ExtraStartingWorldOrCell_ctor((ExtraStartingWorldOrCell*)memory);
        else
            extra = nullptr;
        ExtraDataList_AddExtra(this, extra);
    }
    extra->worldOrCell = apWorldOrCell;
}
}   // namespace f4m_140096250

// @f4 0x140096330
// ExtraDataList::SetStartingWorldOrCellForRef   extradatalist.cpp:7324
namespace f4m_140096330 {
extern "C" void ExtraDataList_SetStartingWorldOrCell(void* receiver, void* object);

 // src: reasoned name
void ForwardResolvedObject(void* receiver, void* source)
{
    typedef uint8_t* (*ResolveObject)(void*);
    ResolveObject* slots = *static_cast<ResolveObject**>(source);
    uint8_t* object = slots[0x5F0 / sizeof(ResolveObject)](source);
    if (object) {
        void* selected;
        if ((object[0x40] & 1) != 0 ||
            (selected = *reinterpret_cast<void**>(object + 0xC8)) == 0) {
            selected = object;
        }
        ExtraDataList_SetStartingWorldOrCell(receiver, selected);
    }
}
}   // namespace f4m_140096330

// @f4 0x140096380
// ExtraDataList::GetStartingWorldOrCell   extradatalist.cpp:7341
namespace f4m_140096380 {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetStartingWorldOrCell(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x48);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace f4m_140096380

// @f4 0x1400963c0
// ExtraDataList::GetActionFlag   extradatalist.cpp:7356
namespace f4m_1400963c0 {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

int ExtraDataList_GetActionFlag(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xd);
    return p ? *(uint8_t*)((char*)p + 0x18) : 1;
}
}   // namespace f4m_1400963c0

// @f4 0x1400963f0
// ExtraDataList::GetAction   extradatalist.cpp:7363
namespace f4m_1400963f0 {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

bool ExtraDataList_GetAction(void* unused, uint32_t mask)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xd);
    uint32_t v = p ? *(uint8_t*)((char*)p + 0x18) : 1;
    return (mask & v) != 0;
}
}   // namespace f4m_1400963f0

// @f4 0x140096750
// ExtraDataList::ToggleAction   extradatalist.cpp:7422
namespace f4m_140096750 {
struct Object;
struct ExtraDataList;
struct Object3;

struct Object
{
    uint8_t pad0[0x12];
    unsigned char m12;
    uint8_t pad13[0x5];
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
};

struct ExtraDataList
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x17];
    unsigned char m20;
};

struct Object3
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern "C" void* ExtraDataList_AddExtra(void*, void*);
extern "C" Object* ExtraDataList_GetExtraData(void*, unsigned char);
extern "C" Object3* BaseExtraList_UnlinkExtra(void*, int);
extern "C" void* ExtraAction_ctor(void*, unsigned char);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" void* MemoryManager_UpdateInitState(void*, void*);
extern "C" void* BSReadWriteLock_LockForWrite(void*);
extern "C" void BSReadWriteLock_UnlockWrite(void*);

void ExtraDataList_ToggleAction(ExtraDataList* apThis, int aeType)
{
    Object* result;
    void* result2;
    Object3* result3;
    void* result4;
    int value6;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    result = (Object*)(ExtraDataList_GetExtraData(apThis, 0xd));
    if (result != 0)
    {
        int value2;
        if ((aeType & result->m18) != 0)
        {
            value2 = ~aeType & result->m18;
        }
        else
        {
            value2 = aeType | result->m18;
        }
        if (value2 == 1 && result->m20 == 0)
        {
            result2 = BSReadWriteLock_LockForWrite(&apThis->m20);
            result3 = (Object3*)(BaseExtraList_UnlinkExtra(&apThis->m8, result->m12));
            if (result3 != 0)
            {
                result4 = result3->vf0(1);
            }
            if (&apThis->m20 == 0)
            {
                return;
            }
            BSReadWriteLock_UnlockWrite(&apThis->m20);
            return;
        }
        value6 = result->m18;
        result->m18 = (unsigned char)value2;
        return;
    }
    void* value15;
    if (aeType == 1)
    {
        if (DAT_1438cce00 != 2)
        {
            result5 = MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        result6 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x28, 0, 0);
        if (result6 == 0)
        {
            goto L_12d;
        }
        result7 = ExtraAction_ctor(result6, 0);
        value15 = result7;
    }
    else
    {
        if (DAT_1438cce00 != 2)
        {
            result8 = MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        result9 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x28, 0, 0);
        void* value14;
        if (result9 != 0)
        {
            unsigned char value13 = (unsigned char)aeType;
            value13 = (unsigned char)(value13 | 1);
            result10 = ExtraAction_ctor(result9, value13);
            value14 = result10;
        }
        else
        {
            L_12d: ;
            value14 = 0;
        }
        value15 = value14;
    }
    result11 = ExtraDataList_AddExtra(apThis, value15);
}
}   // namespace f4m_140096750

// @f4 0x140096ac0
// ExtraDataList::GetActionRef   extradatalist.cpp:7487
namespace f4m_140096ac0 {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetActionRef(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xd);
    return p ? *(void**)((char*)p + 0x20) : nullptr;
}
}   // namespace f4m_140096ac0

// @f4 0x140096af0
// ExtraDataList::GetObjectHealth   extradatalist.cpp:7495
namespace f4m_140096af0 {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

extern "C" float DAT_142c4b1f0;
float ExtraDataList_GetObjectHealth(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x55);
    return p ? *(float*)((char*)p + 0x18) : DAT_142c4b1f0;
}
}   // namespace f4m_140096af0

// @f4 0x140096b20
// ExtraDataList::SetObjectHealth   extradatalist.cpp:7503
namespace f4m_140096b20 {
struct BSExtraDataVtbl;

struct ExtraObjectHealth
{
    BSExtraDataVtbl* __vftable; // 0x00
    void* pNext;               // 0x08
    unsigned __int16 usFlags;  // 0x10
    unsigned __int8 cEtype;    // 0x12
    char pad[5];               // 0x13
    float fHealth;             // 0x18
};

extern "C" {
extern const unsigned char DAT_142c524c8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned tls_index;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern ExtraObjectHealth* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void ExtraDataList_AddExtra(void* aList, ExtraObjectHealth* aExtra);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);
}

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// ExtraDataList_SetObjectHealth - ExtraDataList::SetObjectHealth  // src: PC_PDB_2019 0x140096b20
void ExtraDataList_SetObjectHealth(void* aList, float afHealth)
{
    Marker marker;

    ExtraObjectHealth* extra = ExtraDataList_GetExtraData(aList, 0x55);
    if (extra != nullptr)
    {
        extra->fHealth = afHealth;
    }
    else
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ExtraObjectHealth* created = (ExtraObjectHealth*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
        if (created != nullptr)
        {
            extra = created;
            extra->pNext = nullptr;
            extra->usFlags = 0;
            extra->cEtype = 85;
            extra->fHealth = afHealth;
            extra->__vftable = (BSExtraDataVtbl*)DAT_142c524c8;
        }
        else
        {
            extra = nullptr;
        }
        ExtraDataList_AddExtra(aList, extra);
    }

    etMemContextS = marker.saved;
}
}   // namespace f4m_140096b20

// @f4 0x140096c00
// ExtraDataList::RemoveObjectHealth   extradatalist.cpp:7513
namespace f4m_140096c00 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kObjectHealth type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveObjectHealthExtraData(ExtraDataList* list)
{
    const unsigned char objectHealthType = 0x55;
    return ExtraDataList_RemoveExtra(list, objectHealthType);
}
}   // namespace f4m_140096c00

// @f4 0x140096cc0
// ExtraDataList::AddFactionChangesExtra   extradatalist.cpp:14501
namespace f4m_140096cc0 {
extern __declspec(thread) int32_t etMemContextS;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

struct MemoryContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void MemoryManager_UpdateInitState(void* buffer, uint32_t* fence);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
};

struct FACTION_RANK
{
    void* faction;
    int8_t rank;
    uint8_t pad09[7];
};

class TESFaction;

class ExtraFactionChanges : public BSExtraData
{
public:
    bool bRemoveCrimeFaction;
    uint8_t pad19[7];
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;
    TESFaction* pCrimeFaction;

    void AddFactionChanges(const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& changes);
};

class ExtraDataList;
BSExtraData* ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
ExtraFactionChanges* ExtraFactionChanges_ctor(void* memory, const ExtraFactionChanges& other);

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type);
    void AddFactionChangesExtra(const ExtraFactionChanges& arCopyFrom);
};

// src: PC_PDB_2019 0x140096cc0
void ExtraDataList::AddFactionChangesExtra(const ExtraFactionChanges& arCopyFrom)
{
    MemoryContext context;
    context.Enter(0x5e);

    ExtraFactionChanges* existing = static_cast<ExtraFactionChanges*>(GetByType(0x5b));
    if (!existing)
    {
        void* memory = AllocateExtra(sizeof(ExtraFactionChanges));
        ExtraDataList_AddExtra(this, memory ? ExtraFactionChanges_ctor(memory, arCopyFrom) : nullptr);
    }
    else
    {
        existing->AddFactionChanges(arCopyFrom.FactionChangesA);
        existing->pCrimeFaction = arCopyFrom.pCrimeFaction;
    }

    context.Leave();
}
}   // namespace f4m_140096cc0

// @f4 0x140096db0
// ExtraDataList::GetFactionChangesExtra   extradatalist.cpp:14518
namespace f4m_140096db0 {
class ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFactionChanges and the locked ExtraDataList lookup.
BSExtraData* GetFactionChangesExtraData(const ExtraDataList* list)
{
    const unsigned char factionChangesType = 0x5b;
    return ExtraDataList_GetExtraData(list, factionChangesType);
}
}   // namespace f4m_140096db0

// @f4 0x140096dc0
// ExtraDataList::RemoveFactionChangesExtra   extradatalist.cpp:14523
namespace f4m_140096dc0 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFactionChanges type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveFactionChangesExtraData(ExtraDataList* list)
{
    const unsigned char factionChangesType = 0x5b;
    return ExtraDataList_RemoveExtra(list, factionChangesType);
}
}   // namespace f4m_140096dc0

// @f4 0x140096eb0
// ExtraDataList::AddOverrideRangeExtra   extradatalist.cpp:17374
namespace f4m_140096eb0 {
struct TagEntry_140090600;
// src: symbol map (MemoryManager::Allocate)
struct TaggedRecord;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);

struct Object_140096eb0 {
	void* vtable;       
	uint64_t unk08;     
	uint16_t unk10;     
	uint8_t unk12;      
	uint8_t unk13;      
	uint8_t unk14;      
	uint8_t unk15;      
	uint8_t unk16;      
	uint8_t unk17;      
	float minDist;      
	float maxDist;      
};

extern void* DAT_142c52928;
TaggedRecord* ExtraDataList_GetExtraData(void*, char);
void ExtraDataList_AddExtra(void*, TagEntry_140090600*);

void ExtraDataList_AddOverrideRangeExtra(void* owner, float minDist, float maxDist)
{
	Object_140096eb0* extra =
		static_cast<Object_140096eb0*>(reinterpret_cast<void*>(ExtraDataList_GetExtraData(owner, 0x26)));

	if (extra == 0) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
		extra = static_cast<Object_140096eb0*>(memory);
		if (memory != 0) {
			extra->unk08 = 0;
			extra->unk10 = 0;
			extra->unk12 = 0x26;
			extra->vtable = &DAT_142c52928;
		} else {
			extra = static_cast<Object_140096eb0*>(memory);
		}
		ExtraDataList_AddExtra(owner, reinterpret_cast<TagEntry_140090600*>(extra));
	}

	extra->maxDist = maxDist;
	extra->minDist = minDist;
}
}   // namespace f4m_140096eb0

// @f4 0x140096fa0
// ExtraDataList::GetOverrideRangeMaxDistance   extradatalist.cpp:17401
namespace f4m_140096fa0 {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

float ExtraDataList_GetOverrideRangeMaxDistance(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x26);
    return p ? *(float*)((char*)p + 0x1c) : 0.0f;
}
}   // namespace f4m_140096fa0

// @f4 0x140096fd0
// ExtraDataList::GetOverrideRangeMinDistance   extradatalist.cpp:17413
namespace f4m_140096fd0 {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

float ExtraDataList_GetOverrideRangeMinDistance(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x26);
    return p ? *(float*)((char*)p + 0x18) : 0.0f;
}
}   // namespace f4m_140096fd0

// @f4 0x140097000
// ExtraDataList::AddSoundOutputOverrideExtra   extradatalist.cpp:17425
namespace f4m_140097000 {
// src: PC_PDB_2019 0x140097000
class BGSSoundOutput { public: char pad[80]; };
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void* ExtraDataList_GetExtraData(void* self, unsigned char type);
    void* ExtraDataList_AddExtra(void* self, void* extra);
    void* MemoryManager_Allocate(void* self, unsigned __int64 size, int align, bool init);
    void MemoryManager_UpdateInitState(char* buf, unsigned int* fence);
}

class BSExtraData {
public:
    BSExtraData() : next(0), field10(0), type(0x9e) {}
    virtual ~BSExtraData() {}
    void* next;
    unsigned short field10;
    unsigned char type;
    char pad14[5];
};
class ExtraSoundOutputOverride : public BSExtraData {
public:
    ExtraSoundOutputOverride() : sound(0) {}
    void* sound;
    void* operator new(unsigned __int64 size) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    }
};

class ExtraDataList {
    char pad0[8];
    void* BaseExtraList;
    char pad1[0x18];
public:
    void AddSoundOutputOverrideExtra(BGSSoundOutput* apSound);
};
void ExtraDataList::AddSoundOutputOverrideExtra(BGSSoundOutput* apSound)
{
    void* existing = ExtraDataList_GetExtraData(this, 0x9e);
    if (!existing) {
        ExtraSoundOutputOverride* p = new ExtraSoundOutputOverride();
        ExtraDataList_AddExtra(this, p);
        p->sound = apSound;
    } else
        ((ExtraSoundOutputOverride*)existing)->sound = apSound;
}
}   // namespace f4m_140097000

// @f4 0x1400970d0
// ExtraDataList::GetSoundOutputOverride   extradatalist.cpp:17451
namespace f4m_1400970d0 {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetSoundOutputOverride(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x9e);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace f4m_1400970d0

// @f4 0x1400971c0
// ExtraDataList::GetDismembermentExtra   extradatalist.cpp:14556
namespace f4m_1400971c0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kDismemberedLimbs and the locked ExtraDataList lookup.
BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* list)
{
    const unsigned char dismemberedLimbsType = 0x5c;
    return ExtraDataList_GetExtraData(list, dismemberedLimbsType);
}
}   // namespace f4m_1400971c0

// @f4 0x1400971d0
// ExtraDataList::RemoveDismembermentExtra   extradatalist.cpp:14560
namespace f4m_1400971d0 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kDismemberedLimbs type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveDismemberedLimbsExtraData(ExtraDataList* list)
{
    const unsigned char dismemberedLimbsType = 0x5c;
    return ExtraDataList_RemoveExtra(list, dismemberedLimbsType);
}
}   // namespace f4m_1400971d0

// @f4 0x1400971e0
// ExtraDataList::GetActorCauseExtra   extradatalist.cpp:14565
namespace f4m_1400971e0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kActorCause and the locked ExtraDataList lookup.
BSExtraData* GetActorCauseExtraData(const ExtraDataList* list)
{
    const unsigned char actorCauseType = 0x5d;
    return ExtraDataList_GetExtraData(list, actorCauseType);
}
}   // namespace f4m_1400971e0

// @f4 0x140097380
// ExtraDataList::GetCombatStyle   extradatalist.cpp:14591
namespace f4m_140097380 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetCombatStyle(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x65); if (r) return *(void**)((char*)r + 0x18); else return nullptr; }
}   // namespace f4m_140097380

// @f4 0x1400973b0
// ExtraDataList::SetCombatStyle   extradatalist.cpp:14597
namespace f4m_1400973b0 {
struct BSExtraDataVtbl;

struct ExtraCombatStyle
{
    BSExtraDataVtbl* __vftable; // 0x00
    void* pNext;               // 0x08
    unsigned __int16 usFlags;  // 0x10
    unsigned __int8 cEtype;    // 0x12
    char pad[5];               // 0x13
    void* pCombatStyle;        // 0x18
};

extern "C" {
extern const unsigned char DAT_142c525a8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned tls_index;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern ExtraCombatStyle* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void ExtraDataList_AddExtra(void* aList, ExtraCombatStyle* aExtra);
// ExtraDataList::RemoveExtra  // src: PDB 1.10.155
extern void ExtraDataList_RemoveExtra(void* aList, unsigned char aType);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);
}

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// ExtraDataList_SetCombatStyle - ExtraDataList::SetCombatStyle  // src: PDB 1.10.155
void ExtraDataList_SetCombatStyle(void* aList, void* apCombatStyle)
{
    Marker marker;

    if (apCombatStyle == nullptr)
    {
        ExtraDataList_RemoveExtra(aList, 0x65);
    }
    else
    {
        ExtraCombatStyle* extra = ExtraDataList_GetExtraData(aList, 0x65);
        if (extra != nullptr)
        {
            extra->pCombatStyle = apCombatStyle;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            ExtraCombatStyle* created = (ExtraCombatStyle*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
            if (created != nullptr)
            {
                extra = created;
                extra->pNext = nullptr;
                extra->usFlags = 0;
                extra->cEtype = 101;
                extra->pCombatStyle = apCombatStyle;
                extra->__vftable = (BSExtraDataVtbl*)DAT_142c525a8;
            }
            else
            {
                extra = nullptr;
            }
            ExtraDataList_AddExtra(aList, extra);
        }
    }

    etMemContextS = marker.saved;
}
}   // namespace f4m_1400973b0

// @f4 0x140097490
// ExtraDataList::GetAmmoCount   extradatalist.cpp:14673
namespace f4m_140097490 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
uint32_t ExtraDataList_GetAmmoCount(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x6a); if (r) return *(uint32_t*)((char*)r + 0x18); else return 0; }
}   // namespace f4m_140097490

// @f4 0x1400977e0
// ExtraDataList::NotifyGuardsAboutActivation   extradatalist.cpp:10684
namespace f4m_1400977e0 {
struct ExtraData
{
    virtual ~ExtraData();
    ExtraData* next;
    uint16_t recordFlags;
    uint8_t type;
};
struct ExtraDataReadLock
{
    uint32_t ownerThread;
    uint32_t state;
};
struct ExtraDataList
{
    void* vtable;
    ExtraData* head;
    ExtraData** tailLink;
    uint8_t* presence;
    ExtraDataReadLock lock;
};
struct RecordContext;
struct RecordVisitor;

ExtraData* ExtraDataList_UnlinkExtra(ExtraDataList* list, uint8_t type);
void ExtraGuardedRefData_NotifyGuardsAboutActivation(ExtraData* records, RecordContext* context, RecordVisitor* visitor);
void BSReadWriteLock_LockForRead(ExtraDataReadLock* lock);
void BSReadWriteLock_UnlockRead(ExtraDataReadLock* lock);

inline bool HasExtraData(const uint8_t* presence, uint8_t type)
{
    if (!presence || type / 8 >= 0x1b)
        return false;
    const uint8_t bit = static_cast<uint8_t>(1u << (type % 8));
    return (presence[type / 8] & bit) != 0;
}

inline ExtraData* FindExtraData(const ExtraDataList* list, uint8_t type)
{
    ExtraData* found = 0;
    if (HasExtraData(list->presence, type))
    {
        for (ExtraData* entry = list->head; entry && !found; entry = entry->next)
        {
            if (entry->type == type)
                found = entry;
        }
    }
    return found;
}

struct ExtraDataReadScope
{
    ExtraDataReadLock* lock;

    void Enter(ExtraDataReadLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void ExtraDataList_NotifyGuardsAboutActivation(ExtraDataList* list, RecordContext* context, RecordVisitor* visitor, bool remove)
{
    const uint8_t type = 0x78;
    if (remove)
    {
        ExtraData* records = ExtraDataList_UnlinkExtra(list, type);
        if (records)
        {
            ExtraGuardedRefData_NotifyGuardsAboutActivation(records, context, visitor);
            delete records;
        }
    }
    else
    {
        ExtraDataReadScope scope;
        scope.Enter(&list->lock);
        ExtraData* records = FindExtraData(list, type);
        if (records)
            ExtraGuardedRefData_NotifyGuardsAboutActivation(records, context, visitor);
        scope.Leave();
    }
}
}   // namespace f4m_1400977e0

// @f4 0x1400978b0
// ExtraDataList::SetIgnoredBySandbox   extradatalist.cpp:14887
namespace f4m_1400978b0 {
extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    BSExtraData* pNext;   // 08
    char unk10[0x8];      // 10 (fields this function does not touch)
};

// src: PC_PDB_2019 (ExtraIgnoredBySandbox)
class ExtraIgnoredBySandbox : public BSExtraData
{
public:
    ExtraIgnoredBySandbox() throw();
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kIgnoredBySandbox = 0x7c
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetIgnoredBySandbox(bool abVal);

    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    bool RemoveExtra(unsigned char aeType) throw();
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char aeType) throw();

// src: PC_PDB_2019 0x1400978b0
// void ExtraDataList::SetIgnoredBySandbox(bool abVal) (Shared/ExtraData/ExtraDataList.cpp): adds or removes the
// ignored-by-sandbox marker.
void ExtraDataList::SetIgnoredBySandbox(bool abVal)
{
    MemoryContextScope scope(0x5e);
    if (abVal) {
        if (!ExtraDataList_GetExtraData(this, kIgnoredBySandbox))
            AddExtra(new ExtraIgnoredBySandbox);
    } else {
        RemoveExtra(kIgnoredBySandbox);
    }
}
}   // namespace f4m_1400978b0

// @f4 0x140097ac0
// ExtraDataList::GetHeadTrackingWeight   extradatalist.cpp:15760
namespace f4m_140097ac0 {
extern float DAT_142c48d60;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
float ExtraDataList_GetHeadTrackingWeight(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x94); if (r) return *(float*)((char*)r + 0x18); else return DAT_142c48d60; }
}   // namespace f4m_140097ac0

// @f4 0x140097bf0
// ExtraDataList::GetFavorCost   extradatalist.cpp:15788
namespace f4m_140097bf0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
float ExtraDataList_GetFavorCost(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x97); if (r) return *(float*)((char*)r + 0x18); else return 0.0f; }
}   // namespace f4m_140097bf0

// @f4 0x140097c20
// ExtraDataList::GetUniqueID   extradatalist.cpp:16042
namespace f4m_140097c20 {
// Reads the two values of the list's type-0x9F extra data, or zeroes when the list has none.

class BSExtraData
{
public:
	virtual void Unk00();

	BSExtraData* next;  // 08
	uint16_t unk10;     // 10
	uint8_t type;       // 12
	uint8_t unk13;      // 13
	uint32_t unk14;     // 14
};

class ExtraValuePair : public BSExtraData
{
public:
	uint16_t first;   // 18
	uint16_t unk1A;   // 1A
	uint32_t second;  // 1C
};

class ExtraDataList
{
public:
	BSExtraData* ExtraDataList_GetExtraData(uint8_t a_type);
	void ExtraDataList_GetUniqueID(uint16_t* a_first, uint32_t* a_second);
};

void ExtraDataList::ExtraDataList_GetUniqueID(uint16_t* a_first, uint32_t* a_second)
{
	ExtraValuePair* extra = static_cast<ExtraValuePair*>(ExtraDataList_GetExtraData(0x9F));
	if (extra) {
		*a_first = extra->first;
		*a_second = extra->second;
	} else {
		*a_first = 0;
		*a_second = 0;
	}
}
}   // namespace f4m_140097c20

// @f4 0x140097e80
// ExtraDataList::GetHorse   extradatalist.cpp:15872
namespace f4m_140097e80 {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(void* extraDataList, uint8_t type);
extern uint32_t BSUntypedPointerHandle_hNull;
}

// src: reasoned name from the type 0x7B lookup and default value.
uint32_t* CopyExtraData7BValue(void* extraDataList, uint32_t* result)
{
    const uint8_t* extra = ExtraDataList_GetExtraData(extraDataList, 0x7B);
    const uint32_t* value = extra
        ? reinterpret_cast<const uint32_t*>(extra + 0x18)
        : &BSUntypedPointerHandle_hNull;
    *result = *value;
    return result;
}
}   // namespace f4m_140097e80

// @f4 0x140097fc0
// ExtraDataList::GetForcedLandingMarker   extradatalist.cpp:15903
namespace f4m_140097fc0 {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t type);
extern uint32_t BSUntypedPointerHandle_hNull;
}

// src: reasoned name
uint32_t* GetTypeA4ValueOrDefault(void* owner, uint32_t* result)
{
    const uint8_t* record = ExtraDataList_GetExtraData(owner, 0xA4);
    const uint32_t* value = record
        ? reinterpret_cast<const uint32_t*>(record + 0x18)
        : &BSUntypedPointerHandle_hNull;
    *result = *value;
    return result;
}
}   // namespace f4m_140097fc0

// @f4 0x140098000
// ExtraDataList::SetForcedTarget   extradatalist.cpp:15911
namespace f4m_140098000 {
struct TagEntry_140090600;

extern __declspec(thread) int32_t etMemContextS;
extern int DAT_1438cce00;
extern uint32_t BSUntypedPointerHandle_hNull;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);
void ExtraDataList_RemoveExtra(void* owner, char tag);

// src: RTTI
class BSExtraData {
public:
    BSExtraData(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 0x08
    uint16_t flags;      // 0x10
    uint8_t type;        // 0x12
};

struct TargetHandle_140098000 {
    uint32_t value;
    TargetHandle_140098000(const TargetHandle_140098000& o) : value(o.value) {}
};

// src: RTTI
class ExtraForcedTarget : public BSExtraData {
public:
    ExtraForcedTarget(TargetHandle_140098000 h) : BSExtraData(0x9d), hTarget(h) {}
    virtual ~ExtraForcedTarget();
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*) {}

    TargetHandle_140098000 hTarget;     // 0x18  // src: PC_PDB_2019 ExtraForcedTarget
};
void ExtraDataList_AddExtra(void*,TagEntry_140090600*);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_140098000 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x140098000
void ExtraDataList_SetForcedTarget(void* owner, const TargetHandle_140098000& ahRef)
{
    AllocationContext_140098000 scope;
    scope.Enter(0x5e);
    if (ahRef.value == BSUntypedPointerHandle_hNull) {
        ExtraDataList_RemoveExtra(owner, (char)0x9d);
    } else {
        ExtraForcedTarget* extra = (ExtraForcedTarget*)ExtraDataList_GetExtraData(owner, (char)0x9d);
        if (!extra) {
            ExtraForcedTarget* created = new ExtraForcedTarget(ahRef);
            ExtraDataList_AddExtra(owner, (TagEntry_140090600*)created);
        } else {
            extra->hTarget = ahRef;
        }
    }
    scope.Leave();
}
}   // namespace f4m_140098000

// @f4 0x140098100
// ExtraDataList::GetForcedTarget   extradatalist.cpp:15933
namespace f4m_140098100 {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t type);
extern uint32_t BSUntypedPointerHandle_hNull;
}

// src: reasoned name
uint32_t* CopyExtraDataValue9D(void* owner, uint32_t* result)
{
    const uint8_t* extra = ExtraDataList_GetExtraData(owner, 0x9D);
    const uint32_t* value = extra
        ? reinterpret_cast<const uint32_t*>(extra + 0x18)
        : &BSUntypedPointerHandle_hNull;
    *result = *value;
    return result;
}
}   // namespace f4m_140098100

// @f4 0x140098140
// ExtraDataList::AddAttachedArrow3D   extradatalist.cpp:15796
namespace f4m_140098140 {
// Under memory context 0x5E and the owner's lock: finds the owner's entry of
// kind 0x98, creating and adding a new one when it is missing, then passes
// the key and value on to that entry.

extern __declspec(thread) uint32_t etMemContextS;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern uint32_t DAT_1436d12e8;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Lock_FUN_140098140 { uint32_t pad[2]; };
void BSReadWriteLock_LockForWrite(Lock_FUN_140098140* lock);
void BSReadWriteLock_UnlockWrite(Lock_FUN_140098140* lock);

struct Owner_FUN_140098140
{
    void* vtbl;
    char list[0x18];
    Lock_FUN_140098140 lock;
};

struct ContextSave_FUN_140098140
{
    explicit ContextSave_FUN_140098140(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140098140
{
    explicit LockGuard_FUN_140098140(Lock_FUN_140098140* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    void Release() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
    Lock_FUN_140098140* lock;
};

void* ExtraDataList_GetExtraData(Owner_FUN_140098140* owner, uint8_t kind);
void* ExtraAttachedArrows3D_ctor(void* memory, uint32_t id);
void BaseExtraList_AddExtra(void* list, void* entry);
void ExtraAttachedArrows3D_Add(void* entry, void* key, void* value);

void ExtraDataList_AddAttachedArrow3D(Owner_FUN_140098140* owner, void** key, void* value)
{
    ContextSave_FUN_140098140 save(0x5e);
    LockGuard_FUN_140098140 guard(&owner->lock);
    void* entry = ExtraDataList_GetExtraData(owner, 0x98);
    if (!entry)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false);
        if (memory)
            entry = ExtraAttachedArrows3D_ctor(memory, DAT_1436d12e8);
        else
            entry = 0;
        BaseExtraList_AddExtra(owner->list, entry);
    }
    ExtraAttachedArrows3D_Add(entry, *key, value);
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140098140

// @f4 0x140098260
// ExtraDataList::SetAlphaCutoff   extradatalist.cpp:15819
namespace f4m_140098260 {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned) throw();
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(NULL), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;  // 0x08
    uint16_t     flags; // 0x10
    uint8_t      type;  // 0x12
};

// src: RTTI
class ExtraAlphaCutoff : public BSExtraData
{
public:
    ExtraAlphaCutoff() : BSExtraData(0x9A), cutoff(0), enabled(0) {}
    virtual ~ExtraAlphaCutoff();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void  operator delete(void*) {}

    uint8_t cutoff;  // 0x18
    uint8_t enabled; // 0x19
};

// src: Bethesda's ExtraDataList
class ExtraDataList
{
public:
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type) throw(); // GetByType
    void         ExtraDataList_AddExtra(BSExtraData* data) throw(); // Add
    void         ExtraDataList_SetAlphaCutoff(uint8_t cutoff, uint8_t enabled);
};

// Sets the alpha cutoff extra data, adding it when missing (in memory context 0x5E).
void ExtraDataList::ExtraDataList_SetAlphaCutoff(uint8_t cutoff, uint8_t enabled)
{
    MemoryContextScope context(0x5E);
    ExtraAlphaCutoff* extra = static_cast<ExtraAlphaCutoff*>(ExtraDataList_GetExtraData(0x9A));
    if (!extra)
    {
        extra = new ExtraAlphaCutoff;
        ExtraDataList_AddExtra(extra);
    }
    extra->cutoff = cutoff;
    extra->enabled = enabled;
}
}   // namespace f4m_140098260

// @f4 0x140098350
// ExtraDataList::GetAlphaCutoff   extradatalist.cpp:15842
namespace f4m_140098350 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

uint8_t ExtraDataList_GetAlphaCutoff(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x9a);
    if (p)
        return *(uint8_t*)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_140098350

// @f4 0x140098380
// ExtraDataList::GetAlphaCutoffOriginal   extradatalist.cpp:15835
namespace f4m_140098380 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

uint8_t ExtraDataList_GetAlphaCutoffOriginal(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x9a);
    if (p)
        return *(uint8_t*)((char*)p + 0x19);
    return 0;
}
}   // namespace f4m_140098380

// @f4 0x140098530
// ExtraDataList::GetExtraFlag   extradatalist.cpp:16087
namespace f4m_140098530 {
struct BSExtraData {
    void* vtable;
    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad13[5];
    uint32_t flags;
};

struct BaseExtraList {
    BSExtraData* pHead;
    BSExtraData** ppTail;
    uint8_t* pFlags;

    bool HasType(uint8_t aType) const {
        if (!pFlags) return false;
        const uint8_t ucBits = pFlags[aType >> 3];
        return (ucBits & (1 << (aType & 7))) != 0;
    }
};

struct BSReadWriteLock {
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
    void LockForRead();
    void UnlockRead();
};

struct BSIntrusiveRefCounted { uint32_t uiRefCount; };

struct BSAutoLockRead {
    BSReadWriteLock* pLock;
    explicit BSAutoLockRead(BSReadWriteLock& aLock) : pLock(&aLock) { pLock->LockForRead(); }
    ~BSAutoLockRead() { if (pLock) pLock->UnlockRead(); }
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BaseExtraList Extra;
    BSReadWriteLock ExtraRWLock;
    bool GetExtraFlag(int aeFlag) const;
};

// src: PC_PDB_2019 0x140098530
bool ExtraDataList::GetExtraFlag(int aeFlag) const {
    BSAutoLockRead lock(const_cast<ExtraDataList*>(this)->ExtraRWLock);
    bool bResult;
    BSExtraData* pFound = 0;
    if (Extra.HasType(0xA0)) {
        for (BSExtraData* pCur = Extra.pHead; pCur && !pFound; pCur = pCur->next) {
            if (pCur->type == 0xA0) pFound = pCur;
        }
        if (pFound) bResult = (pFound->flags & (uint32_t)aeFlag) != 0;
        else bResult = false;
    }
    else { bResult = false; }
    return bResult;
}
}   // namespace f4m_140098530

// @f4 0x1400985c0
// ExtraDataList::GetExtraAliasInstanceArray   extradatalist.cpp:14999
namespace f4m_1400985c0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kAliasInstanceArray and the locked ExtraDataList lookup.
BSExtraData* GetAliasInstanceArrayExtraData(const ExtraDataList* list)
{
    const unsigned char aliasInstanceArrayType = 0x88;
    return ExtraDataList_GetExtraData(list, aliasInstanceArrayType);
}
}   // namespace f4m_1400985c0

// @f4 0x1400986c0
// ExtraDataList::RemoveAliasFromExtraInstanceArray   extradatalist.cpp:15023
namespace f4m_1400986c0 {
struct Object;
struct ExtraDataList;
struct Object3;

struct Object
{
    uint8_t pad0[0x12];
    unsigned char m12; // +0x12
    uint8_t pad13[0x15];
    int m28; // +0x28
};

struct ExtraDataList
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void* vf0(int);
};

extern __declspec(thread) unsigned int BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) int etMemContextS;
Object* ExtraDataList_GetExtraData(void*, unsigned char);
Object3* BaseExtraList_UnlinkExtra(void*, int);
void* ExtraAliasInstanceArray_RemoveAlias(Object*, void*);
void* BSReadWriteLock_LockForWrite(void*);
void* BSReadWriteLock_UnlockWrite(void*);

void ExtraDataList_RemoveAliasFromExtraInstanceArray(ExtraDataList* apThis, void* apAlias)
{
    int value = etMemContextS;
    etMemContextS = 0x5e;
    Object* result = (Object*)(ExtraDataList_GetExtraData(apThis, 0x88));
    void* value10 = apAlias;
    if (result != 0)
    {
        ExtraAliasInstanceArray_RemoveAlias(result, apAlias);
        void* value9 = apAlias;
        if (result->m28 == 0)
        {
            void* value8 = apAlias;
            if ((((uint8_t)(BGSSaveLoadGame_iThreadSpecificFlags >> 3) & 1)) == 0)
            {
                BSReadWriteLock_LockForWrite(&apThis->m20);
                Object3* result4 = (Object3*)(BaseExtraList_UnlinkExtra(&apThis->m8, result->m12));
                if (result4 != 0)
                {
                    result4->vf0(1);
                }
                if (&apThis->m20 != 0)
                {
                    BSReadWriteLock_UnlockWrite(&apThis->m20);
                }
                value8 = &apThis->m20;
            }
            value9 = value8;
        }
        value10 = value9;
    }
    etMemContextS = value;
}
}   // namespace f4m_1400986c0

// @f4 0x1400987b0
// ExtraDataList::PrinttoDebugTextAliasInstancePackageLists   extradatalist.cpp:15144
namespace f4m_1400987b0 {
class BSExtraData;
class ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
void ExtraAliasInstanceArray_PrinttoDebugtxtPackageList(BSExtraData* instances, void* output);

// src: quest, alias and package list diagnostic strings in the output helper.
void PrintQuestAliasPackages(const ExtraDataList* list, void* output)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = ExtraDataList_GetExtraData(list, aliasInstanceType);
    if (instances)
        ExtraAliasInstanceArray_PrinttoDebugtxtPackageList(instances, output);
}
}   // namespace f4m_1400987b0

// @f4 0x1400988c0
// ExtraDataList::HasKeyWordOnAlias   extradatalist.cpp:15406
namespace f4m_1400988c0 {
struct ReferenceCounter
{
    virtual void Destroy();
    virtual void DeleteThis();

    long references;

    void Acquire()
    {
        _InterlockedIncrement(&references);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ExtraDataList;

struct ObjectReference
{
    void* formVtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    ReferenceCounter handle;

    bool UsesReferenceData() const
    {
        return (flags & 0x20) ? true : false;
    }

    ExtraDataList* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraDataList* const*>(
            reinterpret_cast<const char*>(this) + extraDataOffset);
    }
};

struct ReferenceHandle
{
    uint32_t value;
    explicit ReferenceHandle(uint32_t handle) : value(handle) {}
};

struct ExtraReferenceHandle
{
    void* vtable;
    void* next;
    uint16_t flags;
    uint8_t type;
    uint32_t state;
    ReferenceHandle reference;
};

struct ExtraReferenceList;
struct ReferenceSearch;

void* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);

struct OwnedReference
{
    ObjectReference* reference;

    ExtraReferenceList* FindList(ExtraDataList* fallback) const
    {
        if (reference && reference->UsesReferenceData())
            return static_cast<ExtraReferenceList*>(ExtraDataList_GetExtraData(reference->GetExtraData(), 0x88));
        return static_cast<ExtraReferenceList*>(ExtraDataList_GetExtraData(fallback, 0x88));
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

extern const ReferenceHandle BSUntypedPointerHandle_hNull;

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const ReferenceHandle* handle, ObjectReference** reference);
bool ExtraAliasInstanceArray_HasKeyWord(ExtraReferenceList* list, const ReferenceSearch* search);

bool ExtraDataList_HasKeyWordOnAlias(ExtraDataList* list, const ReferenceSearch* search)
{
    const ExtraReferenceHandle* extra = static_cast<const ExtraReferenceHandle*>(ExtraDataList_GetExtraData(list, 0x1c));
    const ReferenceHandle& selected = extra
        ? ReferenceHandle(extra->reference.value)
        : ReferenceHandle(BSUntypedPointerHandle_hNull.value);
    ReferenceHandle handle = selected;
    OwnedReference resolved = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &resolved.reference);
    OwnedReference reference = resolved;

    ExtraReferenceList* references = reference.FindList(list);
    const bool found = references && ExtraAliasInstanceArray_HasKeyWord(references, search);
    reference.Release();
    return found;
}
}   // namespace f4m_1400988c0

// @f4 0x140098b40
// ExtraDataList::IsEssentialFromAlias   extradatalist.cpp:15454
namespace f4m_140098b40 {
class BSExtraData;
class ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
bool ExtraAliasInstanceArray_IsEssential(BSExtraData* instances);

// src: CommonLibF4 BGSBaseAlias::FLAGS::kEssential and the alias instance scan.
bool HasEssentialAlias(const ExtraDataList* list)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = ExtraDataList_GetExtraData(list, aliasInstanceType);
    return instances ? ExtraAliasInstanceArray_IsEssential(instances) : false;
}
}   // namespace f4m_140098b40

// @f4 0x140098b70
// ExtraDataList::IsProtectedFromAlias   extradatalist.cpp:15468
namespace f4m_140098b70 {
class BSExtraData;
class ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
bool ExtraAliasInstanceArray_IsProtected(BSExtraData* instances);

// src: CommonLibF4 BGSBaseAlias::FLAGS::kProtected and the alias instance scan.
bool HasProtectedAlias(const ExtraDataList* list)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = ExtraDataList_GetExtraData(list, aliasInstanceType);
    return instances ? ExtraAliasInstanceArray_IsProtected(instances) : false;
}
}   // namespace f4m_140098b70

// @f4 0x140098ba0
// ExtraDataList::GetAliasID   extradatalist.cpp:15070
namespace f4m_140098ba0 {
class BSExtraData;
class ExtraDataList;
class TESQuest;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
unsigned int ExtraAliasInstanceArray_GetAliasID(BSExtraData* instances, const TESQuest* quest);

// src: CommonLibF4 aliasID and the quest-keyed alias instance search.
unsigned int FindAliasIDForQuest(const ExtraDataList* list, const TESQuest* quest)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = ExtraDataList_GetExtraData(list, aliasInstanceType);
    return instances ? ExtraAliasInstanceArray_GetAliasID(instances, quest) : 0xffffffffu;
}
}   // namespace f4m_140098ba0

// @f4 0x140098be0
// ExtraDataList::GetForcedVoiceType   extradatalist.cpp:15129
namespace f4m_140098be0 {
uint64_t ExtraDataList_ForEachAliasInExtraInstanceArray(uint64_t, uint64_t);

extern unsigned char DAT_142c52e40[];

uint64_t ExtraDataList_GetForcedVoiceType(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c52e40);
    ExtraDataList_ForEachAliasInExtraInstanceArray(arg1, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value4 = localState1.value2;
    return value4;
}
}   // namespace f4m_140098be0

// @f4 0x140098c20
// ExtraDataList::IsInAlias   extradatalist.cpp:15084
namespace f4m_140098c20 {
class BGSRefAlias;
class TESQuest;

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* next;
    unsigned short flags;
    unsigned char type;
};

struct BGSRefAliasInstanceData {
    TESQuest* quest;
    const BGSRefAlias* alias;
    void* instancedPackages;

    bool operator==(const BGSRefAlias* other) const { return alias == other; }
};

template <class T>
class AliasArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(data)[index];
    }

    template <class Key>
    unsigned int Find(const Key& key) const {
        const unsigned int count = size;
        unsigned int found = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < count && found == static_cast<unsigned int>(-1); ++i) {
            if ((*this)[i] == key)
                found = i;
        }
        return found;
    }
};

struct ExtraAliasInstanceArray : public BSExtraData {
    AliasArray<BGSRefAliasInstanceData> aliases;
};

enum { kExtraAliasInstanceArray = 0x88 };

class ExtraDataList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    bool IsInAlias(const BGSRefAlias* apAlias) const;
};

// src: PC_PDB_2019 0x140098c20
bool ExtraDataList::IsInAlias(const BGSRefAlias* apAlias) const
{
    const ExtraAliasInstanceArray* extra =
        static_cast<const ExtraAliasInstanceArray*>(GetExtraData(kExtraAliasInstanceArray));
    bool found = false;
    if (extra)
        found = extra->aliases.Find(apAlias) != static_cast<unsigned int>(-1);
    return found;
}
}   // namespace f4m_140098c20

// @f4 0x140098c90
// ExtraDataList::GetCurrentAliasPackage   extradatalist.cpp:15138
namespace f4m_140098c90 {
class ExtraDataList;
class BSExtraData;
class TESPackage;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
TESPackage* ExtraAliasInstanceArray_FindCurrentPackage(BSExtraData* instances, void* context);

// src: CommonLibF4 BGSRefAliasInstanceData::instancedPackages and the package search.
TESPackage* FindMatchingAliasPackage(const ExtraDataList* list, void* context)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = ExtraDataList_GetExtraData(list, aliasInstanceType);
    return instances ? ExtraAliasInstanceArray_FindCurrentPackage(instances, context) : 0;
}
}   // namespace f4m_140098c90

// @f4 0x140098e80
// ExtraDataList::IsPromotedRefOwner   extradatalist.cpp:15519
namespace f4m_140098e80 {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
bool ExtraPromotedRef_IsOwner(BSExtraData* record, const void* entry);

// src: CommonLibF4 kPromotedRef and the locked pointer membership test.
bool ContainsPromotedRefEntry(const ExtraDataList* list, const void* entry)
{
    const unsigned char promotedRefType = 0x8c;
    BSExtraData* record = ExtraDataList_GetExtraData(list, promotedRefType);
    return record && ExtraPromotedRef_IsOwner(record, entry);
}
}   // namespace f4m_140098e80

// @f4 0x140098ec0
// ExtraDataList::SetEnchantmentData   extradatalist.cpp:14648
namespace f4m_140098ec0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140098ec0
{
    explicit ScopedMemoryContext_140098ec0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140098ec0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class EnchantmentItem;

struct BSExtraData
{
    BSExtraData(uint8_t extraType) throw() : next(0), flags(0), type(extraType) {}
    virtual ~BSExtraData() throw() {}
    BSExtraData* next;      // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

class ExtraEnchantment : public BSExtraData
{
public:
    ExtraEnchantment(EnchantmentItem* ench, uint16_t charge, bool remove) throw()
        : BSExtraData(0x9b), usCharge(charge), removeOnUnequip(remove), enchantment(ench)
    {
    }

    uint16_t usCharge;           // 0x18
    uint8_t removeOnUnequip;     // 0x1a
    EnchantmentItem* enchantment; // 0x20
};

class ExtraDataList;
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    bool RemoveExtra(uint8_t type) throw();
    void SetEnchantmentData(EnchantmentItem* apEnchantment, unsigned short ausCharge, bool abRemoveOnUnequip);
};

// src: PC_PDB_2019 0x140098ec0
void ExtraDataList::SetEnchantmentData(EnchantmentItem* apEnchantment, unsigned short ausCharge, bool abRemoveOnUnequip)
{
    ScopedMemoryContext_140098ec0 scope(0x5e);
    if (!apEnchantment)
    {
        RemoveExtra(0x9b);
    }
    else
    {
        ExtraEnchantment* extra = (ExtraEnchantment*)GetByType(0x9b);
        if (extra)
        {
            extra->enchantment = apEnchantment;
            extra->usCharge = ausCharge;
            extra->removeOnUnequip = abRemoveOnUnequip;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
            extra = memory ? new (memory) ExtraEnchantment(apEnchantment, ausCharge, abRemoveOnUnequip) : 0;
            ExtraDataList_AddExtra(this, extra);
        }
    }
}
}   // namespace f4m_140098ec0

// @f4 0x140098fd0
// ExtraDataList::GetEnchantment   extradatalist.cpp:14620
namespace f4m_140098fd0 {
extern "C" { void* ExtraDataList_GetExtraData(void* a1, uint8_t type); }
void* ExtraDataList_GetEnchantment(void* a1)
{
    void* p = ExtraDataList_GetExtraData(a1, 0x9b);
    if (p) return *(void**)((char*)p + 0x20);
    return 0;
}
}   // namespace f4m_140098fd0

// @f4 0x140099000
// ExtraDataList::GetBaseCharge   extradatalist.cpp:14628
namespace f4m_140099000 {
extern "C" { void* ExtraDataList_GetExtraData(void* a1, uint8_t type); }
uint32_t ExtraDataList_GetBaseCharge(void* a1)
{
    void* p = ExtraDataList_GetExtraData(a1, 0x9b);
    if (p) return *(uint16_t*)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_140099000

// @f4 0x140099030
// ExtraDataList::GetRemoveEnchantmentOnUnequip   extradatalist.cpp:14637
namespace f4m_140099030 {
extern "C" { void* ExtraDataList_GetExtraData(void* a1, uint8_t type); }
uint32_t ExtraDataList_GetRemoveEnchantmentOnUnequip(void* a1)
{
    void* p = ExtraDataList_GetExtraData(a1, 0x9b);
    if (p) return *(uint8_t*)((char*)p + 0x1a);
    return 0;
}
}   // namespace f4m_140099030

// @f4 0x140099060
// ExtraDataList::GetWaterEnvMapName   extradatalist.cpp:16096
namespace f4m_140099060 {
extern "C" {
uint8_t* ExtraDataList_GetExtraData(void* form, uint8_t type);
const char* BSFixedString_QString(const void* name);
extern const char* DAT_1436e9ba0;
}

// src: reasoned name from the nonempty name check and fallback.
const char* GetFormNameOrDefault(void* form)
{
    const uint8_t* component = ExtraDataList_GetExtraData(form, 0xA6);
    if (component) {
        const void* name = component + 0x20;
        const char* text = BSFixedString_QString(name);
        if (text && *text)
            return BSFixedString_QString(name);
    }
    return DAT_1436e9ba0;
}
}   // namespace f4m_140099060

// @f4 0x1400990b0
// ExtraDataList::SetWaterEnvMap   extradatalist.cpp:16103
namespace f4m_1400990b0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1400990b0
{
    explicit ScopedMemoryContext_1400990b0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1400990b0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

struct NameExtra_1400990b0
{
    char pad00[0x20];
    BSFixedString name;     // 0x20
};

struct BSExtraData;

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

NameExtra_1400990b0* ExtraCellWaterEnvMap_ctor(void* memory) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, NameExtra_1400990b0* extra) throw();
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type) throw();

void ExtraDataList_SetWaterEnvMap(ExtraDataList* list, const char* name)
{
    if (name && *name)
    {
        NameExtra_1400990b0* extra = (NameExtra_1400990b0*)list->GetByType(0xa6);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
            extra = memory ? ExtraCellWaterEnvMap_ctor(memory) : 0;
            ExtraDataList_AddExtra(list, extra);
        }
        ScopedMemoryContext_1400990b0 scope(0x62);
        extra->name = name;
    }
    else
    {
        ExtraDataList_RemoveExtra(list, 0xa6);
    }
}
}   // namespace f4m_1400990b0

// @f4 0x1400991b0
// ExtraDataList::GetGIDBuffer   extradatalist.cpp:16165
namespace f4m_1400991b0 {
struct ExtraDataList;
struct SourceObject;

struct ExtraSource
{
    void* vtable;
    ExtraSource* next;
    uint8_t type;
    uint32_t flags;
    SourceObject* source;
    uint32_t sourceId;
};

ExtraSource* ExtraDataList_GetExtraData(const ExtraDataList* list, uint8_t type);

bool ExtraDataList_GetGIDBuffer(const ExtraDataList* list, SourceObject*& source, uint32_t& sourceId)
{
    const ExtraSource* extra = ExtraDataList_GetExtraData(list, 0xb2);
    if (extra)
    {
        source = extra->source;
        sourceId = extra->sourceId;
    }
    else
    {
        source = 0;
        sourceId = 0;
    }
    return source && sourceId;
}
}   // namespace f4m_1400991b0

// @f4 0x140099200
// ExtraDataList::FreeGIDBuffer   extradatalist.cpp:16183
namespace f4m_140099200 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kGIDBuffer type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveGIDBufferExtraData(ExtraDataList* list)
{
    const unsigned char gIDBufferType = 0xb2;
    return ExtraDataList_RemoveExtra(list, gIDBufferType);
}
}   // namespace f4m_140099200

// @f4 0x1400996d0
// ExtraDataList::GetInteraction   extradatalist.cpp:16251
namespace f4m_1400996d0 {
class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    NiObjectPointer& operator=(NiRefObject* incoming) {
        NiRefObject* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return *this;
    }

    NiRefObject* object;
};

struct ExtraHolder {
    uint8_t unk00[0x18];
    NiRefObject** current;
    uint8_t unk20[8];
    uint32_t count;
};

class ExtraDataList;
extern BSSpinLock ExtraInteraction_Lock;
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);
ExtraHolder* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);

// Copies the current object from the list's 0xa9 extra data into out, under the global lock.
void ExtraDataList_GetInteraction(ExtraDataList* list, NiObjectPointer* out) {
    BSSpinLock_Lock(&ExtraInteraction_Lock, 0);
    ExtraHolder* holder = ExtraDataList_GetExtraData(list, 0xa9);
    if (holder && holder->count) {
        *out = *holder->current;
    }
    uint32_t count = ExtraInteraction_Lock.lockCount;
    if (count - 1 == 0) {
        ExtraInteraction_Lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&ExtraInteraction_Lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&ExtraInteraction_Lock.lockCount);
    }
}
}   // namespace f4m_1400996d0

// @f4 0x140099780
// ExtraDataList::RevertInteraction   extradatalist.cpp:16288
namespace f4m_140099780 {
extern "C" {
uint8_t* ExtraDataList_GetExtraData(void* form, uint8_t type);
void BSTArray_ForEach_4(void* entries, void*** entry);
}

// src: reasoned name
void AddEntryToTypedForm(void* form, void* entry)
{
    uint8_t* typedForm = ExtraDataList_GetExtraData(form, 0xA9);
    if (entry && typedForm) {
        void** entryRef = &entry;
        BSTArray_ForEach_4(typedForm + 0x18, &entryRef);
    }
}
}   // namespace f4m_140099780

// @f4 0x1400997c0
// ExtraDataList::AddInteraction   extradatalist.cpp:16307
namespace f4m_1400997c0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_1400997c0
{
    explicit BSAutoLock_1400997c0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_1400997c0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern BSSpinLock ExtraInteraction_Lock;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

struct Value_1400997c0
{
    void* ptr;
};

struct BSExtraData
{
    char pad00[0x18];
    char value[0x18];       // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

void BSTArray_Add(void* dst, Value_1400997c0* src) throw();
BSExtraData* ExtraInteraction_ctor(void* memory, Value_1400997c0* src) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList_AddInteraction(ExtraDataList* list, Value_1400997c0* value)
{
    if (value->ptr)
    {
        BSAutoLock_1400997c0 guard(&ExtraInteraction_Lock);
        BSExtraData* extra = list->GetByType(0xa9);
        if (extra)
        {
            BSTArray_Add(extra->value, value);
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = DAT_1438cc980.Allocate(0x30, 0, false);
            extra = memory ? ExtraInteraction_ctor(memory, value) : 0;
            ExtraDataList_AddExtra(list, extra);
        }
    }
}
}   // namespace f4m_1400997c0

// @f4 0x140099a60
// ExtraDataList::CreatePowerArmorExtraData   extradatalist.cpp:16354
namespace f4m_140099a60 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;
struct ObjectRefHandle
{
    uint32_t id;

    ObjectRefHandle& operator=(const ObjectRefHandle& other) throw() { id = other.id; return *this; }
};

extern const ObjectRefHandle BSUntypedPointerHandle_hNull;      // the null handle

struct ScopedMemoryContext_140099a60
{
    explicit ScopedMemoryContext_140099a60(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140099a60() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData
{
    char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

// src: RTTI
class ExtraPowerArmor : public BSExtraData
{
public:
    ExtraPowerArmor() throw();

    ObjectRefHandle handle; // 0x18
    int32_t index;          // 0x1c
    uint64_t unknown20;     // 0x20
    bool flag28;            // 0x28
    bool flag29;            // 0x29
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList_CreatePowerArmorExtraData(ExtraDataList* list)
{
    ScopedMemoryContext_140099a60 scope(0x5e);
    ExtraPowerArmor* extra = (ExtraPowerArmor*)list->GetByType(0xbb);
    if (extra)
    {
        extra->handle = BSUntypedPointerHandle_hNull;
        extra->index = -1;
        extra->unknown20 = 0;
        extra->flag28 = false;
        extra->flag29 = true;
    }
    else
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
        ExtraDataList_AddExtra(list, memory ? new (memory) ExtraPowerArmor() : 0);
    }
}
}   // namespace f4m_140099a60

// @f4 0x140099b40
// ExtraDataList::DestroyPowerArmorExtraData   extradatalist.cpp:16374
namespace f4m_140099b40 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPowerArmor type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemovePowerArmorExtraData(ExtraDataList* list)
{
    const unsigned char powerArmorType = 0xbb;
    return ExtraDataList_RemoveExtra(list, powerArmorType);
}
}   // namespace f4m_140099b40

// @f4 0x140099b50
// ExtraDataList::SetPowerArmorHandle   extradatalist.cpp:16403
namespace f4m_140099b50 {
// Looks the entry up by key.  src: reasoned name
extern "C" void* ExtraDataList_GetExtraData(void* aSelf, unsigned char aKey);

// The map entry.  src: reasoned name
struct Entry
{
    char pad000[0x18];
    int m_i18;  // 0x18
};

// Stores the value in the entry for key 0xbb.
// src: reasoned name
bool ExtraDataList_SetPowerArmorHandle(void* self, int* value)
{
    bool result = false;
    Entry* entry = (Entry*)ExtraDataList_GetExtraData(self, 0xbb);
    if (entry != NULL)
    {
        entry->m_i18 = *value;
        result = true;
    }
    return result;
}
}   // namespace f4m_140099b50

// @f4 0x140099b90
// ExtraDataList::GetPowerArmorHandle   extradatalist.cpp:16382
namespace f4m_140099b90 {
extern "C" void* ExtraDataList_GetExtraData(void* self, uint8_t c);
extern "C" int BSUntypedPointerHandle_hNull;

struct Result
{
    uint8_t m_auGap00[0x18];
    int32_t m_iField18;   // 0x18
};

bool ExtraDataList_GetPowerArmorHandle(void* self, int* out)
{
    Result* p = (Result*)ExtraDataList_GetExtraData(self, 0xbb);
    bool ok = false;
    if (p)
    {
        *out = p->m_iField18;
        ok = true;
    }
    else
    {
        *out = BSUntypedPointerHandle_hNull;
    }
    return ok;
}
}   // namespace f4m_140099b90

// @f4 0x140099bd0
// ExtraDataList::SetPowerArmorCollisionGroup   extradatalist.cpp:16437
namespace f4m_140099bd0 {
extern "C" { void* ExtraDataList_GetExtraData(void* a1, uint8_t type); }
void ExtraDataList_SetPowerArmorCollisionGroup(void* a1, uint32_t v)
{
    void* p = ExtraDataList_GetExtraData(a1, 0xbb);
    if (p) *(uint32_t*)((char*)p + 0x1c) = v;
}
}   // namespace f4m_140099bd0

// @f4 0x140099c00
// ExtraDataList::GetPowerArmorCollisionGroup   extradatalist.cpp:16420
namespace f4m_140099c00 {
extern "C" { void* ExtraDataList_GetExtraData(void* a1, uint8_t type); }
bool ExtraDataList_GetPowerArmorCollisionGroup(void* a1, uint32_t* out)
{
    void* p = ExtraDataList_GetExtraData(a1, 0xbb);
    if (p) { *out = *(uint32_t*)((char*)p + 0x1c); return true; }
    return false;
}
}   // namespace f4m_140099c00

// @f4 0x140099c30
// ExtraDataList::SetPowerArmorRace   extradatalist.cpp:16466
namespace f4m_140099c30 {
extern "C" { void* ExtraDataList_GetExtraData(void* a1, uint8_t type); }
void ExtraDataList_SetPowerArmorRace(void* a1, void* v)
{
    void* p = ExtraDataList_GetExtraData(a1, 0xbb);
    if (p) *(void**)((char*)p + 0x20) = v;
}
}   // namespace f4m_140099c30

// @f4 0x140099c60
// ExtraDataList::GetPowerArmorRace   extradatalist.cpp:16450
namespace f4m_140099c60 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetPowerArmorRace(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0xbb);
    if (r) return *(void**)((char*)r + 0x20);
    return nullptr;
}
}   // namespace f4m_140099c60

// @f4 0x140099c90
// ExtraDataList::GetPowerArmorState   extradatalist.cpp:16478
namespace f4m_140099c90 {
struct Found
{
    unsigned char pad28[0x28];
    int8_t kind;              // 0x28
};

extern "C" Found* ExtraDataList_GetExtraData(void* owner, uint8_t kind);

extern "C" int8_t ExtraDataList_GetPowerArmorState(void* owner)
{
    Found* found = ExtraDataList_GetExtraData(owner, 0xbb);
    int v = 7;
    if (found != 0)
        v = found->kind;
    return (int8_t)v;
}
}   // namespace f4m_140099c90

// @f4 0x140099cc0
// ExtraDataList::SetPowerArmorState   extradatalist.cpp:16487
namespace f4m_140099cc0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void ExtraDataList_SetPowerArmorState(void* a, uint8_t v)
{
    uint8_t t = v;
    void* r = ExtraDataList_GetExtraData(a, 0xbb);
    if (r) *(uint8_t*)((char*)r + 0x28) = t;
}
}   // namespace f4m_140099cc0

// @f4 0x140099cf0
// ExtraDataList::GetCanExitPowerArmor   extradatalist.cpp:16499
namespace f4m_140099cf0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
uint8_t ExtraDataList_GetCanExitPowerArmor(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0xbb);
    if (r) return *(uint8_t*)((char*)r + 0x29);
    return 1;
}
}   // namespace f4m_140099cf0

// @f4 0x140099d20
// ExtraDataList::SetCanExitPowerArmor   extradatalist.cpp:16508
namespace f4m_140099d20 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void ExtraDataList_SetCanExitPowerArmor(void* a, uint8_t v)
{
    uint8_t t = v;
    void* r = ExtraDataList_GetExtraData(a, 0xbb);
    if (r) *(uint8_t*)((char*)r + 0x29) = t;
}
}   // namespace f4m_140099d20

// @f4 0x140099d50
// ExtraDataList::SetWater   extradatalist.cpp:16522
namespace f4m_140099d50 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140099d50
{
    explicit ScopedMemoryContext_140099d50(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140099d50() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class RefTarget_1400c3e40
{
public:
    virtual void* DeleteThis(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

template <class T>
class NiPointer_140099d50
{
public:
    NiPointer_140099d50& operator=(T* p) throw()
    {
        T* old = object;
        if (p != old)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            object = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return *this;
    }
    T* object;
};

struct BSExtraData
{
    virtual ~BSExtraData() throw();

    BSExtraData* next;      // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

// src: RTTI (class name)
class ExtraWaterData : public BSExtraData
{
public:
    ExtraWaterData(RefTarget_1400c3e40* water) throw();

    NiPointer_140099d50<RefTarget_1400c3e40> ref;   // 0x18
    void* block;                                    // 0x20
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList_SetWater(ExtraDataList* list, RefTarget_1400c3e40* water)
{
    ScopedMemoryContext_140099d50 scope(0x5e);
    ExtraWaterData* extra = (ExtraWaterData*)list->GetByType(0xaa);
    if (extra)
    {
        extra->ref = water;
    }
    else if (water)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
        extra = memory ? new (memory) ExtraWaterData(0) : 0;
        extra->ref = water;
        ExtraDataList_AddExtra(list, extra);
    }
}
}   // namespace f4m_140099d50

// @f4 0x140099e90
// ExtraDataList::GetWater   extradatalist.cpp:16538
namespace f4m_140099e90 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetWater(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0xaa);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_140099e90

// @f4 0x14009a080
// ExtraDataList::GetWaterCurrentLinearVelocity   extradatalist.cpp:16587
namespace f4m_14009a080 {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);
extern "C" void* BSCurrent_ActionArray_GetFirstActionOfType(void*, uint32_t, uint32_t);
extern "C" float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
void ExtraDataList_GetWaterCurrentLinearVelocity(void* a1, float* out)
{
    void* p = ExtraDataList_GetExtraData(a1, 0xaa);
    if (p) {
        void* q = *(void**)((char*)p + 0x20);
        if (q) {
            void* r = BSCurrent_ActionArray_GetFirstActionOfType(q, 0, 0);
            if (r) {
                __m128 v = *(__m128*)r;
                _mm_store_ss(&out[0], v);
                _mm_store_ss(&out[1], _mm_shuffle_ps(v, v, 0x55));
                _mm_store_ss(&out[2], _mm_shuffle_ps(v, v, 0xaa));
                return;
            }
        }
    }
    out[0] = NiPoint3_ZERO;
    out[1] = DAT_145c08da4;
    out[2] = DAT_145c08da8;
}
}   // namespace f4m_14009a080

// @f4 0x14009a110
// ExtraDataList::GetWaterCurrentAngularVelocity   extradatalist.cpp:16606
namespace f4m_14009a110 {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);
extern "C" void* BSCurrent_ActionArray_GetFirstActionOfType(void*, uint32_t, uint32_t);
extern "C" float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
void ExtraDataList_GetWaterCurrentAngularVelocity(void* a1, float* out)
{
    void* p = ExtraDataList_GetExtraData(a1, 0xaa);
    if (p) {
        void* q = *(void**)((char*)p + 0x20);
        if (q) {
            void* r = BSCurrent_ActionArray_GetFirstActionOfType(q, 0, 0);
            if (r) {
                __m128 v = *(__m128*)((char*)r + 0x10);
                _mm_store_ss(&out[0], v);
                _mm_store_ss(&out[1], _mm_shuffle_ps(v, v, 0x55));
                _mm_store_ss(&out[2], _mm_shuffle_ps(v, v, 0xaa));
                return;
            }
        }
    }
    out[0] = NiPoint3_ZERO;
    out[1] = DAT_145c08da4;
    out[2] = DAT_145c08da8;
}
}   // namespace f4m_14009a110

// @f4 0x14009a1a0
// ExtraDataList::GetWaterCurrentActionArray   extradatalist.cpp:16625
#pragma push_macro("F4_UPDATE_INIT")
namespace f4m_14009a1a0 {
// src: PC_PDB_2019 0x14009a1a0
// ExtraDataList::GetWaterCurrentActionArray

struct BSExtraData;
struct ExtraWaterData;
struct MemoryManager;

namespace BSCurrent {
class ActionArray {
public:
    ActionArray(unsigned int auiCreateSize);
    void* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiEffectiveSize;
    unsigned int uiCount;
};
}

struct ExtraDataList {
    BSCurrent::ActionArray* GetWaterCurrentActionArray(bool abCreate, unsigned int auiCreateSize);
};

struct ExtraWaterData {
    char pad[0x20];
    BSCurrent::ActionArray* pActionArray;
};

// Callees, by placeholder address (their real names are bound in the shared map).
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* self, unsigned char type);
BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* extra);
ExtraWaterData* ExtraWaterData_ctor(void* memory, void* arg);
void MemoryManager_UpdateInitState(char* initState, int* fence);
void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 size, unsigned int tag, bool clear);
BSCurrent::ActionArray* BSCurrent_ActionArray_ctor(void* memory, unsigned int size);

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

#define F4_UPDATE_INIT() do { if (DAT_1438cce00 != 2u) MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), reinterpret_cast<int*>(&DAT_1438cce00)); } while (0)

BSCurrent::ActionArray* ExtraDataList::GetWaterCurrentActionArray(bool abCreate, unsigned int auiCreateSize)
{
    ExtraWaterData* water = reinterpret_cast<ExtraWaterData*>(ExtraDataList_GetExtraData(this, 0xaau));

    if (abCreate && !water)
    {
        F4_UPDATE_INIT();
        void* mem = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ExtraWaterData), 0u, false);
        water = mem ? ExtraWaterData_ctor(mem, 0) : 0;
        ExtraDataList_AddExtra(this, reinterpret_cast<BSExtraData*>(water));
    }

    if (water)
    {
        if (!water->pActionArray && abCreate)
        {
            F4_UPDATE_INIT();
            void* mem = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BSCurrent::ActionArray), 0u, false);
            water->pActionArray = mem ? BSCurrent_ActionArray_ctor(mem, auiCreateSize) : 0;
        }
    }
    return water ? water->pActionArray : 0;
}
}   // namespace f4m_14009a1a0
#pragma pop_macro("F4_UPDATE_INIT")

// @f4 0x14009a2b0
// ExtraDataList::ClearWaterCurrentActionArray   extradatalist.cpp:16641
namespace f4m_14009a2b0 {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);
extern "C" void BSCurrent_ActionArray_dtor(void*);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);

void ExtraDataList_ClearWaterCurrentActionArray(void* a1)
{
    void* p = ExtraDataList_GetExtraData(a1, 0xaa);
    if (!p) return;
    void* q = *(void**)((char*)p + 0x20);
    if (q) {
        BSCurrent_ActionArray_dtor(q);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, q, 0);
    }
    *(void**)((char*)p + 0x20) = nullptr;
}
}   // namespace f4m_14009a2b0

// @f4 0x14009a4d0
// ExtraDataList::GetWaterCurrentZoneLinearVelocity   extradatalist.cpp:16751
namespace f4m_14009a4d0 {
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);
extern "C" float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
void ExtraDataList_GetWaterCurrentZoneLinearVelocity(void* a1, float* out)
{
    void* p = ExtraDataList_GetExtraData(a1, 0xab);
    if (p) {
        out[0] = *(float*)((char*)p + 0x64);
        out[1] = *(float*)((char*)p + 0x68);
        out[2] = *(float*)((char*)p + 0x6c);
    } else {
        out[0] = NiPoint3_ZERO;
        out[1] = DAT_145c08da4;
        out[2] = DAT_145c08da8;
    }
}
}   // namespace f4m_14009a4d0

// @f4 0x14009a530
// ExtraDataList::GetWaterCurrentZoneAngularVelocity   extradatalist.cpp:16763
namespace f4m_14009a530 {
struct Point
{
    float x;
    float y;
    float z;
};

struct ExtraDataList;
struct ExtraPosition
{
    uint8_t recordData[0x58];
    Point position;
};

ExtraPosition* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void ExtraDataList_GetWaterCurrentZoneAngularVelocity(ExtraDataList* list, Point& position)
{
    ExtraPosition* extra = ExtraDataList_GetExtraData(list, 0xab);
    if (extra)
    {
        position = extra->position;
    }
    else
    {
        position.x = NiPoint3_ZERO;
        position.y = DAT_145c08da4;
        position.z = DAT_145c08da8;
    }
}
}   // namespace f4m_14009a530

// @f4 0x14009a590
// ExtraDataList::AddGroupConstraint   extradatalist.cpp:16784
namespace f4m_14009a590 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

template <int A, int B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H> class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; return *this; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& aRhs) throw();

    const char* data;
};

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& a) { x = a.x; y = a.y; z = a.z; return *this; }
};

class BSExtraData
{
public:
    void* vfptr;
    BSExtraData* next;
    uint32_t pad10;
    uint32_t pad14;
};

class ExtraGroupConstraint : public BSExtraData
{
public:
    ExtraGroupConstraint(int aiConstraintType, ObjectRefHandle ahEntityB, const BSFixedString& arAttachNodeNameA,
                         const BSFixedString& arAttachNodeNameB, const NiPoint3& arConstraintOffsetA,
                         const NiPoint3& arConstraintOffsetB, unsigned int auiOriginalCollisionGroupB,
                         float afDynamicMassScaleB) throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }

    int iConstraintType;
    ObjectRefHandle hEntityB;
    BSFixedString AttachNodeNameA;
    BSFixedString AttachNodeNameB;
    NiPoint3 ConstraintOffsetA;
    NiPoint3 ConstraintOffsetB;
    unsigned int uiOriginalCollisionGroupB;
    float fDynamicMassScaleB;
};

class ExtraDataList;
extern BSExtraData* ExtraDataList_GetExtraData(ExtraDataList const* self, unsigned char acType) throw();  // ExtraDataList::GetExtraData

class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    void AddGroupConstraint(int aiConstraintType, ObjectRefHandle ahEntityB, const BSFixedString& arAttachNodeNameA,
                            const BSFixedString& arAttachNodeNameB, const NiPoint3& arConstraintOffsetA,
                            const NiPoint3& arConstraintOffsetB, unsigned int auiOriginalCollisionGroupB,
                            float afDynamicMassScaleB);
};

// src: PC_PDB_2019 0x14009a590
void ExtraDataList::AddGroupConstraint(int aiConstraintType, ObjectRefHandle ahEntityB,
                                       const BSFixedString& arAttachNodeNameA, const BSFixedString& arAttachNodeNameB,
                                       const NiPoint3& arConstraintOffsetA, const NiPoint3& arConstraintOffsetB,
                                       unsigned int auiOriginalCollisionGroupB, float afDynamicMassScaleB)
{
    ScopedMemoryContext scope(0x5e);
    ExtraGroupConstraint* pextra = static_cast<ExtraGroupConstraint*>(ExtraDataList_GetExtraData(this, 0xae));
    if (!pextra) {
        AddExtra(new ExtraGroupConstraint(aiConstraintType, ahEntityB, arAttachNodeNameA, arAttachNodeNameB,
                                          arConstraintOffsetA, arConstraintOffsetB, auiOriginalCollisionGroupB,
                                          afDynamicMassScaleB));
    } else {
        pextra->iConstraintType = aiConstraintType;
        pextra->hEntityB = ahEntityB;
        pextra->AttachNodeNameA = arAttachNodeNameA;
        pextra->AttachNodeNameB = arAttachNodeNameB;
        pextra->ConstraintOffsetA = arConstraintOffsetA;
        pextra->ConstraintOffsetB = arConstraintOffsetB;
        pextra->uiOriginalCollisionGroupB = auiOriginalCollisionGroupB;
        pextra->fDynamicMassScaleB = afDynamicMassScaleB;
    }
}
}   // namespace f4m_14009a590

// @f4 0x14009a740
// ExtraDataList::GetBendableSplineInfo   extradatalist.cpp:16812
namespace f4m_14009a740 {
// src: PC_PDB_2019 0x14009a740

struct BSExtraData {
    char          pad0[0x18];
    float         slack;          // +0x18
    float         thickness;      // +0x1c
    unsigned int  halfX;          // +0x20
    unsigned int  halfY;          // +0x24
    unsigned int  halfZ;          // +0x28
    bool          detached;       // +0x2c
};

struct ExtraDataList {
    char          pad0[8];
    void*         BaseExtraList;
    char          pad1[0x18];
    BSExtraData*  GetByType(unsigned char type);

    bool GetBendableSplineInfo(float* apfThickness, float* apfSlack, NiPoint3* apHalfExtents, bool* apDetachedEnd) const;
};

extern "C" {
    extern const float DAT_142c52e94;
    extern const unsigned int NiPoint3_ZERO;
}

bool ExtraDataList::GetBendableSplineInfo(float* apfThickness, float* apfSlack, NiPoint3* apHalfExtents, bool* apDetachedEnd) const
{
    BSExtraData* extra = const_cast<ExtraDataList*>(this)->GetByType(0xb4);

    if (apfThickness) {
        float t;
        if (extra)
            t = extra->thickness;
        else
            t = DAT_142c52e94;
        *apfThickness = t;
    }

    if (apfSlack) {
        float s;
        if (extra)
            s = extra->slack;
        else
            s = 0.0f;
        *apfSlack = s;
    }

    if (apHalfExtents) {
        const unsigned int* src;
        if (extra)
            src = &extra->halfX;
        else
            src = &NiPoint3_ZERO;
        memcpy(apHalfExtents, src, 12);
    }

    if (apDetachedEnd)
        *apDetachedEnd = extra ? extra->detached : false;

    return extra != 0;
}
}   // namespace f4m_14009a740

// @f4 0x14009a9c0
// ExtraDataList::CopyBendableSplineInfo   extradatalist.cpp:16913
namespace f4m_14009a9c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    unsigned char m2c; // +0x2c
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    unsigned char m2c; // +0x2c
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* ExtraDataList_AddExtra(void*, Object3*);
Object2* ExtraDataList_GetExtraData(void*, unsigned char);
int ExtraDataList_RemoveExtra(void*, unsigned char);
Object3* ExtraBendableSplineParams_ctor(void*);
unsigned char ExtraBendableSplineParams_IsDefault(Object2*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void ExtraDataList_CopyBendableSplineInfo(void* apThis, Object* arSource)
{
    Object2* result = (Object2*)(ExtraDataList_GetExtraData(arSource->m100, 0xb4));
    if (result != 0)
    {
        unsigned char result2 = ExtraBendableSplineParams_IsDefault(result);
        if (result2 == 0)
        {
            Object2* result3 = (Object2*)(ExtraDataList_GetExtraData(apThis, 0xb4));
            Object3* value10 = (Object3*)result3;
            if (result3 == 0)
            {
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                void* result5 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x30, 0, 0);
                Object3* value8;
                if (result5 != 0)
                {
                    Object3* result6 = (Object3*)ExtraBendableSplineParams_ctor(result5);
                    value8 = result6;
                }
                else
                {
                    value8 = 0;
                }
                ExtraDataList_AddExtra(apThis, value8);
                value10 = value8;
            }
            value10->m18 = result->m18;
            value10->m1c = result->m1c;
            value10->m20 = result->m20;
            value10->m24 = result->m24;
            value10->m28 = result->m28;
            value10->m2c = result->m2c;
            return;
        }
    }
    ExtraDataList_RemoveExtra(apThis, 0xb4);
}
}   // namespace f4m_14009a9c0

// @f4 0x14009ab80
// ExtraDataList::GetMaterialSwap   extradatalist.cpp:17095
namespace f4m_14009ab80 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetMaterialSwap(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0xb9);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_14009ab80

// @f4 0x14009abb0
// ExtraDataList::SetInputEnableLayer   extradatalist.cpp:17103
namespace f4m_14009abb0 {
struct MemoryManager;
struct BSExtraData;
struct BSInputEnableLayer;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
struct BSTSmartPointer
{
    T* pObject;


};

typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> InputEnableLayerPtr;

// Extra-data record of type 0xBD holding the input enable layer.
struct ExtraInputEnableLayer
{
    void* vtable;
    BSExtraData* pNext;
    uint8_t ucType;
    InputEnableLayerPtr spLayer;
};

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
ExtraInputEnableLayer* ExtraInputEnableLayer_ctor(void* memory);
InputEnableLayerPtr& BSTSmartPointer_op_assign(InputEnableLayerPtr* self, const InputEnableLayerPtr& other);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct ExtraDataList
{
    void SetInputEnableLayer(const InputEnableLayerPtr& apLayer);
};

ExtraInputEnableLayer* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraInputEnableLayer* extra);

// src: PC_PDB_2019 0x14009abb0
void ExtraDataList::SetInputEnableLayer(const InputEnableLayerPtr& apLayer)
{
    AllocationContextScope context;
    context.Enter(0x5e);
    if (apLayer.pObject)
    {
        ExtraInputEnableLayer* extra = ExtraDataList_GetExtraData(this, 0xbd);
        if (!extra)
        {
            void* memory = AllocateExtra(0x20);
            extra = memory ? ExtraInputEnableLayer_ctor(memory) : 0;
            ExtraDataList_AddExtra(this, extra);
        }
        BSTSmartPointer_op_assign(&extra->spLayer, apLayer);
    }
    else
    {
        ExtraDataList_RemoveExtra(this, 0xbd);
    }
    context.Leave();
}
}   // namespace f4m_14009abb0

// @f4 0x14009add0
// ExtraDataList::SetDirectAtTarget   extradatalist.cpp:17132
namespace f4m_14009add0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_14009add0
{
    explicit ScopedMemoryContext_14009add0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14009add0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData
{
    char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

class ExtraDirectAtTarget : public BSExtraData
{
public:
    ExtraDirectAtTarget() throw();
    char pad18[8];
};

extern uint32_t BSUntypedPointerHandle_hNull;

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type) throw();

struct ExtraTarget_14009add0 : public BSExtraData
{
    uint32_t value;                   // 0x18
};

void ExtraDataList_SetDirectAtTarget(ExtraDataList* list, uint32_t* id)
{
    ScopedMemoryContext_14009add0 scope(0x5e);
    if (*id != BSUntypedPointerHandle_hNull)
    {
        BSExtraData* extra = list->GetByType(0xc3);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraDirectAtTarget() : 0;
            ExtraDataList_AddExtra(list, extra);
        }
        ((ExtraTarget_14009add0*)extra)->value = *id;
    }
    else
    {
        ExtraDataList_RemoveExtra(list, 0xc3);
    }
}
}   // namespace f4m_14009add0

// @f4 0x14009aec0
// ExtraDataList::GetDirectAtTarget   extradatalist.cpp:17154
namespace f4m_14009aec0 {
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern int32_t BSUntypedPointerHandle_hNull; }
void ExtraDataList_GetDirectAtTarget(void* unused, int32_t* out)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xc3);
    *out = p ? *(int32_t*)((char*)p + 0x18) : BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_14009aec0

// @f4 0x14009af00
// ExtraDataList::GetProjectedDecalWidthScale   extradatalist.cpp:17227
namespace f4m_14009af00 {
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float DAT_142c48d60; }
float ExtraDataList_GetProjectedDecalWidthScale(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xbe);
    return p ? *(float*)((char*)p + 0x18) : DAT_142c48d60;
}
}   // namespace f4m_14009af00

// @f4 0x14009af30
// ExtraDataList::GetProjectedDecalHeightScale   extradatalist.cpp:17235
namespace f4m_14009af30 {
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float DAT_142c48d60; }
float ExtraDataList_GetProjectedDecalHeightScale(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xbe);
    return p ? *(float*)((char*)p + 0x1c) : DAT_142c48d60;
}
}   // namespace f4m_14009af30

// @f4 0x14009b1a0
// ExtraDataList::SetSavedDynamicIdles   extradatalist.cpp:17281
namespace f4m_14009b1a0 {
struct Arg2;

struct Arg2
{
	char pad00[0x38];
	unsigned int u38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
unsigned __int64 ExtraDataList_GetExtraData(unsigned __int64, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 ExtraObjectSavedDynamicIdles_ctor(unsigned __int64);
void ExtraDataList_AddExtra(unsigned __int64, unsigned __int64);
void ExtraObjectSavedDynamicIdles_StoreSavedIdles(unsigned __int64, unsigned __int64, Arg2*);
void ExtraDataList_RemoveExtra(unsigned __int64, unsigned char);

void ExtraDataList_SetSavedDynamicIdles(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	if (apArg2->u38)
	{
	unsigned __int64 r0 = ExtraDataList_GetExtraData(auiArg0, 0xc7);
	unsigned __int64 v1;
	v1 = r0;
	if (!r0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x38, 0, false);
	unsigned __int64 v0;
	if (r2)
	{
	unsigned __int64 r3 = ExtraObjectSavedDynamicIdles_ctor(r2);
	v0 = r3;
	}
	else
	{
	v0 = 0;
	}
	ExtraDataList_AddExtra(auiArg0, v0);
	v1 = v0;
	}
	ExtraObjectSavedDynamicIdles_StoreSavedIdles(v1, auiArg1, apArg2);
	return;
	}
	ExtraDataList_RemoveExtra(auiArg0, 0xc7);
}
}   // namespace f4m_14009b1a0

// @f4 0x14009b270
// ExtraDataList::GetSavedDynamicIdles   extradatalist.cpp:17297
namespace f4m_14009b270 {
extern "C" {
uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t type);
void BSFixedString_op_assign_2(void* destination, const void* source);
void BSTArray_CopyTo(void* record, void* output);
}

// src: reasoned name
bool ReadExtraDataC7(void* owner, void* firstOutput, void* secondOutput)
{
    uint8_t* entry = ExtraDataList_GetExtraData(owner, 0xc7);
    if (entry) {
        BSFixedString_op_assign_2(firstOutput, entry + 0x30);
        BSTArray_CopyTo(entry + 0x18, secondOutput);
        return true;
    }
    return false;
}
}   // namespace f4m_14009b270

// @f4 0x14009b2e0
// ExtraDataList::SetSavedUnrecoverableSubgraphs   extradatalist.cpp:17311
namespace f4m_14009b2e0 {
// src: PC_PDB_2019 0x14009b2e0
// ExtraDataList::SetSavedUnrecoverableSubgraphs

struct SubGraphData;
struct BSTObjectArenaScrapAlloc {
    void* pScrap;                                   // 0x00
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc {
public:
    void* pHead;                                    // 0x08
    void** ppTail;                                  // 0x10
    void* pCurr;                                    // 0x18
    void* pAvail;                                   // 0x20
    char* pCurrAddPos;                              // 0x28
    char* pCurrHeadPos;                             // 0x30
    unsigned int Size;                              // 0x38
};

typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> SubgraphArena;

class ExtraDataList;

struct BSExtraData {
    virtual ~BSExtraData();

    void* pNext;                                    // 0x08
    uint16_t usUnk10;                               // 0x10
    unsigned char type;                             // 0x12
    unsigned char ucUnk13;                          // 0x13
    uint32_t uiUnk14;                               // 0x14
};

struct BaseExtraList {
    BSExtraData* pExtraData;                        // 0x00
    uint32_t uiUnk08;                               // 0x08
    uint64_t uiUnk10;                               // 0x10
};

struct BSReadWriteLock {
    uint32_t uiUnk00;                               // 0x00
    uint32_t uiUnk04;                               // 0x04
};

struct ExtraObjectSavedUnrecoverableSubgraphs : BSExtraData {
};

extern "C" BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* pList, unsigned char aType);
extern "C" BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* pList, unsigned char aType);
extern "C" void ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedUnrecoverableSubgraphs(ExtraObjectSavedUnrecoverableSubgraphs* pExtra,
    const SubgraphArena& ar1, const SubgraphArena& ar2);
extern "C" void* ExtraObjectSavedUnrecoverableSubgraphs_ctor(void* pMem);
extern "C" void ExtraDataList_AddExtra(ExtraDataList* pList, BSExtraData* pExtra);
extern "C" void MemoryManager_UpdateInitState(char* pBuffer, unsigned int* pFence);
extern "C" void* MemoryManager_Allocate(void* pManager, unsigned __int64 aSize, unsigned int aAlign, bool aFlag);
extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* pLock);
extern "C" void BSReadWriteLock_UnlockWrite(BSReadWriteLock* pLock);

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class ExtraDataList {
public:
    void SetSavedUnrecoverableSubgraphs(const SubgraphArena& arSaved, const SubgraphArena& arReplaced);

    uint32_t uiRefCount;                            // 0x00
    uint32_t uiUnk04;                               // 0x04
    BaseExtraList ExtraData;                        // 0x08
    BSReadWriteLock ExtraRWLock;                    // 0x20
};

void ExtraDataList::SetSavedUnrecoverableSubgraphs(
    const SubgraphArena& arSaved, const SubgraphArena& arReplaced)
{
    BSExtraData* pExtra = ExtraDataList_GetExtraData(this, 0xd1);
    if (pExtra)
    {
        if (arSaved.Size == 0 && arReplaced.Size == 0)
        {
            BSReadWriteLock* pLock = &ExtraRWLock;
            BSReadWriteLock_LockForWrite(pLock);
            BSExtraData* pRemoved = BaseExtraList_UnlinkExtra(&ExtraData, pExtra->type);
            if (pRemoved)
                delete pRemoved;
            if (pLock)
                BSReadWriteLock_UnlockWrite(pLock);
            return;
        }
        ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedUnrecoverableSubgraphs((ExtraObjectSavedUnrecoverableSubgraphs*)pExtra, arSaved, arReplaced);
        return;
    }
    if (arSaved.Size == 0 && arReplaced.Size == 0)
        return;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* pMem = MemoryManager_Allocate(&DAT_1438cc980, 0x130, 0, false);
    ExtraObjectSavedUnrecoverableSubgraphs* pNew = pMem
        ? (ExtraObjectSavedUnrecoverableSubgraphs*)ExtraObjectSavedUnrecoverableSubgraphs_ctor(pMem)
        : 0;
    ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedUnrecoverableSubgraphs(pNew, arSaved, arReplaced);
    ExtraDataList_AddExtra(this, pNew);
}
}   // namespace f4m_14009b2e0

// @f4 0x14009b3f0
// ExtraDataList::GetSavedUnrecoverableSubgraphs   extradatalist.cpp:17328
namespace f4m_14009b3f0 {
extern "C" {
uint8_t* ExtraDataList_GetExtraData(void* object, uint8_t type);
void BSTObjectArena_Clear(void* destination, uint32_t mode);
void BSTArray_AppendTo(void* source, void* destination);
}

// src: reasoned name
bool CopyObjectDataToOutputs(void* object, void* firstOutput, void* secondOutput)
{
    uint8_t* source = ExtraDataList_GetExtraData(object, 0xD1);
    if (source) {
        BSTObjectArena_Clear(firstOutput, 0);
        BSTArray_AppendTo(source + 0x18, firstOutput);
        BSTObjectArena_Clear(secondOutput, 0);
        BSTArray_AppendTo(source + 0xB0, secondOutput);
        return true;
    }
    return false;
}
}   // namespace f4m_14009b3f0

// @f4 0x14009b470
// ExtraDataList::SetSavedActiveButReleasedSubgraphHandles   extradatalist.cpp:17341
namespace f4m_14009b470 {
extern "C" {
    void* ExtraDataList_GetExtraData(void* a, uint8_t id);
    void ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedActiveButReleasedSubgraphHandles(void* a, void* b);
}
void ExtraDataList_SetSavedActiveButReleasedSubgraphHandles(void* unused, void* out)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xd1);
    if (p) ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedActiveButReleasedSubgraphHandles(p, out);
}
}   // namespace f4m_14009b470

// @f4 0x14009b4b0
// ExtraDataList::GetSavedActiveButReleasedSubgraphHandles   extradatalist.cpp:17352
namespace f4m_14009b4b0 {
// ExtraDataList_GetSavedActiveButReleasedSubgraphHandles: when the extra-data list holds an entry of type 0xD1, hands its payload to
// the output; returns whether one was found.

struct ExtraEntryD1
{
    unsigned char pad00[0x98];
    unsigned char payload[1];
};

void BSTArray_CopyTo_2(void* a_payload, void* a_out);

struct ExtraDataHolder
{
    bool ExtraDataList_GetSavedActiveButReleasedSubgraphHandles(void* a_out);
    ExtraEntryD1* ExtraDataList_GetExtraData(unsigned char a_type);
};

bool ExtraDataHolder::ExtraDataList_GetSavedActiveButReleasedSubgraphHandles(void* a_out)
{
    ExtraEntryD1* extra = ExtraDataList_GetExtraData(0xd1);
    if (extra) {
        BSTArray_CopyTo_2(extra->payload, a_out);
        return true;
    }
    return false;
}
}   // namespace f4m_14009b4b0

// @f4 0x14009b4f0
// ExtraDataList::ClearUnrecoverableSubgraphs   extradatalist.cpp:17364
namespace f4m_14009b4f0 {
// Base of every extra-data entry attached to a reference.
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* next;  // 0x08
    uint8_t pad10[2];
    uint8_t type;       // 0x12
};

void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);

// Holds a spin lock for its lifetime.
struct BSSpinLockGuard
{
    BSSpinLockGuard(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSSpinLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }

    BSSpinLock* lock;
};

// The list of entries with its presence bitfield.
struct ExtraDataData
{
    BSExtraData* head;
};

// A reference's extra data: the entries at 0x08, the lock at 0x20.
struct ExtraDataList
{
    uint64_t unk00;
    ExtraDataData data;  // 0x08
    uint8_t pad10[0x10];
    BSSpinLock lock;     // 0x20

    void ExtraDataList_ClearUnrecoverableSubgraphs() throw();
};

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
BSExtraData* BaseExtraList_UnlinkExtra(ExtraDataData* data, uint8_t type);

// Removes and deletes the entry of type 0xd1, if present.
void ExtraDataList::ExtraDataList_ClearUnrecoverableSubgraphs() throw()
{
    BSExtraData* extra = ExtraDataList_GetExtraData(this, 0xd1);
    if (extra)
    {
        BSSpinLockGuard guard(&lock);
        BSExtraData* removed = BaseExtraList_UnlinkExtra(&data, extra->type);
        if (removed)
            delete removed;
    }
}
}   // namespace f4m_14009b4f0

// @f4 0x14009b560
// ExtraDataList::QAttractionKeywordIgnored   extradatalist.cpp:17579
namespace f4m_14009b560 {
class BGSKeyword;

// One entry of an extra data list (only its size matters here).
struct BSExtraData
{
    virtual ~BSExtraData();

    BSExtraData* pNext;   // 0x08
    char cData10[0x18 - 0x10];
};

// A heap array of keywords.
template <class T>
class KeywordArray
{
public:
    unsigned int GetSize() const { return uiSize; }
    const T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }

    template <class K>
    unsigned int Find(const K& arKey) const
    {
        const unsigned int uiCount = uiSize;
        unsigned int uiIndex = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < uiCount && uiIndex == static_cast<unsigned int>(-1); ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0C;
    unsigned int uiSize;       // 0x10
};

// The extra (type 0xc8) holding the attraction keywords to ignore; the class name is not in the published symbols.
struct ExtraIgnoredAttractionKeywords : public BSExtraData
{
    KeywordArray<const BGSKeyword*> kKeywords;   // 0x18
};

enum
{
    EXTRA_IGNORED_ATTRACTION_KEYWORDS = 0xc8,
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType);
    bool QAttractionKeywordIgnored(const BGSKeyword* apKeyword) const;
};

// Whether the given keyword is on the list of attraction keywords to ignore.
// src: PC_PDB_2019 0x14009b560
bool ExtraDataList::QAttractionKeywordIgnored(const BGSKeyword* apKeyword) const
{
    const ExtraIgnoredAttractionKeywords* pExtra
        = static_cast<const ExtraIgnoredAttractionKeywords*>(const_cast<ExtraDataList*>(this)->GetByType(EXTRA_IGNORED_ATTRACTION_KEYWORDS));
    bool bIgnored = false;
    if (pExtra)
        bIgnored = pExtra->kKeywords.Find(apKeyword) != static_cast<unsigned int>(-1);
    return bIgnored;
}
}   // namespace f4m_14009b560

// @f4 0x14009b5d0
// ExtraDataList::AddIgnoredAttractionKeyword   extradatalist.cpp:17592
namespace f4m_14009b5d0 {
struct BGSKeyword {};
struct ExtraIgnoredAttractKeywords {
    void* IgnoredKeywordsA; // offset 0x18 (BSTArray-like)
};

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern void* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
extern void ExtraDataList_AddExtra(void* aList, void* aExtra);
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
extern void* ExtraIgnoredAttractKeywords_ctor(void* aMemory);
extern void AddUnique_2(void* aArray, void* aKeyword);

void ExtraDataList_AddIgnoredAttractionKeyword(void* self, const BGSKeyword* apKeyword) // src: PDB 1.10.155
{
    if (apKeyword == nullptr) return;
    void* extraData = ExtraDataList_GetExtraData(self, 0xC8);
    if (extraData == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* allocated = MemoryManager_Allocate(DAT_1438cc980, 0x30, 0, false);
        if (allocated != nullptr) {
            extraData = ExtraIgnoredAttractKeywords_ctor(allocated);
        } else {
            extraData = nullptr;
        }
        ExtraDataList_AddExtra(self, extraData);
    }
    AddUnique_2((void*)((char*)extraData + 0x18), &apKeyword);
}
}   // namespace f4m_14009b5d0

// @f4 0x14009b700
// ExtraDataList::ClearIgnoredAttractionKeywords   extradatalist.cpp:17619
namespace f4m_14009b700 {
class ExtraDataList;

bool ExtraDataList_RemoveExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kIgnoredAttractKeywords type and the extra-data removal (ExtraDataList_RemoveExtra takes the write lock and unlinks the record).
bool RemoveIgnoredAttractKeywordsExtraData(ExtraDataList* list)
{
    const unsigned char ignoredAttractKeywordsType = 0xc8;
    return ExtraDataList_RemoveExtra(list, ignoredAttractKeywordsType);
}
}   // namespace f4m_14009b700

// @f4 0x14009b710
// ExtraDataList::GetInteriorLODWorldSpace   extradatalist.cpp:17626
namespace f4m_14009b710 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetInteriorLODWorldSpace(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xca);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace f4m_14009b710

// @f4 0x14009b740
// ExtraDataList::SetInteriorLODWorldSpace   extradatalist.cpp:17634
namespace f4m_14009b740 {
class TESWorldSpace;

// NiPoint3::ZERO
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// Shared header of every extra-data record: vtable, the next record, flags, then its type id.
class BSExtraData
{
public:
    BSExtraData(unsigned char ucExtraType) : pNext(0), usFlags(0), ucType(ucExtraType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

// Extra data record 0xca: the interior LOD worldspace a reference is standing in, plus its offset.
class ExtraInteriorLODWorldspace : public BSExtraData
{
public:
    ExtraInteriorLODWorldspace() : BSExtraData(0xca), pLODWorldspace(0) {}

    TESWorldSpace* pLODWorldspace;
    NiPoint3 kOffset;
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char ucType) const;
    BSExtraData* AddExtra(BSExtraData* pExtra);
    bool RemoveExtra(unsigned char ucType);

    void SetInteriorLODWorldSpace(TESWorldSpace* apWorldSpace);
};

// src: PC_PDB_2019 0x14009b740
void ExtraDataList::SetInteriorLODWorldSpace(TESWorldSpace* apWorldSpace)
{
    if (apWorldSpace)
    {
        ExtraInteriorLODWorldspace* pLODWorldspace = static_cast<ExtraInteriorLODWorldspace*>(GetExtraData(0xca));
        if (!pLODWorldspace)
        {
            void* pMemory = MemoryManager::Instance().Allocate(sizeof(ExtraInteriorLODWorldspace), 0, false);
            if (pMemory)
            {
                pLODWorldspace = ::new (pMemory) ExtraInteriorLODWorldspace();
                pLODWorldspace->kOffset.x = NiPoint3_ZERO;
                pLODWorldspace->kOffset.y = DAT_145c08da4;
                pLODWorldspace->kOffset.z = DAT_145c08da8;
            }
            else
            {
                pLODWorldspace = nullptr;
            }
            AddExtra(pLODWorldspace);
        }
        pLODWorldspace->pLODWorldspace = apWorldSpace;
    }
    else
    {
        RemoveExtra(0xca);
    }
}
}   // namespace f4m_14009b740

// @f4 0x14009b830
// ExtraDataList::GetInteriorLODWorldSpaceOffset   extradatalist.cpp:17654
namespace f4m_14009b830 {
extern "C" {
const uint32_t* ExtraDataList_GetExtraData(const void* object, uint8_t type);
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

// src: reasoned name based on the type 0xCA lookup and default vector.
void GetExtraDataVector(const void* object, void* output)
{
    const uint32_t* extra = ExtraDataList_GetExtraData(object, 0xca);
    if (extra) {
        uint32_t* components = static_cast<uint32_t*>(output);
        components[0] = extra[8];
        components[1] = extra[9];
        components[2] = extra[10];
    } else {
        float* components = static_cast<float*>(output);
        components[0] = NiPoint3_ZERO;
        components[1] = DAT_145c08da4;
        components[2] = DAT_145c08da8;
    }
}
}   // namespace f4m_14009b830

// @f4 0x14009b890
// ExtraDataList::SetInteriorLODWorldSpaceOffset   extradatalist.cpp:17669
namespace f4m_14009b890 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void ExtraDataList_SetInteriorLODWorldSpaceOffset(void* unused, uint32_t* src)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xca);
    if (p) {
        *(uint32_t*)((char*)p + 0x20) = src[0];
        *(uint32_t*)((char*)p + 0x24) = src[1];
        *(uint32_t*)((char*)p + 0x28) = src[2];
    }
}
}   // namespace f4m_14009b890

// @f4 0x14009b8d0
// ExtraDataList::IsUsingAnimPreloadData   extradatalist.cpp:17681
namespace f4m_14009b8d0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
bool ExtraDataList_IsUsingAnimPreloadData(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xce);
    return p && *(uint8_t*)((char*)p + 0x156) != 0;
}
}   // namespace f4m_14009b8d0

// @f4 0x14009b900
// ExtraDataList::GetEssentialOverridden   extradatalist.cpp:17764
namespace f4m_14009b900 {
extern "C" const uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t type);

// src: reasoned name
bool TryGetFlagFromExtraData17(void* owner, bool* flag)
{
    const uint8_t* extra = ExtraDataList_GetExtraData(owner, 0x17);
    uintptr_t value = reinterpret_cast<uintptr_t>(extra);
    if (extra)
        value = extra[0x18];

    const uint8_t state = static_cast<uint8_t>(value);
    const bool hasValue = state != 0;
    if (hasValue)
        *flag = state == 1;

    return hasValue;
}
}   // namespace f4m_14009b900

// @f4 0x14009b940
// ExtraDataList::GetProtectedOverridden   extradatalist.cpp:17780
namespace f4m_14009b940 {
// src: reasoned name unknown; kept as the placeholder.
struct Entry14009b940 {
    uint8_t unk00[0x19];
    uint8_t unk19;
};

Entry14009b940* ExtraDataList_GetExtraData(void* owner, uint8_t kind);

// Looks up entry kind 0x17; reports whether its state byte is set and, if so, whether it equals 1.
bool ExtraDataList_GetProtectedOverridden(void* owner, bool* isOne)
{
    Entry14009b940* entry = ExtraDataList_GetExtraData(owner, 0x17);
    uint64_t wide = entry ? entry->unk19 : 0;
    uint8_t state = (uint8_t)wide;
    bool found = state != 0;
    if (found)
        *isOne = state == 1;
    return found;
}
}   // namespace f4m_14009b940

// @f4 0x14009b980
// ExtraDataList::OverrideEssential   extradatalist.cpp:17795
namespace f4m_14009b980 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct BSExtraData
{
    virtual ~BSExtraData() throw();
    BSExtraData* next;   // 0x08
    uint16_t flags;      // 0x10
    uint8_t type;        // 0x12
    BSExtraData(uint8_t t) throw() : next(0), flags(0), type(t) {}
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void OverrideEssential(bool aEssential);
};

// src: RTTI
class ExtraEssentialProtected : public BSExtraData
{
public:
    ExtraEssentialProtected() throw() : BSExtraData(0x17), state(0), other(0) { }
    uint8_t state;       // 0x18
    uint8_t other;       // 0x19
};
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

// src: PC_PDB_2019 0x14009b980
void ExtraDataList::OverrideEssential(bool aEssential)
{
    ExtraEssentialProtected* extra = (ExtraEssentialProtected*)GetByType(0x17);
    if (!extra)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraEssentialProtected() : 0;
        ExtraDataList_AddExtra(this, extra);
    }
    extra->state = aEssential ? 1 : 2;
}
}   // namespace f4m_14009b980

// @f4 0x14009ba30
// ExtraDataList::OverrideProtected   extradatalist.cpp:17810
namespace f4m_14009ba30 {
class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

    static MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
    uint8_t pad13[5];

    BSExtraData(uint8_t t) : next(nullptr), pad10(0), type(t) {}
};

class ExtraEssentialProtected : public BSExtraData {
public:
    uint8_t f18;
    uint8_t f19;
    uint8_t pad1A[6];

    ExtraEssentialProtected() : BSExtraData(0x17), f18(0), f19(0) {}
};

class ExtraDataList;
extern "C" BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* self, uint8_t type);

class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* extra);
};

struct MemHelper : public MemoryManager {
    static void* Alloc32() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(0x20, 0, false);
    }
};

extern "C" void ExtraDataList_OverrideProtected(ExtraDataList* self, bool flag) {
    ExtraEssentialProtected* ed = static_cast<ExtraEssentialProtected*>(ExtraDataList_GetExtraData(self, 0x17));
    if (!ed) {
        void* mem = MemHelper::Alloc32();
        ed = mem ? ::new (mem) ExtraEssentialProtected() : nullptr;
        self->AddExtra(ed);
    }
    ed->f19 = flag ? 1 : 2;
}
}   // namespace f4m_14009ba30

// @f4 0x14009bae0
// ExtraDataList::GetExtraInvestedGold   extradatalist.cpp:17823
namespace f4m_14009bae0 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

uint64_t ExtraDataList_GetExtraInvestedGold(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0xd3);
    if (p)
        return *(uint32_t*)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_14009bae0

// @f4 0x14009bb10
// ExtraDataList::AddExtraInvestedGold   extradatalist.cpp:17831
namespace f4m_14009bb10 {
struct ExtraDataList;
struct MemoryManager;

class ExtraRecord
{
public:
    explicit ExtraRecord(uint8_t recordType)
        : next(0), flags(0), type(recordType)
    {
    }

    virtual ~ExtraRecord();

    ExtraRecord* next;
    uint16_t flags;
    uint8_t type;
    uint8_t state;
    uint32_t recordFlags;
};

class ExtraInvestedGold : public ExtraRecord
{
public:
    ExtraInvestedGold() : ExtraRecord(0xd3), gold(0) {}
    virtual ~ExtraInvestedGold();

    int32_t gold;
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraInvestedGold* ExtraDataList_GetExtraData(ExtraDataList* extras, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* extras, ExtraInvestedGold* entry);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

void ExtraDataList_AddExtraInvestedGold(ExtraDataList* extras, int32_t amount)
{
    if (amount)
    {
        ExtraInvestedGold* entry = ExtraDataList_GetExtraData(extras, 0xd3);
        if (!entry)
        {
            void* memory = AllocateExtra(sizeof(ExtraInvestedGold));
            entry = memory ? new (memory) ExtraInvestedGold : 0;
            ExtraDataList_AddExtra(extras, entry);
        }
        entry->gold += amount;
    }
}
}   // namespace f4m_14009bb10

// @f4 0x14009bbc0
// ExtraDataList::CreateFurnitureEntryData   extradatalist.cpp:17847
namespace f4m_14009bbc0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Source_14009bbc0
{
    char pad00[0xf];
    uint8_t type;           // 0x0f
};

class Node_FUN_1400c91c0
{
public:
    Node_FUN_1400c91c0(uint8_t type, void* name, Source_14009bbc0* source) throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    char pad[0x20];
};

class Owner_14009bbc0
{
public:
    bool ExtraDataList_HasExtra(uint8_t type);
    void ExtraDataList_AddExtra(Node_FUN_1400c91c0* node);
    void ExtraDataList_CreateFurnitureEntryData(void* name, Source_14009bbc0* source);
};

void Owner_14009bbc0::ExtraDataList_CreateFurnitureEntryData(void* name, Source_14009bbc0* source)
{
    if (!ExtraDataList_HasExtra(0xd4))
    {
        Node_FUN_1400c91c0* node = new Node_FUN_1400c91c0(source->type, name, source);
        ExtraDataList_AddExtra(node);
    }
}
}   // namespace f4m_14009bbc0

// @f4 0x14009bc50
// ExtraDataList::CreateFurnitureEntryData   extradatalist.cpp:17857
namespace f4m_14009bc50 {
// The global memory manager instance.  src: reasoned name
extern "C" MemoryManager DAT_1438cc980;
// Its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;

// The one-time initialiser.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* aOnce, void* aState);

// Tests the object kind.  src: reasoned name
extern "C" bool ExtraDataList_HasExtra(void* aObject, unsigned char aKind);

// Constructs the object in the allocated memory.  src: reasoned name
extern "C" void* ExtraFurnitureEntryData_ctor(void* aMemory, unsigned int aA3, void* aA2, unsigned int aZero);

// Stores the result on the target.  src: reasoned name
extern "C" void ExtraDataList_AddExtra(void* aTarget, void* aValue);

// Creates the 0x20-byte object unless the target already has one.
// src: reasoned name
void ExtraDataList_CreateFurnitureEntryData_2(void* aTarget, void* a2, unsigned int a3)
{
    if (ExtraDataList_HasExtra(aTarget, 0xD4))
        return;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = DAT_1438cc980.Allocate(0x20, 0, false);
    if (memory)
        memory = ExtraFurnitureEntryData_ctor(memory, a3, a2, 0);

    ExtraDataList_AddExtra(aTarget, memory);
}
}   // namespace f4m_14009bc50

// @f4 0x14009bce0
// ExtraDataList::SetOverrideVoiceType   extradatalist.cpp:17867
namespace f4m_14009bce0 {
struct MemoryManager;
struct VoiceType;

// Common header of every extra-data record.
struct BSExtraData
{
    BSExtraData(uint8_t recordType) : next(0), linkFlags(0), type(recordType) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

// Extra-data record of type 0xd5 that names the voice type of a reference.
struct ExtraVoiceType : BSExtraData
{
    ExtraVoiceType() : BSExtraData(0xd5), voiceType(0) {}
    virtual ~ExtraVoiceType();

    VoiceType* voiceType;
};

struct ExtraDataList
{
    void* typePresence;
    BSExtraData* head;
    BSExtraData** tailLink;
    uint32_t presenceFlags;
    uint32_t recordCount;
    uint64_t lockState;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

ExtraVoiceType* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
BSExtraData* BaseExtraList_UnlinkExtra(BSExtraData** head, uint8_t type);
void BSReadWriteLock_LockForWrite(uint64_t* lockState);
void BSReadWriteLock_UnlockWrite(uint64_t* lockState);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

inline ExtraVoiceType* ConstructVoiceType(void* memory)
{
    return new (memory) ExtraVoiceType();
}

// Holds the list's write lock between Enter and Leave.
struct ExtraDataWriteLock
{
    uint64_t* state;

    void Enter(uint64_t* target)
    {
        state = target;
        BSReadWriteLock_LockForWrite(state);
    }
    void Leave()
    {
        if (state)
            BSReadWriteLock_UnlockWrite(state);
    }
};

// Sets the voice type stored in the list, creating the record when missing; a null voice type removes it.
void ExtraDataList_SetOverrideVoiceType(ExtraDataList* list, VoiceType* voiceType)
{
    ExtraVoiceType* extra = ExtraDataList_GetExtraData(list, 0xd5);
    if (voiceType)
    {
        if (!extra)
        {
            void* memory = AllocateExtra(sizeof(ExtraVoiceType));
            extra = memory ? ConstructVoiceType(memory) : 0;
            ExtraDataList_AddExtra(list, extra);
        }
        extra->voiceType = voiceType;
    }
    else if (extra)
    {
        ExtraDataWriteLock lock;
        lock.Enter(&list->lockState);
        delete BaseExtraList_UnlinkExtra(&list->head, extra->type);
        lock.Leave();
    }
}
}   // namespace f4m_14009bce0

// @f4 0x14009be00
// ExtraDataList::GetOverrideVoiceType   extradatalist.cpp:17887
namespace f4m_14009be00 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetOverrideVoiceType(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0xd5);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_14009be00

// @f4 0x14009be30
// ExtraDataList::GetBoneScaleMap   extradatalist.cpp:17690
namespace f4m_14009be30 {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetBoneScaleMap(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0xcb);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_14009be30

// @f4 0x14009be60
// ExtraDataList::SetBoneScaleMap   extradatalist.cpp:17698
namespace f4m_14009be60 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* manager, void* state);

struct BSExtraData {
    BSExtraData(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct BoneScaleMap {
    uint64_t unk00;
    uint8_t table[0x30];
};

// src: RTTI
class ExtraBoneScaleMap : public BSExtraData {
public:
    ExtraBoneScaleMap() : BSExtraData(0xcb), boneScaleMap(0) {}
    virtual ~ExtraBoneScaleMap();

    BoneScaleMap* boneScaleMap;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type);
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
void ExtraDataList_RemoveExtra(ExtraDataList* list, uint8_t type);
void BSTScatterTableBase_dtor(void* table);

void ExtraDataList_SetBoneScaleMap(ExtraDataList* list, BoneScaleMap* boneScaleMap)
{
    if (boneScaleMap) {
        ExtraBoneScaleMap* extra = static_cast<ExtraBoneScaleMap*>(list->GetByType(0xcb));
        if (!extra) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* memory = DAT_1438cc980.Allocate(sizeof(ExtraBoneScaleMap), 0, false);
            extra = memory ? new (memory) ExtraBoneScaleMap : 0;
            ExtraDataList_AddExtra(list, extra);
        } else {
            BoneScaleMap* old = extra->boneScaleMap;
            if (old != boneScaleMap && old) {
                BSTScatterTableBase_dtor(old->table);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        extra->boneScaleMap = boneScaleMap;
    } else {
        ExtraDataList_RemoveExtra(list, 0xcb);
    }
}
}   // namespace f4m_14009be60

// @f4 0x1400a1000
// ExtraDataList::InitLoadGame   extradatalist.cpp:13891
namespace f4m_1400a1000 {
// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;         // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

class ExtraDataList;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }     // src: reasoned name

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint8_t pad18[0x20 - 0x18];
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool HasAlias() const;
    void MarkAsDeleted();

    uint8_t pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;  // 100
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

class TESPackage;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

class HandleManager;

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    BSPointerHandle(T* apPointer);

    Handle m_handle;
};

// src: symbol map (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer);

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle(T* apPointer)
{
    if (!apPointer || apPointer->IsHandleValid()) {
        BSPointerHandle<T, Handle> handle = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPointer);
        m_handle = handle.m_handle;
    } else {
        m_handle.m_handle = BSUntypedPointerHandle_hNull;
    }
}

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandle<Actor> ActorHandle;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019
class BGSLoadFormData
{
public:
    TESObjectREFR* GetReference();
    Actor* GetActor();

    // src: reasoned name (bit 5 of the load flags)
    bool GetLoadFlag5() const { return (sLoadFlags >> 5) & 1; }
    // src: reasoned name
    void SetLoadFlag5(bool abSet)
    {
        if (abSet)
            sLoadFlags |= 0x20;
        else
            sLoadFlags &= ~0x20;
    }

    uint8_t pad00[0x18];
    uint32_t iChangeFlags;      // 18
    uint8_t pad1c[0x20 - 0x1c];
    uint16_t sLoadFlags;        // 20 src: reasoned name
    uint8_t pad22[0x28 - 0x22];
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: PC_PDB_2019
class ActorPackageLoadFormBuffer
{
public:
    ActorPackageLoadFormBuffer(BGSLoadFormBuffer* apBuffer, TESPackage* apPackage);

    BGSLoadFormBuffer* pBuffer;     // 00
    TESPackage* pPackage;           // 08
};

// src: PC_PDB_2019 (IPackageData; vtable slots from the code)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void InitLoadGame(ActorPackageLoadFormBuffer* apBuffer);   // slot 7
    virtual void vp08(TESPackage* apPackage);                          // slot 8
};

// src: PC_PDB_2019 (Crime)
class Crime
{
public:
    void AddtoActorKnowList(ActorHandle aActor);
};

// src: PC_PDB_2019
class BGSObjectInstanceExtra : public BSExtraData
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apBuffer);
};

// The extra data of type 0x38 (the reference this item was dropped from).  src: reasoned name (layout from the code)
struct ExtraDroppedFrom : BSExtraData
{
    ObjectRefHandle hOwner;     // 18
};

// The extra data of type 0x6c (the actor's package data).  src: reasoned name (layout from the code)
struct ExtraPackageData : BSExtraData
{
    IPackageData* pData;        // 18
};

// The extra data of type 0x19 (the running package).  src: reasoned name (layout from the code)
struct ExtraPackage : BSExtraData
{
    TESPackage* pPackage;       // 18
};

// The object loaded by the extra data of type 0x1a.  src: reasoned name (vtable slot from the code)
class ExtraLoadedObject
{
public:
    virtual ~ExtraLoadedObject();
    virtual void vo01(); virtual void vo02(); virtual void vo03(); virtual void vo04(); virtual void vo05();
    virtual void vo06(); virtual void vo07(); virtual void vo08(); virtual void vo09(); virtual void vo0a();
    virtual void vo0b(); virtual void vo0c(); virtual void vo0d(); virtual void vo0e(); virtual void vo0f();
    virtual void vo10(); virtual void vo11(); virtual void vo12();
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);   // slot 19
};

// The extra data of type 0x1a.  src: reasoned name (layout from the code)
struct ExtraLoadedObjectData : BSExtraData
{
    ExtraLoadedObject* pObject; // 18
};

// The extra data of type 0x34 (crimes the actor knows of).  src: reasoned name (layout from the code)
struct ExtraCrimeList : BSExtraData
{
    BSSimpleList<Crime*>* pCrimes;  // 18
};

// The change flag of each extra data type, indexed by type.  src: reasoned name
extern const uint32_t iExtraChangeFlags[];

// src: PC_PDB_2019
class ExtraDataList
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    BSExtraData* GetExtraData(uint8_t aType) const;
    bool RemoveExtra(uint8_t aType);
    void AddDroppedItem(TESObjectREFR* apRef);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 0x1400a1000
void ExtraDataList::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESObjectREFR* pRef = apLoadGameBuffer->GetReference();
    Actor* pActor = apLoadGameBuffer->GetActor();
    ObjectRefHandle hactor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pActor);
    NiPointer<TESObjectREFR> spactor;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hactor, spactor);
    NiPointer<TESObjectREFR> spActorRef;
    if (pRef) {
        if (apLoadGameBuffer->iChangeFlags & iExtraChangeFlags[0x38]) {
            ExtraDroppedFrom* pDropped = (ExtraDroppedFrom*)GetExtraData(0x38);
            if (pDropped) {
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pDropped->hOwner, spref);
                TESObjectREFR* pOwner = spref.m_pObject;
                if (pOwner && !pOwner->IsDeleted()) {
                    pOwner->pExtraList->AddDroppedItem(pRef);
                } else {
                    RemoveExtra(0x38);
                    if (!pRef->HasAlias())
                        pRef->MarkAsDeleted();
                }
                if (pOwner)
                    pOwner->DecRefHandle();
            }
        }
        spActorRef = spactor;
        if (spActorRef.m_pObject) {
            if (apLoadGameBuffer->iChangeFlags & iExtraChangeFlags[0x6c]) {
                ExtraPackageData* pExtra = (ExtraPackageData*)GetExtraData(0x6c);
                if (pExtra && pExtra->pData) {
                    IPackageData* pData = pExtra->pData;
                    ExtraPackage* pPackage = (ExtraPackage*)GetExtraData(0x19);
                    if (pPackage) {
                        const bool bFlag = apLoadGameBuffer->GetLoadFlag5();
                        apLoadGameBuffer->SetLoadFlag5(true);
                        ActorPackageLoadFormBuffer loadGameBuffer(apLoadGameBuffer, pPackage->pPackage);
                        pData->InitLoadGame(&loadGameBuffer);
                        pPackage = (ExtraPackage*)GetExtraData(0x19);
                        pData->vp08(pPackage ? pPackage->pPackage : 0);
                        apLoadGameBuffer->SetLoadFlag5(bFlag);
                    } else {
                        RemoveExtra(0x6c);
                    }
                }
            }
            if (apLoadGameBuffer->iChangeFlags & iExtraChangeFlags[0x1a]) {
                ExtraLoadedObjectData* pExtra = (ExtraLoadedObjectData*)GetExtraData(0x1a);
                if (pExtra && pExtra->pObject)
                    pExtra->pObject->InitLoadGame(apLoadGameBuffer);
            }
            if (apLoadGameBuffer->iChangeFlags & iExtraChangeFlags[0x34]) {
                ExtraCrimeList* pExtra = (ExtraCrimeList*)GetExtraData(0x34);
                if (pExtra) {
                    for (BSSimpleList<Crime*>* pNode = pExtra->pCrimes; pNode; pNode = pNode->m_pkNext) {
                        Crime* pCrime = pNode->m_item;
                        if (pCrime)
                            pCrime->AddtoActorKnowList(BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(pActor));
                    }
                }
            }
            if (apLoadGameBuffer->iChangeFlags & iExtraChangeFlags[0x35]) {
                BGSObjectInstanceExtra* pExtra = (BGSObjectInstanceExtra*)GetExtraData(0x35);
                if (pExtra)
                    pExtra->InitLoadGame(apLoadGameBuffer);
            }
        }
    } else {
        spActorRef = spactor;
    }
    if (spActorRef.m_pObject)
        spActorRef.m_pObject->DecRefHandle();
}
}   // namespace f4m_1400a1000

// @f4 0x1400a1b60
// ExtraDataList::RevertUnsavedExtra   extradatalist.cpp:14300
namespace f4m_1400a1b60 {
// A list of extra data, cleared of entries by type (stand-in).
struct ExtraDataStore;

void ExtraDataList_RemoveExtra(ExtraDataStore* a_store, unsigned char a_type);

// The object whose flags decide whether one more type is cleared (earlier fields not known here).
struct FlaggedObject
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	unsigned int unk40;
	unsigned int m_flags;
};

// Clears extra data of types 0x41, 0x3C and 0x40 from the store, and of type 0x12 too when the object's top flag bit
// is set.
void ExtraDataList_RevertUnsavedExtra(ExtraDataStore* a_store, FlaggedObject* a_object)
{
	ExtraDataList_RemoveExtra(a_store, 0x41);
	ExtraDataList_RemoveExtra(a_store, 0x3C);
	ExtraDataList_RemoveExtra(a_store, 0x40);
	if (a_object->m_flags & 0x80000000)
		ExtraDataList_RemoveExtra(a_store, 0x12);
}
}   // namespace f4m_1400a1b60

// @f4 0x1400a1bb0
// ExtraDataList::VerifyExtraData   extradatalist.cpp:14847
namespace f4m_1400a1bb0 {
struct BSReadWriteLock {
    volatile uint32_t writerThread;
    volatile uint32_t lock;
};

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct BSAutoReadLockPtr {
    BSReadWriteLock* lock;
    BSAutoReadLockPtr(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoReadLockPtr() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct BSExtraData {
    uint64_t vftable;
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type12;
};

struct ExtraDataList {
    uint64_t vftable;
    BSExtraData* head;
    uint64_t pad10;
    uint8_t* presence;
    BSReadWriteLock lock20;

    bool HasType(uint8_t type) const {
        bool result = false;
        if (presence) {
            uint32_t byteIdx = static_cast<uint32_t>(type) >> 3;
            if (byteIdx < 0x1b) {
                result = (presence[byteIdx] & (1 << (type & 7))) != 0;
            }
        }
        return result;
    }
};

extern "C" void ExtraDataList_GetExtraData(const ExtraDataList* self, uint8_t type);

// src: PC_PDB_2019 0x1400a1bb0
void fn_1400a1bb0(const ExtraDataList* self) {
    bool present[0xd6];
    uint32_t counts[0xd6] = {0};
    for (uint8_t i = 0; i < 0xd6; ++i) {
        bool has = false;
        {
            BSAutoReadLockPtr guard(const_cast<BSReadWriteLock*>(&self->lock20));
            has = self->HasType(i);
        }
        present[i] = has;
        if (has) {
            ExtraDataList_GetExtraData(self, i);
        }
    }
    for (BSExtraData* cur = self->head; cur; cur = cur->next) {
        ++counts[cur->type12];
    }
}
}   // namespace f4m_1400a1bb0

// @f4 0x1400a1f20
// ExtraDataList::AddLinkedRefChildren   extradatalist.cpp:15987
namespace f4m_1400a1f20 {
struct ExtraDataStore;
struct VisitedObject;

// The extra data of type 0x50: a list of entries starts at +0x18.
struct ListExtra
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* m_entries;
};

// What the visit over the entries carries: the object looked for, the extra and the result flag.
struct EntryVisit
{
	VisitedObject** object;
	ListExtra* extra;
	bool* found;
};

ListExtra* ExtraDataList_GetExtraData(ExtraDataStore* a_store, unsigned char a_type);
void BSTArray_ForEach_5(void** a_entries, EntryVisit& a_visit);

// Looks the object up among the entries of the store's extra data of type 0x50.
void ExtraDataList_AddLinkedRefChildren(ExtraDataStore* a_store, VisitedObject* a_object)
{
	ListExtra* extra = ExtraDataList_GetExtraData(a_store, 0x50);
	if (extra && a_object)
	{
		VisitedObject* object = a_object;
		bool found = false;
		EntryVisit visit = { &object, extra, &found };
		BSTArray_ForEach_5(&extra->m_entries, visit);
	}
}
}   // namespace f4m_1400a1f20

// @f4 0x1400a1f80
// ExtraEditorID::ExtraEditorID   extradatalist.cpp:7770
namespace f4m_1400a1f80 {
extern "C" char DAT_142c51fe8[];
extern "C" void BSFixedString_ctor(void* p);

struct S {
    void* vtbl;    // +0
    void* f8;      // +8
    uint16_t f10;  // +0x10
    uint8_t type;  // +0x12
    char pad[5];   // +0x13
    char f18[8];   // +0x18
};

S* ExtraEditorID_ctor(S* self)
{
    self->type = 6;
    self->f8 = nullptr;
    self->f10 = 0;
    self->vtbl = DAT_142c51fe8;
    BSFixedString_ctor((char*)self + 0x18);
    return self;
}
}   // namespace f4m_1400a1f80

// @f4 0x1400a1fc0
// WORLD_LOCATION::LoadFrom   extradatalist.cpp:17570
namespace f4m_1400a1fc0 {
// Reads a packed record from a byte stream: one 32-bit value widened into a
// 64-bit field, a byte header with three byte flags, and three 32-bit fields.
// src: reasoned name from the packed-record reader family

struct Record
{
    unsigned long long value;  // +0x00
    unsigned char header;      // +0x08
    unsigned char flag09;      // +0x09
    unsigned char flag0a;      // +0x0a
    unsigned char flag0b;      // +0x0b
    unsigned int field0c;      // +0x0c
    unsigned int field10;      // +0x10
    unsigned int field14;      // +0x14
};

struct Reader
{
    char pad00[0x10];
    unsigned char* cursor;  // +0x10

    void ReadBytes(void* dst, unsigned int count)
    {
        unsigned char* out = (unsigned char*)dst;
        for (unsigned int i = 0; i < count; ++i)
            out[i] = *cursor++;
    }
};

void WORLD_LOCATION_LoadFrom(Record* record, Reader* reader)
{
    unsigned int value = 0;
    reader->ReadBytes(&value, 4);

    record->header = *reader->cursor++;
    record->flag09 = *reader->cursor++;
    record->flag0a = *reader->cursor++;
    record->flag0b = *reader->cursor++;
    reader->ReadBytes(&record->field0c, 4);
    reader->ReadBytes(&record->field10, 4);
    reader->ReadBytes(&record->field14, 4);

    record->value = value;
}
}   // namespace f4m_1400a1fc0

// @f4 0x1400a22e0
// <lambda_92fe58616b6ec060e9992f465f18d4e9>::operator()   extradatalist.cpp:1071
namespace f4m_1400a22e0 {
extern "C" void ExtraDataList_SetLinkedRefData(void* a, void* b, void* c, int d);
int lambda_92fe5861_op_call(void** a, void* b, void* c) {
    ExtraDataList_SetLinkedRefData(*a, c, b, 0);
    return 1;
}
}   // namespace f4m_1400a22e0

// @f4 0x1400a2330
// ComparisonQualifiers::UIQualifier   extradatalist.cpp:2592
namespace f4m_1400a2330 {
// src: reasoned name (the filter ExtraDataList::CompareListForUI hands to CompareList)
// Tells whether this kind of extra data counts when two items are compared for the menus.
bool ShouldCompareForUI(const BSExtraData* extra)
{
    if (!extra)
        return false;

    // these kinds never make two items look different
    switch (extra->cEtype)
    {
    case 0x0b:     // ExtraPersistentCell
    case 0x0c:     // ExtraKeywords
    case 0x0e:     // ExtraStartingPosition
    case 0x1c:     // ExtraReferenceHandles
    case 0x20:     // ExtraOriginalReference
    case 0x21:     // ExtraOwnership
    case 0x22:     // ExtraGlobal
    case 0x23:     // ExtraRank
    case 0x24:     // ExtraCount
    case 0x27:     // ExtraTimeLeft
    case 0x2e:     // ExtraLeveledItem
    case 0x2f:     // ExtraScale
    case 0x48:     // ExtraStartingWorldOrCell
    case 0x49:     // ExtraFavorite
    case 0x88:     // ExtraAliasInstanceArray
    case 0x8c:     // ExtraPromotedRef
    case 0x8e:     // ExtraOutfitItem
    case 0x95:     // ExtraFromAlias
    case 0x96:     // ExtraShouldWear
    case 0x9f:     // ExtraUniqueID
    case 0xa0:     // ExtraFlags
        return false;
    }

    // of the remaining kinds only these count
    switch (extra->cEtype)
    {
    case 0x0b:     // ExtraPersistentCell
    case 0x0c:     // ExtraKeywords
    case 0x0e:     // ExtraStartingPosition
    case 0x1c:     // ExtraReferenceHandles
    case 0x21:     // ExtraOwnership
    case 0x22:     // ExtraGlobal
    case 0x23:     // ExtraRank
    case 0x25:     // ExtraHealth
    case 0x27:     // ExtraTimeLeft
    case 0x28:     // ExtraCharge
    case 0x2e:     // ExtraLeveledItem
    case 0x2f:     // ExtraScale
    case 0x35:     // BGSObjectInstanceExtra
    case 0x3d:     // ExtraCannotWear
    case 0x3e:     // ExtraPoison
    case 0x46:
    case 0x48:     // ExtraStartingWorldOrCell
    case 0x49:     // ExtraFavorite
    case 0x88:     // ExtraAliasInstanceArray
    case 0x8c:     // ExtraPromotedRef
    case 0x8e:     // ExtraOutfitItem
    case 0x95:     // ExtraFromAlias
    case 0x96:     // ExtraShouldWear
    case 0x99:     // ExtraTextDisplayData
    case 0x9b:     // ExtraEnchantment
    case 0x9f:     // ExtraUniqueID
    case 0xa0:     // ExtraFlags
    case 0xba:     // ExtraInstanceData
    case 0xc9:     // ExtraModRank
        return true;
    case 0x91:     // ExtraLightData
        return false;
    }
    return false;
}
}   // namespace f4m_1400a2330

// @f4 0x1400a2500
// `anonymous namespace'::CheckOKtoStoreHandle   extradatalist.cpp:7808
namespace f4m_1400a2500 {
// Handle-counted base embedded in references at +0x20; the low 10 bits of the count are the reference count.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESObjectREFR
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRefObject;
};

struct ObjectRefPointer
{
    TESObjectREFR* object;

    void Release()
    {
        if (object)
            object->handleRefObject.DecRefCount();
    }
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, ObjectRefPointer& out);
bool TESObjectREFR_GetRefPersists(TESObjectREFR* ref);

bool CheckOKtoStoreHandle_f(const uint32_t& handle)
{
    ObjectRefPointer ref = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref);
    ObjectRefPointer held = ref;
    bool result = !held.object || TESObjectREFR_GetRefPersists(held.object);
    held.Release();
    return result;
}
}   // namespace f4m_1400a2500

// @f4 0x1400a2800
// `anonymous namespace'::GetOrCreatePortalLinkedRefData   extradatalist.cpp:10382
namespace f4m_1400a2800 {
// The game's shared memory heap and its mode word. The heap object is only ever passed by
// address here; the mode word decides whether the heap needs a refresh before allocating.
struct MemHeap {
};
extern MemHeap DAT_1438cc980;
extern int DAT_1438cce00;

// Allocator and heap helpers, and the owner-side hooks this function calls.
void* MemoryManager_Allocate(MemHeap* heap, int size, int a3, int a4);
void MemoryManager_UpdateInitState(MemHeap* heap, int* state);

struct Owner;
struct ExtraPortalRefData;

ExtraPortalRefData* ExtraDataList_GetExtraData(Owner* a1, unsigned char tag);
void ExtraDataList_AddExtra(Owner* a1, ExtraPortalRefData* obj);

// The shared fields every extra-data entry carries, initialized by the base constructor.
struct ExtraRefDataBase {
    void* field08;          // +0x08
    unsigned short field10; // +0x10
    unsigned char field12;  // +0x12
    ExtraRefDataBase();
};

// The portal-ref entry itself: its target-slot pointer and its own dispatch table.
struct ExtraPortalRefData : ExtraRefDataBase {
    virtual void V1();
    void* field18;          // +0x18
    ExtraPortalRefData();
};

ExtraPortalRefData::ExtraPortalRefData() : ExtraRefDataBase(), field18(0) {
}

ExtraRefDataBase::ExtraRefDataBase() : field08(0), field10(0), field12(0x73) {
}

// Returns the owner's portal-ref entry, creating it on the shared heap when missing: the
// entry is allocated, constructed, and handed to the owner. Then it makes sure the entry's
// target slot exists - an 8-byte block from the shared heap holding a null pointer, or nothing
// when the heap is out of memory - and returns whatever the slot holds.
void* GetOrCreatePortalLinkedRefData_f(Owner* a1) {
    ExtraPortalRefData* obj = ExtraDataList_GetExtraData(a1, 0x73);
    if (obj == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        obj = (ExtraPortalRefData*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
        if (obj != 0) {
            new ((void*)obj) ExtraPortalRefData();
        } else {
            obj = 0;
        }
        ExtraDataList_AddExtra(a1, obj);
    }
    void* target = obj->field18;
    if (target == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        target = MemoryManager_Allocate(&DAT_1438cc980, 8, 0, 0);
        if (target != 0) {
            *(void**)target = 0;
        } else {
            target = 0;
        }
        obj->field18 = target;
    }
    return target;
}
}   // namespace f4m_1400a2800

// @f4 0x1400a2ac0
// <lambda_003bac73af97e0c12dd9518c467834d5>::operator()   extradatalist.cpp:13870
namespace f4m_1400a2ac0 {
struct InventoryOwner;
struct InventoryEntry;
struct ExtraDataList;

struct ObjectReference
{
    uint8_t referenceState[0x100];
    ExtraDataList* extras;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct InventoryVisitor
{
    InventoryOwner* owner;
    const ReferenceHandle* handle;

    uint32_t lambda_003bac73_op_call(InventoryEntry* entry, ObjectReference* target);
};

ObjectReference* ExtraDataList_GetLinkedRef(InventoryOwner* owner, InventoryEntry* entry, bool create);
void ExtraDataList_RemoveLinkedRefChild(ExtraDataList* extras, const ReferenceHandle* handle, InventoryEntry* entry);

uint32_t InventoryVisitor::lambda_003bac73_op_call(InventoryEntry* entry, ObjectReference* target)
{
    if (target && ExtraDataList_GetLinkedRef(owner, entry, true) != target)
    {
        ReferenceHandle copy = *handle;
        ExtraDataList_RemoveLinkedRefChild(target->extras, &copy, entry);
    }
    return 1;
}
}   // namespace f4m_1400a2ac0

// @f4 0x1400a2b40
// <lambda_89605ef705b37a68609f7b72d076466a>::operator()   extradatalist.cpp:14069
namespace f4m_1400a2b40 {
struct LookupSource;
struct LookupKey;
struct EntryTarget;

// The object a visited entry belongs to; what is applied goes to the object at +0x100 (earlier fields not known here).
struct VisitedOwner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	EntryTarget* m_target;
};

LookupKey* TESObjectREFR_GetHandle(LookupSource* a_source, void** a_scratch);
void ExtraDataList_AddLinkedRefChild(EntryTarget* a_target, LookupKey* a_key, void* a_value);

// A functor over (value, owner) pairs: for each owner, looks the key up from its source and applies the value to the
// owner's target; always carries on.
struct ApplyFunctor
{
	LookupSource* m_source;

	int lambda_89605ef7_op_call(void* a_value, VisitedOwner* a_owner);
};

int ApplyFunctor::lambda_89605ef7_op_call(void* a_value, VisitedOwner* a_owner)
{
	if (a_owner)
	{
		EntryTarget* target = a_owner->m_target;
		void* scratch;
		ExtraDataList_AddLinkedRefChild(target, TESObjectREFR_GetHandle(m_source, &scratch), a_value);
	}
	return 1;
}
}   // namespace f4m_1400a2b40

// @f4 0x1400a2c90
// <lambda_edce3baf5bb0750798d3679aec8c0637>::operator()   extradatalist.cpp:14221
namespace f4m_1400a2c90 {
extern "C" {
void* TESObjectREFR_GetHandle(void* source, void** result);
void ExtraDataList_RemoveLinkedRefChild(void* receiver, void* value, uint32_t flags);
}

// src: reasoned name
int ResolveAndApplyToReceiver(void** source, void*, const void* context)
{
    if (context) {
        void* result;
        void* receiver = *reinterpret_cast<void* const*>(
            static_cast<const uint8_t*>(context) + 0x100);
        void* value = TESObjectREFR_GetHandle(*source, &result);
        ExtraDataList_RemoveLinkedRefChild(receiver, value, 0);
    }
    return 1;
}
}   // namespace f4m_1400a2c90

// @f4 0x1400a2d20
// <lambda_b8a9239f0dc10f4c940b28879fa48fae>::operator()   extradatalist.cpp:15944
namespace f4m_1400a2d20 {
// The object whose 0x100 field is the dispatch target.
struct DispatchTarget {
    char pad[0x100];
    void* handler;
};

// Source object: a pointer-sized handle at offset zero.
struct SourceHandle {
    void* handle;
};

bool ExtraLinkedRef_IsTransientLinkedRefKeyword(void* param);
void* TESObjectREFR_GetHandle(void* self, void* out);
void ExtraDataList_RemoveLinkedRefChild(void* self, void* value, void* reserved);
void ExtraDataList_RemovePromotedRefOwner(void* self, void* handle);

// Executes or skips a deferred operation on the dispatch target.  src: reasoned name
int lambda_b8a9239f_op_call(SourceHandle* source, void* param, DispatchTarget* target)
{
    if (target == 0)
        return 1;

    if (!ExtraLinkedRef_IsTransientLinkedRefKeyword(param)) {
        char scratch[8];
        void* handler = target->handler;
        void* result = TESObjectREFR_GetHandle(source->handle, scratch);
        ExtraDataList_RemoveLinkedRefChild(handler, result, 0);
    }
    ExtraDataList_RemovePromotedRefOwner(target->handler, source->handle);
    return 1;
}
}   // namespace f4m_1400a2d20

// @f4 0x1400a2eb0
// <lambda_100f66ebe1e92da3baf0680c048844a3>::operator()   extradatalist.cpp:15992
namespace f4m_1400a2eb0 {
extern void* TESObjectREFR_GetHandle(void* context, void** value);
extern void ExtraDataList_AddLinkedRefChild(void* owner, void* value, void* argument);

// src: reasoned name; resolves a context value and dispatches it through an optional object's owner.
int DispatchResolvedValueToObjectOwner(void** context, void* argument, void* object)
{
    if (object) {
        void* owner = *reinterpret_cast<void**>(static_cast<char*>(object) + 0x100);
        void* value;
        void* resolved = TESObjectREFR_GetHandle(*context, &value);
        ExtraDataList_AddLinkedRefChild(owner, resolved, argument);
    }
    return 1;
}
}   // namespace f4m_1400a2eb0

// @f4 0x1400a2f10
// <lambda_aa2ddf949fd8f2dcad97a43320354a93>::operator()   extradatalist.cpp:16295
namespace f4m_1400a2f10 {
struct Reference
{
    virtual ~Reference();
    long references;
    uint32_t state;
    uint32_t handle;
};

struct OwnedReference
{
    Reference* object;

    void Release()
    {
        Reference* previous = object;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
        {
            delete previous;
        }
    }
};

struct HandleOwner
{
    void* handleSource;
};

const uint32_t* Actor_GetActorHandle(void* source, uint32_t* handle);
void RefrInteraction_Revert(Reference* object);

struct ReferenceVisitor
{
    HandleOwner* owner;
    uint32_t lambda_aa2ddf94_op_call(OwnedReference& reference);
};

uint32_t ReferenceVisitor::lambda_aa2ddf94_op_call(OwnedReference& reference)
{
    if (Reference* object = reference.object)
    {
        uint32_t currentHandle;
        const uint32_t referenceHandle = object->handle;
        if (referenceHandle == *Actor_GetActorHandle(owner->handleSource, &currentHandle))
        {
            RefrInteraction_Revert(reference.object);
        }
    }
    reference.Release();
    return 1;
}
}   // namespace f4m_1400a2f10

// @f4 0x1400a3110
// <lambda_31202f6850860fff30250b85699a9faa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400a3110 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_31202f68_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400a3110

// @f4 0x1400a32e0
// <lambda_54d1f6345ec1a0ec30aeaefaed818c71>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400a32e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_54d1f634_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400a32e0

// @f4 0x1400a3470
// <lambda_017f9f11c840b987b9b16f33a4b6212b>::operator()   extradataobjects.h:1304
namespace f4m_1400a3470 {
struct ExtraDataList;
struct FormResolver;
struct ObjectReference;
struct Keyword;

struct LinkedReferenceEntry
{
    Keyword* keyword;
};

ObjectReference* ExtraLinkedRef_GetReferenceFromData(FormResolver* resolver, LinkedReferenceEntry* entry, bool resolve);
void ExtraDataList_SetLinkedRefData(ExtraDataList* extras, ObjectReference* target, Keyword* keyword, bool persistent);

struct LinkedReferenceVisitor
{
    ExtraDataList* const* extras;
    FormResolver* resolver;
    const bool* resolve;

    uint32_t lambda_017f9f11_op_call(LinkedReferenceEntry* entry);
};

uint32_t LinkedReferenceVisitor::lambda_017f9f11_op_call(LinkedReferenceEntry* entry)
{
    ObjectReference* target = ExtraLinkedRef_GetReferenceFromData(resolver, entry, *resolve);
    ExtraDataList_SetLinkedRefData(*extras, target, entry->keyword, false);
    return 1;
}
}   // namespace f4m_1400a3470

// @f4 0x1400a34e0
// <lambda_348cf5dae9c0627ccbbeaa51111ca55f>::operator()   extradataobjects.h:1304
namespace f4m_1400a34e0 {
// lambda_348cf5da_op_call: search visitor: resolves the item; when it is the wanted target, reports the
// item through the optional output and marks the search done. Returns 1 to continue (not yet
// found), 0 to stop.

struct SearchState
{
    bool* found;
    void* target;
    void** output;
};

void* ExtraLinkedRef_GetReferenceFromData(void* a_context, void* const* a_item, unsigned char a_mode);

struct SearchVisitor
{
    unsigned int lambda_348cf5da_op_call(void* const* a_item);

    SearchState* state;
    void* context;
    unsigned char* mode;
};

unsigned int SearchVisitor::lambda_348cf5da_op_call(void* const* a_item)
{
    void* resolved = ExtraLinkedRef_GetReferenceFromData(context, a_item, *mode);
    SearchState* search = state;
    if (resolved == search->target) {
        if (search->output) {
            *search->output = *a_item;
        }
        *search->found = true;
    }
    return *search->found == false;
}
}   // namespace f4m_1400a34e0

// @f4 0x1400a3560
// <lambda_1b8f107407953355bf2999788a2709b9>::operator()   extradataobjects.h:1304
namespace f4m_1400a3560 {
extern "C" {
void* ExtraLinkedRef_GetReferenceFromData(void* context, void** entry, uint32_t selector);
void* ExtraDataList_GetLinkedRef(void* owner, void* entry, bool resolve);
void ExtraDataList_RemoveLinkedRefChild(void* collection, uint32_t* key, void* entry);
}

// src: reasoned name
int AddEntryToResolvedCollection(void*** context, void** entry)
{
    void* resolved = ExtraLinkedRef_GetReferenceFromData(
        context[1], entry, *reinterpret_cast<const uint8_t*>(context[2]));
    void* value = *entry;
    void** source = context[0];

    if (resolved && ExtraDataList_GetLinkedRef(source[0], value, true) != resolved) {
        uint32_t key = *static_cast<const uint32_t*>(source[1]);
        ExtraDataList_RemoveLinkedRefChild(static_cast<void**>(resolved)[32], &key, value);
    }

    return 1;
}
}   // namespace f4m_1400a3560

// @f4 0x1400a3600
// <lambda_ca04d69610962c7441a44849833166ed>::operator()   extradataobjects.h:1304
namespace f4m_1400a3600 {
struct Object;
struct Type1_10;
struct Arg1;
struct Type3_0;
struct Result0;
struct Local8;

struct Object
{
	Type3_0* p0;
	unsigned __int64 u8;
	Type1_10* p10;
};

struct Type1_10
{
	unsigned char u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type3_0
{
	unsigned __int64 u0;
};

struct Result0
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local8
{
	char pad00[0x8];
};

Result0* ExtraLinkedRef_GetReferenceFromData(unsigned __int64, Arg1*, unsigned int);
unsigned __int64 TESObjectREFR_GetHandle(unsigned __int64, void*);
void ExtraDataList_AddLinkedRefChild(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int lambda_ca04d696_op_call(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	Result0* r0 = ExtraLinkedRef_GetReferenceFromData(apThis->u8, apArg1, apThis->p10->u0);
	unsigned __int64 v0 = apArg1->u0;
	Type3_0* v1 = apThis->p0;
	if (r0)
	{
	unsigned __int64 v2 = r0->u100;
	unsigned __int64 r1 = TESObjectREFR_GetHandle(v1->u0, &kLocal8);
	ExtraDataList_AddLinkedRefChild(v2, r1, v0);
	}
	return 1;
}
}   // namespace f4m_1400a3600

// @f4 0x1400a3690
// <lambda_6accfa94dddaab559c59ff1ef4274289>::operator()   extradataobjects.h:1304
namespace f4m_1400a3690 {
struct ExtraDataList;
struct LookupContext;
struct LookupEntry;

struct ObjectReference
{
    ExtraDataList* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraDataList* const*>(
            reinterpret_cast<const char*>(this) + extraDataOffset);
    }
};

struct ReferenceVisitor
{
    ObjectReference** selectedReference;
    LookupContext* lookupContext;
    const uint8_t* entryType;
};

struct ReferenceHandle
{
    uint32_t value;
};

ObjectReference* ExtraLinkedRef_GetReferenceFromData(LookupContext* context, LookupEntry* entry, uint8_t type);
const ReferenceHandle* TESObjectREFR_GetHandle(ObjectReference* reference, ReferenceHandle* handle);
void ExtraDataList_RemoveLinkedRefChild(ExtraDataList* extras, const ReferenceHandle* handle, const void* matchingEntry);

uint32_t lambda_6accfa94_op_call(ReferenceVisitor* visitor, LookupEntry* entry)
{
    ObjectReference* target = ExtraLinkedRef_GetReferenceFromData(visitor->lookupContext, entry, *visitor->entryType);
    ObjectReference** selectedReference = visitor->selectedReference;
    if (target)
    {
        ExtraDataList* extras = target->GetExtraData();
        ReferenceHandle handle;
        ExtraDataList_RemoveLinkedRefChild(extras, TESObjectREFR_GetHandle(*selectedReference, &handle), 0);
    }
    return 1;
}
}   // namespace f4m_1400a3690

// @f4 0x1400a3710
// <lambda_fd7f5e64f338004bc8004a46cf42557e>::operator()   extradataobjects.h:1304
namespace f4m_1400a3710 {
void ExtraDataList_RemoveLinkedRefChild(__int64, __int64, int);
void ExtraDataList_RemovePromotedRefOwner(__int64, __int64);
unsigned char ExtraLinkedRef_IsTransientLinkedRefKeyword(__int64);
__int64 ExtraLinkedRef_GetReferenceFromData(__int64, __int64, int);
__int64 TESObjectREFR_GetHandle(__int64, __int64);

int lambda_fd7f5e64_op_call(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1013;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;

    unsigned int v1054;
    __int64 v1055;

    __int64 v1070;
    __int64 v1071;
    unsigned int v1087;
    __int64 v_lh0;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
    v1005 = (__int64)((__int64)(a0));
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1007 = (unsigned int)(*(unsigned char*)((char*)(v1004)));
    v1008 = (__int64)((__int64)(a1));
    v1013 = (__int64)ExtraLinkedRef_GetReferenceFromData((__int64)(v1006), (__int64)((__int64)(a1)), (int)((int)(v1007)));

    v1023 = (__int64)(v1013); v1024 = (__int64)(*(__int64*)((char*)(v1008))); v1022 = (__int64)(*(__int64*)((char*)(v1005)));
    if (v1013 != (__int64)0) {

        v1029 = (unsigned char)ExtraLinkedRef_IsTransientLinkedRefKeyword((__int64)(v1024));
        if (v1029 == (unsigned char)0) {
            v1038 = (__int64)(*(__int64*)((char*)(v1022)));
            v1039 = (__int64)(*(__int64*)((char*)(v1023) + 256));
            v1040 = (__int64)((__int64)&v_lh0);
            ;
            v1054 = (unsigned int)((unsigned int)0);
            v1055 = (__int64)(v1039);
            ;
            ExtraDataList_RemoveLinkedRefChild((__int64)(v1055), (__int64)(TESObjectREFR_GetHandle((__int64)(v1038), (__int64)(v1040))), (int)((int)(v1054)));
        }
        v1070 = (__int64)(*(__int64*)((char*)(v1022)));
        v1071 = (__int64)(*(__int64*)((char*)(v1023) + 256));
        ExtraDataList_RemovePromotedRefOwner((__int64)(v1071), (__int64)(v1070));
    }
    v1087 = (unsigned int)((int)1);
    return (int)((int)(v1087));
}
}   // namespace f4m_1400a3710

// @f4 0x1400a37c0
// <lambda_f18c530fb7bdbdde52df5004e472dc83>::operator()   extradataobjects.h:1304
namespace f4m_1400a37c0 {
extern "C" {
void* ExtraLinkedRef_GetReferenceFromData(void* context, void** value, uint32_t index);
void* TESObjectREFR_GetHandle(void* source, void** result);
void ExtraDataList_AddLinkedRefChild(void* destination, void* result, void* value);
}

// src: reasoned name
int ForwardValueToIndexedDestination(void*** state, void** value)
{
    void* entry = ExtraLinkedRef_GetReferenceFromData(state[1], value,
                               *reinterpret_cast<const uint8_t*>(state[2]));
    void* savedValue = *value;
    void** source = state[0];

    if (entry) {
        void* destination = static_cast<void**>(entry)[0x100 / sizeof(void*)];
        void* result;
        ExtraDataList_AddLinkedRefChild(destination, TESObjectREFR_GetHandle(*source, &result), savedValue);
    }

    return 1;
}
}   // namespace f4m_1400a37c0

// @f4 0x1400a3910
// <lambda_1460dde6f5dbefdd71e5555a266ad00f>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1400a3910 {
// addr: 0x1400a3910
// src: reasoned

struct TESForm_1400a3910
{
    uint8_t unk00[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
    bool IsFlag4() const { return (flags >> 4) & 1; }
};

TESForm_1400a3910* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct FormEntry_1400a3910
{
    uint32_t formID;
    uint16_t unk04;
    uint8_t unk06;
};

struct VisitContext_1400a3910
{
    bool* skipFlagged;
    TESForm_1400a3910*** out;

    int Visit(TESForm_1400a3910* form, const FormEntry_1400a3910* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlag7()))
        {
            TESForm_1400a3910*** target = out;
            if (form->IsFlag4())
                **target = form;
            result = **target == 0;
        }
        return result;
    }
};

struct EntryVisitor_1400a3910
{
    VisitContext_1400a3910* context;

    int lambda_1460dde6_op_call(const FormEntry_1400a3910* entry);
};

int EntryVisitor_1400a3910::lambda_1460dde6_op_call(const FormEntry_1400a3910* entry)
{
    int result = 1;
    TESForm_1400a3910* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1400a3910

// @f4 0x1400a41d0
// BSTArray<ExtraLinkedRefChildren::LinkedRefChild,BSTSmallArrayHeapAllocator<16> >::ConditionalRemove<<lambda_318a300b68a51ad2474f7a56c1a8b6b2> >   bstarray.h:614
namespace f4m_1400a41d0 {
class BSTArrayBase {
public:
    uint32_t size;
};

extern "C" void BSTArrayBase_MoveItems(BSTArrayBase* arrayBase,
                              void* data,
                              uint32_t dstIndex,
                              uint32_t srcIndex,
                              uint32_t count,
                              uint32_t elemSize);

struct HandleRefObject {
    void* vtable;
    uint32_t refCountAndHandle;
};

struct HandleEntry {
    uint32_t flags;
    HandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_HandleEntries[];

struct ObjectRefHandle {
    uint32_t handle;

    bool IsValid() const {
        uint32_t h = handle;
        uint32_t index = h & 0x1FFFFFu;
        const HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        if ((entry.flags & (1u << 26)) != 0 && ((entry.flags ^ h) & 0x03E00000u) == 0) {
            return (entry.object->refCountAndHandle >> 11) == index;
        }
        return false;
    }
};

struct HandleListEntry {
    uint64_t key;
    ObjectRefHandle handle;
    uint32_t flags;
};

struct InvalidHandlePredicate {
    bool operator()(const HandleListEntry& entry) const {
        return !entry.handle.IsValid();
    }
};

template <class T>
class BSTSmallArray {
public:
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        T* heapData;
        T localData[1];
    };
    BSTArrayBase base;

    class Iterator {
    public:
        T* ptr;

        explicit Iterator(T* p) : ptr(p) {}
        Iterator(BSTSmallArray* arr, bool isEnd) {
            if (arr->base.size == 0) {
                ptr = nullptr;
            } else {
                ptr = isEnd ? (arr->Data() + arr->base.size) : arr->Data();
            }
        }
        ~Iterator() {}

        bool operator!=(const Iterator& rhs) const {
            return ptr != rhs.ptr;
        }

        Iterator& operator++() {
            ++ptr;
            return *this;
        }

        T& operator*() const {
            return *ptr;
        }
    };

    __forceinline T* Data() {
        return isLocal ? localData : heapData;
    }

    __forceinline void Clear() {
        if (Data()) {
            base.size = 0;
        }
    }

    template <bool StopOnFirst>
    __forceinline void RemoveIfImpl(InvalidHandlePredicate pred, bool unordered) {
        Iterator it(this, false);
        bool done = false;
        while (!done && it != Iterator(this, true)) {
            if (pred(*it)) {
                if (unordered) {
                    uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
                    uint32_t tailCount = base.size - idx - 1;
                    uint32_t moveCount = (tailCount < 1) ? tailCount : 1;
                    uint32_t srcIdx = base.size - moveCount;
                    BSTArrayBase_MoveItems(&base, Data(), idx, srcIdx, moveCount, sizeof(T));
                    --base.size;
                    it.ptr = (base.size == 0) ? nullptr : (Data() + idx);
                } else {
                    uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
                    if (base.size == 1) {
                        Clear();
                    } else {
                        uint32_t moveCount = base.size - idx - 1;
                        BSTArrayBase_MoveItems(&base, Data(), idx, idx + 1, moveCount, sizeof(T));
                        --base.size;
                    }
                    it.ptr = (base.size == 0) ? nullptr : (Data() + idx);
                }
                if (StopOnFirst) {
                    done = true;
                }
            } else {
                ++it;
            }
        }
    }

    // BSTSmallArray<T, 1>::RemoveIf  // src: reasoned
    void BSTArray_ConditionalRemove(InvalidHandlePredicate pred, bool unordered);
};

template <>
void BSTSmallArray<HandleListEntry>::BSTArray_ConditionalRemove(InvalidHandlePredicate pred, bool unordered) {
    RemoveIfImpl<false>(pred, unordered);
}
}   // namespace f4m_1400a41d0

// @f4 0x1400a4d50
// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<8> >::CopyTo<SubgraphHandle,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:166
namespace f4m_1400a4d50 {
struct SubgraphHandle
{
    SubgraphHandle& operator=(const SubgraphHandle& arOther)
    {
        uiValue = arOther.uiValue;
        return *this;
    }

    uint64_t uiValue;
};

template <class T, class Allocator>
class BSTArray;

template <class T, int N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(this->ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(this->ExtendedBuffer + 8) : *reinterpret_cast<T**>(this->ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(this->ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(this->ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1400a4d50
template <>
template <>
bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8> >::CopyTo<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >(BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&arDestArray), uiCapacity, size, sizeof(SubgraphHandle)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1400a4d50

// @f4 0x1400a4fd0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>::CopyTo<BSTArrayHeapAllocator>   bstobjectarena.h:259
namespace f4m_1400a4fd0 {
class NiAVObject;
class ScrapHeap;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400a4fd0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown1400a4fd0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<NiAVObject*, BSTArrayHeapAllocator>.
class Unknown1400a4fd0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<NiAVObject*,BSTArrayHeapAllocator>::SetSize)
    bool BSTArray_SetSize_2(uint32_t auiSize);

    uint32_t GetSize() const { return size; }
    void Add(NiAVObject* const& item)
    {
        Unknown1400a4fd0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(NiAVObject*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            NiAVObject** pSlot = static_cast<NiAVObject**>(data) + index;
            if (pSlot) {
                *pSlot = item;
            }
        }
    }
    bool SetAllocSize(uint32_t auiSize)
    {
        if (capacity < auiSize) {
            Unknown1400a4fd0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            return BSTArrayBase_SetAllocSize(this, functor, capacity, auiSize, sizeof(NiAVObject*));
        }
        return true;
    }
    NiAVObject*& operator[](uint32_t auiIndex) { return static_cast<NiAVObject**>(data)[auiIndex]; }
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x1400a4fd0
class Unknown1400a4fd0Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        NiAVObject* cBuffer[32];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(NiAVObject** apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        NiAVObject* const& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            NiAVObject** pEnd = pPage->cBuffer + 32;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        NiAVObject** pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        NiAVObject** pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + 32) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    // Copies every object of the arena into arDestArray; false when arDestArray cannot grow.
    bool BSTObjectArena_CopyTo(Unknown1400a4fd0Array& arDestArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    NiAVObject** pCurrAddPos;
    NiAVObject** pCurrHeadPos;
    uint32_t Size;
};

bool Unknown1400a4fd0Arena::BSTObjectArena_CopyTo(Unknown1400a4fd0Array& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.GetSize() >= Size) {
        uint32_t i = 0;
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            arDestArray[i++] = *it;
        }
        arDestArray.BSTArray_SetSize_2(Size);
        bResult = true;
    } else if (arDestArray.SetAllocSize(Size)) {
        uint32_t i = 0;
        uint32_t uiOldSize = arDestArray.GetSize();
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            if (i < uiOldSize) {
                arDestArray[i++] = *it;
            } else {
                arDestArray.Add(*it);
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1400a4fd0

// @f4 0x1400a54d0
// Find<BGSRefAliasInstanceData,<lambda_12f2b8c2b80362612e6ada27899b9452>,BSTArrayHeapAllocator,BGSRefAlias const *>   bstarrayalg.h:197
namespace f4m_1400a54d0 {
uint32_t Find_9(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x10);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(arr) + i * 0x18ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 8) == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_1400a54d0

// @f4 0x1400a5730
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_017f9f11c840b987b9b16f33a4b6212b> >   bstarray.h:700
namespace f4m_1400a5730 {
struct Array_1400a5730
{
    uint32_t flags;             
    uint32_t unk04;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint32_t count;             
    uint32_t unk1c;             

    void* data()
    {
        if (flags & 0x80000000)
            return &unk08;
        return (void*)unk08;
    }
};

struct Element_1400a5730
{
    void* unk00;
    void* unk08;
};

struct Holder_1400a5730
{
    void** unk00;
    void* unk08;
    uint8_t* unk10;
};

void* ExtraLinkedRef_GetReferenceFromData(void* a, void* b, uint8_t c);
void ExtraDataList_SetLinkedRefData(void* a, void* b, void* c, bool d);

int BSTArray_ForEach_6(Array_1400a5730* array, Holder_1400a5730* holder)
{
    Element_1400a5730* begin;
    uint32_t count = array->count;
    if (count == 0) {
        begin = 0;
    } else {
        begin = (Element_1400a5730*)array->data();
    }

    Element_1400a5730* end = 0;
    if (count != 0) {
        end = (Element_1400a5730*)((uint64_t)count * 16 + (uint64_t)array->data());
    }

    while (begin != end) {
        uint8_t flag = *holder->unk10;
        void* result = ExtraLinkedRef_GetReferenceFromData(holder->unk08, begin, flag);
        void* target = *holder->unk00;
        void* ref = begin->unk00;
        ExtraDataList_SetLinkedRefData(target, result, ref, false);
        ++begin;
    }
    return 1;
}
}   // namespace f4m_1400a5730

// @f4 0x1400a57e0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_1b8f107407953355bf2999788a2709b9> >   bstarray.h:700
namespace f4m_1400a57e0 {
struct Elem {
    void* record;
    uint64_t extra;
};

struct Arr {
    uint32_t flags;
    uint32_t pad0;
    void* data;
    uint64_t pad1;
    uint32_t count;
    uint32_t pad2;
};

struct Handler {
    void* lookup;
    void* table;
};

struct Big {
    uint8_t pad[0x100];
    void* field100;
};

struct Ctx {
    Handler* handler;
    void* search;
    uint8_t* flagByte;
};

void* ExtraLinkedRef_GetReferenceFromData(void* a, Elem* e, uint8_t b);
void* ExtraDataList_GetLinkedRef(void* a, void* b, bool c);
void ExtraDataList_RemoveLinkedRefChild(void* a, uint32_t* b, void* c);

int FUN_0x1400a57e0(Arr* arr, Ctx* ctx)
{
    uint32_t n = arr->count;
    Elem* begin;
    if (n == 0) {
        begin = 0;
    } else if ((arr->flags & 0x80000000u) != 0) {
        begin = (Elem*)((char*)arr + 8);
    } else {
        begin = (Elem*)arr->data;
    }

    Elem* end = 0;
    if (n != 0) {
        void* base;
        if ((arr->flags & 0x80000000u) != 0) {
            base = (char*)arr + 8;
        } else {
            base = arr->data;
        }
        end = (Elem*)((char*)base + (size_t)n * sizeof(Elem));
    }

    for (Elem* it = begin; it != end; ++it) {
        void* p1 = ExtraLinkedRef_GetReferenceFromData(ctx->search, it, *ctx->flagByte);
        void* rec = it->record;
        Handler* h = ctx->handler;
        if (p1 != 0) {
            void* p2 = ExtraDataList_GetLinkedRef(h->lookup, rec, true);
            if (p2 != p1) {
                uint32_t v = *(uint32_t*)h->table;
                Big* big = (Big*)p1;
                ExtraDataList_RemoveLinkedRefChild(big->field100, &v, rec);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1400a57e0

// @f4 0x1400a58c0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_348cf5dae9c0627ccbbeaa51111ca55f> >   bstarray.h:700
namespace f4m_1400a58c0 {
namespace BSContainer {
enum ForEachResult : int32_t {
    kStop = 0,
    kContinue = 1
};
}

class TESObjectREFR;
struct LinkedRefSearchFunctor;

struct ExtraLinkedRef {
    struct LinkedRef {
        void* reference;
        void* keyword;
    };

protected:
    friend struct LinkedRefSearchFunctor;
    TESObjectREFR* GetReferenceFromData(const LinkedRef& entry, bool warn) const;
};

struct LinkedRefSearchData {
    bool* found;
    TESObjectREFR* wanted;
    void** outReference;
};

struct LinkedRefSearchFunctor {
    LinkedRefSearchData* data;
    const ExtraLinkedRef* owner;
    const bool* warn;

    BSContainer::ForEachResult operator()(const ExtraLinkedRef::LinkedRef& entry) const {
        TESObjectREFR* ref = owner->GetReferenceFromData(entry, *warn);
        LinkedRefSearchData* searchData = data;
        if (ref == searchData->wanted) {
            if (searchData->outReference != 0) {
                *searchData->outReference = entry.reference;
            }
            *searchData->found = true;
        }
        return *searchData->found ? BSContainer::kStop : BSContainer::kContinue;
    }
};

template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        if ((capacity & 0x80000000u) != 0) {
            return local;
        }
        return heap;
    }

    uint32_t capacity;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() {
        if (size == 0) {
            return 0;
        }
        return static_cast<T*>(Allocator::GetData());
    }

    T* end() {
        if (size == 0) {
            return 0;
        }
        return static_cast<T*>(Allocator::GetData()) + size;
    }

    BSContainer::ForEachResult BSTArray_ForEach(const LinkedRefSearchFunctor& functor);
};

BSContainer::ForEachResult BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >::BSTArray_ForEach(
    const LinkedRefSearchFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (ExtraLinkedRef::LinkedRef* it = begin(), *last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1400a58c0

// @f4 0x1400a59e0
// BSTArray<ExtraLinkedRefChildren::LinkedRefChild,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_64c9473d54c8767e8b6b0757952d36aa> >   bstarray.h:700
namespace f4m_1400a59e0 {
struct Entry
{
    void* object;
    uint64_t metadata;
};
struct EntryArray
{
    uint32_t capacityAndFlags;
    union
    {
        Entry localEntry;
        Entry* allocation;
    };
    uint32_t count;

    Entry* Data()
    {
        return capacityAndFlags & 0x80000000u ? &localEntry : allocation;
    }
};
struct Visitor;
uint32_t lambda_64c9473d_op_call(Visitor* visitor, Entry* entry);

uint32_t BSTArray_ForEach_7(EntryArray* entries, Visitor* visitor)
{
    Entry* current = entries->count == 0 ? 0 : entries->Data();
    Entry* end = 0;
    if (entries->count != 0)
        end = entries->Data() + entries->count;
    uint32_t result = 1;
    for (; current != end; ++current)
    {
        result = lambda_64c9473d_op_call(visitor, current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1400a59e0

// @f4 0x1400a5a80
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_6accfa94dddaab559c59ff1ef4274289> >   bstarray.h:700
namespace f4m_1400a5a80 {
struct Target_1400a5a80;
struct Lookup_1400a5a80;

// An entry of the array: sixteen bytes.
struct Entry_1400a5a80
{
    uint64_t unk00;
    uint64_t unk08;
};

// A small array: capacity word with the inline flag, inline storage or heap block, then the count.
struct SmallArray_1400a5a80
{
    uint32_t capacityAndStorage; // 0x00
    uint32_t unk04;              // 0x04
    union
    {
        void* heapEntries;
        uint64_t inlineStorage[2];
    };                           // 0x08
    uint32_t count;              // 0x18

    Entry_1400a5a80* begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (Entry_1400a5a80*)inlineStorage;
        return (Entry_1400a5a80*)heapEntries;
    }

    Entry_1400a5a80* end()
    {
        if (!count)
            return 0;
        Entry_1400a5a80* entries;
        if (capacityAndStorage & 0x80000000)
            entries = (Entry_1400a5a80*)inlineStorage;
        else
            entries = (Entry_1400a5a80*)heapEntries;
        return entries + count;
    }
};

struct Resolved_1400a5a80
{
    uint8_t unk00[0x100];
    void* unk100;
};

struct Context_1400a5a80
{
    Target_1400a5a80** target; // 0x00
    Lookup_1400a5a80* lookup;  // 0x08
    uint8_t* mode;             // 0x10
};

Resolved_1400a5a80* ExtraLinkedRef_GetReferenceFromData(Lookup_1400a5a80* lookup, Entry_1400a5a80* entry, uint8_t mode);
uint32_t* TESObjectREFR_GetHandle(Target_1400a5a80* target, uint32_t* handle);
void ExtraDataList_RemoveLinkedRefChild(void* owner, uint32_t* handle, uint32_t flags);

int BSTArray_ForEach_8(SmallArray_1400a5a80* self, Context_1400a5a80* context)
{
    Entry_1400a5a80* it = self->begin();
    Entry_1400a5a80* end = self->end();
    for (; it != end; ++it)
    {
        Resolved_1400a5a80* resolved = ExtraLinkedRef_GetReferenceFromData(context->lookup, it, *context->mode);
        Target_1400a5a80** targetSlot = context->target;
        if (resolved)
        {
            void* owner = resolved->unk100;
            uint32_t handle;
            ExtraDataList_RemoveLinkedRefChild(owner, TESObjectREFR_GetHandle(*targetSlot, &handle), 0);
        }
    }
    return 1;
}
}   // namespace f4m_1400a5a80

// @f4 0x1400a5c10
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_ca04d69610962c7441a44849833166ed> >   bstarray.h:700
namespace f4m_1400a5c10 {
struct Target_1400a5a80;
struct Lookup_1400a5a80;

// An entry of the array: sixteen bytes.
struct Entry_1400a5a80
{
    uint64_t unk00;
    uint64_t unk08;
};

// A small array: capacity word with the inline flag, inline storage or heap block, then the count.
struct SmallArray_1400a5c10
{
    uint32_t capacityAndStorage; // 0x00
    uint32_t unk04;              // 0x04
    union
    {
        void* heapEntries;
        uint64_t inlineStorage[2];
    };                           // 0x08
    uint32_t count;              // 0x18

    Entry_1400a5a80* begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (Entry_1400a5a80*)inlineStorage;
        return (Entry_1400a5a80*)heapEntries;
    }

    Entry_1400a5a80* end()
    {
        if (!count)
            return 0;
        Entry_1400a5a80* entries;
        if (capacityAndStorage & 0x80000000)
            entries = (Entry_1400a5a80*)inlineStorage;
        else
            entries = (Entry_1400a5a80*)heapEntries;
        return entries + count;
    }
};

struct Resolved_1400a5a80
{
    uint8_t unk00[0x100];
    void* unk100;
};

struct Context_1400a5c10
{
    Target_1400a5a80** target; // 0x00
    Lookup_1400a5a80* lookup;  // 0x08
    uint8_t* mode;             // 0x10
};

Resolved_1400a5a80* ExtraLinkedRef_GetReferenceFromData(Lookup_1400a5a80* lookup, Entry_1400a5a80* entry, uint8_t mode);
uint32_t* TESObjectREFR_GetHandle(Target_1400a5a80* target, uint32_t* handle);
void ExtraDataList_AddLinkedRefChild(void* owner, uint32_t* handle, uint64_t value);

int BSTArray_ForEach_9(SmallArray_1400a5c10* self, Context_1400a5c10* context)
{
    Entry_1400a5a80* it = self->begin();
    Entry_1400a5a80* end = self->end();
    for (; it != end; ++it)
    {
        Resolved_1400a5a80* resolved = ExtraLinkedRef_GetReferenceFromData(context->lookup, it, *context->mode);
        uint64_t value = it->unk00;
        Target_1400a5a80** targetSlot = context->target;
        if (resolved)
        {
            void* owner = resolved->unk100;
            uint32_t handle;
            ExtraDataList_AddLinkedRefChild(owner, TESObjectREFR_GetHandle(*targetSlot, &handle), value);
        }
    }
    return 1;
}
}   // namespace f4m_1400a5c10

// @f4 0x1400a5ce0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_f18c530fb7bdbdde52df5004e472dc83> >   bstarray.h:700
namespace f4m_1400a5ce0 {
struct Entry_1400a5ce0
{
    uint64_t key;
    uint64_t value;
};

struct EntryList_1400a5ce0
{
    uint32_t capacityAndFlags;      // 0x00
    uint32_t pad04;
    union
    {
        Entry_1400a5ce0 local[1];   // 0x08
        Entry_1400a5ce0* heap;
    } storage;
    uint32_t size;                  // 0x18

    Entry_1400a5ce0* data()
    {
        return (capacityAndFlags & 0x80000000) ? storage.local : storage.heap;
    }
    Entry_1400a5ce0* begin() { return size == 0 ? 0 : data(); }
    Entry_1400a5ce0* end() { return size == 0 ? 0 : data() + size; }
};

struct Source_1400a5ce0
{
    char pad[0x100];
    void* target;
};

struct Context_1400a5ce0
{
    void* first;            // 0x00
    void* second;           // 0x08
    uint8_t* flag;          // 0x10
};

Source_1400a5ce0* ExtraLinkedRef_GetReferenceFromData(void* owner, Entry_1400a5ce0* entry, uint32_t flag);
void* TESObjectREFR_GetHandle(void* owner, void* tmp);
void ExtraDataList_AddLinkedRefChild(void* target, void* value, uint64_t key);

int BSTArray_ForEach_5(EntryList_1400a5ce0* list, Context_1400a5ce0* ctx)
{
    Entry_1400a5ce0* it = list->begin();
    Entry_1400a5ce0* last = list->end();
    for (; it != last; ++it)
    {
        Source_1400a5ce0* src = ExtraLinkedRef_GetReferenceFromData(ctx->second, it, *ctx->flag);
        uint64_t key = it->key;
        void* first = ctx->first;
        if (src)
        {
            char tmp[8];
            void* target = src->target;
            void* v = TESObjectREFR_GetHandle(*(void**)first, tmp);
            ExtraDataList_AddLinkedRefChild(target, v, key);
        }
    }
    return 1;
}
}   // namespace f4m_1400a5ce0

// @f4 0x1400a5db0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_fd7f5e64f338004bc8004a46cf42557e> >   bstarray.h:700
namespace f4m_1400a5db0 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

struct BGSKeyword;     // src: PDB 1.10.155
struct TESObjectREFR;  // src: PDB 1.10.155
struct ExtraDataList;  // src: PDB 1.10.155

// One linked-reference entry.  src: PDB 1.10.155 ExtraLinkedRef::LinkedRef
struct LinkedRef {
    BGSKeyword* pKeyword;  // +0x00
    char pad[8];           // +0x08
};

// A 4-byte typed reference handle.  src: PDB 1.10.155
struct RefHandle {
    unsigned int iBits;
};

// The closure captured by the cleanup lambda.  src: PDB 1.10.155
struct ForEachLambda {
    struct OwnerInfo* arFunc;  // +0x00
    void* context;             // +0x08
    const bool* abWarn;        // +0x10
};

struct OwnerInfo {
    TESObjectREFR* apOwner;  // +0x00
};

struct TESObjectREFR {
    char pad[0x100];
    ExtraDataList* spExtraList;  // +0x100
};

// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16>>  src: PDB 1.10.155
struct LinkedRefArray {
    unsigned int flags;  // +0x00, bit 0x80000000 selects the internal buffer
    unsigned int pad0;   // +0x04
    union {
        LinkedRef* pExternal;   // +0x08
        LinkedRef internal[1];  // +0x08, 16 bytes of inline storage
    };
    unsigned int size;  // +0x18
    unsigned int pad1;  // +0x1C

    LinkedRef* data()
    {
        return (flags & 0x80000000u) ? internal : pExternal;
    }

    LinkedRef* begin()
    {
        if (size == 0)
            return nullptr;
        return (flags & 0x80000000u) ? internal : pExternal;
    }

    LinkedRef* end()
    {
        LinkedRef* p = nullptr;
        if (size != 0)
            p = data() + size;
        return p;
    }
};

extern TESObjectREFR* ExtraLinkedRef_GetReferenceFromData(void* context, const LinkedRef* ref, bool warn);
extern bool ExtraLinkedRef_IsTransientLinkedRefKeyword(BGSKeyword* keyword);
extern RefHandle* TESObjectREFR_GetHandle(TESObjectREFR* ref, RefHandle* out);
extern void ExtraDataList_RemoveLinkedRefChild(ExtraDataList* pExtraList, RefHandle* handle, void* arg);
extern void ExtraDataList_RemovePromotedRefOwner(ExtraDataList* pExtraList, TESObjectREFR* owner);

// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_fd7f5e64f338004bc8004a46cf42557e> >  // src: PC_PDB_2019 0x1400a5db0
BSContainer::ForEachResult BSTArray_ForEach_2(LinkedRefArray* pArray, const ForEachLambda* functor)
{
    for (LinkedRef* it = pArray->begin(), *itEnd = pArray->end(); it != itEnd; ++it)
    {
        TESObjectREFR* ref = ExtraLinkedRef_GetReferenceFromData(functor->context, it, *functor->abWarn);
        OwnerInfo* arFunc = functor->arFunc;
        if (ref != nullptr)
        {
            if (!ExtraLinkedRef_IsTransientLinkedRefKeyword(it->pKeyword))
            {
                ExtraDataList* pExtraList = ref->spExtraList;
                RefHandle handle;
                RefHandle* pHandle = TESObjectREFR_GetHandle(arFunc->apOwner, &handle);
                ExtraDataList_RemoveLinkedRefChild(pExtraList, pHandle, nullptr);
            }
            ExtraDataList_RemovePromotedRefOwner(ref->spExtraList, arFunc->apOwner);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1400a5db0

// @f4 0x1400a5ea0
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_8163010ace57373dc5b2bc2f0e1f92e0> >   bgsobjectinstanceextra.h:175
namespace f4m_1400a5ea0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData(object, &holderPtr);
}
}   // namespace f4m_1400a5ea0

// @f4 0x1400a5ed0
// BGSObjectInstanceExtra::ForEachMod<<lambda_71801754efc2e7b5be0f11fa51f39205> >   bgsobjectinstanceextra.h:162
namespace f4m_1400a5ed0 {
void BGSObjectInstanceExtra_ForEachModIndexData(void* object, void*& value);

void BGSObjectInstanceExtra_ForEachMod(void* object, void* value)
{
    void* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData(object, copy);
}
}   // namespace f4m_1400a5ed0

// @f4 0x1400a5ef0
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_1460dde6f5dbefdd71e5555a266ad00f> >   bgsobjectinstanceextra.h:144
namespace f4m_1400a5ef0 {
// src: reasoned names for the form flags and mod index records
class TESForm
{
public:
    virtual ~TESForm();

    struct SourceFiles* sourceFiles;
    unsigned int formFlags;

    bool IsDeleted() const
    {
        return (formFlags & (1u << 7)) != 0;
    }

    bool IsPlayable() const
    {
        return (formFlags & (1u << 4)) != 0;
    }
};

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm
{};
}
}

struct ModIndexData
{
    unsigned int formID;
    unsigned short index;
    bool disabled;
};

// src: reasoned names for the data buffer's block directory
struct BSDataBufferHeapAllocator
{
    const unsigned char* buffer;
    unsigned int directoryOffset;
};

template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer : public Allocator
{
    struct BlockInfo
    {
        unsigned int offset : 24;
        unsigned int type : 8;
    };

public:
    unsigned int GetBlock(unsigned int type, const ModIndexData*& entries) const
    {
        if (this->buffer)
        {
            const BlockInfo* block = reinterpret_cast<const BlockInfo*>(this->buffer + this->directoryOffset);
            if (block)
            {
                unsigned int offset = 0;
                for (unsigned int blockIndex = 0; blockIndex < BlockCount; ++blockIndex, ++block)
                {
                    unsigned char blockType = static_cast<unsigned char>(block->type);
                    if (blockType == type)
                    {
                        entries = reinterpret_cast<const ModIndexData*>(this->buffer + offset);
                        return block->offset / sizeof(ModIndexData);
                    }
                    if (blockType == 0xFF)
                        break;
                    offset += block->offset;
                }
            }
        }

        entries = nullptr;
        return 0;
    }
};

// src: PC_PDB_2019 0x1400a5ef0
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    unsigned int type;
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(unsigned int formID);

    template <class Functor>
    void ForEachModIndexData(const Functor& arFunctor) const;

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

// src: reasoned names for the captured mod search state
struct ModSearchResult
{
    BGSMod::Attachment::Mod** mod;
};

struct ModSearch
{
    const bool* excludeDeleted;
    const ModSearchResult* result;
};

struct FindModIndexFunctor
{
    const ModSearch* search;

    int operator()(BGSMod::Attachment::Mod* mod, const ModIndexData& entry) const
    {
        const ModSearch& context = *search;
        if (entry.disabled || (*context.excludeDeleted && mod->IsDeleted()))
            return true;

        const ModSearchResult* result = context.result;
        if (mod->IsPlayable())
            *result->mod = mod;

        return *result->mod == nullptr;
    }
};

// src: PC_PDB_2019 0x1400a5ef0
template <>
void BGSObjectInstanceExtra::ForEachModIndexData(const FindModIndexFunctor& arFunctor) const
{
    if (pValues)
    {
        const ModIndexData* entries;
        unsigned int count = pValues->GetBlock(0, entries);
        for (unsigned int index = 0; index < count; ++index, ++entries)
        {
            BGSMod::Attachment::Mod* mod = GetModFromID(entries->formID);
            if (mod && !arFunctor(mod, *entries))
                break;
        }
    }
}
}   // namespace f4m_1400a5ef0

// @f4 0x1400a5ff0
// ExtraLinkedRef::ForEachPair<<lambda_003bac73af97e0c12dd9518c467834d5> >   extradataobjects.h:1302
namespace f4m_1400a5ff0 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void BSTArray_ForEach_10(TraversalCollection* collection, TraversalContext* context);

void ExtraLinkedRef_ForEachPair(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    BSTArray_ForEach_10(collection, &context);
}
}   // namespace f4m_1400a5ff0

// @f4 0x1400a6020
// ExtraLinkedRef::ForEachPair<<lambda_100f66ebe1e92da3baf0680c048844a3> >   extradataobjects.h:1302
namespace f4m_1400a6020 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void BSTArray_ForEach_5(TraversalCollection* collection, TraversalContext* context);

void ExtraLinkedRef_ForEachPair_2(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    BSTArray_ForEach_5(collection, &context);
}
}   // namespace f4m_1400a6020

// @f4 0x1400a6050
// ExtraLinkedRef::ForEachPair<<lambda_331f88f930668d2875ee2b9192929add> >   extradataobjects.h:1302
namespace f4m_1400a6050 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void BSTArray_ForEach(TraversalCollection* collection, TraversalContext* context);

void ExtraLinkedRef_ForEachPair_3(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    BSTArray_ForEach(collection, &context);
}
}   // namespace f4m_1400a6050

// @f4 0x1400a6080
// ExtraLinkedRef::ForEachPair<<lambda_89605ef705b37a68609f7b72d076466a> >   extradataobjects.h:1302
namespace f4m_1400a6080 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void BSTArray_ForEach_9(TraversalCollection* collection, TraversalContext* context);

void ExtraLinkedRef_ForEachPair_4(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    BSTArray_ForEach_9(collection, &context);
}
}   // namespace f4m_1400a6080

// @f4 0x1400a60b0
// ExtraLinkedRef::ForEachPair<<lambda_92fe58616b6ec060e9992f465f18d4e9> >   extradataobjects.h:1302
namespace f4m_1400a60b0 {
struct Entry_1400a60b0
{
    void* first;
    void* second;
};

struct Group_1400a60b0
{
    char pad00[0x18];
    uint32_t flags;                 // 0x18
    uint32_t pad1c;
    union { Entry_1400a60b0 inlineEntries[1]; Entry_1400a60b0* heapEntries; char storage[0x10]; };   // 0x20
    uint32_t count;                 // 0x30

    Entry_1400a60b0* data() { return (flags & 0x80000000) ? inlineEntries : heapEntries; }
    Entry_1400a60b0* begin() { return count == 0 ? 0 : data(); }
    Entry_1400a60b0* end() { return count == 0 ? 0 : data() + count; }

    void ExtraLinkedRef_ForEachPair_5(void** target, bool flag);
};

void* ExtraLinkedRef_GetReferenceFromData(Group_1400a60b0* group, Entry_1400a60b0* entry, bool flag);
void ExtraDataList_SetLinkedRefData(void* a, void* b, void* c, bool d);

void Group_1400a60b0::ExtraLinkedRef_ForEachPair_5(void** target, bool flag)
{
    Entry_1400a60b0* it = begin();
    Entry_1400a60b0* last = end();
    for (; it != last; ++it)
    {
        void* resolved = ExtraLinkedRef_GetReferenceFromData(this, it, flag);
        ExtraDataList_SetLinkedRefData(*target, resolved, it->first, false);
    }
}
}   // namespace f4m_1400a60b0

// @f4 0x1400a6170
// ExtraLinkedRef::ForEachPair<<lambda_b8a9239f0dc10f4c940b28879fa48fae> >   extradataobjects.h:1302
namespace f4m_1400a6170 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void BSTArray_ForEach_2(TraversalCollection* collection, TraversalContext* context);

void ExtraLinkedRef_ForEachPair_6(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    BSTArray_ForEach_2(collection, &context);
}
}   // namespace f4m_1400a6170

// @f4 0x1400a61a0
// ExtraLinkedRef::ForEachPair<<lambda_edce3baf5bb0750798d3679aec8c0637> >   extradataobjects.h:1302
namespace f4m_1400a61a0 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void BSTArray_ForEach_8(TraversalCollection* collection, TraversalContext* context);

void ExtraLinkedRef_ForEachPair_7(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    BSTArray_ForEach_8(collection, &context);
}
}   // namespace f4m_1400a61a0

// @f4 0x1400a6530
// BSTBTreePolicy<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandl   bstbtree.h:531
namespace f4m_1400a6530 {
namespace ReferenceHandleSet {
typedef unsigned Key;
struct Entry {
  Key key;
  Entry() : key(0) {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[8];
  TreeNode *children[9];
  unsigned size;
  void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode();
  bool BSTBTreePolicy_InsertEntry(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 8) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode();
  if (hi < 4) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 3);
    unsigned n = 3 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 4, node->keys + 4, sizeof(Key) * 4);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 4, node->children + 5,
             sizeof(TreeNode *) * 4);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 4;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 4);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, 5, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 4)
      right->BSTBTreePolicy_MoveToNode(dest, node, 4 + dest, 4 - dest);
  }
  node->size = 4;
  right->size = 4;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace ReferenceHandleSet
}   // namespace f4m_1400a6530

// @f4 0x1400a6a50
// IsInArray<BGSRefAliasInstanceData,<lambda_12f2b8c2b80362612e6ada27899b9452>,BSTArrayHeapAllocator,BGSRefAlias const *>   bstarrayalg.h:305
namespace f4m_1400a6a50 {
bool IsInArray_3(const void* arr, const uint64_t* key)
{
    const uint8_t* base = static_cast<const uint8_t*>(arr);
    uint32_t size = *reinterpret_cast<const uint32_t*>(base + 0x10);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(base) + i * 0x18ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 8) == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1400a6a50

// @f4 0x1400aa420
// `anonymous namespace'::ForEachLinkedRefChildFunctor::ForEachLinkedRefChildFunctor   extradatalist.cpp:242
namespace f4m_1400aa420 {
void* ForEachLinkedRefChildFunctor_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1400aa420

// @f4 0x1400aa490
// ExtraLinkedRefChildren::LinkedRefChild::LinkedRefChild   extradataobjects.h:1340
namespace f4m_1400aa490 {
// src: REASONED initializes a value field and copies a dword from the caller-provided source.
uint8_t* InitializeValueAt0AndDwordAt8(uint8_t* fields, uint64_t value, const uint32_t* source) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint32_t*>(fields + 8) = source[0];
    return fields;
}
}   // namespace f4m_1400aa490

// @f4 0x1400aa4a0
// `anonymous namespace'::LinkedRefFinder::LinkedRefFinder   extradatalist.cpp:9268
namespace f4m_1400aa4a0 {
extern "C" char DAT_142c52c80;

struct LinkedRefFinderCtor {
    void* vtable;
    void* unk08;
    void* unk10;

    LinkedRefFinderCtor* LinkedRefFinder_ctor(void* p);
};

LinkedRefFinderCtor* LinkedRefFinderCtor::LinkedRefFinder_ctor(void* p)
{
    vtable = &DAT_142c52c80;
    unk08 = 0;
    unk10 = p;
    return this;
}
}   // namespace f4m_1400aa4a0

// @f4 0x1400abb50
// BGSDecalGroup::~BGSDecalGroup   bgsdecalmanager.h:498
namespace f4m_1400abb50 {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Holder {
    uint8_t pad0[8];
    PtrArr arrA;
    PtrArr arrB;
};

void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

static inline void ClearArr(PtrArr* a)
{
    if (a->data != 0)
    {
        a->Deallocate();
        a->size = 0;
    }
}

static inline void DestroyArr(PtrArr* a)
{
    ClearArr(a);
    BSTArrayBase_dtor(a);
    BSTArrayHeapAllocator_dtor(a);
}

void BGSDecalGroup_dtor(Holder* h)
{
    ClearArr(&h->arrA);
    DestroyArr(&h->arrB);
    DestroyArr(&h->arrA);
}
}   // namespace f4m_1400abb50

// @f4 0x1400acfa0
// REFR_LIGHT::operator=
namespace f4m_1400acfa0 {
struct RefCounted {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        T* oldPtr = ptr;
        T* newPtr = rhs.ptr;
        if (oldPtr != newPtr) {
            if (newPtr) {
                _InterlockedIncrement(&newPtr->refCount);
            }
            ptr = newPtr;
            if (oldPtr) {
                long count = _InterlockedDecrement(&oldPtr->refCount);
                if (count == 0)
                    oldPtr->Vfn8();
            }
        }
        return *this;
    }
    T* ptr;
};

struct PairObj {
    BSTSmartPointer<RefCounted> a;
    BSTSmartPointer<RefCounted> b;
    uint32_t c;

    PairObj& REFR_LIGHT_op_assign(const PairObj& rhs);
};

PairObj& PairObj::REFR_LIGHT_op_assign(const PairObj& rhs) {
    a = rhs.a;
    b = rhs.b;
    c = rhs.c;
    return *this;
}
}   // namespace f4m_1400acfa0

// @f4 0x1400ad3e0
// BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>::operator void (__cdecl*)(void)   bstsmartpointer.h:264
namespace f4m_1400ad3e0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderPtr {
    void* ptr;
};

void* BSTSmartPointer_op_convert(HolderPtr* self)
{
    return !self->ptr ? nullptr : (void*)&BSTSmartPointerPrivate_IfHelperDummy;
}
}   // namespace f4m_1400ad3e0

// @f4 0x1400ad400
// BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>::operator void (__cdecl*)(void)   bstsmartpointer.h:264
namespace f4m_1400ad400 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderPtr2 {
    void* ptr;
};

void* BSTSmartPointer_op_convert_2(HolderPtr2* self)
{
    return !self->ptr ? nullptr : (void*)&BSTSmartPointerPrivate_IfHelperDummy;
}
}   // namespace f4m_1400ad400

// @f4 0x1400ad420
// BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>::operator void (__cdecl*)(void)   bstsmartpointer.h:264
namespace f4m_1400ad420 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderPtr3 {
    void* ptr;
};

void* BSTSmartPointer_op_convert_3(HolderPtr3* self)
{
    return !self->ptr ? nullptr : (void*)&BSTSmartPointerPrivate_IfHelperDummy;
}
}   // namespace f4m_1400ad420

// @f4 0x1400ad810
// `anonymous namespace'::LinkedRefFinder::operator()   extradatalist.cpp:9273
namespace f4m_1400ad810 {
class BGSKeyword;

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

class TESObjectREFR {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject handleRef;
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    const unsigned int* Addr() const { return &handle.value; }
    Handle handle;
};

class BGSRefAlias {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetLinkedRef(BGSKeyword* kw) const;
};

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : ptr(0) {}
    ~SmartPtr_14000ac90() {
        if (ptr) {
            BSHandleRefObject* ref = &ptr->handleRef;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
    TESObjectREFR* ptr;
};

extern bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& out);

struct Functor {
    uint64_t pad00;
    TESObjectREFR* outRef;
    BGSKeyword* keyword;
};

static __forceinline uint32_t ResolveAndStore(const unsigned int* h, Functor* self) {
    SmartPtr_14000ac90 sp;
    ResolveHandle_14000ac90(h, sp);
    self->outRef = sp.ptr;
    return (sp.ptr == 0) ? 1 : 0;
}

extern "C" uint32_t LinkedRefFinder_op_call(Functor* self, const BGSRefAlias* alias) {
    return ResolveAndStore(alias->GetLinkedRef(self->keyword).Addr(), self);
}
}   // namespace f4m_1400ad810

// @f4 0x1400ad8a0
// `anonymous namespace'::SearchLinkedRefChildrenFunctor::operator()   extradatalist.cpp:9469
namespace f4m_1400ad8a0 {
class Functor_1400ad8a0
{
public:
    virtual void v0();
    virtual int SearchLinkedRefChildrenFunctor_op_call(void* parent, void* child) throw();

    void* target;       // 0x08
    void* current;      // 0x10
    void* found;        // 0x18
};

int Functor_1400ad8a0::SearchLinkedRefChildrenFunctor_op_call(void* parent, void* child) throw()
{
    int result = 1;
    if (parent == target) {
        void* held = current;
        if (held == child)
            current = 0;
        else if (!held) {
            found = child;
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_1400ad8a0

// @f4 0x1400ad8d0
// `anonymous namespace'::VoiceTypeFinder::operator()   extradatalist.cpp:15114
namespace f4m_1400ad8d0 {
extern "C" void* BGSRefAlias_GetForcedVoiceType(void* input);

// src: reasoned name
uint32_t StoreResolvedPointerAndCheckNull(void** slots, void* input)
{
    void* resolved = BGSRefAlias_GetForcedVoiceType(input);
    slots[1] = resolved;
    return resolved == 0;
}
}   // namespace f4m_1400ad8d0

// @f4 0x1400ad8f8
// ??_ENonActorMagicCaster@@WBI@EAAPEAXI@Z
namespace f4m_1400ad8f8 {
struct NonActorMagicCasterPrimaryBase_1400ad8f8 {
    virtual ~NonActorMagicCasterPrimaryBase_1400ad8f8();
    char pad[0x10];
};

struct NonActorMagicCasterSecondaryBase_1400ad8f8 {
    virtual ~NonActorMagicCasterSecondaryBase_1400ad8f8();
};

class NonActorMagicCaster : public NonActorMagicCasterPrimaryBase_1400ad8f8, public NonActorMagicCasterSecondaryBase_1400ad8f8 {
public:
    // src: RTTI 0x1400ad8f8
    virtual ~NonActorMagicCaster();
};


template <class T>
void InstantiateVtable_1400ad8f8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1400ad8f8<NonActorMagicCaster>();
}   // namespace f4m_1400ad8f8

// @f4 0x1400ada30
// BSSimpleList<Crime *>::`scalar deleting destructor'
namespace f4m_1400ada30 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSSimpleList_dtor_2(void* object);

void* BSSimpleList_scalar_deleting_destructor_4(void* object, unsigned int flags)
{
    BSSimpleList_dtor_2(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ada30

// @f4 0x1400ade90
// BSCurrent::ActionArray::`scalar deleting destructor'
namespace f4m_1400ade90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCurrent_ActionArray_dtor(void* object);

void* BSCurrent_ActionArray_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BSCurrent_ActionArray_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ade90

// @f4 0x1400adef0
// BGSDecalGroup::`scalar deleting destructor'
namespace f4m_1400adef0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSDecalGroup_dtor(void* object);

void* BGSDecalGroup_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BGSDecalGroup_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400adef0

// @f4 0x1400ae090
// DoorTeleportData::`scalar deleting destructor'
namespace f4m_1400ae090 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void DoorTeleportData_dtor(void* object);

void* DoorTeleportData_scalar_deleting_destructor(void* object, unsigned int flags)
{
    DoorTeleportData_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ae090

// @f4 0x1400afc80
// ExtraRadioData::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400afc80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRadioData_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400afc80
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b0540
// `anonymous namespace'::LinkedRefFinder::`scalar deleting destructor'
namespace f4m_1400b0540 {
struct AliasFunctorVTable;

struct AliasFunctor
{
    const AliasFunctorVTable* vtable;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const AliasFunctorVTable DAT_142c51f78;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

AliasFunctor* LinkedRefFinder_scalar_deleting_destructor(AliasFunctor* functor, uint32_t deletionFlags)
{
    functor->vtable = &DAT_142c51f78;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, functor, false);
    }
    return functor;
}
}   // namespace f4m_1400b0540

// @f4 0x1400b0590
// MapMarkerData::`scalar deleting destructor'
namespace f4m_1400b0590 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void MapMarkerData_dtor(void* object);

void* MapMarkerData_scalar_deleting_destructor(void* object, unsigned int flags)
{
    MapMarkerData_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400b0590

// @f4 0x1400b24b0
// ExtraActivateText::CompareImpl   extradataobjects.h:3772
namespace f4m_1400b24b0 {
class ExtraActivateText : public BSExtraData
{
public:
    bool ExtraActivateText_CompareImpl(const BSExtraData& other) const;
private:
    const char* activateText;
};

bool ExtraActivateText::ExtraActivateText_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraActivateText&>(other).activateText != activateText;
}
}   // namespace f4m_1400b24b0

// @f4 0x1400b24f0
// BSTArray<FACTION_RANK,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1400b24f0 {
struct Holder16 {
    void* data;
};

void BSTArray_ConstructDefaultItems_4(Holder16* holder, uint32_t index, uint32_t count)
{
    uint8_t* p = (uint8_t*)holder->data + (uint64_t)index * 16;
    if (count) {
        uint64_t n = count;
        do {
            if (p) {
                *(uint64_t*)p = 0;
                p[8] = 0;
            }
            p += 16;
        } while (--n);
    }
}
}   // namespace f4m_1400b24f0

// @f4 0x1400b25f0
// BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1400b25f0 {
void BGSObjectInstance_ctor(void* item, uint32_t unused1, uint32_t unused2);

struct Item16
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner16
{
    Item16* items;
};

void BSTArray_ConstructDefaultItems_8(Owner16* owner, uint32_t index, uint32_t count)
{
    Item16* item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item)
            BGSObjectInstance_ctor(item, 0, 0);
        ++item;
    }
}
}   // namespace f4m_1400b25f0

// @f4 0x1400b2d60
// ExtraMissingRefIDs::GetActivateParentData   extradataobjects.h:2898
namespace f4m_1400b2d60 {
// src: reasoned name
bool FindValueForKey(const void* table, uint32_t key, uint32_t* value)
{
    typedef uint32_t Entry[2];

    const uint8_t* bytes = static_cast<const uint8_t*>(table);
    const uint32_t count = *reinterpret_cast<const uint32_t*>(bytes + 0x28);
    bool found = false;

    for (uint32_t index = 0; index < count; ++index) {
        const Entry* entries;
        if (*reinterpret_cast<const uint32_t*>(bytes + 0x18) & 0x80000000u)
            entries = reinterpret_cast<const Entry*>(bytes + 0x20);
        else
            entries = *reinterpret_cast<const Entry* const*>(bytes + 0x20);

        const uint32_t entryIndex = index;
        if (entries[index][0] == key) {
            index = count;
            found = true;
            *value = entries[entryIndex][1];
        }
    }

    return found;
}
}   // namespace f4m_1400b2d60

// @f4 0x1400b3810
// RefrInteraction::QActorHandle   refrinteraction.h:75
namespace f4m_1400b3810 {
// RefrInteraction_QActorHandle: returns the 32-bit handle at +0x10 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1400b3810 {
    Handle_1400b3810(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1400b3810 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint32_t handle;  // 10

    Handle_1400b3810 RefrInteraction_QActorHandle();
};

Handle_1400b3810 Object_1400b3810::RefrInteraction_QActorHandle()
{
    return Handle_1400b3810(handle);
}
}   // namespace f4m_1400b3810

// @f4 0x1400b39c0
// BGSLocalizedString::QEmptyString   bgslocalizedstring.h:83
namespace f4m_1400b39c0 {
extern int DAT_1458d0698;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d0690[];
void BGSLocalizedString_ctor(void*, void*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty_3();

void* BGSLocalizedString_QEmptyString()
{
    if ((DAT_1458d0698 & 1) == 0)
    {
        DAT_1458d0698 = DAT_1458d0698 | 1;
        BGSLocalizedString_ctor(DAT_1458d0690, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_3);
    }
    return DAT_1458d0690;
}
}   // namespace f4m_1400b39c0

// @f4 0x1400b4ae0
// BSSimpleList<Crime *>::RemoveAll   bssimplelist.inl:19
namespace f4m_1400b4ae0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_scalar_deleting_destructor_4(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_RemoveAll_6(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            BSSimpleList_scalar_deleting_destructor_4(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_1400b4ae0

// @f4 0x1400b5bd0
// BSTBTreePolicy<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandl   bstbtree.h:291
namespace f4m_1400b5bd0 {
struct BTreeNode
{
    uint32_t key;
    uint8_t unk04[0x1c];
    BTreeNode* child;
    void* value;
    uint8_t unk30[0x38];
    uint32_t count;
    uint8_t unk6C[0x14];
};

struct BTreeSplit
{
    uint32_t key;
    void* value;
};

struct BTreeInsertResult
{
    bool* found;
    int32_t added;
};

class BTree
{
public:
    void* unk00;
    int32_t size;
    int32_t allocated;
    BTreeNode* root;
    BTreeNode* freeList;

    BTreeNode* AllocateNode();
    bool BSTBTreePolicy_SetAtIfNotPresentImpl_2(void* key, void* value);
};

extern BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
extern bool BSTBTreePolicy_InsertEntry(BTree* tree, BTreeNode* node, int32_t* split, BTreeSplit* promoted, void* key, void* value,
                          BTreeInsertResult* result, bool replace);

inline BTreeNode* BTree::AllocateNode()
{
    BTreeNode* node = freeList;
    if (node)
    {
        freeList = node->child;
    }
    else
    {
        node = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(BTreeNode));
        allocated += 8;
    }
    return node;
}

bool BTree::BSTBTreePolicy_SetAtIfNotPresentImpl_2(void* key, void* value)
{
    if (!root)
    {
        BTreeNode* node = AllocateNode();
        node->count = 0;
        root = node;
        node->child = nullptr;
    }
    BTreeNode* oldRoot = root;
    BTreeSplit promoted;
    promoted.key = 0;
    promoted.value = nullptr;
    int32_t split = 0;
    bool found;
    BTreeInsertResult result;
    result.found = &found;
    result.added = 1;
    bool inserted = BSTBTreePolicy_InsertEntry(this, oldRoot, &split, &promoted, key, value, &result, true);
    if (split)
    {
        BTreeNode* node = AllocateNode();
        node->count = 1;
        node->child = oldRoot;
        node->key = promoted.key;
        node->value = promoted.value;
        root = node;
    }
    size += result.added;
    return inserted;
}
}   // namespace f4m_1400b5bd0

// @f4 0x1400b61d0
// BSTArray<FACTION_RANK,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1400b61d0 {
struct FACTION_RANK
{
    FACTION_RANK() throw() : pFaction(0), cRank(0) {}

    void* pFaction;
    int8_t cRank;
};

bool BSTArrayHeapAllocator_Allocate(void* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }
};

// src: PC_PDB_2019 0x1400b61d0
template <>
bool BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (aiNewSize == size)
    {
        ok = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(FACTION_RANK));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(FACTION_RANK));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize >= size)
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_1400b61d0

// @f4 0x1400b6610
// BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1400b6610 {
struct RefCountedObject
{
    virtual void vf0(int);
    long refCount;
};

struct BGSObjectInstance
{
    void* m0;
    RefCountedObject* m8;
};

extern "C" void BSTArray_ConstructDefaultItems_8(void*, uint32_t, uint32_t);
extern "C" void BSTArray_DestructItems_14(void*, uint32_t, uint32_t);
extern "C" bool BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

class BSTArray_BGSObjectInstance : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_SetSize_8(uint32_t aiNewSize);
};

bool BSTArray_BGSObjectInstance::BSTArray_SetSize_8(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        if (data != nullptr)
        {
            if (size != 0)
            {
                BGSObjectInstance* entry = (BGSObjectInstance*)data;
                uint64_t count = size;
                do
                {
                    RefCountedObject* obj = entry->m8;
                    if (obj != nullptr)
                    {
                        if (_InterlockedDecrement(&obj->refCount) == 0)
                        {
                            obj->vf0(1);
                        }
                    }
                    entry++;
                    count--;
                } while (count != 0);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t oldSize = size;
        if (aiNewSize == oldSize)
        {
            result = true;
        }
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
            {
                result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 0x10);
            }
            else
            {
                result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, 0x10);
            }
            if (result)
            {
                BSTArray_ConstructDefaultItems_8(this, size, aiNewSize - size);
            }
        }
        else if (aiNewSize < oldSize)
        {
            BSTArray_DestructItems_14(this, aiNewSize, oldSize - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems_8(this, oldSize, aiNewSize - oldSize);
        }
    }
    if (result)
    {
        size = aiNewSize;
    }
    return result;
}
}   // namespace f4m_1400b6610

// @f4 0x1400b6a30
// ExtraDataList::UnlinkExtra   extradatalist.h:860
namespace f4m_1400b6a30 {
void BSReadWriteLock_LockForWrite( void* lock ) throw();
void BSReadWriteLock_UnlockWrite( void* lock ) throw();
void* BaseExtraList_UnlinkExtra( void* extraList, uint8_t type ) throw();

struct PresenceBitfield  // src: reasoned
{
	uint8_t bits[0x1b];

	bool HasType( uint32_t type ) const
	{
		uint32_t byteIndex = type >> 3;
		if ( byteIndex >= 0x1b )
		{
			return false;
		}
		return ( bits[byteIndex] & ( 1 << ( type & 7 ) ) ) != 0;
	}
};

struct BaseExtraList  // src: reasoned
{
	void* head;
	void* tail;
	PresenceBitfield* presence;

	bool HasType( uint8_t type ) const
	{
		return presence && presence->HasType( type );
	}
};

struct ScopedReadLock  // src: reasoned
{
	void* lock;
	ScopedReadLock( void* l ) : lock( l ) { BSReadWriteLock_LockForWrite( lock ); }
	~ScopedReadLock()
	{
		if ( lock )
		{
			BSReadWriteLock_UnlockWrite( lock );
		}
	}
};

struct ExtraDataHolder  // src: reasoned
{
	void* vftable;
	BaseExtraList extraData;
	uint64_t lockStorage;

	void* ExtraDataList_UnlinkExtra( uint8_t type );  // src: reasoned
};

void* ExtraDataHolder::ExtraDataList_UnlinkExtra( uint8_t type )
{
	ScopedReadLock guard( &lockStorage );
	if ( extraData.HasType( type ) )
	{
		return BaseExtraList_UnlinkExtra( &extraData, type );
	}
	return nullptr;
}
}   // namespace f4m_1400b6a30

// @f4 0x1400b6fb0
// ourMemcpy   newoverloads.inl:22
namespace f4m_1400b6fb0 {
void* ourMemcpy(void* dst, const void* src, size_t n)
{
    memcpy(dst, src, n);
    return dst;
}
}   // namespace f4m_1400b6fb0

// @f4 0x1429a5eb0
// `dynamic initializer for 'BaseExtraList::ExtraCritSection''   extradatalist.cpp:278
namespace f4m_1429a5ec0 {
extern uint32_t DAT_1458d0654;

void init_ExtraCritSection()
{
    DAT_1458d0654 = 0;
}
}   // namespace f4m_1429a5ec0

// @f4 0x1429a5f00
// `dynamic initializer for 'ExtraInteraction::Lock''   extradatalist.cpp:16246
namespace f4m_1429a5f10 {
extern uint32_t DAT_1458d065c;

void init_Lock()
{
    DAT_1458d065c = 0;
}
}   // namespace f4m_1429a5f10

// @f4 0x1429a5f60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a5f70 {
void destroy_MaxKeyValue_6();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_6()
{
    return atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429a5f70

// @f4 0x142b543c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b543d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b543d0

// @f4 0x142b543d0
// `BGSLocalizedString::QEmptyString'::`2'::`dynamic atexit destructor for 'empty''
namespace f4m_142b543e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d0690;
void BSFixedStringCS_dtor(void *object);

void QEmptyString_2_destroy_empty_3() { BSFixedStringCS_dtor(&DAT_1458d0690); }
}   // namespace f4m_142b543e0

// @f4 0x142b54430
// `ExtraDataList::GetBiped'::`2'::`dynamic atexit destructor for 'spanim''
namespace f4m_142b54440 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
struct Shared_142b54440 {
    long references;  // 00
};
extern Shared_142b54440* spanim_f;
void BipedAnim_dtor(Shared_142b54440* object);

// Drops the reference held at 0x1458d06a0; on the last one destroys the object (BipedAnim_dtor) and frees it on the engine heap.
void GetBiped_2_destroy_spanim()
{
    Shared_142b54440* object = spanim_f;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        BipedAnim_dtor(object);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
}
}   // namespace f4m_142b54440
