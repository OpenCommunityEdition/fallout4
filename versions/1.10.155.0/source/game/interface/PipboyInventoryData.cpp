#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <type_traits>
#include <string.h>
#include "BSScrapArray.h"

// @f4 0x140c0a660
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c0a670 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c0a670

// @f4 0x140c0a6b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c0a6c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c0a6c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c0a6c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c0a6c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c0a6c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140c0a6c0** item)
{
    EntryManager140c0a6c0* manager = DAT_1458cd0a0;
    Entry140c0a6c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c0a6c0

// @f4 0x140c0a720
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140c0a730 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140c0a730

// @f4 0x140c0a780
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140c0a790 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140c0a790

// @f4 0x140c0a7c0
// PipboyInventoryUtils::MatchesSlot   pipboyinventorydata.cpp:177
namespace f4m_140c0a7d0 {
class BGSKeyword;   // src: PDB 1.10.155

// src: reasoned - the keyword interface subobject the armor carries at 0x210.
class KeywordFormInterface
{
public:
    virtual void Destroy();                                                     // slot 0 (+0x0)
    virtual bool HasKeyword(BGSKeyword const* apKeyword, void* apOwner) const;   // slot 1 (+0x8)
    virtual void UnresolvedSlot2();                                             // slot 2 (+0x10)
};

// src: PDB 1.10.155 - the armor, up to the keyword form; size 0x2E0.
class TESObjectARMO : public TESForm
{
public:
    char pad_0020[0x1E8];              // the base classes between TESForm and BGSKeywordForm
    void* keywordFormVtbl;             // 0x208, BGSKeywordForm's own vtable pointer
    KeywordFormInterface keywordForm;  // 0x210
};

BGSKeyword* PowerArmor_GetFrameKeyword();   // PowerArmor::GetFrameKeyword

namespace PipboyInventoryUtils
{
// src: PC_PDB_2019 0x140c0a7d0
bool MatchesSlot(TESObjectARMO const* apArmor, unsigned int aSlot)
{
    unsigned int filledSlots = apArmor != nullptr ? apArmor->GetFilledSlots() : 0;
    bool result = false;

    if (aSlot < 9)
    {
        switch (aSlot)
        {
        case 0:
            if ((filledSlots & 0x7C0) == 0)
            {
                if (apArmor == nullptr || !apArmor->keywordForm.HasKeyword(PowerArmor_GetFrameKeyword(), nullptr))
                    return false;
            }
            return true;
        case 1:
            result = (filledSlots & 0x4000) != 0;
            break;
        case 2:
            result = (filledSlots & 0x8000) != 0;
            break;
        case 3:
            result = (filledSlots & 0x1000) != 0;
            break;
        case 4:
            result = (filledSlots & 0x2000) != 0;
            break;
        case 5:
            result = (filledSlots & 0x800) != 0;
            break;
        case 6:
            result = (filledSlots & 0x10001) != 0;
            break;
        case 7:
            result = (filledSlots & 0x20000) != 0;
            break;
        case 8:
            result = (filledSlots & 0xC0000) == 0xC0000;
            break;
        default:
            result = false;
            break;
        }
    }
    return result;
}
}   // namespace PipboyInventoryUtils
}   // namespace f4m_140c0a7d0

// @f4 0x140c0a950
// PipboyInventoryUtils::GetNumSlotMatches   pipboyinventorydata.cpp:234
namespace f4m_140c0a960 {
class BGSKeyword;
class TBO_InstanceData;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** keywords;
    unsigned keywordCount;

public:
    bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const override;
};
class ArmorFormComponents {
    struct VirtualFunctions {
        void* formOperations[0x238 / sizeof(void*)];
        unsigned (*getSlotMask)(const ArmorFormComponents*);
    };
    unsigned char formComponents[0x208 - sizeof(void*)];

public:
    virtual ~ArmorFormComponents();
    unsigned GetSlotMask() const
    {
        return (*reinterpret_cast<const VirtualFunctions* const*>(this))->getSlotMask(this);
    }
};
class TESObjectARMO : public ArmorFormComponents, public BGSKeywordForm {};

extern "C" const BGSKeyword* PowerArmor_GetFrameKeyword();

namespace PipboyInventoryUtils {
inline bool MatchesSlot(const TESObjectARMO* armor, unsigned slot)
{
    const unsigned mask = armor ? armor->GetSlotMask() : 0;
    if (slot >= 9)
        return false;
    switch (slot) {
    case 0:
        if ((mask & 0x7c0) != 0 ||
            (armor && static_cast<const IKeywordFormBase*>(armor)->HasKeyword(PowerArmor_GetFrameKeyword(), nullptr)))
            return true;
        break;
    case 1: return (static_cast<unsigned char>(mask >> 14) & 1) != 0;
    case 2: return (static_cast<unsigned char>(mask >> 15) & 1) != 0;
    case 3: return (static_cast<unsigned char>(mask >> 12) & 1) != 0;
    case 4: return (static_cast<unsigned char>(mask >> 13) & 1) != 0;
    case 5: return (static_cast<unsigned char>(mask >> 11) & 1) != 0;
    case 6: return (mask & 0x10001) != 0;
    case 7: return (static_cast<unsigned char>(mask >> 17) & 1) != 0;
    case 8: return (mask & 0xc0000) == 0xc0000;
    }
    return false;
}
// src: PC_PDB_2019 0x140c0a960
unsigned GetNumSlotMatches(const TESObjectARMO* armor)
{
    unsigned count = 0;
    if (MatchesSlot(armor, 0)) {
        count = 5;
    } else {
        if (MatchesSlot(armor, 5))
            ++count;
        if (MatchesSlot(armor, 3))
            ++count;
        if (MatchesSlot(armor, 4))
            ++count;
        if (MatchesSlot(armor, 1))
            ++count;
        if (MatchesSlot(armor, 2))
            ++count;
    }
    bool coversHead = MatchesSlot(armor, 6);
    if (!coversHead)
        coversHead = MatchesSlot(armor, 7);
    if (!coversHead)
        coversHead = MatchesSlot(armor, 8);
    if (coversHead)
        ++count;
    return count;
}
}
}   // namespace f4m_140c0a960

// @f4 0x140c0aad0
// PipboyInventoryUtils::DoSlotsOverlap   pipboyinventorydata.cpp:269
namespace f4m_140c0aae0 {
struct Obj;
struct VTable
{
    uint8_t pad[0x238];
    unsigned (*GetFlag)(Obj* self);
};
struct Obj { VTable* vtbl; };

// src: PC_PDB_2019 0x140c0aae0
bool PipboyInventoryUtils_DoSlotsOverlap(Obj* a, Obj* b)
{
    bool result;
    result = false;
    if (a && b)
    {
        result = 0 != (((&a->vtbl)[0]->GetFlag(a)) & ((&b->vtbl)[0]->GetFlag(b)));
    }
    return result;
}
}   // namespace f4m_140c0aae0

// @f4 0x140c0ab20
// PipboyInventoryUtils::IsUnderwear   pipboyinventorydata.cpp:284
namespace f4m_140c0ab30 {
class Form_140c0ab30
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual uint32_t GetFlags();
    char pad[0x1a - 8];
    uint8_t formType;
};

bool PipboyInventoryUtils_IsUnderwear(Form_140c0ab30* form)
{
    if (form && form->formType == 0x1d && (form->GetFlags() & 0x7c0) != 0)
        return true;
    return false;
}
}   // namespace f4m_140c0ab30

// @f4 0x140c0ab60
// PipboyInventoryUtils::IsVaultSuit   pipboyinventorydata.cpp:311
namespace f4m_140c0ab70 {
char* BGSKeywordForm_GetFormAsKeywordFormConst();
extern char* DAT_1459dd8d0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyInventoryUtils_IsVaultSuit()
{
    char* result1 = BGSKeywordForm_GetFormAsKeywordFormConst();
    if (result1 != 0) {
        char* value2 = DAT_1459dd8d0;
        char* value3 = *reinterpret_cast<char**>((result1 + 0x8));
        (*reinterpret_cast<void (***)(char*, char*, uint32_t)>((result1 + 0x8)))[1]((result1 + 0x8), value2, 0);
    }
}
}   // namespace f4m_140c0ab70

// @f4 0x140c0aba0
// PipboyInventoryUtils::GetPlayerUnderwearType   pipboyinventorydata.cpp:292
namespace f4m_140c0abb0 {
// A lock that many readers or one writer can hold.  src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();

    uint32_t unk00;
    uint32_t unk04;
};

// Holds a lock for reading for as long as it lives.
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* toLock) throw() : lock(toLock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TESBoundObject;
struct InventoryStack;

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    bool BGSInventoryItem_IsEquipped(uint32_t unk) const throw();

    TESBoundObject* object;
    InventoryStack* stackData;
};

// Counts the items it is shown.
struct CountItems {
    uint32_t lambda_e99e71c7_op_call(BGSInventoryItem& item) throw();
    uint32_t operator()(BGSInventoryItem& item) throw() { return lambda_e99e71c7_op_call(item); }

    uint32_t* count;
};

// The items of an inventory, laid out as the engine's dynamic array.
struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BGSInventoryItem* begin() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    BGSInventoryItem* end() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }
};

// An inventory: its items and the lock that guards them.  src: modding community (BGSInventoryList layout)
struct BGSInventoryList {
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
    InventoryItemArray items;
    uint64_t unk70;
    BSReadWriteLock lock;
};

// The player, as far as this function needs it.
struct PlayerCharacter {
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    BGSInventoryList* inventoryList;
};

extern PlayerCharacter* pPlayer;

namespace PipboyInventoryUtils {

// Counts the items in the player's inventory that the counting functor accepts.
uint32_t GetPlayerUnderwearType()  // src: PC_PDB_2019 0x140c0abb0
{
    uint32_t count = 0;
    CountItems functor;
    functor.count = &count;
    BGSInventoryList* list = pPlayer->inventoryList;
    if (list) {
        BSAutoReadLock locker(&list->lock);
        struct Cursor { BGSInventoryItem* item; } cursor = { list->items.begin() };
        BGSInventoryItem* last = list->items.end();
        for (; cursor.item != last; ++cursor.item) {
            if (cursor.item->BGSInventoryItem_IsEquipped(0) && functor(*cursor.item) != 1) {
                break;
            }
        }
    }
    return count;
}

}  // namespace PipboyInventoryUtils
}   // namespace f4m_140c0abb0

// @f4 0x140c0b600
// PipboyInventoryUtils::GetFilterFlag   pipboyinventorydata.cpp:2182
namespace f4m_140c0b610 {
enum ENUM_FORM_ID : uint8_t {
    kArmorForm = 0x1d,
    kBookForm = 0x1e,
    kIngredientForm = 0x21,
    kMiscForm = 0x23,
    kWeaponForm = 0x2b,
    kAmmoForm = 0x2c,
    kAlchemyForm = 0x30,
    kNoteForm = 0x32,
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* files; };
class TESObjectMISC;

class TESForm : public BaseFormComponent {
public:
    ENUM_FORM_ID GetFormType() const { return formType; }
    const TESObjectMISC* AsMisc() const;
    bool IsLooseMod() const {
        return formType == kMiscForm && (static_cast<uint8_t>(formFlags >> kLooseModBit) & 1) != 0;
    }

private:
    enum { kLooseModBit = 7 };
    TESFileContainer sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    ENUM_FORM_ID formType;
};

class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};

namespace BGSTypedFormValuePair { union SharedVal { uint32_t count; float value; }; }
template <class First, class Second> struct BSTTuple { First first; Second second; };
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class TESObjectMISC : public TESBoundObject {
public:
    bool HasComponents() const { return components && components->size != 0; }

private:
    unsigned char itemData[0x138];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* components;
};

inline const TESObjectMISC* TESForm::AsMisc() const {
    return GetFormType() == kMiscForm ? static_cast<const TESObjectMISC*>(this) : nullptr;
}

class ExtraDataList {
public:
    bool HasQuestObjectAlias() const;
    char GetQuickkeyIndex() const;
    enum { kNoQuickkey = -2 };
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t refCount;
        BSTSmartPointer<Stack> nextStack;
        BSTSmartPointer<ExtraDataList> extra;
    };

    TESBoundObject* object;
    BSTSmartPointer<Stack> stackData;
};

namespace PipboyInventoryUtils {
enum InventoryFilter {
    kFavorite = 1 << 0,
    kWeapon = 1 << 1,
    kArmor = 1 << 2,
    kAid = 1 << 3,
    kBook = 1 << 7,
    kMisc = 1 << 9,
    kJunk = 1 << 10,
    kMod = 1 << 11,
    kAmmo = 1 << 12,
    kNote = 1 << 13,
};

// src: PC_PDB_2019 0x140c0b610
int GetFilterFlag(const BGSInventoryItem* item, const BGSInventoryItem::Stack* stack) {
    int filter;
    const TESBoundObject* object = item->object;
    switch (object->GetFormType()) {
    case kWeaponForm:
        filter = kWeapon;
        break;
    case kAmmoForm:
        filter = kAmmo;
        break;
    case kArmorForm:
        filter = kArmor;
        break;
    case kIngredientForm:
    case kAlchemyForm:
        filter = kAid;
        break;
    case kNoteForm:
        filter = kMisc | kNote;
        break;
    case kMiscForm: {
        const TESObjectMISC* misc = object->AsMisc();
        if (misc->IsLooseMod())
            filter = kMod;
        else if ((!stack || !stack->extra->HasQuestObjectAlias()) && misc->HasComponents())
            filter = kJunk;
        else
            filter = kMisc;
        break;
    }
    case kBookForm:
        filter = kMisc | kBook;
        break;
    default:
        filter = kMisc;
        break;
    }

    if (stack && stack->extra->GetQuickkeyIndex() != ExtraDataList::kNoQuickkey)
        filter |= kFavorite;
    return filter;
}
}
}   // namespace f4m_140c0b610

// @f4 0x140c0b7c0
// PipboyInventoryData::PipboyInventoryData   pipboyinventorydata.cpp:518
namespace f4m_140c0b7d0 {
extern const unsigned char DAT_142d2a6f8[];
extern const unsigned char DAT_142d2a720[];
extern const unsigned char DAT_142d2a738[];
extern const unsigned char DAT_142d2a750[];
extern const unsigned char DAT_142d2a768[];
extern const unsigned char DAT_142d2a780[];
extern const unsigned char DAT_142d2a798[];
extern const unsigned char DAT_142d2a7b0[];
extern const unsigned char DAT_142d2a7c8[];
extern const unsigned char DAT_142d2a7e0[];
extern const unsigned char DAT_142d2a7f8[];
extern unsigned char DAT_1437845f8[];
extern unsigned char DAT_143784600[];
extern unsigned char DAT_143784604[];

void PipboyDataGroup_ctor(void* self, void* throttleManager, void* inventoryObject);
void BSTArrayBase_ctor(void* self);
void BSTArrayHeapAllocator_ctor(void* self);

namespace {
struct PipboyThrottleManager; // src: PDB 1.10.155
struct PipboyObject;          // src: PDB 1.10.155

#pragma pack(push, 1)
struct C0B7D0_Base
{
    C0B7D0_Base(PipboyThrottleManager& arThrottleManager, PipboyObject& arInventoryObject)
    {
        PipboyDataGroup_ctor(this, &arThrottleManager, &arInventoryObject);
        *(void**)((char*)this + 0xe8) = &arInventoryObject;
    }
};

struct C0B7D0_Scatter
{
    unsigned char head[0x0c];
    __int64 sizeAndFree;
    int lastFree;
    const void* terminator;
    unsigned char gap[8];
    void* table;

    C0B7D0_Scatter(const void* term)
        : sizeAndFree(0), lastFree(0), terminator(term), table(nullptr)
    {
    }
};

struct C0B7D0_Sorted
{
    unsigned char allocator[0x10];
    unsigned char base[8];
    C0B7D0_Sorted()
    {
        BSTArrayHeapAllocator_ctor(allocator);
        BSTArrayBase_ctor(base);
    }
};

struct C0B7D0_Data : C0B7D0_Base // src: PDB 1.10.155
{
    const void* dataGroupVftable;             // 0x000
    unsigned char dataGroupFields[0x90];      // 0x008
    const void* inventoryListSinkVftable;     // 0x098
    const void* equipManagerSinkVftable;      // 0x0a0
    const void* actorValueSinkVftable;        // 0x0a8
    const void* perkEntrySinkVftable;         // 0x0b0
    const void* perkValueSinkVftable;         // 0x0b8
    const void* favoriteSinkVftable;          // 0x0c0
    const void* holotapeSinkVftable;          // 0x0c8
    const void* inventoryItemSinkVftable;     // 0x0d0
    const void* componentFavoriteSinkVftable; // 0x0d8
    const void* difficultySinkVftable;        // 0x0e0
    unsigned char inventoryObjectSlot[8];     // 0x0e8
    C0B7D0_Scatter itemEntries;        // 0x0f0
    C0B7D0_Scatter invComponents;      // 0x120
    C0B7D0_Sorted sortedItems;         // 0x150
    C0B7D0_Scatter queuedCategories;   // 0x168

    C0B7D0_Data(PipboyThrottleManager& arThrottleManager, PipboyObject& arInventoryObject);
};
#pragma pack(pop)

C0B7D0_Data::C0B7D0_Data(PipboyThrottleManager& arThrottleManager, PipboyObject& arInventoryObject) // src: PC_PDB_2019 0x140c0b7d0
    : C0B7D0_Base(arThrottleManager, arInventoryObject)
    , dataGroupVftable(DAT_142d2a6f8)
    , inventoryListSinkVftable(DAT_142d2a720)
    , equipManagerSinkVftable(DAT_142d2a738)
    , actorValueSinkVftable(DAT_142d2a750)
    , perkEntrySinkVftable(DAT_142d2a768)
    , perkValueSinkVftable(DAT_142d2a780)
    , favoriteSinkVftable(DAT_142d2a798)
    , holotapeSinkVftable(DAT_142d2a7b0)
    , inventoryItemSinkVftable(DAT_142d2a7c8)
    , componentFavoriteSinkVftable(DAT_142d2a7e0)
    , difficultySinkVftable(DAT_142d2a7f8)
    , itemEntries(DAT_143784600)
    , invComponents(DAT_143784604)
    , sortedItems()
    , queuedCategories(DAT_1437845f8)
{
}

} // namespace
}   // namespace f4m_140c0b7d0

// @f4 0x140c0bf70
// PipboyInventoryData::DoClearData   pipboyinventorydata.cpp:524
namespace f4m_140c0bf80 {
void PipboyInventoryData_ClearAllItems(char*);
void PipboyObject_Clear(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyInventoryData_DoClearData(char* arg0)
{
    PipboyInventoryData_ClearAllItems(arg0);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0xE8));
    PipboyObject_Clear(value2);
}
}   // namespace f4m_140c0bf80

// @f4 0x140c0bfa0
// PipboyInventoryData::DoClearSink   pipboyinventorydata.cpp:533
namespace f4m_140c0bfb0 {
// src: RTTI (PipboyInventoryData, slot 3). Removes the inventory data from the
// event sources it was registered with.

struct EventSink
{
    void* vtbl;
};

struct PipboyInventoryData
{
    void*         vtbl;
    uint64_t      unk08[18];
    EventSink     sink98;        // +0x98
    EventSink     sinkA0;        // +0xA0
    EventSink     sinkA8;        // +0xA8
    EventSink     sinkB0;        // +0xB0
    EventSink     sinkB8;        // +0xB8
    EventSink     sinkC0;        // +0xC0
    EventSink     sinkC8;        // +0xC8
    EventSink     sinkD0;        // +0xD0
    EventSink     sinkD8;        // +0xD8
    EventSink     sinkE0;        // +0xE0
    void*         object;        // +0xE8
};

struct InventorySources
{
    uint8_t pad00[0x60];
    uint8_t source60[0x168];     // +0x60
    uint8_t source1C8[0x58];     // +0x1C8
    uint8_t source220[8];        // +0x220
};

extern InventorySources* pPlayer;
extern uint8_t* DAT_1459d75c8;
extern uint8_t* DAT_1458d4980;
extern uint8_t* DAT_145a5fc90;

void BSTEventSource_UnregisterSink(void* source, EventSink* sink);
void BSTEventSource_UnregisterSink_2(void* source, EventSink* sink);
void BSTEventSource_UnregisterSink_3(void* source, EventSink* sink);
void TESObjectREFR_UnregisterInventoryEventSink(InventorySources* source, EventSink* sink);
void BSTEventSource_UnregisterSink_4(void* source, EventSink* sink);
void BSTEventSource_UnregisterSink_5(void* source, EventSink* sink);
void HolotapeStateChanged_UnregisterSink(EventSink* sink);
void BGSInventoryItemEvent_UnregisterSink(EventSink* sink);
void PlayerDifficultySettingChanged_UnregisterSink(EventSink* sink);
void BSTEventSource_UnregisterSink_6(void* source, EventSink* sink);

void PipboyInventoryData_DoClearSink(PipboyInventoryData* data)
{
    if (pPlayer)
    {
        BSTEventSource_UnregisterSink(pPlayer->source220, data ? &data->sinkB0 : 0);
        BSTEventSource_UnregisterSink_2(pPlayer->source1C8, data ? &data->sinkB8 : 0);
        BSTEventSource_UnregisterSink_3(pPlayer->source60, data ? &data->sinkA8 : 0);
        TESObjectREFR_UnregisterInventoryEventSink(pPlayer, data ? &data->sink98 : 0);
    }
    BSTEventSource_UnregisterSink_4(DAT_1459d75c8 + 8, data ? &data->sinkA0 : 0);
    BSTEventSource_UnregisterSink_5(DAT_1458d4980 + 0x60, data ? &data->sinkC0 : 0);
    HolotapeStateChanged_UnregisterSink(data ? &data->sinkC8 : 0);
    BGSInventoryItemEvent_UnregisterSink(data ? &data->sinkD0 : 0);
    PlayerDifficultySettingChanged_UnregisterSink(data ? &data->sinkE0 : 0);
    if (DAT_145a5fc90)
        BSTEventSource_UnregisterSink_6(DAT_145a5fc90 + 0x38, data ? &data->sinkD8 : 0);
}
}   // namespace f4m_140c0bfb0

// @f4 0x140c0c0e0
// PipboyInventoryData::QCurrentSort   pipboyinventorydata.cpp:1276
namespace f4m_140c0c0f0 {
// mov eax, dword ptr [rip -> DAT_145a69310]. // src: reasoned name

extern "C" { extern int DAT_145a69310; }

int PipboyInventoryData_QCurrentSort(void)
{
    return DAT_145a69310;
}
}   // namespace f4m_140c0c0f0

// @f4 0x140c0c250
// PipboyInventoryData::GetIndexFromObjectID   pipboyinventorydata.cpp:1372
namespace f4m_140c0c260 {
// addr: 0x140c0c260
// src: public symbol name, PC_PDB_2019 0x140c0c260

struct PipboyValue_140c0c260;

// PipboyValue::GetId
extern "C" unsigned int PipboyValue_GetId(const PipboyValue_140c0c260* self);

struct Iter_140c0c260
{
    PipboyValue_140c0c260** p;
    Iter_140c0c260(PipboyValue_140c0c260** q) : p(q) {}
    Iter_140c0c260(unsigned int n, PipboyValue_140c0c260** q) : p(!n ? 0 : q + n) {}
    ~Iter_140c0c260() {}
    bool operator!=(const Iter_140c0c260& o) const { return p != o.p; }
    Iter_140c0c260& operator++() { ++p; return *this; }
    PipboyValue_140c0c260* operator*() const { return *p; }
};

struct SortedItems_140c0c260
{
    PipboyValue_140c0c260** data;
    unsigned int cap;
    unsigned int pad2[1];
    unsigned int size;

    Iter_140c0c260 begin() const { return Iter_140c0c260(size ? data : 0); }
    Iter_140c0c260 end() const { return Iter_140c0c260(size ? data + size : 0); }
};

class PipboyInventoryData_140c0c260
{
public:
    unsigned int PipboyInventoryData_GetIndexFromObjectID(unsigned int aValueID) const;

    unsigned char m_bases[0x150];
    SortedItems_140c0c260 m_sortedItems;
};

unsigned int PipboyInventoryData_140c0c260::PipboyInventoryData_GetIndexFromObjectID(unsigned int aValueID) const
{
    unsigned int index = 0;
    bool found = false;

    for (Iter_140c0c260 it(!m_sortedItems.size ? 0 : m_sortedItems.data); !found && it != Iter_140c0c260(m_sortedItems.size, m_sortedItems.data); ++it)
    {
        if (PipboyValue_GetId(*it) == aValueID)
            found = true;
        else
            ++index;
    }

    return found ? index : 0xFFFFFFFF;
}
}   // namespace f4m_140c0c260

// @f4 0x140c0c320
// PipboyInventoryData::QInventoryVersion   pipboyinventorydata.cpp:2696
namespace f4m_140c0c330 {
// src: PC_PDB_2019 0x140c0c330

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern "C" BSFixedString PipboyInventoryData_VersionKeySC;  // the "version" member name

class PipboyValue {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void SetDirty();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            SetDirty();
        }
    }
    char pad08[0x10];
    T Value;  // 0x18
};

class PipboyObject {
public:
    struct Entry {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x24];
    unsigned int uiCapacity;  // 0x24
    char pad28[0x8];
    Entry* pSentinel;  // 0x30
    char pad38[0x8];
    Entry* pEntries;  // 0x40
};

class PipboyInventoryData {
public:
    const unsigned int QInventoryVersion() const;

    char pad00[0xE8];
    PipboyObject& rInventoryObject;  // 0xE8
};

const unsigned int PipboyInventoryData::QInventoryVersion() const
{
    PipboyValue* pValue = 0;
    rInventoryObject.GetMember(PipboyInventoryData_VersionKeySC, pValue);
    PipboyPrimitiveValue<unsigned int>* pVersion = static_cast<PipboyPrimitiveValue<unsigned int>*>(pValue);
    unsigned int uiVersion = 0;
    if (pVersion) {
        uiVersion = pVersion->Value;
    }
    return uiVersion;
}
}   // namespace f4m_140c0c330

// @f4 0x140c0c3c0
// PipboyInventoryData::RepopulateItemCards   pipboyinventorydata.cpp:2785
namespace f4m_140c0c3d0 {
// src: PC_PDB_2019 0x140c0c3d0 (PipboyInventoryData::RepopulateItemCards)

struct Data_140c0c3d0;

struct Elem_140c0c3d0
{
    void* first;
    void* second;
};

void PipboyDataGroup_LockDataGroup(Data_140c0c3d0* data);
void PipboyDataGroup_UnlockDataGroup(Data_140c0c3d0* data);
void BSTScatterTableKernel_NoOpFunctor(void* a, void* b);
void BSTSetBase_ForEach(void* array, Data_140c0c3d0** owner);

struct Data_140c0c3d0
{
    char pad[0x168];
    char array[0xc];            // 0x168
    uint32_t size;              // 0x174
    uint32_t count;             // 0x178
    uint32_t count2;            // 0x17c
    char pad2[0x190 - 0x180];
    Elem_140c0c3d0* elems;      // 0x190

    void PipboyInventoryData_RepopulateItemCards(bool flag);
};

void Data_140c0c3d0::PipboyInventoryData_RepopulateItemCards(bool flag)
{
    if (size - count != 0 && flag)
    {
        PipboyDataGroup_LockDataGroup(this);
        Data_140c0c3d0* self = this;
        BSTSetBase_ForEach(array, &self);
        Elem_140c0c3d0* e = elems;
        if (e)
        {
            int32_t n = size;
            if (n)
            {
                do
                {
                    --n;
                    if (e->second)
                    {
                        BSTScatterTableKernel_NoOpFunctor(e, e);
                        e->second = 0;
                    }
                    ++e;
                } while (n != 0);
            }
        }
        else
            size = 0;
        count = size;
        count2 = size;
        PipboyDataGroup_UnlockDataGroup(this);
    }
}
}   // namespace f4m_140c0c3d0

// @f4 0x140c0ce00
// PipboyInventoryData::GetAbbrev   pipboyinventorydata.cpp:1528
namespace f4m_140c0ce10 {
struct ActorValueInfo;
struct ActorValue;
struct EffectSetting;

struct EffectItemData
{
    uint8_t data[0x10];
};

struct TESCondition
{
    uint8_t data[8];
};

struct EffectItem
{
    EffectItemData data;
    EffectSetting* pEffectSetting;
    float fRawCost;
    TESCondition Conditions;
};

struct BSStringT
{
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

struct BSString;

struct PipboyInventoryData
{
    static void GetAbbrev(EffectItem const* apEffect, BSStringT& arOutAbbrev);
};

extern char DAT_142c4bb83;
extern const char* DAT_143731180;

void BSStringT_Set(void* str, const char* text, size_t length);
void* BSTSingletonImplicit_QInstance();
int BSStringT_SPrintF(void* str, const char* format, ...);
const char* ActorValueInfo_GetActorValueName(void* info);
const char* ActorValueInfo_QAbbreviation(void* info);

// src: PC_PDB_2019 0x140c0ce10
void PipboyInventoryData::GetAbbrev(EffectItem const* apEffect, BSStringT& arOutAbbrev)
{
    BSStringT_Set(&arOutAbbrev, &DAT_142c4bb83, 0);
    void* effectData = *(void**)((uint8_t*)apEffect + 0x10);
    void* info = *(void**)((uint8_t*)effectData + 0xd8);
    if (info == 0)
        return;
    if (ActorValueInfo_QAbbreviation(info) != 0)
    {
        void* effect = *(void**)((uint8_t*)apEffect + 0x10);
        if (*(uint32_t*)((uint8_t*)effect + 0xd0) == 0x22)
        {
            void* value = *(void**)((uint8_t*)effect + 0xd8);
            void* instance = BSTSingletonImplicit_QInstance();
            if (*(void**)((uint8_t*)instance + 0xd8) == value)
            {
                const char* format = DAT_143731180;
                const char* abbrev = ActorValueInfo_QAbbreviation(info);
                BSStringT_SPrintF(&arOutAbbrev, format, abbrev);
                return;
            }
            effect = *(void**)((uint8_t*)apEffect + 0x10);
            value = *(void**)((uint8_t*)effect + 0xd8);
            instance = BSTSingletonImplicit_QInstance();
            if (*(void**)((uint8_t*)instance + 8) == value)
            {
                const char* format = DAT_143731180;
                const char* abbrev = ActorValueInfo_QAbbreviation(info);
                BSStringT_SPrintF(&arOutAbbrev, format, abbrev);
                return;
            }
        }
        const char* abbrev = ActorValueInfo_QAbbreviation(info);
        BSStringT_Set(&arOutAbbrev, abbrev, 0);
        return;
    }
    const char* name = ActorValueInfo_GetActorValueName(info);
    BSStringT_Set(&arOutAbbrev, name, 0);
}
}   // namespace f4m_140c0ce10

// @f4 0x140c0cf00
// PipboyInventoryData::ProcessEvent   pipboyinventorydata.cpp:2402
namespace f4m_140c0cf10 {
// src: RTTI (PipboyInventoryData, event sink at +0x98). Under the data's lock,
// handles a change of the player's inventory: rebuilds everything, or adds,
// updates or removes the changed item.

struct InventoryItem
{
    uint8_t pad00[0x24];
    uint16_t flags;              // +0x24
};

struct InventoryChangeEvent
{
    uint16_t type;
    uint16_t pad02;
    uint32_t ownerID;            // +0x04
    void*    object;             // +0x08
    uint32_t unk10;
    uint32_t itemID;             // +0x14
};

struct PipboyInventoryData;

extern uint32_t hPlayer;
extern void* pPlayer;
void PipboyDataGroup_LockDataGroup(PipboyInventoryData* data);
void PipboyDataGroup_UnlockDataGroup(PipboyInventoryData* data);
void PipboyInventoryData_ClearAllItems(PipboyInventoryData* data);
void PipboyInventoryData_IncrementVersion(PipboyInventoryData* data);
void* TESObjectREFR_GetInventoryItem(void* player, void* object);
InventoryItem* BGSInventoryItem_GetStackAt(void* list, uint32_t id);
bool InventoryUserUIUtils_IsValidItem(void* list, InventoryItem* item);
void PipboyInventoryData_RepopulateItem(PipboyInventoryData* data, void* list);
void PipboyInventoryData_RemoveItem(PipboyInventoryData* data, void* list);

struct InventoryChangeSink
{
    void* vtbl;
    int PipboyInventoryData_ProcessEvent(InventoryChangeEvent* event);
    PipboyInventoryData* Owner() { return (PipboyInventoryData*)((uint8_t*)this - 0x98); }
};

int InventoryChangeSink::PipboyInventoryData_ProcessEvent(InventoryChangeEvent* event)
{
    if (event->ownerID == hPlayer)
    {
        PipboyInventoryData* data = Owner();
        PipboyDataGroup_LockDataGroup(data);
        if (event->type == 4)
        {
            PipboyInventoryData_ClearAllItems(data);
            PipboyInventoryData_IncrementVersion(data);
        }
        else if (event->object)
        {
            void* list = TESObjectREFR_GetInventoryItem(pPlayer, event->object);
            InventoryItem* item = BGSInventoryItem_GetStackAt(list, event->itemID);
            uint16_t type = event->type;
            if (type == 3 || (item && !(bool)((item->flags >> 5) & 1)))
            {
                if (type == 2)
                {
                    if (InventoryUserUIUtils_IsValidItem(list, item))
                        PipboyInventoryData_RepopulateItem(data, list);
                }
                else if (type == 1)
                {
                    PipboyInventoryData_RepopulateItem(data, list);
                }
                else if (type == 0)
                {
                    PipboyInventoryData_RepopulateItem(data, list);
                }
                else if (type == 3)
                {
                    PipboyInventoryData_RemoveItem(data, list);
                }
            }
        }
        PipboyDataGroup_UnlockDataGroup(data);
    }
    return 0;
}
}   // namespace f4m_140c0cf10

// @f4 0x140c0cff0
// PipboyInventoryData::ProcessEvent   pipboyinventorydata.cpp:2511
namespace f4m_140c0d000 {
extern "C" void PipboyDataGroup_LockDataGroup(void* self);
extern "C" void* TESObjectREFR_GetInventoryItem(void* self);
extern "C" void PipboyInventoryData_RepopulateItem(void* self, void* arg);
extern "C" void PipboyInventoryData_PopulateComparisonInfoForSection(void* self, uint32_t arg);
extern "C" uint32_t PipboyInventoryUtils_GetPlayerUnderwearType();
extern "C" void* PipboyObject_GetMember(void* owner, const uint64_t* key);
extern "C" void PipboyInventoryData_QueueItemCardRepopulate(void* self, uint32_t arg);
extern "C" void PipboyDataGroup_UnlockDataGroup(void* self);
extern "C" uint64_t pPlayer;
extern "C" uint64_t PipboyInventoryData_UnderwearTypeKeySC;

struct Cls_140c0d000 {
    uint8_t unk00[0x48];
    void* unk48;
};

struct Arg_140c0d000 {
    uint8_t unk00[8];
    void* unk08;
    uint64_t unk10;
};

struct ScatterEntry_140c0d000 {
    void** vtbl;
    uint8_t unk08[0x10];
    uint32_t unk18;
};

extern "C" int PipboyInventoryData_ProcessEvent_2(Cls_140c0d000* self, Arg_140c0d000* arg)
{
    if (arg->unk10 == pPlayer) {
        uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0xa0;
        PipboyDataGroup_LockDataGroup(base);
        void* p = *reinterpret_cast<void**>(arg->unk08);
        uint32_t edi = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x1a);
        if (edi == 0x1d || edi == 0x2b) {
            void* r = TESObjectREFR_GetInventoryItem(reinterpret_cast<void*>(pPlayer));
            if (r != nullptr) {
                PipboyInventoryData_RepopulateItem(base, r);
            }
            PipboyInventoryData_PopulateComparisonInfoForSection(base, edi);
        }
        if (edi == 0x1d) {
            uint32_t v = PipboyInventoryUtils_GetPlayerUnderwearType();
            ScatterEntry_140c0d000* entry = static_cast<ScatterEntry_140c0d000*>(
                PipboyObject_GetMember(self->unk48, &PipboyInventoryData_UnderwearTypeKeySC));
            if (entry->unk18 != v) {
                void** vtbl = entry->vtbl;
                entry->unk18 = v;
                reinterpret_cast<void(*)(void*)>(vtbl[5])(entry);
            }
            PipboyInventoryData_QueueItemCardRepopulate(base, 0x2b);
        }
        PipboyDataGroup_UnlockDataGroup(base);
    }
    return 0;
}
}   // namespace f4m_140c0d000

