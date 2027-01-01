#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include "BSTArray.h"
#include <Windows.h>
#include <new>
#include "BSSpinLock.h"

// @f4 0x1401a3370
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1401a3380 {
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
}   // namespace f4m_1401a3380

// @f4 0x1401a3390
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1401a33a0 {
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
}   // namespace f4m_1401a33a0

// @f4 0x1401a3470
// InventoryInterface::Handle::Handle   bgsinventoryinterface.cpp:124
namespace f4m_1401a3480 {
uint64_t BGSInventoryInterface_IncRefCount(uint64_t, uint64_t);

extern uint64_t DAT_1458d4980;

uint64_t InventoryInterface_Handle_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    if (value1 == 0xffffffffu) {
        return arg1;
    }
    const uint64_t value3 = DAT_1458d4980;
    BGSInventoryInterface_IncRefCount(value3, arg1);
    return arg1;
}
}   // namespace f4m_1401a3480

// @f4 0x1401a34a0
// InventoryInterface::Handle::Handle   bgsinventoryinterface.cpp:131
namespace f4m_1401a34b0 {
struct Handle_1401a34b0;
extern void* DAT_1458d4980;
void BGSInventoryInterface_IncRefCount(void* table, Handle_1401a34b0* h);

struct Handle_1401a34b0 {
    uint32_t id;
};

Handle_1401a34b0* InventoryInterface_Handle_ctor_2(Handle_1401a34b0* self, const Handle_1401a34b0* other)
{
    self->id = other->id;
    if (self->id != 0xffffffff)
        BGSInventoryInterface_IncRefCount(DAT_1458d4980, self);
    return self;
}
}   // namespace f4m_1401a34b0

// @f4 0x1401a34d0
// InventoryInterface::Handle::operator=   bgsinventoryinterface.cpp:138
namespace f4m_1401a34e0 {
extern "C" void* DAT_1458d4980;
extern "C" void BGSInventoryInterface_DecRefCount(void* self, void* handle);
extern "C" void BGSInventoryInterface_IncRefCount(void* self, void* handle);

extern "C" void* InventoryInterface_Handle_op_assign(void* self, int* src)
{
    if (*reinterpret_cast<int*>(self) != -1) {
        BGSInventoryInterface_DecRefCount(DAT_1458d4980, self);
    }
    int value = *src;
    *reinterpret_cast<int*>(self) = value;
    if (value != -1) {
        BGSInventoryInterface_IncRefCount(DAT_1458d4980, self);
    }
    return self;
}
}   // namespace f4m_1401a34e0

// @f4 0x1401a3520
// InventoryInterface::Handle::~Handle   bgsinventoryinterface.cpp:155
namespace f4m_1401a3530 {
// The entry the id is looked up in.  src: reasoned name
extern "C" struct EntryTable* DAT_1458d4980;

// Looks the id up in the table.  src: reasoned name
extern "C" void BGSInventoryInterface_DecRefCount(struct EntryTable* table, uint32_t* id);

// The object holding a table id; its first field is the id.
// src: reasoned name
struct TableId {
    uint32_t id;  // 0x00
};

// Looks the id up in the global table unless it is the invalid id.
// src: reasoned name
void TableId_Lookup(TableId* self)
{
    if (DAT_1458d4980 != NULL && self->id != 0xFFFFFFFF)
        BGSInventoryInterface_DecRefCount(DAT_1458d4980, &self->id);
}
}   // namespace f4m_1401a3530

// @f4 0x1401a3720
// BGSInventoryInterface::IsValidHandle   bgsinventoryinterface.cpp:226
namespace f4m_1401a3730 {
bool BGSInventoryInterface_IsValidHandle(const int* value)
{
    return *value != -1;
}
}   // namespace f4m_1401a3730

// @f4 0x1401a3730
// BGSInventoryInterface::GetObjectA   bgsinventoryinterface.cpp:232
namespace f4m_1401a3740 {
extern "C" void* BGSInventoryInterface_RequestInventoryItem();

extern "C" void* BGSInventoryInterface_GetObjectA()
{
    void* ptr = BGSInventoryInterface_RequestInventoryItem();

    if (ptr != nullptr)
    {
        return *(void**)ptr;
    }

    return nullptr;
}
}   // namespace f4m_1401a3740

// @f4 0x1401a3760
// BGSInventoryInterface::GetInstanceData   bgsinventoryinterface.cpp:239
namespace f4m_1401a3770 {
extern "C" {
    void* BGSInventoryInterface_RequestInventoryItem(void* param1, void* param2, uint32_t param3);
    void BGSInventoryItem_GetInstanceData(void* param1, uint32_t param2);
}

void BGSInventoryInterface_GetInstanceData(void* param1, void* param2, uint32_t param3) {
    uint32_t arg_ebx = param3;
    void* arg_rax = BGSInventoryInterface_RequestInventoryItem(param1, param2, arg_ebx);

    if (arg_rax != nullptr) {
        BGSInventoryItem_GetInstanceData(arg_rax, arg_ebx);
    }
}
}   // namespace f4m_1401a3770

// @f4 0x1401a3790
// BGSInventoryInterface::GetDisplayFullName   bgsinventoryinterface.cpp:247
namespace f4m_1401a37a0 {
extern "C" {
    void* BGSInventoryInterface_RequestInventoryItem(void* param1, void* param2, uint32_t param3);
    void BGSInventoryItem_GetDisplayFullName(void* param1, uint32_t param2);
}

void BGSInventoryInterface_GetDisplayFullName(void* param1, void* param2, uint32_t param3) {
    uint32_t arg_ebx = param3;
    void* arg_rax = BGSInventoryInterface_RequestInventoryItem(param1, param2, arg_ebx);

    if (arg_rax != nullptr) {
        BGSInventoryItem_GetDisplayFullName(arg_rax, arg_ebx);
    }
}
}   // namespace f4m_1401a37a0

// @f4 0x1401a37c0
// BGSInventoryInterface::GetItemCount   bgsinventoryinterface.cpp:255
namespace f4m_1401a37d0 {
void* BGSInventoryInterface_RequestInventoryItem(void);
void BGSInventoryItem_SumStackCounts(void*);

void BGSInventoryInterface_GetItemCount(void)
{
    void* result = BGSInventoryInterface_RequestInventoryItem();
    if (result != 0)
    {
        BGSInventoryItem_SumStackCounts(result);
    }
}
}   // namespace f4m_1401a37d0

