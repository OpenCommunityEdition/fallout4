#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <float.h>
#include "BSTArray_inst.h"
#include <cstdint>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <type_traits>

// @f4 0x140aec780
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140aec790 {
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
}   // namespace f4m_140aec790

// @f4 0x140aec7d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aec7e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140aec7e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140aec7e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140aec7e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140aec7e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140aec7e0** item)
{
    EntryManager140aec7e0* manager = DAT_1458cd0a0;
    Entry140aec7e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140aec7e0

// @f4 0x140aec820
// InventoryUserUIInterfaceEntry::GetEntryCount   inventoryuseruiinterface.cpp:160
namespace f4m_140aec830 {
// addr: 0x140aec830

namespace BSContainer {
enum ForEachResult_140aec830 {
    Stop = 0,
    Continue = 1,
};
}

class BGSInventoryItem_140aec830 {
public:
    class Stack_140aec830 {
    public:
        virtual ~Stack_140aec830();

        uint32_t uiRefCount;
        Stack_140aec830* pNextStack;
        void* pExtra;
        int32_t iCount;
    };

    template <class F>
    BSContainer::ForEachResult_140aec830 ForEachStack(const F& arFunctor) const {
        BSContainer::ForEachResult_140aec830 eResult = BSContainer::Continue;
        Stack_140aec830* pStack = pStackData;
        do {
            if (!pStack) {
                break;
            }
            eResult = arFunctor(pStack);
            pStack = pStack->pNextStack;
        } while (eResult == BSContainer::Continue);
        return eResult;
    }

    void* pObject;
    Stack_140aec830* pStackData;
};

struct BGSInventoryInterface_140aec830;

// BGSInventoryInterface::RequestInventoryItem
const BGSInventoryItem_140aec830* BGSInventoryInterface_RequestInventoryItem(const BGSInventoryInterface_140aec830* apThis, const uint32_t& auiHandleID);

// The BGSInventoryInterface singleton instance.
extern BGSInventoryInterface_140aec830* DAT_1458d4980;

namespace InventoryInterface {
struct Handle_140aec830 {
    uint32_t id;
};
}

// The heap block of a BSTSmallArray, or its in-place buffer when the top bit of the capacity word is set.
template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator_140aec830 {
public:
    const void* GetData() const {
        if (uiCapacityFlags & 0x80000000) {
            return LocalBuffer;
        }
        return pHeapBuffer;
    }

    uint32_t uiCapacityFlags;
    union {
        void* pHeapBuffer;
        char LocalBuffer[SIZE];
    };
};

template <class T, uint32_t N>
class BSTSmallArray_140aec830 : public BSTSmallArrayHeapAllocator_140aec830<sizeof(T) * N>, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->GetData())[auiIndex]; }
};

template <class F>
struct EntryStackLambda_140aec830;

class InventoryUserUIInterfaceEntry_140aec830 {
public:
    unsigned int InventoryUserUIInterfaceEntry_GetEntryCount() const;

    // InventoryUserUIInterfaceEntry::ForEachStack: calls the functor for each stack of the item the entry lists
    template <class F>
    void ForEachStack(F& afunctor) const {
        const BGSInventoryItem_140aec830* pItem = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, hInvHandle.id);
        if (pItem) {
            uint32_t uiourStackID = 0;
            uint32_t uiitemStackID = 0;
            EntryStackLambda_140aec830<F> lambda = { *this, uiourStackID, uiitemStackID, afunctor };
            pItem->ForEachStack(lambda);
        }
    }

    InventoryInterface::Handle_140aec830 hInvHandle;
    BSTSmallArray_140aec830<unsigned short, 4> usStackIndexA;
};

// Captures of the stack walking lambda, all by reference.
template <class F>
struct EntryStackLambda_140aec830 {
    BSContainer::ForEachResult_140aec830 operator()(const BGSInventoryItem_140aec830::Stack_140aec830* apStack) const {
        BSContainer::ForEachResult_140aec830 eResult = BSContainer::Continue;
        if (entry.usStackIndexA[uiourStackID] == uiitemStackID) {
            eResult = functor(apStack);
            ++uiourStackID;
            if (eResult == BSContainer::Continue && uiourStackID == entry.usStackIndexA.size) {
                eResult = BSContainer::Stop;
            }
        }
        ++uiitemStackID;
        return eResult;
    }

    const InventoryUserUIInterfaceEntry_140aec830& entry;
    uint32_t& uiourStackID;
    uint32_t& uiitemStackID;
    F& functor;
};

// Captures of the count lambda, by reference.
struct EntryCountLambda_140aec830 {
    BSContainer::ForEachResult_140aec830 operator()(const BGSInventoryItem_140aec830::Stack_140aec830* apStack) const {
        uicount += apStack->iCount;
        return BSContainer::Continue;
    }

    unsigned int& uicount;
};

// src: public symbol name, PC_PDB_2019 0x140aec830 (InventoryUserUIInterfaceEntry::GetEntryCount)
unsigned int InventoryUserUIInterfaceEntry_140aec830::InventoryUserUIInterfaceEntry_GetEntryCount() const {
    unsigned int uicount = 0;
    EntryCountLambda_140aec830 functor = { uicount };
    ForEachStack(functor);
    return uicount;
}
}   // namespace f4m_140aec830

// @f4 0x140aec8d0
// InventoryUserUIInterfaceEntry::GetIsStolen   inventoryuseruiinterface.cpp:175
namespace f4m_140aec8e0 {
struct LookupHost;
struct VisitTarget;

struct InnerCapture {
    void** source;
    bool* found;
    int* count;
};

struct OuterCapture {
    void* owner;
    int* first;
    int* second;
    InnerCapture* inner;
};

extern LookupHost* DAT_1458d4980;
VisitTarget* BGSInventoryInterface_RequestInventoryItem(LookupHost* host, void* key);
void BGSInventoryItem_ForEachStack(VisitTarget* target, OuterCapture* capture);

bool InventoryUserUIInterfaceEntry_GetIsStolen(void* owner, void** source, int count)
{
    bool found = false;
    if (*source != 0) {
        InnerCapture inner = { source, &found, &count };
        VisitTarget* target = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, owner);
        if (target) {
            int first = 0;
            int second = 0;
            OuterCapture capture = { owner, &first, &second, &inner };
            BGSInventoryItem_ForEachStack(target, &capture);
        }
        return found;
    }
    return false;
}
}   // namespace f4m_140aec8e0

// @f4 0x140aecae0
// InventoryUserUIInterfaceEntry::GetFilterFlag   inventoryuseruiinterface.cpp:229
namespace f4m_140aecaf0 {
struct Item_140aecaf0 {
    uint64_t unk00;
    uint32_t flags;
    uint32_t unk0c;
    uint64_t data;
};

struct Object_140aecaf0 {
    uint16_t length;
};

extern void* DAT_1458d4980;

void* BGSInventoryInterface_RequestInventoryItem(void* manager, void* item);
void* BGSInventoryItem_GetStackAt(void* table, uint16_t key);
void* PipboyInventoryUtils_GetFilterFlag(void* object, void* result);

void* InventoryUserUIInterfaceEntry_GetFilterFlag(Item_140aecaf0* item)
{
    void* table = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, item);
    if (table)
    {
        Object_140aecaf0* key = (Object_140aecaf0*)((item->flags & 0x80000000) ? (char*)item + 0x10 : (char*)item->data);
        void* result = BGSInventoryItem_GetStackAt(table, key->length);
        if (result)
            return PipboyInventoryUtils_GetFilterFlag(table, result);
    }
    return 0;
}
}   // namespace f4m_140aecaf0

// @f4 0x140aecb50
// InventoryUserUIInterfaceEntry::GetIsFavorite   inventoryuseruiinterface.cpp:242
namespace f4m_140aecb60 {
// The global handler object.  src: reasoned name
extern "C" void* DAT_1458d4980;

// The handler.  src: traced callee
extern "C" bool BGSInventoryInterface_IsFavorite(void* a1, void* a2, uint16_t a3);

// The owner with a small-array flag and base.  src: reasoned name
struct SmallArrayOwner {
    uint8_t m_pad000[8];
    uint32_t m_uFlags8;    // +0x08
    uint8_t m_inline10[1]; // +0x10
};

// Invokes the handler on the first word.  src: reasoned name
bool InventoryUserUIInterfaceEntry_GetIsFavorite(SmallArrayOwner* self)
{
    bool result = false;

    void* p = (self->m_uFlags8 & 0x80000000)
                  ? (void*)((char*)self + 0x10)
                  : *(void**)((char*)self + 0x10);
    uint16_t v = *(uint16_t*)p;

    if (BGSInventoryInterface_IsFavorite(DAT_1458d4980, self, v))
        result = true;

    return result;
}
}   // namespace f4m_140aecb60

// @f4 0x140aecba0
// InventoryUserUIInterfaceEntry::GetIsFeaturedItem   inventoryuseruiinterface.cpp:253
namespace f4m_140aecbb0 {
// Finds the inventory item for the entry in the global inventory list (DAT_1458d4980), picks the stack named by the
// entry's first id, and hands it with DAT_1459d7430 to the item object's handler interface (slot 1). Real name
// unknown.

struct InventoryList140aecbb0;
struct Stack140aecbb0;
struct Owner1459d7430;
extern InventoryList140aecbb0* DAT_1458d4980;
extern Owner1459d7430* DAT_1459d7430;

struct ItemObject140aecbb0;

struct InventoryItem140aecbb0
{
    ItemObject140aecbb0* object;   // 00
};

class StackHandler140aecbb0
{
public:
    virtual void Unk00();
    virtual bool HandleStack(Owner1459d7430* owner, Stack140aecbb0* stack);
};

struct HandlerHolder140aecbb0
{
    void* unk00;
    StackHandler140aecbb0 handler;   // 08
};

struct Entry140aecbb0
{
    const uint16_t* GetIDs() const { return (flags & 0x80000000) ? (const uint16_t*)&inlineData : heapData; }

    void* unk00;               // 00
    uint32_t flags;            // 08
    union {
        uint16_t* heapData;    // 10
        char inlineData[8];    // 10
    };
};

InventoryItem140aecbb0* BGSInventoryInterface_RequestInventoryItem(InventoryList140aecbb0* list, Entry140aecbb0* entry);
Stack140aecbb0* BGSInventoryItem_GetInstanceData(InventoryItem140aecbb0* item, uint16_t stackID);
HandlerHolder140aecbb0* BGSKeywordForm_GetFormAsKeywordForm(ItemObject140aecbb0* object);

bool InventoryUserUIInterfaceEntry_GetIsFeaturedItem(Entry140aecbb0* entry)
{
    InventoryItem140aecbb0* item = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, entry);
    if (item) {
        Stack140aecbb0* stack = BGSInventoryItem_GetInstanceData(item, entry->GetIDs()[0]);
        HandlerHolder140aecbb0* holder = BGSKeywordForm_GetFormAsKeywordForm(item->object);
        if (holder)
            return holder->handler.HandleStack(DAT_1459d7430, stack);
    }
    return false;
}
}   // namespace f4m_140aecbb0

// @f4 0x140aecd70
// InventoryUserUIInterfaceEntry::SetQuickkeyIndex   inventoryuseruiinterface.cpp:279
namespace f4m_140aecd80 {
struct Localm38;
struct Localm28;
struct Local8;
struct Local18;

struct Localm38
{
	unsigned __int64 u0;
	void* p8;
};

struct Localm28
{
	unsigned __int64 u0;
	void* p8;
	void* p10;
	void* p18;
};

struct Local8
{
	unsigned int u0;
};

struct Local18
{
	unsigned int u0;
};

extern unsigned __int64 DAT_1458d4980;
unsigned __int64 BGSInventoryInterface_RequestInventoryItem(unsigned __int64, unsigned __int64);
unsigned __int64 BGSInventoryItem_ForEachStack_2(unsigned __int64, void*);

void InventoryUserUIInterfaceEntry_SetQuickkeyIndex(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	Localm38 kLocalm38;
	Localm28 kLocalm28;
	Local8 kLocal8;
	Local18 kLocal18;
	kLocalm38.u0 = auiArg0;
	unsigned __int64 v0 = DAT_1458d4980;
	kLocalm38.p8 = &auiArg1;
	unsigned __int64 r0 = BGSInventoryInterface_RequestInventoryItem(v0, auiArg0);
	unsigned __int64 v1;
	v1 = r0;
	if (r0)
	{
	kLocalm28.u0 = auiArg0;
	kLocal8.u0 = 0;
	kLocal18.u0 = 0;
	kLocalm28.p8 = &kLocal8;
	kLocalm28.p10 = &kLocal18;
	kLocalm28.p18 = &kLocalm38;
	unsigned __int64 r1 = BGSInventoryItem_ForEachStack_2(r0, &kLocalm28);
	v1 = r1;
	}
}
}   // namespace f4m_140aecd80

// @f4 0x140aecdf0
// InventoryItemDisplayData::InventoryItemDisplayData   inventoryuseruiinterface.cpp:423
namespace f4m_140aece00 {
extern "C" {
    void BSFixedStringCS_ctor();
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* InventoryItemDisplayData_ctor(TargetObject* self) {
    BSFixedStringCS_ctor();

    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    return self;
}
}   // namespace f4m_140aece00

// @f4 0x140aece20
// InventoryItemDisplayData::InventoryItemDisplayData   inventoryuseruiinterface.cpp:430
namespace f4m_140aece30 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

void BSFixedStringCS_ctor_2();

Object* InventoryItemDisplayData_ctor_2(Object* apThis, Arg1* apArg1)
{
	BSFixedStringCS_ctor_2();
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = (unsigned char)apArg1->u14;
	apThis->u15 = (unsigned char)apArg1->u15;
	apThis->u16 = (unsigned char)apArg1->u16;
	apThis->u17 = (unsigned char)apArg1->u17;
	return apThis;
}
}   // namespace f4m_140aece30

// @f4 0x140aece80
// InventoryItemDisplayData::InventoryItemDisplayData   inventoryuseruiinterface.cpp:436
namespace f4m_140aece90 {
extern "C" {
    void BSFixedStringCS_ctor_3();
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* InventoryItemDisplayData_ctor_3(TargetObject* self) {
    BSFixedStringCS_ctor_3();

    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    return self;
}
}   // namespace f4m_140aece90

// @f4 0x140aeceb0
// InventoryItemDisplayData::InventoryItemDisplayData   inventoryuseruiinterface.cpp:442
namespace f4m_140aecec0 {
// The engine's case-sensitive shared string.  src: PC_PDB_2019 (class name)
// BSFixedStringCS::operator<< (src: PC_PDB_2019), under the name the shared symbol map binds.  src: modding
// community (Buffout 4 PDB)
void** AssignStringHandle(void** appHandle, const char* apString);
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedStringCS();
    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pHandle, apString);
        return *this;
    }
    void* pHandle;
};

// A handle to a reference.  src: PC_PDB_2019 (class names)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    unsigned int iHandle;
};
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
class TESObjectREFR;

class TESForm;
class TESObject;
class TESBoundObject;
class BGSKeyword;
class ExtraDataList;
// The keywords of a form.  src: PC_PDB_2019 (class name)
class BGSKeywordForm {
public:
    // src: PC_PDB_2019 (bound name)
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};
// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class Stack {
    public:
        // src: PC_PDB_2019 (bound name)
        bool HasKeyword(const BGSKeyword* apKeyword, const BGSKeywordForm* apKeywordForm) const;
        uint8_t pad00[0x18];
        ExtraDataList* pExtra;        // +18
    };
    // src: PC_PDB_2019 (bound names)
    const Stack* GetStackAt(unsigned int auiIndex) const;
    const char* GetDisplayFullName(unsigned int auiStackIndex) const;

    TESBoundObject* pObject;          // +00
};
// The objects of a base form.  src: PC_PDB_2019 (class name)
class TESContainer {
public:
    // src: PC_PDB_2019 (bound name)
    static bool IsGold(const TESObject* apObject);
};
// How an item is equipped.  src: PC_PDB_2019 (enum name)
enum EQUIP_TYPE {
};
// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // src: PC_PDB_2019 (bound names)
    unsigned int GetEntryCount() const;
    EQUIP_TYPE GetEquipState(const BSPointerHandle<TESObjectREFR>& ahOwner, bool abCheckHands) const;
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};
// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound names)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
    bool IsFavorite(const unsigned int& handle, unsigned int auiStackIndex);
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* DAT_1458d4980;
// The favorites.  src: PC_PDB_2019 (class name)
class FavoritesManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool DoesItemProvideComponentForFavoritedItem(const TESBoundObject* apObject) const;
};
extern FavoritesManager* DAT_145a5fc90;
// The keyword of items the comparison skips.  src: reasoned
extern BGSKeyword* DAT_1459dc600;
// The name shown for one cap.  src: reasoned
extern const char* DAT_143731078;
// ExtraDataList::GetLegendaryMod (src: PC_PDB_2019), under the name the shared symbol map binds.  src: modding
// community (Buffout 4 PDB)
void* FindEntryInType35Collection(void* apExtra);
// The Pip-Boy's inventory helpers.  src: PC_PDB_2019 (namespace name)
namespace PipboyInventoryUtils {
    // src: PC_PDB_2019 (bound name)
    int GetFilterFlag(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack);
}
// The menus' inventory helpers.  src: PC_PDB_2019 (namespace name)
namespace InventoryUserUIUtils {
    // src: PC_PDB_2019 (bound name)
    bool GetIsBetterThanEquipped(const InventoryUserUIInterfaceEntry& arEntry);
}

// What a menu shows of an inventory entry.  src: PC_PDB_2019 (class, field names and types)
class InventoryItemDisplayData {
public:
    // src: PC_PDB_2019 (bound name)
    InventoryItemDisplayData(BSPointerHandle<TESObjectREFR> ahOwner, const InventoryUserUIInterfaceEntry& arEntry);

    BSFixedStringCS ItemName;              // +00
    unsigned int ItemCount;                // +08
    unsigned int EquipState;               // +0C
    unsigned int FilterFlag;               // +10
    bool IsLegendary;                      // +14
    bool IsFavorite;                       // +15
    bool IsTaggedForSearch;                // +16
    bool IsBetterThanEquippedItem;         // +17
};

// Fills in the name, count, equip state, filter flag and the four marks of an inventory entry.
// src: PC_PDB_2019 0x140aecec0
InventoryItemDisplayData::InventoryItemDisplayData(BSPointerHandle<TESObjectREFR> ahOwner,
    const InventoryUserUIInterfaceEntry& arEntry) : ItemCount(0), EquipState(0), FilterFlag(0),
    IsLegendary(false), IsFavorite(false), IsTaggedForSearch(false), IsBetterThanEquippedItem(false)
{
    const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(arEntry.handle);
    if (pItem) {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(arEntry.GetFirstStack());
        ItemName = (TESContainer::IsGold(reinterpret_cast<const TESObject*>(pItem->pObject)) && arEntry.GetEntryCount() == 1)
            ? DAT_143731078 : pItem->GetDisplayFullName(arEntry.GetFirstStack());
        ItemCount = arEntry.GetEntryCount();
        EquipState = arEntry.GetEquipState(ahOwner, true);
        unsigned int uiFlag = 0;
        const BGSInventoryItem* pFilterItem = DAT_1458d4980->RequestInventoryItem(arEntry.handle);
        if (pFilterItem) {
            const BGSInventoryItem::Stack* pFilterStack = pFilterItem->GetStackAt(arEntry.GetFirstStack());
            if (pFilterStack)
                uiFlag = PipboyInventoryUtils::GetFilterFlag(pFilterItem, pFilterStack);
        }
        FilterFlag = uiFlag;
        bool bFav = false;
        if (DAT_1458d4980->IsFavorite(arEntry.handle, arEntry.GetFirstStack()))
            bFav = true;
        IsFavorite = bFav;
        IsLegendary = pStack && FindEntryInType35Collection(pStack->pExtra);
        IsTaggedForSearch = DAT_145a5fc90->DoesItemProvideComponentForFavoritedItem(pItem->pObject);
        BGSKeywordForm* pKeywordForm = pItem->pObject ? BGSKeywordForm::GetFormAsKeywordForm(reinterpret_cast<TESForm*>(pItem->pObject)) : 0;
        IsBetterThanEquippedItem = pStack && !pStack->HasKeyword(DAT_1459dc600, pKeywordForm)
            && InventoryUserUIUtils::GetIsBetterThanEquipped(arEntry);
    }
}
}   // namespace f4m_140aecec0

// @f4 0x140aed0a0
// InventoryItemDisplayData::operator==   inventoryuseruiinterface.cpp:409
namespace f4m_140aed0b0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};



unsigned char InventoryItemDisplayData_op_equals(Object* apThis, Arg1* apArg1)
{
	if (apThis->u0 == apArg1->u0)
	{
	if (apThis->u8 == apArg1->u8)
	{
	if (apThis->uc == apArg1->uc)
	{
	if (apThis->u10 == apArg1->u10)
	{
	if (apThis->u14 == (unsigned char)apArg1->u14)
	{
	if (apThis->u15 == (unsigned char)apArg1->u15)
	{
	if (apThis->u16 == (unsigned char)apArg1->u16)
	{
	unsigned char v0 = apArg1->u17;
	if (apThis->u17 == (unsigned char)v0)
	{
	return 1;
	}
	}
	}
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140aed0b0

// @f4 0x140aed0f0
// InventoryItemDisplayData::PopulateFlashObject   inventoryuseruiinterface.cpp:467
namespace f4m_140aed100 {
struct Localm48;
struct Object;

struct Member20_Localm48
{
	char data[0x8];
};

struct Localm48
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	char pad18[0x8];
	Member20_Localm48 k20;
	char pad28[0x18];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

extern char DAT_142d1a378[];
extern char DAT_142d1a3a4[];
extern char DAT_142d1a3b0[];
extern char DAT_142d1a3c0[];
extern char DAT_142d1a3d0[];
extern char DAT_142d1a3e0[];
extern char DAT_142d1a3f0[];
extern char DAT_142d1a400[];
void BSGFxObject_ctor(void*);
unsigned __int64 BSFixedStringCS_QString(Object*);
void BSGFxObject_SetMemberString(void*, void*, unsigned __int64);
void BSGFxObject_SetMemberUInt(void*, void*, unsigned int);
void BSGFxObject_SetMemberInt(void*, void*, unsigned int);
void BSGFxObject_SetMemberBool(void*, void*, unsigned int);
void BSTArray_dtor(void*);
void Value_ObjectInterface_ObjectRelease(unsigned __int64, void*, unsigned __int64);

void InventoryItemDisplayData_PopulateFlashObject(Object* apThis)
{
	Localm48 kLocalm48;
	BSGFxObject_ctor(&kLocalm48);
	unsigned __int64 r1 = BSFixedStringCS_QString(apThis);
	BSGFxObject_SetMemberString(&kLocalm48, DAT_142d1a378, r1);
	BSGFxObject_SetMemberUInt(&kLocalm48, DAT_142d1a3a4, apThis->u8);
	BSGFxObject_SetMemberUInt(&kLocalm48, DAT_142d1a3b0, apThis->uc);
	BSGFxObject_SetMemberInt(&kLocalm48, DAT_142d1a3c0, apThis->u10);
	BSGFxObject_SetMemberBool(&kLocalm48, DAT_142d1a3d0, apThis->u15);
	BSGFxObject_SetMemberBool(&kLocalm48, DAT_142d1a3e0, apThis->u14);
	BSGFxObject_SetMemberBool(&kLocalm48, DAT_142d1a3f0, apThis->u16);
	BSGFxObject_SetMemberBool(&kLocalm48, DAT_142d1a400, apThis->u17);
	BSTArray_dtor(&kLocalm48.k20);
	if (((unsigned char)(kLocalm48.u8 >> 6) & 1))
	{
	Value_ObjectInterface_ObjectRelease(kLocalm48.u0, &kLocalm48, kLocalm48.u10);
	}
}
}   // namespace f4m_140aed100

// @f4 0x140aed1f0
// InventoryUserUIInterface::SetInventoryRef   inventoryuseruiinterface.cpp:293
namespace f4m_140aed200 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint8_t unk00[0x20];
    BSHandleRefObject handleRefObject;
};

struct RefPointer
{
    TESObjectREFR* object;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, RefPointer& out);
void TESObjectREFR_MakeInventoryChanges(TESObjectREFR* ref);

struct HandleOwner
{
    uint8_t unk00[0x58];
    uint32_t handle;

    void InventoryUserUIInterface_SetInventoryRef(const uint32_t& newHandle);
};

void HandleOwner::InventoryUserUIInterface_SetInventoryRef(const uint32_t& newHandle)
{
    RefPointer ref = {0};
    BSPointerHandleManagerInterface_GetSmartPointer(newHandle, ref);
    TESObjectREFR* object = ref.object;
    if (object)
    {
        handle = newHandle;
        TESObjectREFR_MakeInventoryChanges(object);
        object->handleRefObject.DecRefHandle();
    }
}
}   // namespace f4m_140aed200

// @f4 0x140aed420
// InventoryUserUIInterface::UpdateInventory_Partial   inventoryuseruiinterface.cpp:375
namespace f4m_140aed430 {
struct QueryArray_140aed430
{
    BSTArrayHeapAllocator allocator;    
    uint32_t size;                      
    uint8_t unk14[0x84];                
    uint8_t mode;                       
};

void InventoryUserUIUtils_ItemChangeComparator_ctor(QueryArray_140aed430* array);
void InventoryUserUIInterface_UpdateInventory_Partial(void* context, void* source, uint8_t* result, QueryArray_140aed430* array);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(QueryArray_140aed430* array);

void InventoryUserUIInterface_UpdateInventory_Partial_2(void* context, void* source)
{
    QueryArray_140aed430 array;
    InventoryUserUIUtils_ItemChangeComparator_ctor(&array);


    array.mode = 0;
    struct R { uint8_t v; }; R r = R(); uint8_t& result = r.v;
    InventoryUserUIInterface_UpdateInventory_Partial(context, source, &result, &array);

    if (array.allocator.data)
    {
        array.allocator.Deallocate();
        array.size = 0;
    }
    BSTArrayBase_dtor(&array.size);
    BSTArrayHeapAllocator_dtor(&array);
}
}   // namespace f4m_140aed430

// @f4 0x140aed4b0
// InventoryUserUIInterface::ClearEntries   inventoryuseruiinterface.cpp:389
namespace f4m_140aed4c0 {
// The part at +0x60 of the owner below; BSTArray_Clear is its member taking one flag.
struct OwnedPart_140aed4c0
{
	void BSTArray_Clear(bool a_flag);
};

// An object with a part at +0x60 (its earlier fields are not known here).
struct PartOwner_140aed4c0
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
	OwnedPart_140aed4c0 m_part;  // 60

	void InventoryUserUIInterface_ClearEntries();
};

// Forwards to the part at +0x60 with the flag set.
void PartOwner_140aed4c0::InventoryUserUIInterface_ClearEntries()
{
	m_part.BSTArray_Clear(true);
}
}   // namespace f4m_140aed4c0

// @f4 0x140aed4d0
// InventoryUserUIInterface::Reset   inventoryuseruiinterface.cpp:395
namespace f4m_140aed4e0 {
// src: reasoned name. The fields this function touches.
struct Record_140aed4e0 {
    char unk0[0x58];
    uint32_t value;  // 58
    char unk5c[0x4];
    void* part;  // 60
    char unk68[0x10];
    bool flag;  // 78
};

extern uint32_t BSUntypedPointerHandle_hNull;  // the default value

void BSTArray_Clear(void* part, bool flag);  // works on the part

// src: reasoned name. Resets the value, works on the part at +0x60 with true and sets the flag at +0x78.
void InventoryUserUIInterface_Reset(Record_140aed4e0* record)
{
    record->value = BSUntypedPointerHandle_hNull;
    BSTArray_Clear(&record->part, true);
    record->flag = true;
}
}   // namespace f4m_140aed4e0

// @f4 0x140aed500
// InventoryUserUIInterface::QueueListUpdate   inventoryuseruiinterface.cpp:403
namespace f4m_140aed510 {
void SendUIMessage_SendInventoryUpdateMessage(void* a_member, int a_value);

// A 32-byte member object.
struct Member_140aed510
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
};

// An object with a member object at +0x58 and a flag byte at +0x78.
struct Owner_140aed510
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
	Member_140aed510 m_member;  // 58
	bool m_flag;                // 78

	void InventoryUserUIInterface_QueueListUpdate();
};

// Sets the flag, then passes the member object and 0 to SendUIMessage_SendInventoryUpdateMessage.
void Owner_140aed510::InventoryUserUIInterface_QueueListUpdate()
{
	m_flag = true;
	SendUIMessage_SendInventoryUpdateMessage(&m_member, 0);
}
}   // namespace f4m_140aed510

// @f4 0x140aed520
// InventoryUserUIUtils::IsValidItem   inventoryuseruiinterface.cpp:1311
namespace f4m_140aed530 {
class PairCheckValue;

// src: reasoned name. An object with two pointers that must both be set.
struct PairCheckObject {
    void* first;   // 00
    void* second;  // 08
};

PairCheckValue* BGSInventoryItem_GetStackAt(PairCheckObject* object);                 // the value for the object
bool InventoryUserUIUtils_IsValidItem(PairCheckObject* object, PairCheckValue* value);    // the test

// src: reasoned name (one instance of a test template). True when both pointers are set and the object passes
// 0x140aed570 with its value.
bool InventoryUserUIUtils_IsValidItem_2(PairCheckObject* object)
{
    if (object->first && object->second && InventoryUserUIUtils_IsValidItem(object, BGSInventoryItem_GetStackAt(object))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140aed530

// @f4 0x140aed560
// InventoryUserUIUtils::IsValidItem   inventoryuseruiinterface.cpp:1317
namespace f4m_140aed570 {
class TESForm {
public:
	virtual ~TESForm();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	static TESForm* GetFormByNumericID(uint32_t aiID);
	uint8_t pad8[0x0C];
	uint32_t uiFormID;
	uint8_t pad18[2];
	uint8_t cFormType;
};

struct BlockFlags { uint32_t unk00 : 20; unsigned int bBlocked : 1; uint32_t unk21 : 11; };

class TBO_InstanceData {
public:
	uint8_t pad[0x110];
	BlockFlags flags;
};

class ExtraDataList {
public:
	bool HasQuestObjectAlias() const;
	TBO_InstanceData* GetInstanceData() const;
};

class TESObject : public TESForm {
};

class TESBoundObject : public TESObject {
public:
	virtual bool CanBeUsed(TBO_InstanceData* apInstance);
};

class TESFullName {
public:
	static uint32_t GetFullNameLength(TESForm* apForm);
};

class TESContainer {
public:
	static bool IsGold(const TESObject* apObject);
};

class BGSDefaultObjectManager {
public:
	uint8_t pad[0xA10];
	void* pObject;
};

template <class T> class BSTSingletonImplicit {
public:
	static T& QInstance();
};

class BGSKeywordHolder {
public:
	virtual ~BGSKeywordHolder();
	virtual bool Check(void* apKeyword, TBO_InstanceData* apInstance);
};

class TESObjectWEAP : public TESBoundObject {
public:
	uint8_t pad[0x2A8 - sizeof(TESBoundObject)];
	BlockFlags flags;
};

class TESObjectARMO : public TESBoundObject {
public:
	uint8_t pad[0x138 - sizeof(TESBoundObject)];
	BGSKeywordHolder Keywords;
	uint8_t pad2[0x16C - 0x140];
	uint8_t ucFlags;
};

class BGSInventoryItem {
public:
	class Stack {
	public:
		uint8_t pad[0x18];
		ExtraDataList* spExtra;
	};
	TESBoundObject* pObject;
	Stack* spStackData;
	static bool IsValidItem(const BGSInventoryItem& arItem, const Stack* apStack);
};

struct QuestHolder { uint8_t pad[0xA30]; uint32_t uiCount; };
extern QuestHolder* pPlayer;

class InventoryUserUIUtils {
public:
	static bool IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack);
};

// src: PC_PDB_2019 0x140aed570
bool InventoryUserUIUtils::IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack)
{
	if (!arItem.pObject)
		return false;

	TESForm* pForm = TESForm::GetFormByNumericID(arItem.pObject->uiFormID);
	bool bFound = pForm != 0;
	if (pForm) {
		if (apStack->spExtra->HasQuestObjectAlias() && pPlayer->uiCount > 0)
			return false;
		if (bFound) {
			TBO_InstanceData* pInstance = apStack->spExtra->GetInstanceData();
			TESBoundObject* pObject = arItem.pObject;
			TESObjectWEAP* pWeapon = pObject->cFormType == 0x2B ? (TESObjectWEAP*)pObject : 0;
			TESObjectARMO* pArmor = pObject->cFormType == 0x2C ? (TESObjectARMO*)pObject : 0;

			if (TESFullName::GetFullNameLength(pObject) == 0)
				return false;
			if (pWeapon) {
				bool bBlocked = pInstance ? pInstance->flags.bBlocked : pWeapon->flags.bBlocked;
				if (bBlocked)
					return false;
			}
			if (pArmor) {
				uint8_t ucMasked = (uint8_t)(pArmor->ucFlags >> 1);
				if (!((uint8_t)~ucMasked & 1))
					return false;
				BGSDefaultObjectManager& rManager = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
				if (pArmor->Keywords.Check(rManager.pObject, pInstance))
					return false;
			}
			if (pObject->CanBeUsed(pInstance)) {
				if (!TESContainer::IsGold(pObject)) {
					bFound = true;
					return bFound;
				}
			}
			return false;
		}
	}
	return bFound;
}
}   // namespace f4m_140aed570

// @f4 0x140aed730
// InventoryUserUIUtils::PopulateItemCardInfo   inventoryuseruiinterface.cpp:681
namespace f4m_140aed740 {
extern __int64 DAT_1458d4980;
__int64 BGSInventoryInterface_RequestInventoryItem(__int64, __int64);
void InventoryUserUIUtils_PopulateItemCardInfo_Helper(__int64, __int64, int, __int64, unsigned char);
void GetComparisonItems_f(__int64, __int64);
void BSTArrayBase_ctor(__int64);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);
void Value_ObjectInterface_RemoveElements(__int64, __int64, int, int);

void InventoryUserUIUtils_PopulateItemCardInfo(__int64 obj, __int64 obj2, __int64 unused, int unused2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int unused1;
        int fourth;
        int unused2;
    } locals;
    __int64 value;
    __int64 ptr3;
    if ((*(int*)((char*)obj2 + 8) & 143) == 9) {
        Value_ObjectInterface_RemoveElements(*(__int64*)obj2, *(__int64*)((char*)obj2 + 0x10), 0, (unsigned int)-1);
    }
    __int64 ptr = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, obj);
    __int64 ptr2 = ptr;
    if (ptr != 0) {
        if (*(__int64*)ptr != 0) {
            value = (__int64)&locals.fourth;
            locals.first = 0;
            locals.second = 0;
            locals.third = (unsigned int)0;
            BSTArrayBase_ctor(value);
            GetComparisonItems_f(*(__int64*)ptr2, (__int64)&locals);
            if ((*(int*)((char*)obj + 8) & (-2147483647 - 1)) != 0) {
                ptr3 = obj + 16;
            } else {
                ptr3 = *(__int64*)((char*)obj + 0x10);
            }
            InventoryUserUIUtils_PopulateItemCardInfo_Helper(obj2, ptr2, (unsigned int)*(unsigned short*)ptr3, (__int64)&locals, 0);
            if (locals.second != 0) {
                BSScrapArrayAllocator_Deallocate((__int64)&locals);
                locals.fourth = (unsigned int)0;
            }
            BSTArrayBase_dtor((__int64)&locals.fourth);
        }
    }
}
}   // namespace f4m_140aed740