// @f4 0x140c0d0d0
// PipboyInventoryData::ProcessEvent   pipboyinventorydata.cpp:2462
namespace f4m_140c0d0e0 {
void PipboyInventoryData_QueueItemCardRepopulate(char*, uint32_t);
extern uint32_t hPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyInventoryData_ProcessEvent_3(char* arg0, char* arg1)
{
    uint32_t value1 = hPlayer;
    uint32_t value2 = *reinterpret_cast<uint32_t*>(arg1);
    if (value2 == value1) {
        char* value3 = *reinterpret_cast<char**>((arg1 + 0x8));
        if (value3 != 0) {
            char* value4 = *reinterpret_cast<char**>(value3);
            uint32_t result5 = (*reinterpret_cast<uint32_t (***)(char*)>(value3))[4](value3);
            if (result5 != 1) {
                PipboyInventoryData_QueueItemCardRepopulate((arg0 - 0xB0), 0x2B);
                PipboyInventoryData_QueueItemCardRepopulate((arg0 - 0xB0), 0x1D);
                PipboyInventoryData_QueueItemCardRepopulate((arg0 - 0xB0), 0x30);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140c0d0e0

// @f4 0x140c0d140
// PipboyInventoryData::ProcessEvent   pipboyinventorydata.cpp:2495
namespace f4m_140c0d150 {
void PipboyInventoryData_QueueItemCardRepopulate(char*, uint32_t);
extern uint32_t hPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyInventoryData_ProcessEvent_4(char* arg0, char* arg1)
{
    uint32_t value1 = hPlayer;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x4));
    if (value2 == value1) {
        PipboyInventoryData_QueueItemCardRepopulate((arg0 - 0xB8), 0x2B);
        PipboyInventoryData_QueueItemCardRepopulate((arg0 - 0xB8), 0x1D);
        PipboyInventoryData_QueueItemCardRepopulate((arg0 - 0xB8), 0x30);
    }
    return 0;
}
}   // namespace f4m_140c0d150

// @f4 0x140c0d1a0
// PipboyInventoryData::ProcessEvent   pipboyinventorydata.cpp:2544
namespace f4m_140c0d1b0 {
void PipboyDataGroup_LockDataGroup(char*);
void PipboyDataGroup_UnlockDataGroup(char*);
void PipboyInventoryData_RepopulateItem(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyInventoryData_ProcessEvent_5(char* arg0, char* arg1)
{
    PipboyDataGroup_LockDataGroup((arg0 - 0xC0));
    char* value2 = *reinterpret_cast<char**>(arg1);
    PipboyInventoryData_RepopulateItem((arg0 - 0xC0), value2);
    PipboyDataGroup_UnlockDataGroup((arg0 - 0xC0));
    return 0;
}
}   // namespace f4m_140c0d1b0

// @f4 0x140c0d1f0
// PipboyInventoryData::ProcessEvent   pipboyinventorydata.cpp:2613
namespace f4m_140c0d200 {
void BSCRC32_GenerateCRC(uint32_t& hash, const char* key, uint32_t start);

struct BSFixedString
{
    const char* data;
};

extern BSFixedString PipboyInventoryData_HolotapeKeySC;

struct HolotapeForm
{
    uint8_t unk00[0x28];
    uint32_t flags;     // 28

    bool IsPlaying() const { return (flags >> 2) & 1; }
};

struct HolotapeInstance
{
    HolotapeForm* BGSNote_GetNoteScene();
};

struct PlayerCharacter
{
    bool PlayerCharacter_IsHolotapePlaying(bool force);

    uint8_t unk000[0xA40];
    HolotapeInstance* holotape;     // A40
};

extern PlayerCharacter* pPlayer;

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void SetDirty();

    uint64_t unk08;
    uint64_t unk10;
    bool value;     // 18
};

struct PipboyEntry
{
    const char* key;
    PipboyValue* value;
    PipboyEntry* next;
};

struct PipboyIterator
{
    PipboyIterator(PipboyEntry* e) : entry(e) {}
    PipboyEntry* entry;
};

struct PipboyMemberTable
{
    uint32_t unk00;             // 00
    uint32_t capacity;          // 04
    uint32_t free;              // 08
    uint32_t good;              // 0C
    PipboyEntry* sentinel;      // 10
    uint64_t unk18;             // 18
    PipboyEntry* entries;       // 20

    PipboyIterator Find(const BSFixedString& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key.data, 0);
        PipboyEntry* found = 0;
        if (entries)
        {
            PipboyEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key.data)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return PipboyIterator(found);
    }
};

struct PipboyObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PipboyMemberTable members;  // 20
};

struct HolotapeStateSink
{
    void* vtable;           // 00
    uint64_t unk08;         // 08
    uint64_t unk10;         // 10
    uint64_t unk18;         // 18
    PipboyObject* object;   // 20

    int PipboyInventoryData_ProcessEvent_6(const void* event, void* source);
};

inline HolotapeForm* GetHolotapeForm()
{
    HolotapeInstance* holotape = pPlayer->holotape;
    return holotape->BGSNote_GetNoteScene();
}

int HolotapeStateSink::PipboyInventoryData_ProcessEvent_6(const void*, void*)
{
    bool playing;
    if (pPlayer->holotape && pPlayer->PlayerCharacter_IsHolotapePlaying(false) && !GetHolotapeForm()->IsPlaying())
        playing = true;
    else
        playing = false;
    PipboyObject* root = object;
    PipboyValue* entry = 0;
    PipboyIterator it = root->members.Find(PipboyInventoryData_HolotapeKeySC);
    if (it.entry)
        entry = it.entry->value;
    if (entry->value != playing)
    {
        entry->value = playing;
        entry->SetDirty();
    }
    return 0;
}
}   // namespace f4m_140c0d200

// @f4 0x140c0d2e0
// PipboyInventoryData::ProcessEvent   pipboyinventorydata.cpp:2672
namespace f4m_140c0d2f0 {
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

namespace BGSInventoryItemEvent {
    struct Event {
        uint32_t hOwner;
        uint32_t hItem;
    };
}

template <class T>
class BSTEventSource {
public:
    uint64_t unk00;
};

template <class T>
class BSTEventSink {
public:
    virtual void v0();
    virtual BSEventNotifyControl ProcessEvent(const T& rEvent, BSTEventSource<T>* apSource) = 0;
};

class BGSInventoryItem {
public:
    struct Form {
        uint64_t unk00;
        uint64_t unk08;
        uint32_t unk10;
        uint32_t uiFormID;
    };
    Form* pObject;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& aHandle) const;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t aData, uint32_t aSize);
}

extern uint32_t hPlayer;
extern BGSInventoryInterface* DAT_1458d4980;

void PipboyDataGroup_LockDataGroup(void* apThis);
void PipboyDataGroup_UnlockDataGroup(void* apThis);

class PipboyDataGroup {
public:
    virtual void v0();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;
};

struct ItemEntryMap {
    struct Entry {
        uint32_t key;
        uint32_t unk04;
        void* value;
        Entry* pNext;
    };

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;

    inline Entry* GetBucket(uint32_t aHash) const {
        if (!pEntries) {
            return 0;
        }
        return &pEntries[aHash & (uiSize - 1)];
    }
};

class PipboyInventoryData
    : public PipboyDataGroup
    , public BSTEventSink<BGSInventoryItemEvent::Event>
{
public:
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    ItemEntryMap ItemEntries;

private:
    void RepopulateItem(const BGSInventoryItem* apItem);

protected:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event& rEvent, BSTEventSource<BGSInventoryItemEvent::Event>* apSource);
};

// src: PC_PDB_2019 0x140c0d2f0
BSEventNotifyControl PipboyInventoryData::ProcessEvent(const BGSInventoryItemEvent::Event& rEvent, BSTEventSource<BGSInventoryItemEvent::Event>* apSource) {
    (void)apSource;
    if (rEvent.hOwner == hPlayer) {
        PipboyDataGroup_LockDataGroup(this);
        const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(rEvent.hItem);
        if (item) {
            uint32_t key = item->pObject->uiFormID;
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, key, 0);
            ItemEntryMap::Entry* entry = ItemEntries.GetBucket(hash);
            if (entry && entry->pNext) {
                do {
                    if (entry->key == key) {
                        RepopulateItem(item);
                        break;
                    }
                    entry = entry->pNext;
                    if (!entry) {
                        break;
                    }
                } while (entry != ItemEntries.pSentinel);
            }
        }
        PipboyDataGroup_UnlockDataGroup(this);
    }
    return kContinue;
}
}   // namespace f4m_140c0d2f0

// @f4 0x140c0d750
// PipboyInventoryData::ProcessEvent   pipboyinventorydata.cpp:2479
namespace f4m_140c0d760 {
void PipboyInventoryData_QueueItemCardRepopulate(char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyInventoryData_ProcessEvent_7(char* arg0)
{
    PipboyInventoryData_QueueItemCardRepopulate((arg0 - 0xE0), 0x2B);
    PipboyInventoryData_QueueItemCardRepopulate((arg0 - 0xE0), 0x1D);
    PipboyInventoryData_QueueItemCardRepopulate((arg0 - 0xE0), 0x30);
    PipboyInventoryData_QueueItemCardRepopulate((arg0 - 0xE0), 0x2C);
    return 0;
}
}   // namespace f4m_140c0d760

// @f4 0x140c0d7a0
// PipboyInventoryData::AddItemToData   pipboyinventorydata.cpp:611
namespace f4m_140c0d7b0 {
// src: PC_PDB_2019 0x140c0d7b0

// The form whose ID keys the inventory data.
class TESForm {
public:
    uint8_t unk00[0x14];
    uint32_t formID;      // 0x14
};

class BGSInventoryItem {
public:
    class Stack;

    TESForm* form;        // 0x00
};

class BGSInventoryItem::Stack {
public:
    uint8_t unk00[0x18];
};

// A scatter table's owner.
struct Owner_140b99210 {
};

class PipboyObject : public Owner_140b99210 {
public:
    uint8_t unk00[0x10];
};

template <class T>
class PipboyPrimitiveValue {
public:
    T value;
};

class PipboyArray {
public:
    template <class T>
    PipboyPrimitiveValue<T>& CreateElement(T value);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t value, uint32_t seed);
}

void* ScatterTableFindValue_140b99210(Owner_140b99210* owner, const uint64_t& key);

extern uint64_t PipboyInventoryData_StackIDKeySC;

struct PipboyHashEntry {
    uint32_t key;              // 0x00
    uint32_t unk04;            // 0x04
    uint64_t unk08;            // 0x08
    PipboyHashEntry* next;     // 0x10
};

class PipboyHashTable {
public:
    __forceinline PipboyHashEntry* FindEntry(const BGSInventoryItem* apInventoryItem)
    {
        uint32_t key = apInventoryItem->form->formID;
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);

        if (!data)
            return 0;

        size_t index = static_cast<size_t>(mask - 1) & crc;
        PipboyHashEntry* entry = &data[index];
        if (!entry)
            return 0;
        if (!entry->next)
            return 0;

        do
        {
            if (entry->key == key)
                return entry;
            entry = entry->next;
        } while (entry && entry != end);
        return 0;
    }

    uint8_t unk000[0xfc];
    uint32_t mask;             // 0xfc
    uint8_t unk100[4];
    PipboyHashEntry* end;      // 0x108
    uint8_t unk110[8];
    PipboyHashEntry* data;     // 0x118
};

class PipboyInventoryData {
private:
    struct StackEntry {
        PipboyObject* object;      // 0x00
    };

    void AddItemToData(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack, uint32_t auiStackID);
    void CreateItemInData(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack, uint32_t auiStackID);
    StackEntry* GetMergeableStackEntry(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack);
    void UpdateMergeableData(const BGSInventoryItem::Stack* apStack, PipboyObject* apObject);

    PipboyHashTable m_HashTable;
};

void PipboyInventoryData::AddItemToData(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack, uint32_t auiStackID)
{
    if (!m_HashTable.FindEntry(apInventoryItem))
    {
        CreateItemInData(apInventoryItem, apStack, auiStackID);
        return;
    }

    m_HashTable.FindEntry(apInventoryItem);

    StackEntry* entry = GetMergeableStackEntry(apInventoryItem, apStack);
    if (!entry)
    {
        CreateItemInData(apInventoryItem, apStack, auiStackID);
        return;
    }

    PipboyArray* array = static_cast<PipboyArray*>(ScatterTableFindValue_140b99210(entry->object, PipboyInventoryData_StackIDKeySC));
    array->CreateElement(auiStackID);
    UpdateMergeableData(apStack, entry->object);
}
}   // namespace f4m_140c0d7b0

// @f4 0x140c0d8f0
// PipboyInventoryData::CreateItemInData   pipboyinventorydata.cpp:1299
namespace f4m_140c0d900 {
struct BSFixedString {
  const char *data;
};
class PipboyValue {
public:
  PipboyValue(PipboyValue *parent) throw();
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> struct PipboyPrimitiveValue : PipboyValue {
  __forceinline PipboyPrimitiveValue(PipboyValue *owner, T initial) throw()
      : PipboyValue(owner), value(initial) {}
  void Set(T v) {
    if (value != v) {
      value = v;
      ValueChanged();
    }
  }
  T value;
};
struct PipboyObject : PipboyValue {};
class PipboyArray : public PipboyValue {
public:
  PipboyArray(PipboyValue *owner);
};


extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);
struct MemberEntry {
  const char *key;
  PipboyValue *value;
  MemberEntry *next;
};
struct MemberMap {
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  MemberEntry *sentinel;
  void *allocator;
  MemberEntry *entries;
  __forceinline MemberEntry *Find(const BSFixedString &key) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, (unsigned __int64)key.data, 0);
    MemberEntry *match = 0;
    if (entries) {
      MemberEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key.data) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline PipboyValue *Get(const BSFixedString &key) {
    PipboyValue *value = 0;
    MemberEntry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      value = e->value;
    return value;
  }
};
struct PipboyObjectBody : PipboyObject {
  MemberMap members;
};

class TESBoundObject {
public:
  char formData[0x14];
  int formID;
};
class BGSInventoryItem {
public:
  class Stack;
  TESBoundObject *object;
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned bits;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(const BSPointerHandle &h) throw() { this->bits = h.bits; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class TESObjectREFR {
public:
  ObjectHandle GetHandle() throw();
};
namespace InventoryInterface {
class Handle {
public:
  Handle(ObjectHandle, TESBoundObject *) throw();
  unsigned id;
};
} // namespace InventoryInterface
extern TESObjectREFR *pPlayer;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
static __forceinline void *Allocate(size_t bytes) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState((char *)&DAT_1438cc980, &DAT_1438cce00);
  return DAT_1438cc980.Allocate(bytes, 0, false);
}
struct StackEntry {
  PipboyObject *object;
  InventoryInterface::Handle handle;
  StackEntry(ObjectHandle owner, TESBoundObject *obj) throw()
      : object(0), handle(owner, obj) {}
};
struct ItemEntry {
  void *first;
  ItemEntry() throw() : first(0) {}
};
extern bool BSTList_AddBack(ItemEntry *, StackEntry *const &) throw();
struct ItemSlot {
  int key;
  ItemEntry *value;
  ItemSlot *next;
};
class ItemKernel;
struct PreviousValueHandler {};
extern bool BSTScatterTableKernel_SetAt(ItemKernel *, ItemSlot *, unsigned, const int &,
                          ItemEntry *const &, PreviousValueHandler &) throw();
extern void BSTScatterTableBase_Rehash(ItemKernel *) throw();
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned) throw();
class ItemKernel {
public:
  unsigned flags, capacity, freeCount, lastFree;
  ItemSlot *sentinel;
  void *allocator;
  ItemSlot *entries;
  __forceinline ItemSlot *Find(int key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    ItemSlot *match = 0;
    if (entries) {
      ItemSlot *slot = entries + (hash & (capacity - 1));
      if (slot && slot->next) {
        do {
          if (slot->key == key) {
            match = slot;
            break;
          }
          slot = slot->next;
        } while (slot && slot != sentinel);
      }
    }
    return match;
  }
  __forceinline void SetAt(const int &key, ItemEntry *const &value) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    unsigned hashValue = hash;
    PreviousValueHandler handler;
    while (!BSTScatterTableKernel_SetAt(this, entries, hashValue, key, value, handler))
      BSTScatterTableBase_Rehash(this);
  }
};
extern char DAT_145a69310;
extern int ItemEntrySorter_op_call(void *, PipboyObject *, PipboyObject *) throw();
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          void *, unsigned, unsigned, unsigned) throw();
class SortedObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  static __forceinline int Compare(PipboyObject *const &lhs,
                                   PipboyObject *const &rhs) {
    return ItemEntrySorter_op_call(&DAT_145a69310, lhs, rhs);
  }
  __forceinline int InsertSorted(PipboyObject *const &value) {
    int index = -1;
    if (!size)
      index = 0;
    else {
      int low = 0, high = size - 1;
      while (low <= high && index == -1) {
        int mid = low + ((high - low) >> 1);
        int result = Compare(
            value,
            static_cast<PipboyObject **>(data)[static_cast<unsigned>(mid)]);
        if (result > 0)
          low = mid + 1;
        else if (result < 0)
          high = mid - 1;
        else
          index = mid;
      }
      if (index == -1)
        index = low;
    }
    if (index != -1) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(this);
      if (BSTArrayBase_InsertUninitialized(this, f, data, capacity, index, sizeof(value)))
        new (static_cast<PipboyObject **>(data) + static_cast<unsigned>(index))
            PipboyObject *(value);
    }
    return index;
  }
};
class PipboyInventoryData {
  char dataGroup[0xe8];
  PipboyObjectBody *rInventoryObject;
  void *itemTableState;
  ItemKernel ItemEntries;
  char InvComponents[0x30];
  SortedObjectArray SortedItems;
  void CreateItemInData(const BGSInventoryItem *,
                        const BGSInventoryItem::Stack *, unsigned);
};
extern PipboyArray *PipboyInventoryData_RetrievePipboyArrayFromItem(PipboyInventoryData *,
                                  const BGSInventoryItem *) throw();
extern PipboyObject &PipboyArray_CreateElement(PipboyArray *) throw();
extern void PipboyInventoryData_AddComponents(PipboyInventoryData *,
                          const BGSInventoryItem *) throw();
extern void PipboyInventoryData_InitializeItem(PipboyInventoryData *, const BGSInventoryItem *,
                          const BGSInventoryItem::Stack *, PipboyObject *,
                          const unsigned &, unsigned) throw();
extern unsigned PipboyValue_GetId(const PipboyValue *) throw();
extern void PipboyArray_InsertElement(PipboyArray *, PipboyValue *, int) throw();
extern BSFixedString PipboyInventoryData_SortedIDSKeySC, PipboyInventoryData_StimpakIDKeySC, PipboyInventoryData_StimpakIDIsValidKeySC, PipboyInventoryData_RadawayIDKeySC,
    PipboyInventoryData_RadawayIDIsValidKeySC;
extern TESBoundObject *DAT_1459dcbb0, *DAT_1459dcc20;
extern PipboyPrimitiveValue<unsigned> *
PipboyObject_GetPrimitiveMember(PipboyObject *, const BSFixedString &) throw();
extern PipboyPrimitiveValue<bool> *PipboyObject_GetPrimitiveMember_2(PipboyObject *,
                                                 const BSFixedString &) throw();

// src: PC_PDB_2019 0x140c0d900
void PipboyInventoryData::CreateItemInData(
    const BGSInventoryItem *apInventoryItem,
    const BGSInventoryItem::Stack *apStack, unsigned auiStackID) {
  PipboyObject *value = &PipboyArray_CreateElement(PipboyInventoryData_RetrievePipboyArrayFromItem(this, apInventoryItem));
  void *storage = Allocate(sizeof(StackEntry));
  StackEntry *pnewStackEntry =
      storage
          ? new (storage)
                StackEntry(pPlayer->GetHandle(), apInventoryItem->object)
          : 0;
  pnewStackEntry->object = value;
  int formID = apInventoryItem->object->formID;
  {
    ItemEntry *pnewItemEntry;
    bool existing;
    {
      StackEntry *listValue = pnewStackEntry;
      if (ItemEntries.Find(formID)) {
        ItemEntry *pexistingItemEntry;
        ItemSlot *slot = ItemEntries.Find(apInventoryItem->object->formID);
        if (slot)
          pexistingItemEntry = slot->value;
        BSTList_AddBack(pexistingItemEntry, listValue);
        existing = true;
      } else {
        pnewItemEntry = new (Allocate(sizeof(ItemEntry))) ItemEntry;
        BSTList_AddBack(pnewItemEntry, listValue);
        existing = false;
      }
    }
    if (!existing) {
      int key = apInventoryItem->object->formID;
      ItemEntries.SetAt(key, pnewItemEntry);
    }
  }
  PipboyInventoryData_AddComponents(this, apInventoryItem);
  PipboyInventoryData_InitializeItem(this, apInventoryItem, apStack, value,
                pnewStackEntry->handle.id, auiStackID);
  PipboyArray *array =
      static_cast<PipboyArray *>(rInventoryObject->members.Get(PipboyInventoryData_SortedIDSKeySC));
  int index = SortedItems.InsertSorted(value);
  unsigned id = PipboyValue_GetId(value);
  PipboyPrimitiveValue<unsigned> *primitive =
      new (Allocate(sizeof(PipboyPrimitiveValue<unsigned>)))
          PipboyPrimitiveValue<unsigned>(array, id);
  PipboyArray_InsertElement(array, primitive, index);
  if (apInventoryItem->object->formID == DAT_1459dcbb0->formID) {
    PipboyPrimitiveValue<unsigned> *selected =
        PipboyObject_GetPrimitiveMember(rInventoryObject, PipboyInventoryData_StimpakIDKeySC);
    selected->Set(PipboyValue_GetId(value));
    PipboyObject_GetPrimitiveMember_2(rInventoryObject, PipboyInventoryData_StimpakIDIsValidKeySC)->Set(true);
  }
  if (apInventoryItem->object->formID == DAT_1459dcc20->formID) {
    PipboyPrimitiveValue<unsigned> *selected =
        PipboyObject_GetPrimitiveMember(rInventoryObject, PipboyInventoryData_RadawayIDKeySC);
    selected->Set(PipboyValue_GetId(value));
    PipboyObject_GetPrimitiveMember_2(rInventoryObject, PipboyInventoryData_RadawayIDIsValidKeySC)->Set(true);
  }
}
}   // namespace f4m_140c0d900

// @f4 0x140c0de00
// PipboyInventoryData::AddComponents   pipboyinventorydata.cpp:638
namespace f4m_140c0de10 {
struct BGSComponent;
class PipboyInventoryData;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    T* begin() { return base.size == 0 ? 0 : (T*)data; }
    T* end() { return base.size == 0 ? 0 : (T*)data + base.size; }
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;
};

class TESBoundObject : public TESForm
{
};

typedef BSTTuple<BGSComponent*, uint32_t> ComponentEntry;

class TESObjectMISC : public TESBoundObject
{
public:
    char pad1b[0x158 - 0x1b];
    BSTArray<ComponentEntry>* pComponents;
};

class BGSInventoryItem
{
public:
    uint32_t SumStackCounts() const;

    TESBoundObject* pObject;
    void* spStackData;
};

struct lambda_7659d2c78939f22cee978fc47b83666e
{
    PipboyInventoryData* pThis;
    uint32_t* pItemCount;
    const BGSInventoryItem** ppInventoryItem;

    lambda_7659d2c78939f22cee978fc47b83666e(PipboyInventoryData* apThis, uint32_t& arItemCount, const BGSInventoryItem*& arInventoryItem)
        : pThis(apThis), pItemCount(&arItemCount), ppInventoryItem(&arInventoryItem)
    {
    }

    int operator()(const BGSComponent* apComponent, uint32_t auiCount) const;
};

template <class F>
void ForEachComponent(BSTArray<ComponentEntry>* apComponents, const F& arFunctor)
{
    if (apComponents)
    {
        ComponentEntry* it = apComponents->begin();
        ComponentEntry* last = apComponents->end();
        for (; it != last; ++it)
        {
            if (!arFunctor(it->first, it->second))
                break;
        }
    }
}

class PipboyInventoryData
{
public:
    void AddComponents(const BGSInventoryItem* apInventoryItem);
};

// src: PC_PDB_2019 0x140c0de10
void PipboyInventoryData::AddComponents(const BGSInventoryItem* apInventoryItem)
{
    if (apInventoryItem->pObject->formType == 0x23)
    {
        uint32_t itemCount = apInventoryItem->SumStackCounts();
        BSTArray<ComponentEntry>* pComponents = static_cast<TESObjectMISC*>(apInventoryItem->pObject)->pComponents;
        ForEachComponent(
            pComponents,
            lambda_7659d2c78939f22cee978fc47b83666e(this, itemCount, apInventoryItem));
    }
}
}   // namespace f4m_140c0de10

// @f4 0x140c0dea0
// PipboyInventoryData::RemoveComponents   pipboyinventorydata.cpp:680
namespace f4m_140c0deb0 {
struct BGSComponent;
class PipboyInventoryData;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    T* begin() { return base.size == 0 ? 0 : (T*)data; }
    T* end() { return base.size == 0 ? 0 : (T*)data + base.size; }
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;
};

class TESBoundObject : public TESForm
{
};

typedef BSTTuple<BGSComponent*, uint32_t> ComponentEntry;

class TESObjectMISC : public TESBoundObject
{
public:
    char pad1b[0x158 - 0x1b];
    BSTArray<ComponentEntry>* pComponents;
};

class BGSInventoryItem
{
public:
    uint32_t SumStackCounts() const;

    TESBoundObject* pObject;
    void* spStackData;
};

struct lambda_4ac3eecd5200524db0fa507f046e3eae
{
    PipboyInventoryData* pThis;
    uint32_t* pItemCount;
    const BGSInventoryItem** ppInventoryItem;

    lambda_4ac3eecd5200524db0fa507f046e3eae(PipboyInventoryData* apThis, uint32_t& arItemCount, const BGSInventoryItem*& arInventoryItem)
        : pThis(apThis), pItemCount(&arItemCount), ppInventoryItem(&arInventoryItem)
    {
    }

    int operator()(const void* apComponent, uint32_t auiCount) const;
};

template <class F>
void ForEachComponent(BSTArray<ComponentEntry>* apComponents, const F& arFunctor)
{
    if (apComponents)
    {
        ComponentEntry* it = apComponents->begin();
        ComponentEntry* last = apComponents->end();
        for (; it != last; ++it)
        {
            if (!arFunctor(it->first, it->second))
                break;
        }
    }
}

class PipboyInventoryData
{
public:
    void AddComponents_140c0deb0(const BGSInventoryItem* apInventoryItem);
};

void PipboyInventoryData::AddComponents_140c0deb0(const BGSInventoryItem* apInventoryItem)
{
    if (apInventoryItem->pObject->formType == 0x23)
    {
        uint32_t itemCount = apInventoryItem->SumStackCounts();
        BSTArray<ComponentEntry>* pComponents = static_cast<TESObjectMISC*>(apInventoryItem->pObject)->pComponents;
        ForEachComponent(
            pComponents,
            lambda_4ac3eecd5200524db0fa507f046e3eae(this, itemCount, apInventoryItem));
    }
}
}   // namespace f4m_140c0deb0

// @f4 0x140c0e4f0
// PipboyInventoryData::UpdateMergeableData   pipboyinventorydata.cpp:2103
namespace f4m_140c0e500 {
// src: PC_PDB_2019 0x140c0e500 (declaration types; members are read and written at byte offsets)

extern uint8_t PipboyInventoryData_CountKeySC[];
extern uint8_t PipboyInventoryData_FavoriteKeySC[];
int8_t ExtraDataList_GetQuickkeyIndex(uint8_t*);
uint8_t* PipboyObject_GetMember_2(uint8_t*, uint8_t*);
uint8_t* PipboyObject_GetMember(uint8_t*, uint8_t*);

void PipboyInventoryData_UpdateMergeableData(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* r0;
    uint64_t t1;
    int8_t r2;
    uint8_t* r3;
    uint64_t t4;
    if (((uint64_t)a1 != (uint64_t)0)) {
        if (((uint64_t)a2 != (uint64_t)0)) {
            r0 = PipboyObject_GetMember(a2, PipboyInventoryData_CountKeySC);
            if ((*(uint32_t*)(r0 + 0x18) != (*(uint32_t*)(a1 + 0x20) + *(uint32_t*)(r0 + 0x18)))) {
                *(uint32_t*)(r0 + 0x18) = (*(uint32_t*)(a1 + 0x20) + *(uint32_t*)(r0 + 0x18));
                ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(r0) + 0x28))(r0);
            }
            t1 = *(uint64_t*)(a1 + 0x18);
            r2 = ExtraDataList_GetQuickkeyIndex((uint8_t*)t1);
            if (((int8_t)r2 >= (int8_t)0x0)) {
                r3 = PipboyObject_GetMember_2(a2, PipboyInventoryData_FavoriteKeySC);
                if ((*(uint32_t*)(r3 + 0x18) != (uint32_t)(int32_t)(int8_t)(uint8_t)r2)) {
                    t4 = *(uint64_t*)(r3);
                    *(uint32_t*)(r3 + 0x18) = (uint32_t)(int32_t)(int8_t)(uint8_t)r2;
                    ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x28))(r3);
                    return;
                } else {
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_140c0e500

// @f4 0x140c0f450
// PipboyInventoryData::AddItemCardInfoEntry   pipboyinventorydata.cpp:1874
namespace f4m_140c0f460 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    float m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2a688[];
extern unsigned char DAT_142d2a6c0[];
extern unsigned char DAT_1438cc980[];
extern unsigned char PipboyInventoryData_ValueKeySC[];
extern unsigned char PipboyInventoryData_ValueTypeKeySC[];
void* PipboyInventoryData_BaseAddItemCardInfoEntry(void*, void*, void*);
void* PipboyObject_AddMember(void*, void*, Object*);
void* PipboyValue_ctor(Object*, void*);
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedStringCS_ctor(void*, void*, float, void*);
void* BSFixedStringCS_dtor(void*);

void* PipboyInventoryData_AddItemCardInfoEntry(void* apThis, void* apString, float aValue, void* arItemCardSection)
{
    unsigned char tmp[16];
    void* result = BSFixedStringCS_ctor(tmp, apString, aValue, arItemCardSection);
    void* result2 = PipboyInventoryData_BaseAddItemCardInfoEntry(apThis, result, arItemCardSection);
    BSFixedStringCS_dtor(tmp);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result5 = (Object*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x20, 0, 0));
    Object* value8;
    if (result5 != 0)
    {
        PipboyValue_ctor(result5, result2);
        result5->m0 = DAT_142d2a6c0;
        result5->m18 = aValue;
        value8 = result5;
    }
    else
    {
        value8 = 0;
    }
    PipboyObject_AddMember(result2, PipboyInventoryData_ValueKeySC, value8);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result9 = (Object*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x20, 0, 0));
    Object* value14;
    if (result9 != 0)
    {
        PipboyValue_ctor(result9, result2);
        (*(int*)&result9->m18) = 2;
        result9->m0 = DAT_142d2a688;
        value14 = result9;
    }
    else
    {
        value14 = 0;
    }
    PipboyObject_AddMember(result2, PipboyInventoryData_ValueTypeKeySC, value14);
    return result2;
}
}   // namespace f4m_140c0f460

// @f4 0x140c0f580
// PipboyInventoryData::AddItemCardInfoEntry   pipboyinventorydata.cpp:1889
namespace f4m_140c0f590 {
// src: reasoned - builds an unsigned primitive value node for a pipboy page.

struct Primitive
{
    char* m_vtbl;
    char m_pad[0x18 - 8];
    int m_kind;
};

void* BSFixedStringCS_ctor(void* dst, const void* src);
void BSFixedStringCS_dtor(void* slot);
void MemoryManager_UpdateInitState(void* owner, void* mode);
void PipboyValue_ctor(void* self, void* parent);
void PipboyObject_AddMember(void* self, const char* name, const void* value);
void PipboyObject_CreateMember(void* self, const char* name, const void* value);
void* PipboyInventoryData_BaseAddItemCardInfoEntry(void* self, const void* element, void* owner);

extern "C" char DAT_1438cc980[];
extern "C" int DAT_1438cce00;
extern "C" char PipboyInventoryData_ValueKeySC[];
extern "C" char PipboyInventoryData_ValueTypeKeySC[];
extern "C" char DAT_142d2a688[];

void* PipboyInventoryData_AddItemCardInfoEntry_2(void* self, const void* a, const void* b, void* owner)
{
    __int64 slotA[1];
    void* element = BSFixedStringCS_ctor(slotA, a);
    void* result = PipboyInventoryData_BaseAddItemCardInfoEntry(self, element, owner);
    BSFixedStringCS_dtor(slotA);

    __int64 slotB[1];
    void* value2 = BSFixedStringCS_ctor(slotB, b);
    PipboyObject_CreateMember(result, PipboyInventoryData_ValueKeySC, value2);
    BSFixedStringCS_dtor(slotB);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    Primitive* value = (Primitive*)((MemoryManager*)DAT_1438cc980)->Allocate(0x20, 0, false);
    if (value)
    {
        PipboyValue_ctor(value, result);
        value->m_kind = 1;
        value->m_vtbl = DAT_142d2a688;
    }
    else
    {
        value = 0;
    }

    PipboyObject_AddMember(result, PipboyInventoryData_ValueTypeKeySC, value);
    BSFixedStringCS_dtor((void*)b);
    return result;
}
}   // namespace f4m_140c0f590

