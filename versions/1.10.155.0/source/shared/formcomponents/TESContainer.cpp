#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <atomic>
#include <ctype.h>
#include <string.h>

// @f4 0x14014e190
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14014e1a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14014e1a0

// @f4 0x14014e1b0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14014e1c0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14014e1c0

// @f4 0x14014e1f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14014e200 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14014e200

// @f4 0x14014e200
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14014e210 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014e210

// @f4 0x14014e250
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14014e260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14014e260

// @f4 0x14014e2a0
// ContainerObject::~ContainerObject   tescontainer.cpp:59
namespace f4m_14014e2b0 {
struct MemoryManager;
struct OwnedRecord;

struct RecordHolder
{
    void* owner;
    void* context;
    OwnedRecord* record;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void ContainerItemExtra_dtor(OwnedRecord* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void ContainerObject_dtor(RecordHolder* holder)
{
    OwnedRecord* record = holder->record;
    if (record)
    {
        ContainerItemExtra_dtor(record);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, record, false);
    }
}
}   // namespace f4m_14014e2b0

// @f4 0x14014e300
// ContainerObject::InitItem   tescontainer.cpp:218
namespace f4m_14014e310 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t ContainerItemExtra_InitItem(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback14014e310_6c)(uint64_t);

extern unsigned char DAT_1436cecb8[];
extern unsigned char DAT_1436cb140[];

void ContainerObject_InitItem(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    outputValue1 = value101;
    const uint64_t callResult291 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult291);
    const uint32_t value471 = outputValue1;
    const uint64_t callResult511 = TESForm_GetFormByNumericID(value471);
    const uint64_t callResult831 = RTDynamicCast(callResult511, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cecb8), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult831;
    if (!(callResult831 != 0)) {
        if (!(arg2 == 0)) {
            const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(arg2);
            (*reinterpret_cast<const MemberCallback14014e310_6c*>(value1021 + 0x1c8))(arg2);
        }
    }
    const uint64_t value1141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1141 == 0)) {
        ContainerItemExtra_InitItem(value1141, arg2);
    }
}
}   // namespace f4m_14014e310

// @f4 0x14014e3a0
// ContainerObject::Compare   tescontainer.cpp:266
namespace f4m_14014e3b0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

unsigned char ContainerItemExtra_IsDefault(unsigned __int64);
unsigned char ContainerItemExtra_Compare(unsigned __int64, unsigned __int64);

unsigned char ContainerObject_Compare(Object* apThis, Arg1* apArg1)
{
	if (!apArg1)
	{
	return 1;
	}
	if (apThis->u0 != apArg1->u0)
	{
	return 1;
	}
	if (apThis->u8 != apArg1->u8)
	{
	return 1;
	}
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	unsigned char r0 = ContainerItemExtra_IsDefault(v0);
	if (!(unsigned char)r0)
	{
	if (!apArg1->u10)
	{
	return 1;
	}
	}
	}
	if (!apThis->u10)
	{
	unsigned __int64 v1 = apArg1->u10;
	if (v1)
	{
	unsigned char r1 = ContainerItemExtra_IsDefault(v1);
	if (!(unsigned char)r1)
	{
	return 1;
	}
	}
	}
	unsigned __int64 v2 = apThis->u10;
	if (v2)
	{
	unsigned __int64 v3 = apArg1->u10;
	if (v3)
	{
	unsigned char r2 = ContainerItemExtra_Compare(v2, v3);
	if ((unsigned char)r2)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_14014e3b0

// @f4 0x14014e510
// TESContainer::TESContainer   tescontainer.cpp:758
namespace f4m_14014e520 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* DAT_142c58fc8[];

Object* TESContainer_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142c58fc8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_14014e520

// @f4 0x14014e530
// TESContainer::~TESContainer   tescontainer.cpp:768
namespace f4m_14014e540 {
// TESContainer destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BaseFormComponent's vtable. The shared
// headers do not define either class yet, so only what this function
// needs is declared here.

struct TESContainer;

void TESContainer_FreeObjectList(TESContainer* self) throw();

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
};

struct TESContainer : BaseFormComponent
{
    ~TESContainer();
};

TESContainer::~TESContainer()
{
    TESContainer_FreeObjectList(this);
}
}   // namespace f4m_14014e540

// @f4 0x14014e560
// TESContainer::InitializeDataComponent   tescontainer.cpp:789
namespace f4m_14014e570 {
// Does nothing (an empty override or callback).
void TESContainer_InitializeDataComponent()
{
}
}   // namespace f4m_14014e570

// @f4 0x14014e570
// TESContainer::ClearDataComponent   tescontainer.cpp:796
namespace f4m_14014e580 {
// src: PC_PDB_2019 0x14014e580
class TESContainer : public BaseFormComponent
{
public:
    virtual void ClearDataComponent() override;
    void FreeObjectList();
};

// src: PC_PDB_2019 0x14014e580
void TESContainer::ClearDataComponent()
{
    FreeObjectList();
}
}   // namespace f4m_14014e580

// @f4 0x14014e580
// TESContainer::CopyComponent   tescontainer.cpp:1036
namespace f4m_14014e590 {
// src: PC_PDB_2019 0x14014e590
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint8_t DAT_1436d6758;
extern uint8_t DAT_1436cdee8;

void TESContainer_FreeObjectList(void* output);
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
void ContainerObject_Copy(void* item, void* sourceItem);
extern "C" void* RTDynamicCast(void* object, long unused, void* fromType, void* toType, long flags);

inline void* operator new[](size_t size, void* heap)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(heap, &DAT_1438cce00);
    return MemoryManager_Allocate(heap, size, 0, false);
}

inline void* operator new(size_t size, void* heap)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(heap, &DAT_1438cce00);
    return MemoryManager_Allocate(heap, size, 0, false);
}