// @f4 0x1401a37f0
// BGSInventoryInterface::GetItemHasExtra   bgsinventoryinterface.cpp:262
namespace f4m_1401a3800 {
extern "C" void* BGSInventoryInterface_RequestInventoryItem(void* self);
extern "C" bool BGSInventoryItem_HasExtra(void* self, uint32_t arg1, uint32_t arg2);

extern "C" bool BGSInventoryInterface_GetItemHasExtra(void* self, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
    void* result = BGSInventoryInterface_RequestInventoryItem(self);
    if (result != nullptr) {
        if (BGSInventoryItem_HasExtra(result, arg3, arg4)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1401a3800

// @f4 0x1401a3840
// BGSInventoryInterface::GetFirstExtra   bgsinventoryinterface.cpp:269
namespace f4m_1401a3850 {
uint64_t BGSInventoryInterface_RequestInventoryItem();

uint64_t BGSInventoryInterface_GetFirstExtra()
{
    const uint64_t callResult1 = BGSInventoryInterface_RequestInventoryItem();
    if (!(callResult1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
        return value3;
    }
    return callResult1;
}
}   // namespace f4m_1401a3850

// @f4 0x1401a3870
// BGSInventoryInterface::IsItemQuestObject   bgsinventoryinterface.cpp:276
namespace f4m_1401a3880 {
extern "C" void* BGSInventoryInterface_RequestInventoryItem(void* self);
extern "C" bool BGSInventoryItem_IsQuestObject(void* self, uint32_t value);

extern "C" bool BGSInventoryInterface_IsItemQuestObject(void* self, uint32_t a2, uint32_t a3)
{
    void* result = BGSInventoryInterface_RequestInventoryItem(self);
    if (result != nullptr && BGSInventoryItem_IsQuestObject(result, a3)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1401a3880

// @f4 0x1401a38b0
// BGSInventoryInterface::GetItemOwnership   bgsinventoryinterface.cpp:283
namespace f4m_1401a38c0 {
void* BGSInventoryInterface_RequestInventoryItem(void);
void BGSInventoryItem_GetOwnerForm(void*);

void BGSInventoryInterface_GetItemOwnership(void)
{
    void* result = BGSInventoryInterface_RequestInventoryItem();
    if (result != 0)
    {
        BGSInventoryItem_GetOwnerForm(result);
    }
}
}   // namespace f4m_1401a38c0

// @f4 0x1401a38e0
// BGSInventoryInterface::GetStealValue   bgsinventoryinterface.cpp:295
namespace f4m_1401a38f0 {
struct Inventory;
struct InventoryEntry;
struct InventoryHandle;
struct InventoryItem;

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t type;

    InventoryItem* AsItem()
    {
        return type == 0x41 ? reinterpret_cast<InventoryItem*>(this) : 0;
    }
};

InventoryEntry* BGSInventoryInterface_RequestInventoryItem(Inventory* inventory, const InventoryHandle& handle);
InventoryItem* TESObjectREFR_GetOwner(Form* form);
int32_t BGSInventoryItem_GetStealValue(InventoryEntry* entry, InventoryItem* item, uint32_t stackIndex,
                     uint32_t quantity, bool includeBase);

int32_t BGSInventoryInterface_GetStealValue(Inventory* inventory, const InventoryHandle& handle, uint32_t stackIndex,
                     Form* form, uint32_t quantity, bool includeBase)
{
    int32_t result = 0;
    if (form)
    {
        InventoryEntry* entry = BGSInventoryInterface_RequestInventoryItem(inventory, handle);
        if (entry)
        {
            InventoryItem* item = form->AsItem() ? reinterpret_cast<InventoryItem*>(form) : TESObjectREFR_GetOwner(form);
            result = BGSInventoryItem_GetStealValue(entry, item, stackIndex, quantity, includeBase);
        }
    }
    return result;
}
}   // namespace f4m_1401a38f0

// @f4 0x1401a3980
// BGSInventoryInterface::GetQuickkeyIndex   bgsinventoryinterface.cpp:315
namespace f4m_1401a3990 {
unsigned __int64 BGSInventoryInterface_RequestInventoryItem();
unsigned char BGSInventoryItem_GetQuickkeyIndex(unsigned __int64, unsigned int);

unsigned char BGSInventoryInterface_GetQuickkeyIndex(void*, void*, unsigned int auiArg2)
{
	unsigned __int64 r0 = BGSInventoryInterface_RequestInventoryItem();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	return BGSInventoryItem_GetQuickkeyIndex(v0, (unsigned int)auiArg2);

	}
	return 0xfe;
}
}   // namespace f4m_1401a3990

// @f4 0x1401a39b0
// BGSInventoryInterface::IsFavorite   bgsinventoryinterface.cpp:324
namespace f4m_1401a39c0 {
extern "C" void* BGSInventoryInterface_RequestInventoryItem(void* self);
extern "C" uint8_t BGSInventoryItem_GetQuickkeyIndex(void* self, uint32_t index);

extern "C" bool BGSInventoryInterface_IsFavorite(void* self, uint32_t a2, uint32_t a3)
{
    void* p = BGSInventoryInterface_RequestInventoryItem(self);
    if (p != nullptr) {
        if (BGSInventoryItem_GetQuickkeyIndex(p, a3) != 0xFE) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1401a39c0

// @f4 0x1401a39f0
// BGSInventoryInterface::FindFeaturedItemStack   bgsinventoryinterface.cpp:335
namespace f4m_1401a3a00 {
// src: reasoned name unknown; kept as the placeholder.
// Looks an entry up, resolves its first field and, when both exist, lets BGSInventoryItem_ForEachStack fill in an index
// (-1 when nothing is found).

struct Entry1401a3a00
{
    void* key;
};

Entry1401a3a00* BGSInventoryInterface_RequestInventoryItem(void* id, void* context);
void* BGSKeywordForm_GetFormAsKeywordForm(void* key);

// The references BGSInventoryItem_ForEachStack works with.
struct Query1401a3a00
{
    void** target;
    int32_t* index;
    uint32_t* count;
};

void BGSInventoryItem_ForEachStack(Entry1401a3a00* entry, Query1401a3a00* query);

int32_t BGSInventoryInterface_FindFeaturedItemStack(void* id, void* context)
{
    int32_t index = -1;
    Entry1401a3a00* entry = BGSInventoryInterface_RequestInventoryItem(id, context);
    if (entry)
    {
        uint32_t count = 0;
        void* target = BGSKeywordForm_GetFormAsKeywordForm(entry->key);
        if (target)
        {
            Query1401a3a00 query = { &target, &index, &count };
            BGSInventoryItem_ForEachStack(entry, &query);
        }
    }
    return index;
}
}   // namespace f4m_1401a3a00

// @f4 0x1401a3a60
// BGSInventoryInterface::SetPlayerHasTakenStack   bgsinventoryinterface.cpp:416
namespace f4m_1401a3a70 {
// src: RTTI (BGSInventoryItem::CheckStackIDFunctor, SetPlayerHasTakenStackFunctor) and a reasoned name: finds the
// inventory item for the object and marks its stack with the given id as taken by the player.

// src: RTTI (ObjectRefHandle; copied, so passed by address)
struct ObjectRefHandle
{
    ObjectRefHandle(const ObjectRefHandle& rhs) : handle(rhs.handle) {}
    uint32_t handle;
};

extern const ObjectRefHandle BSUntypedPointerHandle_hNull;   // the empty handle

class BGSInventoryItem
{
public:
    // src: RTTI (BGSInventoryItem::StackDataCompareFunctor)
    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(const void* stack) const = 0;
    };

    // src: RTTI (BGSInventoryItem::StackDataWriteFunctor)
    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : shouldSplitStacks(false), transferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(void* object, void* stack) const = 0;

        bool shouldSplitStacks;              // 08
        bool transferEquippedToSplitStack;   // 09
    };

    // src: RTTI (BGSInventoryItem::CheckStackIDFunctor)
    class CheckStackIDFunctor : public StackDataCompareFunctor
    {
    public:
        CheckStackIDFunctor(uint32_t id) : stackID(id) {}
        virtual bool CompareData(const void* stack) const;

        uint32_t stackID;   // 08
    };

    bool BGSInventoryItem_FindAndWriteStackData(StackDataCompareFunctor& compare, StackDataWriteFunctor& write, bool manualMerge,
                       ObjectRefHandle mergeTarget);
};

// src: RTTI (SetPlayerHasTakenStackFunctor)
class SetPlayerHasTakenStackFunctor : public BGSInventoryItem::StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(void* object, void* stack) const;
};

class TESBoundObject;

struct BGSInventoryList
{
    BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(TESBoundObject* object);
    void SetPlayerHasTakenStack(TESBoundObject* object, uint32_t stackID);
};

void BGSInventoryList::SetPlayerHasTakenStack(TESBoundObject* object, uint32_t stackID)
{
    BGSInventoryItem* item = BGSInventoryInterface_RequestInventoryItem(object);
    if (item) {
        SetPlayerHasTakenStackFunctor write;
        BGSInventoryItem::CheckStackIDFunctor compare(stackID);
        item->BGSInventoryItem_FindAndWriteStackData(compare, write, false, BSUntypedPointerHandle_hNull);
    }
}
}   // namespace f4m_1401a3a70

// @f4 0x1401a3ad0
// BGSInventoryInterface::FindStackPlayerHasNotTaken   bgsinventoryinterface.cpp:371
namespace f4m_1401a3ae0 {
// addr: 0x1401a3ae0
// src: public symbol name 0x1401a3ae0
extern "C" const void* BGSInventoryInterface_RequestInventoryItem(const void*, const unsigned int*);
extern "C" bool ExtraDataList_GetExtraFlag(void*, unsigned int);
unsigned int BGSInventoryInterface_FindStackPlayerHasNotTaken(const void* self, const unsigned int* id, unsigned int* out) {
    int found = -1;
    const void* item = BGSInventoryInterface_RequestInventoryItem(self, id);
    if (item) {
        void* node = *(void**)((const char*)item + 8);
        int count = 0;
        int state;
        do {
            if (!node) break;
            if (!ExtraDataList_GetExtraFlag(*(void**)((char*)node + 0x18), 0x20)) {
                *out = *(unsigned int*)((char*)node + 0x20);
                found = count;
                state = 0;
            } else {
                ++count;
                state = 1;
            }
            node = *(void**)((char*)node + 0x10);
        } while (state == 1);
    }
    return (unsigned int)found;
}
}   // namespace f4m_1401a3ae0

// @f4 0x1401a3b60
// BGSInventoryInterface::GetEquippedItemData   bgsinventoryinterface.cpp:430
namespace f4m_1401a3b70 {
struct RefObject_1401a3b70
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

// A temporary holding a counted reference; releases it on destruction.
struct Handle_1401a3b70
{
    ~Handle_1401a3b70() throw()
    {
        RefObject_1401a3b70* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }

    void* pad00;
    RefObject_1401a3b70* object;    // 0x08
};

struct Entry_1401a3b70
{
    void* pad00[3];
    void* field18;                  // 0x18
    uint32_t value;                 // 0x20
    union
    {
        struct
        {
            uint16_t low : 3;
        } word;
        struct
        {
            uint8_t pad : 3;
            uint8_t flagA : 1;
            uint8_t flagB : 1;
        } byte;
    };                              // 0x24
};

struct Owner_1401a3b70
{
    void* source;                   // 0x00
};

struct Result_1401a3b70
{
    char pad00[0x10];
    uint32_t value;                 // 0x10
    uint32_t low;                   // 0x14
    uint8_t flagA;                  // 0x18
    uint8_t flagB;                  // 0x19
};

Owner_1401a3b70* BGSInventoryInterface_RequestInventoryItem(void* a, void* b) throw();
Entry_1401a3b70* BGSInventoryItem_GetStackAt(Owner_1401a3b70* owner, uint32_t id) throw();
void* ExtraDataList_GetInstanceData(void* field) throw();
Handle_1401a3b70 BGSObjectInstance_ctor(void* source, void* extra) throw();
void BGSObjectInstance_op_assign(Result_1401a3b70* out, const Handle_1401a3b70& handle) throw();

void BGSInventoryInterface_GetEquippedItemData(void* a, void* b, uint32_t id, Result_1401a3b70* out)
{
    Owner_1401a3b70* owner = BGSInventoryInterface_RequestInventoryItem(a, b);
    if (owner)
    {
        Entry_1401a3b70* entry = BGSInventoryItem_GetStackAt(owner, id);
        void* extra = entry ? ExtraDataList_GetInstanceData(entry->field18) : 0;
        BGSObjectInstance_op_assign(out, BGSObjectInstance_ctor(owner->source, extra));
        if (entry)
        {
            out->value = entry->value;
            out->low = entry->word.low;
            out->flagA = entry->byte.flagA;
            out->flagB = entry->byte.flagB;
        }
    }
}
}   // namespace f4m_1401a3b70

// @f4 0x1401a3c20
// BGSInventoryInterface::EquipItem   bgsinventoryinterface.cpp:454
namespace f4m_1401a3c30 {
extern void *BGSInventoryInterface_RequestInventoryItem(void *owner, const void *key);
extern void BGSInventoryItem_SetEquipState(void *item, bool enabled, void *context, void *extra,
                          uint32_t value, bool reserved, bool alternate);
// src: reasoned — resolves an item and forwards the requested state and
// context.
void UpdateResolvedItemState(void *owner, const void *key, uint32_t value,
                             void *context, bool enabled, void *extra,
                             bool alternate) {
  void *item = BGSInventoryInterface_RequestInventoryItem(owner, key);
  if (item)
    BGSInventoryItem_SetEquipState(item, enabled, context, extra, value, false, alternate);
}
}   // namespace f4m_1401a3c30

// @f4 0x1401a3c80
// BGSInventoryInterface::RemoveItemExtra   bgsinventoryinterface.cpp:493
namespace f4m_1401a3c90 {
struct StackObj40
{
    void* m0; // +0x0
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int BSUntypedPointerHandle_hNull;
extern unsigned char DAT_142c5c940[];
extern unsigned char DAT_142c5c988[];
void* BGSInventoryInterface_RequestInventoryItem(void*, void*, int, void*);
void BGSInventoryItem_FindAndWriteStackData(void*, void*, void*, int, void*);

void BGSInventoryInterface_RemoveItemExtra(void* apThis, void* arHandleID, int aeExtraType, void* apExtra)
{
    StackObj30 tmp;
    StackObj40 tmp2;
    int tmp3;
    tmp.m8 = apExtra;
    tmp2.m8 = 0x1; tmp2.m8_hi = 0x0;
    tmp.m0 = DAT_142c5c940;
    tmp2.m10 = aeExtraType;
    tmp2.m0 = DAT_142c5c988;
    void* result = BGSInventoryInterface_RequestInventoryItem(apThis, arHandleID, aeExtraType, apExtra);
    if (result != 0)
    {
        tmp3 = BSUntypedPointerHandle_hNull;
        BGSInventoryItem_FindAndWriteStackData(result, &tmp, &tmp2, 0, &tmp3);
    }
}
}   // namespace f4m_1401a3c90

// @f4 0x1401a3d00
// BGSInventoryInterface::RemoveItemExtra   bgsinventoryinterface.cpp:478
namespace f4m_1401a3d10 {
struct InventoryList;
struct InventoryItem;
struct InventoryListeners;
struct FormID
{
    uint32_t value;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct CheckStackID
{
    const void* vtable;
    uint32_t stackID;
};

struct RemoveExtra
{
    struct WritePolicy
    {
        const void* vtable;
        bool splitStacks;
        bool transferEquipped;
    } policy;

    uint32_t extraType;
};

extern const void* const DAT_142c5c928[];
extern const void* const DAT_142c5c988[];
extern uint32_t BSUntypedPointerHandle_hNull;

InventoryItem* BGSInventoryInterface_RequestInventoryItem(InventoryList* inventory, const FormID& itemID);
void BGSInventoryItem_FindAndWriteStackData(InventoryItem* item, const CheckStackID& check, RemoveExtra& remove,
                   bool splitStack, const ReferenceHandle& owner);
void BSTEventSource_Notify(InventoryListeners* listeners, InventoryItem* const& item);

void BGSInventoryInterface_RemoveItemExtra_2(InventoryList* inventory, const FormID& itemID, uint32_t extraType, uint32_t stackID)
{
    const CheckStackID check = {DAT_142c5c928, stackID};
    RemoveExtra remove = {{DAT_142c5c988, true, false}, extraType};
    InventoryItem* item = BGSInventoryInterface_RequestInventoryItem(inventory, itemID);
    if (item)
    {
        const ReferenceHandle owner = {BSUntypedPointerHandle_hNull};
        BGSInventoryItem_FindAndWriteStackData(item, check, remove, false, owner);
    }

    const uint32_t uniqueIDExtra = 0x49;
    if (extraType == uniqueIDExtra)
    {
        const size_t listenersOffset = 0x60;
        unsigned char* storage = reinterpret_cast<unsigned char*>(inventory);
        BSTEventSource_Notify(reinterpret_cast<InventoryListeners*>(storage + listenersOffset),
                       BGSInventoryInterface_RequestInventoryItem(inventory, itemID));
    }
}
}   // namespace f4m_1401a3d10

// @f4 0x1401a3dc0
// BGSInventoryInterface::ModItemCount   bgsinventoryinterface.cpp:506
namespace f4m_1401a3dd0 {
struct InventoryList;
struct InventoryItem;
struct FormID
{
    uint32_t value;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct CheckStackID
{
    const void* vtable;
    uint32_t stackID;
};

struct ModifyStackCount
{
    struct WritePolicy
    {
        const void* vtable;
        bool splitStacks;
        bool transferEquipped;
    } policy;
    int32_t countDelta;
};

extern const void* const DAT_142c5c928[];
extern const void* const DAT_142c5c968[];
extern uint32_t BSUntypedPointerHandle_hNull;

InventoryItem* BGSInventoryInterface_RequestInventoryItem(InventoryList* inventory, const FormID& itemID);
void BGSInventoryItem_FindAndWriteStackData(InventoryItem* item, const CheckStackID& check, ModifyStackCount& modify,
                   bool splitStack, const ReferenceHandle& owner);

void BGSInventoryInterface_ModItemCount(InventoryList* inventory, const FormID& itemID, int32_t countDelta, uint32_t stackID)
{
    const CheckStackID check = {DAT_142c5c928, stackID};
    ModifyStackCount modify = {{DAT_142c5c968, false, false}, countDelta};
    InventoryItem* item = BGSInventoryInterface_RequestInventoryItem(inventory, itemID);
    if (item)
    {
        const ReferenceHandle owner = {BSUntypedPointerHandle_hNull};
        BGSInventoryItem_FindAndWriteStackData(item, check, modify, false, owner);
    }
}
}   // namespace f4m_1401a3dd0

// @f4 0x1401a3e40
// BGSInventoryInterface::SetQuickkeyIndex   bgsinventoryinterface.cpp:519
namespace f4m_1401a3e50 {
extern "C" void* BGSInventoryInterface_RequestInventoryItem(void* self);
extern "C" void BGSInventoryItem_SetQuickkeyIndex(void* self, uint32_t a, uint8_t b);
extern "C" void BSTEventSource_Notify(void* self, void** item);

struct Cls_1401a3e50 {
    uint8_t unk00[0x60];
    uint8_t unk60[0x10];
};

extern "C" void BGSInventoryInterface_SetQuickkeyIndex(Cls_1401a3e50* self, uint32_t a, uint32_t b, uint8_t c)
{
    void* rbx = BGSInventoryInterface_RequestInventoryItem(self);
    if (rbx != nullptr) {
        BGSInventoryItem_SetQuickkeyIndex(rbx, b, c);
        void* tmp = rbx;
        BSTEventSource_Notify(&self->unk60, &tmp);
    }
}
}   // namespace f4m_1401a3e50

// @f4 0x1401a3eb0
// BGSInventoryInterface::ToggleFavorite   bgsinventoryinterface.cpp:532
namespace f4m_1401a3ec0 {
struct Obj { uint8_t unknown0[0x60]; void* f60; };
void* BGSInventoryInterface_RequestInventoryItem(Obj* a);
void BGSInventoryItem_ToggleFavorite(void* p, int c);
void BSTEventSource_Notify(void* slot, void** value);

// Resolves a child, configures it, and links it into the object's slot.
void BGSInventoryInterface_ToggleFavorite(Obj* a, void* b, int c)
{
    void* p = BGSInventoryInterface_RequestInventoryItem(a);
    if (p) {
        BGSInventoryItem_ToggleFavorite(p, c);
        void* slot = p;
        BSTEventSource_Notify(&a->f60, &slot);
    }
}
}   // namespace f4m_1401a3ec0

// @f4 0x1401a3f10
// BGSInventoryInterface::ForceMergeStacks   bgsinventoryinterface.cpp:547
namespace f4m_1401a3f20 {
struct Inventory;
struct InventoryEntry;
struct InventoryHandle;

InventoryEntry* BGSInventoryInterface_RequestInventoryItem(Inventory* inventory, const InventoryHandle& handle);
uint32_t BGSInventoryItem_GetStackCount(const InventoryEntry* entry);
void BGSInventoryItem_MergeStacks(InventoryEntry* entry);

bool BGSInventoryInterface_ForceMergeStacks(Inventory* inventory, const InventoryHandle& handle)
{
    InventoryEntry* entry = BGSInventoryInterface_RequestInventoryItem(inventory, handle);
    if (entry)
    {
        const uint32_t previousCount = BGSInventoryItem_GetStackCount(entry);
        BGSInventoryItem_MergeStacks(entry);
        return BGSInventoryItem_GetStackCount(entry) != previousCount;
    }
    return false;
}
}   // namespace f4m_1401a3f20

// @f4 0x1401a3f60
// BGSInventoryInterface::RemoveAllAgents   bgsinventoryinterface.cpp:581
namespace f4m_1401a3f70 {
// addr: 0x1401a3f70
// src: public symbol PC_PDB_2019 0x1401a3f70

// BGSInventoryInterface::RemoveAllAgents

extern "C" __declspec(dllimport) void EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* section);

extern unsigned char AgentLock_cs[];



class BSPointerHandle_1401a3f70
{
public:
    BSPointerHandle_1401a3f70() : handle(0) {}
    BSPointerHandle_1401a3f70(const BSPointerHandle_1401a3f70& other) : handle(other.handle) {}
    unsigned int handle;
};

// An entry in the agent array. src: PC_PDB_2019 0x1401a3f70
struct Agent_1401a3f70
{
    unsigned int unk0;     // 0x00
    unsigned int handle;   // 0x04
    unsigned int unk8;     // 0x08
};

// BSTArray<Agent_1401a3f70, BSTArrayHeapAllocator>. src: PC_PDB_2019 0x1401a3f70
struct AgentArrayType_1401a3f70 : BSTArrayHeapAllocator, BSTArrayBase
{
    void RemoveAt(unsigned int index) { unsigned int iSize = size; if (iSize == 1) { if (data != nullptr) size = 0; } else { MoveItems(data, index, index + 1, iSize - index - 1, 12); --size; } }
};

// src: PC_PDB_2019 0x1401a3f70
class BGSInventoryInterface_1401a3f70
{
public:
    void BGSInventoryInterface_RemoveAllAgents(BSPointerHandle_1401a3f70 ahListOwner);
    char pad[0xb8];
    AgentArrayType_1401a3f70 AgentArray;  // 0xb8

};

void BGSInventoryInterface_1401a3f70::BGSInventoryInterface_RemoveAllAgents(BSPointerHandle_1401a3f70 ahListOwner)
{
    EnterCriticalSection(AgentLock_cs);

    for (int index = static_cast<int>(this->AgentArray.size) - 1; index >= 0; --index)
    {
        if (static_cast<Agent_1401a3f70*>(this->AgentArray.data)[index].handle == ahListOwner.handle)
            this->AgentArray.RemoveAt(index);
    }

    LeaveCriticalSection(AgentLock_cs);
}
}   // namespace f4m_1401a3f70

// @f4 0x1401a4040
// BGSInventoryInterface::HandleItemRemoval   bgsinventoryinterface.cpp:595
namespace f4m_1401a4050 {
class TESObjectREFR;

template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }

private:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle == other.handle; }

private:
    Handle handle;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }

    void RemoveAt(unsigned int index)
    {
        if (size == 1) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

class BGSInventoryInterface {
public:
    void HandleItemRemoval(BSPointerHandle<TESObjectREFR> owner, unsigned int removedStackID,
                           unsigned int replacementStackID);

private:
    struct Agent {
        unsigned int itemHandle;
        BSPointerHandle<TESObjectREFR> owner;
        unsigned short stackID;
        unsigned short refCount;
    };

    char inventoryData[0xb8];
    BSTArray<Agent> agents;
};

extern "C" CRITICAL_SECTION AgentLock_cs;

// src: PC_PDB_2019 0x1401a4050
void BGSInventoryInterface::HandleItemRemoval(BSPointerHandle<TESObjectREFR> owner,
                                              unsigned int removedStackID,
                                              unsigned int replacementStackID)
{
    EnterCriticalSection(&AgentLock_cs);
    bool searching = true;
    for (unsigned int index = 0; searching && index < agents.size; ++index) {
        const Agent& agent = agents[index];
        if (agent.owner == owner && agent.stackID == removedStackID) {
            agents.RemoveAt(index);
            searching = false;
        }
    }

    searching = true;
    for (unsigned int index = 0; searching && index < agents.size; ++index) {
        Agent& agent = agents[index];
        if (agent.owner == owner && agent.stackID == replacementStackID) {
            agent.stackID = static_cast<unsigned short>(removedStackID);
            searching = false;
        }
    }
    LeaveCriticalSection(&AgentLock_cs);
}
}   // namespace f4m_1401a4050

// @f4 0x1401a4160
// BGSInventoryInterface::IncRefCount   bgsinventoryinterface.cpp:169
namespace f4m_1401a4170 {
// Under the global lock (AgentLock_cs), looks the key up in the table at +0xb8 (FindFirstGreaterEqualSorted_f, which reports
// whether it found the entry) and, when found, increments that entry's use count (16 bits at +0xa of the 12-byte
// entries). Real names unknown.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

extern _RTL_CRITICAL_SECTION AgentLock_cs;

struct Entry1401a4170
{
    char unk00[0x0a];
    uint16_t useCount;   // 0a
};

struct Cache1401a4170;

struct Table1401a4170
{
    uint32_t FindFirstGreaterEqualSorted_f(void* key, Cache1401a4170* owner, bool* found);

    Entry1401a4170* entries;   // 00
};

struct Cache1401a4170
{
    void AddUse(void* key);

    char unk00[0xb8];
    Table1401a4170 table;   // b8
};

void Cache1401a4170::AddUse(void* key)
{
    EnterCriticalSection(&AgentLock_cs);
    {
        bool found = false;
        uint32_t index = table.FindFirstGreaterEqualSorted_f(key, this, &found);
        if (found)
            ++table.entries[index].useCount;
    }
    LeaveCriticalSection(&AgentLock_cs);
}
}   // namespace f4m_1401a4170

// @f4 0x1401a41e0
// BGSInventoryInterface::DecRefCount   bgsinventoryinterface.cpp:183
namespace f4m_1401a41f0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

extern uint8_t AgentLock_cs;

struct Entry {
    uint32_t a;
    uint32_t b;
    uint16_t c;
    uint16_t count;
};

struct Array {
    Entry* data;
};

struct Object {
    uint8_t data[0xb8];
    Array entries;
};

uint32_t FindFirstGreaterEqualSorted_f(Array*, void*, Object*, bool*);
void BSTArray_Remove(Array*, uint32_t, uint32_t);

static inline void RemoveEntry(Array* arr, void* arg, Object* self)
{
    bool found = false;
    uint32_t idx = FindFirstGreaterEqualSorted_f(arr, arg, self, &found);
    if (found)
    {
        if (arr->data[idx].count != 0)
        {
            arr->data[idx].count--;
        }
        if (arr->data[idx].count == 0)
        {
            BSTArray_Remove(arr, idx, 1);
        }
    }
}

void BGSInventoryInterface_DecRefCount(Object* self, void* arg)
{
    EnterCriticalSection(&AgentLock_cs);
    RemoveEntry(&self->entries, arg, self);
    LeaveCriticalSection(&AgentLock_cs);
}
}   // namespace f4m_1401a41f0

// @f4 0x1401a42c0
// <lambda_e2efda42fa69be78306f2e30543833c9>::operator()   bgsinventoryinterface.cpp:345
namespace f4m_1401a42d0 {
// Tests the object for the given internal state.  src: traced callee
extern "C" bool ExtraDataList_GetExtraFlag(void* object, uint32_t state);

// Resolves the object into a lookup key.  src: traced callee
extern "C" void* ExtraDataList_GetInstanceData(void* object);

// A global object used as the second call argument.  src: reasoned name
extern "C" void* DAT_1459d7430;

// The invoker table of the callback object.  src: reasoned name
struct CallbackVtable {
    void* slot0;                                       // 0x00
    bool (*invoke)(void* self, void* a, void* b);      // 0x08
};

// A callback object: a vtable followed by its captured state.
// src: reasoned name
struct Callback {
    CallbackVtable* vtable;  // 0x00
};

// The holder of the callback at offset 8.  src: reasoned name
struct CallbackHolder {
    uint8_t pad00[0x08];  // 0x00
    Callback callback;    // 0x08
};

// The intermediate link.  src: reasoned name
struct CallbackOwner {
    CallbackHolder* holder;  // 0x00
};

// The object updated by the call.  src: reasoned name
struct Self {
    CallbackOwner* owner;  // 0x00
    uint32_t* out;         // 0x08
    uint32_t* counter;     // 0x10
};

// The parameter block: the object at 0x18.  src: reasoned name
struct Param {
    uint8_t pad00[0x18];  // 0x00
    void* object;         // 0x18
};

// Runs the callback and copies the counter out on success.
// src: reasoned name

int32_t lambda_e2efda42_op_call(Self* self, Param* param)
{
    if (ExtraDataList_GetExtraFlag(param->object, 0x20))
        goto fail;

    {
        void* global = DAT_1459d7430;
        if (!self->owner->holder->callback.vtable->invoke(
                &self->owner->holder->callback, global,
                ExtraDataList_GetInstanceData(param->object)))
            goto fail;
    }

    *self->out = *self->counter;
    return 0;

fail:
    ++*self->counter;
    return 1;
}
}   // namespace f4m_1401a42d0

// @f4 0x1401a4380
// <lambda_4d59f1ce8dcb1d06d33e14fcd6275c7d>::operator()   bgsinventoryinterface.cpp:378
namespace f4m_1401a4390 {
bool ExtraDataList_GetExtraFlag(void *object, uint32_t mode);

int32_t lambda_4d59f1ce_op_call(void *object, void *input) {
  char *bytes = static_cast<char *>(object);
  char *source = static_cast<char *>(input);
  bool result = ExtraDataList_GetExtraFlag(*reinterpret_cast<void **>(source + 0x18), 0x20);
  if (!result) {
    **reinterpret_cast<int32_t **>(bytes) =
        **reinterpret_cast<int32_t **>(bytes + 8);
    **reinterpret_cast<int32_t **>(bytes + 0x10) =
        *reinterpret_cast<int32_t *>(source + 0x20);
    return 0;
  }
  ++**reinterpret_cast<int32_t **>(bytes + 8);
  return 1;
}
}   // namespace f4m_1401a4390

// @f4 0x1401a43f0
// <lambda_595e6994ea8a7796cb64c7cabf9fd838>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401a4400 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_595e6994_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401a4400

// @f4 0x1401a4470
// <lambda_9b51f70248721b9f6a5391b485436b0c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401a4480 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_9b51f702_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401a4480

// @f4 0x1401a4520
// <lambda_743d3a10cbdfe2efefd7049bd8e035c7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401a4530 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_743d3a10_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401a4530

// @f4 0x1401a4570
// <lambda_743d3a10cbdfe2efefd7049bd8e035c7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401a4580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_743d3a10(ManagedObject* const& object)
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
}   // namespace f4m_1401a4580

// @f4 0x1401a45f0
// <lambda_4bf0c2f9957e51534596db7d3be812e0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401a4600 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_4bf0c2f9_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401a4600

// @f4 0x1401a4610
// <lambda_4bf0c2f9957e51534596db7d3be812e0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401a4620 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4bf0c2f9(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401a4620

// @f4 0x1401a4640
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::Add<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>   bstarray.inl:653
namespace f4m_1401a4650 {
// src: PC_PDB_2019 0x1401a4650

class TESObjectREFR;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class BGSInventoryInterface {
public:
    // One inventory agent (12 bytes).  src: PC_PDB_2019 (BGSInventoryInterface::Agent)
    struct Agent {
        Agent(unsigned int auiHandleID, BSPointerHandle<TESObjectREFR> ahOwner, unsigned int auiItemIndex)
            : uiHandleID(auiHandleID), hOwner(ahOwner), usItemIndex((uint16_t)auiItemIndex), usRefCount(1) {}
        uint32_t uiHandleID;
        BSPointerHandle<TESObjectREFR> hOwner;
        uint16_t usItemIndex;
        uint16_t usRefCount;
    };
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1, class P2>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2);

private:
    template <class P0, class P1, class P2>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1, P2 aP2) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1, aP2);
        }
    }
};