// @f4 0x140c0f8f0
// PipboyInventoryData::PopulatePaperDollSection   pipboyinventorydata.cpp:2310
namespace f4m_140c0f900 {
uint64_t PipboyObject_CreateMember_2(uint64_t, uint64_t);
uint64_t PipboyInventoryUtils_MatchesSlot(uint64_t, uint32_t);
uint64_t PipboyArray_CreateElement_2(uint64_t, uint32_t);

extern unsigned char PipboyInventoryData_PaperdollKeySC[];

void PipboyInventoryData_PopulatePaperDollSection(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg2 == 0) {
        return;
    } else {
        const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
        if (value101 == 0) {
            return;
        } else {
            const uint8_t value211 = *reinterpret_cast<const uint8_t*>(value101 + 0x1a);
            if (value211 != 0x1d) {
                return;
            } else {
                const uint64_t callResult471 = PipboyObject_CreateMember_2(arg3, reinterpret_cast<uintptr_t>(PipboyInventoryData_PaperdollKeySC));
                uint32_t loopValue1 = 0;
                for (;;) {
                    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg2);
                    const uint64_t callResult691 = PipboyInventoryUtils_MatchesSlot(value641, loopValue1);
                    PipboyArray_CreateElement_2(callResult471, static_cast<uint32_t>(static_cast<uint8_t>(callResult691)));
                    loopValue1 = (loopValue1 + 1);
                    if (loopValue1 < 9) {
                        continue;
                    } else {
                        return;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140c0f900

// @f4 0x140c10360
// PipboyInventoryData::GetMergeableStackEntry   pipboyinventorydata.cpp:2286
namespace f4m_140c10370 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue) throw();
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                 unsigned int aInitialValue) throw();
}

class BSFixedString {
public:
  const char *data;
};

__forceinline void HashKey(unsigned &hash, int key) {
  BSCRC32::GenerateCRC(hash, (unsigned)key, 0);
}
__forceinline void HashKey(unsigned &hash, const BSFixedString &key) {
  BSCRC32::GenerateCRC(hash, (unsigned __int64)key.data, 0);
}
__forceinline bool KeyEquals(int a, int b) { return a == b; }
__forceinline bool KeyEquals(const BSFixedString &a, const BSFixedString &b) {
  return a.data == b.data;
}

template <class Key, class Value> struct ScatterTable {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const Key &key) const {
    unsigned hash;
    HashKey(hash, key);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (KeyEquals(e->key, key)) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const Key &key, Value &output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};

struct PipboyValue {
  void *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
};
struct PipboyArray : PipboyValue {
  PipboyValue **data;
};
struct PipboyObject : PipboyValue {
  ScatterTable<BSFixedString, PipboyValue *> MemberMap;
  template <class T> __forceinline T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
extern BSFixedString PipboyInventoryData_StackIDKeySC;

class TESForm {
public:
  char formHeader[0x14];
  unsigned formID;
};

class BGSInventoryItem {
public:
  class Stack;
  TESForm *object;
  const Stack *GetStackAt(unsigned auiIndex) const throw();
};

class PipboyInventoryData {
public:
  struct StackEntry {
    PipboyObject *object;
  };
  struct StackList {
    struct Node {
      Node *next;
      Node *prev;
      StackEntry *value;
    };
    struct iterator {
      Node *node;
      bool operator!=(const iterator &arRhs) const {
        return node != arRhs.node;
      }
      void operator++() { node = node->next; }
      StackEntry *operator*() const { return node->value; }
    };
    Node *head;
    iterator begin() const {
      iterator it = {head ? head->next : 0};
      return it;
    }
    iterator end() const {
      iterator it = {head};
      return it;
    }
  };
  struct ItemEntry {
    StackList Stacks;
  };

private:
  StackEntry *GetMergeableStackEntry(const BGSInventoryItem *apInventoryItem,
                                     const BGSInventoryItem::Stack *apStack);
  bool IsUIMergeableStack(const BGSInventoryItem::Stack *apStack1,
                          const BGSInventoryItem::Stack *apStack2) const
      throw();
  char dataGroupAndSinks[0xe8];
  PipboyObject &rInventoryObject;
  ScatterTable<int, ItemEntry *> ItemEntries;
};

// src: PC_PDB_2019 0x140c10370
PipboyInventoryData::StackEntry *PipboyInventoryData::GetMergeableStackEntry(
    const BGSInventoryItem *apInventoryItem,
    const BGSInventoryItem::Stack *apStack) {
  ItemEntry *pItemEntry;
  if (ItemEntries.GetAt(apInventoryItem->object->formID, pItemEntry)) {
    for (StackList::iterator it = pItemEntry->Stacks.begin();
         it != pItemEntry->Stacks.end(); ++it) {
      StackEntry *pStackEntry = *it;
      PipboyArray *pStackIDs =
          pStackEntry->object->Get<PipboyArray>(PipboyInventoryData_StackIDKeySC);
      unsigned uiStackID =
          static_cast<PipboyUInt *>(pStackIDs->data[0])->value;
      if (IsUIMergeableStack(apInventoryItem->GetStackAt(uiStackID), apStack))
        return pStackEntry;
    }
  }
  return 0;
}
}   // namespace f4m_140c10370

// @f4 0x140c104f0
// PipboyInventoryData::IsUIMergeableStack   pipboyinventorydata.cpp:2379
namespace f4m_140c10500 {
extern "C" int ExtraDataList_ItemsInList(void* self);
extern "C" bool ExtraDataList_CompareListForUI(void* a, void* b);

struct Cls_140c10500 {
    uint8_t unk00[0x18];
    void* unk18;
};

extern "C" bool PipboyInventoryData_IsUIMergeableStack(Cls_140c10500* self, Cls_140c10500* a, Cls_140c10500* b)
{
    if (a == nullptr || b == nullptr) {
        return false;
    }
    void* pa = a->unk18;
    int ebp;
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pa) + 8) == nullptr) {
        ebp = 0;
    } else {
        ebp = ExtraDataList_ItemsInList(pa);
    }
    void* pb = b->unk18;
    int ebx;
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pb) + 8) == nullptr) {
        ebx = 0;
    } else {
        ebx = ExtraDataList_ItemsInList(pb);
    }
    if (ebp != 0 || ebx != 0) {
        if (ExtraDataList_CompareListForUI(a->unk18, b->unk18)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140c10500

// @f4 0x140c10b50
// PipboyInventoryData::RepopulateItem   pipboyinventorydata.cpp:2005
namespace f4m_140c10b60 {
struct PipboyValue;
struct ValueMethods {
  void (*base[5])();
  void (*Changed)(PipboyValue *) throw();
};
struct PipboyValue {
  ValueMethods *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
  void Set(unsigned next) throw() {
    if (value != next) {
      value = next;
      methods->Changed(this);
    }
  }
};
class BSFixedStringCS {
public:
  const char *data;
  BSFixedStringCS(const BSFixedStringCS &) throw();
  BSFixedStringCS(const char *) throw();
  BSFixedStringCS& operator=(const BSFixedStringCS&) throw();
  ~BSFixedStringCS() throw();
};
struct PipboyString : PipboyValue {
  BSFixedStringCS value;
  void Set(BSFixedStringCS replacement) throw() {
    if (value.data != replacement.data) {
      value = replacement;
      methods->Changed(this);
    }
  }
};
extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue) throw();
class BSFixedString {
public:
  BSFixedString(const char*) throw();
  ~BSFixedString() throw();
  const char *data;
};
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, (unsigned __int64)key.data, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.data == key.data) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const BSFixedString &key,
                           PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> __forceinline T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
struct PipboyArray : PipboyValue {
  PipboyValue **data;
  PipboyObject* GetObject(unsigned index) const { return static_cast<PipboyObject*>(data[index]); }
};
struct TESBoundObject {
  char formHeader[0x1a];
  unsigned char formType;
};
struct BGSLocalizedString { const char* data; };
struct TESAmmo : TESBoundObject {
  char formData[0x178 - sizeof(TESBoundObject)];
  BGSLocalizedString shortDesc;
};
struct PlayerCharacter {
  char playerData[0xd80];
  void* weaponAmmoRef;
};
extern PlayerCharacter* pPlayer;
class BGSInventoryItem {
public:
  struct Stack {
    char referenceData[0x10];
    Stack* nextStack;
    void* extra;
    unsigned count;
    unsigned short flags;
    bool IsTemporary() const { return (flags >> 5) & 1; }
  };
  TESBoundObject* object;
  Stack* stackData;
  template<class Visitor> __forceinline void VisitStacks(Visitor& visit) const {
    const Stack* stack = stackData;
    bool more;
    do {
      if (!stack) break;
      more = visit(stack);
      stack = stack->nextStack;
    } while (more);
  }
};
class PipboyInventoryData {
  char dataGroupAndSinks[0xe8];
  PipboyObject& rInventoryObject;
  void RepopulateItem(const BGSInventoryItem* apInventoryItem);
  void IncrementVersion() throw();
};
struct StackEntry { PipboyObject* object; };
extern void PipboyInventoryData_RemoveItem(PipboyInventoryData*, const BGSInventoryItem*) throw();
extern bool InventoryUserUIUtils_IsValidItem_2(const BGSInventoryItem&, unsigned) throw();
extern void PipboyInventoryData_AddItemToData(PipboyInventoryData*, const BGSInventoryItem*, const BGSInventoryItem::Stack*, unsigned) throw();
extern StackEntry* PipboyInventoryData_GetMergeableStackEntry(PipboyInventoryData*, const BGSInventoryItem*, const BGSInventoryItem::Stack*) throw();
extern void PipboyInventoryData_PopulateComparisonInfoForItem(PipboyInventoryData*, int, PipboyObject*) throw();
extern int BSsprintf(char*, unsigned __int64, const char*, ...) throw();
extern unsigned PipboyArray_GetSize(const PipboyArray*) throw();
extern const char* BGSLocalizedString_QString(const BGSLocalizedString*) throw();
extern bool op_equals(const char*, const BSFixedStringCS&) throw();
extern bool TESAmmo_GetReloadsWithAmmoRef(const TESAmmo*) throw();
extern PipboyString* PipboyObject_GetMember_3(PipboyObject*, const BSFixedString&) throw();
extern BSFixedString PipboyInventoryData_ItemCardInfoKeySC, PipboyInventoryData_TextKeySC, PipboyInventoryData_ValueKeySC;

struct AddInventoryStack {
  PipboyInventoryData* self;
  const BGSInventoryItem* apInventoryItem;
  unsigned stackID, count;
  __forceinline bool operator()(const BGSInventoryItem::Stack* stack) {
    count += stack->count;
    if (!stack->IsTemporary() && InventoryUserUIUtils_IsValidItem_2(*apInventoryItem, stackID) && stack->count > 0)
      PipboyInventoryData_AddItemToData(self, apInventoryItem, stack, stackID);
    ++stackID;
    return true;
  }
};
struct RefreshComparison {
  PipboyInventoryData* self;
  const BGSInventoryItem* apInventoryItem;
  __forceinline bool operator()(const BGSInventoryItem::Stack* stack) const {
    StackEntry* entry = PipboyInventoryData_GetMergeableStackEntry(self, apInventoryItem, stack);
    if (entry)
      PipboyInventoryData_PopulateComparisonInfoForItem(self, apInventoryItem->object->formType, entry->object);
    return true;
  }
};

// src: PC_PDB_2019 0x140c10b60
void PipboyInventoryData::RepopulateItem(const BGSInventoryItem* apInventoryItem) {
  PipboyInventoryData_RemoveItem(this, apInventoryItem);
  AddInventoryStack add = {this, apInventoryItem, 0, 0};
  apInventoryItem->VisitStacks(add);
  RefreshComparison update = {this, apInventoryItem};
  apInventoryItem->VisitStacks(update);
  if (apInventoryItem->object->formType == 44) {
    char arrayKeyChar[10];
    BSsprintf(arrayKeyChar, sizeof(arrayKeyChar), "%d", 43);
    BSFixedString arrayKey(arrayKeyChar);
    PipboyArray* items = rInventoryObject.Get<PipboyArray>(arrayKey);
    const TESAmmo* ammo = static_cast<const TESAmmo*>(apInventoryItem->object);
    if (items) {
      for (unsigned i = 0; i < PipboyArray_GetSize(items); ++i) {
        PipboyObject* item = static_cast<PipboyObject*>(items->data[i]);
        PipboyArray* stats = item->Get<PipboyArray>(PipboyInventoryData_ItemCardInfoKeySC);
        for (unsigned j = 0; j < PipboyArray_GetSize(stats); ++j) {
          PipboyObject* stat = stats->GetObject(j);
          PipboyString* name = stat->Get<PipboyString>(PipboyInventoryData_TextKeySC);
          if (!name) continue;
          bool same;
          {
            BSFixedStringCS text(name->value);
            same = op_equals(BGSLocalizedString_QString(&ammo->shortDesc), text);
          }
          if (!same) continue;
          if (TESAmmo_GetReloadsWithAmmoRef(ammo) && pPlayer->weaponAmmoRef) {
            PipboyString* amount = PipboyObject_GetMember_3(stats->GetObject(j), PipboyInventoryData_ValueKeySC);
            if (amount) amount->Set("-");
          } else {
            PipboyUInt* amount = stats->GetObject(j)->Get<PipboyUInt>(PipboyInventoryData_ValueKeySC);
            if (amount) amount->Set(add.count);
          }
        }
      }
    }
  }
  IncrementVersion();
}
}   // namespace f4m_140c10b60

// @f4 0x140c10f90
// PipboyInventoryData::QueueItemCardRepopulate   pipboyinventorydata.cpp:2778
namespace f4m_140c10fa0 {
enum ENUM_FORM_ID : int;

struct QueuedRepopulateCategorySet {
    uint8_t data[0x20];
    void* sentinel;
    uint8_t tail[0x10];
};

class PipboyDataGroup {
public:
    uint8_t pad00[0x170];
    QueuedRepopulateCategorySet queuedRepopulateCategories;
};

struct NoOpPreviousValueFunctor {
};

class PipboyInventoryData : public PipboyDataGroup {
public:
    void QueueItemCardRepopulate(ENUM_FORM_ID aFormType);
};

extern "C" void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
extern "C" int BSTScatterTableKernel_SetAtIfNotPresent(QueuedRepopulateCategorySet* set, void* sentinel, unsigned int hash,
                             const ENUM_FORM_ID* key, const ENUM_FORM_ID* value, void* previous);
extern "C" void BSTScatterTableBase_Rehash_2(QueuedRepopulateCategorySet* set);

// src: PC_PDB_2019 0x140c10fa0
void PipboyInventoryData::QueueItemCardRepopulate(ENUM_FORM_ID aFormType)
{
    QueuedRepopulateCategorySet* set = &queuedRepopulateCategories;
    NoOpPreviousValueFunctor functor;
    unsigned int hashed;
    BSCRC32_GenerateCRC_2(&hashed, static_cast<unsigned int>(aFormType), 0);
    unsigned int hash = hashed;
    while (!BSTScatterTableKernel_SetAtIfNotPresent(set, set->sentinel, hash, &aFormType, &aFormType, &functor)) {
        BSTScatterTableBase_Rehash_2(set);
    }
}
}   // namespace f4m_140c10fa0

// @f4 0x140c11030
// PipboyInventoryData::IncrementVersion   pipboyinventorydata.cpp:2690
namespace f4m_140c11040 {
// src: PC_PDB_2019 0x140c11040

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern "C" BSFixedString PipboyInventoryData_VersionKeySC;  // the "version" member name

class PipboyValue {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void SetDirty();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            SetDirty();
        }
    }
    char pad08[0x10];
    T Value;  // 0x18
};

class PipboyObject {
public:
    struct Entry {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x24];
    unsigned int uiCapacity;  // 0x24
    char pad28[0x8];
    Entry* pSentinel;  // 0x30
    char pad38[0x8];
    Entry* pEntries;  // 0x40
};

class PipboyInventoryData {
    void IncrementVersion();

    char pad00[0xE8];
    PipboyObject& rInventoryObject;  // 0xE8
};

void PipboyInventoryData::IncrementVersion()
{
    PipboyValue* pValue = 0;
    rInventoryObject.GetMember(PipboyInventoryData_VersionKeySC, pValue);
    PipboyPrimitiveValue<unsigned int>* pVersion = static_cast<PipboyPrimitiveValue<unsigned int>*>(pValue);
    pVersion->SetValue(pVersion->Value + 1);
}
}   // namespace f4m_140c11040

// @f4 0x140c110d0
// PipboyInventoryData::RepopulateSortedIds   pipboyinventorydata.cpp:2084
namespace f4m_140c110e0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);  // src: PC_PDB_2019 0x141b10830
}

class PipboyArray;

// src: STRING "SortedIDS"
extern BSFixedString PipboyInventoryData_SortedIDSKeySC;

namespace BSContainer {
enum ForEachResult { kContinue, kStop };  // src: reasoned names for traversal results
}

class PipboyObject;
class PipboyValue;
class BGSComponent;

// src: PC_PDB_2019 array specialization
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor& visitor);
};

// src: reasoned names for the entry, bucket and allocator fields
template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned names for the entry, bucket and allocator fields
template <class Key, class Value, template <class, class> class Table>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    Entry* Find(const BSFixedString& key, unsigned int hash) const
    {
        Entry* found = nullptr;
        Entry* buckets = entries;
        if (buckets) {
            Entry* entry = &buckets[(capacity - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

private:
    uint64_t storageState;
    unsigned int growthState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;
    uint64_t allocatorState;
    Entry* entries;
};

// src: RTTI class and base names
class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    PipboyValue* parent;
    uint32_t id;
    uint8_t dirtyFlags;
};

class PipboyArray : public PipboyValue {
public:
    unsigned int GetSize() const;  // src: PC_PDB_2019 0x140c04260
    void RemoveElement(unsigned int index);  // src: PC_PDB_2019 0x140c04270
};

class PipboyObject : public PipboyValue {
public:
    // src: modding community, typed lookup in the object's member table
    template <class T>
    T* GetMember(const BSFixedString& key)
    {
        T* member = nullptr;
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        const auto* entry = members.Find(key, hash);
        if (entry)
            member = static_cast<T*>(entry->value);
        return member;
    }

private:
    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> members;
};

// src: PC_PDB_2019 0x140c15e70
class lambda_88d973a9abc28ee6f881faad85d12ae9 {
public:
    explicit lambda_88d973a9abc28ee6f881faad85d12ae9(PipboyArray*& sortedItems)
        : sortedItems(sortedItems)
    {}

private:
    PipboyArray*& sortedItems;
};

// src: PC_PDB_2019 base class names and offsets
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

private:
    std::aligned_storage<0x90, 8>::type groupState;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; struct PerkValueChangedEvent; }
namespace InventoryInterface { struct FavoriteChangedEvent; }
namespace HolotapeStateChanged { struct Event; }
namespace BGSInventoryItemEvent { struct Event; }
namespace FavoriteMgr_Events { struct ComponentFavoriteEvent; }
namespace PlayerDifficultySettingChanged { struct Event; }

// src: PC_PDB_2019 0x140c110e0
class PipboyInventoryData :
    public PipboyDataGroup,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public BSTEventSink<ActorEquipManagerEvent::Event>,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
    public BSTEventSink<HolotapeStateChanged::Event>,
    public BSTEventSink<BGSInventoryItemEvent::Event>,
    public BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>,
    public BSTEventSink<PlayerDifficultySettingChanged::Event> {
    struct ItemEntry;

    PipboyObject& rInventoryObject;
    BSTHashMap<int, ItemEntry*, BSTDefaultScatterTable> ItemEntries;
    BSTHashMap<const BGSComponent*, PipboyObject*, BSTDefaultScatterTable> InvComponents;
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> SortedItems;

    void IncrementVersion();  // src: PC_PDB_2019 0x140c11040
    void RepopulateSortedIds();
};

// src: PC_PDB_2019 0x140c110e0
void PipboyInventoryData::RepopulateSortedIds()
{
    PipboyArray* psortedItemsData = rInventoryObject.GetMember<PipboyArray>(PipboyInventoryData_SortedIDSKeySC);
    while (psortedItemsData->GetSize())
        psortedItemsData->RemoveElement(0);

    SortedItems.ForEach(lambda_88d973a9abc28ee6f881faad85d12ae9(psortedItemsData));
    IncrementVersion();
}
}   // namespace f4m_140c110e0

// @f4 0x140c111c0
// PipboyInventoryData::RemoveObjectFromSortData   pipboyinventorydata.cpp:1931
namespace f4m_140c111d0 {
namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& a_crc, uint64_t a_value, uint32_t a_seed);
}

// The engine's dynamic array: the heap block followed by the element count.  src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // An element pointer into the array.
    struct iterator
    {
        bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        T& operator*() const { return *ptr; }

        T* ptr;
    };

    iterator begin()
    {
        iterator it;
        it.ptr = size == 0 ? 0 : (T*)data;
        return it;
    }
    iterator end()
    {
        iterator it;
        it.ptr = size == 0 ? 0 : (T*)data + size;
        return it;
    }

    // Removes the element at the iterator.
    void erase(const iterator& a_where)
    {
        uint32_t index = (uint32_t)(a_where.ptr - (T*)data);
        if (size == 1) {
            if (data) {
                size = 0;
            }
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

// A hash map keyed by pooled strings (hashed by their data pointer).  src: reasoned name
template <class Value>
class BSTFixedStringHashMap
{
public:
    struct Entry
    {
        BSFixedString key;
        Value value;
        Entry* next;
    };

    // The entry holding the key, or null.
    const Entry* GetAt(const Entry* a_entries, uint32_t a_hash, const BSFixedString& a_key) const
    {
        const Entry* result = 0;
        if (a_entries) {
            const Entry* entry = &a_entries[a_hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == a_key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    bool GetAt(const Entry* a_entries, uint32_t a_hash, const BSFixedString& a_key, Value& a_value) const
    {
        const Entry* entry = GetAt(a_entries, a_hash, a_key);
        if (entry) {
            a_value = entry->value;
            return true;
        }
        return false;
    }

    bool GetValue(const BSFixedString& a_key, Value& a_value) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)a_key.pData, 0);
        return GetAt(entries, hash, a_key, a_value);
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

class PipboyValue
{
public:
    virtual ~PipboyValue();

    uint64_t unk08;
    uint64_t unk10;
};

class PipboyArray : public PipboyValue
{
public:
    // src: PC_PDB_2019 0x140c04270
    void RemoveElement(uint32_t aiIndex);
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const BSFixedString& a_name)
    {
        PipboyValue* value = 0;
        Members.GetValue(a_name, value);
        return static_cast<T*>(value);
    }

    BSTFixedStringHashMap<PipboyValue*> Members;
};

// PipboyInventoryData::SortedIDSKeySC
extern const BSFixedString PipboyInventoryData_SortedIDSKeySC;

class PipboyInventoryData
{
public:
    virtual ~PipboyInventoryData();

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    PipboyObject* rInventoryObject;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    BSTArray<PipboyObject*> SortedItems;



private:
    void RemoveObjectFromSortData(PipboyObject* apObjectToRemove);
};

// src: PC_PDB_2019 0x140c111d0
void PipboyInventoryData::RemoveObjectFromSortData(PipboyObject* apObjectToRemove)
{
    PipboyArray* pSortedIDs = rInventoryObject->GetMember<PipboyArray>(PipboyInventoryData_SortedIDSKeySC);
    uint32_t index = 0;
    for (BSTArray<PipboyObject*>::iterator it = SortedItems.begin(); it != SortedItems.end(); ++index, ++it) {
        if (*it == apObjectToRemove) {
            pSortedIDs->RemoveElement(index);
            SortedItems.erase(it);
            return;
        }
    }
}
}   // namespace f4m_140c111d0

// @f4 0x140c11870
// PipboyInventoryData::ClearAllItems   pipboyinventorydata.cpp:2708
namespace f4m_140c11880 {
class BGSComponent;
class PipboyObject;
struct TableId;

void TableId_Lookup(TableId*);

namespace BSCRC32 {
    void GenerateCRC(unsigned int&, unsigned __int64, unsigned int);
}

class MemoryManager {
public:
    void Deallocate(void*, bool);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char*, unsigned int*);
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

inline void FreeInventoryStorage(void* storage)
{
    MemoryManager::GetSingleton().Deallocate(storage, false);
}

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int>
struct BSTScatterTableTraits;

template <class Traits>
struct BSTScatterTableKernel {
    static void NoOpFunctor(const BGSComponent* const&, PipboyObject* const&);
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<
    const BGSComponent*, PipboyObject*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const BGSComponent*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSComponent*, PipboyObject*,
        BSTScatterTableDefaultKVStorage> >, 8> > ComponentTableKernel;

template <class Key, class Value>
struct ScatterTableMapStorage {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;

    template <class Visitor>
    void Clear(Visitor visit)
    {
        Entry* entry = entries;
        if (entry) {
            unsigned int remaining = capacity;
            while (remaining--) {
                if (entry->next) {
                    visit(entry->key, entry->value);
                    entry->next = nullptr;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeOffset = capacity;
    }

    struct Iterator {
        Entry* entry;
        Entry* end;

        Iterator() : entry(nullptr), end(nullptr) {}

        void SeekFirst(Entry* first, unsigned int capacity)
        {
            if (first) {
                entry = first;
                end = first + capacity;
            }
            while (first && entry < end && !entry->next) {
                ++entry;
            }
        }

        void operator++()
        {
            do {
                ++entry;
            } while (entry < end && !entry->next);
        }

        void GetValue(Value& value) const
        {
            if (entry) {
                value = entry->value;
            }
        }
    };


    Entry* end() const
    {
        return entries ? entries + capacity : nullptr;
    }

    Entry* Find(const Key& key, unsigned int hash) const
    {
        if (!entries) {
            return nullptr;
        }
        Entry* entry = entries + (hash & (capacity - 1));
        Entry* result = nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
        return result;
    }

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* chainEnd;
    void* allocatorData;
    Entry* entries;
};

enum ENUM_FORM_ID {
    kFormTypeScroll = 0x1a,
    kFormTypeArmor = 0x1d,
    kFormTypeBook = 0x1e,
    kFormTypeIngredient = 0x21,
    kFormTypeMisc = 0x23,
    kFormTypeWeapon = 0x2b,
    kFormTypeAmmo = 0x2c,
    kFormTypeKey = 0x2f,
    kFormTypeAlchemy = 0x30,
    kFormTypeNote = 0x32
};

class BGSInventoryItem {
public:
    class Stack;
};

template <class Key>
struct ScatterTableSetStorage {
    struct Entry {
        Key key;
        Entry* next;
    };

    template <class Visitor>
    void Clear(Visitor visit)
    {
        Entry* entry = entries;
        if (entry) {
            unsigned int remaining = capacity;
            while (remaining--) {
                if (entry->next) {
                    visit(entry->key, entry->key);
                    entry->next = nullptr;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeOffset = capacity;
    }

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* chainEnd;
    void* allocatorData;
    Entry* entries;
};

class BSFixedString {
public:
    const void* entry;

    bool operator==(const BSFixedString& other) const
    {
        return entry == other.entry;
    }
};

class PipboyArray {
public:
    void Clear();
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Visit();
    virtual void Write();
    virtual void Read();
    virtual void Reset();

private:
    unsigned char valueState[0x10];
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(T newValue)
    {
        if (value != newValue) {
            value = newValue;
            OnValueChanged();
        }
    }

protected:
    virtual void OnValueChanged();

private:
    T value;
};

class PipboyObject {
public:
    template <class T>
    T* GetMember(const BSFixedString& name)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(name.entry), 0);
        const auto* entry = members.Find(name, hash);
        return entry ? reinterpret_cast<T*>(entry->value) : nullptr;
    }

private:
    unsigned char objectState[0x20];
    ScatterTableMapStorage<BSFixedString, PipboyValue*> members;
};

extern "C" {
    extern BSFixedString PipboyInventoryData_InventoryComponentsKeySC; // InvComponents
    extern BSFixedString PipboyInventoryData_SortedIDSKeySC; // sortedIDS
    extern BSFixedString PipboyInventoryData_StimpakIDIsValidKeySC; // stimpakObjectIDIsValid
    extern BSFixedString PipboyInventoryData_RadawayIDIsValidKeySC; // radawayObjectIDIsValid

    void BSTScatterTableKernel_NoOpFunctor(const BGSInventoryItem::Stack* const&, const BGSInventoryItem::Stack* const&);
}

template <class Element>
struct BSTList {
    struct Node {
        Node* next;
        Node* previous;
        Element item;
    };

    struct Iterator {
        Node* node;

        explicit Iterator(Node* current) : node(current) {}
        bool operator!=(Iterator other) const { return node != other.node; }
        void operator++() { node = node->next; }
        const Element& operator*() const { return node->item; }
    };

    Iterator begin() const
    {
        return Iterator(sentinel ? sentinel->next : nullptr);
    }

    Iterator end() const { return Iterator(sentinel); }

    void Clear()
    {
        if (sentinel) {
            for (Node* node = sentinel->next; node != sentinel;) {
                Node* next = node->next;
                FreeInventoryStorage(node);
                node = next;
            }
            sentinel->previous = sentinel;
            sentinel->next = sentinel;
        }
    }

    ~BSTList()
    {
        Clear();
        if (sentinel) {
            FreeInventoryStorage(sentinel);
            sentinel = nullptr;
        }
    }

    Node* sentinel;
};

struct TableId {
    unsigned int index;
};

class PipboyObjectPtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class PipboyInventoryData {
public:
    struct StackEntry {
        PipboyObject* object;
        TableId stackId;

        ~StackEntry() { TableId_Lookup(&stackId); }
    };

    struct ItemEntry : BSTList<StackEntry*> {};

private:
    void ClearAllItems();
    void ClearAllItemsOnSection(ENUM_FORM_ID);

    unsigned char baseState[0xe8];
    PipboyObject* inventory;
    unsigned char inventoryState[8];
    ScatterTableMapStorage<int, ItemEntry*> items;
    unsigned char itemMapState[8];
    ScatterTableMapStorage<const BGSComponent*, PipboyObject*> components;
    PipboyObjectPtrArray sortedObjects;
    unsigned char sortState[8];
    ScatterTableSetStorage<const BGSInventoryItem::Stack*> pendingStacks;
};

// The item map's empty visitor shares the pointer-map no-op body.
extern "C" void BSTScatterTableKernel_NoOpFunctor_2(const int&, PipboyInventoryData::ItemEntry* const&);

// src: PC_PDB_2019 0x140c11880
void PipboyInventoryData::ClearAllItems()
{
    components.Clear(ComponentTableKernel::NoOpFunctor);

    sortedObjects.Clear();

    pendingStacks.Clear(BSTScatterTableKernel_NoOpFunctor);

    ScatterTableMapStorage<int, ItemEntry*>::Iterator it;
    it.SeekFirst(items.entries, items.capacity);
    for (; it.entry != items.end(); ++it) {
        ItemEntry* item;
        it.GetValue(item);
        for (auto node = item->begin(); node != item->end(); ++node) {
            if (StackEntry* stack = *node) {
                stack->~StackEntry();
                FreeInventoryStorage(stack);
            }
        }
        item->~ItemEntry();
        FreeInventoryStorage(item);
    }
    items.Clear(BSTScatterTableKernel_NoOpFunctor_2);

    if (auto* componentsArray = inventory->GetMember<PipboyArray>(PipboyInventoryData_InventoryComponentsKeySC)) {
        componentsArray->Clear();
    }
    if (auto* sortedIds = inventory->GetMember<PipboyArray>(PipboyInventoryData_SortedIDSKeySC)) {
        sortedIds->Clear();
    }
    if (auto* stimValid = inventory->GetMember<PipboyPrimitiveValue<bool> >(PipboyInventoryData_StimpakIDIsValidKeySC)) {
        stimValid->SetValue(false);
    }
    if (auto* radAwayValid = inventory->GetMember<PipboyPrimitiveValue<bool> >(PipboyInventoryData_RadawayIDIsValidKeySC)) {
        radAwayValid->SetValue(false);
    }

    ClearAllItemsOnSection(kFormTypeWeapon);
    ClearAllItemsOnSection(kFormTypeAmmo);
    ClearAllItemsOnSection(kFormTypeArmor);
    ClearAllItemsOnSection(kFormTypeNote);
    ClearAllItemsOnSection(kFormTypeAlchemy);
    ClearAllItemsOnSection(kFormTypeIngredient);
    ClearAllItemsOnSection(kFormTypeBook);
    ClearAllItemsOnSection(kFormTypeScroll);
    ClearAllItemsOnSection(kFormTypeKey);
    ClearAllItemsOnSection(kFormTypeMisc);
}
}   // namespace f4m_140c11880

// @f4 0x140c11ef0
// <lambda_e99e71c7286a6dc93dc4fbd9f73f2b40>::operator()   pipboyinventorydata.cpp:296
namespace f4m_140c11f00 {
// src: PDB 1.10.155
struct TESForm;

// src: PDB 1.10.155 (TESForm_vtbl, slot 71)
struct TESFormVtbl
{
    void* fn[71];
    unsigned int (*GetFilledSlots)(TESForm* form);
};

// src: PDB 1.10.155 (from the PDB class layout)
struct TESForm
{
    TESFormVtbl* pVtbl;                 // 0x00
    unsigned __int64 unk08;             // 0x08
    unsigned int iFormFlags;            // 0x10
    unsigned int iFormID;               // 0x14
    unsigned __int16 sInGameFormFlags;  // 0x18
    unsigned __int8 cFormType;          // 0x1a

    unsigned int GetFilledSlots()
    {
        return pVtbl->GetFilledSlots(this);
    }
};

// src: PDB 1.10.155
struct BGSInventoryItem
{
    TESForm* pObject;   // 0x00
    void* spStackData;  // 0x08
};

struct IKeywordFormBase;

// src: PDB 1.10.155 (IKeywordFormBase_vtbl)
struct IKeywordFormBaseVtbl
{
    void* dtr;
    bool (*HasKeyword)(const IKeywordFormBase* self, const TESForm* keyword, const void* instanceData);
};

// src: PDB 1.10.155
struct IKeywordFormBase
{
    IKeywordFormBaseVtbl* pVtbl;  // 0x00

    bool HasKeyword(const TESForm* keyword, const void* instanceData) const
    {
        return pVtbl->HasKeyword(this, keyword, instanceData);
    }
};

// src: PDB 1.10.155
struct BGSKeywordForm
{
    void** pComponentVtbl;          // 0x00 (BaseFormComponent)
    IKeywordFormBase keywordBase;   // 0x08
};

// Callback of the equipped-item scan; holds the captured result variable.
struct InventoryTypeCapture
{
    unsigned int* pType;
};

extern TESForm* DAT_1459dd8d0;

const BGSKeywordForm* BGSKeywordForm_GetFormAsKeywordFormConst(const TESForm* form);

// True while no equipped item has matched yet.
unsigned int lambda_e99e71c7_op_call(InventoryTypeCapture* capture, const BGSInventoryItem* item)
{
    TESForm* form = item->pObject;
    bool empty = false;
    if (item->pObject->cFormType == 0x1D && form != nullptr &&
        form->cFormType == 0x1D && (form->GetFilledSlots() & 0x7C0) != 0)
    {
        const BGSKeywordForm* keywords = BGSKeywordForm_GetFormAsKeywordFormConst(item->pObject);
        bool hasKeyword = false;
        if (keywords != nullptr)
            hasKeyword = keywords->keywordBase.HasKeyword(DAT_1459dd8d0, nullptr);
        *capture->pType = (hasKeyword != 0) + 1;
    }
    empty = *capture->pType == 0;
    return empty;
}
}   // namespace f4m_140c11f00

// @f4 0x140c121f0
// <lambda_e2ac6d63d2e2974e97823f2395422a9d>::operator()   pipboyinventorydata.cpp:405
namespace f4m_140c12200 {
struct GlobalState_140c1f290;

struct TrackedObject_140c12200
{
    uint8_t unk00[0x70];                 
    uint32_t flags;                      
};

struct SecondArg_140c12200
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    TrackedObject_140c12200* object;     
};

struct Element_140c12200
{
    int32_t key;                         
    float amount;                        
};

struct ElementArray_140c12200
{
    uint64_t unk00;                      
    Element_140c12200* items;            
    uint64_t unk10;                      
    uint32_t count;                      
};

struct Context_140c12200
{
    void* unk00;                         
    void* unk08;                         
    ElementArray_140c12200* array;       
};

extern "C" GlobalState_140c1f290* pPlayer;

void* EffectSetting_GetResistanceVariable(TrackedObject_140c12200* object);
float EffectItem_GetMagnitude(SecondArg_140c12200* arg);
void BGSEntryPoint_HandleEntryPoint(int code, void* data, void* first, void* second, float* out);
int InventoryUserUIUtils_GetDamageTypePosition(void* handle);

int lambda_e2ac6d63_op_call(Context_140c12200* context, SecondArg_140c12200* arg)
{
    TrackedObject_140c12200* object = arg->object;
    if (object != 0 && !((uint8_t)(object->flags >> 15) & 1))
    {
    void* handle = EffectSetting_GetResistanceVariable(object);
    float value = EffectItem_GetMagnitude(arg);
    BGSEntryPoint_HandleEntryPoint(0x1d, (*reinterpret_cast<void**>(&pPlayer)), context->unk00, context->unk08, &value);

    if (handle != 0 && value > 0.0f)
    {
        int match = InventoryUserUIUtils_GetDamageTypePosition(handle);
        ElementArray_140c12200* array = context->array;
        uint32_t count = array->count;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count; ++i)
        {
            if (index != 0xFFFFFFFF)
                break;
            if (match == array->items[i].key)
                index = i;
        }
        if (index != 0xFFFFFFFF)
            array->items[index].amount += value;
    }
    }
    return 1;
}
}   // namespace f4m_140c12200

// @f4 0x140c12320
// <lambda_c82a23524e89e0ca52e298ecf6a2f9d5>::operator()   pipboyinventorydata.cpp:491
namespace f4m_140c12330 {
struct RefObject_140c12330
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;
};

struct Handle_140c12330
{
    ~Handle_140c12330() throw()
    {
        RefObject_140c12330* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
    void* pad00;
    RefObject_140c12330* object;
};

struct Globals_140c12330
{
    char pad00[0xa8];
    void* valueA8;
};

struct Source_140c12330
{
    char pad00[0x20];
    void* key;
};

struct Pair_140c12330
{
    uint32_t id;
    float value;
};

struct Table_140c12330
{
    char pad00[8];
    Pair_140c12330* data;
    char pad10[8];
    uint32_t count;
};

struct Modifier_140c12330
{
    float* scale;
    float* base;
    Table_140c12330* table;
};

Handle_140c12330 BGSObjectInstance_ctor(void* source, void* extra) throw();
Globals_140c12330* BSTSingletonImplicit_QInstance() throw();
uint32_t InventoryUserUIUtils_GetDamageTypePosition_2(void* source) throw();

int lambda_c82a2352_op_call(Modifier_140c12330* self, Source_140c12330* source, int amount)
{
    Handle_140c12330 handle = BGSObjectInstance_ctor(source, 0);
    float total = (float)amount;
    void* key = source->key;
    if (key == BSTSingletonImplicit_QInstance()->valueA8)
        total += *self->base * *self->scale;
    uint32_t id = InventoryUserUIUtils_GetDamageTypePosition_2(source);
    Table_140c12330* table = self->table;
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < table->count && found == (uint32_t)-1; ++i)
    {
        if (id == table->data[i].id)
            found = i;
    }
    if (found != (uint32_t)-1)
    {
        total *= *self->base;
        table->data[found].value += total;
    }
    return 1;
}
}   // namespace f4m_140c12330

// @f4 0x140c12420
// <lambda_54ba5e51ac661bf7c867c673ae1edc29>::operator()   pipboyinventorydata.cpp:580
namespace f4m_140c12430 {
// src: PC_PDB_2019 0x140c12430

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x10];
        Stack* pNextStack;          // +0x10 (smart pointer)
        void* pExtra;               // +0x18
        unsigned int uiCount;       // +0x20
        bool IsHidden() const { return static_cast<bool>((ucFlags >> 5) & 1); }
        unsigned short ucFlags;     // +0x24
    };

    void* pObject;          // +0x00
    Stack* pStackData;      // +0x08 (smart pointer)
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, unsigned int auiStackIndex);
}

struct InventoryItemClosure;

class PipboyInventoryData
{
    friend struct InventoryItemClosure;

private:
    void AddItemToData(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack, unsigned int auiStackIndex);
};

// The item lambda of the inventory rebuild: adds every valid stack of an item.
struct InventoryItemClosure
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arInventoryItem) const;
    PipboyInventoryData* pThis;
};

BSContainer::ForEachResult InventoryItemClosure::operator()(const BGSInventoryItem& arInventoryItem) const
{
    unsigned int uiIndex = 0;
    const BGSInventoryItem::Stack* pStack = arInventoryItem.pStackData;
    bool bDone = false;
    do {
        if (pStack) {
            if (!pStack->IsHidden() && InventoryUserUIUtils::IsValidItem(arInventoryItem, uiIndex) && pStack->uiCount > 0)
                pThis->AddItemToData(&arInventoryItem, pStack, uiIndex);
            pStack = pStack->pNextStack;
            ++uiIndex;
        } else {
            bDone = true;
        }
    } while (!bDone);
    return BSContainer::kContinue;
}
}   // namespace f4m_140c12430

// @f4 0x140c124c0
// <lambda_3d2fbbf543270b37750d1a2d1c664e76>::operator()   pipboyinventorydata.cpp:583
namespace f4m_140c124d0 {
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        unsigned char pad[0x20];
        unsigned int count;
        unsigned short flags;

        bool IsFlagSet() const { return ((flags >> 5) & 1) != 0; }
    };
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& item, unsigned int index);
}

struct InventoryAddClosure;

class PipboyInventoryData
{
private:
    void AddItemToData(const BGSInventoryItem* item, const BGSInventoryItem::Stack* stack, unsigned int index);

    friend int lambda_3d2fbbf5_op_call(InventoryAddClosure* self, BGSInventoryItem::Stack* stack);
};

struct InventoryAddClosure
{
    const BGSInventoryItem* item;
    unsigned int* index;
    PipboyInventoryData** data;
};

int lambda_3d2fbbf5_op_call(InventoryAddClosure* self, BGSInventoryItem::Stack* stack)
{
    if (!stack->IsFlagSet()
        && InventoryUserUIUtils::IsValidItem(*self->item, *self->index)
        && stack->count > 0)
    {
        (*self->data)->AddItemToData(self->item, stack, *self->index);
    }
    ++(*self->index);
    return 1;
}
}   // namespace f4m_140c124d0

// @f4 0x140c12d60
// <lambda_b561313f7b826fcb73d25c44a067876e>::operator()   pipboyinventorydata.cpp:803
namespace f4m_140c12d70 {
// src: PC_PDB_2019 0x140c12d70 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c49db8[];
bool BGSInventoryItem_IsEquipped(uint8_t*, uint32_t);
uint32_t BGSInventoryItem_GetEquippedStackID(uint8_t*);
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);
uint8_t* BGSInventoryItem_GetStackAt(uint8_t*, uint32_t);
uint8_t* PipboyInventoryData_GetMergeableStackEntry(uint8_t*, uint8_t*, uint8_t*);

uint32_t lambda_b561313f_op_call(uint8_t* a0, uint8_t* a1)
{
    uint64_t l18[2];
    bool r0;
    uint32_t r1;
    uint8_t* r2;
    uint64_t t3;
    uint8_t* r4;
    uint64_t t5;
    uint32_t t6;
    uint32_t r7;
    if (((uint32_t)*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x1a) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)))) {
        r0 = BGSInventoryItem_IsEquipped(a1, 0);
        if (((uint8_t)r0 != (uint8_t)0x0)) {
            r1 = BGSInventoryItem_GetEquippedStackID(a1);
            r2 = BGSInventoryItem_GetStackAt(a1, r1);
            t3 = *(uint64_t*)(a0 + 0x8);
            r4 = PipboyInventoryData_GetMergeableStackEntry((uint8_t*)t3, a1, r2);
            if (((uint64_t)r4 != (uint64_t)0)) {
                t5 = *(uint64_t*)(a0 + 0x10);
                t6 = *(uint32_t*)((uint8_t*)(uint8_t*)t5 + 0x10);
                *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c49db8;
                *(uint64_t*)((uint8_t*)l18 + 0x8) = t5;
                r7 = BSTArrayBase_AddUninitialized((uint8_t*)(t5 + (uint64_t)0x18), ((uint8_t*)l18), t6, 8);
                if ((r7 != 0xffffffffu)) {
                    if (((*(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x8) + ((uint64_t)r7 * (uint64_t)8)) != (uint64_t)0)) {
                        *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x8) + ((uint64_t)r7 * (uint64_t)8))) = (uint64_t)r4;
                        return 1;
                    } else {
                        return 1;
                    }
                } else {
                    return 1;
                }
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_140c12d70