struct Output_14014e590 {
    uint64_t unk00;
    void** items;
    uint32_t count;
};

struct Source_14014e590 {
    uint64_t unk00;
    void** sourceItems;
    uint32_t count;
};

struct Item_14014e590 {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

void TESContainer_CopyComponent(Output_14014e590* output, void* source)
{
    Source_14014e590* container = (Source_14014e590*)RTDynamicCast(
        source, 0, &DAT_1436cdee8, &DAT_1436d6758, 0);

    if (container == 0)
        return;

    TESContainer_FreeObjectList(output);

    uint32_t count = container->count;
    if (count == 0)
        return;

    void** items = new ((void*)&DAT_1438cc980) void*[count];

    uint32_t destIndex = count - 1;
    for (uint32_t i = 0; i < count; ++i)
    {
        Item_14014e590* raw = new ((void*)&DAT_1438cc980) Item_14014e590;
        Item_14014e590* item;
        if (raw != 0)
        {
            raw->flags = 1;
            raw->unk08 = 0;
            raw->unk10 = 0;
            item = raw;
        }
        else
        {
            item = 0;
        }

        ContainerObject_Copy(item, container->sourceItems[i]);
        items[destIndex] = item;
        --destIndex;
    }

    output->items = items;
    output->count = count;
}
}   // namespace f4m_14014e590

// @f4 0x14014e6f0
// TESContainer::InitComponent   tescontainer.cpp:1004
namespace f4m_14014e700 {
// TESContainer::InitComponent  // src: PDB 1.10.155

extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // dynamic-initialization guard
extern "C" unsigned char DAT_1438cc980[];          // MemoryManager cbuffer
extern "C" unsigned DAT_1438cce00;                 // MemoryManager initFence

extern "C" void ContainerObject_InitItem(void* object, void* owner);                  // ContainerObject::InitItem  // src: PDB 1.10.155
extern "C" void ContainerItemExtra_dtor(void* extra);                                // ContainerItemExtra destructor  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* fence);                  // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* object, int zero);       // MemoryManager::Deallocate  // src: PDB 1.10.155

struct ContainerObject {       // src: PDB 1.10.155
    void* vtable;
    void* pObj;                 // 0x8
    void* pItemExtra;           // 0x10
};

// Saves the thread-local allocation tag when constructed.
struct AllocationTagScope {
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

struct __declspec(align(8)) TESContainer { // src: PDB 1.10.155
    void* vtable;
    ContainerObject** pContainerObjectsA;  // 0x8
    unsigned int uiNumContainerObjects;    // 0x10
    void TESContainer_InitComponent(void* apOwner);     // TESContainer::InitComponent  // src: PDB 1.10.155
};

void TESContainer::TESContainer_InitComponent(void* apOwner)
{
    AllocationTagScope scope(98);

    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* item = pContainerObjectsA[i];
        if (item != nullptr)
        {
            ContainerObject_InitItem(item, apOwner);
            if (item->pObj != nullptr)
                continue;
        }

        unsigned int slot = i;
        if (i < uiNumContainerObjects - 1)
        {
            do
            {
                unsigned int next = slot + 1;
                pContainerObjectsA[slot] = pContainerObjectsA[next];
                slot = next;
            } while (slot < uiNumContainerObjects - 1);
        }
        --uiNumContainerObjects;
        --i;

        if (item != nullptr)
        {
            void* extra = item->pItemExtra;
            if (extra != nullptr)
            {
                ContainerItemExtra_dtor(extra);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, extra, 0);
            }
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, item, 0);
        }
    }

    if (uiNumContainerObjects == 0)
    {
        ContainerObject** objects = pContainerObjectsA;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, objects, 0);
    }

    etMemContextS = scope.saved;
}
}   // namespace f4m_14014e700