// Appends an agent built in place; returns its index, or -1.  src: PC_PDB_2019 0x1401a4650
template <>
template <>
unsigned int BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::Add<unsigned int, BSPointerHandle<TESObjectREFR>, unsigned int>(unsigned int aP0, BSPointerHandle<TESObjectREFR> aP1, unsigned int aP2)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BGSInventoryInterface::Agent));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<unsigned int, BSPointerHandle<TESObjectREFR>, unsigned int>(uiIndex, 1, aP0, aP1, aP2);
    }
    return uiIndex;
}
}   // namespace f4m_1401a4650

// @f4 0x1401a4750
// Find<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>,BSTAr   bstarrayalg.h:197
namespace f4m_1401a4760 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTEventSink<InventoryInterface::FavoriteChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_FavoriteChangedEvent* a, const BSTEventSinkInventoryInterface_FavoriteChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key, uint32_t start, BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401a4760

// @f4 0x1401a47a0
// Find<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>   bstarrayalg.h:220
namespace f4m_1401a47b0 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401a47b0

// @f4 0x1401a47f0
// FindFirstGreaterEqualSorted<BGSInventoryInterface::Agent,BGSInventoryInterface,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.inl:210
namespace f4m_1401a4800 {
// One entry of the searched array: a 32-bit key followed by two payload fields.
struct KeyedEntry {
    uint32_t key;
    uint32_t payload;
    uint32_t extra;
};

// The searched dynamic array: the element block, its capacity and the element count.
struct KeyedEntryArray {
    KeyedEntry* entries;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;
};

// Binary search of the array for the entry whose key matches; reports whether it was found
// and returns its index, or the index where the entry would be inserted.
// src: reasoned name (ordered keyed array lookup)
int FindFirstGreaterEqualSorted_f(KeyedEntryArray* array, const uint32_t* key, uint32_t unusedFlags, bool* found)
{
    *found = false;
    int count = (int)array->count;
    int foundIndex = -1;
    if (count == 0) {
        return 0;
    }

    int low = 0;
    int high = count - 1;
    while (low <= high && foundIndex == -1) {
        uint32_t mid = low + ((high - low) >> 1);
        uint32_t searchKey = *key;
        uint32_t entryKey = array->entries[mid].key;
        int compare = (searchKey < entryKey) ? -1 : (int)(searchKey > entryKey);
        if (compare > 0) {
            low = mid + 1;
        } else if (compare < 0) {
            high = mid - 1;
        } else {
            foundIndex = mid;
            *found = true;
        }
    }

    if (foundIndex != -1) {
        return foundIndex;
    }
    return low;
}
}   // namespace f4m_1401a4800