// @f4 0x140c12fc0
// `anonymous namespace'::GetItemCardDamageEntry   pipboyinventorydata.cpp:870
namespace f4m_140c12fd0 {
// src: PC_PDB_2019 0x140c12fd0 (`anonymous namespace'::GetItemCardDamageEntry, PipboyInventoryData.cpp)

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

// src: PC_PDB_2019 (BSFixedString, reduced to its handle)
struct PipboyMemberName
{
    bool operator==(const PipboyMemberName& other) const { return data == other.data; }
    bool operator!=(const PipboyMemberName& other) const { return data != other.data; }

    const char* data;
};

// src: symbol map (PipboyObject::GetMember<PipboyArray>, bound under this name)
struct Owner_140b99210;
void* ScatterTableFindValue_140b99210(Owner_140b99210* object, const unsigned __int64& name);

// src: symbol map (PipboyArray::GetSize, bound under this name)
struct ObjectWithValue28;
unsigned int ReadValue28(const ObjectWithValue28* object);

extern unsigned __int64 PipboyInventoryData_ItemCardInfoKeySC;    // member name of the item's damage list
extern PipboyMemberName PipboyInventoryData_DamageTypeKeySC;    // member name of a damage entry's type

class PipboyValue;

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V>)
struct PipboyMemberEntry
{
    PipboyMemberName key;       // 00
    PipboyValue* value;         // 08
    PipboyMemberEntry* pNext;   // 10
};

// src: PC_PDB_2019 (PipboyValue)
class PipboyValue
{
public:
    virtual ~PipboyValue();
};

// src: PC_PDB_2019 (PipboyPrimitiveValue<unsigned int>)
class PipboyUIntValue : public PipboyValue
{
public:
    unsigned __int64 parentLink;   // 08
    unsigned __int64 id;           // 10
    unsigned int value;            // 18
};

// src: PC_PDB_2019 (PipboyObject; MemberMap is a BSTHashMap<BSFixedString, PipboyValue*>)
class PipboyObject : public PipboyValue
{
public:
    unsigned __int64 parentLink;   // 08
    unsigned __int64 id;           // 10
    unsigned __int64 mapPad;       // 18
    unsigned int mapPad2;          // 20
    unsigned int uiSize;           // 24
    unsigned int uiFree;           // 28
    unsigned int uiLastFree;       // 2c
    PipboyMemberEntry* pSentinel;  // 30
    unsigned __int64 mapPad3;      // 38
    PipboyMemberEntry* pEntries;   // 40

    const PipboyMemberEntry* Find(const PipboyMemberName& name) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)name.data, 0);
        if (!pEntries)
            return 0;
        const PipboyMemberEntry* p = &pEntries[hash & (uiSize - 1)];
        if (!p || !p->pNext)
            return 0;
        const PipboyMemberEntry* pFound = 0;
        do
        {
            if (p->key == name)
            {
                pFound = p;
                break;
            }
            p = p->pNext;
            if (!p)
                break;
        } while (p != pSentinel);
        return pFound;
    }

    PipboyValue* GetMember(const PipboyMemberName& name) const
    {
        const PipboyMemberEntry* p = Find(name);
        return p ? p->value : 0;
    }
};

// src: PC_PDB_2019 (PipboyArray: BSTArray<PipboyValue*> elements at 0x18)
class PipboyArray : public PipboyValue
{
public:
    unsigned __int64 parentLink;   // 08
    unsigned __int64 id;           // 10
    PipboyValue** elements;        // 18
};

namespace
{
    PipboyObject* GetItemCardDamageEntry(PipboyObject* apItemObj, unsigned int aDamageType)
    {
        PipboyObject* pResult = 0;
        if (apItemObj)
        {
            PipboyArray* pDamages = static_cast<PipboyArray*>(
                ScatterTableFindValue_140b99210(reinterpret_cast<Owner_140b99210*>(apItemObj), PipboyInventoryData_ItemCardInfoKeySC));
            unsigned int i = 0;
            do
            {
                if (i >= ReadValue28(reinterpret_cast<ObjectWithValue28*>(pDamages)))
                    break;
                PipboyObject* pEntry = static_cast<PipboyObject*>(pDamages->elements[i]);
                if (pEntry)
                {
                    PipboyUIntValue* pType = static_cast<PipboyUIntValue*>(pEntry->GetMember(PipboyInventoryData_DamageTypeKeySC));
                    if (pType && pType->value == aDamageType)
                        pResult = pEntry;
                }
                ++i;
            } while (!pResult);
        }
        return pResult;
    }
}
}   // namespace f4m_140c12fd0

// @f4 0x140c13870
// <lambda_7dfd42c348e2d78f80f23427a8c5b022>::operator()   pipboyinventorydata.cpp:1658
namespace f4m_140c13880 {
// The object whose localized text is used.
struct Object
{
    unsigned char pad1a[0x1a];
    uint8_t type;             // 0x1a
};

// The owner of the destination pair.
struct Owner
{
    void* field0;             // 0x00
    void* field8;             // 0x08
};

extern "C" const char* ActorValueInfo_QAbbreviation(Object* object);
extern "C" BSFixedString* BSFixedStringCS_ctor_2(BSFixedString* string, const char* text);
extern "C" void BSFixedStringCS_dtor(BSFixedString* string);
extern "C" void PipboyInventoryData_AddItemCardInfoEntry_3(void* field0, BSFixedString* string, uint32_t flags, void* field8);

// Sends the object's localized text when it is the expected type.
extern "C" int32_t lambda_7dfd42c3_op_call(Owner* owner, Object* object, uint32_t flags)
{
    if (object != 0 && object->type == 0x62)
    {
        const char* text = ActorValueInfo_QAbbreviation(object);
        if (text != 0 && text[0] != 0)
        {
            const char* message = ActorValueInfo_QAbbreviation(object);
            BSFixedString string;
            BSFixedString* built = BSFixedStringCS_ctor_2(&string, message);
            PipboyInventoryData_AddItemCardInfoEntry_3(owner->field0, built, flags, owner->field8);
            BSFixedStringCS_dtor(&string);
        }
    }
    return 1;
}
}   // namespace f4m_140c13880

// @f4 0x140c139c0
// <lambda_4ce1469bbf66ccb13953eb18b8696bb8>::operator()   pipboyinventorydata.cpp:1709
namespace f4m_140c139d0 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142d2a618;
extern uint8_t DAT_142d2a688;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_145a5fc90;
extern uint8_t PipboyInventoryData_TextKeySC;
extern uint8_t PipboyInventoryData_CountKeySC;
extern uint8_t PipboyInventoryData_TaggedForSearchKeySC;
uint8_t * PipboyArray_CreateElement(uint8_t *);
uint8_t * PipboyObject_CreateMember(uint8_t *, uint8_t *, uint8_t *);
void PipboyObject_AddMember(uint8_t *, uint8_t *, uint8_t *);
uint8_t PipboyValue_ctor(uint8_t *, uint64_t);
bool FavoritesManager_IsComponentFavorite(uint8_t *, uint8_t *);
uint8_t * MemoryManager_Allocate(uint8_t *, uint64_t, uint32_t, bool);
void MemoryManager_UpdateInitState(char *, uint32_t *);
uint64_t BSFixedStringCS_ctor_2(uint8_t *, char *);
void BSFixedStringCS_dtor(uint8_t *);

struct Context_140c139d0 {
    uint8_t *owner;
    uint64_t lambda_4ce1469b_op_call(uint8_t *a2,uint32_t a3);
};

uint64_t Context_140c139d0::lambda_4ce1469b_op_call(uint8_t *a2,uint32_t a3)
{
    uint8_t PVar1;
    uint8_t *self;
    char *v2;
    uint8_t *v3;
    uint8_t *v4;
    uint64_t home_8;

    if ((a2 == (uint8_t *)0x0) || (a2[0x1a] != (uint8_t)0x8)) {
        a2 = (uint8_t *)0x0;
    }
    self = PipboyArray_CreateElement(owner);
    v2 = (char *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(a2 + 0x68) + 0x40)))(a2 + 0x68);
    v3 = (uint8_t *)BSFixedStringCS_ctor_2((uint8_t *)&home_8,v2);
    PipboyObject_CreateMember(self,(uint8_t *)&PipboyInventoryData_TextKeySC,v3);
    BSFixedStringCS_dtor((uint8_t *)&home_8);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((char *)(&DAT_1438cc980),(uint32_t *)&DAT_1438cce00);
    }
    v4 = MemoryManager_Allocate((uint8_t *)&DAT_1438cc980,0x20,0,false);
    if (v4 != (uint8_t *)0x0) {
        PipboyValue_ctor(v4,(uint64_t)self);
        *(uint32_t *)(v4 + 0x18) = a3;
        *(uint8_t ***)v4 = (uint8_t **)(&DAT_142d2a688);
    }
    else {
        v4 = (uint8_t *)0x0;
    }
    PipboyObject_AddMember(self,(uint8_t *)&PipboyInventoryData_CountKeySC,v4);
    PVar1 = (uint8_t)FavoritesManager_IsComponentFavorite(DAT_145a5fc90,a2);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((char *)(&DAT_1438cc980),(uint32_t *)&DAT_1438cce00);
    }
    v4 = MemoryManager_Allocate((uint8_t *)&DAT_1438cc980,0x20,0,false);
    if (v4 != (uint8_t *)0x0) {
        PipboyValue_ctor(v4,(uint64_t)self);
        v4[0x18] = PVar1;
        *(uint8_t ***)v4 = (uint8_t **)(&DAT_142d2a618);
    }
    else {
        v4 = (uint8_t *)0x0;
    }
    PipboyObject_AddMember(self,(uint8_t *)&PipboyInventoryData_TaggedForSearchKeySC,v4);
    return 1;
}
}   // namespace f4m_140c139d0

// @f4 0x140c13b60
// <lambda_5333a19a0ad5104d4ceb386ef1b49ad0>::operator()   pipboyinventorydata.cpp:1728
namespace f4m_140c13b70 {
// ---------------------------------------------------------------------------
// Types (PDB 1.10.155)
// ---------------------------------------------------------------------------
struct DynamicMemoryManagementPol
{
};

struct __declspec(align(8)) BSFixedStringCS  // src: PDB 1.10.155
{
	void* pData;
};

struct __declspec(align(8)) BSStringT : DynamicMemoryManagementPol  // src: PDB 1.10.155
{
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	unsigned int GetLength() const
	{
		if (sLen == 0xFFFF)
		{
			return (unsigned int)strlen(pString);
		}
		return sLen;
	}
};

struct TESConditionItem;  // src: PDB 1.10.155

struct TESCondition  // src: PDB 1.10.155
{
	TESConditionItem* pHead;
};

struct EffectItemData  // src: PDB 1.10.155
{
	float fMagnitude;
	int iArea;
	int iDuration;
};

struct ActorValueInfo;       // src: PDB 1.10.155
struct MagicItem;            // src: PDB 1.10.155
struct PipboyValue;          // src: PDB 1.10.155
struct PipboyObject;         // src: PDB 1.10.155
struct PipboyArray;          // src: PDB 1.10.155
struct PipboyInventoryData;  // src: PDB 1.10.155
struct TESObjectREFR;        // src: PDB 1.10.155

struct EffectSettingData  // src: PDB 1.10.155
{
	unsigned int iFlags;         // 0x00
	char pad0[0x5C];             // 0x04
	int eArchetype;              // 0x60
	ActorValueInfo* pPrimaryAV;  // 0x68
};

struct EffectSetting  // src: PDB 1.10.155
{
	char pad0[0x70];
	EffectSettingData data;  // 0x70
};

struct EffectItem  // src: PDB 1.10.155
{
	EffectItemData data;            // 0x00
	EffectSetting* pEffectSetting;  // 0x10
	float fRawCost;                 // 0x18
	TESCondition Conditions;        // 0x20
};

struct ActorValue  // src: PDB 1.10.155
{
	char pad0[0xD0];
	ActorValueInfo* pEXPERIENCE;  // 0xD0
};

// The outer locals the item-card callback captures by reference, in order.
struct ItemCardContext  // src: reasoned
{
	bool* pbIgnoreConditions;     // 0x00
	MagicItem** ppItem;           // 0x08
	float* pfHealthGain;          // 0x10
	PipboyInventoryData* pOwner;  // 0x18
	PipboyArray* pArray;          // 0x20
};

// A pipboy value that holds a bool.
struct PipboyPrimitiveValueBool  // src: reasoned
{
	void* __vftable;  // 0x00
	char pad0[0x10];  // 0x08
	bool value;       // 0x18
};

// Once the abbreviation text has been copied into the card entry its buffer is
// free, and the same storage holds the fixed string built from it.
union AbbrevStorage  // src: reasoned
{
	BSStringT text;        // 16 bytes of text
	BSFixedStringCS fixed;  // the first 8 bytes as a fixed string
};

// The array walk continues while the callback returns 1.
enum class ForEachResult : unsigned int
{
	kContinue = 1,
	kStop = 0
};

// ---------------------------------------------------------------------------
// Callees, by their real names
// ---------------------------------------------------------------------------
extern bool TESCondition_IsTrue(TESCondition* apCondition, TESObjectREFR* apTarget, TESObjectREFR* apTarget2);  // TESCondition::IsTrue
extern bool EffectSetting_CheckConditions(EffectSetting* apEffectSetting, TESObjectREFR* apTarget, TESObjectREFR* apTarget2);  // EffectSetting::CheckConditions
extern void nsStatsMenuUtils_GetEffectDisplayInfo(MagicItem* apItem, EffectItem* apEffect, float* apfMagnitude, float* apfDuration);  // nsStatsMenuUtils::GetEffectDisplayInfo
extern void* BSTSingletonImplicit_QInstance();  // BSTSingletonImplicit<ActorValue>::QInstance
extern void PipboyInventoryData_GetAbbrev(EffectItem* apEffect, BSStringT* apAbbrev);  // PipboyInventoryData::GetAbbrev
extern void EffectItem_GetDescription(EffectItem* apEffect, BSStringT* apDescription, const char* apPrefix, const char* apSuffix, float afMagnitude, float afDuration);  // EffectItem::GetDescription
extern float UIUtils_GetEffectHPGain(MagicItem* apItem, EffectItem* apEffect, float afTime);  // UIUtils::GetEffectHPGain
extern PipboyObject* PipboyInventoryData_AddItemCardInfoEntry(PipboyInventoryData* apThis, const BSFixedStringCS& arName, float afMagnitude, PipboyArray* apArray);  // PipboyInventoryData::AddItemCardInfoEntry
extern PipboyObject* PipboyInventoryData_AddItemCardInfoEntry_3(PipboyInventoryData* apThis, const BSFixedStringCS* apName, int aValue, PipboyArray* apArray);  // PipboyInventoryData::AddItemCardInfoEntry
extern void PipboyObject_CreateMember_3(PipboyObject* apThis, const BSFixedStringCS& arName, const float& arValue);  // PipboyObject::CreateMember<float>
extern void PipboyObject_CreateMember_4(PipboyObject* apThis, const BSFixedStringCS& arName, const bool& arValue);  // PipboyObject::CreateMember<bool>
extern void PipboyObject_AddMember(PipboyObject* apThis, const BSFixedStringCS& arName, PipboyValue* apValue);  // PipboyObject::AddMember
extern void PipboyValue_ctor(PipboyValue* apThis, PipboyObject* apParent);  // PipboyValue::PipboyValue
extern BSFixedStringCS* BSFixedStringCS_QEmptyString();  // BSFixedStringCS::QEmptyString
extern void* MemoryManager_Allocate(char* apBuffer, unsigned int aSize, unsigned int aFlags, bool abFlag);  // MemoryManager::Allocate
extern void MemoryManager_Deallocate(char* apBuffer, void* apBlock, unsigned int aFlags);  // MemoryManager::Deallocate
extern void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence);  // MemoryManager::UpdateInitState
extern int atexit_f(void (*pFunc)(void));  // atexit
extern void QEmptyString_2_destroy_empty();  // atexit destructor of the shared empty string
extern void BSFixedStringCS_ctor_3(BSFixedStringCS* apString);  // BSFixedStringCS::BSFixedStringCS
extern BSFixedStringCS* BSFixedStringCS_ctor_2(BSFixedStringCS* apDest, const char* apText);  // BSFixedStringCS::BSFixedStringCS
extern void BSFixedStringCS_dtor(BSFixedStringCS* apString);  // BSFixedStringCS::~BSFixedStringCS
extern void BSFixedStringCS_op_assign(BSFixedStringCS* apDest, const BSFixedStringCS* apSource);  // BSFixedStringCS::operator=

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
extern const char DAT_142c4bb83[];            // the empty string literal
extern const unsigned char DAT_142d2a618[];   // vtable of the bool pipboy value
extern char DAT_1438cc980[];                  // the memory manager's buffer
extern unsigned int DAT_1438cce00;            // its one-time init state
extern BSFixedStringCS DAT_1458d0680;         // the shared empty fixed string
extern unsigned int DAT_1458d0688;            // its one-time init guard
extern unsigned __int64 pPlayer;        // the player reference
extern BSFixedStringCS PipboyInventoryData_DurationKeySC;         // the duration key
extern BSFixedStringCS PipboyInventoryData_ShowAsPercentKeySC;         // the show-as-percent key
extern BSFixedStringCS PipboyInventoryData_ScaleWithDurationKeySC;         // the show-as-duration key
extern BSFixedStringCS PipboyInventoryData_ShowAsDescriptionKeySC;         // the show-as-description key

// <lambda_5333a19a0ad5104d4ceb386ef1b49ad0>::operator()
// src: PC_PDB_2019 0x140c13b70
// Adds the item-card line of one magic effect and adds the effect's health gain
// to the running total.
ForEachResult lambda_5333a19a_op_call(ItemCardContext* pContext, EffectItem* apItem)
{
	if (((unsigned char)(apItem->pEffectSetting->data.iFlags >> 15) & 1) != 0
		|| (!*pContext->pbIgnoreConditions
			&& (!TESCondition_IsTrue(&apItem->Conditions, (TESObjectREFR*)pPlayer, (TESObjectREFR*)pPlayer)
				|| !EffectSetting_CheckConditions(apItem->pEffectSetting, (TESObjectREFR*)pPlayer, (TESObjectREFR*)pPlayer))))
	{
		return ForEachResult::kContinue;
	}

	float magnitude = 0.0f;
	float duration = 0.0f;
	nsStatsMenuUtils_GetEffectDisplayInfo(*pContext->ppItem, apItem, &magnitude, &duration);

	BSFixedStringCS entryText;
	BSFixedStringCS_ctor_3(&entryText);
	bool bShowAsPercent = false;
	AbbrevStorage abbrevStorage;
	BSStringT& abbrev = abbrevStorage.text;
	BSFixedStringCS& builtText = abbrevStorage.fixed;
	BSStringT effectDescription;
	effectDescription.pString = nullptr;
	effectDescription.sLen = 0;
	effectDescription.sMaxLen = 0;
	abbrev.pString = nullptr;
	abbrev.sLen = 0;
	abbrev.sMaxLen = 0;

	bool bShowAsDescription = true;
	bool bShowAsDuration = apItem->pEffectSetting->data.eArchetype == 0
		&& duration > 0.0f
		&& ((unsigned char)(apItem->pEffectSetting->data.iFlags >> 1) & 1) == 0;

	PipboyInventoryData_GetAbbrev(apItem, &abbrev);

	char* pAbbrevText = abbrev.pString;
	if (abbrev.sLen != 0)
	{
		BSFixedStringCS_op_assign(&entryText, BSFixedStringCS_ctor_2(&builtText, pAbbrevText != nullptr ? pAbbrevText : ""));
		BSFixedStringCS_dtor(&builtText);
	}

	if (apItem->pEffectSetting->data.eArchetype == 0x1F)
	{
		bShowAsDescription = false;
		bShowAsPercent = true;
		bShowAsDuration = false;
	}
	else
	{
		ActorValueInfo* pPrimaryAV = apItem->pEffectSetting->data.pPrimaryAV;
		if (((ActorValue*)BSTSingletonImplicit_QInstance())->pEXPERIENCE == pPrimaryAV)
		{
			bShowAsPercent = true;
		}
		else if (entryText.pData == BSFixedStringCS_QEmptyString()->pData)
		{
			EffectItem_GetDescription(apItem, &effectDescription, "", "", magnitude, duration);
			if (effectDescription.pString != nullptr)
			{
			char cFirst = effectDescription.pString != nullptr ? effectDescription.pString[0] : 0;
			if (cFirst == '$' || effectDescription.pString[0] == '%')
			{
				bShowAsPercent = effectDescription.pString[0] == '%';
				BSFixedStringCS_op_assign(&entryText, BSFixedStringCS_ctor_2(&builtText, effectDescription.pString + 1));
				BSFixedStringCS_dtor(&builtText);
			}
			}
		}
	}

	*pContext->pfHealthGain = UIUtils_GetEffectHPGain(*pContext->ppItem, apItem, 0.0f) + *pContext->pfHealthGain;

	if ((DAT_1458d0688 & 1) == 0)
	{
		DAT_1458d0688 |= 1;
		BSFixedStringCS_ctor_2(&DAT_1458d0680, "");
		atexit_f(QEmptyString_2_destroy_empty);
	}

	if (entryText.pData != DAT_1458d0680.pData)
	{
		PipboyObject* pEntry = PipboyInventoryData_AddItemCardInfoEntry(pContext->pOwner, entryText, magnitude, pContext->pArray);
		if (bShowAsDescription)
		{
			PipboyObject_CreateMember_3(pEntry, PipboyInventoryData_DurationKeySC, duration);
		}

		if (DAT_1438cce00 != 2)
		{
			MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		}
		PipboyPrimitiveValueBool* pPercentValue = (PipboyPrimitiveValueBool*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
		if (pPercentValue != nullptr)
		{
			PipboyValue_ctor((PipboyValue*)pPercentValue, pEntry);
			pPercentValue->__vftable = (void*)DAT_142d2a618;
			pPercentValue->value = bShowAsPercent;
		}
		else
		{
			pPercentValue = nullptr;
		}
		PipboyObject_AddMember(pEntry, PipboyInventoryData_ShowAsPercentKeySC, (PipboyValue*)pPercentValue);

		if (DAT_1438cce00 != 2)
		{
			MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		}
		PipboyPrimitiveValueBool* pDurationValue = (PipboyPrimitiveValueBool*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
		if (pDurationValue != nullptr)
		{
			PipboyValue_ctor((PipboyValue*)pDurationValue, pEntry);
			pDurationValue->__vftable = (void*)DAT_142d2a618;
			pDurationValue->value = bShowAsDuration;
		}
		else
		{
			pDurationValue = nullptr;
		}
		PipboyObject_AddMember(pEntry, PipboyInventoryData_ScaleWithDurationKeySC, (PipboyValue*)pDurationValue);
	}
	else if (effectDescription.GetLength() != 0)
	{
		PipboyObject* pEntry = PipboyInventoryData_AddItemCardInfoEntry_3(pContext->pOwner,
			BSFixedStringCS_ctor_2(&builtText, effectDescription.pString != nullptr ? effectDescription.pString : ""),
			0, pContext->pArray);
		BSFixedStringCS_dtor(&builtText);
		bShowAsDescription = true;
		PipboyObject_CreateMember_4(pEntry, PipboyInventoryData_ShowAsDescriptionKeySC, bShowAsDescription);
	}

	char* pDescriptionText = effectDescription.pString;
	if (pDescriptionText != nullptr)
	{
		if (DAT_1438cce00 != 2)
		{
			MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		}
		MemoryManager_Deallocate(DAT_1438cc980, pDescriptionText, 0);
		effectDescription.pString = nullptr;
	}

	if (pAbbrevText != nullptr)
	{
		if (DAT_1438cce00 != 2)
		{
			MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		}
		MemoryManager_Deallocate(DAT_1438cc980, pAbbrevText, 0);
	}

	BSFixedStringCS_dtor(&entryText);

	return ForEachResult::kContinue;
}
}   // namespace f4m_140c13b70

// @f4 0x140c13ff0
// <lambda_21694398a247d460163b71caaa8f2437>::operator()   pipboyinventorydata.cpp:1830
namespace f4m_140c14000 {
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155

uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);  // BSTArrayBase::AddUninitialized  // src: PDB 1.10.155

// BSTArray<EffectItem*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct EffectItemArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// An effect item holds a pointer to its data-component array.  // src: PDB 1.10.155
struct EffectItem {
    EffectItemArray* data;  // +0x00
};

// The allocator callback value passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;
    void* allocator;
};

// <lambda_21694398a247d460163b71caaa8f2437>::operator()  // src: PDB 1.10.155
uint32_t lambda_21694398_op_call(EffectItem* apItem, uint64_t a2)
{
    EffectItemArray* array = apItem->data;
    uint64_t value = a2;
    const void* vtable = DAT_142c4a948;
    uint32_t capacity = array->allocator.capacity;
    AllocatorFunctor functorStorage;
    BSTArrayBase::IAllocatorFunctor* functor = reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functorStorage);
    BSTArrayBase* arrayBase = &array->base;
    uint32_t itemSize = 8;
    functorStorage.vftable = vtable;
    functorStorage.allocator = array;
    uint32_t index = BSTArrayBase_AddUninitialized(arrayBase, *functor, capacity, itemSize);
    if (index != 0xFFFFFFFFu) {
        uint64_t* slot = reinterpret_cast<uint64_t*>(array->allocator.data) + index;
        if (slot != nullptr) {
            *slot = value;
        }
    }
    return 1;
}
}   // namespace f4m_140c14000