// @f4 0x14014ee60
// TESContainer::RemoveContainerObject   tescontainer.cpp:818
namespace f4m_14014ee70 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    int32_t saved;
};



class ContainerItemExtra;
void ContainerItemExtra_dtor(ContainerItemExtra* extra);

struct ContainerObject {
    int i_count;
    void* pObj;
    ContainerItemExtra* pItemExtra;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
    void RemoveContainerObject(ContainerObject* apCObj);
};

// src: PC_PDB_2019 0x14014ee70
void TESContainer::RemoveContainerObject(ContainerObject* apCObj)
{
    MemoryContextScope scope(0x62);
    if (apCObj) {
        for (unsigned int i = 0; i < uiNumContainerObjects; i++) {
            if (pContainerObjectsA[i] == apCObj) {
                for (; i < uiNumContainerObjects - 1; i++) {
                    pContainerObjectsA[i] = pContainerObjectsA[i + 1];
                }
                unsigned int c = uiNumContainerObjects;
                uiNumContainerObjects = c - 1;
                i = c;
            }
        }
        ContainerItemExtra* extra = apCObj->pItemExtra;
        if (extra) {
            ContainerItemExtra_dtor(extra);
            GetMemoryManager().Deallocate(extra, false);
        }
        GetMemoryManager().Deallocate(apCObj, false);
    }
    scope.Restore();
}
}   // namespace f4m_14014ee70

// @f4 0x14014efe0
// TESContainer::HasObject   tescontainer.cpp:1128
namespace f4m_14014eff0 {
struct Entry
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
};

struct Wrapper
{
    uint8_t unknown000[0x8];
    Entry* entry;
};

struct Object
{
    uint8_t unknown000[0x8];
    Wrapper** wrappers;
    uint32_t count;
};

bool TESContainer_HasObject(Object* object, Entry* target)
{
    if (target != 0)
    {
        uint32_t count = object->count;
        uint32_t wanted = target->unknown014;
        bool found = false;
        for (uint32_t index = 0; index < count; ++index)
        {
            Wrapper* wrapper = object->wrappers[index];
            if (wrapper->entry->unknown014 == wanted)
            {
                found = true;
                index = count;
            }
        }
        return found;
    }
    return false;
}
}   // namespace f4m_14014eff0

// @f4 0x14014f030
// TESContainer::HasObject   tescontainer.cpp:1135
namespace f4m_14014f040 {
struct KeyedEntry_14014f040 {
    uint8_t unk00[0x08];
    void* data;
};

struct KeyedList_14014f040 {
    uint8_t unk00[0x08];
    void** items;
    uint32_t count;
};

struct DataWithKey_14014f040 {
    uint8_t unk00[0x14];
    uint32_t key;
};

bool TESContainer_HasObject_2(KeyedList_14014f040* list, uint32_t key)
{
    bool found = false;
    uint32_t i = 0;
    if (list->count != 0) {
        do {
            KeyedEntry_14014f040* entry = (KeyedEntry_14014f040*)list->items[i];
            DataWithKey_14014f040* data = (DataWithKey_14014f040*)entry->data;
            if (data->key == key) {
                found = true;
                i = list->count;
            }
            ++i;
        } while (i < list->count);
    }
    return found;
}
}   // namespace f4m_14014f040