// @f4 0x140aefff0
// InventoryUserUIUtils::GetItemHPGain   inventoryuseruiinterface.cpp:1278
namespace f4m_140af0000 {
struct Form_140af0000 {
    uint8_t unk00[0x1a];
    uint8_t formType;     // 1a
    uint8_t unk1b[0x7d];
    uint64_t unk98;       // 98
};

struct FormRef_140af0000 {
    Form_140af0000* form;
};

struct FormTable_140af0000;

// A value handed to the movie.
struct MovieValue_140af0000 {
    void* objectInterface; // 00
    uint32_t type;         // 08
    union {
        double number;
        const char* string;
    } data;                // 10
};

struct MenuArgs_140af0000 {
    void* movie;           // 00
    uint32_t flags;        // 08
    uint32_t unk0c;
    void* root;            // 10
};

struct GainQuery_140af0000 {
    GainQuery_140af0000(Form_140af0000** form, float* gain) : form(form), gain(gain) {}
    Form_140af0000** form;
    float* gain;
};

extern FormTable_140af0000* DAT_1458d4980;

FormRef_140af0000* BGSInventoryInterface_RequestInventoryItem(FormTable_140af0000* table, uint64_t formId);
void BSTArray_ForEach(uint64_t* data, const GainQuery_140af0000& query);
void Value_ObjectInterface_SetMember(void* movie, void* root, const char* name, MovieValue_140af0000* value, bool isDisplayObject);
void Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue_140af0000* value, const char* data);

// Sets a numeric property on the menu's root display object.
static inline void SetMovieNumber_140af0000(MenuArgs_140af0000* __restrict menu, const char* name, double number)
{
    int flags = menu->flags;
    MovieValue_140af0000 value;
    value.objectInterface = 0;
    value.type = 5u;
    value.data.number = number;
    void* root = menu->root;
    void* movie = menu->movie;
    Value_ObjectInterface_SetMember(movie, root, name, &value, (flags & 0x8F) == 0xA);
    if ((uint8_t)(value.type >> 6) & 1)
        Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data.string);
}

void InventoryUserUIUtils_GetItemHPGain(uint64_t formId, MenuArgs_140af0000* menu)
{
    uint64_t id = formId;
    FormRef_140af0000* ref = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, id);
    float gain = 0.0f;
    if (ref && ref->form->formType == 0x30) {
        Form_140af0000* form;
        form = ref->form;
        BSTArray_ForEach(&form->unk98, GainQuery_140af0000(&form, &gain));
    }

    SetMovieNumber_140af0000(menu, "SelectedItemHPGain", gain);
}
}   // namespace f4m_140af0000

// @f4 0x140af00c0
// InventoryUserUIUtils::PopulatePaperDollInfo   inventoryuseruiinterface.cpp:1203
namespace f4m_140af00d0 {
struct MovieValue_140af00d0 {
    void* objectInterface;
    uint32_t type;
    union {
        bool boolean;
        const char* string;
    } data;
};

struct MenuState_140af00d0 {
    void* movie;
    uint32_t flags;
    uint32_t unk0c;
    void* root;
};

struct Slot_140af00d0 {
    uint8_t unk00[0x1a];
    uint8_t kind;
};

struct Result_140af00d0 {
    Slot_140af00d0* slot;
};

class BGSInventoryInterface;
extern BGSInventoryInterface* DAT_1458d4980;

Result_140af00d0* BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface* manager, void* key);
void Value_ObjectInterface_RemoveElements(void* movie, void* root, uint32_t a, int b);
bool PipboyInventoryUtils_MatchesSlot(Slot_140af00d0* slot, uint32_t index);
void Value_ObjectInterface_PushBack(void* movie, void* root, MovieValue_140af00d0* value);
void Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue_140af00d0* value, const char* data);

// src: PC_PDB_2019 0x140af00d0
void InventoryUserUIUtils_PopulatePaperDollInfo(void* key, MenuState_140af00d0* menu)
{
    Result_140af00d0* result = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, key);

    if ((menu->flags & 0x8F) == 9)
    {
        Value_ObjectInterface_RemoveElements(menu->movie, menu->root, 0, -1);

        if (result != 0 && result->slot != 0 && result->slot->kind == 0x1D)
        {
            for (uint32_t index = 0; index < 9; ++index)
            {
                bool value = PipboyInventoryUtils_MatchesSlot(result->slot, index);
                MovieValue_140af00d0 movieValue;
                movieValue.objectInterface = 0;
                movieValue.type = 2;
                movieValue.data.boolean = value;
                Value_ObjectInterface_PushBack(menu->movie, menu->root, &movieValue);
                if ((uint8_t)(movieValue.type >> 6) & 1)
                    Value_ObjectInterface_ObjectRelease(movieValue.objectInterface, &movieValue, movieValue.data.string);
            }
        }
    }
}
}   // namespace f4m_140af00d0

// @f4 0x140af01a0
// InventoryUserUIUtils::ShouldPerformPartialUpdate   inventoryuseruiinterface.cpp:320
namespace f4m_140af01b0 {
struct Cls_140af01b0 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct List_140af01b0 {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" bool InventoryUserUIUtils_ShouldPerformPartialUpdate(Cls_140af01b0* self, List_140af01b0* list, bool flag8, bool flag9)
{
    uint32_t idx = 0xFFFFFFFF;
    if (self != nullptr) {
        if (flag8 && self->unk1a == 0x2b) {
            goto skip;
        }
        if (flag9 && self->unk1a == 0x1d) {
            goto skip;
        }
        {
            uint32_t n = list->count;
            idx = 0xFFFFFFFF;
            uint32_t i = 0;
            if (n != 0) {
                uint64_t off = 0;
                do {
                    if (idx != 0xFFFFFFFF) {
                        break;
                    }
                    void** data = list->data;
                    if (*(void**)((uint8_t*)data + off) == self) {
                        idx = i;
                    }
                    ++i;
                    off += 8;
                } while (i < n);
            }
        }
    }
skip:
    {
        uint32_t n = list->count;
        uint32_t idx2 = 0xFFFFFFFF;
        uint32_t i = 0;
        if (n != 0) {
            uint64_t off = 0;
            do {
                if (idx2 != 0xFFFFFFFF) {
                    break;
                }
                void** data = list->data;
                if (*(void**)((uint8_t*)data + off) == self) {
                    idx2 = i;
                }
                ++i;
                off += 8;
            } while (i < n);
        }
        return idx2 != 0xFFFFFFFF;
    }
}
}   // namespace f4m_140af01b0

// @f4 0x140af0240
// InventoryUserUIUtils::FindDroppedItemReference   inventoryuseruiinterface.cpp:344
namespace f4m_140af0250 {
struct HandleRefObject_140af0250
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR_140af0250
{
    char pad00[0x20];
    HandleRefObject_140af0250 handleRefObject;   // 0x20
    char pad30[0x100 - 0x30];
    void* parent;                     // 0x100
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_140af0250* ptr;
};

struct HandleNode_140af0250
{
    uint32_t handle;                  // 0x00
    uint32_t pad04;
    HandleNode_140af0250* next;       // 0x08
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
HandleNode_140af0250* ExtraDataList_GetDroppedItemList(void* list) throw();

struct Owner_140af0250
{
    char pad00[0x100];
    void* list;                       // 0x100

    bool InventoryUserUIUtils_FindDroppedItemReference(void* parent, TESObjectREFR_140af0250** out);
};

bool Owner_140af0250::InventoryUserUIUtils_FindDroppedItemReference(void* parent, TESObjectREFR_140af0250** out)
{
    HandleNode_140af0250* node = ExtraDataList_GetDroppedItemList(list);
    while (node)
    {
        SmartPtr_14000ac90 sp;
        sp.ptr = 0;
        ResolveHandle_14000ac90(&node->handle, sp);
        TESObjectREFR_140af0250* refr = sp.ptr;
        if (refr && refr->parent == parent)
        {
            TESObjectREFR_140af0250* old = *out;
            if (old != refr)
            {
                _InterlockedIncrement(&sp.ptr->handleRefObject.count);
                *out = sp.ptr;
                if (old)
                {
                    HandleRefObject_140af0250* o = &old->handleRefObject;
                    if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                        o->DeleteThis();
                }
            }
            HandleRefObject_140af0250* o = &sp.ptr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
            break;
        }
        node = node->next;
        if (refr)
        {
            HandleRefObject_140af0250* o = &refr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    return *out != 0;
}
}   // namespace f4m_140af0250

// @f4 0x140af0340
// InventoryUserUIUtils::FindDroppedItemReference   inventoryuseruiinterface.cpp:367
namespace f4m_140af0350 {
// addr: 0x140af0350
// src: public symbol name, PC_PDB_2019 0x140af0350
// InventoryUserUIUtils::FindDroppedItemReference(arContainer, arEntry, arspDroppedItem)
extern "C" void* DAT_1458d4980;
extern "C" const void* BGSInventoryInterface_RequestInventoryItem(void* apInterface, const unsigned int& arHandleID);

struct DroppedItemFunctor_140af0350 {
    void* pContainer;
    void** pspDroppedItem;
};
struct StackVisitor_140af0350 {
    const unsigned int* pEntry;
    unsigned int* pIndex;
    unsigned int* pCount;
    DroppedItemFunctor_140af0350* pFunctor;
};
struct Entry_140af0350 {
    unsigned int handle;
    unsigned int pad;
    void* p;
    void* q;
};
extern "C" void BGSInventoryItem_ForEachStack_3(const void* apItem, StackVisitor_140af0350* apVisitor);

bool InventoryUserUIUtils_FindDroppedItemReference_2(void* arContainer, Entry_140af0350 aEntry, void** arspDroppedItem) {
    DroppedItemFunctor_140af0350 functor = { arContainer, arspDroppedItem };
    const void* pItem = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, aEntry.handle);
    if (pItem) {
        unsigned int index = 0;
        unsigned int count = 0;
        StackVisitor_140af0350 visitor = { &aEntry.handle, &index, &count, &functor };
        BGSInventoryItem_ForEachStack_3(pItem, &visitor);
    }
    return *arspDroppedItem != 0;
}
}   // namespace f4m_140af0350

// @f4 0x140af03d0
// InventoryUserUIUtils::GetResistance   inventoryuseruiinterface.cpp:1773
namespace f4m_140af03e0 {
// src: reasoned name. One 0x18-byte slot of a fixed table of nine.
struct TableSlot {
    char bytes[0x18];
};

extern TableSlot DAT_145a66bf0[9];  // the table

// src: reasoned name. Returns the slot for index, or null when the index is out of range.
TableSlot* InventoryUserUIUtils_GetResistance(uint32_t index)
{
    if (index < 9) {
        return &DAT_145a66bf0[index];
    }
    return 0;
}
}   // namespace f4m_140af03e0

// @f4 0x140af03f0
// InventoryUserUIUtils::GetNumResistances   inventoryuseruiinterface.cpp:1778
namespace f4m_140af0400 {
uint32_t InventoryUserUIUtils_GetNumResistances()
{
    return 9;
}
}   // namespace f4m_140af0400

// @f4 0x140af0400
// InventoryUserUIUtils::ItemChangeComparator::ItemChangeComparator   inventoryuseruiinterface.cpp:1364
namespace f4m_140af0410 {
// src: PC_PDB_2019 0x140af0410
// InventoryUserUIUtils::ItemChangeComparator::ItemChangeComparator(): snapshots the armor rating, armor form and
// inventory value of every equipped biped slot of the player.

class TESForm {
public:
    uint8_t unknown00[0x1a];
    uint8_t formType;  // 1a
};

class TESBoundObject : public TESForm {
};

class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : untypedHandle(other.untypedHandle) {}

    Handle untypedHandle;
};

enum BIPED_OBJECT {
    BIPED_OBJECT_COUNT = 32
};

enum ENUM_FORM_ID {
    kNONE = 0,
    kARMO = 0x1d
};

class TBO_InstanceData {
public:
    virtual void DeleteThis(uint32_t flags);  // slot 0: deleting destructor

    long refCount;  // 08

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis(1);
        }
    }
};

class BGSObjectInstance {
public:
    ~BGSObjectInstance() {
        if (instanceData) {
            instanceData->DecRef();
        }
    }

    TESBoundObject* object;          // 00
    TBO_InstanceData* instanceData;  // 08
};

class BGSInventoryItem {
public:
    int GetInventoryValue(uint32_t stack, bool scaled) const;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& handleID) const;
};

namespace InventoryInterface {
struct Handle {
    uint32_t id;
};
}

void InventoryInterface_Handle_ctor(InventoryInterface::Handle* handle, BSPointerHandle<TESObjectREFR> owner, TESBoundObject* object);
void InventoryInterface_Handle_dtor(InventoryInterface::Handle* handle);

struct BIPOBJECT {
    TESBoundObject* parent;  // 00
    uint8_t unknown08[0x50];
};

struct BipedAnim {
    uint8_t unknown00[0x10];
    BIPOBJECT object[BIPED_OBJECT_COUNT];  // 10
};

struct TESObjectREFRVtbl;

class TESObjectREFR {
public:
    BGSObjectInstance GetEquippedObject(BIPED_OBJECT slot, ENUM_FORM_ID type) const;

    TESObjectREFRVtbl* vtable;
};

class Actor : public TESObjectREFR {
public:
    float CalcArmorRating(const BGSInventoryItem& item, uint32_t stack) const;
};

class PlayerCharacter : public Actor {
};

struct TESObjectREFRVtbl {
    void* unknownSlots[161];
    BipedAnim** (*GetBiped)(TESObjectREFR* reference, bool firstPerson);  // 508
};

extern PlayerCharacter* pPlayer;
extern BSPointerHandle<TESObjectREFR> hPlayer;
extern BGSInventoryInterface* DAT_1458d4980;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

typedef BSTTuple<float, TESForm*> ArmorRating;

struct ArmorRatingArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    ArmorRatingArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    void Resize(uint32_t count) {
        uint32_t size = base.size;
        bool ok = true;
        if (size != count && allocator.capacity < count) {
            if (allocator.capacity == 0) {
                ok = BSTArrayHeapAllocator_Allocate(&allocator, count, sizeof(ArmorRating));
            } else {
                ok = BSTArrayHeapAllocator_Reallocate(&allocator, count, size, 0, 0, sizeof(ArmorRating));
            }
        }
        if (ok) {
            base.size = count;
        }
    }

    ArmorRating& operator[](uint32_t index) { return static_cast<ArmorRating*>(allocator.data)[index]; }
};

inline float RoundRating(float value) {
    int whole = static_cast<int>(value);
    return static_cast<float>(whole + (value - static_cast<float>(whole) >= 0.5f ? 1 : 0));
}

namespace InventoryUserUIUtils {
struct ItemChangeComparator {
    ItemChangeComparator();

    ArmorRatingArray ArmorRatingsA;      // 00
    int ArmorValuesA[BIPED_OBJECT_COUNT];  // 18
};

ItemChangeComparator::ItemChangeComparator() {
    ArmorRatingsA.Resize(BIPED_OBJECT_COUNT);
    for (uint32_t slot = 0; slot < BIPED_OBJECT_COUNT; ++slot) {
        BIPOBJECT* object = &(*pPlayer->vtable->GetBiped(pPlayer, false))->object[slot];
        if (object && object->parent && object->parent->formType == kARMO) {
            TESBoundObject* equippedItem = pPlayer->GetEquippedObject(static_cast<BIPED_OBJECT>(slot), kNONE).object;
            InventoryInterface::Handle hequippedItem;
            InventoryInterface_Handle_ctor(&hequippedItem, hPlayer, equippedItem);
            const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(hequippedItem.id);
            ArmorRatingsA[slot].first = item ? RoundRating(pPlayer->CalcArmorRating(*item, 0xffffffff)) : 0.0f;
            ArmorRatingsA[slot].second = object->parent;
            ArmorValuesA[slot] = item ? item->GetInventoryValue(0, false) : 0;
            InventoryInterface_Handle_dtor(&hequippedItem);
        } else {
            ArmorRatingsA[slot].first = 0.0f;
            ArmorRatingsA[slot].second = 0;
            ArmorValuesA[slot] = 0;
        }
    }
}
}
}   // namespace f4m_140af0410

// @f4 0x140af09f0
// InventoryUserUIUtils::ItemChangeComparator::SetItemInfoHelper   inventoryuseruiinterface.cpp:1412
namespace f4m_140af0a00 {
extern "C" float nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper(void* self);
extern "C" uint32_t BGSInventoryItem_GetInventoryValue(void* self, uint32_t index, uint32_t zero);

extern "C" void InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(void* self, uint32_t index, float* outFloat, uint32_t* outInt)
{
    float value = nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper(self);
    *outFloat = value;
    uint32_t result = BGSInventoryItem_GetInventoryValue(self, index, 0);
    *outInt = result;
}
}   // namespace f4m_140af0a00

// @f4 0x140af0a50
// InventoryUserUIUtils::ItemSorter::operator()   inventoryuseruiinterface.cpp:1594
namespace f4m_140af0a60 {
struct StringEntry_140af0a60
{
    uint32_t code;                  
    uint32_t unk04;                 
    uint32_t flags;                 
    uint32_t unk0c;                 
    union
    {
        const uint16_t* pointer;    
        uint16_t inlineChar;        
    } data;                         
};

struct Context_140af0a60
{
    uint8_t unk00[0x98];            
    uint8_t flag98;                 
};

static inline uint32_t firstChar_140af0a60(const StringEntry_140af0a60* entry)
{
    const uint16_t* chars = (entry->flags & 0x80000000u) ? &entry->data.inlineChar : entry->data.pointer;
    return *chars;
}

void* InventoryUserUIUtils_ItemChangeComparator_ctor_2(void* output, Context_140af0a60* context);
void InventoryUserUIUtils_ItemSorter_Sort(uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint8_t fifth, void* sixth);

void InventoryUserUIUtils_ItemSorter_op_call(Context_140af0a60* context, const StringEntry_140af0a60* second, const StringEntry_140af0a60* third)
{
    uint32_t thirdChar = firstChar_140af0a60(third);
    uint32_t secondChar = firstChar_140af0a60(second);
    uint8_t buffer[0xa0];
    void* resolved = InventoryUserUIUtils_ItemChangeComparator_ctor_2(buffer, context);
    uint32_t thirdCode = third->code;
    uint32_t secondCode = second->code;
    uint8_t flag = context->flag98;
    InventoryUserUIUtils_ItemSorter_Sort(secondCode, thirdCode, secondChar, thirdChar, flag, resolved);
}
}   // namespace f4m_140af0a60