// @f4 0x140c14090
// <lambda_2be16369557feea04d819a563e5dfc49>::operator()   pipboyinventorydata.cpp:1673
namespace f4m_140c140a0 {
extern void* pPlayer;

class Str_FUN_141b427e0
{
public:
    ~Str_FUN_141b427e0() throw();
    void* p;
};

Str_FUN_141b427e0* BSFixedStringCS_ctor_2(Str_FUN_141b427e0* self, const char* s) throw();

struct Data_140c140a0
{
    char pad[0xd8];
    void* effect;       // 0xd8
};

struct Form_140c140a0
{
    char pad[0x70];
    uint32_t flags;     // 0x70
    bool IsFlagSet() const { return (flags >> 15) & 1; }
};

struct Base_140c140a0
{
    char pad[0x10];
    Data_140c140a0* data;    // 0x10
    char pad2[8];
    char list[1];            // 0x20
    bool TESCondition_IsTrue(void* a, void* b) throw();
};

struct Ref_140c140a0
{
    char pad[0x10];
    Form_140c140a0* form;     // 0x10
    char pad2[8];
    char sub[1];               // 0x20
};

struct Ctx_140c140a0
{
    void* a;
    void* b;
};

bool TESCondition_IsTrue(void* list, void* a, void* b) throw();
bool EffectSetting_CheckConditions(Form_140c140a0* form, void* a, void* b) throw();
float EffectItem_GetMagnitude(Ref_140c140a0* r) throw();
const char* ActorValueInfo_QAbbreviation(void* effect) throw();
void PipboyInventoryData_AddItemCardInfoEntry(void* owner, Str_FUN_141b427e0* name, float v, void* ctx) throw();

struct Owner_140c140a0 { void* a; void** b; };

int lambda_2be16369_op_call(Ctx_140c140a0* self, Ref_140c140a0* ref)
{
    if (ref->form && !ref->form->IsFlagSet())
    {
        if (TESCondition_IsTrue(ref->sub, pPlayer, pPlayer) && EffectSetting_CheckConditions(ref->form, pPlayer, pPlayer))
        {
            void* effect = *(void**)((char*)ref->form + 0xd8);
            float v = EffectItem_GetMagnitude(ref);
            if (effect && v > 0.0f)
            {
                const char* n = ActorValueInfo_QAbbreviation(effect);
                if (n && *n)
                {
                    Str_FUN_141b427e0 tmp;
                    const char* nn = ActorValueInfo_QAbbreviation(effect);
                    Str_FUN_141b427e0* r = BSFixedStringCS_ctor_2(&tmp, nn);
                    PipboyInventoryData_AddItemCardInfoEntry(*(void**)self->b, r, v, self->a);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c140a0

// @f4 0x140c141a0
// <lambda_f61abdd64f98f3dd697c4165d71befde>::operator()   pipboyinventorydata.cpp:2010
namespace f4m_140c141b0 {
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        bool IsHidden() const { return (static_cast<uint8_t>(uiFlags >> 5) & 1) != 0; }

        void* vtable;
        void* pNextStack;
        void* pExtra;
        uint64_t uiReserved;
        uint32_t iCount;
        uint16_t uiFlags;
    };
};

namespace InventoryUserUIUtils
{
    bool InventoryUserUIUtils_IsValidItem_2(const BGSInventoryItem& arItem, uint32_t auiStackIndex);
}

class PipboyInventoryData
{
public:
    void PipboyInventoryData_AddItemToData(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack, uint32_t auiStackIndex);
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct AddStackFunctor
{
    uint32_t& uiTotalCount;
    const BGSInventoryItem*& pItem;
    uint32_t& uiStackIndex;
    PipboyInventoryData* pInventoryData;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack);
};

// src: PC_PDB_2019 0x140c141b0
BSContainer::ForEachResult AddStackFunctor::operator()(const BGSInventoryItem::Stack& arStack)
{
    uiTotalCount += arStack.iCount;
    if (!arStack.IsHidden() && InventoryUserUIUtils::InventoryUserUIUtils_IsValidItem_2(*pItem, uiStackIndex) && arStack.iCount > 0)
    {
        pInventoryData->PipboyInventoryData_AddItemToData(pItem, &arStack, uiStackIndex);
    }
    ++uiStackIndex;
    return BSContainer::kContinue;
}
}   // namespace f4m_140c141b0

// @f4 0x140c14240
// <lambda_c53eda144a7c6956f7c287d822f05583>::operator()   pipboyinventorydata.cpp:2025
namespace f4m_140c14250 {
extern "C" void* PipboyInventoryData_GetMergeableStackEntry(void* self, void* key, void* arg);
extern "C" void PipboyInventoryData_PopulateComparisonInfoForItem(void* self, uint8_t flag, void* key);

struct FUN_140c14250_Struct {
    void* unk00;
    void** unk08;
};

extern "C" int lambda_c53eda14_op_call(FUN_140c14250_Struct* self, void* arg)
{
    void* result = PipboyInventoryData_GetMergeableStackEntry(self->unk00, *self->unk08, arg);
    if (result != nullptr) {
        void** p = self->unk08;
        void* v = *p;
        void* inner = *static_cast<void**>(v);
        uint8_t flag = *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(inner) + 0x1A);
        PipboyInventoryData_PopulateComparisonInfoForItem(self->unk00, flag, *static_cast<void**>(result));
    }
    return 1;
}
}   // namespace f4m_140c14250

// @f4 0x140c142a0
// <lambda_88d973a9abc28ee6f881faad85d12ae9>::operator()   pipboyinventorydata.cpp:2092
namespace f4m_140c142b0 {
uint32_t PipboyValue_GetId(char*);
void PipboyArray_CreateElement_3(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_88d973a9_op_call(char* arg0, char* arg1)
{
    uint32_t result1 = PipboyValue_GetId(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = *reinterpret_cast<char**>(value2);
    PipboyArray_CreateElement_3(value3, result1);
    return 1;
}
}   // namespace f4m_140c142b0

// @f4 0x140c14690
// HC_ActorValueCausesAlchemyItemRepopulate   pipboyinventorydata.cpp:2624
namespace f4m_140c146a0 {
struct ActorValueInfo {
    uint8_t pad[0x1a];
    uint8_t code; // +0x1a
};

struct Iter {
    ActorValueInfo** p;

    ActorValueInfo* operator*() const { return *p; }
    Iter& operator++() { ++p; return *this; }
    bool operator!=(Iter const& other) const { return p != other.p; }
};

struct ValueList {
    uint8_t pad[0x20];
    ActorValueInfo** data; // +0x20
    uint32_t capacity; // +0x28
    uint32_t pad2c;
    uint32_t size; // +0x30

    bool empty() const { return size == 0; }
    Iter begin() const { Iter it; it.p = empty() ? 0 : static_cast<ActorValueInfo**>(data); return it; }
    Iter end() const { Iter it; it.p = empty() ? 0 : static_cast<ActorValueInfo**>(data) + size; return it; }
};

extern void* pPlayer;
extern ValueList* DAT_1459dde48;
int PlayerCharacter_GetDifficultyLevel(void*) throw();

bool HC_ActorValueCausesAlchemyItemRepopulate_f(ActorValueInfo const& rActorValue)
{
    if (PlayerCharacter_GetDifficultyLevel(pPlayer) == 6)
    {
        if (DAT_1459dde48 != 0)
        {
            for (ActorValueInfo* info : *DAT_1459dde48)
            {
                if (info && info->code == 0x62 && info == &rActorValue)
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140c146a0

// @f4 0x140c14770
// <lambda_5fb977fcfb2515b7176882f7d5d7e881>::operator()   pipboyinventorydata.cpp:2791
namespace f4m_140c14780 {
struct Target;
void PipboyInventoryData_RepopulateItemCardOnSection(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_5fb977fc_op_call(Target** slot)
{
    PipboyInventoryData_RepopulateItemCardOnSection(*slot);
    return 1;
}
}   // namespace f4m_140c14780

// @f4 0x140c147a0
// <lambda_e7f582ebd2b8937629901a3c3ba27875>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c147b0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_e7f582eb_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c147b0

// @f4 0x140c14820
// <lambda_7dc1a13eeb5abd71e7f11697d4cf3cc1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c14830 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7dc1a13e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c14830

// @f4 0x140c148a0
// <lambda_2d2985a7ebba382fd1400baca3c6756e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c148b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2d2985a7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c148b0

// @f4 0x140c14930
// <lambda_2655a0151428ecde198ab9f798a1fe29>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c14940 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2655a015_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c14940

// @f4 0x140c14950
// <lambda_2655a0151428ecde198ab9f798a1fe29>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c14960 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_2655a015(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c14960

// @f4 0x140c149a0
// <lambda_387be83e4aee759ffec06e32ec8b9f75>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c149b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_387be83e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c149b0

// @f4 0x140c149f0
// <lambda_387be83e4aee759ffec06e32ec8b9f75>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c14a00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_387be83e(ManagedObject* const& object)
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
}   // namespace f4m_140c14a00

// @f4 0x140c14a70
// <lambda_e58b7b7f4db673ad75c209f5a2d30275>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c14a80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c14a80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c14a80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c14a80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c14a80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_e58b7b7f_op_call(void* context, Entry140c14a80** item)
{
    EntryManager140c14a80* manager = DAT_1458cd0a0;
    Entry140c14a80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c14a80

// @f4 0x140c14ac0
// <lambda_e58b7b7f4db673ad75c209f5a2d30275>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c14ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e58b7b7f(ManagedObject* const& object)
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
}   // namespace f4m_140c14ad0

// @f4 0x140c14b80
// <lambda_de3bfc3dbd47efa01d76c5d639f3b917>::operator()   tesobjectrefr.h:1072
namespace f4m_140c14b90 {
extern "C" bool BGSInventoryItem_IsEquipped(void*, int);
extern "C" int lambda_e99e71c7_op_call(void*, void*);
int lambda_de3bfc3d_op_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped(arg2, 0)) {
        return lambda_e99e71c7_op_call(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140c14b90

// @f4 0x140c14d00
// ArrayPartitionRecursive<PipboyObject *,`anonymous namespace'::ItemEntrySorter,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140c14d10 {
class PipboyObject;

namespace {
struct ItemEntrySorter {};
}

extern int ItemEntrySorter_op_call(const void* self, PipboyObject* apP0, PipboyObject* apP1);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef PipboyObject* ItemPtr;
typedef ItemEntrySorter ItemOrder;

template <>
// src: PC_PDB_2019 0x140c14d10
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && ItemEntrySorter_op_call(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && ItemEntrySorter_op_call(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_140c14d10

// @f4 0x140c14df0
// ArrayQuickSortRecursive<PipboyObject *,`anonymous namespace'::ItemEntrySorter,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140c14e00 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140c14e00

// @f4 0x140c14e80
// BSCRC32::CRC<BGSComponent const *>   bscrc32.h:107
namespace f4m_140c14e90 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c14e90

// @f4 0x140c14ea0
// BSCRC32::CRC<BGSComponent const *>   bscrc32.h:96
namespace f4m_140c14eb0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140c14eb0

// @f4 0x140c14ec0
// BSCRC32::CRC<BGSInventoryItem::Stack const *>   bscrc32.h:107
namespace f4m_140c14ed0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_3: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_3(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c14ed0

// @f4 0x140c14ee0
// BSCRC32::CRC<BGSInventoryItem::Stack const *>   bscrc32.h:96
namespace f4m_140c14ef0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_4(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140c14ef0

// @f4 0x140c14f00
// BSCRC32::CRC<enum ENUM_FORM_ID>   bscrc32.h:107
namespace f4m_140c14f10 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_5(const uint32_t* id, int flags)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_140c14f10

// @f4 0x140c14f20
// BSCRC32::CRC<enum ENUM_FORM_ID>   bscrc32.h:88
namespace f4m_140c14f30 {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_6(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_140c14f30

// @f4 0x140c14fc0
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:606
namespace f4m_140c14fd0 {
struct ScatterTableEntry140c14fd0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140c14fd0* next;
};

struct ScatterTable140c14fd0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c14fd0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140c14fd0(ScatterTable140c14fd0* table, ScatterTableEntry140c14fd0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c14fd0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c14fd0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140c14fd0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c14fd0

// @f4 0x140c15090
// BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:606
namespace f4m_140c150a0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140c150a0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c150a0

// @f4 0x140c15250
// PipboyArray::CreateElement<unsigned int>   pipboyarray.h:158
namespace f4m_140c15260 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d2a688[];
void MemoryManager_UpdateInitState(void*, void*);
void PipboyValue_ctor(Result1*, unsigned __int64);
void PipboyArray_AddElement(unsigned __int64, Result1*);

Result1* PipboyArray_CreateElement_3(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	Result1* v0;
	if (r1)
	{
	PipboyValue_ctor(r1, auiArg0);
	r1->u18 = (unsigned int)auiArg1;
	r1->pVtable = DAT_142d2a688;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	PipboyArray_AddElement(auiArg0, v0);
	return v0;
}
}   // namespace f4m_140c15260

// @f4 0x140c152e0
// PipboyArray::CreateElement<PipboyObject>   pipboyarray.h:125
namespace f4m_140c152f0 {
struct MemoryManager;
struct Menu;
struct MenuView;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
extern MenuView* PipboyObject_ctor(void*, Menu*);
extern void PipboyArray_AddElement(Menu*, MenuView*);

static inline void* AllocateView()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, 0x98, 0, false);
}

MenuView* PipboyArray_CreateElement(Menu* menu)
{
    void* storage = AllocateView();
    MenuView* view = storage ? PipboyObject_ctor(storage, menu) : 0;
    PipboyArray_AddElement(menu, view);
    return view;
}
}   // namespace f4m_140c152f0

// @f4 0x140c15350
// PipboyArray::CreateElement<bool>   pipboyarray.h:158
namespace f4m_140c15360 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned char u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d2a618[];
void MemoryManager_UpdateInitState(void*, void*);
void PipboyValue_ctor(Result1*, unsigned __int64);
void PipboyArray_AddElement(unsigned __int64, Result1*);

Result1* PipboyArray_CreateElement_2(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	Result1* v0;
	if (r1)
	{
	PipboyValue_ctor(r1, auiArg0);
	r1->u18 = (unsigned char)((unsigned char)auiArg1);
	r1->pVtable = DAT_142d2a618;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	PipboyArray_AddElement(auiArg0, v0);
	return v0;
}
}   // namespace f4m_140c15360

// @f4 0x140c153e0
// PipboyArray::CreateElementAt<unsigned int>   pipboyarray.h:172
namespace f4m_140c153f0 {
struct PipboyArray;
struct PipboyUnsignedValue
{
    const void* dispatch;
    PipboyArray* parent;
    uint64_t valueState;
    uint32_t value;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const char DAT_142d2a688[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void PipboyValue_ctor(PipboyUnsignedValue* value, PipboyArray* parent);
void PipboyArray_SetElement(PipboyArray* array, uint32_t index, PipboyUnsignedValue* value);
void PipboyArray_InsertElement(PipboyArray* array, PipboyUnsignedValue* value, uint32_t index);

inline void* AllocateValue(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

PipboyUnsignedValue* PipboyArray_CreateElementAt(PipboyArray* array, uint32_t index, uint32_t value, bool replace)
{
    PipboyUnsignedValue* entry = static_cast<PipboyUnsignedValue*>(AllocateValue(sizeof(PipboyUnsignedValue)));
    if (entry)
    {
        PipboyValue_ctor(entry, array);
        entry->value = value;
        entry->dispatch = DAT_142d2a688;
    }
    else
    {
        entry = 0;
    }
    if (replace)
    {
        PipboyArray_SetElement(array, index, entry);
    }
    else
    {
        PipboyArray_InsertElement(array, entry, index);
    }
    return entry;
}
}   // namespace f4m_140c153f0

// @f4 0x140c154a0
// PipboyObject::CreateMember<int>   pipboyobject.h:163
namespace f4m_140c154b0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void PipboyValue_ctor(void* self, void* src);
extern "C" void PipboyObject_AddMember(void* self, void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_142d2a650;

struct PipboyPrimitiveValue_140c154b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    int32_t value18;
};

extern "C" void* PipboyObject_CreateMember_5(void* self, void* a, int32_t* b)
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
    PipboyPrimitiveValue_140c154b0* obj;
    if (mem != nullptr) {
        int32_t v = *b;
        PipboyValue_ctor(mem, self);
        obj = static_cast<PipboyPrimitiveValue_140c154b0*>(mem);
        obj->value18 = v;
        obj->vtable = &DAT_142d2a650;
    } else {
        obj = nullptr;
    }
    PipboyObject_AddMember(self, a, obj);
    return obj;
}
}   // namespace f4m_140c154b0

// @f4 0x140c15540
// PipboyObject::CreateMember<unsigned int>   pipboyobject.h:163
namespace f4m_140c15550 {
struct Arg2;
struct Result1;

struct Arg2
{
	unsigned int u0;
};

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d2a688[];
void MemoryManager_UpdateInitState(void*, void*);
void PipboyValue_ctor(Result1*, unsigned __int64);
void PipboyObject_AddMember(unsigned __int64, unsigned __int64, Result1*);

Result1* PipboyObject_CreateMember_6(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	Result1* v1;
	if (r1)
	{
	unsigned int v0 = apArg2->u0;
	PipboyValue_ctor(r1, auiArg0);
	r1->u18 = v0;
	r1->pVtable = DAT_142d2a688;
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	PipboyObject_AddMember(auiArg0, auiArg1, v1);
	return v1;
}
}   // namespace f4m_140c15550

// @f4 0x140c155e0
// PipboyObject::CreateMember<float>   pipboyobject.h:163
namespace f4m_140c155f0 {
// A value the pipboy reads out.  The constructor this function calls (PipboyValue_ctor) writes the
// vtable, an id taken from a process-wide counter, a type word and the object the value belongs
// to; this function writes the number itself and the finished object's own vtable, so the object
// only answers as its complete class once both have run.
class PipboyDataGroup;      // holds the values; this function only ever passes the pointer on
class BSFixedString;        // an interned name; the registering call reads its text pointer

struct PipboyValue
{
    const void* vftbl;              // 0x00: the base's vtable until the value is complete
    unsigned int id;                // 0x08
    unsigned short type;            // 0x0c
    char pad000E[2];                // 0x0e
    PipboyDataGroup* owner;         // 0x10
    float value;                    // 0x18
};

// The vtable a complete float value answers to - the shared symbol map's RTTI name for it is the
// vtable of PipboyPrimitiveValue<float>.  Only its address is used here, so no slot is declared.
struct ValueVftbl
{
    const void* objectLocator;      // 0x00
};

extern "C" {

extern const ValueVftbl DAT_142d2a6c0;

// Builds the value's base: vtable, id from a counter, type word and the object it belongs to.
PipboyValue* PipboyValue_ctor(PipboyValue* self, PipboyDataGroup* owner);
// Registers a finished value under an interned name; reads the name's text pointer.
void PipboyObject_AddMember(PipboyDataGroup* group, const BSFixedString* name, PipboyValue* value);
}

extern "C" {

extern MemoryManager DAT_1438cc980;      // the allocator object
extern unsigned int DAT_1438cce00;       // its one-time-init state: 2 means done
void MemoryManager_UpdateInitState(MemoryManager* self, unsigned int* state);
}

PipboyValue* PipboyObject_CreateMember_3(PipboyDataGroup* group, const BSFixedString* name, const float* number)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* block = DAT_1438cc980.Allocate(sizeof(PipboyValue), 0, false);
    PipboyValue* value;
    if (block != 0)
    {
        value = static_cast<PipboyValue*>(block);
        float amount = *number;         // read before the value's base is built, used after
        PipboyValue_ctor(value, group);
        value->value = amount;
        value->vftbl = &DAT_142d2a6c0;
    }
    else
    {
        value = 0;
    }

    PipboyObject_AddMember(group, name, value);
    return value;
}
}   // namespace f4m_140c155f0

// @f4 0x140c15690
// PipboyObject::CreateMember<BSFixedStringCS>   pipboyobject.h:163
namespace f4m_140c156a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSFixedStringCS
{
public:
    const char* data;
};

class StrBase_FUN_141b427e0
{
public:
    ~StrBase_FUN_141b427e0() throw();
    const char* data;
};

// By-value copy of a BSFixedStringCS (copy ctor BSFixedStringCS_ctor, dtor BSFixedStringCS_dtor).
class StrArg_FUN_141b42770 : public StrBase_FUN_141b427e0
{
public:
    StrArg_FUN_141b42770(const StrArg_FUN_141b42770& other) throw();
};

void BSFixedStringCS_ctor(void* self, const void* source) throw();

class PipboyValue
{
public:
    PipboyValue(uint64_t id) throw();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(uint64_t id, StrArg_FUN_141b42770 source) throw() : PipboyValue(id)
    {
        BSFixedStringCS_ctor(&value, &source);
    }
    virtual void v3();

    char pad[0x10];
    T value;        // 0x18
};

struct Registry_140c156a0;
void PipboyObject_AddMember(uint64_t id, Registry_140c156a0* registry, PipboyValue* value);

PipboyValue* PipboyObject_CreateMember(uint64_t id, Registry_140c156a0* registry, const StrArg_FUN_141b42770* text)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
    PipboyValue* value = memory ? new (memory) PipboyPrimitiveValue<BSFixedStringCS>(id, *text) : 0;
    PipboyObject_AddMember(id, registry, value);
    return value;
}
}   // namespace f4m_140c156a0

// @f4 0x140c15750
// PipboyObject::CreateMember<bool>   pipboyobject.h:163
namespace f4m_140c15760 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void PipboyValue_ctor(void* self, void* src);
extern "C" void PipboyObject_AddMember(void* self, void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_142d2a618;

struct PipboyPrimitiveValue_bool_140c15760 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t value18;
};

extern "C" void* PipboyObject_CreateMember_4(void* self, void* a, uint8_t* b)
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
    PipboyPrimitiveValue_bool_140c15760* obj = static_cast<PipboyPrimitiveValue_bool_140c15760*>(mem);
    if (obj != nullptr) {
        uint8_t val = *b;
        PipboyValue_ctor(obj, self);
        obj->value18 = val;
        obj->vtable = &DAT_142d2a618;
    } else {
        obj = nullptr;
    }
    PipboyObject_AddMember(self, a, obj);
    return obj;
}
}   // namespace f4m_140c15760

// @f4 0x140c157f0
// Find<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,ArrayEqualFunctor<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *>   bstarrayalg.h:197
namespace f4m_140c15800 {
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
}   // namespace f4m_140c15800

// @f4 0x140c15840
// Find<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTArrayHeapAllocator,BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *>   bstarrayalg.h:220
namespace f4m_140c15850 {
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
}   // namespace f4m_140c15850

// @f4 0x140c15890
// Find<BSTEventSink<ActorEquipManagerEvent::Event> *,ArrayEqualFunctor<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTEventSink<ActorEquipManagerEvent::Event> *>,BSTArrayHeapAllocator,BSTEventSink<Act   bstarrayalg.h:197
namespace f4m_140c158a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c158a0

// @f4 0x140c158e0
// Find<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator,BSTEventSink<ActorEquipManagerEvent::Event> *>   bstarrayalg.h:220
namespace f4m_140c158f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c158f0

// @f4 0x140c15930
// Find<BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *,ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *,BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *>,BSTArrayHea   bstarrayalg.h:197
namespace f4m_140c15940 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c15940

// @f4 0x140c15980
// Find<BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *>   bstarrayalg.h:220
namespace f4m_140c15990 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c15990

// @f4 0x140c159d0
// FindFirstGreaterEqualSorted<PipboyObject *,`anonymous namespace'::ItemEntrySorter,BSTArrayHeapAllocator,PipboyObject *>   bstarrayalg.inl:262
namespace f4m_140c159e0 {
class PipboyObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::ItemEntrySorter); its operator() is out of line
struct ItemEntrySorter
{
    int operator()(PipboyObject* apLeft, PipboyObject* apRight) const { return ItemEntrySorter_op_call(apLeft, apRight); }
    // The sorter's operator() (0x140c18df0); its anonymous-namespace name cannot be bound from here.
    int ItemEntrySorter_op_call(PipboyObject* apLeft, PipboyObject* apRight) const;
};
}

// src: PC_PDB_2019 0x140c159e0
// Binary search of a sorted array with a three-way comparison (value against element): the index of an equal
// element, else the index where the value would be inserted.
unsigned int FindFirstGreaterEqualSorted_f(const BSTArray<PipboyObject*, BSTArrayHeapAllocator>& arArray, PipboyObject* const& arValue, const ItemEntrySorter& arFunctor)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0) {
                iLow = iMid + 1;
            } else if (iResult < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace f4m_140c159e0

// @f4 0x140c15a70
// FindFirstGreaterEqualSorted<PipboyObject *,`anonymous namespace'::ItemEntrySorter,BSTArrayHeapAllocator,PipboyObject *>   bstarrayalg.inl:210
namespace f4m_140c15a80 {
class PipboyObject;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }

    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(data)[index];
    }
};

struct ItemEntrySorter;
int32_t ItemEntrySorter_op_call(const ItemEntrySorter* sorter, PipboyObject* left, PipboyObject* right);

struct ItemEntrySorter {
    int32_t operator()(PipboyObject* left, PipboyObject* right) const {
        return ItemEntrySorter_op_call(this, left, right);
    }
};

// src: PC_PDB_2019 0x140c15a80
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         const Functor& arFunctor,
                                         bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<PipboyObject*, ItemEntrySorter, BSTArrayHeapAllocator, PipboyObject*>(
    const BSTArray<PipboyObject*, BSTArrayHeapAllocator>& arArray,
    PipboyObject* const& arValue,
    const ItemEntrySorter& arFunctor,
    bool& arbFoundExact) {
    arbFoundExact = false;
    uint32_t uiFound = 0xFFFFFFFFu;
    int32_t iLow = 0;
    uint32_t uiSize = arArray.QSize();
    if (uiSize == 0) {
        uiFound = 0;
    } else {
        int32_t iHigh = static_cast<int32_t>(uiSize) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            int32_t iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<uint32_t>(iMid);
                arbFoundExact = true;
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<uint32_t>(iLow);
        }
    }
    return uiFound;
}
}   // namespace f4m_140c15a80

// @f4 0x140c15b20
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::ForEach<<lambda_21694398a247d460163b71caaa8f2437> >   bstarray.h:712
namespace f4m_140c15b30 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

class EffectItem;


// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c15b30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown140c15b30Result {
    kStop = 0,
    kContinue = 1,
};

// A BSTArray<EffectItem*> on the heap allocator.
class Unknown140c15b30Entries : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(EffectItem* const& item)
    {
        Unknown140c15b30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(EffectItem*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            EffectItem** slot = static_cast<EffectItem**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// Adds every visited effect to another array.
struct Unknown140c15b30Lambda {
    Unknown140c15b30Result operator()(EffectItem* entry) const
    {
        copies.Add(entry);
        return kContinue;
    }

    Unknown140c15b30Entries& copies;
};

// A position in the array.
class Unknown140c15b30Iterator {
public:
    explicit Unknown140c15b30Iterator(EffectItem** item) : item(item) {}
    EffectItem**& Get() { return item; }
    EffectItem*& operator*() const { return *item; }
    Unknown140c15b30Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140c15b30Iterator& other) const { return item != other.item; }

    EffectItem** item;
};

// A BSTArray<BGSCharacterEffectItem*> on the heap allocator.
class Unknown140c15b30Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140c15b30Iterator begin()
    {
        EffectItem** first = nullptr;
        if (size) {
            first = static_cast<EffectItem**>(data);
        }
        return Unknown140c15b30Iterator(first);
    }
    Unknown140c15b30Iterator end()
    {
        EffectItem** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<EffectItem**>(data) + size;
        }
        return Unknown140c15b30Iterator(last);
    }

    // Visits every effect until the functor stops.  src: PC_PDB_2019 0x140c15b30 (BSTArray::ForEach)
    Unknown140c15b30Result BSTArray_ForEach(Unknown140c15b30Lambda& functor);
};

Unknown140c15b30Result Unknown140c15b30Array::BSTArray_ForEach(Unknown140c15b30Lambda& functor)
{
    Unknown140c15b30Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c15b30

// @f4 0x140c15be0
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::ForEach<<lambda_2be16369557feea04d819a563e5dfc49> >   bstarray.h:712
namespace f4m_140c15bf0 {
struct Item;
struct Context;

uint32_t lambda_2be16369_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_2(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_2be16369_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140c15bf0

// @f4 0x140c15c50
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::ForEach<<lambda_5333a19a0ad5104d4ceb386ef1b49ad0> >   bstarray.h:712
namespace f4m_140c15c60 {
struct Item;
struct Context;

uint32_t lambda_5333a19a_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_3(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_5333a19a_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140c15c60

// @f4 0x140c15cc0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_54ba5e51ac661bf7c867c673ae1edc29> >   bstarray.h:712
namespace f4m_140c15cd0 {
// src: PC_PDB_2019 0x140c15cd0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x10];
        Stack* pNextStack;          // +0x10 (smart pointer)
        void* pExtra;               // +0x18
        unsigned int uiCount;       // +0x20
        bool IsHidden() const { return static_cast<bool>((ucFlags >> 5) & 1); }
        unsigned short ucFlags;     // +0x24
    };

    void* pObject;          // +0x00
    Stack* pStackData;      // +0x08 (smart pointer)
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, unsigned int auiStackIndex);
}

struct InventoryItemClosure;

class PipboyInventoryData
{
    friend struct InventoryItemClosure;

private:
    void AddItemToData(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack, unsigned int auiStackIndex);
};

// The item lambda of the inventory rebuild: adds every valid stack of an item.
struct InventoryItemClosure
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arInventoryItem) const
    {
        unsigned int uiIndex = 0;
        const BGSInventoryItem::Stack* pStack = arInventoryItem.pStackData;
        bool bDone = false;
        do {
            if (pStack) {
                if (!pStack->IsHidden() && InventoryUserUIUtils::IsValidItem(arInventoryItem, uiIndex) && pStack->uiCount > 0)
                    pThis->AddItemToData(&arInventoryItem, pStack, uiIndex);
                pStack = pStack->pNextStack;
                ++uiIndex;
            } else {
                bDone = true;
            }
        } while (!bDone);
        return BSContainer::kContinue;
    }

    PipboyInventoryData* pThis;
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    const T& operator*() const { return *pCurrent; }
    const T* pCurrent;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    const_iterator begin() const { return const_iterator(!size ? 0 : static_cast<const T*>(A::data)); }
    const_iterator end() const { return const_iterator(!size ? 0 : static_cast<const T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

template <class T, class A>
template <class F>
BSContainer::ForEachResult BSTArray<T, A>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd && eResult == BSContainer::kContinue; ++kIter)
        eResult = functor(*kIter);
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<InventoryItemClosure>(const InventoryItemClosure&) const;
}   // namespace f4m_140c15cd0

// @f4 0x140c15d70
// BGSInventoryList::ForEach<<lambda_54ba5e51ac661bf7c867c673ae1edc29> >   bgsinventorylist.h:151
namespace f4m_140c15d80 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140c15d80 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140c15d80* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140c15d80* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140c15d80 {
    explicit ReadLockGuard140c15d80(ReadWriteLock140c15d80* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140c15d80() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140c15d80* lock;
};

struct Collection140c15d80 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140c15d80 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_4(void* items, void* argument) throw();

// Run BSTArray_ForEach_4 on the items under the read lock.
void Collection140c15d80::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140c15d80 guard(&lock);
    BSTArray_ForEach_4(items, argument);
}
}   // namespace f4m_140c15d80

// @f4 0x140c15dc0
// BSTSetBase<BSTSetTraits<enum ENUM_FORM_ID,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_5fb977fcfb2515b7176882f7d5d7e881> >   bstset.h:102
namespace f4m_140c15dd0 {
// One slot of the entry table: the key, the payload and a link.  src: reasoned name
struct Entry {
    uint32_t m_uiKey;           // 0x00
    uint32_t m_uiPad4;          // 0x04
    void* m_pValue;             // 0x08
};

// The entry table.  src: reasoned name
struct EntryTable {
    uint8_t pad000[0x0c];
    uint32_t m_uiCount;         // 0x0c
    uint8_t pad010[0x18];
    Entry* m_pData;             // 0x28
};

// The argument passed to each callback.  src: reasoned name
struct DispatchArg {
    void* m_pTarget;            // 0x00
};

extern "C" void PipboyInventoryData_RepopulateItemCardOnSection(void* target, uint32_t key);

// Calls the callback for every used entry of the table.  src: reasoned name
void BSTSetBase_ForEach(EntryTable* self, DispatchArg* arg)
{
    Entry* p = NULL;
    Entry* end = NULL;
    if (self->m_pData != NULL) {
        p = self->m_pData;
        end = p + self->m_uiCount;
        for (;;) {
            bool stop = p >= end || p->m_pValue != NULL;
            if (stop)
                break;
            ++p;
        }
    }

    Entry* limit = self->m_pData != NULL ? self->m_pData + self->m_uiCount : NULL;

    while (p != limit) {
        PipboyInventoryData_RepopulateItemCardOnSection(arg->m_pTarget, p->m_uiKey);
        do {
            ++p;
        } while (p < end && p->m_pValue == NULL);
    }
}
}   // namespace f4m_140c15dd0

// @f4 0x140c15f50
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::ForEach<<lambda_9f7090dd335f61535d6a9f8f8742851e> >   bstarray.h:712
namespace f4m_140c15f60 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class EffectItem;
class lambda_9f7090dd335f61535d6a9f8f8742851e;

// src: PC_PDB_2019 (EnchantmentItem, a MagicItem: its effects at 0x98)
class EnchantmentItem
{
public:
    char cMagicItem[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// The per-effect lambda of PipboyInventoryData.cpp (its operator() is out of line).
class lambda_2be16369557feea04d819a563e5dfc49
{
public:
    BSContainer::ForEachResult operator()(EffectItem* apEffect) const { return lambda_2be16369_op_call(apEffect); }
    BSContainer::ForEachResult lambda_2be16369_op_call(EffectItem* apEffect) const;   // <lambda_2be1...>::operator()

    void* const& rData;
    const lambda_9f7090dd335f61535d6a9f8f8742851e* pOuter;
};

// The per-enchantment lambda of PipboyInventoryData.cpp: hands every effect of the enchantment to the effect lambda.
class lambda_9f7090dd335f61535d6a9f8f8742851e
{
public:
    BSContainer::ForEachResult operator()(EnchantmentItem* apEnchantment) const
    {
        if (apEnchantment)
        {
            const lambda_2be16369557feea04d819a563e5dfc49 kEffectFunctor = { rData, this };
            apEnchantment->listOfEffects.ForEach(kEffectFunctor);
        }
        return BSContainer::Continue;
    }

    void* const& rOwner;
    void* const& rData;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140c15f60
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EnchantmentItem*>::ForEach<lambda_9f7090dd335f61535d6a9f8f8742851e>(
    const lambda_9f7090dd335f61535d6a9f8f8742851e& functor) const;
}   // namespace f4m_140c15f60

// @f4 0x140c16030
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_b561313f7b826fcb73d25c44a067876e> >   bstarray.h:712
namespace f4m_140c16040 {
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

uint32_t lambda_b561313f_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_5(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_b561313f_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c16040

// @f4 0x140c160a0
// BGSInventoryList::ForEach<<lambda_b561313f7b826fcb73d25c44a067876e> >   bgsinventorylist.h:151
namespace f4m_140c160b0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140c160b0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140c160b0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140c160b0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140c160b0 {
    explicit ReadLockGuard140c160b0(ReadWriteLock140c160b0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140c160b0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140c160b0* lock;
};

struct Collection140c160b0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140c160b0 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_5(void* items, void* argument) throw();

// Run BSTArray_ForEach_5 on the items under the read lock.
void Collection140c160b0::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard140c160b0 guard(&lock);
    BSTArray_ForEach_5(items, argument);
}
}   // namespace f4m_140c160b0

// @f4 0x140c160f0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_de3bfc3dbd47efa01d76c5d639f3b917> >   bstarray.h:712
namespace f4m_140c16100 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped(Element* element, int flags);
extern int lambda_e99e71c7_op_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped(element, 0)) {
        return lambda_e99e71c7_op_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_ForEach_6(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c16100

// @f4 0x140c16180
// BGSInventoryList::ForEach<<lambda_de3bfc3dbd47efa01d76c5d639f3b917> >   bgsinventorylist.h:151
namespace f4m_140c16190 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140c16190 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140c16190* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140c16190* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140c16190 {
    explicit ReadLockGuard140c16190(ReadWriteLock140c16190* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140c16190() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140c16190* lock;
};

struct Collection140c16190 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140c16190 lock;  // 78

    void BGSInventoryList_ForEach_3(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_6(void* items, void* argument) throw();

// Run BSTArray_ForEach_6 on the items under the read lock.
void Collection140c16190::BGSInventoryList_ForEach_3(void* argument)
{
    ReadLockGuard140c16190 guard(&lock);
    BSTArray_ForEach_6(items, argument);
}
}   // namespace f4m_140c16190

// @f4 0x140c161d0
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::ForEach<<lambda_e2ac6d63d2e2974e97823f2395422a9d> >   bstarray.h:712
namespace f4m_140c161e0 {
struct Item;
struct Context;

uint32_t lambda_e2ac6d63_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_7(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_e2ac6d63_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140c161e0

// @f4 0x140c16240
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::ForEach<<lambda_ecc0a0ccc28b3a14d66c8d08ab287feb> >   bstarray.h:712
namespace f4m_140c16250 {
struct Item;
struct Context;

uint32_t lambda_ecc0a0cc_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_8(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_ecc0a0cc_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140c16250

// @f4 0x140c162b0
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_fae258e13db4debb3563fd147e7d992e> >   bstarray.h:712
namespace f4m_140c162c0 {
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
int BSTArray_ForEach_9(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c162c0

// @f4 0x140c16340
// BGSEquipSlot::ForEachBaseSlot<<lambda_cf2873d92e9101d404e38680208e8293>,<lambda_6ad8a0515b265d79b256420a7e3167fc> >   bgsequipslot.h:126
namespace f4m_140c16350 {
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
}   // namespace f4m_140c16350

// @f4 0x140c16410
// TESContainer::ForEachContainerObject<<lambda_02fc14701f9aca1f3e30e0f05774daaa> >   tescontainer.h:183
namespace f4m_140c16420 {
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

uint32_t lambda_b561313f_op_call(void* owner, Target* target);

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
        result = lambda_b561313f_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140c16420

// @f4 0x140c164a0
// TESContainer::ForEachContainerObject<<lambda_3689ff35424215c12980de2800537dc5> >   tescontainer.h:183
namespace f4m_140c164b0 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class TESObjectREFR;
template<unsigned int Bits,unsigned int Flags>class BSUntypedPointerHandle {public:unsigned int value;};
template<class T,class Handle>class BSPointerHandle:public Handle {
public:BSPointerHandle(){}BSPointerHandle(const BSPointerHandle& other){value=other.value;}
 BSPointerHandle& operator=(const BSPointerHandle& other){value=other.value;return *this;}
};
class ExtraDataList {
public:
 void GetUniqueID(unsigned short&,unsigned int&)const;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetOriginalReference()const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;} T* get()const{return pPtr;}};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {
public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
};
class TESBoundObject:public TESForm {};
class BGSTerminal:public TESBoundObject {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 bool IsFlag20Set()const{return ((usFlags>>5)&1)!=0;}
 };
 template<class F> BSContainer::ForEachResult ForEachStack(const F& func)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  for(const Stack* stack=spStackData.get();result==BSContainer::kContinue&&stack;stack=stack->spNextStack.get())
   result=func(*stack);
  return result;
 }
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};

namespace InventoryUserUIUtils {bool IsValidItem(const BGSInventoryItem&,unsigned int);}
struct InventoryDataVisitor;
class PipboyInventoryData {
 friend struct InventoryDataVisitor;
 void AddItemToData(const BGSInventoryItem*,const BGSInventoryItem::Stack*,unsigned int);
};
struct InventoryDataVisitor {
 PipboyInventoryData* owner;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  unsigned int index=0;
  return item.ForEachStack([&](const BGSInventoryItem::Stack& stack) {
   if(!stack.IsFlag20Set()&&InventoryUserUIUtils::IsValidItem(item,index)&&stack.uiCount>0)
    owner->AddItemToData(&item,&stack,index);
   ++index;
   return BSContainer::kContinue;
  });
 }
};
struct ContainerInventoryVisitor {
 BGSInventoryItem& item;InventoryDataVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140c164b0
// src: reasoned names for the inventory visitor and its captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerInventoryVisitor>(const ContainerInventoryVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_140c164b0

// @f4 0x140c16610
// TESEnchantableForm::ForEachEnchantingOnForm<<lambda_9f7090dd335f61535d6a9f8f8742851e> >   tesenchantableform.h:84
namespace f4m_140c16620 {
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
void lambda_9f7090dd_op_call(Output* output, void* value);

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
        lambda_9f7090dd_op_call(output, value);
    }
}
}   // namespace f4m_140c16620

// @f4 0x140c166c0
// TESEnchantableForm::ForEachEnchantingOnForm<<lambda_ecc0a0ccc28b3a14d66c8d08ab287feb> >   tesenchantableform.h:84
namespace f4m_140c166d0 {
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
void BSTArray_ForEach_8(void* target, Output* output);
void lambda_ecc0a0cc_op_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_2(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = ExtraDataList_GetInstanceData(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                BSTArray_ForEach_8(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = ExtraDataList_GetEnchantment(owner);
        }
        lambda_ecc0a0cc_op_call(output, value);
    }
}
}   // namespace f4m_140c166d0

// @f4 0x140c16770
// TESObjectREFR::ForEachEquippedItem<<lambda_e99e71c7286a6dc93dc4fbd9f73f2b40> >   tesobjectrefr.h:1068
namespace f4m_140c16780 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140c16780 {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock140c16780* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock140c16780* lock) throw();

struct ReadLockGuard140c16780 {
    EntryLock140c16780* lock;
    ReadLockGuard140c16780(EntryLock140c16780* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140c16780()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140c16780 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140c16780 {
    uint8_t unk00[0x58];
    Entry140c16780* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140c16780 lock;

    inline Entry140c16780* Begin() { return !count ? 0 : entries; }
    inline Entry140c16780* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140c16780 {
    uint8_t unk00[0xf8];
    EntryList140c16780* list;
};

struct EntryVisitor140c16780;

bool BGSInventoryItem_IsEquipped(Entry140c16780* entry, void* filter) throw();
uint32_t lambda_e99e71c7_op_call(EntryVisitor140c16780* visitor, Entry140c16780* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140c16780(EntryOwner140c16780* owner, EntryVisitor140c16780* visitor)
{
    EntryList140c16780* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140c16780 guard(&list->lock);
    struct { Entry140c16780* p; } it;
    it.p = list->Begin();
    Entry140c16780* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped(it.p, 0)) {
            if (lambda_e99e71c7_op_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140c16780

// @f4 0x140c16820
// BSTScatterTableBase<BSTScatterTableTraits<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1505
namespace f4m_140c16830 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// Form types.  src: modding community (CommonLibF4, name)
enum ENUM_FORM_ID {
    kNONE = 0
};

// src: RTTI
class PipboyInventoryData {
public:
    // PipboyInventoryData::RepopulateItemCardOnSection  // src: modding community (Buffout 4 PDB)
    void PipboyInventoryData_RepopulateItemCardOnSection(ENUM_FORM_ID type);
};

// A hash table: a set.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormTypeSet {
public:
    struct Entry {
        ENUM_FORM_ID key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<ENUM_FORM_ID,BSTScatterTableDefaultHashPolicy,BSTScatt  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_5fb977fcfb2515b7176882f7d5d7e881_>: fills the item card of each form type section again (the lambda's type has no name in C++).
struct SetWork5fb977fc {
    BSContainer::ForEachResult operator()(const ENUM_FORM_ID& key)
    {
        data->PipboyInventoryData_RepopulateItemCardOnSection(key);
        return BSContainer::kContinue;
    }

    PipboyInventoryData*& data;
};

// Calls the functor on each used entry until it says to stop.
template <>
void FormTypeSet::BSTScatterTableBase_ForEachImpl<SetWork5fb977fc>(SetWork5fb977fc& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140c16830

// @f4 0x140c16a30
// BGSTypedFormValuePair::ForEachPair<<lambda_4ac3eecd5200524db0fa507f046e3eae> >   tesform.h:1571
namespace f4m_140c16a40 {
extern "C" int lambda_4ac3eecd_op_call(void* self, void* a, uint32_t b);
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
        if (!lambda_4ac3eecd_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140c16a40

// @f4 0x140c16aa0
// BGSTypedFormValuePair::ForEachPair<<lambda_4ce1469bbf66ccb13953eb18b8696bb8> >   tesform.h:1571
namespace f4m_140c16ab0 {
extern "C" int lambda_4ce1469b_op_call(void* self, void* a, uint32_t b);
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
        if (!lambda_4ce1469b_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140c16ab0

// @f4 0x140c16b10
// BGSTypedFormValuePair::ForEachPair<<lambda_7659d2c78939f22cee978fc47b83666e> >   tesform.h:1571
namespace f4m_140c16b20 {
extern "C" int lambda_7659d2c7_op_call(void* self, void* a, uint32_t b);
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
void BGSTypedFormValuePair_ForEachPair_3(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_7659d2c7_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140c16b20

// @f4 0x140c16b80
// BGSTypedFormValuePair::ForEachPair<<lambda_7dfd42c348e2d78f80f23427a8c5b022> >   tesform.h:1571
namespace f4m_140c16b90 {
extern "C" void* BSFixedStringCS_ctor_2(void*, char const*);
extern "C" void BSFixedStringCS_dtor(void*);
extern "C" void* PipboyInventoryData_AddItemCardInfoEntry_3(void*, void*, int, void*);
extern "C" char const* ActorValueInfo_QAbbreviation(void*);

struct PairEntry
{
    void* form;
    int value;
    int pad;
};

struct PairArray
{
    PairEntry* data;
    uint64_t pad8;
    uint32_t size;

    bool empty() const { return size == 0; }
    PairEntry* begin() const { return empty() ? 0 : data; }
    PairEntry* end() const { return empty() ? 0 : data + size; }
};

struct Lambda
{
    void* pOwner;
    void* pArray;

    void operator()(void* str, int value) const
    {
        PipboyInventoryData_AddItemCardInfoEntry_3(pOwner, str, value, pArray);
    }
};

void BGSTypedFormValuePair_ForEachPair_4(Lambda const& arFunc, PairArray const* apPairs)
{
    if (!apPairs)
        return;
    for (PairEntry const& pair : *apPairs)
    {
        void* form = pair.form;
        int value = pair.value;
        if (form && *((uint8_t*)form + 0x1a) == 0x62)
        {
            char const* abbr = ActorValueInfo_QAbbreviation(form);
            if (abbr && *abbr)
            {
                uint64_t storage;
                void* str = BSFixedStringCS_ctor_2(&storage, ActorValueInfo_QAbbreviation(form));
                arFunc(str, value);
                BSFixedStringCS_dtor(&storage);
            }
        }
    }
}
}   // namespace f4m_140c16b90

// @f4 0x140c16c40
// BGSTypedFormValuePair::ForEachPair<<lambda_c82a23524e89e0ca52e298ecf6a2f9d5> >   tesform.h:1571
namespace f4m_140c16c50 {
extern "C" int lambda_c82a2352_op_call(void* self, void* a, uint32_t b);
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
void BGSTypedFormValuePair_ForEachPair_5(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_c82a2352_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140c16c50

// @f4 0x140c16cb0
// BGSTypedFormValuePair::ForEachPair<<lambda_fd9100b3f846c2adbfb5313b2399a45c> >   tesform.h:1571
namespace f4m_140c16cc0 {
extern "C" int lambda_fd9100b3_op_call(void* self, void* a, uint32_t b);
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
void BGSTypedFormValuePair_ForEachPair_6(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_fd9100b3_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140c16cc0

// @f4 0x140c16d20
// BGSInventoryItem::ForEachStack<<lambda_3d2fbbf543270b37750d1a2d1c664e76> >   bgsinventoryitem.h:265
namespace f4m_140c16d30 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

struct BGSInventoryItem;

namespace InventoryUserUIUtils {
// InventoryUserUIUtils::IsValidItem  // src: modding community (Buffout 4 PDB)
bool InventoryUserUIUtils_IsValidItem_2(BGSInventoryItem& item, uint32_t stackIndex);
}

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_3d2fbbf543270b37750d1a2d1c664e76_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// The Pip-Boy's copy of the player's inventory.  src: RTTI
class PipboyInventoryData {
public:
    // PipboyInventoryData::AddItemToData  // src: modding community (Buffout 4 PDB)
    void PipboyInventoryData_AddItemToData(BGSInventoryItem* item, BGSInventoryItem::Stack* stack, uint32_t stackIndex);
};

// _lambda_3d2fbbf543270b37750d1a2d1c664e76_: adds each valid stack of an item to the Pip-Boy data (its type has no
// name in C++).
struct AddStacks3d2fbbf5 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if (!stack.IsFlag20() && InventoryUserUIUtils::InventoryUserUIUtils_IsValidItem_2(item, index) && stack.count > 0) {
            data->PipboyInventoryData_AddItemToData(&item, &stack, index);
        }
        ++index;
        return BSContainer::kContinue;
    }

    BGSInventoryItem& item;
    uint32_t& index;
    PipboyInventoryData*& data;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack<AddStacks3d2fbbf5>(AddStacks3d2fbbf5& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_140c16d30

// @f4 0x140c16d90
// BGSInventoryItem::ForEachStack<<lambda_c53eda144a7c6956f7c287d822f05583> >   bgsinventoryitem.h:265
namespace f4m_140c16da0 {
// src: PC_PDB_2019 0x140c16da0
// BGSInventoryItem::ForEachStack<lambda> instantiated from PipboyInventoryData.cpp.
// Lambda-template target, written as BGSInventoryItem_ForEachStack_2 taking a named functor.

class TESBoundObject;
class PipboyObject;
enum ENUM_FORM_ID : unsigned char {};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RP>
class BSTSmartPointer {
public:
	T* get() const { return pObject; }
	T* pObject;
};

class TESForm {
public:
	char pad00[0x1a];
	ENUM_FORM_ID formType;  // 1a
};

class BGSInventoryItem {
public:
	class Stack {
	public:
		void* vtbl;  // 00
		unsigned int uiRefCount;  // 08
		BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;  // 10
	};

	BSContainer::ForEachResult BGSInventoryItem_ForEachStack_2(const struct ForEachStackFunctor& arFunctor) const;

	TESBoundObject* pObject;  // 00
	BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;  // 08
};

class PipboyInventoryData {
public:
	struct StackEntry {
		PipboyObject* pObject;
	};
	friend struct ForEachStackFunctor;

private:
	StackEntry* GetMergeableStackEntry(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack);
	void PopulateComparisonInfoForItem(ENUM_FORM_ID aeType, PipboyObject* apObject);
};

// Closure of the lambda: [this, &pItem]
struct ForEachStackFunctor {
	BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack) const {
		PipboyInventoryData::StackEntry* pEntry = pThis->GetMergeableStackEntry(rpItem, apStack);
		if (pEntry)
			pThis->PopulateComparisonInfoForItem(
				reinterpret_cast<TESForm*>(rpItem->pObject)->formType, pEntry->pObject);
		return BSContainer::kContinue;
	}
	PipboyInventoryData* pThis;
	const BGSInventoryItem*& rpItem;
};

BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_2(const ForEachStackFunctor& arFunctor) const {
	BSContainer::ForEachResult eResult = BSContainer::kContinue;
	Stack* pStack = spStackData.get();
	do {
		if (!pStack)
			break;
		eResult = arFunctor(pStack);
		pStack = pStack->spNextStack.get();
	} while (eResult == BSContainer::kContinue);
	return eResult;
}
}   // namespace f4m_140c16da0

// @f4 0x140c16df0
// BGSInventoryItem::ForEachStack<<lambda_f61abdd64f98f3dd697c4165d71befde> >   bgsinventoryitem.h:265
namespace f4m_140c16e00 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

struct BGSInventoryItem;

namespace InventoryUserUIUtils {
// InventoryUserUIUtils::IsValidItem  // src: modding community (Buffout 4 PDB)
bool InventoryUserUIUtils_IsValidItem_2(BGSInventoryItem& item, uint32_t stackIndex);
}

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_f61abdd64f98f3dd697c4165d71befde_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_3(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// The Pip-Boy's copy of the player's inventory.  src: RTTI
class PipboyInventoryData {
public:
    // PipboyInventoryData::AddItemToData  // src: modding community (Buffout 4 PDB)
    void PipboyInventoryData_AddItemToData(BGSInventoryItem* item, BGSInventoryItem::Stack* stack, uint32_t stackIndex);
};

// _lambda_f61abdd64f98f3dd697c4165d71befde_: counts the stacks of an item and adds each valid one to the Pip-Boy data
// (its type has no name in C++).
struct AddStacksF61abdd6 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        total += stack.count;
        if (!stack.IsFlag20() && InventoryUserUIUtils::InventoryUserUIUtils_IsValidItem_2(*item, index) && stack.count > 0) {
            self->PipboyInventoryData_AddItemToData(item, &stack, index);
        }
        ++index;
        return BSContainer::kContinue;
    }

    uint32_t& total;
    BGSInventoryItem*& item;
    uint32_t& index;
    PipboyInventoryData* self;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_3<AddStacksF61abdd6>(AddStacksF61abdd6& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_140c16e00

// @f4 0x140c16e70
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:342
namespace f4m_140c16e80 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140c16e80

// @f4 0x140c16ee0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:342
namespace f4m_140c16ef0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_140c16ef0

// @f4 0x140c16fb0
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:342
namespace f4m_140c16fc0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_3(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c16fc0

// @f4 0x140c17020
// PipboyObject::GetMember<PipboyPrimitiveValue<int> >   pipboyobject.h:102
namespace f4m_140c17030 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c17030 { uint64_t key; void* value; ScatterEntry_140c17030* next; };

struct ScatterTable_140c17030 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c17030* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c17030* entries;

    __forceinline ScatterEntry_140c17030* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140c17030* result = 0;
        if (entries) {
            ScatterEntry_140c17030* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c17030 {
    uint8_t pad0[0x20];
    ScatterTable_140c17030 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c17030(Owner_140c17030* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c17030* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c17030

// @f4 0x140c170b0
// PipboyObject::GetMember<PipboyPrimitiveValue<unsigned int> >   pipboyobject.h:102
namespace f4m_140c170c0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c170c0 { uint64_t key; void* value; ScatterEntry_140c170c0* next; };

struct ScatterTable_140c170c0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c170c0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c170c0* entries;

    __forceinline ScatterEntry_140c170c0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140c170c0* result = 0;
        if (entries) {
            ScatterEntry_140c170c0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c170c0 {
    uint8_t pad0[0x20];
    ScatterTable_140c170c0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c170c0(Owner_140c170c0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c170c0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c170c0

// @f4 0x140c17140
// PipboyObject::GetMember<PipboyPrimitiveValue<BSFixedStringCS> >   pipboyobject.h:102
namespace f4m_140c17150 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c17150 { uint64_t key; void* value; ScatterEntry_140c17150* next; };

struct ScatterTable_140c17150 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c17150* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c17150* entries;

    __forceinline ScatterEntry_140c17150* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140c17150* result = 0;
        if (entries) {
            ScatterEntry_140c17150* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c17150 {
    uint8_t pad0[0x20];
    ScatterTable_140c17150 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c17150(Owner_140c17150* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c17150* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c17150

// @f4 0x140c171d0
// PipboyObject::GetMember<PipboyPrimitiveValue<bool> >   pipboyobject.h:102
namespace f4m_140c171e0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c171e0 { uint64_t key; void* value; ScatterEntry_140c171e0* next; };

struct ScatterTable_140c171e0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c171e0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c171e0* entries;

    __forceinline ScatterEntry_140c171e0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140c171e0* result = 0;
        if (entries) {
            ScatterEntry_140c171e0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c171e0 {
    uint8_t pad0[0x20];
    ScatterTable_140c171e0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c171e0(Owner_140c171e0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c171e0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c171e0

// @f4 0x140c17260
// IsInArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,ArrayEqualFunctor<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEven   bstarrayalg.h:305
namespace f4m_140c17270 {
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent;  // BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>

// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*>: tells whether two items are the same.
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventEqualFunctor {
    bool operator()(const BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent* a, const BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray& array, BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent*& key, BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c17270

// @f4 0x140c172c0
// IsInArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTArrayHeapAllocator,BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *>   bstarrayalg.h:310
namespace f4m_140c172d0 {
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent;  // BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>

// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray& array, BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c172d0

// @f4 0x140c17320
// IsInArray<BSTEventSink<ActorEquipManagerEvent::Event> *,ArrayEqualFunctor<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTEventSink<ActorEquipManagerEvent::Event> *>,BSTArrayHeapAllocator,BSTEventSin   bstarrayalg.h:305
namespace f4m_140c17330 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTEventSink<ActorEquipManagerEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkActorEquipManagerEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkActorEquipManagerEvent_Event* a, const BSTEventSinkActorEquipManagerEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorEquipManagerEvent_EventPtrArray& array, BSTEventSinkActorEquipManagerEvent_Event*& key, BSTEventSinkActorEquipManagerEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorEquipManagerEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c17330

// @f4 0x140c17380
// IsInArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator,BSTEventSink<ActorEquipManagerEvent::Event> *>   bstarrayalg.h:310
namespace f4m_140c17390 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorEquipManagerEvent_EventPtrArray& array, BSTEventSinkActorEquipManagerEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorEquipManagerEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c17390

// @f4 0x140c173e0
// IsInArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *,ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *,BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *>,BSTArr   bstarrayalg.h:305
namespace f4m_140c173f0 {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPerkValueEvents_PerkValueChangedEvent* a, const BSTEventSinkPerkValueEvents_PerkValueChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray& array, BSTEventSinkPerkValueEvents_PerkValueChangedEvent*& key, BSTEventSinkPerkValueEvents_PerkValueChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPerkValueEvents_PerkValueChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c173f0

// @f4 0x140c17440
// IsInArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *>   bstarrayalg.h:310
namespace f4m_140c17450 {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray& array, BSTEventSinkPerkValueEvents_PerkValueChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPerkValueEvents_PerkValueChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c17450

// @f4 0x140c174a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTScat   bstscattertable.h:962
namespace f4m_140c174b0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c174b0

// @f4 0x140c17570
// QuickSort<PipboyObject *,`anonymous namespace'::ItemEntrySorter,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140c17580 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140c17580

// @f4 0x140c175f0
// BSBinarySerializer::Serialize<int>   bsbinaryserializer.h:46
namespace f4m_140c17600 {
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 4, then answers 4).
uint32_t BSBinarySerializer_Serialize(void** holder, void* argument)
{
    BSByteBuffer_Write(*holder, argument, 4);
    return 4;
}
}   // namespace f4m_140c17600

// @f4 0x140c17610
// BSBinarySerializer::Serialize<float>   bsbinaryserializer.h:46
namespace f4m_140c17620 {
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 4, then answers 4).
uint32_t BSBinarySerializer_Serialize_2(void** holder, void* argument)
{
    BSByteBuffer_Write(*holder, argument, 4);
    return 4;
}
}   // namespace f4m_140c17620

// @f4 0x140c17630
// BSBinarySerializer::Serialize<bool>   bsbinaryserializer.h:46
namespace f4m_140c17640 {
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 1, then answers 1).
uint32_t BSBinarySerializer_Serialize_3(void** holder, void* argument)
{
    BSByteBuffer_Write(*holder, argument, 1);
    return 1;
}
}   // namespace f4m_140c17640

// @f4 0x140c17650
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_140c17660 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140c17660

// @f4 0x140c177c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:438
namespace f4m_140c177d0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c177d0

// @f4 0x140c17930
// BSTScatterTableKernel<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTSc   bstscattertable.h:438
namespace f4m_140c17940 {
struct ScatterEntry_140c17940 {
    uint64_t key;
    ScatterEntry_140c17940* next;

    ScatterEntry_140c17940(const uint64_t& newKey, ScatterEntry_140c17940* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140c17940;
extern ScatterEntry_140c17940* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_140c17940* table, ScatterEntry_140c17940* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140c17940 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c17940* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_140c17940* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_140c17940::InsertEntry(ScatterEntry_140c17940* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c17940* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c17940(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c17940* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140c17940* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140c17940* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c17940(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c17940), entry, sizeof(ScatterEntry_140c17940));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c17940(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c17940

// @f4 0x140c17a60
// BSTScatterTableKernel<BSTScatterTableTraits<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:527
namespace f4m_140c17a70 {
struct ScatterEntry_140c17a70 {
    uint32_t key;
    ScatterEntry_140c17a70* next;
    ScatterEntry_140c17a70(const uint32_t& newKey, ScatterEntry_140c17a70* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140c17a70;
extern ScatterEntry_140c17a70* BSTScatterTableKernel_GetNewEntry_4(ScatterTable_140c17a70* table, ScatterEntry_140c17a70* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140c17a70 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c17a70* sentinel;
    int SetAtIfNotPresent(ScatterEntry_140c17a70* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x140c17a70
int ScatterTable_140c17a70::SetAtIfNotPresent(ScatterEntry_140c17a70* entries, uint32_t hash, const uint32_t* key) {
    int result = 0;
    if (entries) {
        ScatterEntry_140c17a70* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c17a70(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_140c17a70* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140c17a70* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_140c17a70* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c17a70(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c17a70), entry, sizeof(ScatterEntry_140c17a70));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c17a70(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c17a70

// @f4 0x140c17bb0
// BSTScatterTableBase<BSTScatterTableTraits<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1098
namespace f4m_140c17bc0 {
// BSTScatterTableBase_SetAtIfNotPresentImpl: inserts a 32-bit key into a scatter table: the key is hashed (BSCRC32_GenerateCRC_2), then the insert at that
// hash (BSTScatterTableKernel_SetAtIfNotPresent, with the two given values) is tried; while it reports the table full (0), the table grows
// (BSTScatterTableBase_Rehash_2) and the insert is tried again. The answer is whether the insert answered 1. The table is a private
// stand-in of BSTScatterTable (CommonLibF4 BSTHashMap.h) with field names in own words until include/ has it.

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class ScatterTable
{
public:
    struct Entry;

    bool BSTScatterTableBase_SetAtIfNotPresentImpl(const uint32_t& key, void* first, void* second);
    uint32_t BSTScatterTableKernel_SetAtIfNotPresent(Entry* entries, uint32_t hash, const uint32_t& key, void* first, void* second);
    void BSTScatterTableBase_Rehash_2();   // grows the table

    uint8_t unknown000[0x20];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl(const uint32_t& key, void* first, void* second)
{
    uint32_t hash = HashKey(key);
    uint32_t result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, key, first, second);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_2();
        result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, key, first, second);
    }
    return result == 1;
}
}   // namespace f4m_140c17bc0

// @f4 0x140c17c50
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1058
namespace f4m_140c17c60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140c17c60

// @f4 0x140c17ce0
// BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1058
namespace f4m_140c17cf0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_140c17cf0

// @f4 0x140c17d70
// BSTScatterTableBase<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTScat   bstscattertable.h:1058
namespace f4m_140c17d80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_4(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_140c17d80

// @f4 0x140c18000
// SortedInsert<PipboyObject *,`anonymous namespace'::ItemEntrySorter,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_140c18010 {
class SortedArray;
class SortedObject;
class EntryOrder;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, SortedObject* const& entry, const EntryOrder& compare);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, SortedObject* const& entry);

int32_t SortedInsert_f(SortedArray* entries, SortedObject* const& entry, const EntryOrder& compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_140c18010

// @f4 0x140c18040
// BSScrapArray<PipboyInventoryData::StackEntry *>::BSScrapArray<PipboyInventoryData::StackEntry *>   bsscraparray.inl:23
namespace f4m_140c18050 {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140c18050 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140c18050* BSScrapArray_ctor(Rec140c18050* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace f4m_140c18050

// @f4 0x140c18070
// BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>::BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140c18080 {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140c18080 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140c18080* BSTArray_ctor(Rec140c18080* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace f4m_140c18080

// @f4 0x140c180a0
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::BSTArray<PipboyObject *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140c180b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140c180b0

// @f4 0x140c185c0
// PipboyPrimitiveValue<int>::PipboyPrimitiveValue<int>   pipboyprimitivevalue.h:72
namespace f4m_140c185d0 {
void PipboyValue_ctor(char*, void*);
extern char DAT_142d2a650[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_ctor(char* arg0, uint32_t arg1, void* arg2)
{
    PipboyValue_ctor(arg0, arg2);
    *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = arg1;
    *reinterpret_cast<char**>(arg0) = DAT_142d2a650;
    return arg0;
}
}   // namespace f4m_140c185d0

// @f4 0x140c18600
// PipboyPrimitiveValue<unsigned int>::PipboyPrimitiveValue<unsigned int>   pipboyprimitivevalue.h:72
namespace f4m_140c18610 {
// The base record of a Pipboy value binding: vtable, a serial number, two
// one-byte type/flag fields and the name.  src: reasoned name (PipboyValue)
struct PipboyValue {
    void* vfptr;                     // 0x00
    int32_t serial;                  // 0x08
    uint8_t type;                    // 0x0C
    uint8_t flags;                   // 0x0D
    uint16_t pad0E;                  // 0x0E
    const char* name;                // 0x10
};

// A value binding that stores one unsigned integer.  src: RTTI
// (PipboyPrimitiveValue<unsigned int>)
struct PipboyPrimitiveValueUInt {
    PipboyValue base;                // 0x00
    uint32_t value;                  // 0x18
};

extern "C" void* PipboyValue_ctor(void* apSelf, const char* apName);
extern "C" void* DAT_142d2a688[];    // PipboyPrimitiveValue<unsigned int> vtable

// Initialises the value binding and returns it.  src: RTTI
// (PipboyPrimitiveValue<unsigned int>::PipboyPrimitiveValue)
PipboyPrimitiveValueUInt* PipboyPrimitiveValueUInt_Construct(PipboyPrimitiveValueUInt* self, uint32_t value, const char* name)
{
    PipboyValue_ctor(self, name);
    self->base.vfptr = DAT_142d2a688;
    self->value = value;
    return self;
}
}   // namespace f4m_140c18610

// @f4 0x140c18640
// PipboyPrimitiveValue<float>::PipboyPrimitiveValue<float>   pipboyprimitivevalue.h:72
namespace f4m_140c18650 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	float f18;
};

extern void* DAT_142d2a6c0[];
void PipboyValue_ctor(Object*, unsigned __int64);

Object* PipboyPrimitiveValue_ctor_2(Object* apThis, float afArg1, unsigned __int64 auiArg2)
{
	PipboyValue_ctor(apThis, auiArg2);
	apThis->f18 = afArg1;
	apThis->pVtable = DAT_142d2a6c0;
	return apThis;
}
}   // namespace f4m_140c18650

// @f4 0x140c18680
// PipboyPrimitiveValue<BSFixedStringCS>::PipboyPrimitiveValue<BSFixedStringCS>   pipboyprimitivevalue.h:72
namespace f4m_140c18690 {
// The fixed-string primitive value of the Pipboy.  src: RTTI
struct PipboyPrimitiveValue {
    void** vtable;      // +0x00
    char pad08[0x10];
    void* value;        // +0x18  BSFixedStringCS
};

// PipboyPrimitiveValue<BSFixedStringCS> vtable.  src: RTTI
extern "C" void* DAT_142d2a5e0[];

void PipboyValue_ctor(void* self, void* arg);
void* BSFixedStringCS_ctor(void* dest, const void* source);
void BSFixedStringCS_dtor(void* self);

// Builds a fixed-string primitive value from the given string.  src: reasoned name
void* PipboyPrimitiveValue_ctor_3(PipboyPrimitiveValue* self, void* source, void* arg)
{
    PipboyValue_ctor(self, arg);
    *(void**)self = DAT_142d2a5e0;
    BSFixedStringCS_ctor(&self->value, source);
    BSFixedStringCS_dtor(source);
    return self;
}
}   // namespace f4m_140c18690

// @f4 0x140c186d0
// PipboyPrimitiveValue<bool>::PipboyPrimitiveValue<bool>   pipboyprimitivevalue.h:72
namespace f4m_140c186e0 {
extern "C" void PipboyValue_ctor(void* self, void* arg);
extern "C" void* DAT_142d2a618;

struct PipboyPrimitiveValue_bool_140c186e0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t value;
};

extern "C" PipboyPrimitiveValue_bool_140c186e0* PipboyPrimitiveValue_ctor_4(PipboyPrimitiveValue_bool_140c186e0* self, uint8_t value, void* arg)
{
    PipboyValue_ctor(self, arg);
    self->value = value;
    self->vtable = &DAT_142d2a618;
    return self;
}
}   // namespace f4m_140c186e0

// @f4 0x140c18760
// PipboyInventoryData::StackEntry::StackEntry   pipboyinventorydata.h:380
namespace f4m_140c18770 {
void InventoryInterface_Handle_ctor(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyInventoryData_StackEntry_ctor(char* arg0, char* arg1)
{
    uint32_t out1;
    *reinterpret_cast<char**>(arg0) = 0;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    out1 = value1;
    InventoryInterface_Handle_ctor((arg0 + 0x8), &out1);
    return arg0;
}
}   // namespace f4m_140c18770

// @f4 0x140c187a0
// BSScrapArray<PipboyInventoryData::StackEntry *>::~BSScrapArray<PipboyInventoryData::StackEntry *>
namespace f4m_140c187b0 {
struct PipboyInventoryData_StackEntry;  // PipboyInventoryData::StackEntry
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<PipboyInventoryData::StackEntry*, BSScrapArrayAllocator>
struct PipboyInventoryData_StackEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void PipboyInventoryData_StackEntryPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140c187b0

// @f4 0x140c187d0
// BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>::~BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140c187e0 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140c187e0

// @f4 0x140c18830
// BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>::~BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>   bstlist.inl:138
namespace f4m_140c18840 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTList_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor(void* apArg1)
{
    BSTList_Clear(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140c18840

// @f4 0x140c188c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTScat   bstscattertable.h:1024
namespace f4m_140c188d0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_3(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c188d0

// @f4 0x140c18a20
// PipboyPrimitiveValue<BSFixedStringCS>::~PipboyPrimitiveValue<BSFixedStringCS>   pipboyprimitivevalue.h:78
namespace f4m_140c18a30 {
class BSFixedStringCS;

struct BSFixedStringCS_140c18a30
{
    void BSFixedStringCS_dtor(); // destructor

    const char* data;
};

// src: RTTI
class PipboyValue
{
public:
    PipboyValue() {}
    virtual ~PipboyValue() {}

    uint8_t unk08[0x10];
};

void PipboyValue_dtor(PipboyValue* value); // base class destructor

// src: RTTI
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue() {}
    virtual ~PipboyPrimitiveValue() {}

    void PipboyPrimitiveValue_dtor();

    BSFixedStringCS_140c18a30 value; // 0x18
};

// Destructor: releases the string and runs the base destructor.
template <>
void PipboyPrimitiveValue<BSFixedStringCS>::PipboyPrimitiveValue_dtor()
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->PipboyPrimitiveValue::PipboyPrimitiveValue();
    value.BSFixedStringCS_dtor();
    PipboyValue_dtor(this);
}
}   // namespace f4m_140c18a30

// @f4 0x140c18a80
// PipboyInventoryData::ItemEntry::~ItemEntry
namespace f4m_140c18a90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTList_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void PipboyInventoryData_ItemEntry_dtor(void* apArg1)
{
    BSTList_Clear(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140c18a90

// @f4 0x140c18b00
// PipboyPrimitiveValue<int>::operator=   pipboyprimitivevalue.h:87
namespace f4m_140c18b10 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_op_assign(char* arg0, uint32_t arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x18));
    if (value1 != arg1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = arg1;
        (*reinterpret_cast<void (***)(char*)>(arg0))[5](arg0);
    }
    return arg0;
}
}   // namespace f4m_140c18b10

// @f4 0x140c18b20
// PipboyPrimitiveValue<unsigned int>::operator=   pipboyprimitivevalue.h:87
namespace f4m_140c18b30 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_op_assign_2(char* arg0, uint32_t arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x18));
    if (value1 != arg1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = arg1;
        (*reinterpret_cast<void (***)(char*)>(arg0))[5](arg0);
    }
    return arg0;
}
}   // namespace f4m_140c18b30

// @f4 0x140c18b70
// PipboyPrimitiveValue<BSFixedStringCS>::operator=   pipboyprimitivevalue.h:87
namespace f4m_140c18b80 {
void BSFixedStringCS_op_assign_2(char*);
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_op_assign_3(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value2 != value1) {
        BSFixedStringCS_op_assign_2((arg0 + 0x18));
        char* value4 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[5](arg0);
    }
    BSFixedStringCS_dtor(arg1);
    return arg0;
}
}   // namespace f4m_140c18b80

// @f4 0x140c18bb0
// PipboyPrimitiveValue<bool>::operator=   pipboyprimitivevalue.h:87
namespace f4m_140c18bc0 {
// An option object that rebuilds itself when its setting changes; slot 5 applies the change.
class Option
{
public:
    virtual ~Option();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void OnChanged();

    uint8_t unk08[0x10];
    bool enabled;  // 0x18

    Option& PipboyPrimitiveValue_op_assign_4(bool value);
};

// Sets the flag, notifying the object only when the value actually changes.
Option& Option::PipboyPrimitiveValue_op_assign_4(bool value)
{
    if (enabled != value)
    {
        enabled = value;
        OnChanged();
    }
    return *this;
}
}   // namespace f4m_140c18bc0

// @f4 0x140c18da0
// BSTSetBase<BSTSetTraits<enum ENUM_FORM_ID,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_5fb977fcfb2515b7176882f7d5d7e881> >::operator()   bstset.h:155
namespace f4m_140c18db0 {
struct Owner;
void PipboyInventoryData_RepopulateItemCardOnSection(Owner* owner, uint32_t value);

// Hands each value to the captured owner; always continues.
int BSTSetBase_SetForEachConstShimFunctor_op_call(Owner*** capture, const uint32_t* value)
{
    PipboyInventoryData_RepopulateItemCardOnSection(**capture, *value);
    return 1;
}
}   // namespace f4m_140c18db0

// @f4 0x140c19200
// BSTScatterTableEntry<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_140c19210 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c19210

// @f4 0x140c19250
// PipboyPrimitiveValue<int>::`scalar deleting destructor'
namespace f4m_140c19260 {
extern const void* const DAT_142d2a650[];
void PipboyValue_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueInt; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueInt(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d2a650;
    PipboyValue_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c19260

// @f4 0x140c192b0
// PipboyPrimitiveValue<unsigned int>::`scalar deleting destructor'
namespace f4m_140c192c0 {
extern const void* const DAT_142d2a688[];
void PipboyValue_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueUnsignedInt; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueUnsignedInt(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d2a688;
    PipboyValue_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c192c0

// @f4 0x140c19310
// PipboyPrimitiveValue<float>::`scalar deleting destructor'
namespace f4m_140c19320 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

class PipboyValue;
void PipboyValue_dtor(PipboyValue* value) throw();

class __declspec(novtable) PipboyValue
{
public:
    virtual ~PipboyValue() throw()
    {
        PipboyValue_dtor(this);
    }
};

template<class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    ~PipboyPrimitiveValue() throw() {}
    PipboyPrimitiveValue* PipboyPrimitiveValue_scalar_deleting_destructor(uint32_t flags);
};

template<>
PipboyPrimitiveValue<float>* PipboyPrimitiveValue<float>::PipboyPrimitiveValue_scalar_deleting_destructor(uint32_t flags)
{
    this->PipboyPrimitiveValue::~PipboyPrimitiveValue();

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140c19320

// @f4 0x140c19370
// PipboyPrimitiveValue<BSFixedStringCS>::`scalar deleting destructor'
namespace f4m_140c19380 {
// src: RTTI (?$PipboyPrimitiveValue@VBSFixedStringCS virtual function slot 0)
// Stand-in for the string value held by the primitive.
class BSFixedStringCS {
public:
    const char* data;
    uint32_t length;
};

void BSFixedStringCS_dtor(void* p);
void PipboyValue_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

template <class T>
class PipboyPrimitiveValue {
public:
    virtual void slot0() = 0;

    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    T value;

    PipboyPrimitiveValue(int arg);
};

template <class T>
PipboyPrimitiveValue<T>::PipboyPrimitiveValue(int arg) {
    BSFixedStringCS_dtor(&value);
    PipboyValue_dtor(this);
    if (arg & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}

template class PipboyPrimitiveValue<BSFixedStringCS>;
}   // namespace f4m_140c19380

// @f4 0x140c193e0
// PipboyPrimitiveValue<bool>::`scalar deleting destructor'
namespace f4m_140c193f0 {
extern const void* const DAT_142d2a618[];
void PipboyValue_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueBool; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueBool(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d2a618;
    PipboyValue_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c193f0

// @f4 0x140c19440
// PipboyInventoryData::ItemEntry::`scalar deleting destructor'
namespace f4m_140c19450 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTList_Clear(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyInventoryData_ItemEntry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTList_Clear(apArg1, apArg2);
    void* value6 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value4 = apArg1->m0;
        if (DAT_1438cce00 != 2)
        {
            void* value2 = apArg1->m0;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value4 = value2;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value4, 0);
        apArg1->m0 = 0;
        value6 = value4;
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
}   // namespace f4m_140c19450

// @f4 0x140c194e0
// PipboyInventoryData::`scalar deleting destructor'
namespace f4m_140c194f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyInventoryData;

void PipboyInventoryData_dtor(PipboyInventoryData* object);  // PipboyInventoryData's destructor

// src: RTTI (slot 0 of PipboyInventoryData's vtable, .?AVPipboyInventoryData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyInventoryData* object, unsigned int flags)
{
    PipboyInventoryData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c194f0

// @f4 0x140c19540
// PipboyInventoryData::StackEntry::`scalar deleting destructor'
namespace f4m_140c19550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void InventoryInterface_Handle_dtor(void*, int);

void* PipboyInventoryData_StackEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InventoryInterface_Handle_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140c19550

// @f4 0x140c195a0
// BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140c195b0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_140c195b0

// @f4 0x140c19600
// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c19610 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140c19610

// @f4 0x140c19660
// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c19670 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140c19670

// @f4 0x140c196c0
// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c196d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140c196d0

// @f4 0x140c19750
// BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>::AddBack   bstlist.inl:311
namespace f4m_140c19760 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

namespace BSGraphics {
namespace RenderTargetManager {
    struct TargetHandle;
}
}

struct BSTListHeapAllocator {
    static void* Allocate(uint64_t size) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    }
};

template <typename T, typename Allocator>
class BSTList {
public:
    struct Node {
        Node* pNext;
        Node* pPrev;
        T kItem;
    };
    Node* AllocNode() { return static_cast<Node*>(Allocator::Allocate(sizeof(Node))); }
    bool AddBack_140c19760(T const& aValue);
    Node* pHead;
};

// src: PC_PDB_2019 0x140c19760
bool BSTList<BSGraphics::RenderTargetManager::TargetHandle*, BSTListHeapAllocator>::AddBack_140c19760(BSGraphics::RenderTargetManager::TargetHandle* const& aValue) {
    bool bResult = false;
    if (!pHead) {
        pHead = AllocNode();
        if (pHead) {
            pHead->pNext = pHead;
            pHead->pPrev = pHead;
        }
    }
    if (pHead) {
        Node* pNode = AllocNode();
        if (pNode) {
            new (&pNode->kItem) BSGraphics::RenderTargetManager::TargetHandle*(aValue);
            pNode->pNext = pHead;
            pNode->pPrev = pHead->pPrev;
            pHead->pPrev->pNext = pNode;
            pHead->pPrev = pNode;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140c19760

// @f4 0x140c19860
// BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c19870 {
struct PipboyInventoryData_StackEntry;  // PipboyInventoryData::StackEntry
class ScrapHeap;

// BSTArray<PipboyInventoryData::StackEntry*, BSScrapArrayAllocator>
struct PipboyInventoryData_StackEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PipboyInventoryData_StackEntryPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PipboyInventoryData_StackEntry*));
}
}   // namespace f4m_140c19870

// @f4 0x140c198a0
// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c198b0 {
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent;  // BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>

// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent*));
}
}   // namespace f4m_140c198b0

// @f4 0x140c198e0
// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c198f0 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkActorEquipManagerEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkActorEquipManagerEvent_Event*));
}
}   // namespace f4m_140c198f0

// @f4 0x140c19920
// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c19930 {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPerkValueEvents_PerkValueChangedEvent*));
}
}   // namespace f4m_140c19930

// @f4 0x140c19960
// BSTListHeapAllocator<PipboyInventoryData::StackEntry *>::Allocate   bstlist.inl:1306
namespace f4m_140c19970 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_140c19970

// @f4 0x140c199a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c199b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c199b0

// @f4 0x140c199f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c19a00 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c19a00

// @f4 0x140c19a40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140c19a50 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c19a50

// @f4 0x140c19a90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140c19aa0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c19aa0

// @f4 0x140c19c10
// BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c19c20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140c19c20

// @f4 0x140c19c80
// BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>::Clear   bstlist.inl:970
namespace f4m_140c19c90 {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;

void BSTList_Clear(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace f4m_140c19c90

// @f4 0x140c19df0
// BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_140c19e00 {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* initState);

bool BSTList_CreateList(ListNode** result)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ListNode* node = (ListNode*)DAT_1438cc980.Allocate(0x18, 0, false);
    *result = node;
    if (node != NULL)
    {
        node->next = node;
        (*result)->prev = *result;
    }
    return *result != NULL;
}
}   // namespace f4m_140c19e00

// @f4 0x140c19e50
// BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_140c19e60 {
// BSTList_CreateNode: makes a new 24-byte node on the heap and builds a copy of the given value in it; returns the node (or
// null). The list's own fields are not used. The list, its node and the value are private stand-ins in own words;
// MemoryManager::Allocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct NodeValue
{
    void* data;
};

struct ListNode
{
    ListNode* links[2];
    NodeValue value;
};

struct NodeList
{
    ListNode* BSTList_CreateNode(const NodeValue& value);
};

ListNode* NodeList::BSTList_CreateNode(const NodeValue& value)
{
    ListNode* node = static_cast<ListNode*>(GetMemoryManager().Allocate(sizeof(ListNode), 0, false));
    if (node)
        new (&node->value) NodeValue(value);
    return node;
}
}   // namespace f4m_140c19e60

// @f4 0x140c19eb0
// BSTListHeapAllocator<PipboyInventoryData::StackEntry *>::Deallocate   bstlist.inl:1314
namespace f4m_140c19ec0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c19ec0

// @f4 0x140c19ef0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c19f00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c19f00

// @f4 0x140c19f30
// BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_140c19f40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_140c19f40

// @f4 0x140c1a0b0
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:301
namespace f4m_140c1a0c0 {
// One entry of the hash map: key, value, chain link.
struct Entry140c1a0c0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140c1a0c0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140c1a0c0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140c1a0c0* sentinel;   // 10 (end of chain)

    Entry140c1a0c0* BSTScatterTableKernel_GetAt_4(Entry140c1a0c0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140c1a0c0* ScatterTable140c1a0c0::BSTScatterTableKernel_GetAt_4(Entry140c1a0c0* entries, uint32_t hash, const uint32_t& key)
{
    Entry140c1a0c0* result = NULL;
    if (entries != NULL)
    {
        Entry140c1a0c0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140c1a0c0

// @f4 0x140c1a110
// BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:301
namespace f4m_140c1a120 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c1a120

// @f4 0x140c1a1c0
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1133
namespace f4m_140c1a1d0 {
struct Entry140c1a1d0 {
    uint32_t key;
    uint32_t unk04;
    void* value;
    Entry140c1a1d0* next;
};

struct Table140c1a1d0 {
    uint32_t unk00;
    uint32_t capacity;
    uint8_t unk08[0x8];
    Entry140c1a1d0* sentinel;
    uint8_t unk18[0x8];
    Entry140c1a1d0* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks the key up in the table and copies its value out when present.
bool BSTScatterTableBase_GetAtImpl(Table140c1a1d0* table, const uint32_t* key, void** value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    Entry140c1a1d0* found = nullptr;
    if (table->entries) {
        Entry140c1a1d0* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool present = found != nullptr;
    if (present)
        *value = found->value;
    return present;
}
}   // namespace f4m_140c1a1d0

// @f4 0x140c1a250
// BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1133
namespace f4m_140c1a260 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_2(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140c1a260

// @f4 0x140c1a2f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTScat   bstscattertable.h:1133
namespace f4m_140c1a300 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _140c1a300_Entry {
    uint64_t val;
    _140c1a300_Entry* next;
};

struct _140c1a300_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _140c1a300_Entry* sentinel;
    uint64_t f18;
    _140c1a300_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_140c1a300(const uint64_t* key, uint64_t* out);
};

bool _140c1a300_Table::Find_140c1a300(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    BSCRC32_GenerateCRC(&h, *key, 0);
    _140c1a300_Entry* found = 0;
    if (entries) {
        _140c1a300_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_140c1a300

// @f4 0x140c1a390
// BSTSetBase<BSTSetTraits<BGSInventoryItem::Stack const *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_140c1a3a0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c1a3a0 { uint64_t key; ScatterEntry_140c1a3a0* next; };

struct ScatterTable_140c1a3a0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c1a3a0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c1a3a0* entries;

    __forceinline ScatterEntry_140c1a3a0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140c1a3a0* result = 0;
        if (entries) {
            ScatterEntry_140c1a3a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c1a3a0 {
    uint8_t pad0[0x8];
    ScatterTable_140c1a3a0 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_140c1a3a0(Owner_140c1a3a0* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_140c1a3a0

// @f4 0x140c1a420
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_140c1a430 {
// BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry*>: one slot of the hash table.
struct IntPipboyInventoryData_ItemEntryEntry {
    uint32_t key;
    void* value;
    IntPipboyInventoryData_ItemEntryEntry* next;
};

// BSTScatterTableKernel for keys int and values PipboyInventoryData::ItemEntry*: the counts of a hash table.
struct IntPipboyInventoryData_ItemEntryEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    IntPipboyInventoryData_ItemEntryEntry* GetNewEntry(IntPipboyInventoryData_ItemEntryEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
IntPipboyInventoryData_ItemEntryEntry* IntPipboyInventoryData_ItemEntryEntryKernel::GetNewEntry(IntPipboyInventoryData_ItemEntryEntry* entries)
{
    IntPipboyInventoryData_ItemEntryEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c1a430

// @f4 0x140c1a480
// BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:236
namespace f4m_140c1a490 {
// BSTScatterTableEntry<BGSComponent*, PipboyObject*>: one slot of the hash table.
struct BGSComponentPipboyObjectEntry {
    void* key;
    void* value;
    BGSComponentPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys BGSComponent* and values PipboyObject*: the counts of a hash table.
struct BGSComponentPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSComponentPipboyObjectEntry* GetNewEntry(BGSComponentPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSComponentPipboyObjectEntry* BGSComponentPipboyObjectEntryKernel::GetNewEntry(BGSComponentPipboyObjectEntry* entries)
{
    BGSComponentPipboyObjectEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c1a490

// @f4 0x140c1a4e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTSc   bstscattertable.h:236
namespace f4m_140c1a4f0 {
struct HashEntry_140c1a4f0
{
    uint64_t value;     // 00
    HashEntry_140c1a4f0* next;    // 08
};

struct HashTable_140c1a4f0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c1a4f0* BSTScatterTableKernel_GetNewEntry_3(HashTable_140c1a4f0* table, HashEntry_140c1a4f0* entries)
{
    HashEntry_140c1a4f0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c1a4f0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c1a4f0

// @f4 0x140c1a530
// BSTScatterTableKernel<BSTScatterTableTraits<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:236
namespace f4m_140c1a540 {
struct HashEntry_140c1a540
{
    uint64_t value;     // 00
    HashEntry_140c1a540* next;    // 08
};

struct HashTable_140c1a540
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c1a540* BSTScatterTableKernel_GetNewEntry_4(HashTable_140c1a540* table, HashEntry_140c1a540* entries)
{
    HashEntry_140c1a540* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c1a540* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c1a540

// @f4 0x140c1a580
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:171
namespace f4m_140c1a590 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140c1a590

// @f4 0x140c1a5a0
// BSTScatterTableKernel<BSTScatterTableTraits<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:171
namespace f4m_140c1a5b0 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c1a5b0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c1a5b0(const Entry_140c1a5b0* a_it, const Entry_140c1a5b0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c1a5b0* BSTScatterTableKernel_GetOccupied_2(Entry_140c1a5b0* a_begin, Entry_140c1a5b0* a_end)
{
    while (IsEmpty_140c1a5b0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c1a5b0

// @f4 0x140c1a5c0
// PipboyPrimitiveValue<int>::GetType   pipboyprimitivevalue.h:234
namespace f4m_140c1a5d0 {
unsigned char PipboyPrimitiveValue_GetType(void* self)
{
    return 3;
}
}   // namespace f4m_140c1a5d0

// @f4 0x140c1a5d0
// PipboyPrimitiveValue<unsigned int>::GetType   pipboyprimitivevalue.h:235
namespace f4m_140c1a5e0 {
// Returns the constant byte value.
uint8_t PipboyPrimitiveValue_GetType_2()
{
    return 4;
}
}   // namespace f4m_140c1a5e0

// @f4 0x140c1a5e0
// PipboyPrimitiveValue<float>::GetType   pipboyprimitivevalue.h:236
namespace f4m_140c1a5f0 {
// Returns the constant byte value.
uint8_t PipboyPrimitiveValue_GetType_3()
{
    return 5;
}
}   // namespace f4m_140c1a5f0

// @f4 0x140c1a5f0
// PipboyPrimitiveValue<BSFixedStringCS>::GetType   pipboyprimitivevalue.h:238
namespace f4m_140c1a600 {
// Type-code accessor for the BSFixedStringCS specialization of
// PipboyPrimitiveValue (virtual slot 4): the string primitive's code is 6.
unsigned char PipboyPrimitiveValue_GetType_4()
{
    return 6;
}
}   // namespace f4m_140c1a600

// @f4 0x140c1a600
// PipboyPrimitiveValue<bool>::GetType   pipboyprimitivevalue.h:231
namespace f4m_140c1a610 {
template <class T>
class PipboyPrimitiveValue;

template <>
class PipboyPrimitiveValue<bool> {
public:
    virtual bool PipboyPrimitiveValue_GetType_5() const;
};

bool PipboyPrimitiveValue<bool>::PipboyPrimitiveValue_GetType_5() const
{
    return false;
}
}   // namespace f4m_140c1a610

// @f4 0x140c1a610
// BSTHashMapBase<BSTHashMapTraits<int,PipboyInventoryData::ItemEntry *,BSTDefaultScatterTable<int,PipboyInventoryData::ItemEntry *> > >::GetValue   bsthashmap.h:394
namespace f4m_140c1a620 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c1a620

// @f4 0x140c1a630
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1369
namespace f4m_140c1a640 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTScatterTableBase_GetValueImpl(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c1a640

// @f4 0x140c1a650
// BSTScatterTableDefaultHashPolicy<BGSComponent const *>::Hash   bstscattertable.h:1634
namespace f4m_140c1a660 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140c1a660

// @f4 0x140c1a670
// BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>::Hash   bstscattertable.h:1634
namespace f4m_140c1a680 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_2(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140c1a680

// @f4 0x140c1a690
// BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>::Hash   bstscattertable.h:1634
namespace f4m_140c1a6a0 {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t flag);

uint32_t BSTScatterTableDefaultHashPolicy_Hash_3(void* self, const uint32_t* key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, *key, 0);
    return result;
}
}   // namespace f4m_140c1a6a0

// @f4 0x140c1a7d0
// `anonymous namespace'::ItemEntrySorter::HealthSorter   pipboyinventorydata.cpp:1153
namespace f4m_140c1a7e0 {
extern "C" void* BGSInventoryItem_GetInstanceData(void* self, uint32_t a);

struct Cls_140c1a7e0 {
    uint8_t unk00[0x78];
};

extern "C" int ItemEntrySorter_HealthSorter(void* a1, void* a2, uint32_t a3, void* a4, uint32_t a5)
{
    void* rsi;
    if (a2 != nullptr) {
        rsi = BGSInventoryItem_GetInstanceData(a2, a3);
    } else {
        rsi = nullptr;
    }
    void* rdi;
    if (a4 != nullptr) {
        rdi = BGSInventoryItem_GetInstanceData(a4, a5);
    } else {
        rdi = nullptr;
    }
    int result = 0;
    if (rsi != nullptr && rdi != nullptr) {
        void** vtbl1 = *reinterpret_cast<void***>(rsi);
        uint32_t v1 = reinterpret_cast<uint32_t(*)(void*)>(vtbl1[0xf])(rsi);
        void** vtbl2 = *reinterpret_cast<void***>(rdi);
        uint32_t v2 = reinterpret_cast<uint32_t(*)(void*)>(vtbl2[0xf])(rdi);
        if (v2 > v1) {
            return 1;
        }
        if (v1 > v2) {
            result = -1;
        }
    }
    return result;
}
}   // namespace f4m_140c1a7e0

// @f4 0x140c1a8f0
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140c1a900 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140c1a900

// @f4 0x140c1a960
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140c1a970 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140c1a970

// @f4 0x140c1ab40
// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c1ab50 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140c1ab50

// @f4 0x140c1ab70
// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c1ab80 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActorEquipManagerEvent_Event*));
}
}   // namespace f4m_140c1ab80

// @f4 0x140c1aba0
// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c1abb0 {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPerkValueEvents_PerkValueChangedEvent*));
}
}   // namespace f4m_140c1abb0

// @f4 0x140c1abd0
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c1abe0 {
struct PipboyObject;  // PipboyObject

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>
struct PipboyObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void PipboyObjectPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(PipboyObject*));
}
}   // namespace f4m_140c1abe0

// @f4 0x140c1ac00
// BSTScatterTableKernel<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTSc   bstscattertable.h:148
namespace f4m_140c1ac10 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140c1ac10

// @f4 0x140c1ac10
// PipboyPrimitiveValue<int>::OnValueChanged   pipboyprimitivevalue.h:102
namespace f4m_140c1ac20 {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace f4m_140c1ac20

// @f4 0x140c1ac20
// PipboyPrimitiveValue<unsigned int>::OnValueChanged   pipboyprimitivevalue.h:102
namespace f4m_140c1ac30 {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_OnValueChanged_2(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace f4m_140c1ac30

// @f4 0x140c1ac30
// PipboyPrimitiveValue<float>::OnValueChanged   pipboyprimitivevalue.h:102
namespace f4m_140c1ac40 {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_OnValueChanged_3(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace f4m_140c1ac40

// @f4 0x140c1ac40
// PipboyPrimitiveValue<BSFixedStringCS>::OnValueChanged   pipboyprimitivevalue.h:102
namespace f4m_140c1ac50 {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_OnValueChanged_4(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace f4m_140c1ac50

// @f4 0x140c1ac50
// PipboyPrimitiveValue<bool>::OnValueChanged   pipboyprimitivevalue.h:102
namespace f4m_140c1ac60 {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_OnValueChanged_5(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace f4m_140c1ac60

// @f4 0x140c1ac60
// ActorValue::QARMOR_PERKS   actorvalue.h:198
namespace f4m_140c1ac70 {
// The engine's process-wide singleton. Only the fields this unit touches are named.
struct EngineSingleton {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

EngineSingleton* BSTSingletonImplicit_QInstance();

// Returns the pointer stored at offset 0x38 of the process-wide singleton.
void* ActorValue_QARMOR_PERKS()
{
    return BSTSingletonImplicit_QInstance()->unk38;
}
}   // namespace f4m_140c1ac70

// @f4 0x140c1ac90
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:360
namespace f4m_140c1aca0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c1aca0

// @f4 0x140c1acf0
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1138
namespace f4m_140c1ad00 {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c1ad00

// @f4 0x140c1ae40
// BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c1ae50 {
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
}   // namespace f4m_140c1ae50

// @f4 0x140c1aff0
// BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c1b000 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c1b000

// @f4 0x140c1b1a0
// BSTEventSource<ActorEquipManagerEvent::Event>::RegisterSink   bstevent.h:131
namespace f4m_140c1b1b0 {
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
void BSTEventSource_RegisterSink_3(RegistrationLists* lists, void* item)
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
}   // namespace f4m_140c1b1b0

// @f4 0x140c1b350
// BSTEventSource<InventoryInterface::FavoriteChangedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c1b360 {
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
void BSTEventSource_RegisterSink_4(RegistrationLists* lists, void* item)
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
}   // namespace f4m_140c1b360

// @f4 0x140c1b500
// BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c1b510 {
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
void BSTEventSource_RegisterSink_5(RegistrationLists* lists, void* item)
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
}   // namespace f4m_140c1b510

// @f4 0x140c1b6b0
// BSTEventSource<PerkValueEvents::PerkValueChangedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c1b6c0 {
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
void BSTEventSource_RegisterSink_6(RegistrationLists* lists, void* item)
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
}   // namespace f4m_140c1b6c0

// @f4 0x140c1b860
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:916
namespace f4m_140c1b870 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140c1b870
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_140c1b870* next;
};

struct Table_FUN_140c1b870
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c1b870* entries;
};

void BSTScatterTableKernel_SetAt_4(Table_FUN_140c1b870* table, Entry_FUN_140c1b870* entries, unsigned int hash, Entry_FUN_140c1b870* source);

void BSTScatterTableBase_Rehash(Table_FUN_140c1b870* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c1b870* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c1b870* entries = (Entry_FUN_140c1b870*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c1b870), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c1b870* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c1b870

// @f4 0x140c1b970
// BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:916
namespace f4m_140c1b980 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_5(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_5(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c1b980

// @f4 0x140c1ba80
// BSTScatterTableBase<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTScat   bstscattertable.h:916
namespace f4m_140c1ba90 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_140c1ba90
{
    unsigned __int64 key;
    Entry_FUN_140c1ba90* next;
};

struct Table_FUN_140c1ba90
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c1ba90* entries;
};

void BSTScatterTableKernel_SetAt_6(Table_FUN_140c1ba90* table, Entry_FUN_140c1ba90* entries, unsigned int hash, Entry_FUN_140c1ba90* source);

void BSTScatterTableBase_Rehash_4(Table_FUN_140c1ba90* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c1ba90* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c1ba90* entries = (Entry_FUN_140c1ba90*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c1ba90), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c1ba90* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_6(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c1ba90

// @f4 0x140c1bb90
// BSTScatterTableBase<BSTScatterTableTraits<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:916
namespace f4m_140c1bba0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140c1bba0
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140c1bba0* next;
};

struct Table_FUN_140c1bba0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c1bba0* entries;
};

void BSTScatterTableKernel_SetAt_7(Table_FUN_140c1bba0* table, Entry_FUN_140c1bba0* entries, unsigned int hash, Entry_FUN_140c1bba0* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_140c1bba0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c1bba0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c1bba0* entries = (Entry_FUN_140c1bba0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c1bba0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c1bba0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_7(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c1bba0

// @f4 0x140c1bca0
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140c1bcb0 {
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
}   // namespace f4m_140c1bcb0

// @f4 0x140c1bd00
// BSTHashMapBase<BSTHashMapTraits<int,PipboyInventoryData::ItemEntry *,BSTDefaultScatterTable<int,PipboyInventoryData::ItemEntry *> > >::Remove   bsthashmap.h:238
namespace f4m_140c1bd10 {
struct UnkMap_140c1bd10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c1bd10
{
    uint64_t unk00;
    UnkMap_140c1bd10 map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_140c1bd10* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_140c1bd10* a_this, const uint32_t* a_key)
{
    UnkMap_140c1bd10* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c1bd10

// @f4 0x140c1bd50
// BSTHashMapBase<BSTHashMapTraits<BGSComponent const *,PipboyObject *,BSTDefaultScatterTable<BGSComponent const *,PipboyObject *> > >::Remove   bsthashmap.h:238
namespace f4m_140c1bd60 {
struct UnkTable_140c1bd60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140c1bd60
{
    uint64_t unk00;
    UnkTable_140c1bd60 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_140c1bd60* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_2(UnkOwner_140c1bd60* owner, uint64_t* key)
{
    UnkTable_140c1bd60* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140c1bd60

// @f4 0x140c1bda0
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:691
namespace f4m_140c1bdb0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_140c1bdb0

// @f4 0x140c1bdc0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:691
namespace f4m_140c1bdd0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, entries, count, key, &removed);
}
}   // namespace f4m_140c1bdd0

// @f4 0x140c1bde0
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140c1bdf0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140c1bdf0

// @f4 0x140c1be80
// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c1be90 {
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
}   // namespace f4m_140c1be90

// @f4 0x140c1bee0
// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c1bef0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140c1bef0

// @f4 0x140c1bf40
// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c1bf50 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140c1bf50

// @f4 0x140c1bfa0
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1159
namespace f4m_140c1bfb0 {
struct UnkMap_140c1bfb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_140c1bfb0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_140c1bfb0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c1bfb0

// @f4 0x140c1bff0
// BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1159
namespace f4m_140c1c000 {
struct HashMap_140c1c000
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashMap_140c1c000* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_2(HashMap_140c1c000* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c1c000

// @f4 0x140c1c040
// PipboyPrimitiveValue<BSFixedStringCS>::SerialiseString   pipboyprimitivevalue.h:216
namespace f4m_140c1c050 {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t BSFixedStringCS_QLength(void* data);
void* BSFixedStringCS_QString(void* data);
void BSBinarySerializer_Serialize_4(void* source, void* data, uint32_t count);

void PipboyPrimitiveValue_SerialiseString(ObjectData* object, void* source)
{
    uint32_t count = BSFixedStringCS_QLength(&object->unknown018);
    void* data = BSFixedStringCS_QString(&object->unknown018);
    BSBinarySerializer_Serialize_4(source, data, count);
}
}   // namespace f4m_140c1c050

// @f4 0x140c1c090
// PipboyPrimitiveValue<BSFixedStringCS>::SerialiseString   pipboyprimitivevalue.h:159
namespace f4m_140c1c0a0 {
struct FixedString
{
    const char* entry;
};

struct NamedResource
{
    uint8_t resourceState[0x18];
    FixedString name;
};

struct StaticString
{
    const char* text;
};

struct JsonValue
{
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

const char* BSFixedStringCS_QString(const FixedString* name);
JsonValue* Json_Value_ctor(JsonValue* value, const StaticString& text);
void Json_Value_op_assign(JsonValue* destination, JsonValue* replacement);

void PipboyPrimitiveValue_SerialiseString_2(const NamedResource* resource, JsonValue* destination)
{
    StaticString text = { BSFixedStringCS_QString(&resource->name) };
    JsonValue replacement;
    Json_Value_op_assign(destination, Json_Value_ctor(&replacement, text));
}
}   // namespace f4m_140c1c0a0

// @f4 0x140c1c0f0
// PipboyPrimitiveValue<int>::Serialize   pipboyprimitivevalue.h:119
namespace f4m_140c1c100 {
// The engine's generic Pipboy value object (0x28 bytes): 64-bit payload at 0,
// flag word at 8, and three operands at 0x10/0x18/0x20.
// src: RTTI (class keys and vtable).
class PipboyValue {
public:
    PipboyValue(const PipboyValue& other);
    ~PipboyValue();

    uint64_t payload;
    uint32_t flags;
    uint32_t flagsHigh;
    void* operand10;
    void* operand18;
    void* operand20;
};

// PipboyPrimitiveValue<int> stores its primitive payload at 0x18.
struct PipboyPrimitiveValueInt {
    unsigned char pad[0x18];
    int value;
};

// Builds a PipboyValue from an integer value (out-of-line engine routine).
PipboyValue Json_Value_ctor_2(int value);

// Copy-assigns a PipboyValue by value (out-of-line engine routine).
PipboyValue& Json_Value_op_assign(PipboyValue* self, PipboyValue other);

// src: RTTI, ?$PipboyPrimitiveValue@H virtual function slot 2.
PipboyValue* PipboyPrimitiveValue_Serialize(PipboyPrimitiveValueInt* self, PipboyValue* other)
{
    return &Json_Value_op_assign(other, Json_Value_ctor_2(self->value));
}
}   // namespace f4m_140c1c100

// @f4 0x140c1c140
// PipboyPrimitiveValue<unsigned int>::Serialize   pipboyprimitivevalue.h:119
namespace f4m_140c1c150 {
struct Object;
struct Localm38;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
};

struct Localm38
{
	char pad00[0x30];
};

unsigned __int64 Json_Value_ctor_3(void*, unsigned int);
void Json_Value_op_assign(unsigned __int64, unsigned __int64);

void PipboyPrimitiveValue_Serialize_2(Object* apThis, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	unsigned __int64 r0 = Json_Value_ctor_3(&kLocalm38, apThis->u18);
	Json_Value_op_assign(auiArg1, r0);
}
}   // namespace f4m_140c1c150

// @f4 0x140c1c190
// PipboyPrimitiveValue<float>::Serialize   pipboyprimitivevalue.h:119
namespace f4m_140c1c1a0 {
// Initialises the value record.  src: reasoned name
extern "C" void* Json_Value_ctor_4(void* aOut, double aValue);

// Moves the record into the destination.  src: reasoned name
extern "C" void Json_Value_op_assign(void* aDest, void* aValue);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x18];
    float m_f18;  // 0x18
};

// The value record.  src: reasoned name
struct Value
{
    char m_auData[0x28];
};

// Builds a value from the owner's float and moves it to the destination.
// src: reasoned name
void PipboyPrimitiveValue_Serialize_3(Self* self, void* a2)
{
    Value local;
    Value* value = (Value*)Json_Value_ctor_4(&local, self->m_f18);
    Json_Value_op_assign(a2, value);
}
}   // namespace f4m_140c1c1a0

// @f4 0x140c1c1c0
// PipboyPrimitiveValue<BSFixedStringCS>::Serialize   pipboyprimitivevalue.h:200
namespace f4m_140c1c1d0 {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t BSFixedStringCS_QLength(void* data);
void* BSFixedStringCS_QString(void* data);
void BSBinarySerializer_Serialize_4(void* source, void* data, uint32_t count);

void PipboyPrimitiveValue_Serialize_4(ObjectData* object, void* source)
{
    uint32_t count = BSFixedStringCS_QLength(&object->unknown018);
    void* data = BSFixedStringCS_QString(&object->unknown018);
    BSBinarySerializer_Serialize_4(source, data, count);
}
}   // namespace f4m_140c1c1d0

// @f4 0x140c1c210
// PipboyPrimitiveValue<BSFixedStringCS>::Serialize   pipboyprimitivevalue.h:143
namespace f4m_140c1c220 {
// ?$PipboyPrimitiveValue@VBSFixedStringCS@@, virtual slot 2.  src: RTTI.

struct BSFixedStringCS {
    void* data;          // 0x00
    uint32_t flags;      // 0x08
    uint32_t gap0c;      // 0x0c
    void* gap10;         // 0x10
    void* gap18;         // 0x18
    void* gap20;         // 0x20
};

struct PipboyPrimitiveValueString {
    uint8_t gap00[0x18];
    BSFixedStringCS value;  // 0x18
};

extern "C" void* BSFixedStringCS_QString(void* obj);
extern "C" BSFixedStringCS* Json_Value_ctor(BSFixedStringCS* dst, void** src);
extern "C" BSFixedStringCS* Json_Value_op_assign(BSFixedStringCS* a, BSFixedStringCS* b);

void PipboyPrimitiveValue_Serialize_5(PipboyPrimitiveValueString* self, BSFixedStringCS* out)
{
    void* raw = BSFixedStringCS_QString(&self->value);
    BSFixedStringCS tmp;
    Json_Value_op_assign(out, Json_Value_ctor(&tmp, &raw));
}
}   // namespace f4m_140c1c220

// @f4 0x140c1c270
// PipboyPrimitiveValue<bool>::Serialize   pipboyprimitivevalue.h:119
namespace f4m_140c1c280 {
struct Source
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

struct Local
{
    uint8_t unknown000[0x30];
};

void* Json_Value_ctor_5(void* destination, uint8_t value);
void Json_Value_op_assign(void* object, void* value);

void PipboyPrimitiveValue_Serialize_6(Source* source, void* object)
{
    Local local;
    void* value = Json_Value_ctor_5(&local, source->unknown018);
    Json_Value_op_assign(object, value);
}
}   // namespace f4m_140c1c280

// @f4 0x140c1c2a0
// PipboyPrimitiveValue<int>::SerializeChanges   pipboyprimitivevalue.h:167
namespace f4m_140c1c2b0 {
extern "C" void PipboyValue_SerializeChanges(void* self);
extern "C" void BSByteBuffer_Write(void* dst, void* src, uint32_t size);

extern "C" void PipboyPrimitiveValue_SerializeChanges(void* self, void* src)
{
    PipboyValue_SerializeChanges(self);
    void* p = *reinterpret_cast<void**>(src);
    BSByteBuffer_Write(p, reinterpret_cast<uint8_t*>(self) + 0x18, 4);
}
}   // namespace f4m_140c1c2b0

// @f4 0x140c1c2e0
// PipboyPrimitiveValue<unsigned int>::SerializeChanges   pipboyprimitivevalue.h:167
namespace f4m_140c1c2f0 {
extern "C" void PipboyValue_SerializeChanges(void* self);
extern "C" void BSByteBuffer_Write(void* dst, void* src, uint32_t size);

extern "C" void PipboyPrimitiveValue_SerializeChanges_2(void* self, void* src)
{
    PipboyValue_SerializeChanges(self);
    void* p = *reinterpret_cast<void**>(src);
    BSByteBuffer_Write(p, reinterpret_cast<uint8_t*>(self) + 0x18, 4);
}
}   // namespace f4m_140c1c2f0

// @f4 0x140c1c320
// PipboyPrimitiveValue<float>::SerializeChanges   pipboyprimitivevalue.h:167
namespace f4m_140c1c330 {
class PipboyValue_FUN_140c47b20
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Serialize(void** stream);     // slot 3
    void PipboyValue_SerializeChanges() throw();
};

void BSByteBuffer_Write(void* stream, void* data, uint32_t size) throw();

template <class T>
class PipboyPrimitiveValue : public PipboyValue_FUN_140c47b20
{
public:
    virtual void Serialize(void** stream);

    char pad[0x10];
    T value;        // 0x18
};

template <class T>
void PipboyPrimitiveValue<T>::Serialize(void** stream)
{
    PipboyValue_SerializeChanges();
    BSByteBuffer_Write(*stream, &value, 4);
}

template class PipboyPrimitiveValue<float>;
}   // namespace f4m_140c1c330

// @f4 0x140c1c360
// PipboyPrimitiveValue<BSFixedStringCS>::SerializeChanges   pipboyprimitivevalue.h:167
namespace f4m_140c1c370 {
extern "C" void PipboyValue_SerializeChanges(void* self);
extern "C" uint32_t BSFixedStringCS_QLength(void* self);
extern "C" void* BSFixedStringCS_QString(void* self);
extern "C" void BSBinarySerializer_Serialize_4(void* dst, void* src, uint32_t size);

struct Obj_140c1c370 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void PipboyPrimitiveValue_SerializeChanges_3(Obj_140c1c370* self, void* dst)
{
    PipboyValue_SerializeChanges(self);
    uint32_t size = BSFixedStringCS_QLength(&self->unk18);
    void* src = BSFixedStringCS_QString(&self->unk18);
    BSBinarySerializer_Serialize_4(dst, src, size);
}
}   // namespace f4m_140c1c370

// @f4 0x140c1c3b0
// PipboyPrimitiveValue<bool>::SerializeChanges   pipboyprimitivevalue.h:167
namespace f4m_140c1c3c0 {
void PipboyValue_SerializeChanges(char*);
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyPrimitiveValue_SerializeChanges_4(char* arg0, char* arg1)
{
    PipboyValue_SerializeChanges(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    BSByteBuffer_Write(value2, (arg0 + 0x18), 1);
}
}   // namespace f4m_140c1c3c0

// @f4 0x140c1c410
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_140c1c420 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140c1c420

// @f4 0x140c1c560
// BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:370
namespace f4m_140c1c570 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_5(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_5(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_2(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c1c570

// @f4 0x140c1c6b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTSc   bstscattertable.h:370
namespace f4m_140c1c6c0 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_6(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140c1c6c0

// @f4 0x140c1c850
// BSTScatterTableKernel<BSTScatterTableTraits<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:370
namespace f4m_140c1c860 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_7(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140c1c860

// @f4 0x140c1c9e0
// BSTScatterTableBase<BSTScatterTableTraits<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1120
namespace f4m_140c1c9f0 {
// src: PC_PDB_2019 0x140c1c9f0

extern "C" void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" int BSTScatterTableKernel_SetAtIfNotPresent(void* self, void* table, uint32_t crc, const uint32_t& key, const uint32_t& value, void* functor);
extern "C" void BSTScatterTableBase_Rehash_2(void* self);

struct NoOpFunctor { };
struct Table { uint8_t pad[0x20]; void* entries; };

bool BSTScatterTableBase_SetAtIfNotPresentImpl_2(Table* self, const uint32_t& key, const uint32_t& value)
{
    uint32_t crcRaw;
    BSCRC32_GenerateCRC_2(crcRaw, key, 0);
    uint32_t crc = crcRaw;
    NoOpFunctor functor;
    int result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->entries, crc, key, value, &functor);
    while (result == 0) {
        BSTScatterTableBase_Rehash_2(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->entries, crc, key, value, &functor);
    }
    return result == 1;
}
}   // namespace f4m_140c1c9f0

// @f4 0x140c1ca80
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1077
namespace f4m_140c1ca90 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c1ca90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140c1ca90* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140c1ca90* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_140c1ca90* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140c1ca90

// @f4 0x140c1cb10
// BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSComponent const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1077
namespace f4m_140c1cb20 {
struct HashMap_140c1cb20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140c1cb20* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_140c1cb20* map);

void BSTScatterTableBase_SetAtImpl_5(HashMap_140c1cb20* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_140c1cb20

// @f4 0x140c1cba0
// BSTScatterTableBase<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTScat   bstscattertable.h:1077
namespace f4m_140c1cbb0 {
struct HashMap_140c1cbb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_140c1cbb0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_140c1cbb0* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_140c1cbb0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_140c1cbb0

// @f4 0x140c1ccd0
// `anonymous namespace'::ItemEntrySorter::StackCountSorter   pipboyinventorydata.cpp:1119
namespace f4m_140c1cce0 {
// src: PC_PDB_2019 0x140c1cce0

class BGSInventoryItem {
public:
    class Stack {
    public:
        char _pad00[0x20];
        unsigned int count;
    };

    Stack const* GetStackAt(unsigned int auiStackID) const;
};

namespace {
    struct ItemEntrySorter {
        int StackCountSorter(BGSInventoryItem const* apItem1, unsigned int auiStackID1, BGSInventoryItem const* apItem2, unsigned int auiStackID2) const;
    };
}

int ItemEntrySorter::StackCountSorter(BGSInventoryItem const* apItem1, unsigned int auiStackID1, BGSInventoryItem const* apItem2, unsigned int auiStackID2) const
{
    int result = 0;
    BGSInventoryItem::Stack const* stack1 = apItem1->GetStackAt(auiStackID1);
    BGSInventoryItem::Stack const* stack2 = apItem2->GetStackAt(auiStackID2);

    if (stack1 && stack2) {
        if (stack2->count > stack1->count)
            result = 1;
        else if (stack1->count > stack2->count)
            result = -1;
    }

    return result;
}
}   // namespace f4m_140c1cce0

// @f4 0x140c1cd70
// BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140c1cd80 {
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
void BSTArray_RemoveFast_4(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_3(ObjectLists* lists, ListedObject* object)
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
            BSTArray_RemoveFast_4(&active, index, 1);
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
}   // namespace f4m_140c1cd80

// @f4 0x140c1cf10
// BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140c1cf20 {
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

void BSTEventSource_UnregisterSink_6(ObjectLists* lists, ListedObject* object)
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
}   // namespace f4m_140c1cf20

// @f4 0x140c1d0b0
// BSTEventSource<ActorEquipManagerEvent::Event>::UnregisterSink   bstevent.h:166
namespace f4m_140c1d0c0 {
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
void BSTArray_RemoveFast_2(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_4(ObjectLists* lists, ListedObject* object)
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
            BSTArray_RemoveFast_2(&active, index, 1);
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
}   // namespace f4m_140c1d0c0

// @f4 0x140c1d250
// BSTEventSource<InventoryInterface::FavoriteChangedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140c1d260 {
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
void BSTArray_RemoveFast_5(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_5(ObjectLists* lists, ListedObject* object)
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
            BSTArray_RemoveFast_5(&active, index, 1);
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
}   // namespace f4m_140c1d260

// @f4 0x140c1d3f0
// BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140c1d400 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_6(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_6(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c1d400

// @f4 0x140c1d590
// BSTEventSource<PerkValueEvents::PerkValueChangedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140c1d5a0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c1d5a0

// @f4 0x142a8ecd0
// `dynamic initializer for 'PipboyInventoryData::CanFavoriteKeySC''   pipboyinventorydata.cpp:69
namespace f4m_142a8ece0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_CanFavoriteKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CanFavoriteKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCanFavoriteFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_CanFavoriteKeySC, "canFavorite");
    atexit_f(destroy_CanFavoriteKeySC);
}
}   // namespace f4m_142a8ece0

// @f4 0x142a8ed00
// `dynamic initializer for 'PipboyInventoryData::ComponentFormIDKeySC''   pipboyinventorydata.cpp:70
namespace f4m_142a8ed10 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ComponentFormIDKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ComponentFormIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeComponentFormIDFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_ComponentFormIDKeySC, "componentFormID");
    atexit_f(destroy_ComponentFormIDKeySC);
}
}   // namespace f4m_142a8ed10

// @f4 0x142a8ed30
// `dynamic initializer for 'PipboyInventoryData::ComponentOwnersKeySC''   pipboyinventorydata.cpp:84
namespace f4m_142a8ed40 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ComponentOwnersKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ComponentOwnersKeySC();

// src: The initializer's string literal supplies the name.
void InitializeComponentOwnersFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_ComponentOwnersKeySC, "componentOwners");
    atexit_f(destroy_ComponentOwnersKeySC);
}
}   // namespace f4m_142a8ed40

// @f4 0x142a8ed60
// `dynamic initializer for 'PipboyInventoryData::ComponentsKeySC''   pipboyinventorydata.cpp:83
namespace f4m_142a8ed70 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ComponentsKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ComponentsKeySC();

// src: The initializer's string literal supplies the name.
void InitializeComponentsFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_ComponentsKeySC, "components");
    atexit_f(destroy_ComponentsKeySC);
}
}   // namespace f4m_142a8ed70

// @f4 0x142a8ed90
// `dynamic initializer for 'PipboyInventoryData::CountKeySC''   pipboyinventorydata.cpp:65
namespace f4m_142a8eda0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_CountKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CountKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCountFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_CountKeySC, "count");
    atexit_f(destroy_CountKeySC);
}
}   // namespace f4m_142a8eda0

// @f4 0x142a8edc0
// `dynamic initializer for 'PipboyInventoryData::DamageTypeKeySC''   pipboyinventorydata.cpp:80
namespace f4m_142a8edd0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_DamageTypeKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_DamageTypeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDamageTypeFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_DamageTypeKeySC, "damageType");
    atexit_f(destroy_DamageTypeKeySC);
}
}   // namespace f4m_142a8edd0

// @f4 0x142a8edf0
// `dynamic initializer for 'PipboyInventoryData::DiffRatingKeySC''   pipboyinventorydata.cpp:75
namespace f4m_142a8ee00 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_DiffRatingKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_DiffRatingKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDiffRatingFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_DiffRatingKeySC, "diffRating");
    atexit_f(destroy_DiffRatingKeySC);
}
}   // namespace f4m_142a8ee00

// @f4 0x142a8ee20
// `dynamic initializer for 'PipboyInventoryData::DifferenceKeySC''   pipboyinventorydata.cpp:74
namespace f4m_142a8ee30 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_DifferenceKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_DifferenceKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDifferenceFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_DifferenceKeySC, "difference");
    atexit_f(destroy_DifferenceKeySC);
}
}   // namespace f4m_142a8ee30

// @f4 0x142a8ee50
// `dynamic initializer for 'PipboyInventoryData::DurationKeySC''   pipboyinventorydata.cpp:76
namespace f4m_142a8ee60 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_DurationKeySC;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_DurationKeySC();
int atexit_f(void (*function)());

// Builds the global "duration" string and schedules its release.  src: STRING "duration"
int init_DurationKeySC()
{
    BSFixedString_ctor(&PipboyInventoryData_DurationKeySC, "duration");
    return atexit_f(destroy_DurationKeySC);
}
}   // namespace f4m_142a8ee60

// @f4 0x142a8ee80
// `dynamic initializer for 'PipboyInventoryData::EquipStateKeySC''   pipboyinventorydata.cpp:66
namespace f4m_142a8ee90 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_EquipStateKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_EquipStateKeySC();

// src: The initializer's string literal supplies the name.
void InitializeEquipStateFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_EquipStateKeySC, "equipState");
    atexit_f(destroy_EquipStateKeySC);
}
}   // namespace f4m_142a8ee90

// @f4 0x142a8eeb0
// `dynamic initializer for 'PipboyInventoryData::FavoriteIconTypeKeySC''   pipboyinventorydata.cpp:105
namespace f4m_142a8eec0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_FavoriteIconTypeKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_FavoriteIconTypeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeFavIconTypeFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_FavoriteIconTypeKeySC, "favIconType");
    atexit_f(destroy_FavoriteIconTypeKeySC);
}
}   // namespace f4m_142a8eec0

// @f4 0x142a8eee0
// `dynamic initializer for 'PipboyInventoryData::FavoriteKeySC''   pipboyinventorydata.cpp:67
namespace f4m_142a8eef0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_FavoriteKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_FavoriteKeySC();

// src: The initializer's string literal supplies the name.
void InitializeFavoriteFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_FavoriteKeySC, "favorite");
    atexit_f(destroy_FavoriteKeySC);
}
}   // namespace f4m_142a8eef0

// @f4 0x142a8ef10
// `dynamic initializer for 'PipboyInventoryData::FilterFlagKeySC''   pipboyinventorydata.cpp:82
namespace f4m_142a8ef20 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_FilterFlagKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_FilterFlagKeySC();

// src: The initializer's string literal supplies the name.
void InitializeFilterFlagFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_FilterFlagKeySC, "filterFlag");
    atexit_f(destroy_FilterFlagKeySC);
}
}   // namespace f4m_142a8ef20

// @f4 0x142a8ef40
// `dynamic initializer for 'PipboyInventoryData::FormIDKeySC''   pipboyinventorydata.cpp:64
namespace f4m_142a8ef50 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_FormIDKeySC;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_FormIDKeySC();
int atexit_f(void (*function)());

// Builds the global "formID" string and schedules its release.  src: STRING "formID"
int init_FormIDKeySC()
{
    BSFixedString_ctor(&PipboyInventoryData_FormIDKeySC, "formID");
    return atexit_f(destroy_FormIDKeySC);
}
}   // namespace f4m_142a8ef50

// @f4 0x142a8ef70
// `dynamic initializer for 'PipboyInventoryData::HPGainKeySC''   pipboyinventorydata.cpp:79
namespace f4m_142a8ef80 {
struct FixedString;
extern FixedString PipboyInventoryData_HPGainKeySC;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());
void destroy_HPGainKeySC();

int init_HPGainKeySC()
{
    BSFixedString_ctor(&PipboyInventoryData_HPGainKeySC, "CurrentHPGain");
    return atexit_f(destroy_HPGainKeySC);
}
}   // namespace f4m_142a8ef80

// @f4 0x142a8efd0
// `dynamic initializer for 'PipboyInventoryData::HandleIDKeySC''   pipboyinventorydata.cpp:71
namespace f4m_142a8efe0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_HandleIDKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HandleIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeHandleIDFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_HandleIDKeySC, "HandleID");
    atexit_f(destroy_HandleIDKeySC);
}
}   // namespace f4m_142a8efe0

// @f4 0x142a8f010
// `dynamic initializer for 'PipboyInventoryData::HolotapeKeySC''   pipboyinventorydata.cpp:100
namespace f4m_142a8f020 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_HolotapeKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HolotapeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeHolotapePlayingFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_HolotapeKeySC, "HolotapePlaying");
    atexit_f(destroy_HolotapeKeySC);
}
}   // namespace f4m_142a8f020

// @f4 0x142a8f090
// `dynamic initializer for 'PipboyInventoryData::InventoryComponentsKeySC''   pipboyinventorydata.cpp:99
namespace f4m_142a8f0a0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_InventoryComponentsKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_InventoryComponentsKeySC();

// src: The initializer's string literal supplies the name.
void InitializeInvComponentsFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_InventoryComponentsKeySC, "InvComponents");
    atexit_f(destroy_InventoryComponentsKeySC);
}
}   // namespace f4m_142a8f0a0

// @f4 0x142a8f0c0
// `dynamic initializer for 'PipboyInventoryData::IsLegendaryKeySC''   pipboyinventorydata.cpp:106
namespace f4m_142a8f0d0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_IsLegendaryKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_IsLegendaryKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsLegendaryFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_IsLegendaryKeySC, "isLegendary");
    atexit_f(destroy_IsLegendaryKeySC);
}
}   // namespace f4m_142a8f0d0

// @f4 0x142a8f0f0
// `dynamic initializer for 'PipboyInventoryData::IsPowerArmorItemKeySC''   pipboyinventorydata.cpp:107
namespace f4m_142a8f100 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_IsPowerArmorItemKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_IsPowerArmorItemKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsPowerArmorItemFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_IsPowerArmorItemKeySC, "isPowerArmorItem");
    atexit_f(destroy_IsPowerArmorItemKeySC);
}
}   // namespace f4m_142a8f100

// @f4 0x142a8f120
// `dynamic initializer for 'PipboyInventoryData::ItemCardAccuracyKeySC''   pipboyinventorydata.cpp:87
namespace f4m_142a8f130 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardAccuracyKeySC;
void BSFixedStringCS_ctor_2(BSFixedString* string, const char* text);
void destroy_ItemCardAccuracyKeySC();
int atexit_f(void (*function)());

// Builds the global "$acc" string and schedules its release.  src: STRING "$acc"
int init_ItemCardAccuracyKeySC()
{
    BSFixedStringCS_ctor_2(&PipboyInventoryData_ItemCardAccuracyKeySC, "$acc");
    return atexit_f(destroy_ItemCardAccuracyKeySC);
}
}   // namespace f4m_142a8f130

// @f4 0x142a8f150
// `dynamic initializer for 'PipboyInventoryData::ItemCardAttackSpeedKeySC''   pipboyinventorydata.cpp:89
namespace f4m_142a8f160 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardAttackSpeedKeySC;
void BSFixedStringCS_ctor_2(BSFixedString* string, const char* text);
void destroy_ItemCardAttackSpeedKeySC();
int atexit_f(void (*function)());

// Builds the global "$speed" string and schedules its release.  src: STRING "$speed"
int init_ItemCardAttackSpeedKeySC()
{
    BSFixedStringCS_ctor_2(&PipboyInventoryData_ItemCardAttackSpeedKeySC, "$speed");
    return atexit_f(destroy_ItemCardAttackSpeedKeySC);
}
}   // namespace f4m_142a8f160

// @f4 0x142a8f180
// `dynamic initializer for 'PipboyInventoryData::ItemCardChargeKeySC''   pipboyinventorydata.cpp:96
namespace f4m_142a8f190 {
// Interned engine string (BSFixedString).
struct FixedString
{
    const char* data;
};

extern FixedString PipboyInventoryData_ItemCardChargeKeySC;

void BSFixedStringCS_ctor_2(FixedString* string, const char* text);
int atexit_f(void (*function)());
void destroy_ItemCardChargeKeySC();

// Static initialiser: interns "$charge" and schedules its release at exit.
void init_ItemCardChargeKeySC()
{
    BSFixedStringCS_ctor_2(&PipboyInventoryData_ItemCardChargeKeySC, "$charge");
    atexit_f(destroy_ItemCardChargeKeySC);
}
}   // namespace f4m_142a8f190

// @f4 0x142a8f1b0
// `dynamic initializer for 'PipboyInventoryData::ItemCardDamageKeySC''   pipboyinventorydata.cpp:91
namespace f4m_142a8f1c0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardDamageKeySC;
void BSFixedStringCS_ctor_2(BSFixedString* string, const char* text);
void destroy_ItemCardDamageKeySC();
int atexit_f(void (*function)());

// Builds the global "$dmg" string and schedules its release.  src: STRING "$dmg"
int init_ItemCardDamageKeySC()
{
    BSFixedStringCS_ctor_2(&PipboyInventoryData_ItemCardDamageKeySC, "$dmg");
    return atexit_f(destroy_ItemCardDamageKeySC);
}
}   // namespace f4m_142a8f1c0

// @f4 0x142a8f1e0
// `dynamic initializer for 'PipboyInventoryData::ItemCardDefenseRatingKeySC''   pipboyinventorydata.cpp:95
namespace f4m_142a8f1f0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardDefenseRatingKeySC;
void BSFixedStringCS_ctor_2(BSFixedString* string, const char* text);
void destroy_ItemCardDefenseRatingKeySC();
int atexit_f(void (*function)());

// Builds the global "$dr" string and schedules its release.  src: STRING "$dr"
int init_ItemCardDefenseRatingKeySC()
{
    BSFixedStringCS_ctor_2(&PipboyInventoryData_ItemCardDefenseRatingKeySC, "$dr");
    return atexit_f(destroy_ItemCardDefenseRatingKeySC);
}
}   // namespace f4m_142a8f1f0

// @f4 0x142a8f210
// `dynamic initializer for 'PipboyInventoryData::ItemCardHPKeySC''   pipboyinventorydata.cpp:94
namespace f4m_142a8f220 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardHPKeySC;
void BSFixedStringCS_ctor_2(BSFixedString* string, const char* text);
void destroy_ItemCardHPKeySC();
int atexit_f(void (*function)());

// Builds the global "$HP" string and schedules its release.  src: STRING "$HP"
int init_ItemCardHPKeySC()
{
    BSFixedStringCS_ctor_2(&PipboyInventoryData_ItemCardHPKeySC, "$HP");
    return atexit_f(destroy_ItemCardHPKeySC);
}
}   // namespace f4m_142a8f220

// @f4 0x142a8f240
// `dynamic initializer for 'PipboyInventoryData::ItemCardHealthKeySC''   pipboyinventorydata.cpp:93
namespace f4m_142a8f250 {
extern const char DAT_142d22820[];     // "$health"
extern unsigned char PipboyInventoryData_ItemCardHealthKeySC[];  // ItemCardHealthKeySC fixed string

void BSFixedStringCS_ctor_2(__int64, __int64);  // BSFixedStringCS::BSFixedStringCS(const char*)  // src: PDB 1.10.155
__int64 atexit_f(__int64);        // register an atexit callback
void destroy_ItemCardHealthKeySC();                  // dynamic atexit destructor for ItemCardHealthKeySC  // src: PDB 1.10.155

// dynamic initializer for 'PipboyInventoryData::ItemCardHealthKeySC'  // src: PDB 1.10.155
__int64 init_ItemCardHealthKeySC()
{
	BSFixedStringCS_ctor_2((__int64)PipboyInventoryData_ItemCardHealthKeySC, (__int64)DAT_142d22820);
	return atexit_f((__int64)destroy_ItemCardHealthKeySC);
}
}   // namespace f4m_142a8f250

// @f4 0x142a8f270
// `dynamic initializer for 'PipboyInventoryData::ItemCardInfoKeySC''   pipboyinventorydata.cpp:73
namespace f4m_142a8f280 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ItemCardInfoKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ItemCardInfoKeySC();

// src: The initializer's string literal supplies the name.
void InitializeItemCardInfoListFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_ItemCardInfoKeySC, "itemCardInfoList");
    atexit_f(destroy_ItemCardInfoKeySC);
}
}   // namespace f4m_142a8f280

// @f4 0x142a8f2a0
// `dynamic initializer for 'PipboyInventoryData::ItemCardRangeKeySC''   pipboyinventorydata.cpp:88
namespace f4m_142a8f2b0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardRangeKeySC;
void BSFixedStringCS_ctor_2(BSFixedString* string, const char* text);
void destroy_ItemCardRangeKeySC();
int atexit_f(void (*function)());

// Builds the global "$rng" string and schedules its release.  src: STRING "$rng"
int init_ItemCardRangeKeySC()
{
    BSFixedStringCS_ctor_2(&PipboyInventoryData_ItemCardRangeKeySC, "$rng");
    return atexit_f(destroy_ItemCardRangeKeySC);
}
}   // namespace f4m_142a8f2b0

// @f4 0x142a8f2d0
// `dynamic initializer for 'PipboyInventoryData::ItemCardRatioFormatSC''   pipboyinventorydata.cpp:92
namespace f4m_142a8f2e0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardRatioFormatSC;
void BSFixedStringCS_ctor_2(BSFixedString* string, const char* text);
void destroy_ItemCardRatioFormatSC();
int atexit_f(void (*function)());

// Builds the global "%u/%u" string and schedules its release.  src: STRING "%u/%u"
int init_ItemCardRatioFormatSC()
{
    BSFixedStringCS_ctor_2(&PipboyInventoryData_ItemCardRatioFormatSC, "%u/%u");
    return atexit_f(destroy_ItemCardRatioFormatSC);
}
}   // namespace f4m_142a8f2e0

// @f4 0x142a8f300
// `dynamic initializer for 'PipboyInventoryData::ItemCardRoFKeySC''   pipboyinventorydata.cpp:90
namespace f4m_142a8f310 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardRoFKeySC;
void BSFixedStringCS_ctor_2(BSFixedString* string, const char* text);
void destroy_ItemCardRoFKeySC();
int atexit_f(void (*function)());

// Builds the global "$ROF" string and schedules its release.  src: STRING "$ROF"
int init_ItemCardRoFKeySC()
{
    BSFixedStringCS_ctor_2(&PipboyInventoryData_ItemCardRoFKeySC, "$ROF");
    return atexit_f(destroy_ItemCardRoFKeySC);
}
}   // namespace f4m_142a8f310

// @f4 0x142a8f330
// `dynamic initializer for 'PipboyInventoryData::ItemCardValueKeySC''   pipboyinventorydata.cpp:86
namespace f4m_142a8f340 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardValueKeySC;
void BSFixedStringCS_ctor_2(BSFixedString* string, const char* text);
void destroy_ItemCardValueKeySC();
int atexit_f(void (*function)());

// Builds the global "$val" string and schedules its release.  src: STRING "$val"
int init_ItemCardValueKeySC()
{
    BSFixedStringCS_ctor_2(&PipboyInventoryData_ItemCardValueKeySC, "$val");
    return atexit_f(destroy_ItemCardValueKeySC);
}
}   // namespace f4m_142a8f340

// @f4 0x142a8f360
// `dynamic initializer for 'PipboyInventoryData::ItemCardWeightKeySC''   pipboyinventorydata.cpp:85
namespace f4m_142a8f370 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardWeightKeySC;
void BSFixedStringCS_ctor_2(BSFixedString* string, const char* text);
void destroy_ItemCardWeightKeySC();
int atexit_f(void (*function)());

// Builds the global "$wt" string and schedules its release.  src: STRING "$wt"
int init_ItemCardWeightKeySC()
{
    BSFixedStringCS_ctor_2(&PipboyInventoryData_ItemCardWeightKeySC, "$wt");
    return atexit_f(destroy_ItemCardWeightKeySC);
}
}   // namespace f4m_142a8f370

// @f4 0x142a8f3d0
// `dynamic initializer for 'PipboyInventoryData::PaperdollKeySC''   pipboyinventorydata.cpp:97
namespace f4m_142a8f3e0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_PaperdollKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PaperdollKeySC();

// src: The initializer's string literal supplies the name.
void InitializePaperdollSectionFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_PaperdollKeySC, "PaperdollSection");
    atexit_f(destroy_PaperdollKeySC);
}
}   // namespace f4m_142a8f3e0

// @f4 0x142a8f400
// `dynamic initializer for 'PipboyInventoryData::PrecisionKeySC''   pipboyinventorydata.cpp:78
namespace f4m_142a8f410 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_PrecisionKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PrecisionKeySC();

// src: The initializer's string literal supplies the name.
void InitializePrecisionFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_PrecisionKeySC, "precision");
    atexit_f(destroy_PrecisionKeySC);
}
}   // namespace f4m_142a8f410

// @f4 0x142a8f430
// `dynamic initializer for 'PipboyInventoryData::RadawayIDIsValidKeySC''   pipboyinventorydata.cpp:113
namespace f4m_142a8f440 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_RadawayIDIsValidKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_RadawayIDIsValidKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRadawayObjectIDIsValidFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_RadawayIDIsValidKeySC, "radawayObjectIDIsValid");
    atexit_f(destroy_RadawayIDIsValidKeySC);
}
}   // namespace f4m_142a8f440

// @f4 0x142a8f460
// `dynamic initializer for 'PipboyInventoryData::RadawayIDKeySC''   pipboyinventorydata.cpp:111
namespace f4m_142a8f470 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_RadawayIDKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_RadawayIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRadawayObjectIDFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_RadawayIDKeySC, "radawayObjectID");
    atexit_f(destroy_RadawayIDKeySC);
}
}   // namespace f4m_142a8f470

// @f4 0x142a8f490
// `dynamic initializer for 'PipboyInventoryData::ScaleWithDurationKeySC''   pipboyinventorydata.cpp:104
namespace f4m_142a8f4a0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ScaleWithDurationKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ScaleWithDurationKeySC();

// src: The initializer's string literal supplies the name.
void InitializeScaleWithDurationFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_ScaleWithDurationKeySC, "scaleWithDuration");
    atexit_f(destroy_ScaleWithDurationKeySC);
}
}   // namespace f4m_142a8f4a0

// @f4 0x142a8f4c0
// `dynamic initializer for 'PipboyInventoryData::ShowAsDescriptionKeySC''   pipboyinventorydata.cpp:108
namespace f4m_142a8f4d0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ShowAsDescriptionKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ShowAsDescriptionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeShowAsDescriptionFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_ShowAsDescriptionKeySC, "showAsDescription");
    atexit_f(destroy_ShowAsDescriptionKeySC);
}
}   // namespace f4m_142a8f4d0

// @f4 0x142a8f4f0
// `dynamic initializer for 'PipboyInventoryData::ShowAsPercentKeySC''   pipboyinventorydata.cpp:103
namespace f4m_142a8f500 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ShowAsPercentKeySC;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_ShowAsPercentKeySC();
int atexit_f(void (*function)());

// Builds the global "showAsPercent" string and schedules its release.  src: STRING "showAsPercent"
int init_ShowAsPercentKeySC()
{
    BSFixedString_ctor(&PipboyInventoryData_ShowAsPercentKeySC, "showAsPercent");
    return atexit_f(destroy_ShowAsPercentKeySC);
}
}   // namespace f4m_142a8f500

// @f4 0x142a8f520
// `dynamic initializer for 'PipboyInventoryData::SortModeKeySC''   pipboyinventorydata.cpp:114
namespace f4m_142a8f530 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_SortModeKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_SortModeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSortModeFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_SortModeKeySC, "sortMode");
    atexit_f(destroy_SortModeKeySC);
}
}   // namespace f4m_142a8f530

// @f4 0x142a8f550
// `dynamic initializer for 'PipboyInventoryData::SortedIDSKeySC''   pipboyinventorydata.cpp:102
namespace f4m_142a8f560 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_SortedIDSKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_SortedIDSKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSortedIDSFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_SortedIDSKeySC, "sortedIDS");
    atexit_f(destroy_SortedIDSKeySC);
}
}   // namespace f4m_142a8f560

// @f4 0x142a8f580
// `dynamic initializer for 'PipboyInventoryData::StackIDKeySC''   pipboyinventorydata.cpp:72
namespace f4m_142a8f590 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_StackIDKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_StackIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStackIDFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_StackIDKeySC, "StackID");
    atexit_f(destroy_StackIDKeySC);
}
}   // namespace f4m_142a8f590