// @f4 0x1401a4920
// BGSInventoryItem::ForEachStack<<lambda_4d59f1ce8dcb1d06d33e14fcd6275c7d> >   bgsinventoryitem.h:265
namespace f4m_1401a4930 {
// addr: 0x1401a4930
// src: BGSInventoryItem_ForEachStack_2 reasoned from disassembly
struct ExtraBase_1401a4930 {};
enum EXTRA_FLAGS_ENUM : int { EF_20 = 0x20 };
struct ExtraDataList : ExtraBase_1401a4930 { bool GetExtraFlag(EXTRA_FLAGS_ENUM f) const; };
struct Stack_1401a4930 { void* pad0; void* pad1; Stack_1401a4930* next; ExtraDataList* extra; unsigned int count; };
struct Item_1401a4930 { void* obj; Stack_1401a4930* stacks; };
struct Fn_1401a4930 { unsigned int* a; unsigned int* b; unsigned int* c; };
int BGSInventoryItem_ForEachStack_2(Item_1401a4930* self, Fn_1401a4930* fn)
{
 int r = 1;
 Stack_1401a4930* s = self->stacks;
 while (s != 0) {
    if (!s->extra->GetExtraFlag((EXTRA_FLAGS_ENUM)0x20)) {
        *fn->a = *fn->b; *fn->c = s->count; r = 0;
    } else { ++*fn->b; r = 1; }
    s = s->next;
 if (r == 1) continue;
 break;
 }
 return r;
}
}   // namespace f4m_1401a4930