// @f4 0x140af0af0
// InventoryUserUIUtils::ItemSorter::Sort   inventoryuseruiinterface.cpp:1600
namespace f4m_140af0b00 {
struct TESForm
{
    uint8_t formHeader[0x14];
    uint32_t formID;
    uint8_t formFlags[2];
    uint8_t formType;
};

struct TESObjectWEAP : TESForm
{
    uint8_t weaponData[0x2b3];
    uint8_t animationType;
};

struct BGSKeyword;
struct ExtraDataList;

struct KeywordForm
{
    virtual void Function00();
    virtual bool HasKeyword(BGSKeyword* keyword, ExtraDataList* extra);
};

struct KeywordHolder
{
    uint64_t header;
    KeywordForm keywords;
};

struct InventoryEntry
{
    TESForm* object;
};

struct InventoryInterface;

void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Scratch entries handed to the comparison, which releases them before returning.
struct SortScratch
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Release()
    {
        if (allocator.data)
        {
            BSTArrayHeapAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

extern InventoryInterface* DAT_1458d4980;
extern BGSKeyword* DAT_1459d7430;
extern TESForm* DAT_1459dcbb0;
extern TESForm* DAT_1459dcbe8;
extern TESForm* pLockpick;

InventoryEntry* BGSInventoryInterface_RequestInventoryItem(InventoryInterface* inventory, const uint32_t* handle);
bool BGSInventoryInterface_IsItemQuestObject(InventoryInterface* inventory, const uint32_t* handle, uint32_t stackIndex);
const char* BGSInventoryInterface_GetDisplayFullName(InventoryInterface* inventory, const uint32_t* handle, uint32_t stackIndex);
bool PipboyInventoryUtils_IsUnderwear(TESForm* form);
bool TESContainer_IsGold(TESForm* form);
KeywordHolder* BGSKeywordForm_GetFormAsKeywordForm(TESForm* form);
ExtraDataList* BGSInventoryItem_GetInstanceData(InventoryEntry* entry, uint32_t stackIndex);
void InventoryUserUIUtils_ItemChangeComparator_CompareItem(SortScratch* scratch, InventoryEntry* entry, uint32_t stackIndex, float* value, int32_t* count,
                   bool first, bool second);
int32_t BGSInventoryItem_GetInventoryValue(InventoryEntry* entry, uint32_t stackIndex, bool equipped);

static inline bool IsMeleeWeapon(TESForm* form)
{
    return form->formType == 0x2b && static_cast<TESObjectWEAP*>(form)->animationType == 0xa;
}

static inline uint32_t FormID(TESForm* form)
{
    return form ? form->formID : 0;
}

int32_t InventoryUserUIUtils_ItemSorter_Sort(uint32_t firstHandle, uint32_t secondHandle, uint32_t firstStack, uint32_t secondStack,
                      bool detailed, SortScratch& scratch)
{
    InventoryEntry* firstEntry = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, &firstHandle);
    InventoryEntry* secondEntry = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, &secondHandle);
    TESForm* first = firstEntry ? firstEntry->object : 0;
    TESForm* second = secondEntry ? secondEntry->object : 0;

    int32_t result = 0;
    if (first)
    {
        if (!second)
            result = 1;
    }
    else if (second)
    {
        result = -1;
    }

    if (detailed && !result)
    {
        if (PipboyInventoryUtils_IsUnderwear(first) && !PipboyInventoryUtils_IsUnderwear(second))
            result = 1;
        else if (!PipboyInventoryUtils_IsUnderwear(first) && PipboyInventoryUtils_IsUnderwear(second))
            result = -1;

        if (!result)
        {
            const bool firstFlag = BGSInventoryInterface_IsItemQuestObject(DAT_1458d4980, &firstHandle, firstStack);
            const bool secondFlag = BGSInventoryInterface_IsItemQuestObject(DAT_1458d4980, &secondHandle, secondStack);
            if (firstFlag && !secondFlag)
                result = -1;
            else if (!firstFlag && secondFlag)
                result = 1;
        }

        if (!result)
        {
            BGSKeyword* keyword = DAT_1459d7430;
            KeywordHolder* firstHolder = BGSKeywordForm_GetFormAsKeywordForm(first);
            KeywordHolder* secondHolder = BGSKeywordForm_GetFormAsKeywordForm(second);
            const bool firstKeyword = firstHolder && BGSKeywordForm_GetFormAsKeywordForm(first)->keywords.HasKeyword(keyword, BGSInventoryItem_GetInstanceData(firstEntry, firstStack));
            const bool secondKeyword = secondHolder && BGSKeywordForm_GetFormAsKeywordForm(second)->keywords.HasKeyword(keyword, BGSInventoryItem_GetInstanceData(secondEntry, secondStack));
            if (firstKeyword && !secondKeyword)
                result = -1;
            else if (!firstKeyword && secondKeyword)
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x2f && second->formType != 0x2f)
                result = -1;
            else if (first->formType != 0x2f && second->formType == 0x2f)
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x32 && second->formType != 0x32)
                result = -1;
            else if (first->formType != 0x32 && second->formType == 0x32)
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x1e && second->formType != 0x1e)
                result = -1;
            else if (first->formType != 0x1e && second->formType == 0x1e)
                result = 1;
        }

        if (!result)
        {
            if (TESContainer_IsGold(first) && !TESContainer_IsGold(second))
                result = -1;
            else if (!TESContainer_IsGold(first) && TESContainer_IsGold(second))
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x2c && second->formType != 0x2c)
                result = -1;
            else if (first->formType != 0x2c && second->formType == 0x2c)
                result = 1;
        }

        if (!result)
        {
            const bool firstMelee = IsMeleeWeapon(first);
            const bool secondMelee = IsMeleeWeapon(second);
            if (firstMelee && !secondMelee)
                result = -1;
            else if (!firstMelee && secondMelee)
                result = 1;
        }

        if (!result)
        {
            if ((first == DAT_1459dcbb0 || first == DAT_1459dcbe8) && second != DAT_1459dcbb0 && second != DAT_1459dcbe8)
                result = -1;
            if (first != DAT_1459dcbb0 && first != DAT_1459dcbe8 && (second == DAT_1459dcbb0 || second == DAT_1459dcbe8))
                result = 1;
        }

        if (!result)
        {
            if (first == pLockpick && second != pLockpick)
                result = -1;
            else if (first != pLockpick && second == pLockpick)
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x30 && second->formType != 0x30)
                result = -1;
            else if (first->formType != 0x30 && second->formType == 0x30)
                result = 1;
        }

        if (!result)
        {
            float firstValue = FLT_MIN;
            float secondValue = FLT_MIN;
            int32_t firstCount = 0;
            int32_t secondCount = 0;
            InventoryUserUIUtils_ItemChangeComparator_CompareItem(&scratch, firstEntry, firstStack, &firstValue, &firstCount, true, false);
            InventoryUserUIUtils_ItemChangeComparator_CompareItem(&scratch, secondEntry, secondStack, &secondValue, &secondCount, true, false);
            if (firstValue > secondValue)
                result = -1;
            // An unordered value sorts after the other one.
            else if (!(firstValue >= secondValue))
                result = 1;
            else if (firstCount > secondCount)
                result = -1;
            else if (firstCount < secondCount)
                result = 1;
            else if (BGSInventoryItem_GetInventoryValue(firstEntry, firstStack, false) > BGSInventoryItem_GetInventoryValue(secondEntry, secondStack, false))
                result = -1;
            else if (BGSInventoryItem_GetInventoryValue(firstEntry, firstStack, false) < BGSInventoryItem_GetInventoryValue(secondEntry, secondStack, false))
                result = 1;
        }
    }

    if (!result)
    {
        const char* firstName = BGSInventoryInterface_GetDisplayFullName(DAT_1458d4980, &firstHandle, firstStack);
        const char* secondName = BGSInventoryInterface_GetDisplayFullName(DAT_1458d4980, &secondHandle, secondStack);
        if (firstName && secondName)
            result = strcmp(firstName, secondName);
    }

    if (!result)
    {
        if (FormID(first) < FormID(second))
            result = -1;
        else if (FormID(first) > FormID(second))
            result = 1;
    }

    scratch.Release();
    return result;
}
}   // namespace f4m_140af0b00

// @f4 0x140af1110
// InventoryUserUIUtils::TheBestFunctor::TheBestFunctor   inventoryuseruiinterface.cpp:1487
namespace f4m_140af1120 {
extern "C" void InventoryUserUIUtils_ItemChangeComparator_ctor(void* self);
extern "C" void* memset(void* dest, int value, size_t count);

struct Cls_140af1120 {
    uint8_t unk00[0x98];
    uint64_t q98;
    uint64_t qa0;
    uint64_t qa8;
    uint8_t unkb0[0x100];
    uint64_t q1b0;
};

extern "C" Cls_140af1120* InventoryUserUIUtils_TheBestFunctor_ctor(Cls_140af1120* self)
{
    InventoryUserUIUtils_ItemChangeComparator_ctor(self);
    self->q98 = 0;
    self->qa0 = 0;
    self->qa8 = 0;
    self->q1b0 = 0;
    memset(&self->unkb0[0], 0, 0x100);
    return self;
}
}   // namespace f4m_140af1120

// @f4 0x140af1160
// InventoryUserUIUtils::TheBestFunctor::operator()   inventoryuseruiinterface.cpp:1540
namespace f4m_140af1170 {
struct InventoryUserUIInterfaceEntry;

struct Object
{
    uint8_t pad0[0x1a];
    uint8_t formType;
    uint8_t pad1b[0x1c5];
    uint8_t bipedModel;
    uint8_t pad1e1[0xee];
    signed char weaponType;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual unsigned char vf7(int);
};

extern void* DAT_1458d4980;
Object* BGSInventoryInterface_GetObjectA(void*, void*);
void* InventoryUserUIUtils_TheBestFunctor_StoreBest(void*, void*, void*);

class TheBestFunctor
{
public:
    uint8_t pad0[0x98];
    const InventoryUserUIInterfaceEntry* pBestOneHanded;
    const InventoryUserUIInterfaceEntry* pBestTwoHanded;
    const InventoryUserUIInterfaceEntry* pBestBow;
    const InventoryUserUIInterfaceEntry* pBestArmorItemDataA[32];
    const InventoryUserUIInterfaceEntry* pBestAmmo;

    int InventoryUserUIUtils_TheBestFunctor_op_call(InventoryUserUIInterfaceEntry& arEntry);
};

int TheBestFunctor::InventoryUserUIUtils_TheBestFunctor_op_call(InventoryUserUIInterfaceEntry& arEntry)
{
    Object* object = BGSInventoryInterface_GetObjectA(DAT_1458d4980, &arEntry);
    if (object != 0)
    {
        switch (object->formType)
        {
        case 0x2c:
            InventoryUserUIUtils_TheBestFunctor_StoreBest(this, &pBestAmmo, &arEntry);
            return 1;
        case 0x2b:
        {
            const int weaponType = object->weaponType;
            switch (weaponType)
            {
            case 9:
                InventoryUserUIUtils_TheBestFunctor_StoreBest(this, &pBestOneHanded, &arEntry);
                return 1;
            case 7:
                InventoryUserUIUtils_TheBestFunctor_StoreBest(this, &pBestBow, &arEntry);
                return 1;
            case 5:
            case 6:
                InventoryUserUIUtils_TheBestFunctor_StoreBest(this, &pBestTwoHanded, &arEntry);
                return 1;
            }
            break;
        }
        case 0x1d:
        {
            int slot = 0;
            do
            {
                Object3* bipedModel = reinterpret_cast<Object3*>(&object->bipedModel);
                if (bipedModel->vf7(slot) != 0)
                    goto foundSlot;
                ++slot;
            } while (slot < 0x20);
            goto doneArmor;

        foundSlot:
            InventoryUserUIUtils_TheBestFunctor_StoreBest(this, (uint8_t*)this + (static_cast<int64_t>(slot) + 0x16) * 8, &arEntry);
        doneArmor:
            break;
        }
        }
    }
    return 1;
}
}   // namespace f4m_140af1170

// @f4 0x140af12b0
// InventoryUserUIUtils::TheBestFunctor::UpdateItems   inventoryuseruiinterface.cpp:1512
namespace f4m_140af12c0 {
// addr: 0x140af12c0
// src: PC_PDB_2019 0x140af12c0
// src: public symbol name, PC_PDB_2019 0x140af12c0

extern "C" {
    // lambda body called for each entry
    int lambda_6a92c181_op_call(void* ctx, const void* entry);
}

// InventoryUserUIInterfaceEntry, opaque 32 byte element
struct InvEntry_140af12c0 { char data[32]; };

// array iterator
struct EntryIter_140af12c0 {
    InvEntry_140af12c0* p;
    bool operator==(const EntryIter_140af12c0& o) const { return p == o.p; }
    bool operator!=(const EntryIter_140af12c0& o) const { return !(*this == o); }
    void operator++() { ++p; }
};

// InventoryUserUIInterface, partial layout
struct InventoryUserUIInterface_140af12c0 {
    char pad[0x60];
    InvEntry_140af12c0* StackEntries_data;   // +0x60
    char pad2[0x8];
    uint32_t entriesCount;                   // +0x70
    char pad3[0x4];
    bool bEntriesInvalid;                    // +0x78
};

// Scaleform::GFx::Value, partial layout
struct SFValue_140af12c0 {
    void* pObjectInterface;
    uint32_t Type;                           // +0x08
};

// lambda closure
struct LambdaCtx_140af12c0 {
    void* pThis;
    void* pList;
    uint32_t* pUiIndex;
};

// InventoryUserUIUtils::TheBestFunctor::UpdateItems
void InventoryUserUIUtils_TheBestFunctor_UpdateItems(void* self, InventoryUserUIInterface_140af12c0& arInvInterface, SFValue_140af12c0& arListArray)
{
    if ((arListArray.Type & 0x8f) != 9)
        return;

    uint32_t uiindex = 0;
    LambdaCtx_140af12c0 ctx;
    ctx.pThis = self;
    ctx.pList = &arListArray;
    ctx.pUiIndex = &uiindex;

    uint32_t count = arInvInterface.entriesCount;
    InvEntry_140af12c0* en = 0;
    InvEntry_140af12c0* b = 0;
    if (count) { b = arInvInterface.StackEntries_data; en = b + count; }
    EntryIter_140af12c0 e = { en };
    EntryIter_140af12c0 it = { b };
    for (; it != e; ++it)
    {
        if (arInvInterface.bEntriesInvalid)
            break;
        if (!lambda_6a92c181_op_call(&ctx, it.p))
            break;
    }
}
}   // namespace f4m_140af12c0