// @f4 0x142a8f5b0
// `dynamic initializer for 'PipboyInventoryData::StimpakIDIsValidKeySC''   pipboyinventorydata.cpp:112
namespace f4m_142a8f5c0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_StimpakIDIsValidKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_StimpakIDIsValidKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStimpakObjectIDIsValidFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_StimpakIDIsValidKeySC, "stimpakObjectIDIsValid");
    atexit_f(destroy_StimpakIDIsValidKeySC);
}
}   // namespace f4m_142a8f5c0

// @f4 0x142a8f5e0
// `dynamic initializer for 'PipboyInventoryData::StimpakIDKeySC''   pipboyinventorydata.cpp:110
namespace f4m_142a8f5f0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_StimpakIDKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_StimpakIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStimpakObjectIDFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_StimpakIDKeySC, "stimpakObjectID");
    atexit_f(destroy_StimpakIDKeySC);
}
}   // namespace f4m_142a8f5f0

// @f4 0x142a8f610
// `dynamic initializer for 'PipboyInventoryData::TaggedForSearchKeySC''   pipboyinventorydata.cpp:68
namespace f4m_142a8f620 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_TaggedForSearchKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TaggedForSearchKeySC();

// src: The initializer's string literal supplies the name.
void InitializeTaggedForSearchFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_TaggedForSearchKeySC, "taggedForSearch");
    atexit_f(destroy_TaggedForSearchKeySC);
}
}   // namespace f4m_142a8f620