// @f4 0x1401a4980
// BGSInventoryItem::ForEachStack<<lambda_e2efda42fa69be78306f2e30543833c9> >   bgsinventoryitem.h:265
namespace f4m_1401a4990 {
struct TESForm;
bool ExtraDataList_GetExtraFlag(TESForm* form, uint32_t flag);
void* ExtraDataList_GetInstanceData(TESForm* form);

extern void* DAT_1459d7430;

class FormChecker {
public:
    virtual void v00();
    virtual bool Check(void* filter, void* data);
};

struct CheckTarget {
    void* unk00;
    FormChecker checker;
};

struct SearchContext {
    CheckTarget** target;
    uint32_t* foundIndex;
    uint32_t* index;
};

struct FormNode {
    uint8_t unk00[0x10];
    FormNode* next;
    TESForm* form;
};

struct FormList {
    uint32_t BGSInventoryItem_ForEachStack(SearchContext* context);

    void* unk00;
    FormNode* head;
};

// Finds the first form the checker accepts and records its index; 0 when found.
uint32_t FormList::BGSInventoryItem_ForEachStack(SearchContext* context) {
    uint32_t result = 1;
    for (FormNode* node = head; result == 1 && node; node = node->next) {
        bool accepted = false;
        if (!ExtraDataList_GetExtraFlag(node->form, 0x20)) {
            TESForm* form = node->form;
            void* filter = DAT_1459d7430;
            accepted = (*context->target)->checker.Check(filter, ExtraDataList_GetInstanceData(form));
        }
        if (accepted) {
            *context->foundIndex = *context->index;
            result = 0;
        } else {
            ++*context->index;
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_1401a4990

// @f4 0x1401a4a30
// IsInArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>,   bstarrayalg.h:305
namespace f4m_1401a4a40 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTEventSink<InventoryInterface::FavoriteChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_FavoriteChangedEvent* a, const BSTEventSinkInventoryInterface_FavoriteChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key, BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401a4a40

// @f4 0x1401a4a90
// IsInArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>   bstarrayalg.h:310
namespace f4m_1401a4aa0 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401a4aa0

// @f4 0x1401a4da0
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401a4db0 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSTEventSinkInventoryInterface_FavoriteChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::BSTArray_Add(BSTEventSinkInventoryInterface_FavoriteChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(data)[index]) BSTEventSinkInventoryInterface_FavoriteChangedEvent*(item);
    }
    return index;
}
}   // namespace f4m_1401a4db0

// @f4 0x1401a4e00
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a4e10 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
}
}   // namespace f4m_1401a4e10