// @f4 0x140af15d0
// InventoryUserUIUtils::GetDamageTypePosition   inventoryuseruiinterface.cpp:648
namespace f4m_140af15e0 {
struct TableEntry_140af15e0 {
    uint64_t key;
    uint64_t pad;
    int32_t value;
    int32_t pad2;
};

extern TableEntry_140af15e0 DAT_145a66bf0[];

int InventoryUserUIUtils_GetDamageTypePosition(uint64_t key)
{
    int result = -1;
    for (TableEntry_140af15e0* p = DAT_145a66bf0; p != DAT_145a66bf0 + 9; ++p) {
        if (key == p->key) {
            result = p->value;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140af15e0

// @f4 0x140af1600
// InventoryUserUIUtils::GetDamageTypePosition   inventoryuseruiinterface.cpp:666
namespace f4m_140af1610 {
class ActorValueInfo;

class BGSDamageType {
private:
    char baseForm[0x20];

public:
    const ActorValueInfo* GetResistanceActorValue() const { return resistanceActorValue; }

private:
    const ActorValueInfo* resistanceActorValue;
};

namespace InventoryUserUIUtils {
struct ResistancePositionMap {
    const ActorValueInfo* actorValue;
    const void* displayData;
    unsigned int position;
};
} // namespace InventoryUserUIUtils

extern "C" const InventoryUserUIUtils::ResistancePositionMap DAT_145a66bf0[9];

namespace InventoryUserUIUtils {
// src: PC_PDB_2019 0x140af1610
unsigned int GetDamageTypePosition(const BGSDamageType* damageType) {
    const ActorValueInfo* resistance = damageType ? damageType->GetResistanceActorValue() : nullptr;
    if (resistance) {
        unsigned int position = static_cast<unsigned int>(-1);
        for (const ResistancePositionMap& entry : DAT_145a66bf0) {
            if (resistance == entry.actorValue) {
                position = entry.position;
                break;
            }
        }
        return position;
    }
    return static_cast<unsigned int>(-1);
}
} // namespace InventoryUserUIUtils
}   // namespace f4m_140af1610

// @f4 0x140af1650
// InventoryUserUIUtils::GetNumDamagePositions   inventoryuseruiinterface.cpp:674
namespace f4m_140af1660 {
// Returns the fixed value 0x6; what the value means is not known yet.
int InventoryUserUIUtils_GetNumDamagePositions()
{
    return 0x6;
}
}   // namespace f4m_140af1660

// @f4 0x140af1660
// <lambda_246f385adda823df93d593a4e2093836>::<lambda_246f385adda823df93d593a4e2093836>   aiprocess.h:1380
namespace f4m_140af1670 {
void* lambda_246f385a_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140af1670

// @f4 0x140af1670
// <lambda_246f385adda823df93d593a4e2093836>::operator()   aiprocess.h:1380
namespace f4m_140af1680 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_246f385a_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140af1680

// @f4 0x140af16a0
// <lambda_b2c7cb96d33198ee327986f66bc5d290>::operator()   aiprocess.h:1395
namespace f4m_140af16b0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_b2c7cb96_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140af16b0

// @f4 0x140af16f0
// `anonymous namespace'::InitResistanceActorValuePointers   inventoryuseruiinterface.cpp:98
namespace f4m_140af1700 {
extern uint64_t DAT_145a66bf0;
extern uint64_t DAT_145a66c08;
extern uint64_t DAT_145a66c20;
extern uint64_t DAT_145a66c38;
extern uint64_t DAT_145a66c50;
extern uint64_t DAT_145a66c68;
extern uint64_t DAT_145a66c80;
extern uint64_t DAT_145a66c98;
extern uint64_t DAT_145a66cb0;
uint64_t BSTSingletonImplicit_QInstance();

void InitResistanceActorValuePointers_f(void)



{

  int64_t value1;

  

  value1 = BSTSingletonImplicit_QInstance();

  DAT_145a66bf0 = *(uint64_t *)(value1 + 0xa8);

  value1 = BSTSingletonImplicit_QInstance();

  DAT_145a66c08 = *(uint64_t *)(value1 + 0x2e8);

  value1 = BSTSingletonImplicit_QInstance();

  DAT_145a66c20 = *(uint64_t *)(value1 + 0x2f8);

  value1 = BSTSingletonImplicit_QInstance();

  DAT_145a66c38 = *(uint64_t *)(value1 + 0x318);

  value1 = BSTSingletonImplicit_QInstance();

  DAT_145a66c50 = *(uint64_t *)(value1 + 0x300);

  value1 = BSTSingletonImplicit_QInstance();

  DAT_145a66c68 = *(uint64_t *)(value1 + 0x308);

  value1 = BSTSingletonImplicit_QInstance();

  DAT_145a66c80 = *(uint64_t *)(value1 + 0x2e0);

  value1 = BSTSingletonImplicit_QInstance();

  DAT_145a66c98 = *(uint64_t *)(value1 + 0x2f0);

  value1 = BSTSingletonImplicit_QInstance();

  DAT_145a66cb0 = *(uint64_t *)(value1 + 0x188);

  return;

}
}   // namespace f4m_140af1700

// @f4 0x140af1a90
// <lambda_e5254c7ab14b52a2beb96817a90c01e6>::operator()   inventoryuseruiinterface.cpp:181
namespace f4m_140af1aa0 {
class TESForm {
public:
    uint8_t unk00[0x1a];
    uint8_t formType;
};

class TESObjectREFR;

struct ActivateContext {
    TESForm** form;
    bool* blocked;
    uint32_t* count;
};

struct ActivateEvent {
    uint8_t unk00[0x18];
    void* handle;
};

extern void* pPlayer;
TESForm* ExtraDataList_GetOwner(void* handle);
TESForm* TESObjectREFR_GetOwner(TESForm* form);
bool PlayerCharacter_IsFriendAnOwner(void* player, TESForm* target, uint32_t count);

// Resolves the activation target and records whether the player may activate it; returns 1 to keep notifying.
inline TESForm* AsReference(TESForm* form) {
    return form->formType == 0x41 ? form : 0;
}

uint32_t lambda_e5254c7a_op_call(ActivateContext* context, ActivateEvent* event) {
    TESForm* target = ExtraDataList_GetOwner(event->handle);
    if (!target) {
        target = *context->form;
        if (!AsReference(target)) {
            target = TESObjectREFR_GetOwner(target);
        }
    }
    *context->blocked = !PlayerCharacter_IsFriendAnOwner(pPlayer, target, *context->count);
    return *context->blocked == false;
}
}   // namespace f4m_140af1aa0

// @f4 0x140af1b20
// <lambda_900fde0cc5742759c7713f54527038c2>::operator()   inventoryuseruiinterface.cpp:270
namespace f4m_140af1b30 {
// The block of a BSTSmallArray: elements stored inline, else on the heap.
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    uint32_t reserved;
    union
    {
        void* heap;
        char local[N];
    };
};

struct IntArray_140af1b30 : public BSTSmallArrayHeapAllocator<0x10>
{
    BSTArrayBase base;

    uint32_t* Buffer() { return (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap; }
};

struct IntArrayOwner_140af1b30
{
    IntArray_140af1b30* array;

    int lambda_900fde0c_op_call(uint32_t unused, uint32_t value);
};

int IntArrayOwner_140af1b30::lambda_900fde0c_op_call(uint32_t unused, uint32_t value)
{
    IntArray_140af1b30* a = array;
    uint32_t capacity = a->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(a);
    uint32_t index = a->base.AddUninitialized(functor, capacity, sizeof(uint32_t));
    if (index != 0xffffffff) {
        uint32_t* slot = &a->Buffer()[index];
        if (slot)
            *slot = value;
    }
    return 1;
}
}   // namespace f4m_140af1b30

// @f4 0x140af1bd0
// <lambda_b2a4f8bf62ad04459a1fd73e332c0ad6>::operator()   inventoryuseruiinterface.cpp:281
namespace f4m_140af1be0 {
extern void* DAT_1458d4980;  // the target

void BGSInventoryInterface_SetQuickkeyIndex(void* target, void* first, void* second, uint8_t value);  // the call

// src: reasoned name. A functor holding the first argument and a pointer to the byte passed on.
struct CallFunctorBE0 {
    void* first;            // 00
    const uint8_t* value;   // 08
};

// src: reasoned name (one instance of a functor template). Calls 0x1401a3e50 on the global target with the stored
// first argument, the item and the byte; asks to continue.
uint32_t lambda_b2a4f8bf_op_call(CallFunctorBE0* functor, void* unused, void* item)
{
    BGSInventoryInterface_SetQuickkeyIndex(DAT_1458d4980, functor->first, item, *functor->value);
    return 1;
}
}   // namespace f4m_140af1be0

// @f4 0x140af1c00
// <lambda_e104b686c95ec0310a24d1706b4a9499>::operator()   inventoryuseruiinterface.cpp:308
namespace f4m_140af1c10 {
class PairCheckValue;

// src: reasoned name. An object with two pointers that must both be set.
struct PairCheckObject {
    void* first;   // 00
    void* second;  // 08
};

PairCheckValue* BGSInventoryItem_GetStackAt(PairCheckObject* object, uint32_t which);  // the value for the object
bool InventoryUserUIUtils_IsValidItem(PairCheckObject* object, PairCheckValue* value);    // the test

// src: reasoned name (one instance of a test template; the first parameter is the unused owner). True when both
// pointers are set and the object passes 0x140aed570 with its value for the index.
bool lambda_e104b686_op_call(void* owner, PairCheckObject* object, uint32_t which)
{
    if (object->first && object->second && InventoryUserUIUtils_IsValidItem(object, BGSInventoryItem_GetStackAt(object, which))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140af1c10

// @f4 0x140af1c50
// <lambda_e104b686c95ec0310a24d1706b4a9499>::<helper_func_cdecl>   inventoryuseruiinterface.cpp:310
namespace f4m_140af1c60 {
class PairCheckValue;

// src: reasoned name. An object with two pointers that must both be set.
struct PairCheckObject {
    void* first;   // 00
    void* second;  // 08
};

PairCheckValue* BGSInventoryItem_GetStackAt(PairCheckObject* object);                 // the value for the object
bool InventoryUserUIUtils_IsValidItem(PairCheckObject* object, PairCheckValue* value);    // the test

// src: reasoned name (one instance of a test template). True when both pointers are set and the object passes
// 0x140aed570 with its value.
bool lambda_e104b686(PairCheckObject* object)
{
    if (object->first && object->second && InventoryUserUIUtils_IsValidItem(object, BGSInventoryItem_GetStackAt(object))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140af1c60

// @f4 0x140af1cc0
// <lambda_1a0c866885ee537ee39dbddb16d07643>::operator()   inventoryuseruiinterface.cpp:368
namespace f4m_140af1cd0 {
class FilterSet;
class FilterArg;

// src: reasoned name. An item whose key at +0x18 is tested.
struct FilteredItem {
    char unk00[0x18];
    void* key;  // 18
};

bool InventoryUserUIUtils_FindDroppedItemReference(FilterSet* set, void* key, FilterArg* arg);  // whether the set holds the key

// src: reasoned name. A visitor that goes on while its set does not hold the items' keys.
struct NotInSetVisitor {
    uint32_t lambda_1a0c8668_op_call(const FilteredItem* item);

    FilterSet* set;  // 00
    FilterArg* arg;  // 08
};

// Asks for the next item while the set does not hold this item's key (1), stops otherwise (0).
uint32_t NotInSetVisitor::lambda_1a0c8668_op_call(const FilteredItem* item)
{
    return !InventoryUserUIUtils_FindDroppedItemReference(set, item->key, arg);
}
}   // namespace f4m_140af1cd0

// @f4 0x140af1cf0
// <lambda_058923059cdd0d3df3877a59c09c4b7b>::operator()   inventoryuseruiinterface.cpp:379
namespace f4m_140af1d00 {
class PairCheckValue;

// src: reasoned name. An object with two pointers that must both be set.
struct PairCheckObject {
    void* first;   // 00
    void* second;  // 08
};

PairCheckValue* BGSInventoryItem_GetStackAt(PairCheckObject* object, uint32_t which);  // the value for the object
bool InventoryUserUIUtils_IsValidItem(PairCheckObject* object, PairCheckValue* value);    // the test

// src: reasoned name (one instance of a test template; the first parameter is the unused owner). True when both
// pointers are set and the object passes 0x140aed570 with its value for the index.
bool lambda_05892305_op_call(void* owner, PairCheckObject* object, uint32_t which)
{
    if (object->first && object->second && InventoryUserUIUtils_IsValidItem(object, BGSInventoryItem_GetStackAt(object, which))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140af1d00

// @f4 0x140af1d40
// <lambda_058923059cdd0d3df3877a59c09c4b7b>::<helper_func_cdecl>   inventoryuseruiinterface.cpp:381
namespace f4m_140af1d50 {
class CheckedValue;

CheckedValue* BGSInventoryItem_GetStackAt(void* pair);  // the value the pair stands for

// src: reasoned name. A pair of required pointers checked against a value.
class CheckedPair {
public:
    bool InventoryUserUIUtils_IsValidItem(CheckedValue* value);  // whether the pair accepts the value
    bool lambda_05892305();

    void* first;   // 00
    void* second;  // 08
};

// Whether both pointers are set and the pair accepts its own value.
bool CheckedPair::lambda_05892305()
{
    return first && second && InventoryUserUIUtils_IsValidItem(BGSInventoryItem_GetStackAt(this));
}
}   // namespace f4m_140af1d50

// @f4 0x140af1d90
// `anonymous namespace'::GetComparisonItems   inventoryuseruiinterface.cpp:498
namespace f4m_140af1da0 {
struct Form;
struct FormMatch;
struct InventoryEntries;
struct FormIndex;
struct MatchAllocator;

struct FormMatches
{
    void* heap;
    FormMatch* entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;
};

struct FormMatchVisitor
{
    Form* const& form;
    FormMatches* matches;
};

struct IndexedFormVisitor
{
    MatchAllocator* allocator;
    FormMatchVisitor* visitor;
};

struct InventoryReadLock;
void BSReadWriteLock_LockForRead(InventoryReadLock* lock);
void BSReadWriteLock_UnlockRead(InventoryReadLock* lock);

struct InventoryReadScope
{
    InventoryReadLock* lock;

    void Enter(InventoryReadLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct LoadedInventory
{
    InventoryEntries* Entries()
    {
        const size_t entriesOffset = 0x58;
        return reinterpret_cast<InventoryEntries*>(reinterpret_cast<uint8_t*>(this) + entriesOffset);
    }

    InventoryReadLock* Lock()
    {
        const size_t lockOffset = 0x78;
        return reinterpret_cast<InventoryReadLock*>(reinterpret_cast<uint8_t*>(this) + lockOffset);
    }
};

struct InventoryState
{
    LoadedInventory* LoadedEntries() const
    {
        const size_t inventoryOffset = 0xf8;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<LoadedInventory* const*>(fields + inventoryOffset);
    }
};

extern InventoryState* pPlayer;
void BSScrapArrayAllocator_Deallocate(FormMatches* matches);
FormIndex* TESObjectREFR_HasContainer(InventoryState* state);
MatchAllocator* BGSInventoryItem_GetScratchItem();
void BSTArray_ForEach_2(InventoryEntries* entries, FormMatchVisitor* visitor);
void TESContainer_ForEachContainerObject(FormIndex* index, IndexedFormVisitor* visitor);

void GetComparisonItems_f(Form* form, FormMatches& matches)
{
    if (!form)
    {
        return;
    }

    if (matches.entries)
    {
        BSScrapArrayAllocator_Deallocate(&matches);
        matches.count = 0;
    }

    FormMatchVisitor visitor = { form, &matches };
    InventoryState* state = pPlayer;
    LoadedInventory* inventory = state->LoadedEntries();
    if (inventory)
    {
        InventoryReadScope lock;
        lock.Enter(inventory->Lock());
        BSTArray_ForEach_2(inventory->Entries(), &visitor);
        lock.Leave();
    }
    else
    {
        FormIndex* index = TESObjectREFR_HasContainer(state);
        if (index)
        {
            IndexedFormVisitor indexedVisitor = { BGSInventoryItem_GetScratchItem(), &visitor };
            TESContainer_ForEachContainerObject(index, &indexedVisitor);
        }
    }
}
}   // namespace f4m_140af1da0

// @f4 0x140af1e80
// <lambda_0c8daead170285921b18f1f77d45b64b>::operator()   inventoryuseruiinterface.cpp:504
namespace f4m_140af1e90 {
uint64_t BGSInventoryItem_IsEquipped(uint64_t, uint32_t, uint64_t, uint64_t);
uint64_t BGSInventoryItem_GetEquippedStackID(uint64_t);
uint64_t BSTArray_Add_3(uint64_t, uint64_t, uint32_t);

uint32_t lambda_0c8daead_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value3 + 0x1a);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
    if (value5 != static_cast<uint8_t>(static_cast<uint32_t>(value4))) {
        return 1;
    }
    const uint64_t callResult1 = BGSInventoryItem_IsEquipped(arg2, 0, value3, value2);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    const uint64_t callResult2 = BGSInventoryItem_GetEquippedStackID(arg2);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BSTArray_Add_3(value8, arg2, static_cast<uint32_t>(callResult2));
    return 1;
}
}   // namespace f4m_140af1e90

// @f4 0x140af1ee0
// <lambda_e1ea9bd4a3e3ffbaffe3ef5dbf3eebb1>::operator()   inventoryuseruiinterface.cpp:544
namespace f4m_140af1ef0 {
// lambda_e1ea9bd4_op_call: evaluates a value for the actor and an object: the item's base object when
// one is given and resolves, otherwise the actor's default (slot 87). Returns the default
// constant when there is no actor.

struct ValueObject;

class ValueActor
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual ValueObject* GetDefaultObject();
};

struct ValueItem
{
    unsigned char pad00[0x18];
    void* base;
};

extern float DAT_142c48d60;

ValueObject* ExtraDataList_GetInstanceData(void* a_base);
float CombatFormulas_GetWeaponDisplayRateOfFire(ValueActor* a_actor, ValueObject* a_object);

struct ValueEvaluator
{
    float lambda_e1ea9bd4_op_call(ValueActor** a_actor, ValueItem* a_item);
};

float ValueEvaluator::lambda_e1ea9bd4_op_call(ValueActor** a_actor, ValueItem* a_item)
{
    ValueActor* actor = *a_actor;
    if (actor) {
        ValueObject* object = 0;
        if (a_item) {
            object = ExtraDataList_GetInstanceData(a_item->base);
        }
        if (!object) {
            object = actor->GetDefaultObject();
        }
        return CombatFormulas_GetWeaponDisplayRateOfFire(actor, object);
    }
    return DAT_142c48d60;
}
}   // namespace f4m_140af1ef0

// @f4 0x140af1f40
// <lambda_e1ea9bd4a3e3ffbaffe3ef5dbf3eebb1>::<helper_func_cdecl>   inventoryuseruiinterface.cpp:560
namespace f4m_140af1f50 {
// The default value.  src: reasoned name
extern "C" float DAT_142c48d60;

// The object's vtable, with the entry this function uses.  src: reasoned name
struct VTable
{
    char pad000[0x2b8];
    void* (*m_pVf2b8)(void* aObj);   // 0x2b8
};

// The object.  src: reasoned name
struct Obj
{
    VTable* m_pVtable;   // 0x00
};

// The optional source.  src: reasoned name
struct Some
{
    char pad000[0x18];
    void* m_p18;   // 0x18
};

// The owner.  src: reasoned name
struct Self
{
    Obj* m_p0;   // 0x00
};

// Resolves the source.  src: reasoned name
extern "C" void* ExtraDataList_GetInstanceData(void* a1);

// Applies the value.  src: reasoned name
extern "C" float CombatFormulas_GetWeaponDisplayRateOfFire(void* a1, void* a2);

// Resolves the value and applies it.
// src: reasoned name
float lambda_e1ea9bd4(Self* self, Some* a2)
{
    Obj* p = self->m_p0;
    if (p != NULL)
    {
        void* r = NULL;
        if (a2 != NULL)
            r = ExtraDataList_GetInstanceData(a2->m_p18);
        if (r == NULL)
            r = p->m_pVtable->m_pVf2b8(p);

        return CombatFormulas_GetWeaponDisplayRateOfFire(p, r);
    }
    return DAT_142c48d60;
}
}   // namespace f4m_140af1f50

// @f4 0x140af1fd0
// <lambda_6e506556fd6fbb0f851c2cb010e1d321>::operator()   inventoryuseruiinterface.cpp:751
namespace f4m_140af1fe0 {
struct RefObj_140af1fe0
{
    virtual ~RefObj_140af1fe0() throw();
    long refCount;      // 0x8
};

struct Holder_140af1fe0
{
    void* first;                // 0x0
    RefObj_140af1fe0* obj;      // 0x8
};

struct Target_140af1fe0;

void* BGSInventoryItem_GetInstanceData(Target_140af1fe0** src, int arg) throw();
Holder_140af1fe0* BGSObjectInstance_ctor(Holder_140af1fe0* out, void* a, void* b) throw();

struct Lambda_140af1fe0
{
    Target_140af1fe0*** src;    // 0x0
    uint32_t* index;            // 0x8

    Holder_140af1fe0* lambda_6e506556_op_call(Holder_140af1fe0* out);
};

Holder_140af1fe0* Lambda_140af1fe0::lambda_6e506556_op_call(Holder_140af1fe0* out)
{
    Holder_140af1fe0 tmp;
    Target_140af1fe0* t = **src;
    Holder_140af1fe0* h = BGSObjectInstance_ctor(&tmp, t, BGSInventoryItem_GetInstanceData(*src, *index));
    BGSObjectInstance_ctor(out, h->first, h->obj);
    RefObj_140af1fe0* o = tmp.obj;
    if (o && _InterlockedDecrement(&o->refCount) == 0)
        delete o;
    return out;
}
}   // namespace f4m_140af1fe0

// @f4 0x140af2070
// <lambda_8372f29ca2c26be5e430d792e831a464>::operator()   inventoryuseruiinterface.cpp:908
namespace f4m_140af2080 {
// Scaleform-style value: object interface, type tag, payload.
struct GValue;

struct GObjectInterface
{
	void Value_ObjectInterface_ObjectRelease(GValue* a_value, void* a_data);
};

struct GValue
{
	GObjectInterface* m_objectInterface;
	unsigned int m_type;
	unsigned int m_pad0C;
	union
	{
		double m_number;
		void* m_data;
	};

	bool IsManaged() const { return (m_type >> 6) & 1; }
};

struct FixedString
{
	const char* m_data;

	FixedString* BSFixedStringCS_ctor_3(const char* a_text);
	void BSFixedStringCS_dtor();
};


struct GameForm
{
	void* m_vtable;
	unsigned long long m_unk08;
	unsigned int m_unk10;
	unsigned short m_unk14;
	unsigned short m_unk16;
	unsigned short m_unk18;
	unsigned char m_formType;
};

const char* ActorValueInfo_QAbbreviation(GameForm* a_form);
void IUUIIUtils_AddItemCardInfoEntry(void* a_root, void* a_movie, FixedString* a_name, GValue* a_value, float a_a, float a_b, float a_c);

struct NumberSetter
{
	GValue* m_value;
	void* m_root;
	void* m_movie;

	int lambda_8372f29c_op_call(GameForm* a_form, int a_number);
};

int NumberSetter::lambda_8372f29c_op_call(GameForm* a_form, int a_number)
{
	if (a_form && a_form->m_formType == 0x62)
	{
		const char* name = ActorValueInfo_QAbbreviation(a_form);
		if (name && *name)
		{
			GValue* value = m_value;
			if (value->IsManaged())
			{
				value->m_objectInterface->Value_ObjectInterface_ObjectRelease(value, value->m_data);
				value->m_objectInterface = 0;
			}
			value->m_type = 5;
			value->m_number = a_number;
			FixedString str;
			IUUIIUtils_AddItemCardInfoEntry(m_root, m_movie, str.BSFixedStringCS_ctor_3(ActorValueInfo_QAbbreviation(a_form)), m_value, 0.0f, FLT_MAX, FLT_MAX);
			str.BSFixedStringCS_dtor();
		}
	}
	return 1;
}
}   // namespace f4m_140af2080

// @f4 0x140af2180
// <lambda_e5574e48b3df9778bede9027ac1024cf>::operator()   inventoryuseruiinterface.cpp:924
namespace f4m_140af2190 {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class EffectItem;

template <class T, class A>
T* begin(BSTArray<T, A>& arArray)
{
    return arArray.size == 0 ? 0 : (T*)arArray.data;
}

template <class T, class A>
T* end(BSTArray<T, A>& arArray)
{
    return arArray.size == 0 ? 0 : (T*)arArray.data + arArray.size;
}

class EnchantmentItem
{
public:
    unsigned char unk00[0x98];
    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;  // 0x98
};

// The per-effect visitor; it carries the outer visitor's captures.
struct EffectVisitor
{
    BSContainer::ForEachResult lambda_f530f1fc_op_call(EffectItem* apEffect) const;

    void* pCapture0;  // 0x00
    void* pCapture1;  // 0x08
    void* pCapture2;  // 0x10
};

// Visits every effect of an enchantment with EffectVisitor.
struct EnchantmentVisitor
{
    BSContainer::ForEachResult lambda_e5574e48_op_call(EnchantmentItem* apEnch) const;

    void* pCapture0;  // 0x00
    void* pCapture1;  // 0x08
    void* pCapture2;  // 0x10
};

// src: PC_PDB_2019 0x140af2190
BSContainer::ForEachResult EnchantmentVisitor::lambda_e5574e48_op_call(EnchantmentItem* apEnch) const
{
    if (apEnch)
    {
        const EffectVisitor visitor = { pCapture0, pCapture1, pCapture2 };
        for (EffectItem* pEffect : apEnch->listOfEffects)
        {
            if (visitor.lambda_f530f1fc_op_call(pEffect) != BSContainer::FER_CONTINUE)
                break;
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_140af2190

// @f4 0x140af2230
// <lambda_ca715b8d395000e1395b1d1b234a6c57>::operator()   inventoryuseruiinterface.cpp:967
namespace f4m_140af2240 {
// src: PC_PDB_2019 0x140af2240

struct ObjectInterface_140af2240;

union ValuePayload_140af2240
{
    void* object;
    uint32_t number;
    bool flag;
    uint64_t reserved[2];
};

struct Value_140af2240
{
    Value_140af2240() {}
    Value_140af2240(void* value) { payload.object = value; interface = 0; flags = 6; }
    Value_140af2240(uint32_t value) { interface = 0; flags = 4; payload.number = value; }
    Value_140af2240(bool value) { payload.flag = value; interface = 0; flags = 2; }

    ObjectInterface_140af2240* interface;   
    uint32_t flags;                          
    uint32_t unk0c;                          
    ValuePayload_140af2240 payload;          
};

struct Wrapper_140af2240
{
    ObjectInterface_140af2240* interface;   
    uint32_t unk08;                          
    uint32_t unk0c;                          
    void* object;                            
};

struct Context_140af2240
{
    Wrapper_140af2240* source;              
    Wrapper_140af2240* target;              
};

struct SubObject_140af2240
{
    virtual void unk00() {}                 
    virtual void unk08() {}                 
    virtual void unk10() {}                 
    virtual void unk18() {}                 
    virtual void unk20() {}                 
    virtual void unk28() {}                 
    virtual void unk30() {}                 
    virtual void unk38() {}                 
    virtual void* unk40() { return 0; }     
};

struct BoundObject_140af2240
{
    uint8_t unk00[0x1a];                    
    uint8_t kind;                           
    uint8_t unk1b[0x4d];                    
    SubObject_140af2240 sub;                
};

struct FavoriteManager_140af2240;

extern FavoriteManager_140af2240* DAT_145a5fc90;

void GFx_Movie_CreateObject(ObjectInterface_140af2240* iface, Value_140af2240* out, uint32_t a3, uint32_t a4, uint32_t a5);
bool Value_ObjectInterface_SetMember(ObjectInterface_140af2240* iface, void* object, const char* name, const Value_140af2240& value, bool flag);
void Value_ObjectInterface_ObjectRelease(ObjectInterface_140af2240* iface, Value_140af2240* value, void* object);
bool FavoritesManager_IsComponentFavorite(FavoriteManager_140af2240* manager, const BoundObject_140af2240* object);
bool Value_ObjectInterface_PushBack(ObjectInterface_140af2240* iface, void* object, const Value_140af2240& value);

static inline bool IsObjectType_140af2240(const Value_140af2240& value)
{
    return (value.flags & 0x8f) == 0xa;
}

static inline void ReleaseValue_140af2240(Value_140af2240& value)
{
    if ((uint8_t)(value.flags >> 6) & 1)
        Value_ObjectInterface_ObjectRelease(value.interface, &value, value.payload.object);
}

int lambda_ca715b8d_op_call(Context_140af2240* context, BoundObject_140af2240* bound, uint32_t count)
{
    BoundObject_140af2240* object = (bound != 0 && bound->kind == 8) ? bound : 0;

    Value_140af2240 value;
    value.interface = 0;
    value.flags = 0;
    GFx_Movie_CreateObject(context->source->interface, &value, 0, 0, 0);

    {
        Value_140af2240 text(object->sub.unk40());
        Value_ObjectInterface_SetMember(value.interface, value.payload.object, "text", text, IsObjectType_140af2240(value));
        ReleaseValue_140af2240(text);
    }
    {
        Value_140af2240 number(count);
        Value_ObjectInterface_SetMember(value.interface, value.payload.object, "count", number, IsObjectType_140af2240(value));
        ReleaseValue_140af2240(number);
    }
    {
        Value_140af2240 tagged(FavoritesManager_IsComponentFavorite(DAT_145a5fc90, object));
        Value_ObjectInterface_SetMember(value.interface, value.payload.object, "taggedForSearch", tagged, IsObjectType_140af2240(value));
        ReleaseValue_140af2240(tagged);
    }

    Value_ObjectInterface_PushBack(context->target->interface, context->target->object, value);
    ReleaseValue_140af2240(value);
    return 1;
}
}   // namespace f4m_140af2240

// @f4 0x140af2420
// <lambda_594ce6aba954cb9eba31a6962e9e6f7a>::operator()   inventoryuseruiinterface.cpp:996
namespace f4m_140af2430 {
struct FixedString_140af2430
{
    const char* data;                     
};

struct BStringT_140af2430
{
    char* data;                           
    uint16_t length;                      
    uint16_t unk0a;                       
    uint32_t unk0c;                       
};

union PropertyData_140af2430
{
    uint64_t integer;
    double floating;
    void* pointer;
    uint8_t byte;
    struct PropertyDataPair_140af2430 { uint64_t low; uint64_t high; } pair;
};

struct PropertyValue_140af2430
{
    void* unk00;                          
    uint32_t type;                        
    uint32_t unk0c;                       
    PropertyData_140af2430 data;          
};

struct Source_140af2430
{
    void* unk00;                          
    uint32_t flags;                       
    uint32_t unk0c;                       
    void* unk10;                          
};

struct Context_140af2430
{
    uint8_t* flag;                        
    Source_140af2430* source08;           
    Source_140af2430* source10;           
    void** item18;                        
    Source_140af2430* source20;           
};

struct TESCondition_140af2430
{
    uint8_t unk00;                        
};

struct EffectSetting_140af2430
{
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
    uint64_t unk58;                       
    uint64_t unk60;                       
    uint64_t unk68;                       
    uint32_t flags;                       
    uint64_t unk74;                       
    uint64_t unk7c;                       
    uint64_t unk84;                       
    uint64_t unk8c;                       
    uint64_t unk94;                       
    uint64_t unk9c;                       
    uint64_t unka4;                       
    uint64_t unkac;                       
    uint64_t unkb4;                       
    uint64_t unkbc;                       
    uint64_t unkc4;                       
    uint32_t unkD0;                       
    uint32_t unkD4;                       
    void* actorValue;                     
};

struct EffectItem_140af2430
{
    void* unk00;                          
    void* unk08;                          
    EffectSetting_140af2430* setting;     
    void* unk18;                          
    TESCondition_140af2430 condition;     
};

struct ActorValue_140af2430
{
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
    uint64_t unk58;                       
    uint64_t unk60;                       
    uint64_t unk68;                       
    uint64_t unk70;                       
    uint64_t unk78;                       
    uint64_t unk80;                       
    uint64_t unk88;                       
    uint64_t unk90;                       
    uint64_t unk98;                       
    uint64_t unka0;                       
    uint64_t unka8;                       
    uint64_t unkb0;                       
    uint64_t unkb8;                       
    uint64_t unkc0;                       
    uint64_t unkc8;                       
    void* unkD0;                          
};

extern void* pPlayer;
extern char DAT_142c4bb83[];
extern uint32_t DAT_1458d0688;
extern FixedString_140af2430 DAT_1458d0680;
extern uint8_t QEmptyString_2_destroy_empty;
extern FixedString_140af2430 PipboyInventoryData_ScaleWithDurationKeySC;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

bool TESCondition_IsTrue(const TESCondition_140af2430* condition, void* a, void* b);
bool EffectSetting_CheckConditions(EffectSetting_140af2430* setting, void* a, void* b);
void GFx_Movie_CreateObject(void* obj, Source_140af2430* source, int a, int b, int c);
void nsStatsMenuUtils_GetEffectDisplayInfo(void* item, EffectItem_140af2430* effect, float& value, float& duration);
FixedString_140af2430* BSFixedStringCS_ctor(FixedString_140af2430* str);
void PipboyInventoryData_GetAbbrev(const EffectItem_140af2430* effect, BStringT_140af2430& out);
FixedString_140af2430* BSFixedStringCS_ctor_3(FixedString_140af2430* str, const char* text);
void BSFixedStringCS_op_assign(FixedString_140af2430* dest, const FixedString_140af2430* src);
void BSFixedStringCS_dtor(FixedString_140af2430* str);
ActorValue_140af2430* BSTSingletonImplicit_QInstance();
void** BSFixedStringCS_QEmptyString();
void EffectItem_GetDescription(EffectItem_140af2430* effect, BStringT_140af2430& out, const char* a, const char* b, float value, float duration);
uint64_t BSFixedStringCS_QString(FixedString_140af2430* str);
const char* BSFixedString_QString(const FixedString_140af2430* str);
void Value_ObjectInterface_SetMember(void* obj, void* data, const char* key, PropertyValue_140af2430* value, bool flag);
void Value_ObjectInterface_ObjectRelease(void* ptr, PropertyValue_140af2430* value, uint64_t data);
void atexit_f(void* callback);
void Value_ObjectInterface_PushBack(void* obj, void* data, Source_140af2430* source);
void MemoryManager_UpdateInitState(uint64_t* allocator, int* state);
void MemoryManager_Deallocate(uint64_t* allocator, void* ptr, int freeFlag);

static inline void ClearBString_140af2430(BStringT_140af2430& str)
{
    str.data = 0;
    str.length = 0;
    str.unk0a = 0;
}

static inline void ReplaceString_140af2430(FixedString_140af2430* dest, const char* text)
{
    FixedString_140af2430 storage;
    FixedString_140af2430* temp = BSFixedStringCS_ctor_3(&storage, text);
    BSFixedStringCS_op_assign(dest, temp);
    BSFixedStringCS_dtor(&storage);
}

static inline void EmitProperty_140af2430(Source_140af2430* source, PropertyValue_140af2430* value, const char* key)
{
    Value_ObjectInterface_SetMember(source->unk00, source->unk10, key, value, (source->flags & 0x8f) == 0xa);
    const uint8_t propertyFlags = static_cast<uint8_t>(value->type >> 6);
    if ((propertyFlags & 1) != 0)
        Value_ObjectInterface_ObjectRelease(value->unk00, value, value->data.integer);
}

static inline void ReleaseBString_140af2430(BStringT_140af2430& str)
{
    char* data = str.data;
    if (data != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, data, 0);
        str.data = 0;
    }
}

int lambda_594ce6ab_op_call(Context_140af2430* context, EffectItem_140af2430* effect)
{
    if ((static_cast<uint8_t>(effect->setting->flags >> 15) & 1) != 0)
        return true;

    if (*context->flag == 0)
    {
        if (!TESCondition_IsTrue(&effect->condition, pPlayer, pPlayer))
            return true;
        if (!EffectSetting_CheckConditions(effect->setting, pPlayer, pPlayer))
            return true;
    }

    GFx_Movie_CreateObject(context->source08->unk00, context->source10, 0, 0, 0);

    float value = 0.0f;
    float duration = 0.0f;
    nsStatsMenuUtils_GetEffectDisplayInfo(*context->item18, effect, value, duration);

    FixedString_140af2430 name;
    BSFixedStringCS_ctor(&name);

    BStringT_140af2430 abbrev;
    ClearBString_140af2430(abbrev);

    BStringT_140af2430 display;
    ClearBString_140af2430(display);


    bool showAsPercent;
    bool isSpecial = true;
    bool percentFlag = false;

    if (effect->setting->unkD0 == 0 &&
        duration > 0.0f &&
        (static_cast<uint8_t>(effect->setting->flags >> 1) & 1) == 0)
        showAsPercent = isSpecial;
    else
        showAsPercent = false;

    PipboyInventoryData_GetAbbrev(effect, abbrev);
    const char* fallback = DAT_142c4bb83;
    if (abbrev.length != 0)
        ReplaceString_140af2430(&name, abbrev.data != 0 ? abbrev.data : fallback);

    if (effect->setting->unkD0 == 0x1f)
    {
        isSpecial = false;
        percentFlag = true;
        showAsPercent = false;
    }
    else
    {
        void* actorValue = effect->setting->actorValue;
        ActorValue_140af2430* instance = BSTSingletonImplicit_QInstance();
        if (instance->unkD0 == actorValue)
        {
            percentFlag = true;
        }
        else
        {
            void** holder = BSFixedStringCS_QEmptyString();
            if (name.data == *holder)
            {
                EffectItem_GetDescription(effect, display, fallback, fallback, value, duration);
                if (display.data != 0)
                {
                    const char first = display.data[0];
                    if ((unsigned char)first == '$' || first == '%')
                    {
                        percentFlag = first == '%';
                        ReplaceString_140af2430(&name, display.data + 1);
                    }
                }
            }
        }
    }

    if ((DAT_1458d0688 & 1) == 0)
    {
        DAT_1458d0688 |= 1;
        BSFixedStringCS_ctor_3(&DAT_1458d0680, fallback);
        atexit_f(&QEmptyString_2_destroy_empty);
    }

    if (name.data != DAT_1458d0680.data)
    {
        PropertyValue_140af2430 prop;

        const uint64_t nameId = BSFixedStringCS_QString(&name);
        prop.unk00 = 0;
        prop.type = 6;
        prop.data.integer = nameId;
        EmitProperty_140af2430(context->source10, &prop, "text");

        prop.unk00 = 0;
        prop.type = 5;
        prop.data.floating = (double)value;
        EmitProperty_140af2430(context->source10, &prop, "value");

        if (isSpecial)
        {
            prop.unk00 = 0;
            prop.type = 5;
            prop.data.floating = (double)duration;
            EmitProperty_140af2430(context->source10, &prop, "duration");

            prop.unk00 = 0;
            prop.type = 2;
            prop.data.byte = showAsPercent;
            const char* key = BSFixedString_QString(&PipboyInventoryData_ScaleWithDurationKeySC);
            EmitProperty_140af2430(context->source10, &prop, key);
        }

        prop.unk00 = 0;
        prop.type = 2;
        prop.data.byte = percentFlag;
        EmitProperty_140af2430(context->source10, &prop, "showAsPercent");

        Value_ObjectInterface_PushBack(context->source20->unk00, context->source20->unk10, context->source10);
    }
    else
    {
        uint32_t length;
        if (display.length == 0xffff)
        {
            length = (uint32_t)strlen(display.data);
        }
        else
            length = display.length;

        if (length != 0)
        {
            if (display.data != 0)
                fallback = display.data;

            PropertyValue_140af2430 prop;

            prop.unk00 = 0;
            prop.type = 6;
            prop.data.pointer = (void*)fallback;
            EmitProperty_140af2430(context->source10, &prop, "text");

            prop.unk00 = 0;
            prop.type = 2;
            prop.data.byte = 1;
            EmitProperty_140af2430(context->source10, &prop, "showAsDescription");

            Value_ObjectInterface_PushBack(context->source20->unk00, context->source20->unk10, context->source10);
        }
    }

    ReleaseBString_140af2430(display);
    ReleaseBString_140af2430(abbrev);
    BSFixedStringCS_dtor(&name);
    return true;
}
}   // namespace f4m_140af2430

// @f4 0x140af29d0
// <lambda_396d5779768b168939f9b5466f11db34>::operator()   inventoryuseruiinterface.cpp:1102
namespace f4m_140af29e0 {
struct Entry;

struct EntryArray {
    Entry** data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

struct EntryArrayRef {
    EntryArray* array;
};

uint32_t lambda_396d5779_op_call(EntryArrayRef* ref, Entry* entry)
{
    EntryArray* array = ref->array;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(array));
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry*));
    if (index != 0xFFFFFFFF) {
        Entry** slot = &array->data[index];
        if (slot)
            *slot = entry;
    }
    return 1;
}
}   // namespace f4m_140af29e0

// @f4 0x140af2a70
// <lambda_f530f1fcf40b3d602433948da56ba533>::operator()   inventoryuseruiinterface.cpp:926
namespace f4m_140af2a80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
    uint8_t pad18[0x8];
    unsigned char m20;
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned int m70;
    uint8_t pad74[0x64];
    void* md8;
};

struct Object3
{
    unsigned char m0;
};

struct Object4
{
    Object5* m0;
    void* m8;
    void* m10;
};

struct Object5
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
};

extern "C" {
extern float DAT_142c48d68;
extern void* pPlayer;
float EffectItem_GetMagnitude(Object*);
unsigned char EffectSetting_CheckConditions(void*, void*, void*);
Object3* ActorValueInfo_QAbbreviation(void*);
unsigned char TESCondition_IsTrue(void*, void*, void*);
void* IUUIIUtils_AddItemCardInfoEntry(void*, void*, void*, void*, float, float, float);
void* BSFixedStringCS_ctor_3(void*, Object3*);
void* BSFixedStringCS_dtor(void*);
void* Value_ObjectInterface_ObjectRelease(void*, void*, void*);
}

int lambda_f530f1fc_op_call(Object4* apArg1, Object* apArg2)
{
    unsigned int tmp;
    void* value19 = apArg2;
    if (apArg2->m10 != 0)
    {
        void* value18 = apArg2;
        if ((((uint8_t)(apArg2->m10->m70 >> 15) & 1)) == 0)
        {
            unsigned char result = TESCondition_IsTrue(&apArg2->m20, pPlayer, pPlayer);
            void* value17 = apArg2;
            if (result != 0)
            {
                unsigned char result2 = EffectSetting_CheckConditions(apArg2->m10, pPlayer, pPlayer);
                void* value16 = apArg2;
                if (result2 != 0)
                {
                    void* value3 = apArg2->m10;
                    if (apArg2->m10 != 0)
                    {
                        value3 = apArg2->m10->md8;
                    }
                    float magnitude = EffectItem_GetMagnitude(apArg2);
                    void* value15 = apArg2;
                    if (value3 != 0)
                    {
                        void* value14 = apArg2;
                        if (magnitude > 0.0f)
                        {
                            Object3* result4 = (Object3*)ActorValueInfo_QAbbreviation(value3);
                            void* value13 = apArg2;
                            if (result4 != 0 && result4->m0 != 0)
                            {
                                Object5* value8 = apArg1->m0;
                                if ((((uint8_t)(apArg1->m0->m8 >> 6) & 1)) != 0)
                                {
                                    Object5* value6 = apArg1->m0;
                                    Value_ObjectInterface_ObjectRelease(apArg1->m0->m0, apArg1->m0, apArg1->m0->m10);
                                    value6->m0 = 0;
                                    value8 = value6;
                                }
                                value8->m8 = 5;
                                (*(double*)&value8->m10) = (double)magnitude;
                                Object3* result6 = (Object3*)ActorValueInfo_QAbbreviation(value3);
                                void* result7 = BSFixedStringCS_ctor_3(&tmp, result6);
                                IUUIIUtils_AddItemCardInfoEntry(apArg1->m8, apArg1->m10, result7, apArg1->m0, 0.0f, DAT_142c48d68, DAT_142c48d68);
                                BSFixedStringCS_dtor(&tmp);
                                value13 = value8;
                            }
                            value14 = value13;
                        }
                        value15 = value14;
                    }
                    value16 = value15;
                }
                value17 = value16;
            }
            value18 = value17;
        }
        value19 = value18;
    }
    return 1;
}
}   // namespace f4m_140af2a80

// @f4 0x140af2bf0
// <lambda_232f0e823a3e700a9fd538683820057a>::operator()   inventoryuseruiinterface.cpp:1176
namespace f4m_140af2c00 {
struct Type_140af2c00
{
    uint8_t unk00[0x1A];
    uint8_t formType; // 0x1A
};

struct Item_140af2c00
{
    uint32_t BGSInventoryItem_GetEquippedStackID();
    void*    BGSInventoryItem_GetStackAt(uint32_t index);
    void     PipboyInventoryUtils_FillDamageTypeInfo(void* entry, void* context);

    Type_140af2c00* type; // 0x00
};

struct Visitor_140af2c00
{
    uint32_t lambda_232f0e82_op_call(Item_140af2c00* item);

    void* context; // 0x00
};

// Handles items of form type 0x2B; always asks to continue.
uint32_t Visitor_140af2c00::lambda_232f0e82_op_call(Item_140af2c00* item)
{
    if (item->type->formType == 0x2B)
    {
        item->PipboyInventoryUtils_FillDamageTypeInfo(item->BGSInventoryItem_GetStackAt(item->BGSInventoryItem_GetEquippedStackID()), context);
    }
    return 1;
}
}   // namespace f4m_140af2c00

// @f4 0x140af2c60
// <lambda_18b00a7945d756d9d6de1b8650fa0bd2>::operator()   inventoryuseruiinterface.cpp:1228
namespace f4m_140af2c70 {
extern float DAT_142c48d60;

struct Header_140af2c70 {
    uint8_t unk00[0x1a];       
    uint8_t kind;              
};

struct Object_140af2c70 {
    Header_140af2c70* header;  
};

struct Object2_140af2c70 {
    uint8_t unk00[0x20];       
};

struct Source_140af2c70 {
    void* unk00;               
    Object2_140af2c70* entries;  
};

void* PipboyInventoryUtils_FillResistTypeInfo(void* first, void* second, void* third, float scale);
bool PipboyInventoryUtils_MatchesSlot(void* header, uint32_t index);
uint32_t BGSInventoryItem_GetEquippedStackID(void* object);
void* BGSInventoryItem_GetStackAt(void* object, uint32_t value);

int lambda_18b00a79_op_call(Source_140af2c70* source, Object_140af2c70* object)
{
    if (object->header->kind != 0x1d)
        return 1;

    uint32_t value = BGSInventoryItem_GetEquippedStackID(object);
    void* result = BGSInventoryItem_GetStackAt(object, value);

    float scale = DAT_142c48d60;
    PipboyInventoryUtils_FillResistTypeInfo(object, result, source->unk00, scale);

    for (uint32_t i = 0; i < 9; ++i) {
        if (PipboyInventoryUtils_MatchesSlot(object->header, i)) {
            PipboyInventoryUtils_FillResistTypeInfo(object, result, &source->entries[i], scale);
        }
    }

    return 1;
}
}   // namespace f4m_140af2c70

// @f4 0x140af2d40
// <lambda_32713eb191d2ef392d863802364af9f1>::operator()   inventoryuseruiinterface.cpp:1287
namespace f4m_140af2d50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned int m70;
    uint8_t pad74[0x5c];
    int md0;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    float m0;
};
void nsStatsMenuUtils_GetEffectDisplayInfo(void*, Object*, float*, float*);

int lambda_32713eb1_op_call(Object3* apArg1, Object* apArg2)
{
    float duration;
    float magnitude;
    if ((((uint8_t)(apArg2->m10->m70 >> 15) & 1)) == 0 && apArg2->m10->md0 == 0x1f)
    {
        Object4* value3 = apArg1->m0;
        duration = 0.0f;
        magnitude = 0.0f;
        nsStatsMenuUtils_GetEffectDisplayInfo(value3->m0, apArg2, &duration, &magnitude);
        apArg1->m8->m0 = (duration * 0.01f) + apArg1->m8->m0;
    }
    return 1;
}
}   // namespace f4m_140af2d50

// @f4 0x140af2f70
// <lambda_6a92c18103d5113bfe8f316eec411983>::operator()   inventoryuseruiinterface.cpp:1517
namespace f4m_140af2f80 {
// src: PC_PDB_2019 0x140af2f80 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d1a4b0[];
bool Value_ObjectInterface_GetElement(uint8_t*, uint8_t*, uint32_t, uint8_t*);
bool Value_ObjectInterface_SetMember(uint8_t*, uint8_t*, uint8_t*, uint8_t*, bool);
void Value_ObjectInterface_ObjectRelease(uint8_t*, uint8_t*, uint8_t*);

uint32_t lambda_6a92c181_op_call(uint8_t* a0, uint64_t a1)
{
    uint64_t l48[4];
    uint64_t l28[4];
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint32_t t5;
    bool r6;
    uint64_t t7;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t t11;
    uint32_t t12;
    bool r13;
    uint64_t t14;
    uint64_t t15;
    uint64_t t16;
    uint64_t t17;
    uint64_t t18;
    uint32_t t19;
    bool r20;
    uint64_t t21;
    uint64_t t22;
    uint64_t t23;
    uint64_t t24;
    uint64_t t25;
    uint32_t t26;
    bool r27;
    uint64_t t28;
    uint64_t t29;
    uint64_t t30;
    uint64_t t31;
    uint64_t t32;
    uint32_t t33;
    bool r34;
    uint32_t t35;
    uint64_t t36;
    uint64_t t37;
    t0 = *(uint64_t*)(a0);
    *(uint64_t*)((uint8_t*)l48) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l48 + 0x8) = 0;
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x98) == a1)) {
        t1 = *(uint64_t*)(a0 + 0x8);
        t2 = *(uint64_t*)(a0 + 0x10);
        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x10);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t1);
        t5 = *(uint32_t*)((uint8_t*)(uint8_t*)t2);
        r6 = Value_ObjectInterface_GetElement((uint8_t*)t4, (uint8_t*)t3, t5, ((uint8_t*)l48));
        v0 = (uint64_t)r6;
    } else {
        v0 = t0;
    }
    t7 = *(uint64_t*)(a0);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0xa0) == a1)) {
        t8 = *(uint64_t*)(a0 + 0x8);
        t9 = *(uint64_t*)(a0 + 0x10);
        t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t8 + 0x10);
        t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t8);
        t12 = *(uint32_t*)((uint8_t*)(uint8_t*)t9);
        r13 = Value_ObjectInterface_GetElement((uint8_t*)t11, (uint8_t*)t10, t12, ((uint8_t*)l48));
        v1 = (uint64_t)r13;
    } else {
        v1 = t7;
    }
    t14 = *(uint64_t*)(a0);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t14 + 0xa8) == a1)) {
        t15 = *(uint64_t*)(a0 + 0x8);
        t16 = *(uint64_t*)(a0 + 0x10);
        t17 = *(uint64_t*)((uint8_t*)(uint8_t*)t15 + 0x10);
        t18 = *(uint64_t*)((uint8_t*)(uint8_t*)t15);
        t19 = *(uint32_t*)((uint8_t*)(uint8_t*)t16);
        r20 = Value_ObjectInterface_GetElement((uint8_t*)t18, (uint8_t*)t17, t19, ((uint8_t*)l48));
        v2 = (uint64_t)r20;
    } else {
        v2 = t14;
    }
    t21 = *(uint64_t*)(a0);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t21 + 0x1b0) == a1)) {
        t22 = *(uint64_t*)(a0 + 0x8);
        t23 = *(uint64_t*)(a0 + 0x10);
        t24 = *(uint64_t*)((uint8_t*)(uint8_t*)t22 + 0x10);
        t25 = *(uint64_t*)((uint8_t*)(uint8_t*)t22);
        t26 = *(uint32_t*)((uint8_t*)(uint8_t*)t23);
        r27 = Value_ObjectInterface_GetElement((uint8_t*)t25, (uint8_t*)t24, t26, ((uint8_t*)l48));
        v3 = (uint64_t)r27;
    } else {
        v3 = t21;
    }
    v4 = (uint64_t)0xb0;
    do {
        t28 = *(uint64_t*)(a0);
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)v4 + t28)) == a1)) {
            t29 = *(uint64_t*)(a0 + 0x8);
            t30 = *(uint64_t*)(a0 + 0x10);
            t31 = *(uint64_t*)((uint8_t*)(uint8_t*)t29 + 0x10);
            t32 = *(uint64_t*)((uint8_t*)(uint8_t*)t29);
            t33 = *(uint32_t*)((uint8_t*)(uint8_t*)t30);
            r34 = Value_ObjectInterface_GetElement((uint8_t*)t32, (uint8_t*)t31, t33, ((uint8_t*)l48));
            v5 = (uint64_t)r34;
        } else {
            v5 = t28;
        }
        v4 = (v4 + (uint64_t)8);
    } while (((int64_t)v4 < (int64_t)0x1b0));
    t35 = *(uint32_t*)((uint8_t*)l48 + 0x8);
    if (((t35 & 0x8f) != 0)) {
        t36 = *(uint64_t*)((uint8_t*)l48 + 0x10);
        t37 = *(uint64_t*)((uint8_t*)l48);
        *(uint64_t*)((uint8_t*)l28) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l28 + 0x8) = 2;
        *(uint8_t*)((uint8_t*)l28 + 0x10) = (uint8_t)0x1;
        Value_ObjectInterface_SetMember((uint8_t*)t37, (uint8_t*)t36, DAT_142d1a4b0, ((uint8_t*)l28), (((t35 & 0x8f) == 0xa) != 0));
        if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)l28 + 0x8) >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
            Value_ObjectInterface_ObjectRelease((uint8_t*)*(uint64_t*)((uint8_t*)l28), ((uint8_t*)l28), (uint8_t*)*(uint64_t*)((uint8_t*)l28 + 0x10));
        }
    }
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x10)) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x10)) + 1);
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)l48 + 0x8) >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        Value_ObjectInterface_ObjectRelease((uint8_t*)*(uint64_t*)((uint8_t*)l48), ((uint8_t*)l48), (uint8_t*)*(uint64_t*)((uint8_t*)l48 + 0x10));
    }
    return 1;
}
}   // namespace f4m_140af2f80