// @f4 0x142a8f640
// `dynamic initializer for 'PipboyInventoryData::TextKeySC''   pipboyinventorydata.cpp:63
namespace f4m_142a8f650 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_TextKeySC;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_TextKeySC();
int atexit_f(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int init_TextKeySC()
{
    BSFixedString_ctor(&PipboyInventoryData_TextKeySC, "text");
    return atexit_f(destroy_TextKeySC);
}
}   // namespace f4m_142a8f650

// @f4 0x142a8f670
// `dynamic initializer for 'PipboyInventoryData::UnderwearTypeKeySC''   pipboyinventorydata.cpp:98
namespace f4m_142a8f680 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_UnderwearTypeKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_UnderwearTypeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeUnderwearTypeFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_UnderwearTypeKeySC, "UnderwearType");
    atexit_f(destroy_UnderwearTypeKeySC);
}
}   // namespace f4m_142a8f680

// @f4 0x142a8f6a0
// `dynamic initializer for 'PipboyInventoryData::ValueKeySC''   pipboyinventorydata.cpp:77
namespace f4m_142a8f6b0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ValueKeySC;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_ValueKeySC();
int atexit_f(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int init_ValueKeySC()
{
    BSFixedString_ctor(&PipboyInventoryData_ValueKeySC, "value");
    return atexit_f(destroy_ValueKeySC);
}
}   // namespace f4m_142a8f6b0