// @f4 0x1401a4e40
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a4e50 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSInventoryInterface_AgentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BGSInventoryInterface::Agent) */);
}
}   // namespace f4m_1401a4e50

// @f4 0x1401a4e80
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a4e90 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401a4e90

// @f4 0x1401a4eb0
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a4ec0 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSInventoryInterface_AgentArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401a4ec0

// @f4 0x1401a4f40
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401a4f50 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
}
}   // namespace f4m_1401a4f50

// @f4 0x1401a4f70
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401a4f80 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSInventoryInterface_AgentArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(BGSInventoryInterface::Agent) */);
}
}   // namespace f4m_1401a4f80

// @f4 0x1401a4fc0
// BSTEventSource<InventoryInterface::FavoriteChangedEvent>::Notify   bstevent.h:207
namespace f4m_1401a4fd0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401a4fd0Functor {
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
        Unknown1401a4fd0Functor functor;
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

class UnknownEvent1401a4fd0;
class Unknown1401a4fd0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1401a4fd0 {
public:
    virtual ~UnknownSink1401a4fd0();
    virtual int ProcessEvent(const UnknownEvent1401a4fd0* event, Unknown1401a4fd0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1401a4fd0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1401a4fd0*> sinks;
    BSTArray<UnknownSink1401a4fd0*> pendingRegisters;
    BSTArray<UnknownSink1401a4fd0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent1401a4fd0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1401a4fd0::BSTEventSource_Notify(const UnknownEvent1401a4fd0* event)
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
}   // namespace f4m_1401a4fd0

// @f4 0x1401a5340
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1401a5350 {
void BSTArrayBase_MoveItems( void* base, void* data, uint32_t dstIndex, uint32_t srcIndex, uint32_t count, uint32_t elemSize );

struct Entry12 // src: reasoned
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct BSTArrayBase // src: RTTI
{
    uint32_t size;
};

struct BSTArrayHeapAllocator12 // src: reasoned
{
    Entry12* data;
    uint32_t capacity;
};

struct Array12 : BSTArrayHeapAllocator12 // src: reasoned
{
    BSTArrayBase base;

    void BSTArray_Remove( uint32_t pos, uint32_t count );
};

void Array12::BSTArray_Remove( uint32_t pos, uint32_t count )
{
    if ( count == base.size )
    {
        if ( data != nullptr )
        {
            base.size = 0;
        }
    }
    else
    {
        BSTArrayBase_MoveItems( &base, data, pos, pos + count, base.size - pos - count, sizeof( Entry12 ) );
        base.size -= count;
    }
}
}   // namespace f4m_1401a5350

// @f4 0x1401a53a0
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1401a53b0 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
    size -= count;
}
}   // namespace f4m_1401a53b0