// @f4 0x140af3130
// <lambda_f806de94455dc66bc6c5cb98df6f438d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140af3140 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_f806de94_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140af3140

// @f4 0x140af31b0
// <lambda_fed39df3972cfb0965a24c2fd3e40ebc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140af31c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_fed39df3_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140af31c0

// @f4 0x140af3230
// <lambda_c6fa199eb88edb447ed9642d825bb8e2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140af3240 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c6fa199e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140af3240

// @f4 0x140af32c0
// <lambda_d8cdd5643bfd0e554bdd8a262b765296>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140af32d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d8cdd564_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140af32d0

// @f4 0x140af32e0
// <lambda_d8cdd5643bfd0e554bdd8a262b765296>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140af32f0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_d8cdd564(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140af32f0

// @f4 0x140af3330
// <lambda_2a80f9293e3ea364f3dc85dff31dd60a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140af3340 {
struct Resource
{
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct ResourcePtr
{
    Resource* resource;
};

struct CacheTable;
struct ResourceCache
{
    CacheTable* RegistrationTable()
    {
        const size_t registrationOffset = 0x100;
        return reinterpret_cast<CacheTable*>(reinterpret_cast<char*>(this) + registrationOffset);
    }
};

extern ResourceCache* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(CacheTable* table, Resource* resource);

struct ResourceVisitor
{
    bool lambda_2a80f929_op_call(const ResourcePtr& entry);
};

bool ResourceVisitor::lambda_2a80f929_op_call(const ResourcePtr& entry)
{
    Resource* resource = entry.resource;
    ResourceCache* cache = DAT_1438ccfd0;
    const uint32_t resourceType = resource->flags & 0x70000000;
    switch (resourceType)
    {
    case 0x10000000:
    case 0x20000000:
        BSResource_EntryDBBase_ForceLoadEntry_2(cache->RegistrationTable(), resource);
        static_cast<void>(resource->flags);
        break;
    }
    return true;
}
}   // namespace f4m_140af3340

// @f4 0x140af3380
// <lambda_2a80f9293e3ea364f3dc85dff31dd60a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140af3390 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2a80f929(ManagedObject* const& object)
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
}   // namespace f4m_140af3390

// @f4 0x140af3400
// <lambda_c41e061a73715ccc4bee249591182a5c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140af3410 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140af3410 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140af3410 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140af3410* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140af3410* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_c41e061a_op_call(void* context, Entry140af3410** item)
{
    EntryManager140af3410* manager = DAT_1458cd0a0;
    Entry140af3410* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140af3410

// @f4 0x140af3450
// <lambda_c41e061a73715ccc4bee249591182a5c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140af3460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c41e061a(ManagedObject* const& object)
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
}   // namespace f4m_140af3460

// @f4 0x140af34d0
// <lambda_e011d522916f12ad2d3b5ae3a04096d8>::operator()   aiprocess.h:1441
namespace f4m_140af34e0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_e011d522_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140af34e0

// @f4 0x140af3510
// <lambda_c1309333629f106f73ac1c560600de62>::operator()   aiprocess.h:1453
namespace f4m_140af3520 {
void BSTArray_Add_2(void* apArg1);

int lambda_c1309333_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140af3520

// @f4 0x140af3630
// <lambda_8e1ca40c6e0078f22d0c06192d86b04d>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140af3640 {
class VisitContext;

// src: reasoned name. A list of 16-bit indices kept inline when the flag bit of its capacity word is set.
struct SmallIndexList {
    char unk00[8];
    uint32_t capacityFlags;  // 08
    char unk0C[4];
    union {
        uint16_t local[4];   // 10
        uint16_t* heap;      // 10
    };
    uint32_t size;           // 18

    const uint16_t* data() const
    {
        return (capacityFlags & 0x80000000) ? local : heap;
    }
};

// src: reasoned name. A functor that visits the items whose position is named by the next index of the list.
struct IndexListVisitor {
    SmallIndexList* list;   // 00
    uint32_t* next;         // 08
    uint32_t* position;     // 10
    VisitContext* context;  // 18
};

uint32_t lambda_e5254c7a_op_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t lambda_8e1ca40c_op_call(IndexListVisitor* visitor, void* item)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = lambda_e5254c7a_op_call(visitor->context, item, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace f4m_140af3640

// @f4 0x140af36d0
// <lambda_fcae2324951200d0b9216d86c9ee2d6b>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140af36e0 {
struct IndexedItem;
struct ItemVisitor;

struct SelectedIndices
{
    size_t allocation;
    uint32_t storageFlags;
    union
    {
        uint16_t* heap;
        uint16_t local[4];
    } entries;
    uint32_t count;

    const uint16_t* Data() const
    {
        return storageFlags & 0x80000000 ? entries.local : entries.heap;
    }
};

struct SelectionVisitor
{
    const SelectedIndices* selected;
    uint32_t* cursor;
    uint32_t* itemIndex;
    ItemVisitor* visitor;
};

uint32_t lambda_900fde0c_op_call(ItemVisitor* visitor, IndexedItem* item, uint32_t index);

uint32_t lambda_fcae2324_op_call(SelectionVisitor* selection, IndexedItem* item)
{
    uint32_t status = 1;
    const uint16_t* indices = selection->selected->Data();
    const uint32_t index = *selection->itemIndex;
    if (indices[*selection->cursor] == index)
    {
        status = lambda_900fde0c_op_call(selection->visitor, item, index);
        ++*selection->cursor;
        if (status == 1 && *selection->cursor == selection->selected->count)
            status = 0;
    }
    ++*selection->itemIndex;
    return status;
}
}   // namespace f4m_140af36e0

// @f4 0x140af3770
// <lambda_5aacbcfe671f43b7366c5224e01d7d55>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140af3780 {
extern void* DAT_1458d4980;
extern void BGSInventoryInterface_SetQuickkeyIndex(void* a1, void* a2, uint32_t a3, uint8_t a4);

struct Arr_140af3780 {
    uint8_t m_pad0[0x8];
    uint32_t m_o8;
    uint8_t m_padc[0x4];
    union {
        uint16_t* ptr;
        uint16_t inlineBuf[4];
    } m_o10;
    uint32_t m_o18;
};

struct Extra_140af3780 {
    void* m_o0;
    uint8_t* m_o8;
};

struct Obj_140af3780 {
    Arr_140af3780* m_o0;
    uint32_t* m_o8;
    uint32_t* m_o10;
    Extra_140af3780* m_o18;
};

uint32_t lambda_5aacbcfe_op_call(Obj_140af3780* self) {
    uint32_t ret = 1;
    Arr_140af3780* arr = self->m_o0;
    uint16_t* data = (arr->m_o8 & 0x80000000) ? arr->m_o10.inlineBuf : arr->m_o10.ptr;
    uint32_t expected = *self->m_o10;
    if (data[*self->m_o8] == expected) {
        BGSInventoryInterface_SetQuickkeyIndex(DAT_1458d4980, self->m_o18->m_o0, expected, *self->m_o18->m_o8);
        (*self->m_o8)++;
        if (*self->m_o8 == self->m_o0->m_o18) {
            ret = 0;
        }
    }
    (*self->m_o10)++;
    return ret;
}
}   // namespace f4m_140af3780

// @f4 0x140af3820
// <lambda_9f88af28e37470d0181427092c72eb11>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140af3830 {
// addr: 0x140af3830
// src: reasoned from disassembly, lambda in InventoryUserUIInterface

class TESObjectREFR;
class ExtraDataList;
template <class T> class NiPointer;

namespace InventoryUserUIUtils
{
    bool FindDroppedItemReference(TESObjectREFR& arRef, const ExtraDataList& arExtra, NiPointer<TESObjectREFR>& arResult);
}

struct IndexArray_140af3830
{
    uint32_t pad00[2];
    uint32_t capacity;
    uint32_t pad0C;
    union
    {
        uint16_t local[4];
        uint16_t* heap;
    } data;
    uint32_t size;

    const uint16_t* GetData() const
    {
        return (capacity & 0x80000000) ? data.local : data.heap;
    }
};

struct StackLike_140af3830
{
    uint8_t pad00[0x18];
    ExtraDataList* extra;
};

struct DropTarget_140af3830
{
    TESObjectREFR* ref;
    NiPointer<TESObjectREFR>* result;
};

enum ForEachResult_140af3830
{
    kStop = 0,
    kContinue = 1
};

struct lambda_9f88af28_op_call
{
    IndexArray_140af3830& indices;
    uint32_t& index;
    uint32_t& count;
    DropTarget_140af3830& target;

    ForEachResult_140af3830 operator()(StackLike_140af3830& arStack);
};

ForEachResult_140af3830 lambda_9f88af28_op_call::operator()(StackLike_140af3830& arStack)
{
    ForEachResult_140af3830 result = kContinue;
    if (indices.GetData()[index] == count)
    {
        result = InventoryUserUIUtils::FindDroppedItemReference(*target.ref, *arStack.extra, *target.result) ? kStop : kContinue;
        ++index;
        if (result == kContinue && index == indices.size)
            result = kStop;
    }
    ++count;
    return result;
}
}   // namespace f4m_140af3830

// @f4 0x140af38b0
// <lambda_8db1d321b4ace28a8ccff4537d0d98a0>::operator()   inventoryuseruiinterface.h:253
namespace f4m_140af38c0 {
class QueriedSystem;
class QueryResult;

extern QueriedSystem* DAT_1458d4980;  // the system singleton

QueryResult* BGSInventoryInterface_GetObjectA(QueriedSystem* system);  // the system's current entry

// src: reasoned name. Whether the system has no current entry.
bool lambda_8db1d321_op_call()
{
    return BGSInventoryInterface_GetObjectA(DAT_1458d4980) == 0;
}
}   // namespace f4m_140af38c0

// @f4 0x140af38e0
// <lambda_8db1d321b4ace28a8ccff4537d0d98a0>::<helper_func_cdecl>   inventoryuseruiinterface.h:253
namespace f4m_140af38f0 {
struct Registry;
struct RegistryEntry;

extern Registry* DAT_1458d4980;

RegistryEntry* BGSInventoryInterface_GetObjectA(Registry* registry, const void* key);

// Returns true when the global registry has no entry for the key.
bool lambda_8db1d321(const void* key)
{
    return BGSInventoryInterface_GetObjectA(DAT_1458d4980, key) == 0;
}
}   // namespace f4m_140af38f0

// @f4 0x140af3940
// <lambda_9f0262da47774f2e71d5b5446812aba6>::operator()   inventoryuseruiinterface.h:263
namespace f4m_140af3950 {
extern "C" void* DAT_1458d4980;
extern "C" void* BGSInventoryInterface_GetObjectA(void* self);
extern "C" void InventoryUserUIUtils_ShouldPerformPartialUpdate(void* self, void* a, uint32_t b, uint32_t c);

extern "C" void lambda_9f0262da_op_call(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = *reinterpret_cast<uint8_t**>(p + 0x10);
    uint8_t* rdi = *reinterpret_cast<uint8_t**>(p + 0x8);
    void* obj = BGSInventoryInterface_GetObjectA(DAT_1458d4980);
    uint32_t r9 = *rbx;
    uint32_t r8 = *rdi;
    void* rdx = *reinterpret_cast<void**>(p);
    InventoryUserUIUtils_ShouldPerformPartialUpdate(obj, rdx, r8, r9);
}
}   // namespace f4m_140af3950

// @f4 0x140af39b0
// <lambda_670a1832acc6ac568eab64bde5e07ede>::operator()   inventoryuseruiinterface.h:269
namespace f4m_140af39c0 {
class TESBoundObject : public TESForm {};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    class Stack;

    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESBoundObject* pObject;   // 0x00
    Stack* pStackData;         // 0x08
};

namespace InventoryUserUIUtils
{
    // form types the two flags of the partial update refer to (ENUM_FORM_ID, ARMO and WEAP)
    const unsigned char FORM_TYPE_ARMOR = 0x1D;
    const unsigned char FORM_TYPE_WEAPON = 0x2B;

    bool IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack);

    inline unsigned int FindUpdatedObject(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arObjects,
        const TESBoundObject* apObject)
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < arObjects.size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (static_cast<const TESBoundObject* const*>(arObjects.data)[i] == apObject)
                uiIndex = i;
        }
        return uiIndex;
    }

    // Whether apObject is in the updated list. The game searches twice for an object the flags do not exclude and
    // only uses the second result. Defined here because it shares a unit with the filter below.
    bool ShouldPerformPartialUpdate(const TESBoundObject* apObject,
        const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdatedObjects, bool abWeapons, bool abArmor)
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        if (apObject && !(abWeapons && apObject->cFormType == FORM_TYPE_WEAPON) &&
            !(abArmor && apObject->cFormType == FORM_TYPE_ARMOR))
            uiIndex = FindUpdatedObject(arUpdatedObjects, apObject);   // Q14: overwritten below, as in the game
        uiIndex = FindUpdatedObject(arUpdatedObjects, apObject);
        return uiIndex != 0xFFFFFFFF;
    }
}

// The item filter of a partial inventory list update.
struct PartialUpdateFilter
{
    const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& rUpdatedObjects;   // 0x00
    const bool& rbWeapons;                                                           // 0x08
    const bool& rbArmor;                                                             // 0x10

    bool operator()(const BGSInventoryItem& arItem, unsigned int auiStackID) const;
};

// src: PC_PDB_2019 0x140af39c0
bool PartialUpdateFilter::operator()(const BGSInventoryItem& arItem, unsigned int auiStackID) const
{
    return InventoryUserUIUtils::ShouldPerformPartialUpdate(arItem.pObject, rUpdatedObjects, rbWeapons, rbArmor) &&
        arItem.pObject && arItem.pStackData &&
        InventoryUserUIUtils::IsValidItem(arItem, arItem.GetStackAt(auiStackID));
}
}   // namespace f4m_140af39c0

// @f4 0x140af3a50
// <lambda_5ea149ddf8d39bd48914b3fd37ccbf78>::operator()   tesobjectrefr.h:1042
namespace f4m_140af3a60 {
uint64_t BGSInventoryItem_IsEquipped(uint64_t, uint32_t);
uint64_t BGSInventoryItem_GetEquippedStackID(uint64_t);
uint64_t BSTArray_Add_3(uint64_t, uint64_t, uint32_t);

uint32_t lambda_5ea149dd_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint64_t*>(value151) = value181;
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value151 + 0x8);
        if (!(value281 == 0)) {
            *reinterpret_cast<uint32_t*>(value281 + 0x20) = (value221 < 1) ? 1 : value221;
        }
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value631);
        const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value671);
        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(value701);
        const uint8_t value791 = *reinterpret_cast<const uint8_t*>(value761 + 0x1a);
        const uint8_t value831 = *reinterpret_cast<const uint8_t*>(value731 + 0x1a);
        if (!(value831 != static_cast<uint8_t>(static_cast<uint32_t>(value791)))) {
            const uint64_t callResult941 = BGSInventoryItem_IsEquipped(value671, 0);
            if (!(static_cast<uint8_t>(callResult941) == 0)) {
                const uint64_t callResult1061 = BGSInventoryItem_GetEquippedStackID(value671);
                const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(value631 + 0x8);
                BSTArray_Add_3(value1111, value671, static_cast<uint32_t>(callResult1061));
            }
        }
    }
    return 1;
}
}   // namespace f4m_140af3a60

// @f4 0x140af3b10
// <lambda_3e9f394cf4aec276f66026980d8d2e9d>::operator()   tesobjectrefr.h:1072
namespace f4m_140af3b20 {
extern "C" bool BGSInventoryItem_IsEquipped(void* self, int mode);
extern "C" int BGSInventoryItem_GetEquippedStackID(void* self);
extern "C" void* BGSInventoryItem_GetStackAt(void* self, int index);
extern "C" void PipboyInventoryUtils_FillDamageTypeInfo(void* self, void* a, void* b);

extern "C" int lambda_3e9f394c_op_call(void* self, void* arg)
{
    if (BGSInventoryItem_IsEquipped(arg, 0)) {
        void* p = *reinterpret_cast<void**>(arg);
        void** obj = *reinterpret_cast<void***>(self);
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x1a) == 0x2b) {
            int idx = BGSInventoryItem_GetEquippedStackID(arg);
            void* r = BGSInventoryItem_GetStackAt(arg, idx);
            void* r8 = *reinterpret_cast<void**>(obj);
            PipboyInventoryUtils_FillDamageTypeInfo(arg, r, r8);
        }
    }
    return 1;
}
}   // namespace f4m_140af3b20