// @f4 0x14014f080
// TESContainer::GetContainerWeight   tescontainer.cpp:1113
namespace f4m_14014f090 {
struct TESForm {
    bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t flags;
};

float TESWeightForm_GetFormWeight(TESForm* form, void* unused);

struct CountedForm {
    int32_t count;
    uint32_t unk04;
    TESForm* form;
};

struct CountedFormList {
    uint64_t unk00;
    CountedForm** data;
    uint32_t size;
};

// The total weight of the list: each live form's value times its absolute count.
float TESContainer_GetContainerWeight(CountedFormList* list) {
    float total = 0.0f;
    for (uint32_t i = 0; i < list->size; ++i) {
        CountedForm* entry = list->data[i];
        if (!entry->form->IsDeleted()) {
            total += TESWeightForm_GetFormWeight(entry->form, 0) * static_cast<float>(abs(entry->count));
        }
    }
    return total;
}
}   // namespace f4m_14014f090

// @f4 0x14014f100
// TESContainer::GetObjectCount   tescontainer.cpp:1311
namespace f4m_14014f110 {
struct ItemForm;

struct ItemCount
{
    int32_t count;
    const ItemForm* form;
};

struct ItemCounts
{
    void* allocator;
    ItemCount** entries;
    uint32_t count;

    int32_t TESContainer_GetObjectCount(const ItemForm* form) const;
};

int32_t ItemCounts::TESContainer_GetObjectCount(const ItemForm* form) const
{
    const uint32_t size = count;
    int32_t total = 0;
    if (size)
    {
        ItemCount* const* entry = entries;
        size_t remaining = size;
        do
        {
            const ItemCount* item = *entry;
            if (item && item->form == form)
            {
                total += item->count;
            }
            ++entry;
        } while (--remaining);
    }
    return total;
}
}   // namespace f4m_14014f110

// @f4 0x14014f140
// TESContainer::Compare   tescontainer.cpp:1166
namespace f4m_14014f150 {
struct TESForm
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
    uint8_t unk1B[0x2cf - 0x1b];
    int8_t sortPriority;  // 2CF
};

struct InventoryEntry
{
    void* unk00;
    TESForm* object;  // 08
};

struct InventorySorter
{
    int8_t TESContainer_Compare(const InventoryEntry* a, const InventoryEntry* b) const;
};

// Orders two inventory entries: armour, then weapons and ammunition, then the rest by form type.
int8_t InventorySorter::TESContainer_Compare(const InventoryEntry* a, const InventoryEntry* b) const
{
    if (!a || !b)
        return 0;
    int8_t result = 1;
    uint8_t firstType = a->object->formType;
    uint8_t secondType = b->object->formType;
    switch (firstType)
    {
    default:
        if (secondType == 0x1d || secondType == 0x2b || secondType == 0x2c || secondType > firstType)
            result = -1;
        else if (secondType == firstType)
            result = 0;
        break;
    case 0x1d:
        if (secondType == 0x2b || secondType == 0x2c)
            result = -1;
        break;
    case 0x2b:
        switch (secondType)
        {
        case 0x2b:
            {
                int firstPriority = a->object->sortPriority;
                int secondPriority = b->object->sortPriority;
                if (secondPriority > firstPriority)
                    result = -1;
                else if (secondPriority == firstPriority)
                    result = 0;
            }
            break;
        case 0x2c:
            result = -1;
            break;
        }
        break;
    }
    return result;
}
}   // namespace f4m_14014f150