// @f4 0x1401a5400
// BGSInventoryItem::StackDataCompareFunctor::UseDefaultStackIfNoMatch   bgsinventoryitem.h:299
namespace f4m_1401a5410 {
// Always false (a trivial override).
bool BGSInventoryItem_StackDataCompareFunctor_UseDefaultStackIfNoMatch()
{
    return false;
}
}   // namespace f4m_1401a5410

// @f4 0x1401a5410
// RemoveExtraFunctor::WriteDataImpl   bgsinventoryinterface.cpp:470
namespace f4m_1401a5420 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Obj_1401a5420 {
    uint8_t unk00[0x10];
    uint8_t flag10;
};

struct LockTarget_1401a5420 {
    uint8_t unk00[8];
    uint8_t data08[0x18];
    BSReadWriteLock lock20;
};

struct Arg3_1401a5420 {
    uint8_t unk00[0x18];
    LockTarget_1401a5420* target18;
};

extern "C" void BaseExtraList_RemoveExtra(void* p, uint8_t flag);

void RemoveExtraFunctor_WriteDataImpl(Obj_1401a5420* self, void*, Arg3_1401a5420* arg3) {
    LockTarget_1401a5420* t = arg3->target18;
    uint8_t flag = self->flag10;
    AutoWriteLock guard(&t->lock20);
    BaseExtraList_RemoveExtra(t->data08, flag);
}
}   // namespace f4m_1401a5420