// @f4 0x142a8f6d0
// `dynamic initializer for 'PipboyInventoryData::ValueTypeKeySC''   pipboyinventorydata.cpp:101
namespace f4m_142a8f6e0 {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ValueTypeKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ValueTypeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeValueTypeFixedString()
{
    BSFixedString_ctor(&PipboyInventoryData_ValueTypeKeySC, "ValueType");
    atexit_f(destroy_ValueTypeKeySC);
}
}   // namespace f4m_142a8f6e0

// @f4 0x142a8f700
// `dynamic initializer for 'PipboyInventoryData::VersionKeySC''   pipboyinventorydata.cpp:109
namespace f4m_142a8f710 {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_VersionKeySC;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_VersionKeySC();
int atexit_f(void (*function)());

// Builds the global "version" string and schedules its release.  src: STRING "version"
int init_VersionKeySC()
{
    BSFixedString_ctor(&PipboyInventoryData_VersionKeySC, "version");
    return atexit_f(destroy_VersionKeySC);
}
}   // namespace f4m_142a8f710

// @f4 0x142a8f730
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8f740 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8f740

// @f4 0x142a8f750
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8f760 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8f760

// @f4 0x142a8f770
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8f780 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8f780

// @f4 0x142a8f780
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8f790 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8f790

// @f4 0x142a8fa40
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8fa50 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8fa50

// @f4 0x142a8fa60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8fa70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8fa70

// @f4 0x142a8fa80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8fa90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8fa90

// @f4 0x142a8fb00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8fb10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a694e4;
extern float DAT_145a694e8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a694e4 = fBS2HkScaleSC_f;
    DAT_145a694e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8fb10

// @f4 0x142a8fb30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8fb40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a694d4;
extern float DAT_145a694d8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a694d4 = fHk2BSScaleSC;
    DAT_145a694d8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8fb40

// @f4 0x142bd2550
// `dynamic atexit destructor for 'PipboyInventoryData::CanFavoriteKeySC''
namespace f4m_142bd2560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_CanFavoriteKeySC;
void BSFixedString_dtor(void *object);

void destroy_CanFavoriteKeySC() { BSFixedString_dtor(&PipboyInventoryData_CanFavoriteKeySC); }
}   // namespace f4m_142bd2560

// @f4 0x142bd2560
// `dynamic atexit destructor for 'PipboyInventoryData::ComponentFormIDKeySC''
namespace f4m_142bd2570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ComponentFormIDKeySC;
void BSFixedString_dtor(void *object);

void destroy_ComponentFormIDKeySC() { BSFixedString_dtor(&PipboyInventoryData_ComponentFormIDKeySC); }
}   // namespace f4m_142bd2570

// @f4 0x142bd2570
// `dynamic atexit destructor for 'PipboyInventoryData::ComponentOwnersKeySC''
namespace f4m_142bd2580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ComponentOwnersKeySC;
void BSFixedString_dtor(void *object);

void destroy_ComponentOwnersKeySC() { BSFixedString_dtor(&PipboyInventoryData_ComponentOwnersKeySC); }
}   // namespace f4m_142bd2580

// @f4 0x142bd2580
// `dynamic atexit destructor for 'PipboyInventoryData::ComponentsKeySC''
namespace f4m_142bd2590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ComponentsKeySC;
void BSFixedString_dtor(void *object);

void destroy_ComponentsKeySC() { BSFixedString_dtor(&PipboyInventoryData_ComponentsKeySC); }
}   // namespace f4m_142bd2590

// @f4 0x142bd2590
// `dynamic atexit destructor for 'PipboyInventoryData::CountKeySC''
namespace f4m_142bd25a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_CountKeySC;
void BSFixedString_dtor(void *object);

void destroy_CountKeySC() { BSFixedString_dtor(&PipboyInventoryData_CountKeySC); }
}   // namespace f4m_142bd25a0

// @f4 0x142bd25a0
// `dynamic atexit destructor for 'PipboyInventoryData::DamageTypeKeySC''
namespace f4m_142bd25b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_DamageTypeKeySC;
void BSFixedString_dtor(void *object);

void destroy_DamageTypeKeySC() { BSFixedString_dtor(&PipboyInventoryData_DamageTypeKeySC); }
}   // namespace f4m_142bd25b0

// @f4 0x142bd25b0
// `dynamic atexit destructor for 'PipboyInventoryData::DiffRatingKeySC''
namespace f4m_142bd25c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_DiffRatingKeySC;
void BSFixedString_dtor(void *object);

void destroy_DiffRatingKeySC() { BSFixedString_dtor(&PipboyInventoryData_DiffRatingKeySC); }
}   // namespace f4m_142bd25c0

// @f4 0x142bd25c0
// `dynamic atexit destructor for 'PipboyInventoryData::DifferenceKeySC''
namespace f4m_142bd25d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_DifferenceKeySC;
void BSFixedString_dtor(void *object);

void destroy_DifferenceKeySC() { BSFixedString_dtor(&PipboyInventoryData_DifferenceKeySC); }
}   // namespace f4m_142bd25d0

// @f4 0x142bd25d0
// `dynamic atexit destructor for 'PipboyInventoryData::DurationKeySC''
namespace f4m_142bd25e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_DurationKeySC;
void BSFixedString_dtor(void *object);

void destroy_DurationKeySC() { BSFixedString_dtor(&PipboyInventoryData_DurationKeySC); }
}   // namespace f4m_142bd25e0

// @f4 0x142bd25e0
// `dynamic atexit destructor for 'PipboyInventoryData::EquipStateKeySC''
namespace f4m_142bd25f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_EquipStateKeySC;
void BSFixedString_dtor(void *object);

void destroy_EquipStateKeySC() { BSFixedString_dtor(&PipboyInventoryData_EquipStateKeySC); }
}   // namespace f4m_142bd25f0

// @f4 0x142bd25f0
// `dynamic atexit destructor for 'PipboyInventoryData::FavoriteIconTypeKeySC''
namespace f4m_142bd2600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_FavoriteIconTypeKeySC;
void BSFixedString_dtor(void *object);

void destroy_FavoriteIconTypeKeySC() { BSFixedString_dtor(&PipboyInventoryData_FavoriteIconTypeKeySC); }
}   // namespace f4m_142bd2600

// @f4 0x142bd2600
// `dynamic atexit destructor for 'PipboyInventoryData::FavoriteKeySC''
namespace f4m_142bd2610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_FavoriteKeySC;
void BSFixedString_dtor(void *object);

void destroy_FavoriteKeySC() { BSFixedString_dtor(&PipboyInventoryData_FavoriteKeySC); }
}   // namespace f4m_142bd2610

// @f4 0x142bd2610
// `dynamic atexit destructor for 'PipboyInventoryData::FilterFlagKeySC''
namespace f4m_142bd2620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_FilterFlagKeySC;
void BSFixedString_dtor(void *object);

void destroy_FilterFlagKeySC() { BSFixedString_dtor(&PipboyInventoryData_FilterFlagKeySC); }
}   // namespace f4m_142bd2620

// @f4 0x142bd2620
// `dynamic atexit destructor for 'PipboyInventoryData::FormIDKeySC''
namespace f4m_142bd2630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_FormIDKeySC;
void BSFixedString_dtor(void *object);

void destroy_FormIDKeySC() { BSFixedString_dtor(&PipboyInventoryData_FormIDKeySC); }
}   // namespace f4m_142bd2630

// @f4 0x142bd2630
// `dynamic atexit destructor for 'PipboyInventoryData::HPGainKeySC''
namespace f4m_142bd2640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_HPGainKeySC;
void BSFixedString_dtor(void *object);

void destroy_HPGainKeySC_2() { BSFixedString_dtor(&PipboyInventoryData_HPGainKeySC); }
}   // namespace f4m_142bd2640

// @f4 0x142bd2640
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd2650 {
// One slot of the global table: an object pointer and its reserved companion word.
struct CountedTableEntry {
    void* object;
    uint64_t reserved08;
};

// A table object: vtable pointer, then an atomic reference count. Releasing the
// last reference in a block invokes the virtual cleanup hook (slot 1).
struct CountedTableObject {
    virtual void retain();
    virtual void release();
    volatile long refCount;
};

// Marks the end of the backwards-walked table.  src: table address in the executable
extern CountedTableEntry DAT_1458cd038;

void destroy_HandleEntries()
{
    int index = 0x1fffff;
    CountedTableEntry* entry = &DAT_1458cd038;
    for (; index >= 0; --index) {
        CountedTableEntry* current = entry - 1;
        void* object = current->object;
        entry = current;
        if (object != nullptr) {
            CountedTableObject* counted = static_cast<CountedTableObject*>(object);
            long remaining = _InterlockedDecrement(&counted->refCount);
            if ((remaining & 0x3ff) == 0) {
                counted->release();
            }
        }
    }
}
}   // namespace f4m_142bd2650

// @f4 0x142bd26a0
// `dynamic atexit destructor for 'PipboyInventoryData::HandleIDKeySC''
namespace f4m_142bd26b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_HandleIDKeySC;
void BSFixedString_dtor(void *object);

void destroy_HandleIDKeySC() { BSFixedString_dtor(&PipboyInventoryData_HandleIDKeySC); }
}   // namespace f4m_142bd26b0

// @f4 0x142bd26b0
// `dynamic atexit destructor for 'PipboyInventoryData::HolotapeKeySC''
namespace f4m_142bd26c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_HolotapeKeySC;
void BSFixedString_dtor(void *object);

void destroy_HolotapeKeySC() { BSFixedString_dtor(&PipboyInventoryData_HolotapeKeySC); }
}   // namespace f4m_142bd26c0

// @f4 0x142bd26c0
// `dynamic atexit destructor for 'PipboyInventoryData::InventoryComponentsKeySC''
namespace f4m_142bd26d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_InventoryComponentsKeySC;
void BSFixedString_dtor(void *object);

void destroy_InventoryComponentsKeySC() { BSFixedString_dtor(&PipboyInventoryData_InventoryComponentsKeySC); }
}   // namespace f4m_142bd26d0

// @f4 0x142bd26d0
// `dynamic atexit destructor for 'PipboyInventoryData::IsLegendaryKeySC''
namespace f4m_142bd26e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_IsLegendaryKeySC;
void BSFixedString_dtor(void *object);

void destroy_IsLegendaryKeySC() { BSFixedString_dtor(&PipboyInventoryData_IsLegendaryKeySC); }
}   // namespace f4m_142bd26e0

// @f4 0x142bd26e0
// `dynamic atexit destructor for 'PipboyInventoryData::IsPowerArmorItemKeySC''
namespace f4m_142bd26f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_IsPowerArmorItemKeySC;
void BSFixedString_dtor(void *object);

void destroy_IsPowerArmorItemKeySC() { BSFixedString_dtor(&PipboyInventoryData_IsPowerArmorItemKeySC); }
}   // namespace f4m_142bd26f0

// @f4 0x142bd26f0
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardAccuracyKeySC''
namespace f4m_142bd2700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardAccuracyKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ItemCardAccuracyKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardAccuracyKeySC); }
}   // namespace f4m_142bd2700

// @f4 0x142bd2700
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardAttackSpeedKeySC''
namespace f4m_142bd2710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardAttackSpeedKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ItemCardAttackSpeedKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardAttackSpeedKeySC); }
}   // namespace f4m_142bd2710

// @f4 0x142bd2710
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardChargeKeySC''
namespace f4m_142bd2720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardChargeKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ItemCardChargeKeySC_2() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardChargeKeySC); }
}   // namespace f4m_142bd2720

// @f4 0x142bd2720
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardDamageKeySC''
namespace f4m_142bd2730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardDamageKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ItemCardDamageKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardDamageKeySC); }
}   // namespace f4m_142bd2730

// @f4 0x142bd2730
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardDefenseRatingKeySC''
namespace f4m_142bd2740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardDefenseRatingKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ItemCardDefenseRatingKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardDefenseRatingKeySC); }
}   // namespace f4m_142bd2740

// @f4 0x142bd2740
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardHPKeySC''
namespace f4m_142bd2750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardHPKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ItemCardHPKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardHPKeySC); }
}   // namespace f4m_142bd2750

// @f4 0x142bd2750
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardHealthKeySC''
namespace f4m_142bd2760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardHealthKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ItemCardHealthKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardHealthKeySC); }
}   // namespace f4m_142bd2760

// @f4 0x142bd2760
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardInfoKeySC''
namespace f4m_142bd2770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardInfoKeySC;
void BSFixedString_dtor(void *object);

void destroy_ItemCardInfoKeySC() { BSFixedString_dtor(&PipboyInventoryData_ItemCardInfoKeySC); }
}   // namespace f4m_142bd2770

// @f4 0x142bd2770
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardRangeKeySC''
namespace f4m_142bd2780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardRangeKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ItemCardRangeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardRangeKeySC); }
}   // namespace f4m_142bd2780

// @f4 0x142bd2780
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardRatioFormatSC''
namespace f4m_142bd2790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardRatioFormatSC;
void BSFixedStringCS_dtor(void *object);

void destroy_ItemCardRatioFormatSC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardRatioFormatSC); }
}   // namespace f4m_142bd2790

// @f4 0x142bd2790
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardRoFKeySC''
namespace f4m_142bd27a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardRoFKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ItemCardRoFKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardRoFKeySC); }
}   // namespace f4m_142bd27a0

// @f4 0x142bd27a0
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardValueKeySC''
namespace f4m_142bd27b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardValueKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ItemCardValueKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardValueKeySC); }
}   // namespace f4m_142bd27b0

// @f4 0x142bd27b0
// `dynamic atexit destructor for 'PipboyInventoryData::ItemCardWeightKeySC''
namespace f4m_142bd27c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardWeightKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ItemCardWeightKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardWeightKeySC); }
}   // namespace f4m_142bd27c0

// @f4 0x142bd2800
// `dynamic atexit destructor for 'PipboyInventoryData::PaperdollKeySC''
namespace f4m_142bd2810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_PaperdollKeySC;
void BSFixedString_dtor(void *object);

void destroy_PaperdollKeySC() { BSFixedString_dtor(&PipboyInventoryData_PaperdollKeySC); }
}   // namespace f4m_142bd2810

// @f4 0x142bd2810
// `dynamic atexit destructor for 'PipboyInventoryData::PrecisionKeySC''
namespace f4m_142bd2820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_PrecisionKeySC;
void BSFixedString_dtor(void *object);

void destroy_PrecisionKeySC() { BSFixedString_dtor(&PipboyInventoryData_PrecisionKeySC); }
}   // namespace f4m_142bd2820

// @f4 0x142bd2820
// `dynamic atexit destructor for 'PipboyInventoryData::RadawayIDIsValidKeySC''
namespace f4m_142bd2830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_RadawayIDIsValidKeySC;
void BSFixedString_dtor(void *object);

void destroy_RadawayIDIsValidKeySC() { BSFixedString_dtor(&PipboyInventoryData_RadawayIDIsValidKeySC); }
}   // namespace f4m_142bd2830

// @f4 0x142bd2830
// `dynamic atexit destructor for 'PipboyInventoryData::RadawayIDKeySC''
namespace f4m_142bd2840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_RadawayIDKeySC;
void BSFixedString_dtor(void *object);

void destroy_RadawayIDKeySC() { BSFixedString_dtor(&PipboyInventoryData_RadawayIDKeySC); }
}   // namespace f4m_142bd2840

// @f4 0x142bd2840
// `dynamic atexit destructor for 'PipboyInventoryData::ScaleWithDurationKeySC''
namespace f4m_142bd2850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ScaleWithDurationKeySC;
void BSFixedString_dtor(void *object);

void destroy_ScaleWithDurationKeySC() { BSFixedString_dtor(&PipboyInventoryData_ScaleWithDurationKeySC); }
}   // namespace f4m_142bd2850

// @f4 0x142bd2850
// `dynamic atexit destructor for 'PipboyInventoryData::ShowAsDescriptionKeySC''
namespace f4m_142bd2860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ShowAsDescriptionKeySC;
void BSFixedString_dtor(void *object);

void destroy_ShowAsDescriptionKeySC() { BSFixedString_dtor(&PipboyInventoryData_ShowAsDescriptionKeySC); }
}   // namespace f4m_142bd2860

// @f4 0x142bd2860
// `dynamic atexit destructor for 'PipboyInventoryData::ShowAsPercentKeySC''
namespace f4m_142bd2870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ShowAsPercentKeySC;
void BSFixedString_dtor(void *object);

void destroy_ShowAsPercentKeySC() { BSFixedString_dtor(&PipboyInventoryData_ShowAsPercentKeySC); }
}   // namespace f4m_142bd2870

// @f4 0x142bd2870
// `dynamic atexit destructor for 'PipboyInventoryData::SortModeKeySC''
namespace f4m_142bd2880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_SortModeKeySC;
void BSFixedString_dtor(void *object);

void destroy_SortModeKeySC() { BSFixedString_dtor(&PipboyInventoryData_SortModeKeySC); }
}   // namespace f4m_142bd2880

// @f4 0x142bd2880
// `dynamic atexit destructor for 'PipboyInventoryData::SortedIDSKeySC''
namespace f4m_142bd2890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_SortedIDSKeySC;
void BSFixedString_dtor(void *object);

void destroy_SortedIDSKeySC() { BSFixedString_dtor(&PipboyInventoryData_SortedIDSKeySC); }
}   // namespace f4m_142bd2890

// @f4 0x142bd2890
// `dynamic atexit destructor for 'PipboyInventoryData::StackIDKeySC''
namespace f4m_142bd28a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_StackIDKeySC;
void BSFixedString_dtor(void *object);

void destroy_StackIDKeySC() { BSFixedString_dtor(&PipboyInventoryData_StackIDKeySC); }
}   // namespace f4m_142bd28a0

// @f4 0x142bd28a0
// `dynamic atexit destructor for 'PipboyInventoryData::StimpakIDIsValidKeySC''
namespace f4m_142bd28b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_StimpakIDIsValidKeySC;
void BSFixedString_dtor(void *object);

void destroy_StimpakIDIsValidKeySC() { BSFixedString_dtor(&PipboyInventoryData_StimpakIDIsValidKeySC); }
}   // namespace f4m_142bd28b0

// @f4 0x142bd28b0
// `dynamic atexit destructor for 'PipboyInventoryData::StimpakIDKeySC''
namespace f4m_142bd28c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_StimpakIDKeySC;
void BSFixedString_dtor(void *object);

void destroy_StimpakIDKeySC() { BSFixedString_dtor(&PipboyInventoryData_StimpakIDKeySC); }
}   // namespace f4m_142bd28c0

// @f4 0x142bd28c0
// `dynamic atexit destructor for 'PipboyInventoryData::TaggedForSearchKeySC''
namespace f4m_142bd28d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_TaggedForSearchKeySC;
void BSFixedString_dtor(void *object);

void destroy_TaggedForSearchKeySC() { BSFixedString_dtor(&PipboyInventoryData_TaggedForSearchKeySC); }
}   // namespace f4m_142bd28d0

// @f4 0x142bd28d0
// `dynamic atexit destructor for 'PipboyInventoryData::TextKeySC''
namespace f4m_142bd28e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_TextKeySC;
void BSFixedString_dtor(void *object);

void destroy_TextKeySC() { BSFixedString_dtor(&PipboyInventoryData_TextKeySC); }
}   // namespace f4m_142bd28e0

// @f4 0x142bd28e0
// `dynamic atexit destructor for 'PipboyInventoryData::UnderwearTypeKeySC''
namespace f4m_142bd28f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_UnderwearTypeKeySC;
void BSFixedString_dtor(void *object);

void destroy_UnderwearTypeKeySC() { BSFixedString_dtor(&PipboyInventoryData_UnderwearTypeKeySC); }
}   // namespace f4m_142bd28f0

// @f4 0x142bd28f0
// `dynamic atexit destructor for 'PipboyInventoryData::ValueKeySC''
namespace f4m_142bd2900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ValueKeySC;
void BSFixedString_dtor(void *object);

void destroy_ValueKeySC() { BSFixedString_dtor(&PipboyInventoryData_ValueKeySC); }
}   // namespace f4m_142bd2900

// @f4 0x142bd2900
// `dynamic atexit destructor for 'PipboyInventoryData::ValueTypeKeySC''
namespace f4m_142bd2910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ValueTypeKeySC;
void BSFixedString_dtor(void *object);

void destroy_ValueTypeKeySC() { BSFixedString_dtor(&PipboyInventoryData_ValueTypeKeySC); }
}   // namespace f4m_142bd2910

// @f4 0x142bd2910
// `dynamic atexit destructor for 'PipboyInventoryData::VersionKeySC''
namespace f4m_142bd2920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_VersionKeySC;
void BSFixedString_dtor(void *object);

void destroy_VersionKeySC() { BSFixedString_dtor(&PipboyInventoryData_VersionKeySC); }
}   // namespace f4m_142bd2920