// @f4 0x14014f1e0
// TESContainer::ContainerCanHoldType   tescontainer.cpp:1237
namespace f4m_14014f1f0 {
// True for the value kinds 26, 29, 30, 33, 34, 35, 43, 44, 47, 48, 50, 54, 56 and 143. Real name and enum unknown.

bool TESContainer_ContainerCanHoldType(int32_t kind)
{
    switch (kind) {
    case 26:
    case 29:
    case 30:
    case 33:
    case 34:
    case 35:
    case 43:
    case 44:
    case 47:
    case 48:
    case 50:
    case 54:
    case 56:
    case 143:
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_14014f1f0

// @f4 0x14014f290
// TESContainer::ContainerCanHoldForm   tescontainer.cpp:1266
namespace f4m_14014f2a0 {
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { const TESFileArray* files; };
enum ENUM_FORM_ID { kLIGH = 34, kPROJ = 51 };
class TESObjectREFR;
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    const TESObjectREFR* AsReference() const {
        // The const reference query in TESForm's primary virtual table.
        typedef const TESObjectREFR* (*AsReferenceFn)(const TESForm*);
        enum { kAsReferenceSlot = 0x32 };
        return (*reinterpret_cast<const AsReferenceFn* const*>(this))[kAsReferenceSlot](this);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESObject : public TESForm {};
namespace BGSMod { namespace Template {
class Item;
class Items : public BaseFormComponent { BSTArray<Item*> items; };
} }
class BGSTransform;
class BGSPreviewTransform : public BaseFormComponent { BGSTransform* transform; };
class BGSSoundTagComponent : public BaseFormComponent {};
struct BOUND_DATA {
    int16_t boundMin[3];
    int16_t boundMax[3];
};
class TESBoundObject : public TESObject {
    BOUND_DATA boundData;
    BGSMod::Template::Items templateItems;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTag;
};
class TESBoundAnimObject : public TESBoundObject {};

class BSFixedString { const char* data; };
class BGSLocalizedString { BSFixedString string; };
class TESFullName : public BaseFormComponent { BGSLocalizedString fullName; };
namespace BSResource { struct ID; }
class TESModel : public BaseFormComponent {
    BSFixedString model;
    BSResource::ID* textures;
    BSResource::ID* materials;
    uint32_t* addons;
    uint8_t textureCount, alternateTextureCount, addonCount, materialCount;
    uint8_t flags;
};
class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};
class TESTexture : public BaseFormComponent { BSFixedString textureName; };
class TESIcon : public TESTexture {};
class BGSMessageIcon : public BaseFormComponent { TESIcon icon; };
class TESWeightForm : public BaseFormComponent { float weight; };
class TESValueForm : public BaseFormComponent { int value; };
class BGSPreloadable : public BaseFormComponent {};
struct DestructibleObjectData;
class BGSDestructibleObjectForm : public BaseFormComponent { DestructibleObjectData* data; };
class BGSEquipSlot;
class BGSEquipType : public BaseFormComponent { BGSEquipSlot* equipSlot; };
template <class K, class V> struct BSTTuple { K first; V second; };
namespace BGSTypedFormValuePair { union SharedVal { uint32_t integer; float real; }; }
class BGSPropertySheet : public BaseFormComponent {
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* properties;
};
class BGSOpenCloseForm : public BaseFormComponent {};
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

struct OBJ_LIGH {
    enum { kCanCarry = 1 << 1 };
    int32_t time;
    uint32_t radius, color, flags;
};
class TESObjectLIGH : public TESBoundAnimObject, public BGSModelMaterialSwap, public TESIcon,
    public BGSMessageIcon, public TESWeightForm, public TESValueForm, public BGSDestructibleObjectForm,
    public BGSEquipType, public BGSPropertySheet, public BGSOpenCloseForm, public BGSKeywordForm {
public:
    OBJ_LIGH data;
};
struct BGSProjectileData {
    enum { kCanBePickedUp = 1 << 6 };
    uint32_t flags;
};
class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel,
    public BGSPreloadable, public BGSDestructibleObjectForm {
public:
    BGSProjectileData Data;
};

class BSHandleRefObject : public NiRefObject {};
template <class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks, pendingRegisters, pendingUnregisters;
    bool notifying;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { protected: virtual ~IAnimationGraphManagerHolder(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
class TESObjectCELL;
struct NiPoint3A { __m128 value; };
struct OBJ_REFR { NiPoint3A angle, location; TESBoundObject* objectReference; };
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
    TESObjectCELL* pParentCell;
public:
    OBJ_REFR data;
};

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm* form);
    static bool ContainerCanHoldType(ENUM_FORM_ID type);
};

// src: PC_PDB_2019 0x14014f2a0
bool TESContainer::ContainerCanHoldForm(const TESForm* form)
{
    bool canHold = false;
    if (form) {
        if (const TESObjectREFR* reference = form->AsReference())
            canHold = ContainerCanHoldForm(reference->data.objectReference);
        else if (form->GetFormType() == kLIGH)
            canHold = (static_cast<const TESObjectLIGH*>(form)->data.flags & OBJ_LIGH::kCanCarry) != 0;
        else if (form->GetFormType() == kPROJ)
            canHold = (static_cast<const BGSProjectile*>(form)->Data.flags & BGSProjectileData::kCanBePickedUp) != 0;
        else
            canHold = ContainerCanHoldType(form->GetFormType());
    }
    return canHold;
}
}   // namespace f4m_14014f2a0

// @f4 0x14014f310
// TESContainer::IsGold   tescontainer.cpp:1153
namespace f4m_14014f320 {
// An object with its kind at +0x14.  src: reasoned name
struct Object {
    char unknown000[0x14];
    uint32_t kind;
};

// True for an object of kind 15.
bool TESContainer_IsGold(const Object* object)
{
    return object && object->kind == 15;
}
}   // namespace f4m_14014f320

// @f4 0x14014f330
// TESContainer::GetFilteredObjects   tescontainer.cpp:2925
namespace f4m_14014f340 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class TESBoundObject;
class ContainerItemExtra;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14014f340Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x14014f340 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    void Add(const T& item)
    {
        Unknown14014f340Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};

// One entry of a container.  src: PC_PDB_2019 ContainerObject
class ContainerObject {
public:
    int32_t i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 TESContainer
class TESContainer : public BaseFormComponent {
public:
    void GetFilteredObjects(BSScrapArray<ContainerObject*>& arDestArray) const;

    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// src: PC_PDB_2019 0x14014f340
void TESContainer::GetFilteredObjects(BSScrapArray<ContainerObject*>& arDestArray) const
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        for (uint32_t j = 0; i < arDestArray.size; ++j) {
            if (pContainerObjectsA[i]->pObj == arDestArray[j]->pObj) {
                j = arDestArray.size;
            }
        }
        arDestArray.Add(pContainerObjectsA[i]);
    }
}
}   // namespace f4m_14014f340

// @f4 0x14014f420
// TESContainer::AddToHead   tescontainer.cpp:890
namespace f4m_14014f430 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 MemoryManager
class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);

    static MemoryManager* Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