// @f4 0x1401a5460
// SetPlayerHasTakenStackFunctor::WriteDataImpl   bgsinventoryinterface.cpp:409
namespace f4m_1401a5470 {
class ExtraDataList;
class TESBoundObject;
struct InventoryStack
{
    virtual ~InventoryStack();
    uint32_t refCount;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

class StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(TESBoundObject& baseObject, InventoryStack& stack) = 0;
private:
    bool shouldSplitStacks;
    bool transferEquippedToSplitStack;
};

extern void ExtraDataList_SetExtraFlag(ExtraDataList* extra, uint32_t flag, bool enabled);

class SetPlayerHasTakenStackFunctor : public StackDataWriteFunctor
{
public:
    void SetPlayerHasTakenStackFunctor_WriteDataImpl(TESBoundObject&, InventoryStack& stack);
};

void SetPlayerHasTakenStackFunctor::SetPlayerHasTakenStackFunctor_WriteDataImpl(TESBoundObject&, InventoryStack& stack)
{
    ExtraDataList_SetExtraFlag(stack.extra, 0x20, true);
}
}   // namespace f4m_1401a5470

// @f4 0x1401a5480
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_1401a5490 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401a5490 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_1401a5490* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401a5490

// @f4 0x1401a54a0
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_1401a54b0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401a54b0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_2(Owner_1401a54b0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401a54b0

// @f4 0x1401a54c0
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1401a54d0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1401a54d0

// @f4 0x1401a54f0
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1401a5500 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
};

struct Arg1
{
	unsigned __int64 u0;
};



Arg1* BSTArray_end_2(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u10)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = apThis->u0 + (((unsigned __int64)apThis->u10 * 3) * 4);
	return apArg1;
}
}   // namespace f4m_1401a5500

// @f4 0x1429aee40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429aee50 {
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
}   // namespace f4m_1429aee50

// @f4 0x1429aee70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429aee80 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429aee80

// @f4 0x1429aee80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429aee90 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429aee90

// @f4 0x1429aee90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429aeea0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429aeea0

// @f4 0x1429aeea0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429aeeb0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429aeeb0

// @f4 0x1429aeeb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429aeec0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429aeec0

// @f4 0x1429aeec0
// AgentLock::`dynamic initializer for 'cs''   bgsinventoryinterface.cpp:31
namespace f4m_1429aeed0 {
extern unsigned char AgentLock_cs[];
extern unsigned char AgentLock_destroy_cs[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void AgentLock_init_cs()
{
    InitializeCriticalSection(&AgentLock_cs);
    atexit_f((void (*)())&AgentLock_destroy_cs);
}
}   // namespace f4m_1429aeed0

// @f4 0x142b59510
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b59520 {
class BSHandleRefObject142b59520 {
public:
    virtual ~BSHandleRefObject142b59520();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b59520 {
    BSHandleRefObject142b59520* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b59520 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b59520()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b59520* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b59520* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b59520

// @f4 0x142b59570
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b59580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b59580

// @f4 0x142b59580
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b59590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b59590

// @f4 0x142b59590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b595a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b595a0

// @f4 0x142b595a0
// AgentLock::`dynamic atexit destructor for 'cs''
namespace f4m_142b595b0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION AgentLock_cs;

void AgentLock_destroy_cs_2()
{
    DeleteCriticalSection(&AgentLock_cs);
}
}   // namespace f4m_142b595b0