// @f4 0x140af3b80
// <lambda_356d70523bd788bc4c142c814f1304b7>::operator()   tesobjectrefr.h:1072
namespace f4m_140af3b90 {
extern "C" bool BGSInventoryItem_IsEquipped(void*, int);
extern "C" int lambda_18b00a79_op_call(void*, void*);
int lambda_356d7052_op_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped(arg2, 0)) {
        return lambda_18b00a79_op_call(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140af3b90

// @f4 0x140af3bf0
// <lambda_40107f52afd536fa6d73403476be5098>::operator()   aiprocess.h:1441
namespace f4m_140af3c00 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_40107f52_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140af3c00

// @f4 0x140af3f60
// <lambda_991ba1a3c25ac6997a3602c3df3670ca>::operator()   inventoryuseruiinterface.h:213
namespace f4m_140af3f70 {
struct Registry_140af3f70;
struct Target_140af3f70;

// A pair handed to the target: a kind (1) and a running count.
struct CountEntry_140af3f70
{
	int m_kind;   // 00
	int m_count;  // 04

	CountEntry_140af3f70(int a_kind, int a_count) : m_kind(a_kind), m_count(a_count) {}
};

extern Registry_140af3f70* DAT_1458d4980;
void* BGSInventoryInterface_GetObjectA(Registry_140af3f70* a_registry, void* a_item);
void BSTEventSource_Notify(Target_140af3f70* a_target, const CountEntry_140af3f70& a_entry);

// A visitor over items: a running count and the target that receives an entry for each item not yet registered.
struct CountingVisitor_140af3f70
{
	void* m_unk00;                // 00
	int* m_count;                 // 08
	Target_140af3f70* m_target;   // 10

	int lambda_991ba1a3_op_call(void* a_item, bool* a_notRegistered);
};

// Looks a_item up in the registry DAT_1458d4980 and reports whether it is missing; a missing item hands the target an
// entry of kind 1 with the current count, a registered one bumps the count. Always returns 1 (go on).
int CountingVisitor_140af3f70::lambda_991ba1a3_op_call(void* a_item, bool* a_notRegistered)
{
	*a_notRegistered = BGSInventoryInterface_GetObjectA(DAT_1458d4980, a_item) == 0;
	int*& count = m_count;
	if (*a_notRegistered) {
		BSTEventSource_Notify(m_target, CountEntry_140af3f70(1, *count));
	} else {
		++*count;
	}
	return 1;
}
}   // namespace f4m_140af3f70

// @f4 0x140af3ff0
// <lambda_af13aa084a8a191dc234f0e24017cf32>::operator()   inventoryuseruiinterface.h:213
namespace f4m_140af4000 {
struct TESBoundObject;
struct BSTEventSink;
class BGSInventoryInterface;

// A heap allocated engine array: a block, its capacity and the element count.
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// The predicate closure of a partial inventory update: the list of objects the
// update touches and the two flags its checks switch on.
struct UpdateInventoryPartialFunc
{
    const BSTArray<TESBoundObject const*>* arUpdateItemsA; // 0x00
    bool* shouldUpdateWeaponData;                          // 0x08
    bool* shouldUpdateArmorData;                           // 0x10
};

// State change event of the inventory user interface.
struct InvInterfaceStateChangeEvent
{
    enum EVENT_TYPE
    {
        ET_ENTRY_ADDED = 0x0,
        ET_ENTRY_REMOVED = 0x1,
    };
    EVENT_TYPE eType;         // 0x00
    unsigned int uiItemIndex; // 0x04
};

// Publisher of InvInterfaceStateChangeEvent, first base of the interface itself.
class BSTEventSource
{
public:
    BSSpinLock mLock;                             // 0x00
    BSTArray<BSTEventSink*> pSinksA;              // 0x08
    BSTArray<BSTEventSink*> pPendingRegistersA;   // 0x20
    BSTArray<BSTEventSink*> pPendingUnregistersA; // 0x38
    unsigned char cNotifying;                     // 0x50
};

// One walked entry of the removal pass.
struct InventoryUserUIInterfaceEntry
{
    const UpdateInventoryPartialFunc* arRemovalFunc; // 0x00
    unsigned int* puiRemovalIndex;                   // 0x08
    BSTEventSource* pEventSource;                    // 0x10
};

extern BGSInventoryInterface* DAT_1458d4980;

TESBoundObject* BGSInventoryInterface_GetObjectA(BGSInventoryInterface* apInterface, const unsigned int* puiHandle);
bool InventoryUserUIUtils_ShouldPerformPartialUpdate(const TESBoundObject* apObject,
                   const BSTArray<TESBoundObject const*>& arUpdateItems,
                   bool shouldUpdateWeaponData,
                   bool shouldUpdateArmorData);
void BSTEventSource_Notify(BSTEventSource* apSource, const InvInterfaceStateChangeEvent* apEvent);

// <lambda of InventoryUserUIInterface::RemoveEntries>::operator()
// src: PDB 1.10.155
// Drops one walked entry from the partial update: an object that keeps a partial
// update is only counted, one that is dropped publishes a removal event.
unsigned int lambda_af13aa08_op_call(const InventoryUserUIInterfaceEntry* iter,
                           const unsigned int* puiHandle,
                           bool* abPartialUpdate)
{
    const UpdateInventoryPartialFunc* arRemovalFunc = iter->arRemovalFunc;
    bool* shouldUpdateArmorData = arRemovalFunc->shouldUpdateArmorData;
    bool* shouldUpdateWeaponData = arRemovalFunc->shouldUpdateWeaponData;
    const TESBoundObject* apObject = BGSInventoryInterface_GetObjectA(DAT_1458d4980, puiHandle);
    bool bPartialUpdate = InventoryUserUIUtils_ShouldPerformPartialUpdate(apObject, *arRemovalFunc->arUpdateItemsA,
                                        *shouldUpdateWeaponData, *shouldUpdateArmorData);
    *abPartialUpdate = bPartialUpdate;
    if (bPartialUpdate)
    {
        unsigned int uiItemIndex = *iter->puiRemovalIndex;
        InvInterfaceStateChangeEvent event;
        event.eType = InvInterfaceStateChangeEvent::ET_ENTRY_REMOVED;
        event.uiItemIndex = uiItemIndex;
        BSTEventSource_Notify(iter->pEventSource, &event);
    }
    else
    {
        ++*iter->puiRemovalIndex;
    }
    return 1;
}
}   // namespace f4m_140af4000

// @f4 0x140af4950
// BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>::Add<BGSInventoryItem const *,unsigned int>   bstarray.inl:641
namespace f4m_140af4960 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray_140af4960 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_3(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray_140af4960::BSTArray_Add_3(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace f4m_140af4960

// @f4 0x140af4fe0
// BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>::ConstructItems<BSTTuple<float,TESForm *> const &>   bstarray.inl:1352
namespace f4m_140af4ff0 {
class TESForm;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};
typedef BSTTuple<float, TESForm*> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x140af4ff0
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_140af4ff0

// @f4 0x140af50d0
// Find<TESBoundObject const *,ArrayEqualFunctor<TESBoundObject const *,TESBoundObject const *>,BSTArrayHeapAllocator,TESBoundObject const *>   bstarrayalg.h:197
namespace f4m_140af50e0 {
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
}   // namespace f4m_140af50e0

// @f4 0x140af5120
// Find<TESBoundObject const *,BSTArrayHeapAllocator,TESBoundObject const *>   bstarrayalg.h:220
namespace f4m_140af5130 {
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
}   // namespace f4m_140af5130

// @f4 0x140af52b0
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::ForEach<<lambda_32713eb191d2ef392d863802364af9f1> >   bstarray.h:712
namespace f4m_140af5180 {
// src: PC_PDB_2019 0x140af5180

struct MagicItem;

struct EffectSetting {
    uint8_t pad00[0x70];
    uint32_t uiFlags;
    uint8_t pad74[0x5c];
    uint32_t uiArchetype;

    bool IsHideInUI() const {
        return (static_cast<uint8_t>(uiFlags >> 15) & 1) != 0;
    }
};

struct EffectItem {
    uint8_t pad00[0x10];
    EffectSetting* pEffectSetting;
};

extern void nsStatsMenuUtils_GetEffectDisplayInfo(MagicItem* apMagicItem, EffectItem* apEffect, float& arMagnitude, float& arDuration);

struct EffectSumFunctor {
    MagicItem** ppMagicItem;
    float* pfTotal;
};

class EffectItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    EffectItem** GetData() const {
        return static_cast<EffectItem**>(data);
    }

    uint32_t BSTArray_ForEach(const EffectSumFunctor& functor) const;
};

uint32_t EffectItemArray::BSTArray_ForEach(const EffectSumFunctor& functor) const {
    EffectItem** endIt = nullptr;
    EffectItem** it = nullptr;
    if (size != 0) {
        it = GetData();
    }
    if (size != 0) {
        endIt = GetData() + size;
    }

    for (; it != endIt; ++it) {
        EffectItem* pEffect = *it;
        EffectSetting* pSetting = pEffect->pEffectSetting;
        if (!pSetting->IsHideInUI() && pSetting->uiArchetype == 0x1fu) {
            float fMagnitude = 0.0f;
            float fDuration = 0.0f;
            nsStatsMenuUtils_GetEffectDisplayInfo(*functor.ppMagicItem, pEffect, fMagnitude, fDuration);
            *functor.pfTotal += fMagnitude * 0.01f;
        }
    }
    return 1;
}
}   // namespace f4m_140af5180

// @f4 0x140af5370
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_356d70523bd788bc4c142c814f1304b7> >   bstarray.h:712
namespace f4m_140af5240 {
class HeapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct HeapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A heap array of 0x10-byte items (block at +0, count at +0x10).
struct HeapItem10Array {
    HeapItem10* data;     // 00
    uint32_t capacity;    // 08
    uint32_t pad0C;       // 0C
    uint32_t size;        // 10
};

bool BGSInventoryItem_IsEquipped(HeapItem10* item, uint32_t unk);                // whether the item takes part
uint32_t lambda_18b00a79_op_call(HeapItem10Visitor* visitor, HeapItem10* item);  // visits one item; 1 continues the walk

// Visits the item when it takes part; an item that does not counts as 1.
inline uint32_t VisitIfActive_140af2c70(HeapItem10Visitor** visitor, HeapItem10* item)
{
    if (BGSInventoryItem_IsEquipped(item, 0)) {
        return lambda_18b00a79_op_call(*visitor, item);
    }
    return 1;
}

// src: reasoned name (one instance of a filtered walk template). Visits the taking-part items while the visitor
// answers 1 and returns the last answer (1 when nothing stopped it).
uint32_t BSTArray_ForEach_3(HeapItem10Array* array, HeapItem10Visitor** visitor)
{
    HeapItem10* it = array->size == 0 ? 0 : array->data;
    HeapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfActive_140af2c70(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140af5240

// @f4 0x140af5400
// BGSInventoryList::ForEach<<lambda_356d70523bd788bc4c142c814f1304b7> >   bgsinventorylist.h:151
namespace f4m_140af52d0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_3(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach_3(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140af52d0

// @f4 0x140af5450
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::ForEach<<lambda_396d5779768b168939f9b5466f11db34> >   bstarray.h:712
namespace f4m_140af5320 {
extern uint8_t DAT_142c496c8;

class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct OutHolder {
    PtrArray* arr;
};

int BSTArray_ForEach_4(PtrArray* src, OutHolder* dstHolder)
{
    for (void* item : *src) {
        PtrArray* dst = dstHolder->arr;
        uint32_t cap = dst->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(dst);
        uint32_t index = dst->AddUninitialized(functor, cap, 8);
        *(void**)&functor = &DAT_142c496c8;
        if (index != 0xffffffff) {
            void** slot = (void**)dst->data + index;
            if (slot) {
                *slot = item;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140af5320

// @f4 0x140af5510
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_3e9f394cf4aec276f66026980d8d2e9d> >   bstarray.h:712
namespace f4m_140af53e0 {
bool HasIndexedStackActivity(const void* item, unsigned int index);

struct ElementPair_140af53e0
{
    void* object;
    uint64_t unk08;
};

struct PairArray_140af53e0
{
    ElementPair_140af53e0* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct ObjectVtable_140af53e0
{
    uint8_t unk00[0x1a];
    uint8_t kind;
};

struct Object_140af53e0
{
    ObjectVtable_140af53e0* vtable;
};

int BGSInventoryItem_GetEquippedStackID(void* object);
void* BGSInventoryItem_GetStackAt(void* object, int value);
void PipboyInventoryUtils_FillDamageTypeInfo(void* object, void* arg1, void* arg2);

int BSTArray_ForEach_5(PairArray_140af53e0* array, void** context)
{
    ElementPair_140af53e0* end = 0;
    ElementPair_140af53e0* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (ElementPair_140af53e0* pair = begin; pair != end; ++pair)
    {
        if (HasIndexedStackActivity(pair, 0))
        {
            ObjectVtable_140af53e0* vtable = *(ObjectVtable_140af53e0**)pair;
            void* ctx = *context;
            if (vtable->kind == 0x2b)
            {
                int value = BGSInventoryItem_GetEquippedStackID(pair);
                void* result = BGSInventoryItem_GetStackAt(pair, value);
                void* arg2 = *(void**)ctx;
                PipboyInventoryUtils_FillDamageTypeInfo(pair, result, arg2);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140af53e0

// @f4 0x140af55b0
// BGSInventoryList::ForEach<<lambda_3e9f394cf4aec276f66026980d8d2e9d> >   bgsinventorylist.h:151
namespace f4m_140af5480 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_5(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_2(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach_5(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140af5480

// @f4 0x140af5600
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_446b67ed2d85c90a522e68b9d09ebc57> >   bstarray.h:712
namespace f4m_140af54d0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_446b67ed_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_6(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_446b67ed_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140af54d0

// @f4 0x140af5670
// BGSInventoryList::ForEach<<lambda_446b67ed2d85c90a522e68b9d09ebc57> >   bgsinventorylist.h:151
namespace f4m_140af5540 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_6(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_3(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach_6(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140af5540

// @f4 0x140af56c0
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::ForEach<<lambda_594ce6aba954cb9eba31a6962e9e6f7a> >   bstarray.h:712
namespace f4m_140af56d0 {
class WalkedElement;

// src: reasoned name. The visitor each element is handed to; it returns 1 to go on.
class ElementWalker_140af2430 {
public:
    uint32_t lambda_594ce6ab_op_call(WalkedElement* element);
};

// A BSTArray of element pointers.
struct WalkedElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each element to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_7(WalkedElementArray* array, ElementWalker_140af2430* walker)
{
    WalkedElement** it = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data);
    WalkedElement** end = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data) + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->lambda_594ce6ab_op_call(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140af56d0

// @f4 0x140af5730
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_a669295d278d6eeee5da87c65d816100> >   bstarray.h:712
namespace f4m_140af5740 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach_8(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140af5740

// @f4 0x140af57b0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_aca54ab589a798452c1dc4fdbea8c1f1> >   bstarray.h:712
namespace f4m_140af57c0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_aca54ab5_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_9(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_aca54ab5_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140af57c0

// @f4 0x140af5820
// BGSInventoryList::ForEach<<lambda_aca54ab589a798452c1dc4fdbea8c1f1> >   bgsinventorylist.h:151
namespace f4m_140af5830 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_9(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_4(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach_9(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140af5830

// @f4 0x140af5870
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::ForEach<<lambda_e5574e48b3df9778bede9027ac1024cf> >   bstarray.h:712
namespace f4m_140af5880 {
// addr: 0x140af5880
// src: public symbol name, PC_PDB_2019 0x140af5880
// BSTArray<EnchantmentItem*,BSTArrayHeapAllocator>::ForEach with the InventoryUserUIInterface lambda
// that visits every effect of every enchantment in the array.

enum ForEachResult_140af5880 {
    kStop_140af5880 = 0,
    kContinue_140af5880 = 1,
};

class EffectItem_140af5880;

// Element array: the heap allocator (data, capacity) followed by the element count.
template <class T>
struct ItemArray_140af5880 : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator_140af5880 {
        T* p;
        iterator_140af5880(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator_140af5880& operator++() { ++p; return *this; }
        bool operator!=(const iterator_140af5880& o) const { return p != o.p; }
    };
    iterator_140af5880 begin() const { return iterator_140af5880(size == 0 ? nullptr : static_cast<T*>(data)); }
    iterator_140af5880 end() const { return iterator_140af5880(size == 0 ? nullptr : static_cast<T*>(data) + size); }

    template <class Functor>
    ForEachResult_140af5880 ForEach(const Functor& functor) const {
        iterator_140af5880 it = begin();
        const iterator_140af5880 last = end();
        for (; it != last; ++it) {
            if (functor(*it) != kContinue_140af5880) {
                return kStop_140af5880;
            }
        }
        return kContinue_140af5880;
    }
};

// Captures of the per-effect lambda: three pointers held by value.
struct VisitEffect_140af5880 {
    void* pCapture00;
    void* pCapture08;
    void* pCapture10;
};

// per-effect lambda call operator
ForEachResult_140af5880 lambda_f530f1fc_op_call(const VisitEffect_140af5880* apThis, EffectItem_140af5880* apEffect);

// MagicItem fields before the effect list (0x00-0x97); this function reads none of them.
class EnchantmentItem_140af5880 {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    ItemArray_140af5880<EffectItem_140af5880*> listOfEffects;   // 0x98
};

struct VisitEffectFunctor_140af5880 {
    ForEachResult_140af5880 operator()(EffectItem_140af5880* apEffect) const { return lambda_f530f1fc_op_call(&Lambda, apEffect); }

    VisitEffect_140af5880 Lambda;
};

// Captures of the outer lambda, copied into the per-effect lambda for each enchantment.
struct ForEachEnchantmentEffect_140af5880 {
    ForEachResult_140af5880 operator()(EnchantmentItem_140af5880* apEnchantment) const {
        if (apEnchantment) {
            VisitEffectFunctor_140af5880 visitor = {{pCapture00, pCapture08, pCapture10}};
            apEnchantment->listOfEffects.ForEach(visitor);
        }
        return kContinue_140af5880;
    }

    void* pCapture00;
    void* pCapture08;
    void* pCapture10;
};

struct EnchantmentArray_140af5880 : ItemArray_140af5880<EnchantmentItem_140af5880*> {
    ForEachResult_140af5880 BSTArray_ForEach_10(const ForEachEnchantmentEffect_140af5880& functor) const;
};

ForEachResult_140af5880 EnchantmentArray_140af5880::BSTArray_ForEach_10(const ForEachEnchantmentEffect_140af5880& functor) const {
    for (iterator_140af5880 it = begin(), last = end(); it != last; ++it) {
        if (functor(*it) != kContinue_140af5880) {
            return kStop_140af5880;
        }
    }
    return kContinue_140af5880;
}
}   // namespace f4m_140af5880

// @f4 0x140af5960
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::ForEach<<lambda_f530f1fcf40b3d602433948da56ba533> >   bstarray.h:712
namespace f4m_140af5970 {
class WalkedElement;

// src: reasoned name. The visitor each element is handed to; it returns 1 to go on.
class ElementWalker_140af2a80 {
public:
    uint32_t lambda_f530f1fc_op_call(WalkedElement* element);
};

// A BSTArray of element pointers.
struct WalkedElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each element to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_11(WalkedElementArray* array, ElementWalker_140af2a80* walker)
{
    WalkedElement** it = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data);
    WalkedElement** end = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data) + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->lambda_f530f1fc_op_call(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140af5970

// @f4 0x140af59e0
// BGSEquipSlot::ForEachBaseSlot<<lambda_a62d061dbb2c6f1be78dd26b3d0c7a42>,<lambda_dcd76be2a372d1ee24ff1cace263f748> >   bgsequipslot.h:126
namespace f4m_140af59f0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140af59f0

// @f4 0x140af5ab0
// TESContainer::ForEachContainerObject<<lambda_5ea149ddf8d39bd48914b3fd37ccbf78> >   tescontainer.h:183
namespace f4m_140af5ac0 {
struct Typed_140af5ac0
{
    char pad00[0x1a];
    uint8_t kind;                   // 0x1a
};

struct Item_140af5ac0
{
    uint32_t id;                    // 0x00
    uint32_t pad04;
    Typed_140af5ac0* typed;         // 0x08
};

struct Limit_140af5ac0
{
    char pad00[0x20];
    uint32_t value;                 // 0x20
};

struct Cursor_140af5ac0
{
    Typed_140af5ac0* typed;         // 0x00
    Limit_140af5ac0* limit;         // 0x08
};

struct Sink_140af5ac0;

struct Context_140af5ac0
{
    Cursor_140af5ac0* cursor;       // 0x00
    struct Ref_140af5ac0
    {
        Typed_140af5ac0** typed;    // 0x00
        Sink_140af5ac0* sink;       // 0x08
    }* ref;                         // 0x08
};

bool HasIndexedStackActivity(const void* stack, uint32_t index);
int BGSInventoryItem_GetEquippedStackID(Cursor_140af5ac0* cursor);
void BSTArray_Add_3(Sink_140af5ac0* sink, Cursor_140af5ac0* cursor, int value);

struct Array_140af5ac0
{
    char pad00[8];
    Item_140af5ac0** data;          // 0x08
    uint32_t size;                  // 0x10

    int TESContainer_ForEachContainerObject(Context_140af5ac0* ctx);
};

int Array_140af5ac0::TESContainer_ForEachContainerObject(Context_140af5ac0* ctx)
{
    for (uint32_t i = 0; i < size; ++i)
    {
        Item_140af5ac0* item = data[i];
        if (!item)
            continue;
        uint32_t id = item->id;
        Cursor_140af5ac0* cursor = ctx->cursor;
        cursor->typed = item->typed;
        if (cursor->limit)
            cursor->limit->value = id < 1 ? 1 : id;
        Context_140af5ac0::Ref_140af5ac0* ref = ctx->ref;
        Cursor_140af5ac0* c = ctx->cursor;
        if (c->typed->kind == (*ref->typed)->kind && HasIndexedStackActivity(c, 0))
            BSTArray_Add_3(ref->sink, c, BGSInventoryItem_GetEquippedStackID(c));
    }
    return 1;
}
}   // namespace f4m_140af5ac0

// @f4 0x140af5b80
// TESContainer::ForEachContainerObject<<lambda_7438e4e3507dac9bf14635646f94bdac> >   tescontainer.h:183
namespace f4m_140af5b90 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_446b67ed_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_446b67ed_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_2(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140af5b90

// @f4 0x140af5c10
// TESContainer::ForEachContainerObject<<lambda_8a561355a120bab7bc144627c8509c61> >   tescontainer.h:183
namespace f4m_140af5c20 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_aca54ab5_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_aca54ab5_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_3(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140af5c20

// @f4 0x140af5ce0
// TESEnchantableForm::ForEachEnchantingOnForm<<lambda_e5574e48b3df9778bede9027ac1024cf> >   tesenchantableform.h:84
namespace f4m_140af5cf0 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* ExtraDataList_GetInstanceData(Owner* owner);
void* ExtraDataList_GetEnchantment(Owner* owner);
void BSTArray_ForEach_10(void* target, Output* output);
void lambda_e5574e48_op_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = ExtraDataList_GetInstanceData(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                BSTArray_ForEach_10(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = ExtraDataList_GetEnchantment(owner);
        }
        lambda_e5574e48_op_call(output, value);
    }
}
}   // namespace f4m_140af5cf0

// @f4 0x140af5d90
// InventoryUserUIInterface::ForEachEntry<<lambda_6a92c18103d5113bfe8f316eec411983> >   inventoryuseruiinterface.h:199
namespace f4m_140af5da0 {
extern "C" int32_t lambda_6a92c181_op_call(void* context, void* element);

struct ListElement { uint8_t m_auData[0x20]; };
struct ListOwner
{
    uint8_t m_auGap00[0x60];
    ListElement* m_pData;  // 0x60
    uint8_t m_auGap68[8];
    uint32_t m_uCount;     // 0x70
    uint32_t m_uPad74;     // 0x74
    uint8_t m_uField78;    // 0x78
};

struct Range
{
    ListElement* m_pBegin;  // 0x00
    ListElement* m_pEnd;    // 0x08
};

static inline Range MakeRange(ListOwner* self)
{
    Range range;
    range.m_pEnd = NULL;
    range.m_pBegin = NULL;

    uint32_t count = self->m_uCount;
    if (count)
    {
        range.m_pBegin = self->m_pData;
        range.m_pEnd = range.m_pBegin + count;
    }
    return range;
}

void InventoryUserUIInterface_ForEachEntry(ListOwner* self, void* context)
{
    Range range = MakeRange(self);

    for (ListElement* it = range.m_pBegin; it != range.m_pEnd; ++it)
    {
        if (self->m_uField78)
            return;

        if (lambda_6a92c181_op_call(context, it) == 0)
            return;
    }
}
}   // namespace f4m_140af5da0

// @f4 0x140af5e00
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_1a0c866885ee537ee39dbddb16d07643> >   inventoryuseruiinterface.h:95
namespace f4m_140af5e10 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* DAT_1458d4980;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_3(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        BGSInventoryItem_ForEachStack_3(handler, &pack);
    }
}
}   // namespace f4m_140af5e10

// @f4 0x140af5e70
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_900fde0cc5742759c7713f54527038c2> >   inventoryuseruiinterface.h:95
namespace f4m_140af5e80 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* DAT_1458d4980;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_4(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_2(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        BGSInventoryItem_ForEachStack_4(handler, &pack);
    }
}
}   // namespace f4m_140af5e80

// @f4 0x140af5ee0
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_b2a4f8bf62ad04459a1fd73e332c0ad6> >   inventoryuseruiinterface.h:95
namespace f4m_140af5ef0 {
// src: PC_PDB_2019 0x140af5ef0
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_b2a4f8bf62ad04459a1fd73e332c0ad6> >

struct BGSInventoryItem;

// src: PDB 1.10.155 (InventoryInterface::Handle)
struct InventoryInterfaceHandle {
	unsigned int uiID; // +0x00
};

// src: PDB 1.10.155
class InventoryUserUIInterfaceEntry {
public:
	InventoryInterfaceHandle hInvHandle; // +0x00
	unsigned short usStackIndexA[4];     // +0x08
};

// src: PDB 1.10.155 (capture object of the stack visitor)
struct EntryStackSearch {
	InventoryUserUIInterfaceEntry* entry; // +0x00
	unsigned int* uiourStackID;           // +0x08
	unsigned int* uiitemStackID;          // +0x10
	const void* arFunctor;                // +0x18
};

// src: PDB 1.10.155 (BGSInventoryInterface* pinstanceS)
extern void* DAT_1458d4980;

BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(void* inventory, unsigned int* uiID);
__int64 BGSInventoryItem_ForEachStack_2(BGSInventoryItem* item, EntryStackSearch* arFunctor);

void InventoryUserUIInterfaceEntry_ForEachEntryStack_3(InventoryUserUIInterfaceEntry* self, const void* arFunctor)
{
	BGSInventoryItem* item = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, &self->hInvHandle.uiID);
	if (item) {
		EntryStackSearch search;
		unsigned int uiourStackID = 0;
		unsigned int uiitemStackID = 0;

		search.entry = self;
		search.uiourStackID = &uiourStackID;
		search.arFunctor = arFunctor;
		search.uiitemStackID = &uiitemStackID;
		BGSInventoryItem_ForEachStack_2(item, &search);
	}
}
}   // namespace f4m_140af5ef0

// @f4 0x140af5f50
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_c799cdb4736483837578eaadfd568c05> >   inventoryuseruiinterface.h:95
namespace f4m_140af5f60 {
// src: reasoned 0x140af5f60
struct BGSInventoryItem_x { char pad[8]; struct Stack_x* pStack; };
struct Stack_x { char pad[0x10]; Stack_x* pNext; char pad2[8]; unsigned int count; };
class BGSInventoryItem { public: char pad[8]; Stack_x* pStack; };
class BGSInventoryInterface { public: const BGSInventoryItem* RequestInventoryItem(const unsigned int& h) const; };
extern BGSInventoryInterface* DAT_1458d4980;
struct Entry_x {
    unsigned int handle;
    unsigned int pad;
    unsigned int cap;
    unsigned int pad2;
    union { unsigned short inl[4]; unsigned short* heap; } data;
    unsigned int size;
};
struct Lambda_x { int* total; };
void InventoryUserUIInterfaceEntry_ForEachEntryStack_4(Entry_x* self, const Lambda_x& f) {
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(self->handle);
    if (!item) return;
    Stack_x* s = item->pStack;
    unsigned int idx = 0, n = 0;
    while (s) {
        int cont = 1;
        unsigned short* arr = (self->cap & 0x80000000) ? self->data.inl : self->data.heap;
        if (arr[idx] == n) {
            *f.total += s->count;
            ++idx;
            if (idx == self->size) cont = 0;
        }
        s = s->pNext;
        ++n;
        if (cont == 1) continue;
        return;
    }
}
}   // namespace f4m_140af5f60

// @f4 0x140af5fe0
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_e5254c7ab14b52a2beb96817a90c01e6> >   inventoryuseruiinterface.h:95
namespace f4m_140af5ff0 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* DAT_1458d4980;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_5(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        BGSInventoryItem_ForEachStack(handler, &pack);
    }
}
}   // namespace f4m_140af5ff0

// @f4 0x140af6050
// TESObjectREFR::ForEachEquippedItem<<lambda_18b00a7945d756d9d6de1b8650fa0bd2> >   tesobjectrefr.h:1068
namespace f4m_140af6060 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140af6060 {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock140af6060* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock140af6060* lock) throw();

struct ReadLockGuard140af6060 {
    EntryLock140af6060* lock;
    ReadLockGuard140af6060(EntryLock140af6060* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140af6060()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140af6060 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140af6060 {
    uint8_t unk00[0x58];
    Entry140af6060* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140af6060 lock;

    inline Entry140af6060* Begin() { return !count ? 0 : entries; }
    inline Entry140af6060* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140af6060 {
    uint8_t unk00[0xf8];
    EntryList140af6060* list;
};

struct EntryVisitor140af6060;

bool BGSInventoryItem_IsEquipped(Entry140af6060* entry, void* filter) throw();
uint32_t lambda_18b00a79_op_call(EntryVisitor140af6060* visitor, Entry140af6060* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140af6060(EntryOwner140af6060* owner, EntryVisitor140af6060* visitor)
{
    EntryList140af6060* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140af6060 guard(&list->lock);
    struct { Entry140af6060* p; } it;
    it.p = list->Begin();
    Entry140af6060* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped(it.p, 0)) {
            if (lambda_18b00a79_op_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140af6060

// @f4 0x140af6370
// BGSTypedFormValuePair::ForEachPair<<lambda_8372f29ca2c26be5e430d792e831a464> >   tesform.h:1571
namespace f4m_140af6380 {
extern "C" int lambda_8372f29c_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_8372f29c_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140af6380

// @f4 0x140af63e0
// BGSTypedFormValuePair::ForEachPair<<lambda_ca715b8d395000e1395b1d1b234a6c57> >   tesform.h:1571
namespace f4m_140af63f0 {
extern "C" int lambda_ca715b8d_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_2(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_ca715b8d_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140af63f0

// @f4 0x140af66c0
// BGSInventoryItem::ForEachStack<<lambda_5aacbcfe671f43b7366c5224e01d7d55> >   bgsinventoryitem.h:265
namespace f4m_140af66d0 {
struct Text_140af66d0
{
    char pad00[8];
    uint32_t flags;             // 0x08
    uint32_t pad0c;
    union { uint16_t inlineData[4]; uint16_t* heapData; };   // 0x10
    uint32_t length;            // 0x18
    uint32_t length18() const { return length; }
    const uint16_t* data() const { return (flags & 0x80000000) ? inlineData : heapData; }
};

struct Info_140af66d0
{
    void* first;
    uint8_t* second;
};

struct Cursor_140af66d0
{
    Text_140af66d0* text;       // 0x00
    uint32_t* index;                 // 0x08
    uint32_t* target;                // 0x10
    Info_140af66d0* info;       // 0x18
};

struct Node_140af66d0
{
    char pad00[0x10];
    Node_140af66d0* next;       // 0x10
};

extern void* DAT_1458d4980;
void BGSInventoryInterface_SetQuickkeyIndex(void* manager, void* a, uint32_t ch, unsigned b);

struct List_140af66d0
{
    char pad00[8];
    Node_140af66d0* head;       // 0x08
    int BGSInventoryItem_ForEachStack_2(Cursor_140af66d0* cursor);
};

int List_140af66d0::BGSInventoryItem_ForEachStack_2(Cursor_140af66d0* cursor)
{
    int result = 1;
    Node_140af66d0* node = head;
    do
    {
        if (!node)
            break;
        result = 1;
        const uint16_t* chars = cursor->text->data();
        uint32_t target = *cursor->target;
        if (chars[*cursor->index] == target)
        {
            BGSInventoryInterface_SetQuickkeyIndex(DAT_1458d4980, cursor->info->first, target, *cursor->info->second);
            ++*cursor->index;
            result = 1;
            if (*cursor->index == cursor->text->length)
                result = 0;
        }
        ++*cursor->target;
        node = node->next;
    } while (result == 1);
    return result;
}
}   // namespace f4m_140af66d0

// @f4 0x140af6780
// BGSInventoryItem::ForEachStack<<lambda_8e1ca40c6e0078f22d0c06192d86b04d> >   bgsinventoryitem.h:265
namespace f4m_140af6790 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 lambda_e5254c7a_op_call(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 BGSInventoryItem_ForEachStack(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = lambda_e5254c7a_op_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140af6790

// @f4 0x140af6830
// BGSInventoryItem::ForEachStack<<lambda_9f88af28e37470d0181427092c72eb11> >   bgsinventoryitem.h:265
namespace f4m_140af6840 {
struct TESObjectREFR_140af6840;
struct ExtraDataList_140af6840;
struct NiPointerREFR_140af6840
{
    TESObjectREFR_140af6840* m_pObject;
};

// InventoryUserUIUtils::FindDroppedItemReference
extern "C" bool InventoryUserUIUtils_FindDroppedItemReference(TESObjectREFR_140af6840& arRef, const ExtraDataList_140af6840& arExtra, NiPointerREFR_140af6840& arResult);

enum ForEachResult_140af6840
{
    kStop_140af6840 = 0,
    kContinue_140af6840 = 1
};

struct Stack_140af6840
{
    char pad00[0x10];
    Stack_140af6840* spNextStack;    // +0x10
    ExtraDataList_140af6840* spExtra;          // +0x18
};

struct SmallArrayUInt16_140af6840
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        uint16_t InternalA[4];
        uint16_t* pExternal;
    } Buffer;
    uint32_t size;
};

struct Entry_140af6840
{
    char pad00[8];
    SmallArrayUInt16_140af6840 usStackIndexA;
};

struct DropCapture_140af6840
{
    TESObjectREFR_140af6840& rRef;
    NiPointerREFR_140af6840& rResult;
};

// captures of the dropped item stack lambda, all by reference
struct Lambda_140af6840
{
    const Entry_140af6840& entry;
    uint32_t& uiourStackID;
    uint32_t& uiitemStackID;
    const DropCapture_140af6840& drop;
};

struct BGSInventoryItem_140af6840
{
    void* pObject;
    Stack_140af6840* spStackData;
};

// addr: 0x140af6840
// src: public symbol name, PC_PDB_2019 0x140af6840
// BGSInventoryItem::ForEachStack with the dropped item stack lambda
ForEachResult_140af6840 BGSInventoryItem_ForEachStack_3(const BGSInventoryItem_140af6840* apItem, const Lambda_140af6840& arFunctor)
{
    ForEachResult_140af6840 result = kContinue_140af6840;
    Stack_140af6840* s = apItem->spStackData;
    do
    {
        if (!s)
            break;
        ForEachResult_140af6840 res = kContinue_140af6840;
        const SmallArrayUInt16_140af6840& indices = arFunctor.entry.usStackIndexA;
        const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
        if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID)
        {
            res = InventoryUserUIUtils_FindDroppedItemReference(arFunctor.drop.rRef, *s->spExtra, arFunctor.drop.rResult) ? kStop_140af6840 : kContinue_140af6840;
            ++arFunctor.uiourStackID;
            if (res == kContinue_140af6840 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
                res = kStop_140af6840;
        }
        ++arFunctor.uiitemStackID;
        result = res;
        s = s->spNextStack;
    } while (result == kContinue_140af6840);
    return result;
}
}   // namespace f4m_140af6840

// @f4 0x140af6c70
// BGSInventoryItem::ForEachStack<<lambda_fcae2324951200d0b9216d86c9ee2d6b> >   bgsinventoryitem.h:265
namespace f4m_140af6c80 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 lambda_900fde0c_op_call(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 BGSInventoryItem_ForEachStack_4(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = lambda_900fde0c_op_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140af6c80

// @f4 0x140af6d40
// InventoryUserUIInterface::RemoveEntries<<lambda_8db1d321b4ace28a8ccff4537d0d98a0> >   inventoryuseruiinterface.h:210
namespace f4m_140af6d50 {
struct TESObjectREFR;

// src: PDB 1.10.155
struct InvInterfaceStateChangeEvent {
    uint32_t type;
    uint32_t value;
};

// src: PDB 1.10.155
struct InventoryUserUIInterfaceEntry {
    uint8_t data[0x20];
};

// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        return size == 0 ? nullptr : (T*)data;
    }

    T* end() const
    {
        return size == 0 ? nullptr : (T*)data + size;
    }
};

extern "C" unsigned __int64 DAT_1458d4980;

extern "C" {
void* BGSInventoryInterface_GetObjectA(void* self, const void* handle);
void BSTEventSource_Notify(void* self, const InvInterfaceStateChangeEvent* event);
void BSTArray_Remove(void* self, uint32_t index, uint32_t count);
}

// src: PDB 1.10.155
struct RemovalFunctor {
    bool operator()(const void* handle) const
    {
        return BGSInventoryInterface_GetObjectA((void*)DAT_1458d4980, handle) == nullptr;
    }
};

// src: PDB 1.10.155
struct InventoryUserUIInterface {
    uint8_t pad58[0x58];
    void* hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;

    void RemoveEntries(const RemovalFunctor& arRemovalFunc);
};

// src: PC_PDB_2019 0x140af6d50
void InventoryUserUIInterface::RemoveEntries(const RemovalFunctor& arRemovalFunc)
{
    int flag = 0;
    uint32_t removedCount = 0;
    InvInterfaceStateChangeEvent event;
    event.type = 0;
    bool cond;
    const RemovalFunctor* funcPtr = &arRemovalFunc;

    InventoryUserUIInterfaceEntry* current = this->StackedEntriesA.begin();
    for (;;)
    {
        flag |= 1;
        InventoryUserUIInterfaceEntry* end = this->StackedEntriesA.end();
        cond = current != end;
        if ((flag & 1) != 0) {
            flag &= ~1;
        }
        if (!cond) {
            break;
        }

        bool* pCond = &cond;
        *pCond = (*funcPtr)(current);
        if (cond)
        {
            event.type = 1;
            event.value = removedCount;
            BSTEventSource_Notify(this, &event);

            uint32_t index = (uint32_t)(((char*)current - (char*)this->StackedEntriesA.data) >> 5);
            BSTArray_Remove(&this->StackedEntriesA, index, 1);
            if (this->StackedEntriesA.size == 0) {
                current = nullptr;
            } else {
                current = (InventoryUserUIInterfaceEntry*)this->StackedEntriesA.data + index;
            }
        }
        else
        {
            ++removedCount;
            ++current;
        }
    }
}
}   // namespace f4m_140af6d50

// @f4 0x140af6e20
// InventoryUserUIInterface::RemoveEntries<<lambda_9f0262da47774f2e71d5b5446812aba6> >   inventoryuseruiinterface.h:210
namespace f4m_140af6e30 {
// src: reasoned name. An object with a list at +0x60.
struct ListOwner60 {
    char unk00[0x60];
    char list[8];  // 60
};

// src: reasoned name. What the walk is given: the subject, where to count and the owner.
struct CountContext {
    void* subject;       // 00
    uint32_t* count;     // 08
    ListOwner60* owner;  // 10
};

void BSTArray_ConditionalRemove(void* list, CountContext* context, uint32_t start);  // the walk

// src: reasoned name. Walks the owner's list for the subject, counting into a local.
void InventoryUserUIInterface_RemoveEntries(ListOwner60* owner, void* subject)
{
    uint32_t count = 0;
    CountContext context = {subject, &count, owner};
    BSTArray_ConditionalRemove(owner->list, &context, 0);
}
}   // namespace f4m_140af6e30

// @f4 0x140af6e60
// InventoryUserUIInterface::UpdateInventory_Full<<lambda_e104b686c95ec0310a24d1706b4a9499>,InventoryUserUIUtils::ItemSorter>   inventoryuseruiinterface.h:179
namespace f4m_140af6e70 {
extern "C" void BSTArray_Clear(void* self, uint8_t flag);
extern "C" void InventoryUserUIInterface_AddEntries(void* self, void* a, void* b);

extern "C" void InventoryUserUIInterface_UpdateInventory_Full(void* self, void* a, void* b)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTArray_Clear(p + 0x60, 1);
    InventoryUserUIInterface_AddEntries(self, a, b);
    p[0x78] = 0;
}
}   // namespace f4m_140af6e70

// @f4 0x140af6eb0
// InventoryUserUIInterface::UpdateInventory_Partial<<lambda_058923059cdd0d3df3877a59c09c4b7b>,InventoryUserUIUtils::ItemSorter>   inventoryuseruiinterface.h:235
namespace f4m_140af6ec0 {
// InventoryUserUIInterface::UpdateInventory_Partial<<lambda_0589...>,InventoryUserUIUtils::ItemSorter> (src: PC_PDB_2019 0x140af6ec0)
class TESForm
{
public:
    char pad[0x1a];
    unsigned char formType;   // +0x1a
};

template <class T> class FormArray_140af6ec0
{
public:
    T* begin() const { return size == 0 ? NULL : data; }
    T* end() const { return size == 0 ? NULL : data + size; }
    T* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

namespace InventoryUserUIUtils { class ItemSorter { public: char data[0xa0]; }; }

struct Caller_140af6ec0 { char data[8]; };

struct RemoveLambda_140af6ec0 { };

struct FormFlags_140af6ec0
{
    const FormArray_140af6ec0<TESForm*>* pForms;
    bool* pbWeapon;
    bool* pbArmor;
};

class InventoryUserUIInterface;

struct ConditionalRemoveLambda_140af6ec0
{
    ConditionalRemoveLambda_140af6ec0(FormFlags_140af6ec0& arFlags, int& arCount, InventoryUserUIInterface* apThis) : pFlags(&arFlags), piCount(&arCount), pThis(apThis) {}
    FormFlags_140af6ec0* pFlags;
    int* piCount;
    InventoryUserUIInterface* pThis;
};

struct AddLambda_140af6ec0
{
    AddLambda_140af6ec0(const FormArray_140af6ec0<TESForm*>& arForms, bool& arWeapon, bool& arArmor, Caller_140af6ec0& arCaller) : pForms(&arForms), pbWeapon(&arWeapon), pbArmor(&arArmor), pCaller(&arCaller) {}
    const FormArray_140af6ec0<TESForm*>* pForms;
    bool* pbWeapon;
    bool* pbArmor;
    Caller_140af6ec0* pCaller;
};

class EntryArray_140af6ec0
{
public:
    // BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::ConditionalRemove<lambda>
    void BSTArray_ConditionalRemove(const ConditionalRemoveLambda_140af6ec0& arFunc, unsigned int auiStart);
    char data[0x18];
};

class InventoryUserUIInterface
{
public:
    void InventoryUserUIInterface_UpdateInventory_Partial(const FormArray_140af6ec0<TESForm*>& arForms, Caller_140af6ec0& arCaller, InventoryUserUIUtils::ItemSorter& arSorter);
    void InventoryUserUIInterface_RemoveEntries_2(const RemoveLambda_140af6ec0& arFunc); // RemoveEntries<lambda>
    void InventoryUserUIInterface_AddEntries_2(const AddLambda_140af6ec0& arFunc, InventoryUserUIUtils::ItemSorter& arSorter); // AddEntries<lambda,ItemSorter>
    char pad00[0x60];
    EntryArray_140af6ec0 kEntries;   // +0x60
    bool bDirty;                     // +0x78
};

void InventoryUserUIInterface::InventoryUserUIInterface_UpdateInventory_Partial(const FormArray_140af6ec0<TESForm*>& arForms, Caller_140af6ec0& arCaller, InventoryUserUIUtils::ItemSorter& arSorter)
{
    bool shouldUpdateWeaponData = false;
    bool shouldUpdateArmorData = false;
    for (TESForm* const* it = arForms.begin(), * const* last = arForms.end(); it != last; ++it)
    {
        if (*it)
        {
            shouldUpdateWeaponData = shouldUpdateWeaponData || (*it)->formType == 0x2b || (*it)->formType == 0x1d;
            shouldUpdateArmorData = shouldUpdateArmorData || (*it)->formType == 0x1d;
        }
    }
    InventoryUserUIInterface_RemoveEntries_2(RemoveLambda_140af6ec0());
    {
        FormFlags_140af6ec0 kFlags = { &arForms, &shouldUpdateWeaponData, &shouldUpdateArmorData };
        int iCount = 0;
        kEntries.BSTArray_ConditionalRemove(ConditionalRemoveLambda_140af6ec0(kFlags, iCount, this), 0);
    }
    InventoryUserUIInterface_AddEntries_2(AddLambda_140af6ec0(arForms, shouldUpdateWeaponData, shouldUpdateArmorData, arCaller), arSorter);
    bDirty = false;
}
}   // namespace f4m_140af6ec0

// @f4 0x140af6fe0
// BSScrapArray<BSTTuple<unsigned int,float> >::BSScrapArray<BSTTuple<unsigned int,float> >   bsscraparray.inl:23
namespace f4m_140af6ff0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af6ff0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af6ff0* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls140af6ff0* Cls140af6ff0::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140af6ff0

// @f4 0x140af7010
// BSScrapArray<BSTTuple<BGSInventoryItem const *,unsigned int> >::BSScrapArray<BSTTuple<BGSInventoryItem const *,unsigned int> >   bsscraparray.inl:23
namespace f4m_140af7020 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af7020 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af7020* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls140af7020* Cls140af7020::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140af7020

// @f4 0x140af7040
// BSScrapArray<BSStringT<char,-1,DynamicMemoryManagementPol> >::BSScrapArray<BSStringT<char,-1,DynamicMemoryManagementPol> >   bsscraparray.inl:23
namespace f4m_140af7050 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af7050 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af7050* BSScrapArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls140af7050* Cls140af7050::BSScrapArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140af7050

// @f4 0x140af7070
// BSTArray<BSTTuple<unsigned int,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<unsigned int,float>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140af7080 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af7080 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af7080* BSTArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls140af7080* Cls140af7080::BSTArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140af7080

// @f4 0x140af70a0
// BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_140af70b0 {
class TESForm;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140af70b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140af70b0Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTTuple<float, TESForm*>.  src: PC_PDB_2019 (class name)
struct Unknown140af70b0Tuple {
    Unknown140af70b0Tuple(const Unknown140af70b0Tuple& other) : first(other.first), second(other.second) {}

    float first;
    TESForm* second;
};

// A BSTArray<BSTTuple<float, TESForm*> >.  src: PC_PDB_2019 0x140af70b0
class Unknown140af70b0Array {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown140af70b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(Unknown140af70b0Tuple));
    }

    const Unknown140af70b0Tuple* begin() const
    {
        const Unknown140af70b0Tuple* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown140af70b0Tuple*>(allocator.data);
        }
        return first;
    }
    const Unknown140af70b0Tuple* end() const
    {
        const Unknown140af70b0Tuple* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown140af70b0Tuple*>(allocator.data) + base.size;
        }
        return last;
    }

    void Add(const Unknown140af70b0Tuple& item)
    {
        Unknown140af70b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140af70b0Tuple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140af70b0Tuple*>(allocator.data) + index) Unknown140af70b0Tuple(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x140af70b0
    Unknown140af70b0Array* BSTArray_ctor_2(const Unknown140af70b0Array& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown140af70b0Array* Unknown140af70b0Array::BSTArray_ctor_2(const Unknown140af70b0Array& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    const Unknown140af70b0Tuple* item = aCopy.begin();
    const Unknown140af70b0Tuple* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_140af70b0

// @f4 0x140af7190
// BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140af71a0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140af71a0

// @f4 0x140af71b0
// BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140af71c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af71c0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af71c0* BSTArray_ctor_4();
};

extern void BSTArrayBase_ctor(void*);

Cls140af71c0* Cls140af71c0::BSTArray_ctor_4()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140af71c0

// @f4 0x140af71e0
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140af71f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af71f0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af71f0* BSTArray_ctor_5();
};

extern void BSTArrayBase_ctor(void*);

Cls140af71f0* Cls140af71f0::BSTArray_ctor_5()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140af71f0

// @f4 0x140af7310
// Scaleform::Ptr<Scaleform::GFx::Movie>::Ptr<Scaleform::GFx::Movie>   sf_refcount.h:397
namespace f4m_140af7320 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_140af7320

// @f4 0x140af7350
// BGSInventoryInterface::EquippedItemData::EquippedItemData   bgsinventoryinterface.h:158
namespace f4m_140af7360 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned short u18;
};

void BGSObjectInstance_ctor(Object*, unsigned int, unsigned int);

Object* BGSInventoryInterface_EquippedItemData_ctor(Object* apThis)
{
	BGSObjectInstance_ctor(apThis, 0, 0);
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140af7360

// @f4 0x140af7380
// InventoryUserUIUtils::ItemChangeComparator::ItemChangeComparator
namespace f4m_140af7390 {
struct ValueBlock;

// Copies the first part (to +0x18).
void BSTArray_ctor_2(ValueBlock* a_this, const ValueBlock* a_other);

// A first part copied by BSTArray_ctor_2, then thirty-two 4-byte values.
struct ValueBlock
{
	uint64_t unk00;      // 00
	uint64_t unk08;      // 08
	uint64_t unk10;      // 10
	uint32_t m_value18;  // 18
	uint32_t m_value1C;  // 1C
	uint32_t m_value20;  // 20
	uint32_t m_value24;  // 24
	uint32_t m_value28;  // 28
	uint32_t m_value2C;  // 2C
	uint32_t m_value30;  // 30
	uint32_t m_value34;  // 34
	uint32_t m_value38;  // 38
	uint32_t m_value3C;  // 3C
	uint32_t m_value40;  // 40
	uint32_t m_value44;  // 44
	uint32_t m_value48;  // 48
	uint32_t m_value4C;  // 4C
	uint32_t m_value50;  // 50
	uint32_t m_value54;  // 54
	uint32_t m_value58;  // 58
	uint32_t m_value5C;  // 5C
	uint32_t m_value60;  // 60
	uint32_t m_value64;  // 64
	uint32_t m_value68;  // 68
	uint32_t m_value6C;  // 6C
	uint32_t m_value70;  // 70
	uint32_t m_value74;  // 74
	uint32_t m_value78;  // 78
	uint32_t m_value7C;  // 7C
	uint32_t m_value80;  // 80
	uint32_t m_value84;  // 84
	uint32_t m_value88;  // 88
	uint32_t m_value8C;  // 8C
	uint32_t m_value90;  // 90
	uint32_t m_value94;  // 94

	ValueBlock* InventoryUserUIUtils_ItemChangeComparator_ctor_2(const ValueBlock* a_other);
};

// Copy assignment written out: the first part, then each value; returns this.
ValueBlock* ValueBlock::InventoryUserUIUtils_ItemChangeComparator_ctor_2(const ValueBlock* a_other)
{
	BSTArray_ctor_2(this, a_other);
	m_value18 = a_other->m_value18;
	m_value1C = a_other->m_value1C;
	m_value20 = a_other->m_value20;
	m_value24 = a_other->m_value24;
	m_value28 = a_other->m_value28;
	m_value2C = a_other->m_value2C;
	m_value30 = a_other->m_value30;
	m_value34 = a_other->m_value34;
	m_value38 = a_other->m_value38;
	m_value3C = a_other->m_value3C;
	m_value40 = a_other->m_value40;
	m_value44 = a_other->m_value44;
	m_value48 = a_other->m_value48;
	m_value4C = a_other->m_value4C;
	m_value50 = a_other->m_value50;
	m_value54 = a_other->m_value54;
	m_value58 = a_other->m_value58;
	m_value5C = a_other->m_value5C;
	m_value60 = a_other->m_value60;
	m_value64 = a_other->m_value64;
	m_value68 = a_other->m_value68;
	m_value6C = a_other->m_value6C;
	m_value70 = a_other->m_value70;
	m_value74 = a_other->m_value74;
	m_value78 = a_other->m_value78;
	m_value7C = a_other->m_value7C;
	m_value80 = a_other->m_value80;
	m_value84 = a_other->m_value84;
	m_value88 = a_other->m_value88;
	m_value8C = a_other->m_value8C;
	m_value90 = a_other->m_value90;
	m_value94 = a_other->m_value94;
	return this;
}
}   // namespace f4m_140af7390

// @f4 0x140af7490
// `anonymous namespace'::MainStatusHandler::MainStatusHandler   inventoryuseruiinterface.cpp:113
namespace f4m_140af74a0 {
extern void* DAT_142d1a368[];
void MainStatus_RegisterForStageEvents(void* apThis);

void** MainStatusHandler_ctor(void** apThis)
{
	*apThis = DAT_142d1a368;
	MainStatus_RegisterForStageEvents(apThis);
	return apThis;
}
}   // namespace f4m_140af74a0

// @f4 0x140af74c0
// BSScrapArray<BSTTuple<unsigned int,float> >::~BSScrapArray<BSTTuple<unsigned int,float> >
namespace f4m_140af74d0 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<uint,float>, BSScrapArrayAllocator>
struct BSTTupleUintFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleUintFloatArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140af74d0

// @f4 0x140af74f0
// BSScrapArray<BSTTuple<BGSInventoryItem const *,unsigned int> >::~BSScrapArray<BSTTuple<BGSInventoryItem const *,unsigned int> >
namespace f4m_140af7500 {
struct BSTTupleBGSInventoryItemUint;  // BSTTuple<BGSInventoryItem*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSInventoryItem*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSInventoryItemUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSInventoryItemUintArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140af7500

// @f4 0x140af7530
// BSTArray<BSTTuple<unsigned int,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<unsigned int,float>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140af7540 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140af7540

// @f4 0x140af7560
// BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140af7570 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140af7570

// @f4 0x140af7590
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::~BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140af75a0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_dtor_4(int64_t argument1)
{
  int64_t value1;
  int64_t *value2;
  uint64_t value3;

  value2 = *(int64_t **)(argument1 + 8);
  if (value2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        value1 = *value2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
          }
          MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
          *value2 = 0;
        }
        value2 = value2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_140af75a0

// @f4 0x140af76b0
// BSTCachedCalculation<<lambda_6e506556fd6fbb0f851c2cb010e1d321> >::~BSTCachedCalculation<<lambda_6e506556fd6fbb0f851c2cb010e1d321> >
namespace f4m_140af76c0 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    IntrusiveCountedObject* object;  // 08
    bool present;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void BSTCachedCalculation_dtor(OptionalIntrusivePtrF10* optional)
{
    if (optional->present) {
        IntrusiveCountedObject* object = optional->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
        optional->present = false;
    }
}
}   // namespace f4m_140af76c0

// @f4 0x140af76f0
// BSTOptional<BGSObjectInstanceT<TESObjectWEAP> >::~BSTOptional<BGSObjectInstanceT<TESObjectWEAP> >   bstoptional.h:178
namespace f4m_140af7700 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    IntrusiveCountedObject* object;  // 08
    bool present;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void BSTOptional_dtor(OptionalIntrusivePtrF10* optional)
{
    if (optional->present) {
        IntrusiveCountedObject* object = optional->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
        optional->present = false;
    }
}
}   // namespace f4m_140af7700

// @f4 0x140af7760
// `anonymous namespace'::MainStatusHandler::~MainStatusHandler   inventoryuseruiinterface.cpp:119
namespace f4m_140af7770 {
extern void* DAT_142d1a368[];
extern void* DAT_142c4df38[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void MainStatusHandler_dtor(void** apThis)
{
	*apThis = DAT_142d1a368;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = DAT_142c4df38;
}
}   // namespace f4m_140af7770

// @f4 0x140af78e0
// BSTCachedCalculation<<lambda_6e506556fd6fbb0f851c2cb010e1d321> >::operator()   bstcachedcalculation.h:54
namespace f4m_140af78f0 {
struct RefObj_140af78f0
{
    virtual ~RefObj_140af78f0() throw();
    long refCount;      // 0x8
};

struct Holder_140af78f0
{
    void* first;                // 0x0
    RefObj_140af78f0* obj;      // 0x8
};

struct Target_140af78f0;

void* BGSInventoryItem_GetInstanceData(Target_140af78f0** src, int arg) throw();
Holder_140af78f0* BGSObjectInstance_ctor(Holder_140af78f0* out, void* a, void* b) throw();
void BGSObjectInstance_ctor_2(void* self, Holder_140af78f0* value) throw();
void BGSObjectInstance_op_assign(void* self, Holder_140af78f0* value) throw();

struct LazyHolder_140af78f0
{
    Holder_140af78f0 value;     // 0x0
    bool valid;                 // 0x10
    Target_140af78f0*** src;    // 0x18
    uint32_t* index;            // 0x20

    LazyHolder_140af78f0* BSTCachedCalculation_op_call();
};

static inline void Release_140af78f0(RefObj_140af78f0* o)
{
    if (o && _InterlockedDecrement(&o->refCount) == 0)
        delete o;
}

LazyHolder_140af78f0* LazyHolder_140af78f0::BSTCachedCalculation_op_call()
{
    if (!valid)
    {
        Holder_140af78f0 tmp;
        Holder_140af78f0 made;
        Target_140af78f0* t = **src;
        Holder_140af78f0* h = BGSObjectInstance_ctor(&tmp, t, BGSInventoryItem_GetInstanceData(*src, *index));
        BGSObjectInstance_ctor(&made, h->first, h->obj);
        Release_140af78f0(tmp.obj);
        if (valid)
            BGSObjectInstance_op_assign(this, &made);
        else
        {
            BGSObjectInstance_ctor_2(this, &made);
            valid = true;
        }
        Release_140af78f0(made.obj);
    }
    return this;
}
}   // namespace f4m_140af78f0

// @f4 0x140af79a0
// BGSObjectInstanceT<TESObjectWEAP>::`scalar deleting destructor'
namespace f4m_140af79b0 {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager DAT_1438cc980;

struct RefCountedObject
{
    virtual void DeleteThis(unsigned int a_flags);
    long refCount;
};

struct RefHolder
{
    void* owner;
    RefCountedObject* object;
};

extern unsigned int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* BGSObjectInstanceT_scalar_deleting_destructor(RefHolder* a_this, unsigned int a_flags)
{
    RefCountedObject* object = a_this->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace f4m_140af79b0

// @f4 0x140af7a10
// `anonymous namespace'::MainStatusHandler::`scalar deleting destructor'
namespace f4m_140af7a20 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142d1a368[];
    extern char DAT_142c4df38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct MainStatusHandler_scalar_deleting_destructor {
    void* vptr;

    MainStatusHandler_scalar_deleting_destructor(int flag);
};

MainStatusHandler_scalar_deleting_destructor::MainStatusHandler_scalar_deleting_destructor(int flag)
{
    vptr = DAT_142d1a368;
    MainStatus_UnregisterForStageEvents(this);
    vptr = DAT_142c4df38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_140af7a20

// @f4 0x140af7a80
// BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140af7a90 {
// BSTTuple<float,TESForm*>
struct BSTTupleFloatTESForm {
    BSTTupleFloatTESForm(const BSTTupleFloatTESForm& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint64_t value1;
};

// BSTArray<BSTTuple<float,TESForm*>, BSTArrayHeapAllocator>
struct BSTTupleFloatTESFormArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleFloatTESForm& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleFloatTESFormArray::Add(const BSTTupleFloatTESForm& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleFloatTESForm));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleFloatTESForm*>(data)[index]) BSTTupleFloatTESForm(item);
    }
    return index;
}
}   // namespace f4m_140af7a90

// @f4 0x140af7ae0
// BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140af7af0 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_140af7af0

// @f4 0x140af7b20
// BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140af7b30 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_140af7b30

// @f4 0x140af7b60
// Scaleform::GFx::Value::ChangeType   gfx_player.h:1385
namespace f4m_140af7b70 {
class ObjectInterface;

struct ScriptValue {
    ObjectInterface* objectInterface;
    uint32_t flags;
    void* data;

    bool IsManagedValue() const { return ((flags >> 6) & 1) != 0; }
};

void Value_ObjectInterface_ObjectRelease(ObjectInterface* objectInterface, ScriptValue* value, void* data);

// Changes the value's type, releasing a managed value first.
void GFx_Value_ChangeType(ScriptValue* value, uint32_t type) {
    if (value->IsManagedValue()) {
        Value_ObjectInterface_ObjectRelease(value->objectInterface, value, value->data);
        value->objectInterface = 0;
    }
    value->flags = type;
}
}   // namespace f4m_140af7b70

// @f4 0x140af7bb0
// BSTArray<BSTTuple<unsigned int,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140af7bc0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140af7bc0

// @f4 0x140af7be0
// BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140af7bf0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140af7bf0

// @f4 0x140af7c10
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140af7c20 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_4(int64_t argument1,char argument2)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  destination2 = *(int64_t **)(argument1 + 8);
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_140af7c20

// @f4 0x140af7cd0
// BSTOptional<BGSObjectInstanceT<TESObjectWEAP> >::ClearValue   bstoptional.h:187
namespace f4m_140af7ce0 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    IntrusiveCountedObject* object;  // 08
    bool present;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void BSTOptional_ClearValue(OptionalIntrusivePtrF10* optional)
{
    if (optional->present) {
        IntrusiveCountedObject* object = optional->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
        optional->present = false;
    }
}
}   // namespace f4m_140af7ce0

// @f4 0x140af7d20
// BSTOptional<BGSObjectInstanceT<TESObjectWEAP> >::Create   bstoptional.h:358
namespace f4m_140af7d30 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x10.
struct OptionalPlacedF10 {
    char value[0x10];  // 00
    bool present;       // 10
};

void BGSObjectInstance_ctor_2(OptionalPlacedF10* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_Create(OptionalPlacedF10* optional)
{
    if (optional) {
        BGSObjectInstance_ctor_2(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140af7d30

// @f4 0x140af7d70
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140af7d80 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

template<class Char, int MaxLength> class DynamicMemoryManagementPol {};
template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    ~BSStringT() {
        Char* buffer = pString;
        if (buffer) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, buffer, false);
            pString = 0;
        }
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140af7d80
void BSTArray<String, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    String* item = static_cast<String*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~String();
}
}   // namespace f4m_140af7d80

// @f4 0x140af7df0
// BSTOptional<BGSObjectInstanceT<TESObjectWEAP> >::DestructValue   bstoptional.h:368
namespace f4m_140af7e00 {
// src: reasoned name. A counted object (count at +8, deleted through its virtual destructor at zero).
class OptionalCountedObject {
public:
    virtual ~OptionalCountedObject();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An optional counted reference: the reference at +0x8 and the present flag at +0x10.
struct OptionalCountedRef_8_10 {
    char unk00[0x8];
    OptionalCountedObject* object;  // 8
    bool present;                   // 10
};

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases the
// reference and marks the optional empty.
void BSTOptional_DestructValue(OptionalCountedRef_8_10* optional)
{
    OptionalCountedObject* held = optional->object;
    if (held) {
        held->DecRef();
    }
    optional->present = false;
}
}   // namespace f4m_140af7e00

// @f4 0x140af7e60
// Scaleform::GFx::Value::GetMember   gfx_player.h:981
namespace f4m_140af7e70 {
struct Object {
    void* unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    void* unknown010;
};

void Value_ObjectInterface_GetMember(void* object, void* target, void* source, void* context, bool condition);

void GFx_Value_GetMember(Object* object, void* source, void* context)
{
    uint32_t flags = object->unknown008;
    void* destination = object->unknown010;
    void* target = object->unknown000;
    Value_ObjectInterface_GetMember(target, destination, source, context, (flags & 0x8f) == 0xa);
}
}   // namespace f4m_140af7e70

// @f4 0x140af7f10
// BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140af7f20 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x10 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve(HeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x10);
}
}   // namespace f4m_140af7f20

// @f4 0x140af7fb0
// BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140af7fc0 {
struct InventoryUserUIInterfaceEntry;  // InventoryUserUIInterfaceEntry

// BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>
struct InventoryUserUIInterfaceEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void InventoryUserUIInterfaceEntryArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 32  /* sizeof(InventoryUserUIInterfaceEntry) */);
}
}   // namespace f4m_140af7fc0

// @f4 0x140af8000
// `anonymous namespace'::MainStatusHandler::ProcessEvent   inventoryuseruiinterface.cpp:128
namespace f4m_140af8010 {
void InitResistanceActorValuePointers_f(void* owner, const uint32_t* event);  // handles the event

// src: reasoned name. Passes events of type 2 to 0x140af1700; returns 0.
uint32_t MainStatusHandler_ProcessEvent(void* owner, const uint32_t* event)
{
    if (*event == 2) {
        InitResistanceActorValuePointers_f(owner, event);
    }
    return 0;
}
}   // namespace f4m_140af8010

// @f4 0x140af8050
// ActorValue::QMAGIC_RESISTANCE   actorvalue.h:287
namespace f4m_140af8060 {
// src: reasoned name. What the getter returns: a record whose word at +0x2f8 is wanted.
struct GotRecord2f8 {
    char unk00[0x2f8];
    void* field;  // 2f8
};

GotRecord2f8* BSTSingletonImplicit_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x2f8 of the source's record.
void* ActorValue_QMAGIC_RESISTANCE(void* source)
{
    return BSTSingletonImplicit_QInstance(source)->field;
}
}   // namespace f4m_140af8060

// @f4 0x140af81b0
// BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140af81c0 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class InventoryUserUIInterfaceEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140af81c0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<InventoryUserUIInterfaceEntry> BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<InventoryUserUIInterfaceEntry>);
}   // namespace f4m_140af81c0

// @f4 0x140af8240
// BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140af8250 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class InventoryUserUIInterfaceEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void RemoveFast(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140af8250
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveFast(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    RemoveFast(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<InventoryUserUIInterfaceEntry> BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<InventoryUserUIInterfaceEntry>);
}   // namespace f4m_140af8250

// @f4 0x140af82b0
// BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140af82c0 {
extern void BSTArray_DestructItems(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_DestructItems(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x20);
    base->size -= count;
}
}   // namespace f4m_140af82c0

// @f4 0x140af8330
// Scaleform::GFx::Value::SetInt   gfx_player.h:947
namespace f4m_140af8340 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    // Scaleform::GFx::Value::SetInt  // src: modding community (Buffout 4 PDB)
    void GFx_Value_SetInt(int32_t v);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// src: modding community (Buffout 4 PDB)
void Scaleform::GFx::Value::GFx_Value_SetInt(int32_t v)
{
    if (IsManagedValue()) {
        ReleaseManagedValue();
    }
    Type = VT_Int;
    mValue.IValue = v;
}
}   // namespace f4m_140af8340

// @f4 0x140af8390
// Scaleform::GFx::Value::SetMember   gfx_player.h:989
namespace f4m_140af83a0 {
struct ObjectInterface;
struct ScriptValue
{
    ObjectInterface* objectInterface;
    enum ValueType { DisplayObject = 10, TypeMask = 0x8f } type;
    void* objectData;
};

bool Value_ObjectInterface_SetMember(ObjectInterface* objectInterface, void* objectData,
                   const char* name, ScriptValue* result, bool displayObject);

bool GFx_Value_SetMember(const ScriptValue* object, const char* name, ScriptValue* result)
{
    const uint32_t type = object->type;
    return Value_ObjectInterface_SetMember(object->objectInterface, object->objectData, name, result,
                         (type & ScriptValue::TypeMask) == ScriptValue::DisplayObject);
}
}   // namespace f4m_140af83a0

// @f4 0x140af83c0
// Scaleform::GFx::Value::SetNumber   gfx_player.h:949
namespace f4m_140af83d0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    // Scaleform::GFx::Value::SetNumber  // src: modding community (Buffout 4 PDB)
    void GFx_Value_SetNumber(double v);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// src: modding community (Buffout 4 PDB)
void Scaleform::GFx::Value::GFx_Value_SetNumber(double v)
{
    if (IsManagedValue()) {
        ReleaseManagedValue();
    }
    Type = VT_Number;
    mValue.NValue = v;
}
}   // namespace f4m_140af83d0

// @f4 0x140af8420
// BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140af8430 {
// The same machine code as BSTArray<BSTTuple<BGSKeyword*,bool>,BSTArrayHeapAllocator>::SetSize(uint) (0x1400dd3a0); the declarations below are named after that copy's types.

struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool BSTArray_SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSKeywordBoolArray::BSTArray_SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140af8430

// @f4 0x140af84b0
// Scaleform::GFx::Value::SetString   gfx_player.h:950
namespace f4m_140af84c0 {
uint64_t Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

void GFx_Value_SetString(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if (!((static_cast<uint8_t>((value1 >> 6)) & 1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        Value_ObjectInterface_ObjectRelease(value3, arg1, value2);
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 6;
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 6;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    return;
}
}   // namespace f4m_140af84c0

// @f4 0x140af8510
// BSTOptional<BGSObjectInstanceT<TESObjectWEAP> >::SetValue   bstoptional.h:258
namespace f4m_140af8520 {
struct TESForm;
struct InstanceData;
struct ObjectInstance
{
    TESForm* form;
    InstanceData* data;
};

void BGSObjectInstance_ctor_2(ObjectInstance* destination, const ObjectInstance& source);
void BGSObjectInstance_op_assign(ObjectInstance* destination, const ObjectInstance& source);

struct OptionalObjectInstance
{
    ObjectInstance instance;
    bool engaged;

    void BSTOptional_SetValue(const ObjectInstance& source);
};

void OptionalObjectInstance::BSTOptional_SetValue(const ObjectInstance& source)
{
    if (engaged)
        return BGSObjectInstance_op_assign(&instance, source);

    BGSObjectInstance_ctor_2(&instance, source);
    engaged = true;
}
}   // namespace f4m_140af8520

// @f4 0x142a822c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a822d0 {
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
}   // namespace f4m_142a822d0

// @f4 0x142a822f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a82300 {
extern char BSPointerHandleManager_HandleManagerLock;
void BSReadWriteLock_ctor(void *object);

void init_HandleManagerLock() { BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock); }
}   // namespace f4m_142a82300

// @f4 0x142a82300
// `dynamic initializer for 'InventoryUserUIInterface::INVALID_ENTRY''   inventoryuseruiinterface.cpp:51
namespace f4m_142a82310 {
extern int BSUntypedPointerHandle_hNull;
extern unsigned char InventoryUserUIInterface_INVALID_ENTRY[];
extern unsigned char DAT_145a66bc8[];
extern unsigned int DAT_145a66bb8;
void InventoryInterface_Handle_ctor(void*, void*, int);
void InventoryUserUIInterfaceEntry_AddStackID(void*, int);
void BSTArrayBase_ctor(void*);
void atexit_f(void (*)());
void destroy_INVALID_ENTRY();

void init_INVALID_ENTRY()
{
    {
        int tmp;
        tmp = BSUntypedPointerHandle_hNull;
        InventoryInterface_Handle_ctor(InventoryUserUIInterface_INVALID_ENTRY, &tmp, 0);
    }
    DAT_145a66bb8 = 0x80000000;
    BSTArrayBase_ctor(DAT_145a66bc8);
    InventoryUserUIInterfaceEntry_AddStackID(InventoryUserUIInterface_INVALID_ENTRY, 0);
    atexit_f(destroy_INVALID_ENTRY);
}
}   // namespace f4m_142a82310

// @f4 0x142a823f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a82400 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a82400

// @f4 0x142a82410
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a82420 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a82420

// @f4 0x142a82430
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a82440 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a82440

// @f4 0x142a82440
// `anonymous namespace'::`dynamic initializer for 'Resistances''   inventoryuseruiinterface.cpp:85
namespace f4m_142a82450 {
// InventoryUserUIInterface.cpp: builds the table of resistances shown in the UI,
// each entry pairing an actor value with the perk that grants immunity to it.

class ActorValueInfo;
class BGSDefaultObject;
struct Perk;

// src: PDB 1.10.155
struct ActorValue
{
	ActorValueInfo* pABSORB_CHANCE;
	ActorValueInfo* pACTION_POINTS;
	ActorValueInfo* pAGGRESSION;
	ActorValueInfo* pAGILITY;
	ActorValueInfo* pAIM_STABILITY;
	ActorValueInfo* pALCHEMY;
	ActorValueInfo* pANIMATION_MULT;
	ActorValueInfo* pARMOR_PERKS;
	ActorValueInfo* pASSISTANCE;
	ActorValueInfo* pATTACK_DAMAGE_MULT;
	ActorValueInfo* pBLINDNESS;
	ActorValueInfo* pBLOCK;
	ActorValueInfo* pBLOODY_MESS;
	ActorValueInfo* pBOW_SPEED_BONUS;
	ActorValueInfo* pBOW_STAGGER_BONUS;
	ActorValueInfo* pBRAIN_CONDITION;
	ActorValueInfo* pCARRY_WEIGHT;
	ActorValueInfo* pCHARISMA;
	ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
	ActorValueInfo* pCONFIDENCE;
	ActorValueInfo* pCRITICAL_CHANCE;
	ActorValueInfo* pDAMAGE_RESISTANCE;
	ActorValueInfo* pDEAFNESS;
	ActorValueInfo* pENCHANTING;
	ActorValueInfo* pENDURANCE;
	ActorValueInfo* pENDURANCE_CONDITION;
	ActorValueInfo* pEXPERIENCE;
	ActorValueInfo* pHEALTH;
	ActorValueInfo* pHEAL_RATE_MULT;
	ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
	ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
	ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
	ActorValueInfo* pINTELLIGENCE;
	ActorValueInfo* pINVISIBILITY;
	ActorValueInfo* pKARMA;
	ActorValueInfo* pLEFT_ATTACK_CONDITION;
	ActorValueInfo* pLEFT_ITEM_CHARGE;
	ActorValueInfo* pLEFT_MOBILITY_CONDITION;
	ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
	ActorValueInfo* pLOCKPICKING;
	ActorValueInfo* pLUCK;
	ActorValueInfo* pMASS;
	ActorValueInfo* pMELEE_DAMAGE;
	ActorValueInfo* pMORALITY;
	ActorValueInfo* pMOVEMENT_NOISE_MULT;
	ActorValueInfo* pNIGHT_EYE_BONUS;
	ActorValueInfo* pPERCEPTION;
	ActorValueInfo* pPERCEPTION_CONDITION;
	ActorValueInfo* pPICKPOCKET;
	ActorValueInfo* pPOISON_RESISTANCE;
	ActorValueInfo* pPOWER_ARMOR_BATTERY;
	ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
	ActorValueInfo* pRAD_HEALTH_MAX;
	ActorValueInfo* pRADS;
	ActorValueInfo* pFATIGUE_AP_MAX;
	ActorValueInfo* pFATIGUE;
	ActorValueInfo* pREFLECT_DAMAGE;
	ActorValueInfo* pRESTORE_CONDITION_RATE;
	ActorValueInfo* pRIGHT_ATTACK_CONDITION;
	ActorValueInfo* pRIGHT_ITEM_CHARGE;
	ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
	ActorValueInfo* pROTATION_SPEED_CONDITION;
	ActorValueInfo* pSHIELD_PERKS;
	ActorValueInfo* pSHOUT_RECOVERY_MULT;
	ActorValueInfo* pSNEAK;
	ActorValueInfo* pSPEECHCRAFT;
	ActorValueInfo* pSPEED_MULT;
	ActorValueInfo* pSTAMINA;
	ActorValueInfo* pSTRENGTH;
	ActorValueInfo* pSUSPICIOUS;
	ActorValueInfo* pTELEKINESIS;
	ActorValueInfo* pUNARMED_DAMAGE;
	ActorValueInfo* pVANS_PERK;
	ActorValueInfo* pWARD_POWER;
	ActorValueInfo* pWAITING_FOR_PLAYER;
	ActorValueInfo* pWATER_BREATHING;
	ActorValueInfo* pWATER_WALKING;
	ActorValueInfo* pWEAPON_SPEED_MULT;
	ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;
	ActorValueInfo* pRESTORE_HEALTH_RATE;
	ActorValueInfo* pRESTORE_AP_RATE;
	ActorValueInfo* pAP_RATE_MULT;
	ActorValueInfo* pRESTORE_RADS_RATE;
	ActorValueInfo* pRADS_RATE_MULT;
	ActorValueInfo* pRESTORE_FATIGUE_RATE;
	ActorValueInfo* pFATIGUE_RATE_MULT;
	ActorValueInfo* pCONDITION_RATE_MULT;
	ActorValueInfo* pFIRE_RESISTANCE;
	ActorValueInfo* pELECTRICAL_RESISTANCE;
	ActorValueInfo* pFROST_RESISTANCE;
	ActorValueInfo* pMAGIC_RESISTANCE;
	ActorValueInfo* pRAD_INGESTION_RESISTANCE;
	ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
	ActorValueInfo* pENERGY;
	ActorValueInfo* pENERGY_RESISTANCE;
};

ActorValue* BSTSingletonImplicit_QInstance();

extern BGSDefaultObject PerkImmuneFire;
extern BGSDefaultObject PerkImmuneCold;
extern BGSDefaultObject PerkImmuneRadiation;
extern BGSDefaultObject PerkImmunePoison;

extern ActorValueInfo* DAT_145a66bf0;
extern BGSDefaultObject* DAT_145a66bf8;
extern unsigned int DAT_145a66c00;
extern ActorValueInfo* DAT_145a66c08;
extern BGSDefaultObject* DAT_145a66c10;
extern unsigned int DAT_145a66c18;
extern ActorValueInfo* DAT_145a66c20;
extern BGSDefaultObject* DAT_145a66c28;
extern unsigned int DAT_145a66c30;
extern ActorValueInfo* DAT_145a66c38;
extern BGSDefaultObject* DAT_145a66c40;
extern unsigned int DAT_145a66c48;
extern ActorValueInfo* DAT_145a66c50;
extern BGSDefaultObject* DAT_145a66c58;
extern unsigned int DAT_145a66c60;
extern ActorValueInfo* DAT_145a66c68;
extern BGSDefaultObject* DAT_145a66c70;
extern unsigned int DAT_145a66c78;
extern ActorValueInfo* DAT_145a66c80;
extern BGSDefaultObject* DAT_145a66c88;
extern unsigned int DAT_145a66c90;
extern ActorValueInfo* DAT_145a66c98;
extern BGSDefaultObject* DAT_145a66ca0;
extern unsigned int DAT_145a66ca8;
extern ActorValueInfo* DAT_145a66cb0;
extern BGSDefaultObject* DAT_145a66cb8;
extern unsigned int DAT_145a66cc0;

// dynamic initializer for the resistance table
BGSDefaultObject* init_Resistances()
{
	ActorValueInfo* pDAMAGE_RESISTANCE;
	ActorValueInfo* pELECTRICAL_RESISTANCE;
	ActorValueInfo* pMAGIC_RESISTANCE;
	ActorValueInfo* pENERGY_RESISTANCE;
	ActorValueInfo* pRAD_INGESTION_RESISTANCE;
	ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
	ActorValueInfo* pFIRE_RESISTANCE;
	ActorValueInfo* pFROST_RESISTANCE;
	ActorValueInfo* pPOISON_RESISTANCE;

	pDAMAGE_RESISTANCE = BSTSingletonImplicit_QInstance()->pDAMAGE_RESISTANCE;
	DAT_145a66bf8 = nullptr;
	DAT_145a66c00 = 1;
	DAT_145a66bf0 = pDAMAGE_RESISTANCE;

	pELECTRICAL_RESISTANCE = BSTSingletonImplicit_QInstance()->pELECTRICAL_RESISTANCE;
	DAT_145a66c10 = nullptr;
	DAT_145a66c18 = 4;
	DAT_145a66c08 = pELECTRICAL_RESISTANCE;

	pMAGIC_RESISTANCE = BSTSingletonImplicit_QInstance()->pMAGIC_RESISTANCE;
	DAT_145a66c28 = nullptr;
	DAT_145a66c30 = 4;
	DAT_145a66c20 = pMAGIC_RESISTANCE;

	pENERGY_RESISTANCE = BSTSingletonImplicit_QInstance()->pENERGY_RESISTANCE;
	DAT_145a66c40 = nullptr;
	DAT_145a66c48 = 4;
	DAT_145a66c38 = pENERGY_RESISTANCE;

	pRAD_INGESTION_RESISTANCE = BSTSingletonImplicit_QInstance()->pRAD_INGESTION_RESISTANCE;
	DAT_145a66c58 = nullptr;
	DAT_145a66c60 = 6;
	DAT_145a66c50 = pRAD_INGESTION_RESISTANCE;

	pRAD_EXPOSURE_RESISTANCE = BSTSingletonImplicit_QInstance()->pRAD_EXPOSURE_RESISTANCE;
	DAT_145a66c78 = 6;
	DAT_145a66c68 = pRAD_EXPOSURE_RESISTANCE;
	DAT_145a66c70 = &PerkImmuneRadiation;

	pFIRE_RESISTANCE = BSTSingletonImplicit_QInstance()->pFIRE_RESISTANCE;
	DAT_145a66c90 = 3;
	DAT_145a66c80 = pFIRE_RESISTANCE;
	DAT_145a66c88 = &PerkImmuneFire;

	pFROST_RESISTANCE = BSTSingletonImplicit_QInstance()->pFROST_RESISTANCE;
	DAT_145a66ca8 = 5;
	DAT_145a66c98 = pFROST_RESISTANCE;
	DAT_145a66ca0 = &PerkImmuneCold;

	pPOISON_RESISTANCE = BSTSingletonImplicit_QInstance()->pPOISON_RESISTANCE;
	DAT_145a66cc0 = 2;
	DAT_145a66cb0 = pPOISON_RESISTANCE;
	DAT_145a66cb8 = &PerkImmunePoison;

	return &PerkImmunePoison;
}
}   // namespace f4m_142a82450

// @f4 0x142a825b0
// `anonymous namespace'::`dynamic initializer for 'StatusHandler''   inventoryuseruiinterface.cpp:136
namespace f4m_142a825c0 {
struct GlobalObject;
extern GlobalObject DAT_14377c7c8;
void MainStatus_RegisterForStageEvents(GlobalObject* object);
void destroy_StatusHandler();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_StatusHandler()
{
    MainStatus_RegisterForStageEvents(&DAT_14377c7c8);
    return atexit_f(destroy_StatusHandler);
}
}   // namespace f4m_142a825c0

// @f4 0x142a825d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a825e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a825e0

// @f4 0x142a825f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a82600 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a82600

// @f4 0x142a82610
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a82620 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a82620

// @f4 0x142a82630
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a82640 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a82640

// @f4 0x142a82650
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a82660 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a82660

// @f4 0x142a82670
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a82680 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a66be4;
extern float DAT_145a66be8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a66be4 = fBS2HkScaleSC_f;
    DAT_145a66be8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a82680

// @f4 0x142a826a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a826b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a66bd4;
extern float DAT_145a66bd8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a66bd4 = fHk2BSScaleSC;
    DAT_145a66bd8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a826b0

// @f4 0x142bcb700
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcb710 {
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
void DestroyNiPtrArray_142bcb710() {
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
}   // namespace f4m_142bcb710

// @f4 0x142bcb760
// `dynamic atexit destructor for 'InventoryUserUIInterface::INVALID_ENTRY''
namespace f4m_142bcb770 {
extern int DAT_145a66bb8;
extern int DAT_145a66bc8;
extern unsigned char InventoryUserUIInterface_INVALID_ENTRY[];
extern void* DAT_145a66bc0;
void InventoryInterface_Handle_dtor(void*);
void BSTArray_DestructItems_2(void*, int, int);
void BSTArrayBase_dtor(void*);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);

void destroy_INVALID_ENTRY()
{
    if ((DAT_145a66bb8 & 0x80000000) != 0 || DAT_145a66bc0 != 0)
    {
        BSTArray_DestructItems_2(&DAT_145a66bb8, 0, DAT_145a66bc8);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&DAT_145a66bb8);
        DAT_145a66bc8 = 0;
    }
    BSTArrayBase_dtor(&DAT_145a66bc8);
    InventoryInterface_Handle_dtor(InventoryUserUIInterface_INVALID_ENTRY);
}
}   // namespace f4m_142bcb770

// @f4 0x142bcb810
// `anonymous namespace'::`dynamic atexit destructor for 'StatusHandler''
namespace f4m_142bcb820 {
extern void* DAT_14377c7c8;
extern void* DAT_142d1a368[];
extern void* DAT_142c4df38[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void destroy_StatusHandler()
{
	DAT_14377c7c8 = DAT_142d1a368;
	MainStatus_UnregisterForStageEvents(&DAT_14377c7c8);
	DAT_14377c7c8 = DAT_142c4df38;
}
}   // namespace f4m_142bcb820