inline void* operator new[](size_t auiSize)
{
    return MemoryManager::Instance()->Allocate(auiSize, 0, false);
}

inline void operator delete[](void* apMem)
{
    MemoryManager::Instance()->Deallocate(apMem, false);
}

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent
{
public:
    virtual void Unk00();
};

// src: PC_PDB_2019 ContainerObject
class ContainerObject;

// src: PC_PDB_2019 TESContainer
class TESContainer : public BaseFormComponent
{
protected:
    void AddToHead(ContainerObject* apObject);

public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// src: PC_PDB_2019 0x14014f430
void TESContainer::AddToHead(ContainerObject* apObject)
{
    ContainerObject** pNewObjects = new ContainerObject*[uiNumContainerObjects + 1];
    pNewObjects[0] = apObject;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        pNewObjects[i + 1] = pContainerObjectsA[i];
    }
    delete[] pContainerObjectsA;
    ++uiNumContainerObjects;
    pContainerObjectsA = pNewObjects;
}
}   // namespace f4m_14014f430

// @f4 0x14014f510
// <lambda_3be4ff461aa3bb4138efc92448885194>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14014f520 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3be4ff46_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014f520

// @f4 0x14014f590
// <lambda_de9101181db65fc7ebdaa62d15c530c8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14014f5a0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_de910118_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014f5a0

// @f4 0x14014f620
// <lambda_84d1e04df6a85d878b74b6ecd202132a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14014f630 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_84d1e04d_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014f630

// @f4 0x14014f640
// <lambda_84d1e04df6a85d878b74b6ecd202132a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14014f650 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_84d1e04d(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014f650

// @f4 0x14014f690
// <lambda_dd1f5248051e0025b5bbec29889b30c7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14014f6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dd1f5248_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14014f6a0

// @f4 0x14014f6e0
// <lambda_dd1f5248051e0025b5bbec29889b30c7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14014f6f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dd1f5248(ManagedObject* const& object)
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
}   // namespace f4m_14014f6f0

// @f4 0x14014f7a0
// ContainerItemExtra::`scalar deleting destructor'
namespace f4m_14014f7b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void ContainerItemExtra_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ContainerItemExtra_scalar_deleting_destructor(void* object, uint32_t flags)
{
    ContainerItemExtra_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14014f7b0

// @f4 0x14014f800
// ContainerObject::`scalar deleting destructor'
namespace f4m_14014f810 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* ContainerItemExtra_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* ContainerObject_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        ContainerItemExtra_dtor(apArg1->m10, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        value5 = value;
    }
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
}   // namespace f4m_14014f810

// @f4 0x14014f8a0
// TESContainer::`scalar deleting destructor'
namespace f4m_14014f8b0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c58fc8[];
    extern char DAT_142c4bf38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void TESContainer_FreeObjectList(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct TESContainer_scalar_deleting_destructor {
    void* vptr;

    TESContainer_scalar_deleting_destructor(int flag);
};

TESContainer_scalar_deleting_destructor::TESContainer_scalar_deleting_destructor(int flag)
{
    vptr = DAT_142c58fc8;
    TESContainer_FreeObjectList(this);
    vptr = DAT_142c4bf38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_14014f8b0

// @f4 0x14014f910
// BSTArray<ContainerObject *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14014f920 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14014f920

// @f4 0x14014f970
// BSTArray<ContainerObject *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14014f980 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_14014f980

// @f4 0x14014f9d0
// TESContainer::GetFormComponentType   tescontainer.h:113
namespace f4m_14014f9e0 {
class TESContainer;

unsigned int TESContainer_GetFormComponentType(const TESContainer*)
{
    return 0x544e4343u;
}
}   // namespace f4m_14014f9e0

// @f4 0x14014f9e0
// BGSProjectile::IsFlagSet   bgsprojectile.h:262
namespace f4m_14014f9f0 {
// src: REASONED tests whether any selected bits of the field are set.
bool DwordAtC0HasMaskBits(const uint32_t* fields, uint32_t mask) {
    return (fields[48] & mask) != 0;
}
}   // namespace f4m_14014f9f0

// @f4 0x1429abbe0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429abbf0 {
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
}   // namespace f4m_1429abbf0

// @f4 0x1429abc10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429abc20 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429abc20

// @f4 0x1429abc20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429abc30 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429abc30

// @f4 0x1429abc30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429abc40 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429abc40

// @f4 0x1429abc40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429abc50 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429abc50

// @f4 0x1429abc50
// `anonymous namespace'::`dynamic initializer for 'ClipboardContainer''   tescontainer.cpp:53
namespace f4m_1429abc60 {
void destroy_ClipboardContainer();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1436d6740 is statically initialised with the TESContainer vtable)
// Registers the exit-time destructor of that TESContainer object.
int RegisterExitDestructor_TESContainer()
{
    return atexit_f(destroy_ClipboardContainer);
}
}   // namespace f4m_1429abc60

// @f4 0x1429abc60
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429abc70 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429abc70

// @f4 0x1429abc80
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429abc90 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429abc90

// @f4 0x1429abca0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429abcb0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429abcb0

// @f4 0x1429abcb0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429abcc0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429abcc0

// @f4 0x1429abcd0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429abce0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429abce0

// @f4 0x1429abcf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429abd00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429abd00

// @f4 0x1429abd10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429abd20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429abd20

// @f4 0x1429abd30
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429abd40 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d3694;
extern "C" float DAT_1458d3698;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d3694 = v;
    DAT_1458d3698 = v;
}
}   // namespace f4m_1429abd40

// @f4 0x1429abd60
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429abd70 {
struct Vector3
{
    float x;
    float y;
    float z;
};

extern float fHk2BSScaleSC;
extern Vector3 vHk2BSScaleSC_f;

void bhkConvert_init_vHk2BSScaleSC()
{
    const float component = fHk2BSScaleSC;
    vHk2BSScaleSC_f.x = component;
    vHk2BSScaleSC_f.y = component;
    vHk2BSScaleSC_f.z = component;
}
}   // namespace f4m_1429abd70

// @f4 0x142b57aa0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b57ab0 {
class BSHandleRefObject142b57ab0 {
public:
    virtual ~BSHandleRefObject142b57ab0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b57ab0 {
    BSHandleRefObject142b57ab0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b57ab0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b57ab0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b57ab0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b57ab0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b57ab0

// @f4 0x142b57b00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b57b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b57b10

// @f4 0x142b57b10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b57b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b57b20

// @f4 0x142b57b20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b57b30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b57b30

// @f4 0x142b57b30
// `anonymous namespace'::`dynamic atexit destructor for 'ClipboardContainer''
namespace f4m_142b57b40 {
extern void* DAT_1436d6740;
extern void* DAT_142c58fc8[];
extern void* DAT_142c4bf38[];
void TESContainer_FreeObjectList(void* apThis);

void destroy_ClipboardContainer()
{
	DAT_1436d6740 = DAT_142c58fc8;
	TESContainer_FreeObjectList(&DAT_1436d6740);
	DAT_1436d6740 = DAT_142c4bf38;
}
}   // namespace f4m_142b57b40
