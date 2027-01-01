#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include "TESObjectREFR.h"
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x140ba9f80
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba9f90 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba9f90

// @f4 0x140ba9fd0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba9fe0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ba9fe0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ba9fe0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ba9fe0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140ba9fe0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140ba9fe0** item)
{
    EntryManager140ba9fe0* manager = DAT_1458cd0a0;
    Entry140ba9fe0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ba9fe0

// @f4 0x140baab50
// RobotModMenu::ProcessEvent   robotmodmenu.cpp:1603
namespace f4m_140baab60 {
struct Context;
void BuildABot_HandleActorCastPermanentMagicEvent(uint32_t* value);

// Hands a copy of the value on; returns 0.
int RobotModMenu_ProcessEvent(Context* context, const uint32_t* value)
{
    uint32_t copy = *value;
    BuildABot_HandleActorCastPermanentMagicEvent(&copy);
    return 0;
}
}   // namespace f4m_140baab60

// @f4 0x140baab80
// RobotModMenu::SetCurrentModTreeNode   robotmodmenu.cpp:1081
namespace f4m_140baab90 {
struct InventoryItem;
struct InventoryEntry;

// src: modding community
namespace Scaleform {
namespace GFx {

struct Value;
struct ObjectInterface;

} // namespace GFx
} // namespace Scaleform

bool Value_ObjectInterface_GetMember(Scaleform::GFx::ObjectInterface* objectInterface, void* object,
                   const char* name, Scaleform::GFx::Value* result, bool displayObject);
void Value_ObjectInterface_ObjectRelease(Scaleform::GFx::ObjectInterface* objectInterface,
                   Scaleform::GFx::Value* value, void* object);

namespace Scaleform {
namespace GFx {

struct Value
{
    enum Type
    {
        kUndefined = 0,
        kInt = 3,
        kDisplayObject = 10,
        kManaged = 0x40,
        kTypeMask = 0x8F
    };

    Value() : objectInterface(nullptr), type(kUndefined) {}

    void ReleaseManaged()
    {
        if (IsManaged())
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }

    bool GetMember(const char* name, Value* result) const
    {
        return Value_ObjectInterface_GetMember(objectInterface, data.object, name, result,
                             static_cast<uint8_t>(GetType()) == kDisplayObject);
    }

    uint32_t GetType() const { return type & kTypeMask; }
    bool IsManaged() const { return (type & kManaged) != 0; }

    ObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        void* object;
        int32_t integer;
        uint8_t byte;
    } data;
    void* auxiliaryData;
};

} // namespace GFx
} // namespace Scaleform

void BSCRC32_GenerateCRC(uint32_t* hash, InventoryItem* item, uint32_t seed);

extern InventoryEntry* BuildABot_pCurrentModNode;
extern bool BuildABot_ItemCardUpdateQueued;

// src: reasoned name, a displayed item and its associated list data.
struct InventoryListItem
{
    InventoryItem* item;
    void* listData;
};

// src: reasoned name, the list array uses the heap allocator and count.
struct InventoryList
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
};

// src: reasoned name, item lookup uses buckets with linked collisions.
struct InventoryEntryTable
{
    struct Entry
    {
        InventoryItem* item;
        InventoryEntry* value;
        Entry* next;
    };

    const Entry* Find(InventoryItem* const& item, uint32_t hash) const
    {
        const Entry* found = nullptr;
        if (buckets != nullptr) {
            const Entry* entry = &buckets[hash & (capacity - 1)];
            if (entry != nullptr && entry->next != nullptr) {
                do {
                    if (entry->item == item) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry != nullptr && entry != end);
            }
        }
        return found;
    }

    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* end;
    void* allocatorData;
    Entry* buckets;
};

// src: reasoned name, the menu supplies the inventory level and selected index.
struct InventoryMenu
{
    std::aligned_storage<0x20, 8>::type menuBase;
    Scaleform::GFx::Value menuObject;
    std::aligned_storage<0x400, 8>::type inventoryDisplayState;
    InventoryList items;
    void* itemListData;
    uint32_t selectedIndex;
    std::aligned_storage<0xA4, 4>::type selectionState;
    Scaleform::GFx::Value listObject;
    std::aligned_storage<0x2F8, 8>::type inventoryState;
    InventoryEntryTable entries;
};

// src: reasoned name, updates the globally tracked entry for the selected inventory item.
void UpdateSelectedInventoryEntry(InventoryMenu* menu)
{
    Scaleform::GFx::Value inventoryLevel;
    if (menu->menuObject.GetMember("inventoryLevel", &inventoryLevel) &&
        inventoryLevel.data.byte == 1) {
        menu->selectedIndex = 0;
    } else {
        Scaleform::GFx::Value selectedIndex;
        if (menu->listObject.GetMember("selectedIndex", &selectedIndex) &&
            selectedIndex.GetType() == Scaleform::GFx::Value::kInt) {
            const int32_t index = selectedIndex.data.integer;
            menu->selectedIndex = static_cast<uint32_t>(index >= 0 ? index : 0);
        }
        selectedIndex.ReleaseManaged();
    }

    InventoryEntry* selectedEntry = nullptr;
    if (menu->selectedIndex < menu->items.count.size) {
        const InventoryListItem& item =
            static_cast<const InventoryListItem*>(menu->items.storage.data)[menu->selectedIndex];
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, item.item, 0);

        const InventoryEntryTable::Entry* entry = menu->entries.Find(item.item, hash);
        if (entry != nullptr)
            selectedEntry = entry->value;
    }

    BuildABot_pCurrentModNode = selectedEntry;
    BuildABot_ItemCardUpdateQueued = true;
    inventoryLevel.ReleaseManaged();
}
}   // namespace f4m_140baab90

// @f4 0x140bab520
// RobotModMenu::AdvanceMovie   robotmodmenu.cpp:870
namespace f4m_140bab530 {
// src: RTTI (.?AVRobotModMenu@@, a workbench menu); fields from this function; slot 62 refreshes it
class RobotModMenuView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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

    uint8_t unk008[0x508];
    uint8_t valueType;   // 510 (a movie value's type)
};

extern bool BuildABot_ItemCardUpdateQueued;      // a refresh is waiting on BuildABot_QModPreviewQueued
extern bool BuildABot_bModSlotListDirty;      // a refresh is pending
extern float DAT_143759a28;     // the last frame time
void ExamineMenu_AdvanceMovie(RobotModMenuView* menu, float time);   // the base menu's update
bool BuildABot_QModPreviewQueued();                                    // whether loading is still in progress
void RobotModMenu_onUpdateItemCard(RobotModMenuView* menu);              // the delayed refresh

// src: RTTI (slot 4 of RobotModMenu's vtable); the function's name is not known. Runs the base update, the delayed
// refresh once loading is done, the pending refresh (slot 62) once the movie value is set, and keeps the frame time.
void RobotModMenu_AdvanceMovie(RobotModMenuView* menu, float time)
{
    ExamineMenu_AdvanceMovie(menu, time);
    if (BuildABot_ItemCardUpdateQueued && !BuildABot_QModPreviewQueued()) {
        BuildABot_ItemCardUpdateQueued = false;
        RobotModMenu_onUpdateItemCard(menu);
    }
    if ((menu->valueType & 0x8f) && BuildABot_bModSlotListDirty) {
        menu->v62();
        BuildABot_bModSlotListDirty = false;
    }
    DAT_143759a28 = time;
}
}   // namespace f4m_140bab530

// @f4 0x140babb90
// RobotModMenu::RevertToInventoryItem   robotmodmenu.cpp:623
namespace f4m_140babba0 {
void BuildABot_RevertMod(void*);
void RobotModMenu_SetCurrentModTreeNode(void*);

void RobotModMenu_RevertToInventoryItem(void* apArg1)
{
    BuildABot_RevertMod(apArg1);
    RobotModMenu_SetCurrentModTreeNode(apArg1);
}
}   // namespace f4m_140babba0

// @f4 0x140babdb0
// RobotModMenu::UpdateModChoiceList   robotmodmenu.cpp:461
namespace f4m_140babdc0 {
// RobotModMenu control-menu handler (virtual function slot 63). src: RTTI class RobotModMenu.
struct RobotModMenu {
    virtual void vtableSlot0();
    virtual void vtableSlot1();
    virtual void vtableSlot2();
    virtual void vtableSlot3();
    virtual void vtableSlot4();
    virtual void vtableSlot5();
    virtual void vtableSlot6();
    virtual void vtableSlot7();
    virtual void vtableSlot8();
    virtual void vtableSlot9();
    virtual void vtableSlot10();
    virtual void vtableSlot11();
    virtual void vtableSlot12();
    virtual void vtableSlot13();
    virtual void vtableSlot14();
    virtual void vtableSlot15();
    virtual void vtableSlot16();
    virtual void vtableSlot17();
    virtual void vtableSlot18();
    virtual void vtableSlot19();
    virtual void vtableSlot20();
    virtual void vtableSlot21();
    virtual void vtableSlot22();
    virtual void vtableSlot23();
    virtual void vtableSlot24();
    virtual void vtableSlot25();
    virtual void vtableSlot26();
    virtual void vtableSlot27();
    virtual void vtableSlot28();
    virtual void vtableSlot29();
    virtual void vtableSlot30();
    virtual void vtableSlot31();
    virtual void vtableSlot32();
    virtual void vtableSlot33();
    virtual void vtableSlot34();
    virtual void vtableSlot35();
    virtual void vtableSlot36();
    virtual void vtableSlot37();
    virtual void vtableSlot38();
    virtual void vtableSlot39();
    virtual void vtableSlot40();
    virtual void vtableSlot41();
    virtual void vtableSlot42();
    virtual void vtableSlot43();
    virtual void vtableSlot44();
    virtual void vtableSlot45();
    virtual void vtableSlot46();
    virtual void vtableSlot47();
    virtual void vtableSlot48();
    virtual void vtableSlot49();
    virtual void vtableSlot50();
    virtual void vtableSlot51();
    virtual void vtableSlot52();
    virtual void vtableSlot53();
    virtual void vtableSlot54();
    virtual void vtableSlot55();
    virtual void vtableSlot56();
    virtual void vtableSlot57();
    virtual void vtableSlot58();
    virtual void vtableSlot59();
    virtual void vtableSlot60();
    virtual void vtableSlot61();
    // vtable offset 0x1f0 (slot index 62).
    virtual void refreshMenuState();
};

bool BuildABot_QModPreviewQueued(RobotModMenu* menu);
void RobotModMenu_SetCurrentModTreeNode(RobotModMenu* menu);
void ExamineMenu_UpdateModChoiceList(RobotModMenu* menu);

extern uint8_t BuildABot_bModSlotListDirty;

void RobotModMenu_UpdateModChoiceList(RobotModMenu* menu)
{
    if (!BuildABot_QModPreviewQueued(menu))
    {
        if (BuildABot_bModSlotListDirty)
        {
            menu->refreshMenuState();
            BuildABot_bModSlotListDirty = 0;
        }
        RobotModMenu_SetCurrentModTreeNode(menu);
        ExamineMenu_UpdateModChoiceList(menu);
    }
}
}   // namespace f4m_140babdc0

// @f4 0x140bac2f0
// RobotModMenu::PreviousItemPart   robotmodmenu.cpp:1071
namespace f4m_140bac300 {
void ExamineMenu_PreviousItemPart(void*);
void RobotModMenu_SetCurrentModTreeNode(void*);

void RobotModMenu_PreviousItemPart(void* apArg1)
{
    ExamineMenu_PreviousItemPart(apArg1);
    RobotModMenu_SetCurrentModTreeNode(apArg1);
}
}   // namespace f4m_140bac300

// @f4 0x140bac320
// RobotModMenu::NextItemPart   robotmodmenu.cpp:1061
namespace f4m_140bac330 {
void ExamineMenu_NextItemPart(void*);
void RobotModMenu_SetCurrentModTreeNode(void*);

void RobotModMenu_NextItemPart(void* apArg1)
{
    ExamineMenu_NextItemPart(apArg1);
    RobotModMenu_SetCurrentModTreeNode(apArg1);
}
}   // namespace f4m_140bac330

// @f4 0x140bac540
// RobotModMenu::GetInitialObjectInstanceExtra   robotmodmenu.cpp:608
namespace f4m_140bac550 {
class RobotModMenu;

int RobotModMenu_GetInitialObjectInstanceExtra(const RobotModMenu*)
{
    return 0;
}
}   // namespace f4m_140bac550

// @f4 0x140bac5f0
// RobotModMenu::HighlightWeaponPart   robotmodmenu.cpp:451
namespace f4m_140bac600 {
class RobotModMenu;

// src: RTTI (slot 40 of RobotModMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void RobotModMenu_HighlightWeaponPart(RobotModMenu* object)
{
}
}   // namespace f4m_140bac600

// @f4 0x140bac600
// RobotModMenu::ShouldShowModSlot   robotmodmenu.cpp:359
namespace f4m_140bac610 {
void RobotModMenu_ShouldShowModSlot(void*, void*, int);

void RobotModMenu_ShouldShowModSlot_2(void* apArg1, void* apArg2)
{
    RobotModMenu_ShouldShowModSlot(apArg1, apArg2, 0);
}
}   // namespace f4m_140bac610

// @f4 0x140bac610
// RobotModMenu::ShowCurrent3D   robotmodmenu.cpp:1756
namespace f4m_140bac620 {
void UIUtils_SetText(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void RobotModMenu_ShowCurrent3D(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[44](arg0);
    UIUtils_SetText((arg0 + 0x4A8), result2, 0, 0);
    *reinterpret_cast<uint8_t*>((arg0 + 0x558)) = 1;
}
}   // namespace f4m_140bac620

// @f4 0x140bac6d0
// RobotModMenu::GetCurrentObj   robotmodmenu.cpp:263
namespace f4m_140bac6e0 {
class TESBoundObject;
class TESObjectREFR;
class RobotModMenu;

// Intrusive reference-counted header stored inside game objects (vtable, then count).
class NiRefCountedLite {
public:
    virtual ~NiRefCountedLite();
    virtual void Free();
    long refCount;
};

// Stand-in for the object layout the function reads: refcount header at +0x20, base object at +0xe0.
class TESObjectREFR {
public:
    unsigned char pad_0000[0x20];
    NiRefCountedLite refHeader;
    unsigned char pad_0030[0xb0];
    TESBoundObject* baseObject;
};

// Drops one reference taken by the handle resolver (the pointer is known to be non-null here).
inline void ReleaseRefLite(TESObjectREFR* ref) {
    NiRefCountedLite* h = &ref->refHeader;
    long old = _InterlockedExchangeAdd(&h->refCount, -1);
    if (((old - 1) & 0x3ff) == 0) {
        h->Free();
    }
}

const uint32_t* BuildABot_QBuildRobot(uint32_t* out);
bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, TESObjectREFR** out);

class RobotModMenu {
public:
    virtual TESBoundObject* GetCurrentObj();
};

// src: PC_PDB_2019 0x140bac6e0
TESBoundObject* RobotModMenu::GetCurrentObj() {
    uint32_t sprobot;
    const uint32_t* h = BuildABot_QBuildRobot(&sprobot);
    TESObjectREFR* spRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(h, &spRef);
    TESBoundObject* result = spRef->baseObject;
    ReleaseRefLite(spRef);
    return result;
}
}   // namespace f4m_140bac6e0

// @f4 0x140bacad0
// RobotModMenu::SetMouseRotation   robotmodmenu.cpp:1588
namespace f4m_140bacae0 {
extern unsigned char DAT_143759a2c;
void RobotModMenu_SetMouseRotation(const void* context, unsigned char value)
{
    DAT_143759a2c = value;
}
}   // namespace f4m_140bacae0

// @f4 0x140bacae0
// RobotModMenu::UpdateItemCard   robotmodmenu.cpp:1336
namespace f4m_140bacaf0 {
class RobotModMenu;

// src: RTTI (slot 46 of RobotModMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void RobotModMenu_UpdateItemCard(RobotModMenu* object)
{
}
}   // namespace f4m_140bacaf0

// @f4 0x140bacaf0
// RobotModMenu::GetItemExtraDataList   robotmodmenu.cpp:1580
namespace f4m_140bacb00 {
struct RobotCustomizationData_140bacb00;

struct RobotReferenceCount_140bacb00 {
    virtual void Slot0();
    virtual void DeleteThis();

    volatile long count;
};

struct RobotReference_140bacb00 {
    char unknown0[0x20];
    RobotReferenceCount_140bacb00 referenceCount;
    char unknown1[0xd0];
    RobotCustomizationData_140bacb00* customization;
};

uint32_t* BuildABot_QBuildRobot(uint32_t* handle);
void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, RobotReference_140bacb00** reference);

struct RobotModMenu {
    RobotCustomizationData_140bacb00* RobotModMenu_GetItemExtraDataList();
};

RobotCustomizationData_140bacb00* RobotModMenu::RobotModMenu_GetItemExtraDataList()
{
    uint32_t handle;
    uint32_t* initializedHandle = BuildABot_QBuildRobot(&handle);
    RobotReference_140bacb00* reference = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(initializedHandle, &reference);
    if (reference) {
        RobotCustomizationData_140bacb00* result = reference->customization;
        RobotReferenceCount_140bacb00& count = reference->referenceCount;
        if (((_InterlockedExchangeAdd(&count.count, -1) - 1) & 0x3ff) == 0) {
            count.DeleteThis();
        }
        return result;
    }
    return 0;
}
}   // namespace f4m_140bacb00

// @f4 0x140bacb60
// RobotModMenu::AddLooseModToModChoiceArray   robotmodmenu.cpp:1677
namespace f4m_140bacb70 {
class BGSKeyword;
class BGSConstructibleObject;

// A list of keywords of one type.  src: PC_PDB_2019 (class name)
template <int TYPE>
class BGSTypedKeywordValueArray {
public:
    // src: PC_PDB_2019 (bound name)
    bool HasKeyword(BGSKeyword* apKeyword) const;
    uint8_t pad00[0x10];
};

// The modifications of objects.  src: PC_PDB_2019 (namespace name)
namespace BGSMod {
namespace Attachment {
    // A modification.  src: PC_PDB_2019 (class name and field names)
    class Mod {
    public:
        uint8_t pad00[0xb0];
        BGSTypedKeywordValueArray<4> FilterKeywords;   // +B0
    };
}
}

// CRC-32 hashes.  src: PC_PDB_2019 (namespace name)
namespace BSCRC32 {
    // src: PC_PDB_2019 (bound name)
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aData, unsigned int aSeed);
}

// A hash set of mods.  src: reasoned; layout src: modding community (CommonLibF4 BSTScatterTable)
struct ModHashSet {
    struct Entry {
        BGSMod::Attachment::Mod* key;
        Entry* next;
    };
    // Tells whether the set holds a mod.  src: reasoned
    __forceinline bool Contains(BGSMod::Attachment::Mod* pmod) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(pmod), 0);
        Entry* entry = entries ? &entries[hash & (capacity - 1)] : 0;
        if (entry && entry->next) {
            do {
                if (entry->key == pmod) {
                    return true;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return false;
    }

    uint8_t pad00[0xc];
    uint32_t capacity;     // +0C
    uint32_t free;         // +10
    uint32_t good;         // +14
    Entry* sentinel;       // +18
    uint64_t pad20;
    Entry* entries;        // +28
};
// The mods the robot menu does not offer.  src: reasoned
extern ModHashSet BuildABot_SelectionDirectionalExcludedMods;

// The robot workbench.  src: PC_PDB_2019 (namespace name)
namespace BuildABot {
    // src: PC_PDB_2019 (bound name)
    bool CanModBePlacedAtIdx(const BGSMod::Attachment::Mod& arMod, unsigned char aucIdx);

    // One node of the robot's tree of mod slots.  src: PC_PDB_2019 (class name); layout src: reasoned (the mods +20,
    // their count +30, the current mod +48, the slot index +4C; the elements have Mod's FilterKeywords at +B0)
    class ModTreeNode {
    public:
        // The mod being shown, if any.  src: reasoned
        BGSMod::Attachment::Mod* GetCurrentMod() const { return currentIndex < modCount ? mods[currentIndex] : 0; }

        uint8_t pad00[0x20];
        BGSMod::Attachment::Mod** mods;   // +20
        uint32_t modCapacity;
        uint32_t pad2C;
        uint32_t modCount;         // +30
        uint8_t pad34[0x14];
        uint32_t currentIndex;     // +48
        uint8_t slotIndex;         // +4C
    };
}
// The root of the mod slot tree.  src: reasoned
extern BuildABot::ModTreeNode* BuildABot_pCurrentModNode;
// The keyword of the mods whose slot takes no loose mods.  src: reasoned
extern BGSKeyword* DAT_1459dcb08;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x2c8];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (the mod +0, the rank +30)
    struct ModChoiceData {
        BGSMod::Attachment::Mod* mod;            // +00
        uint8_t pad08[0x28];
        unsigned char rank;                      // +30
        uint8_t pad31[7];
    };
    // src: PC_PDB_2019 (field type BSTArray<WorkbenchMenuBase::ModChoiceData>)
    struct ModChoiceDataArray {
        ModChoiceData* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
        uint32_t pad14;
    };

    ModChoiceDataArray ModChoiceArray;                // +2D0
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual bool AddLooseModToModChoiceArray(BGSMod::Attachment::Mod* pmod, unsigned char crank);
};

// The menu that modifies a robot.  src: PC_PDB_2019 (class name)
class RobotModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual bool AddLooseModToModChoiceArray(BGSMod::Attachment::Mod* pmod, unsigned char crank);
};

// Adds a loose mod to the choices, unless the current mod's slot takes no loose mods, the mod is one the menu does not
// offer or cannot go in the slot, or the choices hold it at that rank already.  src: PC_PDB_2019 0x140bacb70
bool RobotModMenu::AddLooseModToModChoiceArray(BGSMod::Attachment::Mod* pmod, unsigned char crank)
{
    BGSMod::Attachment::Mod* currentMod = BuildABot_pCurrentModNode ? BuildABot_pCurrentModNode->GetCurrentMod() : 0;
    if ((currentMod && DAT_1459dcb08 && currentMod->FilterKeywords.HasKeyword(DAT_1459dcb08)) ||
        BuildABot_SelectionDirectionalExcludedMods.Contains(pmod) ||
        (BuildABot_pCurrentModNode && pmod && !BuildABot::CanModBePlacedAtIdx(*pmod, BuildABot_pCurrentModNode->slotIndex))) {
        return false;
    }
    int index = -1;
    for (uint32_t i = 0; i < ModChoiceArray.size && index == -1; ++i) {
        const ModChoiceData& choice = ModChoiceArray.data[i];
        if (choice.mod == pmod && choice.rank == crank) {
            index = i;
        }
    }
    bool added = index == -1;
    if (added) {
        ExamineMenu::AddLooseModToModChoiceArray(pmod, 0);
    }
    return added;
}
}   // namespace f4m_140bacb70

// @f4 0x140bacd30
// RobotModMenu::HandleEvent   robotmodmenu.cpp:1596
namespace f4m_140bacd40 {
void BuildABot_InputHandler_HandleEvent(char*);
extern char DAT_143759a18[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void RobotModMenu_HandleEvent(char* arg0, void* arg1)
{
    BuildABot_InputHandler_HandleEvent(DAT_143759a18);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x100));
    (*reinterpret_cast<void (***)(char*, void*)>((arg0 + 0x100)))[6]((arg0 + 0x100), arg1);
}
}   // namespace f4m_140bacd40

// @f4 0x140badab0
// RobotModMenu::PreDisplay   robotmodmenu.cpp:616
namespace f4m_140badac0 {
class RobotModMenu;

// src: RTTI (slot 5 of RobotModMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void RobotModMenu_PreDisplay(RobotModMenu* object)
{
}
}   // namespace f4m_140badac0

// @f4 0x140badac0
// RobotModMenu::UpdateMenu   robotmodmenu.cpp:1104
namespace f4m_140badad0 {
struct Object;
struct Object2;
struct Object3;
struct RobotModMenu;
struct Object5;
struct Object6;

struct Object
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
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
};

struct Object2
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
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual Object3* vf140();
};

struct Object3
{
    uint8_t pad0[0x108];
    unsigned __int64 m108; // +0x108
    uint8_t pad110[0x8];
    int m118; // +0x118
};

struct RobotModMenu
{
    uint8_t pad0[0x869];
    unsigned char m869; // +0x869
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern void* BuildABot_pCurrentModNode;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* BuildABot_QBuildRobot(void*);
void* WorkbenchMenuBase_UpdateMenu(void*);

void RobotModMenu_UpdateMenu(RobotModMenu* apThis)
{
    int tmp;
    Object* tmp2;
    void* result = BuildABot_QBuildRobot(&tmp);
    tmp2 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(result, &tmp2);
    Object5* value8 = (Object5*)tmp2;
    if (BuildABot_pCurrentModNode != 0)
    {
        Object2* value3 = (Object2*)tmp2;
        void* result3 = tmp2->vf140();
        if (result3 != 0)
        {
            Object3* result4 = (Object3*)value3->vf140();
            if ((((uint8_t)(result4->m108 >> 37) & 1)) != 0)
            {
                WorkbenchMenuBase_UpdateMenu(apThis);
                if (apThis->m869 == 0)
                {
                    Object3* result6 = (Object3*)value3->vf140();
                    result6->m118 = 0x3f800000;
                }
            }
        }
        value8 = (Object5*)value3;
    }
    if (value8 != 0)
    {
        Object6* sub = (Object6*)&value8->m20;
        long result7 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result7 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace f4m_140badad0

// @f4 0x140badb90
// RobotModMenu::Call   robotmodmenu.cpp:1164
namespace f4m_140badba0 {
struct InventoryMenu;
void UpdateSelectedInventoryEntry(InventoryMenu* menu);

struct Message_140badba0
{
    char pad[0x30];
    int type;                   // 0x30
};

// src: RTTI
struct RobotModMenu
{
    char pad[0x86a];
    bool busy;                  // 0x86a

    void RobotModMenu_Call(Message_140badba0* message);
    void ExamineMenu_Call(Message_140badba0* message);
    void RobotModMenu_ShowBaseBotConfirm(bool flag);
};

void RobotModMenu::RobotModMenu_Call(Message_140badba0* message)
{
    int type = message->type;
    switch (type)
    {
    case 4:
    case 8:
        if (!busy)
        {
            RobotModMenu_ShowBaseBotConfirm(type == 4);
            return;
        }
        break;
    case 0x1e:
        return;
    case 0x23:
        UpdateSelectedInventoryEntry((InventoryMenu*)this);
        break;
    }
    ExamineMenu_Call(message);
}
}   // namespace f4m_140badba0

// @f4 0x140bae2d0
// <lambda_157759e63479f81d90eaa53f7b588d04>::operator()   aiprocess.h:1380
namespace f4m_140bae2e0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_157759e6_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140bae2e0

// @f4 0x140bae300
// <lambda_e5e004170e1a34ce6a4b01dee76edffd>::operator()   aiprocess.h:1395
namespace f4m_140bae310 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_e5e00417_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140bae310

// @f4 0x140bae320
// `anonymous namespace'::GetPrefixForKeywordAndIndex   robotmodmenu.cpp:113
namespace f4m_140bae330 {
struct LocalState_140bae330
{
    uint32_t hash;
    uint32_t unk04;
};

struct HashEntry_140bae330
{
    void* key;
    uint32_t index;
    uint32_t unk0c;
    HashEntry_140bae330* next;
};

struct Node_140bae330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t kind;
};

extern HashEntry_140bae330* DAT_1437820b0;
extern uint32_t DAT_143782094;
extern HashEntry_140bae330* DAT_1437820a0;
extern void* DAT_1459de190;
extern void* DAT_1459de1c8;

extern "C" void BSCRC32_GenerateCRC(LocalState_140bae330*, void*, int, uint8_t);
extern "C" Node_140bae330* BGSListForm_GetItemAtIndex(void*, uint32_t);
extern "C" uint32_t BGSListForm_QSizeOfArray(Node_140bae330*);
extern "C" int BGSListForm_GetItemIndex(Node_140bae330*, void*);
extern "C" const char* BGSKeyword_GetDisplayName(Node_140bae330*);
extern "C" void* BSFixedString_ctor(void*, const char*);
extern "C" void BSFixedString_op_assign(void*, void*);
extern "C" void BSFixedString_dtor(void*);

// src: PC_PDB_2019 0x140bae330
bool GetPrefixForKeywordAndIndex_f(void* key, uint8_t mode, void* out, uint8_t flag)
{
    LocalState_140bae330 local;
    BSCRC32_GenerateCRC(&local, key, 0, flag);
    HashEntry_140bae330* found = 0;
    HashEntry_140bae330* table = DAT_1437820b0;
    HashEntry_140bae330* entry = table ? &table[(DAT_143782094 - 1) & local.hash] : found;
    if (entry != found && entry->next != found)
    {
        HashEntry_140bae330* sentinel = DAT_1437820a0;
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry != found && entry != sentinel);
    }

    bool result = found != 0;
    if (result)
    {
        result = false;
        uint32_t index = found->index;
        if (index != 0xffffffffu)
        {
            Node_140bae330* node = BGSListForm_GetItemAtIndex(DAT_1459de190, index);
            if (node->kind == 0x5e)
            {
                uint32_t nextIndex = (uint32_t)mode + 1;
                if (BGSListForm_QSizeOfArray(node) > nextIndex)
                {
                    Node_140bae330* child = BGSListForm_GetItemAtIndex(node, nextIndex);
                    if (child != 0 && child->kind == 4)
                    {
                        if (flag != 0 || BGSListForm_GetItemIndex(node, DAT_1459de1c8) < 0)
                        {
                            const char* text = BGSKeyword_GetDisplayName(child);
                            void* constructed = BSFixedString_ctor(&local, text);
                            BSFixedString_op_assign(out, constructed);
                            BSFixedString_dtor(&local);
                            result = true;
                        }
                    }
                }
            }
        }
    }
    if (!result)
        result = false;
    return result;
}
}   // namespace f4m_140bae330

// @f4 0x140bae810
// <lambda_1b9e47868052b9c79feb97a6bc126f1e>::operator()   robotmodmenu.cpp:387
namespace f4m_140bae820 {
namespace BSContainer {
enum ForEachResult {
	kStop = 0,
	kContinue = 1
};
}

class TESForm {
public:
	void* vtbl;
	void* unk08;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned short sInGameFormFlags;
	unsigned char cFormType;
};

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	T* begin() const { return !size ? 0 : (T*)data; }
	T* end() const { return !size ? 0 : (T*)data + size; }
};

class TESDataHandler {
public:
	char unk000[0xde8];
	BSTArray<BGSMod::Attachment::Mod*> ModsA;
};

extern TESDataHandler* DAT_1458cf080;

struct InnerLambda {
	void* pCapture0;
	void* pCapture1;
	bool* pbResult;
	TESForm** ppObj;
	void* pCapture3;
	void* pCapture4;

	BSContainer::ForEachResult lambda_9b253986_op_call(BGSMod::Attachment::Mod* apMod) const;
};

struct OuterLambda {
	void* pCapture0;
	void* pCapture1;
	bool* pbResult;
	void* pCapture3;
	void* pCapture4;

	BSContainer::ForEachResult lambda_1b9e4786_op_call(TESForm* const& arItem) const;
};

// src: PC_PDB_2019 0x140bae820
BSContainer::ForEachResult OuterLambda::lambda_1b9e4786_op_call(TESForm* const& arItem) const
{
	TESForm* pobj = arItem;
	if (pobj && pobj->cFormType == 0x23 && (bool)((pobj->iFormFlags >> 7) & 1)) {
		InnerLambda kInner = { pCapture0, pCapture1, pbResult, &pobj, pCapture3, pCapture4 };
		TESDataHandler* pDataHandler = DAT_1458cf080;
		BGSMod::Attachment::Mod* const* it = pDataHandler->ModsA.begin();
		BGSMod::Attachment::Mod* const* itEnd = pDataHandler->ModsA.end();
		for (; it != itEnd; ++it) {
			if (*it && kInner.lambda_9b253986_op_call(*it) == BSContainer::kStop)
				break;
		}
		return *pbResult ? BSContainer::kStop : BSContainer::kContinue;
	}
	return BSContainer::kStop;
}
}   // namespace f4m_140bae820

// @f4 0x140bae930
// <lambda_9b253986e3b79d7f91fe5460088f243d>::operator()   robotmodmenu.cpp:392
namespace f4m_140bae940 {
extern "C" void* DAT_143759ae8;
extern "C" unsigned int DAT_143759acc;
extern "C" void* DAT_143759ad8;

class ExtraDataList;
class TESObjectMISC;

class TESForm {
public:
    char pad0[0xc0];
    unsigned short m_keywordIndex;
};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
public:
    bool CanBeUsedOnForm(TESForm*, ExtraDataList const&) const;
    TESObjectMISC* GetLooseMod() const;
};
}
}

class BGSKeyword {
public:
    enum KeywordType : unsigned int { kModAssociation = 2 };
    static BGSKeyword* GetTypedKeywordByIndex(BGSKeyword::KeywordType, unsigned short);
};

class BotObject {
public:
    char pad0[0x4c];
    unsigned char m_placementIndex;
};

class BuildABot {
public:
    static bool CanModBePlacedAtIdx(BGSMod::Attachment::Mod const&, unsigned char);
};

class FirstObject {
public:
    virtual void* f00(); virtual void* f01(); virtual void* f02(); virtual void* f03();
    virtual void* f04(); virtual void* f05(); virtual void* f06(); virtual void* f07();
    virtual void* f08(); virtual void* f09(); virtual void* f10(); virtual void* f11();
    virtual void* f12(); virtual void* f13(); virtual void* f14(); virtual void* f15();
    virtual void* f16(); virtual void* f17(); virtual void* f18(); virtual void* f19();
    virtual void* f20(); virtual void* f21(); virtual void* f22(); virtual void* f23();
    virtual void* f24(); virtual void* f25(); virtual void* f26(); virtual void* f27();
    virtual void* f28(); virtual void* f29(); virtual TESForm* getExtra();
};

class SecondObject {
public:
    char pad0[0x100];
    ExtraDataList* m_extra;
};

enum ForEachResult { kStop = 0, kContinue = 1 };

struct Entry {
    void* m_key;
    Entry* m_next;
};

struct CaptureFirst { FirstObject* object; };
struct CaptureSecond { SecondObject* object; };
struct ModHolder { TESObjectMISC* value; };
struct KeywordHolder { BGSKeyword* value; };
struct BotHolder { BotObject* value; };

extern "C" void BSCRC32_GenerateCRC(unsigned int&, unsigned __int64, unsigned int);
extern "C" bool BuildABot_CanModBePlacedAtIdx(BGSMod::Attachment::Mod const&, unsigned char);

__forceinline bool IsModListed(void* form)
{
    unsigned int crc;
    BSCRC32_GenerateCRC(crc, (unsigned __int64)form, 0);
    Entry* buckets = (Entry*)DAT_143759ae8;
    if (!buckets)
        return false;
    unsigned int mask = DAT_143759acc - 1;
    Entry* node = (Entry*)((char*)buckets + ((unsigned __int64)(crc & mask) << 4));
    if (!node)
        return false;
    if (!node->m_next)
        return false;
    Entry* stop = (Entry*)DAT_143759ad8;
    do
    {
        if (node->m_key == form)
            return true;
        node = node->m_next;
        if (!node)
            return false;
    } while (node != stop);
    return false;
}

struct Lambda140bae940 {
    CaptureFirst* first;
    CaptureSecond* second;
    unsigned char* result;
    ModHolder* mod;
    KeywordHolder* keyword;
    BotHolder* bot;
    ForEachResult operator()(BGSMod::Attachment::Mod* apForm) const;
};

// src: PC_PDB_2019 0x140bae940
ForEachResult Lambda140bae940::operator()(BGSMod::Attachment::Mod* apForm) const
{
    ExtraDataList* extra = this->second->object->m_extra;
    TESForm* form = this->first->object->getExtra();
    bool usable = apForm->CanBeUsedOnForm(form, *extra);
    TESObjectMISC* loose = apForm->GetLooseMod();
    int ok = loose == this->mod->value
           && BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kModAssociation, apForm->m_keywordIndex) == this->keyword->value
           && !IsModListed(apForm)
           && (!this->bot->value || BuildABot_CanModBePlacedAtIdx(*apForm, this->bot->value->m_placementIndex));
    *this->result = (unsigned char)ok;
    return !(usable && *this->result) ? kContinue : kStop;
}
}   // namespace f4m_140bae940

// @f4 0x140baecc0
// <lambda_c1e4ca27d5152c1e28d8761040ead055>::operator()   robotmodmenu.cpp:542
namespace f4m_140baecd0 {
class BGSKeyword;
class TESBoundObject : public TESForm {};
namespace BGSMod { namespace Attachment {
class Mod : public TESForm {
public:
    bool CanBeUsedOnForm(TESForm*, const ExtraDataList&) const;
    char attachmentData[0xc0 - sizeof(TESForm)];
    unsigned short attachPoint;
};
}}
using BGSMod::Attachment::Mod;
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR*, TESObjectREFR*, const TESForm*);
    char data[0x70];
};
class TESCondition {
public:
    void* head;
    bool IsTrueForAllButFunction(ConditionCheckParams&, unsigned) const;
};
class BGSConstructibleObject : public TESForm {
public:
    char components[0x50 - sizeof(TESForm)];
    void* pRequiredItemA;
    TESCondition Conditions;
    TESForm* pCreatedItem;
    TESForm* GetCreatedItem() const { return pCreatedItem; }
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    static TESForm* CreatedItem(BGSConstructibleObject* recipe) { return recipe ? recipe->GetCreatedItem() : 0; }
};
struct AttachPointChoice { void* object; BGSKeyword* keyword; };
struct RobotModMenu;
struct RobotMenuOperations {
    void* inherited[0x43];
    void (*SetDataForConditionCheck)(RobotModMenu*);
};
struct RobotModMenu {
    RobotMenuOperations* operations;
    char menuState[0x2d0 - 8];
    char ModChoiceArray[0x18];
    char examineState[0x440 - 0x2e8];
    AttachPointChoice* attachPoints;
    unsigned capacity;
    unsigned arrayPadding;
    unsigned size;
    char selection[12];
    unsigned selectedIndex;
};
struct ModTreeNode {
    char nodeData[0x4c];
    unsigned char index;
};
struct ModEntry { Mod* mod; ModEntry* next; };
extern ModTreeNode* BuildABot_pCurrentModNode;
extern unsigned DAT_143759acc;
extern ModEntry* DAT_143759ad8;
extern ModEntry* DAT_143759ae8;
extern TESObjectREFR* pPlayer;
extern void* nsUIUtils_pModdedObject;
extern void* nsUIUtils_pModdedInstanceData;
extern BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(int, unsigned short);
extern void BSCRC32_GenerateCRC(unsigned&, uint64_t, unsigned);
extern bool BuildABot_CanModBePlacedAtIdx(const Mod&, unsigned char);
extern unsigned char Attachment_Mod_CalculateRankForPlayerMadeMod(const TESBoundObject&, const Mod&);
extern unsigned BSTArray_Add_3(void*, BGSConstructibleObject*, Mod*, unsigned char);
__forceinline bool IsExcludedMod(Mod* mod) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(mod), 0);
    if (DAT_143759ae8) {
        ModEntry* entry = DAT_143759ae8 + (hash & (DAT_143759acc - 1));
        if (entry && entry->next) {
            do {
                if (entry->mod == mod) return true;
                entry = entry->next;
            } while (entry && entry != DAT_143759ad8);
        }
    }
    return false;
}
inline const ExtraDataList& GetRobotExtraData(const TESObjectREFR* robot) {
    return *robot->spExtraList.pPtr;
}
struct lambda_c1e4ca27d5152c1e28d8761040ead055 {
    RobotModMenu* menu;
    TESObjectREFR** robot;
    Mod** currentMod;
    TESBoundObject** object;
    int operator()(BGSConstructibleObject* apForm) const;
};
// src: PC_PDB_2019 0x140baecd0
int lambda_c1e4ca27d5152c1e28d8761040ead055::operator()(BGSConstructibleObject* apForm) const {
    BGSConstructibleObject* recipe = !apForm->IsDeleted() ? apForm : 0;
    TESForm* created = BGSConstructibleObject::CreatedItem(recipe);
    if (created && created->cFormType == 0x90) {
        Mod* mod = static_cast<Mod*>(recipe->pCreatedItem);
        if (mod && menu->selectedIndex < menu->size) {
            BGSKeyword* keyword = BGSKeyword_GetTypedKeywordByIndex(2, mod->attachPoint);
            if (keyword == menu->attachPoints[menu->selectedIndex].keyword) {
                bool passes = true;
                if (recipe->Conditions.head) {
                    menu->operations->SetDataForConditionCheck(menu);
                    ConditionCheckParams params(pPlayer, pPlayer, 0);
                    passes = recipe->Conditions.IsTrueForAllButFunction(params, 0x11c0);
                    ConditionCheckParams robotParams(*robot, *robot, 0);
                    passes = passes && recipe->Conditions.IsTrueForAllButFunction(robotParams, 0x11c0);
                    nsUIUtils_pModdedObject = 0;
                    nsUIUtils_pModdedInstanceData = 0;
                }
                if ((*currentMod && *currentMod == mod) ||
                    (passes && !IsExcludedMod(mod) && (!BuildABot_pCurrentModNode || BuildABot_CanModBePlacedAtIdx(*mod, BuildABot_pCurrentModNode->index)) &&
                     mod->CanBeUsedOnForm(*object, GetRobotExtraData(*robot)))) {
                    if (recipe->pRequiredItemA) {
                        unsigned char rank = Attachment_Mod_CalculateRankForPlayerMadeMod(**object, *mod);
                        do { BSTArray_Add_3(menu->ModChoiceArray, recipe, mod, 1); } while (--rank);
                    } else {
                        BSTArray_Add_3(menu->ModChoiceArray, recipe, mod, 1);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140baecd0

// @f4 0x140baef60
// <lambda_8feaaf77985e2cd541eb3e6d53ccaea0>::operator()   robotmodmenu.cpp:650
namespace f4m_140baef70 {
int ExtraDataList_GetModRank(__int64);
__int64 TESObjectMISC_GetDefaultMod(__int64);
void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(__int64, __int64, int);

int lambda_8feaaf77_op_call(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 ptr2;
    unsigned int value;
    unsigned int value2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    ptr = *(__int64*)obj2;
    ptr2 = *(__int64*)((char*)obj2 + 8);
    value = 0;
    again:
    if (ptr2 != 0) {
        value2 = ExtraDataList_GetModRank(*(__int64*)((char*)ptr2 + 0x18));
        ptr2 = *(__int64*)((char*)ptr2 + 0x10);
        value = value2;
        if (value2 == 0) goto again;
    }
    if (*(unsigned char*)((char*)ptr + 0x1a) == 35) {
        if (((unsigned char)((unsigned int)*(int*)((char*)ptr + 0x10) >> 7) & 1) != 0) {
            ptr3 = *(__int64*)obj;
            ptr4 = (__int64)(unsigned int)*(int*)((char*)ptr3 + 0x2e8) * 56 + *(__int64*)((char*)ptr3 + 0x2d0);
            if (*(__int64*)ptr4 == TESObjectMISC_GetDefaultMod(ptr)) {
                ptr5 = *(__int64*)obj;
                if (*(unsigned char*)((char*)((__int64)(unsigned int)*(int*)((char*)ptr5 + 0x2e8) * 56) + *(__int64*)((char*)ptr5 + 0x2d0) + 48) == value) {
                    WorkbenchMenuBase_RemoveItemFromWorkshopContainers(ptr5, ptr, 1);
                    *(unsigned char*)*(__int64*)((char*)obj + 8) = 1;
                }
            }
        }
    }
    return (unsigned int)(unsigned char)(*(unsigned char*)*(__int64*)((char*)obj + 8) == 0);
}
}   // namespace f4m_140baef70

// @f4 0x140baf050
// <lambda_24e6f4dccaaf58610e280f0d2fa93133>::operator()   robotmodmenu.cpp:656
namespace f4m_140baf060 {
uint32_t ExtraDataList_GetModRank(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_24e6f4dc_op_call(char* arg0, char* arg1)
{
    uint32_t result1 = ExtraDataList_GetModRank(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace f4m_140baf060

// @f4 0x140baf0d0
// <lambda_fcd8abc5d4fcaf03d6ce9a082a4c11df>::operator()   robotmodmenu.cpp:763
namespace f4m_140baf0e0 {
// The script object whose name is looked up; only its name accessor is used here.
class ScriptObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetName();  // slot 0x3A
};

class BoundObject;

// A reference-counted handle (count at +8; slot 1 deletes it).
class ObjectHandle
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* GetOwner();  // slot 0x04
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual BoundObject* FindBound(void* name);  // slot 0x2E

    long refCount;
};

// One registered pair in the manager's list.
struct BoundEntry
{
    BoundObject* bound;
    ScriptObject* object;
};

// The bound-object list: a BSTArray of BoundEntry.
struct BoundEntryArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BoundMap
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* entries;
};

class BindManager
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual ObjectHandle* GetHandle();  // slot 0x33

    uint8_t unk008[0x440 - 0x8];
    BoundEntryArray boundList;
    uint8_t unk458[0x820 - 0x458];
    BoundMap boundMap;
};

struct BindSource
{
    uint8_t unk00[0x4C];
    uint8_t variant;
};

struct BindContext
{
    BindManager* manager;
    BindSource** source;
};

extern const char DAT_142d1cbbc[];
extern const char DAT_142c572f4[];
extern BindSource* BuildABot_pCurrentModNode;
extern void* TaskQueueInterface_pInstance;

void* NiAVObject_op_new(size_t size);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
bool RobotModMenu_ShouldShowModSlot(BindManager* manager, ScriptObject* object, uint8_t variant);
bool BSTScatterTableKernel_SetAt(BoundMap* map, void* entries, uint32_t hash, BoundObject** key, BindSource** value, uint8_t* slot);
void BSTScatterTableBase_Rehash(BoundMap* map);
void TaskQueueInterface_QueueNodeAttach(void* registry, BoundObject* bound, void* owner, bool flagA, bool flagB);
void BSCRC32_GenerateCRC(uint32_t* hash, BoundObject* key, uint32_t seed);
void** BSFixedString_ctor(void** name, const char* text);
void BSFixedString_dtor(void** name);
void NiObjectNET_SetName(BoundObject* bound, void** name);
BoundObject* NiNode_ctor(void* memory, void* parent);

static inline void AddEntry(BoundEntryArray* list, BoundObject* bound, ScriptObject* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
    uint32_t index = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(BoundEntry));
    BoundEntry* entry = &static_cast<BoundEntry*>(list->allocator.data)[index];
    if (entry)
    {
        entry->bound = bound;
        entry->object = object;
    }
}

// Binds a script object to the object named after the part of its name past the last '_': looks the name up through
// the manager's handle (creating and registering a new object when none exists), records the pair in the manager's
// list and hash map once, and remembers the first source used.
uint32_t lambda_fcd8abc5_op_call(BindContext* context, ScriptObject* object)
{
    const char* name = object->GetName();
    const char* suffix = name;
    const char* cursor = name;
    for (int c = *cursor++; c; c = *cursor++)
    {
        if (c == '_')
            suffix = cursor;
    }

    ObjectHandle* handle = context->manager->GetHandle();
    if (!handle)
        return 1;
    _InterlockedIncrement(&handle->refCount);

    if (suffix && *suffix)
    {
        char path[0x104] = "\0";
        strcpy_s(path, 0x104, DAT_142d1cbbc);
        strcat_s(path, 0x104, suffix);

        uint8_t variant = 0;
        BindSource* source = *context->source;
        if (source && source->variant)
        {
            char number[0x104];
            variant = source->variant;
            BSsprintf(number, 0x104, DAT_142c572f4, source->variant);
            strcat_s(path, 0x104, number);
        }

        if (RobotModMenu_ShouldShowModSlot(context->manager, object, variant))
        {
            void* fixedName;
            BoundObject* bound = handle->FindBound(BSFixedString_ctor(&fixedName, path));
            BoundObject* boundKey = bound;
            BSFixedString_dtor(&fixedName);

            BoundEntryArray* list = &context->manager->boundList;
            uint32_t found = 0xFFFFFFFF;
            for (uint32_t i = 0; i < list->base.size; ++i)
            {
                if (found != 0xFFFFFFFF)
                    break;
                BoundEntry* entries = static_cast<BoundEntry*>(list->allocator.data);
                if (entries[i].bound == bound && entries[i].object == object)
                    found = i;
            }

            if (found == 0xFFFFFFFF)
            {
                if (bound)
                {
                    AddEntry(&context->manager->boundList, bound, object);
                    BoundMap* map = &context->manager->boundMap;
                    BindSource** sourceRef = context->source;
                    uint32_t hashValue;
                    BSCRC32_GenerateCRC(&hashValue, bound, 0);
                    uint32_t hash = hashValue;
                    uint8_t slot;
                    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, &boundKey, sourceRef, &slot))
                        BSTScatterTableBase_Rehash(map);
                    if (!BuildABot_pCurrentModNode)
                        BuildABot_pCurrentModNode = *context->source;
                }
                else
                {
                    void* memory = NiAVObject_op_new(0x140);
                    BoundObject* created = memory ? NiNode_ctor(memory, 0) : 0;
                    void* registry = TaskQueueInterface_pInstance;
                    TaskQueueInterface_QueueNodeAttach(registry, created, handle->GetOwner(), true, false);
                    void* createdName;
                    NiObjectNET_SetName(created, BSFixedString_ctor(&createdName, path));
                    BSFixedString_dtor(&createdName);
                    AddEntry(&context->manager->boundList, created, object);
                    BoundMap* map = &context->manager->boundMap;
                    BindSource** sourceRef = context->source;
                    BoundObject* key = created;
                    uint32_t hashValue;
                    BSCRC32_GenerateCRC(&hashValue, key, 0);
                    uint32_t hash = hashValue;
                    uint8_t slot;
                    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, &key, sourceRef, &slot))
                        BSTScatterTableBase_Rehash(map);
                    if (!BuildABot_pCurrentModNode)
                        BuildABot_pCurrentModNode = *context->source;
                }
            }
        }
    }

    if (!_InterlockedDecrement(&handle->refCount))
        handle->DeleteThis();
    return 1;
}
}   // namespace f4m_140baf0e0

// @f4 0x140baf500
// <lambda_6230ca1aedcd4913f47982be3879aa07>::operator()   robotmodmenu.cpp:822
namespace f4m_140baf510 {
namespace BuildABot { class ModTreeNode; }

struct FilterClosure;
struct ModArena;

// The arena's storage allocator base has a non-trivial constructor.
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    void* arenaStorage;
};
struct BSTObjectArenaScrapAlloc {};

template <class T, class A, unsigned N>
struct BSTObjectArena : BSTObjectArenaScrapAllocBase {
    T* firstBlock;
    T** tailLink;
    T* freeBlock;
    T* currentBlock;
    T* writeCursor;
    T* beginPtr;
    uint32_t count;
    BSTObjectArena() : firstBlock(nullptr), tailLink(&firstBlock), freeBlock(nullptr),
                       currentBlock(nullptr), writeCursor(nullptr), beginPtr(nullptr), count(0) {}
    ~BSTObjectArena();
};

typedef BSTObjectArena<BuildABot::ModTreeNode*, BSTObjectArenaScrapAlloc, 32> ModArenaT;

struct Outer {
    BuildABot::ModTreeNode** modNodeA;
    FilterClosure* filter;
};

struct ForEachModSlotLambda {
    void** pkeyword;
    ModArenaT* arena;
};

extern void* BuildABot_pModRootNode;
extern "C" void BuildABot_ForEachModSlot(void* aOwner, ForEachModSlotLambda* aCallback);
extern "C" void lambda_fcd8abc5_op_call(FilterClosure* aFilter, void* apForm);

int lambda_6230ca1a_op_call(Outer* aThis, void* apForm)
{
    void* pkeyword = apForm;
    *aThis->modNodeA = nullptr;

    ModArenaT arena;
    ForEachModSlotLambda forEachModSlot;
    forEachModSlot.pkeyword = &pkeyword;
    forEachModSlot.arena = &arena;
    BuildABot_ForEachModSlot(BuildABot_pModRootNode, &forEachModSlot);

    BuildABot::ModTreeNode** modNodeA = aThis->modNodeA;
    FilterClosure* filter = aThis->filter;
    BuildABot::ModTreeNode** it = arena.beginPtr;
    char* block = reinterpret_cast<char*>(arena.firstBlock);
    char* blockEnd = block + 0x100;
    uint32_t remaining = arena.count;
    while (remaining) {
        BuildABot::ModTreeNode* node = *it;
        --remaining;
        *modNodeA = node;
        lambda_fcd8abc5_op_call(filter, pkeyword);
        ++it;
        if (reinterpret_cast<char*>(it) >= blockEnd) {
            block = *reinterpret_cast<char**>(block + 0x100);
            if (block) {
                it = reinterpret_cast<BuildABot::ModTreeNode**>(block);
                blockEnd = block + 0x100;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140baf510

// @f4 0x140baf630
// <lambda_dc889d73199331cf1c19b72f8be3ce41>::operator()   robotmodmenu.cpp:829
namespace f4m_140baf640 {
struct Item_140baf640
{
    char pad00[0xc0];
    uint16_t id;                    // 0xc0
};

struct Obj_140baf640
{
    char pad00[0x20];
    Item_140baf640** data;          // 0x20
    uint32_t capacity;              // 0x28
    uint32_t pad2c;
    uint32_t size;                  // 0x30

    Item_140baf640** begin() { return size == 0 ? 0 : data; }
    Item_140baf640** end() { return size == 0 ? 0 : data + size; }
};

struct Segmented_140baf640;

struct Ctx_140baf640
{
    void** key;                     // 0x00
    Segmented_140baf640* array;     // 0x08
};

void* BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint32_t id);
int Find_f(Segmented_140baf640* array, Obj_140baf640** obj, Ctx_140baf640** ctx);
Obj_140baf640** BSTObjectArena_Reserve(Segmented_140baf640* array);

int lambda_dc889d73_op_call(Ctx_140baf640* ctx, Obj_140baf640* obj)
{
    Ctx_140baf640* scratch;
    void** key = ctx->key;
    Segmented_140baf640* array = ctx->array;
    Obj_140baf640* target = obj;
    Item_140baf640** it = target->begin();
    Item_140baf640** last = target->end();
    for (; it != last; ++it)
    {
        Item_140baf640* item = *it;
        if (item && BGSKeyword_GetTypedKeywordByIndex(2, item->id) == *key && Find_f(array, &obj, &scratch) == -1)
        {
            Obj_140baf640** slot = BSTObjectArena_Reserve(array);
            if (slot)
                *slot = target;
        }
    }
    return 1;
}
}   // namespace f4m_140baf640

// @f4 0x140baf700
// <lambda_8ec9fe3ae4c6d50dd6f87fedeaae46d8>::operator()   robotmodmenu.cpp:848
namespace f4m_140baf710 {
void lambda_fcd8abc5_op_call(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_8ec9fe3a_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<char**>(value1) = arg1;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value4 = *reinterpret_cast<char**>(value2);
    lambda_fcd8abc5_op_call(value3, value4);
    return 1;
}
}   // namespace f4m_140baf710

// @f4 0x140baf750
// <lambda_e93a25ee9bbb285e7280e632a3e96756>::operator()   robotmodmenu.cpp:831
namespace f4m_140baf760 {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(uint32_t a, uint32_t b);
extern "C" int Find_f(void* a, void* b, void** out);
extern "C" void* BSTObjectArena_Reserve(void* a);

struct Cls_140baf760 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" int lambda_e93a25ee_op_call(Cls_140baf760* self, Cls_140baf760* other)
{
    if (other != nullptr) {
        uint16_t v = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(other) + 0xc0);
        void* rax = BGSKeyword_GetTypedKeywordByIndex(2, v);
        void** rdx = *reinterpret_cast<void***>(self);
        if (rax == *rdx) {
            void* rdi = self->unk10;
            void* rbx = self->unk08;
            void* out;
            if (Find_f(rbx, rdi, &out) == -1) {
                void* rax2 = BSTObjectArena_Reserve(rbx);
                if (rax2 != nullptr) {
                    *reinterpret_cast<void**>(rax2) = *reinterpret_cast<void**>(rdi);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140baf760

// @f4 0x140bb0170
// <lambda_4b98dd3bcad6846856d46cea22ab982b>::operator()   robotmodmenu.cpp:1039
namespace f4m_140bb0180 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    struct ObjectInterface {
        bool SetMember(void* obj, const char* name, const Value& value, bool flag);
        bool PushBack(void* obj, const Value& value);
        void ObjectRelease(Value* value, void* p);
    };

    ObjectInterface* pInterface;  // +0x00
    unsigned int Flags;           // +0x08
    void* pObject;                // +0x10
    void* tail;                   // +0x18

    Value() : pInterface(0), Flags(0) {}
    Value(const char* text) : pInterface(0), Flags(6), pObject((void*)text) {}
};

} // namespace GFx
} // namespace Scaleform

class BGSKeyword {
    unsigned char pad[0x1a];
public:
    unsigned char formType;  // +0x1a
    const char* GetDisplayName() const;
};

struct GFxState {
    unsigned char pad[0x40];
    void* pfn;
};

extern "C" void GFx_Movie_CreateObject(void* self, void* value, void* a3, void* a4, int a5);

// The menu's keyword callback: captures the array to fill and the movie state.
struct RobotModFunctor {
    Scaleform::GFx::Value* pArray;   // +0x00
    void* pState;                    // +0x08

    int operator()(BGSKeyword* apObj);
};

// src: PC_PDB_2019 0x140bb0180
int RobotModFunctor::operator()(BGSKeyword* apObj)
{
    if (apObj->formType == 4 && (pArray->Flags & 0x8f) == 9)
    {
    Scaleform::GFx::Value tmpObj;
    GFx_Movie_CreateObject(((GFxState*)pState)->pfn, &tmpObj, 0, 0, 0);

    Scaleform::GFx::Value arg(apObj->GetDisplayName());
    tmpObj.pInterface->SetMember(tmpObj.pObject, "text", arg, (tmpObj.Flags & 0x8f) == 0xa);
    if (((uint8_t)(arg.Flags >> 6) & 1) != 0)
        ((Scaleform::GFx::Value::ObjectInterface*)arg.pInterface)->ObjectRelease(&arg, arg.pObject);

    pArray->pInterface->PushBack(pArray->pObject, tmpObj);
    if (((uint8_t)(tmpObj.Flags >> 6) & 1) != 0)
        ((Scaleform::GFx::Value::ObjectInterface*)tmpObj.pInterface)->ObjectRelease(&tmpObj, tmpObj.pObject);

    }
    return 1;
}
}   // namespace f4m_140bb0180

// @f4 0x140bb0290
// <lambda_fec4ffef71b98e33ccd78e1028b12d7c>::operator()   robotmodmenu.cpp:1142
namespace f4m_140bb02a0 {
uint8_t FavoritesManager_IsComponentFavorite(char*, char*);
void FavoritesManager_ToggleComponentFavorite(char*, char*);
extern char* DAT_145a5fc90;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_fec4ffef_op_call(char* arg0, char* arg1)
{
    char* value1 = DAT_145a5fc90;
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t result3 = FavoritesManager_IsComponentFavorite(value1, value2);
    if (result3 == 0) {
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = DAT_145a5fc90;
        FavoritesManager_ToggleComponentFavorite(value5, value4);
    }
    return 1;
}
}   // namespace f4m_140bb02a0

// @f4 0x140bb02d0
// <lambda_fec4ffef71b98e33ccd78e1028b12d7c>::<helper_func_cdecl>   robotmodmenu.cpp:1142
namespace f4m_140bb02e0 {
uint8_t FavoritesManager_IsComponentFavorite(char*, char*);
void FavoritesManager_ToggleComponentFavorite(char*, char*);
extern char* DAT_145a5fc90;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_fec4ffef(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = DAT_145a5fc90;
    uint8_t result3 = FavoritesManager_IsComponentFavorite(value2, value1);
    if (result3 == 0) {
        char* value4 = DAT_145a5fc90;
        FavoritesManager_ToggleComponentFavorite(value4, value1);
    }
    return 1;
}
}   // namespace f4m_140bb02e0

// @f4 0x140bb0330
// <lambda_573cf02cde18aa98612321a85a91f2f8>::operator()   robotmodmenu.cpp:1207
namespace f4m_140bb0340 {
char* BGSConstructibleObject_FindRecipe(char*);
void BSTArray_Add_3(char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_573cf02c_op_call(char* arg0, char* arg1, uint8_t arg2)
{
    char* result1 = BGSConstructibleObject_FindRecipe(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    BSTArray_Add_3(value2, result1, arg1, arg2);
    return 1;
}
}   // namespace f4m_140bb0340

// @f4 0x140bb0390
// <lambda_797c9c560e8d336b16d9ceb4d9b32e8e>::operator()   robotmodmenu.cpp:1227
namespace f4m_140bb03a0 {
void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_797c9c56_op_call(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = *reinterpret_cast<char**>(arg1);
    WorkbenchMenuBase_RemoveItemFromWorkshopContainers(value2, value3, value1);
    return 1;
}
}   // namespace f4m_140bb03a0

// @f4 0x140bb03d0
// <lambda_20e1d13fbf5f1570324d0c902e3e51f7>::operator()   robotmodmenu.cpp:1234
namespace f4m_140bb03e0 {
struct Target;
void WorkbenchMenuBase_QueueCraftingComponent(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_20e1d13f_op_call(Target** slot)
{
    WorkbenchMenuBase_QueueCraftingComponent(*slot);
    return 1;
}
}   // namespace f4m_140bb03e0

// @f4 0x140bb0410
// <lambda_ffce3b7b4b8639d53ede820ea6f38e1c>::operator()   robotmodmenu.cpp:1277
namespace f4m_140bb0420 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual unsigned char s69(__int64);
};

__int64 BGSKeyword_GetDisplayName(__int64);
void Value_ObjectInterface_ObjectRelease(__int64, __int64, __int64);
void Value_ObjectInterface_PushBack(__int64, __int64, __int64);
void Value_ObjectInterface_SetMember(__int64, __int64, __int64, __int64, unsigned char);
void GFx_Movie_CreateObject(__int64, __int64, int, int, int);

int lambda_ffce3b7b_op_call(__int64 a0, __int64 a1)
{
    struct { __int64 q[3]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    unsigned int v1012;
    unsigned int v1013;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    __int64 v1030;
    unsigned int v1031;
    __int64 v1032;
    __int64 v1033;
    unsigned char v1034;
    unsigned int v1048;
    unsigned int v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    __int64 v1066;
    __int64 v1071;
    __int64 v1080;
    unsigned int v1081;
    __int64 v1082;
    __int64 v1083;
    unsigned int v1084;
    __int64 v1085;
    __int64 v1086;
    unsigned char v1087;
    unsigned int v1101;
    unsigned int v1102;
    __int64 v1103;
    __int64 v1104;
    __int64 v1105;
    __int64 v1119;
    __int64 v1120;
    __int64 v1121;
    unsigned char v1126;
    unsigned char v1135;
    __int64 v1136;
    __int64 v1137;
    unsigned int v1138;
    unsigned int v1139;
    __int64 v1140;
    unsigned int v1141;
    __int64 v1142;
    __int64 v1143;
    unsigned int v1144;
    unsigned char v1145;
    unsigned int v1159;
    unsigned int v1160;
    __int64 v1161;
    __int64 v1162;
    __int64 v1163;
    __int64 v1177;
    __int64 v1178;
    __int64 v1179;
    __int64 v1180;
    unsigned int v1197;
    unsigned char t12;
    unsigned char t24;
    unsigned char t38;
    v1006 = (__int64)((__int64)(a0));
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1008 = (__int64)((__int64)(a1));
    v1009 = (__int64)(*(__int64*)((char*)(v1007) + 64));
    v1010 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    v1011 = (unsigned int)((unsigned int)0);
    v1012 = (unsigned int)((unsigned int)0);
    v1013 = (unsigned int)((unsigned int)0);
    GFx_Movie_CreateObject((__int64)(v1009), (__int64)(v1010), (int)((int)(v1013)), (int)((int)(v1012)), (int)((int)(v1011)));
    v1027 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1011);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)((int)2);
    *(unsigned char*)((char*)((__int64)&lframe) + 16) = (unsigned char)((unsigned char)1);
    v1028 = (unsigned int)(*(int*)((char*)(v1027) + 8));
    v1029 = (__int64)(*(__int64*)((char*)(v1027) + 16));
    v1030 = (__int64)(*(__int64*)((char*)(v1027)));
    v1031 = (unsigned int)(v1028 & (unsigned int)143);
    v1032 = (__int64)((__int64)&lframe);
    v1033 = (__int64)(const char*)"enabled";
    v1034 = (unsigned char)(v1031 == (unsigned int)10);
    Value_ObjectInterface_SetMember((__int64)(v1030), (__int64)(v1029), (__int64)(v1033), (__int64)(v1032), (unsigned char)(v1034));
    v1048 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
    v1049 = (unsigned int)(v1048 >> (unsigned char)6);
    t12 = (unsigned char)((unsigned char)(v1049) & (unsigned char)1);
    if (t12 != (unsigned char)0) {
        v1050 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
        v1051 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1052 = (__int64)((__int64)&lframe);
        Value_ObjectInterface_ObjectRelease((__int64)(v1051), (__int64)(v1052), (__int64)(v1050));
    }
    v1066 = (__int64)(v1008);
    v1071 = (__int64)BGSKeyword_GetDisplayName((__int64)(v1066));
    v1080 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1071);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)((int)6);
    v1081 = (unsigned int)(*(int*)((char*)(v1080) + 8));
    v1082 = (__int64)(*(__int64*)((char*)(v1080) + 16));
    v1083 = (__int64)(*(__int64*)((char*)(v1080)));
    v1084 = (unsigned int)(v1081 & (unsigned int)143);
    v1085 = (__int64)((__int64)&lframe);
    v1086 = (__int64)(const char*)"text";
    v1087 = (unsigned char)(v1084 == (unsigned int)10);
    Value_ObjectInterface_SetMember((__int64)(v1083), (__int64)(v1082), (__int64)(v1086), (__int64)(v1085), (unsigned char)(v1087));
    v1101 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
    v1102 = (unsigned int)(v1101 >> (unsigned char)6);
    t24 = (unsigned char)((unsigned char)(v1102) & (unsigned char)1);
    if (t24 != (unsigned char)0) {
        v1103 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
        v1104 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1105 = (__int64)((__int64)&lframe);
        Value_ObjectInterface_ObjectRelease((__int64)(v1104), (__int64)(v1105), (__int64)(v1103));
    }
    v1119 = (__int64)(*(__int64*)((char*)(v1006)));
    v1120 = (__int64)(v1008);
    v1121 = (__int64)(*(__int64*)((char*)(v1119)));
    v1126 = (unsigned char)((vc0*)(v1119))->s69((__int64)(v1120));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1011);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)((int)3);
    v1135 = (unsigned char)(-v1126);
    v1136 = (__int64)((__int64)&lframe);
    v1137 = (__int64)(const char*)"filterFlag";
    v1138 = (unsigned int)((v1126 != (unsigned char)0) ? (unsigned int)(-1) : (unsigned int)0);
    v1139 = (unsigned int)(v1138 + (unsigned int)2);
    *(int*)((char*)((__int64)&lframe) + 16) = (int)(v1139);
    v1140 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    v1141 = (unsigned int)(*(int*)((char*)(v1140) + 8));
    v1142 = (__int64)(*(__int64*)((char*)(v1140) + 16));
    v1143 = (__int64)(*(__int64*)((char*)(v1140)));
    v1144 = (unsigned int)(v1141 & (unsigned int)143);
    v1145 = (unsigned char)(v1144 == (unsigned int)10);
    Value_ObjectInterface_SetMember((__int64)(v1143), (__int64)(v1142), (__int64)(v1137), (__int64)(v1136), (unsigned char)(v1145));
    v1159 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
    v1160 = (unsigned int)(v1159 >> (unsigned char)6);
    t38 = (unsigned char)((unsigned char)(v1160) & (unsigned char)1);
    if (t38 != (unsigned char)0) {
        v1161 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
        v1162 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1163 = (__int64)((__int64)&lframe);
        Value_ObjectInterface_ObjectRelease((__int64)(v1162), (__int64)(v1163), (__int64)(v1161));
    }
    v1177 = (__int64)(*(__int64*)((char*)(v1006) + 16));
    v1178 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    v1179 = (__int64)(*(__int64*)((char*)(v1177) + 16));
    v1180 = (__int64)(*(__int64*)((char*)(v1177)));
    Value_ObjectInterface_PushBack((__int64)(v1180), (__int64)(v1179), (__int64)(v1178));
    v1197 = (unsigned int)((int)1);
    return (int)((int)(v1197));
}
}   // namespace f4m_140bb0420

// @f4 0x140bb0a50
// <lambda_8f600430611be165f8a94536a346c29c>::operator()   robotmodmenu.cpp:1420
namespace f4m_140bb0a60 {
class TESForm;
class TBO_InstanceData;
class Actor;
class BGSDamageType;

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT : int { ENTRY_POINT_DUMMY = 0x5d };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

class ActorValue {
public:
    char pad0[0xa8];
    void* damageType;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

namespace InventoryUserUIUtils {
    unsigned int GetDamageTypePosition(BGSDamageType const*);
}

struct RefCounted {
    virtual void Release(int flags) = 0;
    long refCount;
};

struct Entry {
    unsigned int id;
    float value;
};

struct Group {
    char pad0[8];
    Entry* entries;
    char pad1[8];
    unsigned int count;
};

struct Source {
    void* unk00;
    float* unk08;
    float* unk10;
    Group* groups;
    unsigned int* countPtr;
};

struct Target {
    char pad0[0x20];
    void* damageType;
};

struct State {
    char pad0[8];
    RefCounted* ref;
};

extern "C" {
    extern void* pPlayer;
    extern float DAT_142c48d60;
}

// src: PC_PDB_2019 0x140bb0a60
int lambda_8f600430_op_call(Source* source, Target* target, int amount)
{
    State state;
    ((BGSObjectInstance*)&state)->BGSObjectInstance::BGSObjectInstance((TESForm*)target, 0);

    float factor = DAT_142c48d60;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_DUMMY,
                                    (Actor*)pPlayer, source->unk00,
                                    &state, 0ULL, &factor);

    float value = (float)amount * (*source->unk08) * factor;
    void* compared = target->damageType;
    void* singletonField = ((ActorValue*)&BSTSingletonImplicit<ActorValue>::QInstance())->damageType;
    if (compared == singletonField)
        value += *source->unk10;

    unsigned int damagePos = InventoryUserUIUtils::GetDamageTypePosition((BGSDamageType const*)target);
    Group* groups = source->groups;
    unsigned int groupIndex = *source->countPtr;
    const unsigned int& entryCount = groups[groupIndex].count;
    unsigned int found = 0xffffffff;
    if (entryCount)
    {
        for (unsigned int i = 0; i < entryCount; ++i)
        {
            if (found != 0xffffffff)
                break;
            if (damagePos == groups[groupIndex].entries[i].id)
                found = i;
        }
        if (found != 0xffffffff)
            groups[groupIndex].entries[found].value += value;
    }

    if (state.ref)
    {
        RefCounted* ref = state.ref;
        if (_InterlockedDecrement(&ref->refCount) == 0)
            ref->Release(1);
    }
    return 1;
}
}   // namespace f4m_140bb0a60

// @f4 0x140bb0cc0
// <lambda_d99ea26392cdd8d275163227a75891e5>::operator()   robotmodmenu.cpp:1444
namespace f4m_140bb0cd0 {
struct ItemOwner;

struct ItemForm {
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
    uint32_t flags;

    bool IsSkipped() const { return (flags >> 15) & 1; }

    ItemOwner* EffectSetting_GetResistanceVariable();
};

struct ItemEntry {
    float value;
    uint32_t unk04;
    void* unk08;
    ItemForm* form;

    float EffectItem_GetMagnitude();
};

void BGSEntryPoint_HandleEntryPoint(int entryPoint, void* perkOwner, ...);
uint32_t InventoryUserUIUtils_GetDamageTypePosition(ItemOwner* owner);

extern void* pPlayer;

struct ValuePair {
    uint32_t key;
    float value;
};

struct ValuePairArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct ValueGroup {
    void* unk00;
    ValuePairArray pairs;
};

struct SumValuesFunctor {
    void* unk00;
    void* unk08;
    ValueGroup* groups;
    uint32_t* groupIndex;

    int lambda_d99ea263_op_call(ItemEntry& entry);
};

int SumValuesFunctor::lambda_d99ea263_op_call(ItemEntry& entry)
{
    ItemForm* form = entry.form;
    if (form && !form->IsSkipped()) {
        ItemOwner* owner = form->EffectSetting_GetResistanceVariable();
        float value = entry.EffectItem_GetMagnitude();
        BGSEntryPoint_HandleEntryPoint(0x1d, pPlayer, unk00, unk08, &value);
        if (owner && value > 0.0f) {
            uint32_t key = InventoryUserUIUtils_GetDamageTypePosition(owner);
            ValuePairArray& pairs = groups[*groupIndex].pairs;
            uint32_t index = 0xFFFFFFFF;
            for (uint32_t i = 0; i < pairs.size && index == 0xFFFFFFFF; ++i) {
                if (key == static_cast<ValuePair*>(pairs.data)[i].key)
                    index = i;
            }
            if (index != 0xFFFFFFFF)
                static_cast<ValuePair*>(pairs.data)[index].value += value;
        }
    }
    return 1;
}
}   // namespace f4m_140bb0cd0

// @f4 0x140bb0de0
// <lambda_d1db0db0ab27c25c4596fcb4483affec>::operator()   robotmodmenu.cpp:1620
namespace f4m_140bb0df0 {
extern "C" void* BGSConstructibleObject_FindRecipe(void* self);
extern "C" void BSTArray_Add_3(void* self, void* a, void* b, uint8_t c);

extern "C" int lambda_d1db0db0_op_call(void** self, void* arg, uint8_t flag)
{
    void* result = BGSConstructibleObject_FindRecipe(arg);
    BSTArray_Add_3(*self, result, arg, flag);
    return 1;
}
}   // namespace f4m_140bb0df0

// @f4 0x140bb0e40
// <lambda_e45f1b26f0f2339dc3cc0dc346562a5b>::operator()   robotmodmenu.cpp:1638
namespace f4m_140bb0e50 {
// src: PC_PDB_2019 0x140bb0e50

class TESForm;

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1,
        kStop = 0
    };
}

typedef struct {
    TESForm* first;
    uint32_t second;
} Tuple_Form_Uint;

typedef struct : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline uint32_t Add(TESForm* aP0, uint32_t aP1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(Tuple_Form_Uint));
        if (index != -1) {
            Tuple_Form_Uint* item = (Tuple_Form_Uint*)data + index;
            if (item) {
                item->first = aP0;
                item->second = aP1;
            }
        }
        return index;
    }
} Array_Form_Uint;

typedef struct {
    Array_Form_Uint& array;

    BSContainer::ForEachResult operator()(TESForm* apForm, uint32_t auiCount) const;
} Lambda_140bb0e50;

BSContainer::ForEachResult Lambda_140bb0e50::operator()(TESForm* apForm, uint32_t auiCount) const
{
    array.Add(apForm, auiCount);
    return BSContainer::kContinue;
}
}   // namespace f4m_140bb0e50

// @f4 0x140bb1020
// <lambda_7d21b1b7b4aa78baa5523a1caa97fa19>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bb1030 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_7d21b1b7_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140bb1030

// @f4 0x140bb10a0
// <lambda_3c462fb524fda712bb493991af099bfd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bb10b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3c462fb5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb10b0

// @f4 0x140bb1120
// <lambda_d9ecb120add360387e9617c3688ad757>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bb1130 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d9ecb120_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb1130

// @f4 0x140bb11a0
// <lambda_bc70477337a569e64573c4ff4ccf6115>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bb11b0 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bc704773_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb11b0

// @f4 0x140bb1220
// <lambda_719a34a92ac3205e44111441e9b4a9b1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bb1230 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_719a34a9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb1230

// @f4 0x140bb12b0
// <lambda_0ad667b0f0bef9b957628a369ee97f74>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bb12c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0ad667b0_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bb12c0

// @f4 0x140bb1300
// <lambda_0ad667b0f0bef9b957628a369ee97f74>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bb1310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0ad667b0(ManagedObject* const& object)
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
}   // namespace f4m_140bb1310

// @f4 0x140bb1360
// <lambda_739b04923250da55d50f07c852758821>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bb1370 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bb1370 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bb1370 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bb1370* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140bb1370* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_739b0492_op_call(void* context, Entry140bb1370** item)
{
    EntryManager140bb1370* manager = DAT_1458cd0a0;
    Entry140bb1370* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bb1370

// @f4 0x140bb13b0
// <lambda_739b04923250da55d50f07c852758821>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bb13c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_739b0492(ManagedObject* const& object)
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
}   // namespace f4m_140bb13c0

// @f4 0x140bb1410
// <lambda_6352efa189c0bd29990a5a525b5b4e85>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bb1420 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_6352efa1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140bb1420

// @f4 0x140bb1430
// <lambda_6352efa189c0bd29990a5a525b5b4e85>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bb1440 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_6352efa1(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140bb1440

// @f4 0x140bb1460
// <lambda_d9761a6897dc4b9258b1a07fda16d5f5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bb1470 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_d9761a68_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140bb1470

// @f4 0x140bb1480
// <lambda_d9761a6897dc4b9258b1a07fda16d5f5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bb1490 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_d9761a68(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140bb1490

// @f4 0x140bb14d0
// <lambda_b34ab00bf98f47121865231951300f66>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bb14e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_b34ab00b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bb14e0

// @f4 0x140bb14f0
// <lambda_b34ab00bf98f47121865231951300f66>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bb1500 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_b34ab00b(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bb1500

// @f4 0x140bb1560
// <lambda_cbb9c49bebaa3bee62689772f58a0930>::operator()   aiprocess.h:1441
namespace f4m_140bb1570 {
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
int lambda_cbb9c49b_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140bb1570

// @f4 0x140bb15a0
// <lambda_7cbc54c503c1914efb5b3edd9f52d1dc>::operator()   aiprocess.h:1453
namespace f4m_140bb15b0 {
void BSTArray_Add_2(void* apArg1);

int lambda_7cbc54c5_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140bb15b0

// @f4 0x140bb15e0
// <lambda_95a4d1688d52be4c6f94e82681050918>::operator()   buildabot.h:154
namespace f4m_140bb15f0 {
extern "C" uint32_t BuildABot_ForEachModSlot_2(void* self, void* param);

struct FUN_140bb15f0_Struct {
    uint32_t* unk00;
    void* unk08;
};

extern "C" uint32_t lambda_95a4d168_op_call(FUN_140bb15f0_Struct* self, void* param)
{
    if (param != nullptr) {
        uint32_t result = BuildABot_ForEachModSlot_2(param, self->unk08);
        *self->unk00 = result;
        return *self->unk00;
    }
    return *self->unk00;
}
}   // namespace f4m_140bb15f0

// @f4 0x140bb1630
// <lambda_9291efe49deecda77d81c0cf5c5e83cc>::operator()   buildabot.h:169
namespace f4m_140bb1640 {
// lambda_7a8aad27_op_call is the shared helper this method delegates to.
void lambda_7a8aad27_op_call(void* a1, void* a2);

// Stand-in for the object that owns this method; the first member is the
// delegate target passed to lambda_7a8aad27_op_call.
class StandIn140bb1640 {
public:
    int lambda_9291efe4_op_call(void* a2);

    void* target;
};

int StandIn140bb1640::lambda_9291efe4_op_call(void* a2) {
    if (a2) {
        lambda_7a8aad27_op_call(target, a2);
    }
    return 1;
}
}   // namespace f4m_140bb1640

// @f4 0x140bb16e0
// <lambda_39a87ef5b3b19099568197963b4732a4>::operator()   buildabot.h:169
namespace f4m_140bb16f0 {
extern "C" {
    void lambda_6541e57d_op_call(void* param_rcx);
}

int32_t lambda_39a87ef5_op_call(void* param_rcx, void* param_rdx)
{
    if (param_rdx != nullptr)
    {
        void* val = *(void**)param_rcx;
        lambda_6541e57d_op_call(val);
    }

    return 1;
}
}   // namespace f4m_140bb16f0

// @f4 0x140bb17a0
// <lambda_8eacac760edcc2b3746e8229b0b3a3e2>::operator()   buildabot.h:154
namespace f4m_140bb17b0 {
extern "C" uint32_t BuildABot_ForEachModSlot(void* self, void* param);

struct FUN_140bb15f0_Struct {
    uint32_t* unk00;
    void* unk08;
};

extern "C" uint32_t lambda_8eacac76_op_call(FUN_140bb15f0_Struct* self, void* param)
{
    if (param != nullptr) {
        uint32_t result = BuildABot_ForEachModSlot(param, self->unk08);
        *self->unk00 = result;
        return *self->unk00;
    }
    return *self->unk00;
}
}   // namespace f4m_140bb17b0

// @f4 0x140bb1860
// <lambda_8c5fcc8bb3c4d273a0b06b9d9cba3cf2>::operator()   bgsobjectinstanceextra.h:177
namespace f4m_140bb1870 {
struct Obj {
    uint8_t* flag;
    void** p08;
};

struct Arg2 {
    uint8_t unk00[0x10];
    uint32_t unk_bits : 7;
    uint32_t bit7 : 1;

    bool HasBit7() const { return bit7 != 0; }
};

struct Arg3 {
    uint8_t unk00[0x04];
    uint8_t b04;
    uint8_t unk05;
    uint8_t b06;
};

extern void* BGSConstructibleObject_FindRecipe(Arg2* a2);
extern void BSTArray_Add_3(void* p, void* r, Arg2* a2, uint8_t b04);

// src: reasoned from disassembly
int lambda_8c5fcc8b_op_call(Obj* obj, Arg2* a2, Arg3* a3) {
    if (a3->b06 == 0 && (*obj->flag == 0 || !a2->HasBit7())) {
        uint8_t b = a3->b04;
        void** p08 = obj->p08;
        void* r = BGSConstructibleObject_FindRecipe(a2);
        BSTArray_Add_3(*p08, r, a2, b);
    }
    return 1;
}
}   // namespace f4m_140bb1870

// @f4 0x140bb1950
// <lambda_19891e11582eee4fc1396873b445261c>::operator()   bgsobjectinstanceextra.h:177
namespace f4m_140bb1960 {
struct Obj {
    uint8_t* flag;
    void** p08;
};

struct Arg2 {
    uint8_t unk00[0x10];
    uint32_t unk_bits : 7;
    uint32_t bit7 : 1;

    bool HasBit7() const { return bit7 != 0; }
};

struct Arg3 {
    uint8_t unk00[0x04];
    uint8_t b04;
    uint8_t unk05;
    uint8_t b06;
};

extern void* BGSConstructibleObject_FindRecipe(Arg2* a2);
extern void BSTArray_Add_3(void* p, void* r, Arg2* a2, uint8_t b04);

// src: reasoned from disassembly
int lambda_19891e11_op_call(Obj* obj, Arg2* a2, Arg3* a3) {
    if (a3->b06 == 0 && (*obj->flag == 0 || !a2->HasBit7())) {
        uint8_t b = a3->b04;
        void** p08 = obj->p08;
        void* r = BGSConstructibleObject_FindRecipe(a2);
        BSTArray_Add_3(*p08, r, a2, b);
    }
    return 1;
}
}   // namespace f4m_140bb1960

// @f4 0x140bb1a40
// <lambda_9df4f32c58e69b1cd947e00b982ff515>::operator()   aiprocess.h:1441
namespace f4m_140bb1a50 {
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
int lambda_9df4f32c_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140bb1a50

// @f4 0x140bb1a90
// <lambda_42dfe06b0a2accb885c812e5845ebe13>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140bb1aa0 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_3e9a314c_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option, uint8_t);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_3e9a314c_op_call(target, form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_42dfe06b_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_42dfe06b_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140bb1aa0

// @f4 0x140bb1b20
// <lambda_3a1663c6beced2bd29384fbd59a37dd9>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140bb1b30 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int lambda_8c5fcc8b_op_call(void* object, void* found, uint32_t* source);

int lambda_3a1663c6_op_call(void** object, uint32_t* source)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*source);
    if (found != NULL)
        return lambda_8c5fcc8b_op_call(*object, found, source);
    return 1;
}
}   // namespace f4m_140bb1b30

// @f4 0x140bb1b80
// <lambda_c3fe7db897b725029e90022eed2ed7d6>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140bb1b90 {
void* BGSObjectInstanceExtra_GetModFromID(int id);
int lambda_19891e11_op_call(void* a, void* b, int* c);

int lambda_c3fe7db8_op_call(void** a, int* b) {
    void* p = BGSObjectInstanceExtra_GetModFromID(*b);
    if (p) {
        return lambda_19891e11_op_call(*a, p, b);
    }
    return 1;
}
}   // namespace f4m_140bb1b90

// @f4 0x140bb1bd0
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::Add<BGSConstructibleObject *,BGSMod::Attachment::Mod *,unsigned char,unsigned char>   bstarray.inl:665
namespace f4m_140bb1be0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor(void* pDst, void* pArg2, void* pArg3, uint8_t uArg4, uint8_t uArg5);

struct BSTArrayAllocatorFunctor_140bb1be0 {
    void* vftable;
    void* m_pArray;
};

struct Array_140bb1be0 {
    void* m_o0;
    uint32_t m_o8;
    uint8_t m_oC[0x4];
    uint8_t m_o10[0x8];
};

uint32_t BSTArray_Add_4(Array_140bb1be0* pThis, void* pArg2, void* pArg3, uint8_t uArg4, uint8_t uArg5) {
    BSTArrayAllocatorFunctor_140bb1be0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_pArray = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o8, 0x38);
    functor.vftable = &DAT_142c496c8;

    if (idx != 0xFFFFFFFFu) {
        void* pElem = reinterpret_cast<uint8_t*>(pThis->m_o0) + static_cast<size_t>(idx) * 0x38;
        if (pElem != nullptr) {
            WorkbenchMenuBase_ModChoiceData_ctor(pElem, pArg2, pArg3, uArg4, uArg5);
        }
    }

    return idx;
}
}   // namespace f4m_140bb1be0

// @f4 0x140bb1c70
// BSTArray<BSTTuple<TESObjectWEAP *,unsigned int>,BSTArrayHeapAllocator>::Add<TESObjectWEAP *,unsigned int>   bstarray.inl:641
namespace f4m_140bb1c80 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_5(ArrayWrapper* array, void* a, uint32_t b)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = a;
            entry->field_08 = b;
        }
    }
    return index;
}
}   // namespace f4m_140bb1c80

// @f4 0x140bb1d30
// BSTArray<BSTTuple<unsigned int,float>,BSScrapArrayAllocator>::ConstructItems<BSTTuple<unsigned int,float> const &>   bstarray.inl:1352
namespace f4m_140bb1d40 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<unsigned int, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x140bb1d40
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_140bb1d40

// @f4 0x140bb1eb0
// Find<BSTEventSink<ActorCPMEvent> *,ArrayEqualFunctor<BSTEventSink<ActorCPMEvent> *,BSTEventSink<ActorCPMEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ActorCPMEvent> *>   bstarrayalg.h:197
namespace f4m_140bb1ec0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140bb1ec0

// @f4 0x140bb1f00
// Find<BSTEventSink<ActorCPMEvent> *,BSTArrayHeapAllocator,BSTEventSink<ActorCPMEvent> *>   bstarrayalg.h:220
namespace f4m_140bb1f10 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_3(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140bb1f10

// @f4 0x140bb1f50
// Find<BuildABot::ModTreeNode *,ArrayEqualFunctor<BuildABot::ModTreeNode *,BuildABot::ModTreeNode *>,BSTObjectArenaScrapAlloc,BuildABot::ModTreeNode *,32>   bstarrayalg.h:226
namespace f4m_140bb1f60 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140bb1f60 {
    void* items[32];
    PointerBlock140bb1f60* next;
};

struct SegmentIterator140bb1f60 {
    void** current;
    PointerBlock140bb1f60* block;

    SegmentIterator140bb1f60(void** position, PointerBlock140bb1f60* owner) : current(position), block(owner) {}
    SegmentIterator140bb1f60(const SegmentIterator140bb1f60& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140bb1f60 {
    void* unk00;
    PointerBlock140bb1f60* readBlock;
    void* unk10;
    PointerBlock140bb1f60* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140bb1f60* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140bb1f60 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140bb1f60(Normalize(writeCursor), 0)
                                         : SegmentIterator140bb1f60(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_140bb1f60(SegmentedPointerArray140bb1f60* array, void* const* value)
{
    int index = 0;
    SegmentIterator140bb1f60 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140bb1f60* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_140bb1f60

// @f4 0x140bb20c0
// Find<WorkbenchMenuBase::ModChoiceData,<lambda_e510a0a6acea201b8f6ae5c7a5b325f2>,BSTArrayHeapAllocator,BSTTuple<BGSMod::Attachment::Mod *,unsigned char> >   bstarrayalg.h:197
namespace f4m_140bb20d0 {
struct Entry
{
    void* value;
    uint8_t unknown008[0x28];
    uint8_t key;
};

struct Collection
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Key
{
    void* value;
    uint8_t key;
};

int Find_4(Collection* object, Key* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value &&
            object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_140bb20d0

// @f4 0x140bb2120
// FindFirstGreaterEqualSorted<BSTTuple<unsigned int,float>,TupleUtils::FirstObjectSortingFunctor<unsigned int,float>,BSScrapArrayAllocator,BSTTuple<unsigned int,float> >   bstarrayalg.inl:262
namespace f4m_140bb2130 {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class ScrapHeap;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<uint32_t, float>, BSScrapArrayAllocator>
template <>
class BSTArray<BSTTuple<uint32_t, float>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<uint32_t, float>, TupleUtils::FirstObjectSortingFunctor<uint32_t, float>, BSScrapArrayAllocator, BSTTuple<uint32_t, float>>(BSTArray<BSTTuple<uint32_t, float>, BSScrapArrayAllocator>& array, BSTTuple<uint32_t, float>& key, TupleUtils::FirstObjectSortingFunctor<uint32_t, float>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<uint32_t, float>& item = static_cast<BSTTuple<uint32_t, float>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_140bb2130

// @f4 0x140bb21a0
// FindFirstGreaterEqualSorted<BSTTuple<unsigned int,float>,TupleUtils::FirstObjectSortingFunctor<unsigned int,float>,BSScrapArrayAllocator,BSTTuple<unsigned int,float> >   bstarrayalg.inl:210
namespace f4m_140bb21b0 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140bb21b0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


typedef BSTTuple<unsigned int, float> KeyAndValue;

template unsigned int FindFirstGreaterEqualSorted<KeyAndValue, TupleUtils::FirstObjectSortingFunctor<unsigned int, float>, BSScrapArrayAllocator, KeyAndValue>(
    const BSTArray<KeyAndValue, BSScrapArrayAllocator>&, const KeyAndValue&, const TupleUtils::FirstObjectSortingFunctor<unsigned int, float>&, bool&);
}   // namespace f4m_140bb21b0

// @f4 0x140bb2240
// FindFirstGreaterEqualSorted<BSTTuple<unsigned int,float>,TupleUtils::FirstObjectSortingFunctor<unsigned int,float>,BSTArrayHeapAllocator,BSTTuple<unsigned int,float> >   bstarrayalg.inl:262
namespace f4m_140bb2250 {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<uint32_t, float>, BSTArrayHeapAllocator>
template <>
class BSTArray<BSTTuple<uint32_t, float>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<uint32_t, float>, TupleUtils::FirstObjectSortingFunctor<uint32_t, float>, BSTArrayHeapAllocator, BSTTuple<uint32_t, float>>(BSTArray<BSTTuple<uint32_t, float>, BSTArrayHeapAllocator>& array, BSTTuple<uint32_t, float>& key, TupleUtils::FirstObjectSortingFunctor<uint32_t, float>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<uint32_t, float>& item = static_cast<BSTTuple<uint32_t, float>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_140bb2250

// @f4 0x140bb22c0
// FindFirstGreaterEqualSorted<BSTTuple<unsigned int,float>,TupleUtils::FirstObjectSortingFunctor<unsigned int,float>,BSTArrayHeapAllocator,BSTTuple<unsigned int,float> >   bstarrayalg.inl:210
namespace f4m_140bb22d0 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140bb22d0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


typedef BSTTuple<unsigned int, float> KeyAndValue;

template unsigned int FindFirstGreaterEqualSorted<KeyAndValue, TupleUtils::FirstObjectSortingFunctor<unsigned int, float>, BSTArrayHeapAllocator, KeyAndValue>(
    const BSTArray<KeyAndValue, BSTArrayHeapAllocator>&, const KeyAndValue&, const TupleUtils::FirstObjectSortingFunctor<unsigned int, float>&, bool&);
}   // namespace f4m_140bb22d0

// @f4 0x140bb2360
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_1b9e47868052b9c79feb97a6bc126f1e> >   bstarray.h:712
namespace f4m_140bb2370 {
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

uint32_t lambda_1b9e4786_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_1b9e4786_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bb2370

// @f4 0x140bb23d0
// BGSInventoryList::ForEach<<lambda_1b9e47868052b9c79feb97a6bc126f1e> >   bgsinventorylist.h:151
namespace f4m_140bb23e0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140bb23e0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140bb23e0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140bb23e0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140bb23e0 {
    explicit ReadLockGuard140bb23e0(ReadWriteLock140bb23e0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140bb23e0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140bb23e0* lock;
};

struct Collection140bb23e0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140bb23e0 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection140bb23e0::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140bb23e0 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_140bb23e0

// @f4 0x140bb2420
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::ForEach<<lambda_39a87ef5b3b19099568197963b4732a4> >   bstarray.h:712
namespace f4m_140bb2430 {
class FUN_1402d3310Target;

extern "C" void lambda_6541e57d_op_call(void* object, void* element);

class ObjectArray
{
public:
    uint32_t BSTArray_ForEach_2(ObjectArray* target);

    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ObjectArray::BSTArray_ForEach_2(ObjectArray* target)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            lambda_6541e57d_op_call(*(void**)target, item);
    }
    return 1;
}
}   // namespace f4m_140bb2430

// @f4 0x140bb2480
// BSTArray<NiPointer<TESObjectREFR>,BSScrapArrayAllocator>::ForEach<<lambda_5eb303462f2007a2af374d606f1108ad> >   bstarray.h:700
namespace f4m_140bb2490 {
struct VisitedItemb2490;

// The visitor call for one element; it returns 1 to go on.
int lambda_5eb30346_op_call(void* a_visitor, VisitedItemb2490** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArrayb2490
{
	void*               unk00;       // 00
	VisitedItemb2490**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItemb2490** begin() { return empty() ? 0 : m_data; }
	VisitedItemb2490** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_ForEach_3(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArrayb2490::BSTArray_ForEach_3(void* a_visitor)
{
	int result = 1;
	for (VisitedItemb2490*& item : *this) {
		result = lambda_5eb30346_op_call(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_140bb2490

// @f4 0x140bb24f0
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::ForEach<<lambda_699499244ecfb084a60abfa49fb3b0d2> >   bstarray.h:700
namespace f4m_140bb2500 {
struct Item;
struct Context;

uint32_t lambda_69949924_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_4(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_69949924_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140bb2500

// @f4 0x140bb2560
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::ForEach<<lambda_797c9c560e8d336b16d9ceb4d9b32e8e> >   bstarray.h:700
namespace f4m_140bb25f0 {
struct Entry
{
    uint64_t first;
    uint32_t second;
};

struct EntryArray
{
    uint8_t unknown000[0x8];
    Entry* begin;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(uint64_t owner, uint64_t value, uint32_t code);

uint32_t BSTArray_ForEach_5(const EntryArray* array, const uint64_t* owner)
{
    uint32_t count = array->count;
    Entry* last = 0;
    Entry* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Entry* entry = first; entry != last; ++entry)
        WorkbenchMenuBase_RemoveItemFromWorkshopContainers(*owner, entry->first, entry->second);
    return 1;
}
}   // namespace f4m_140bb25f0

// @f4 0x140bb25c0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::ForEach<<lambda_8dff298fc531d054618ee3e5022ff7d2> >   bstarray.h:712
namespace f4m_140bb2650 {
struct Item;
struct Context;

uint32_t lambda_8dff298f_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_6(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_8dff298f_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140bb2650

// @f4 0x140bb2630
// BSTArray<BuildABot::ModTreeNode *,BSTArrayHeapAllocator>::ForEach<<lambda_8eacac760edcc2b3746e8229b0b3a3e2> >   bstarray.h:712
namespace f4m_140bb26c0 {
struct Node {
    uint8_t x;
};

int BuildABot_ForEachModSlot(Node* node, void* arg);

struct Ctx {
    int* result;
    void* arg;
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Node** begin() const { return empty() ? 0 : static_cast<Node**>(data); }
    Node** end() const { return empty() ? 0 : static_cast<Node**>(data) + size; }
};

class Holder {
public:
    int Process(Ctx* ctx);

    NodeArray nodes;
};

int Holder::Process(Ctx* ctx)
{
    int result = 1;
    for (Node* node : nodes) {
        if (node) {
            int v = BuildABot_ForEachModSlot(node, ctx->arg);
            *ctx->result = v;
        }
        result = *ctx->result;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bb26c0

// @f4 0x140bb26b0
// BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>::ForEach<<lambda_8ec9fe3ae4c6d50dd6f87fedeaae46d8> >   bstobjectarena.h:401
namespace f4m_140bb2740 {
struct ChunkedQueue_140bb2740
{
    uint64_t unk00;
    uint8_t* chunk;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** cursor;
    uint32_t remaining;
};

struct Context_140bb2740
{
    void** unk00;
    void* unk08;
    void** unk10;
};

void lambda_fcd8abc5_op_call(void* a, void* b);

int BSTObjectArena_ForEach(ChunkedQueue_140bb2740* queue, Context_140bb2740* context)
{
    uint8_t* chunk = queue->chunk;
    void** cursor = queue->cursor;
    uint32_t remaining = queue->remaining;
    uint8_t* chunkEnd = chunk + 0x100;

    while (remaining != 0)
    {
        --remaining;
        *context->unk00 = *cursor;
        lambda_fcd8abc5_op_call(context->unk08, *context->unk10);
        ++cursor;
        if ((uint8_t*)cursor >= chunkEnd)
        {
            chunk = *(uint8_t**)(chunk + 0x100);
            if (chunk != 0)
            {
                cursor = (void**)chunk;
                chunkEnd = chunk + 0x100;
            }
        }
    }

    return 1;
}
}   // namespace f4m_140bb2740

// @f4 0x140bb2750
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_8feaaf77985e2cd541eb3e6d53ccaea0> >   bstarray.h:712
namespace f4m_140bb27e0 {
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

uint32_t lambda_8feaaf77_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_7(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_8feaaf77_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bb27e0

// @f4 0x140bb27c0
// BGSInventoryList::ForEach<<lambda_8feaaf77985e2cd541eb3e6d53ccaea0> >   bgsinventorylist.h:151
namespace f4m_140bb2850 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140bb2850 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140bb2850* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140bb2850* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140bb2850 {
    explicit ReadLockGuard140bb2850(ReadWriteLock140bb2850* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140bb2850() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140bb2850* lock;
};

struct Collection140bb2850 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140bb2850 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_7(void* items, void* argument) throw();

// Run BSTArray_ForEach_7 on the items under the read lock.
void Collection140bb2850::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard140bb2850 guard(&lock);
    BSTArray_ForEach_7(items, argument);
}
}   // namespace f4m_140bb2850

// @f4 0x140bb2810
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::ForEach<<lambda_9291efe49deecda77d81c0cf5c5e83cc> >   bstarray.h:712
namespace f4m_140bb28a0 {
class FUN_1402d3310Target;

extern "C" void lambda_7a8aad27_op_call(void* object, void* element);

class ObjectArray
{
public:
    uint32_t BSTArray_ForEach_8(ObjectArray* target);

    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ObjectArray::BSTArray_ForEach_8(ObjectArray* target)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            lambda_7a8aad27_op_call(*(void**)target, item);
    }
    return 1;
}
}   // namespace f4m_140bb28a0

// @f4 0x140bb2870
// BSTArray<BuildABot::ModTreeNode *,BSTArrayHeapAllocator>::ForEach<<lambda_95a4d1688d52be4c6f94e82681050918> >   bstarray.h:712
namespace f4m_140bb2900 {
struct Node {
    uint8_t data;
};

int BuildABot_ForEachModSlot_2(Node* node, void* arg);

struct Ctx {
    int* result;
    void* arg;
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Node** begin() const { return empty() ? 0 : static_cast<Node**>(data); }
    Node** end() const { return empty() ? 0 : static_cast<Node**>(data) + size; }
};

class Holder {
public:
    int Run(Ctx* ctx);

    NodeArray nodes;
};

int Holder::Run(Ctx* ctx)
{
    int r = 1;
    for (Node* node : nodes) {
        if (node) {
            int v = BuildABot_ForEachModSlot_2(node, ctx->arg);
            *ctx->result = v;
        }
        r = *ctx->result;
        if (r != 1)
            break;
    }
    return r;
}
}   // namespace f4m_140bb2900

// @f4 0x140bb28f0
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::ForEach<<lambda_b2d2a9ef145b8184edd40f24618b1cf9> >   bstarray.h:700
namespace f4m_140bb2980 {
struct Entry_140bb2980
{
    Entry_140bb2980(const Entry_140bb2980& other) throw() : first(other.first), second(other.second) {}
    void* first;
    void* second;
};

int lambda_b2d2a9ef_op_call(void* visitor, Entry_140bb2980 entry);

struct EntryList_140bb2980
{
    Entry_140bb2980* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_140bb2980* begin() { return size == 0 ? 0 : data; }
    Entry_140bb2980* end() { return size == 0 ? 0 : data + size; }
};

// Visits every entry; stops at the first result other than 1 and returns it.
int BSTArray_ForEach_9(EntryList_140bb2980* list, void* visitor)
{
    Entry_140bb2980* it = list->begin();
    Entry_140bb2980* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = lambda_b2d2a9ef_op_call(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bb2980

// @f4 0x140bb2980
// BSTArray<EffectItem *,BSTArrayHeapAllocator>::ForEach<<lambda_d99ea26392cdd8d275163227a75891e5> >   bstarray.h:712
namespace f4m_140bb2a10 {
struct InventoryEntry;
struct InventoryVisitor;

int32_t lambda_d99ea263_op_call(InventoryVisitor* visitor, InventoryEntry* entry);

struct InventoryEntries
{
    InventoryEntry** entries;
    void* allocator;
    uint32_t count;

    InventoryEntry** GetIterator(uint32_t index) const
    {
        InventoryEntry** position = 0;
        if (count)
            position = entries + index;
        return position;
    }
};

int32_t BSTArray_ForEach_10(const InventoryEntries* inventory, InventoryVisitor* visitor)
{
    InventoryEntry** current = inventory->GetIterator(0);
    InventoryEntry** end = inventory->GetIterator(inventory->count);

    int32_t result = 1;
    for (; current != end; ++current)
    {
        result = lambda_d99ea263_op_call(visitor, *current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bb2a10

// @f4 0x140bb29f0
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::ForEach<<lambda_e93a25ee9bbb285e7280e632a3e96756> >   bstarray.h:712
namespace f4m_140bb2a80 {
struct Mod;
struct Keyword;
struct Functor;
struct SegmentedArray;
struct Arena;
struct Node;

struct Mod
{
    void* keyword;
};

struct Keyword
{
    uint8_t pad0[0xc0];
    uint16_t index;
};

struct SegmentedArray
{
    void* first;
};

struct Arena
{
    void* data;
};

struct Functor
{
    Keyword** match;
    Arena* arena;
    SegmentedArray* list;
};

struct Node
{
    void* value;
};

extern "C" void* BGSKeyword_GetTypedKeywordByIndex(int a, unsigned short b);
extern "C" int Find_f(Arena* arena, SegmentedArray* list, void** result);
extern "C" Node* BSTObjectArena_Reserve(Arena* arena);

class ModArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    Mod** begin() const { return size == 0 ? 0 : (Mod**)data; }
    Mod** end() const { return size == 0 ? 0 : (Mod**)data + size; }
};

int BSTArray_ForEach_11(const ModArray* mods, const Functor* functor)
{
    for (Mod* mod : *mods)
    {
        Keyword* keyword = (Keyword*)mod;
        if (keyword == 0)
            continue;
        void* typed = BGSKeyword_GetTypedKeywordByIndex(2, keyword->index);
        if (typed != *functor->match)
            continue;
        SegmentedArray* list = functor->list;
        Arena* arena = functor->arena;
        void* found;
        if (Find_f(arena, list, &found) != -1)
            continue;
        Node* node = BSTObjectArena_Reserve(arena);
        if (node != 0)
            node->value = list->first;
    }
    return 1;
}
}   // namespace f4m_140bb2a80

// @f4 0x140bb2b20
// ActorValue::ForEachActorValue<<lambda_544ecaf4a0855ee206b769538a18a041> >   actorvalue.h:330
namespace f4m_140bb2b30 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo_140bb2c10
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray_140bb2c10
{
    ActorValueInfo_140bb2c10** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct ActorValue_140bb2c10
{
    char pad000[0x438];
    AVInfoArray_140bb2c10 avList;
};

struct ActorValueOwnerList_140bb2c10
{
    char pad000[0x998];
    AVInfoArray_140bb2c10 avList;
};

struct Lambda_140bb2c10;

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140bb2c10& BSTSingletonImplicit_QInstance();
// lambda operator()
int lambda_544ecaf4_op_call(const Lambda_140bb2c10* functor, ActorValueInfo_140bb2c10* info);
extern ActorValueOwnerList_140bb2c10* DAT_1458cf080;

void ActorValue_ForEachActorValue(const Lambda_140bb2c10& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray_140bb2c10& arr = BSTSingletonImplicit_QInstance().avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info)
            {
                if (!lambda_544ecaf4_op_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray_140bb2c10& arr = DAT_1458cf080->avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!lambda_544ecaf4_op_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_140bb2b30

// @f4 0x140bb2c00
// ActorValue::ForEachActorValue<<lambda_5d7d6ba5bac695c7619baac59cf89151> >   actorvalue.h:330
namespace f4m_140bb2c10 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo_140bb2c10
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray_140bb2c10
{
    ActorValueInfo_140bb2c10** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct ActorValue_140bb2c10
{
    char pad000[0x438];
    AVInfoArray_140bb2c10 avList;
};

struct ActorValueOwnerList_140bb2c10
{
    char pad000[0x998];
    AVInfoArray_140bb2c10 avList;
};

struct Lambda_140bb2c10;

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140bb2c10& BSTSingletonImplicit_QInstance();
// lambda operator()
int lambda_5d7d6ba5_op_call(const Lambda_140bb2c10* functor, ActorValueInfo_140bb2c10* info);
extern ActorValueOwnerList_140bb2c10* DAT_1458cf080;

void ActorValue_ForEachActorValue_2(const Lambda_140bb2c10& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray_140bb2c10& arr = BSTSingletonImplicit_QInstance().avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info)
            {
                if (!lambda_5d7d6ba5_op_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray_140bb2c10& arr = DAT_1458cf080->avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!lambda_5d7d6ba5_op_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_140bb2c10

// @f4 0x140bb2ce0
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_573cf02cde18aa98612321a85a91f2f8> >   bgsobjectinstanceextra.h:175
namespace f4m_140bb2cf0 {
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
}   // namespace f4m_140bb2cf0

// @f4 0x140bb2d10
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_d1db0db0ab27c25c4596fcb4483affec> >   bgsobjectinstanceextra.h:175
namespace f4m_140bb2d20 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_2(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_2(object, &holderPtr);
}
}   // namespace f4m_140bb2d20

// @f4 0x140bb2d40
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_3e9a314c65f14311d8b5aff24a03b027> >   bgsobjectinstanceextra.h:188
namespace f4m_140bb2d50 {
class BGSObjectInstanceExtra;

// The caller's lambda; only its address travels through the adapter and the callee invokes it.
class AttachmentIndexRankFunctor;

// Adapter the mod-index walk reports through: the ignore-collections flag and the caller's functor.
struct IndexRankAdapter
{
    bool* pbIgnoreCollections;
    AttachmentIndexRankFunctor* pFunctor;
};

// BGSObjectInstanceExtra::ForEachModIndexData  // src: PDB 1.10.155
void BGSObjectInstanceExtra_ForEachModIndexData_3(BGSObjectInstanceExtra* apThis, IndexRankAdapter*& arpAdapter);

// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<lambda>  // src: PDB 1.10.155
void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank(BGSObjectInstanceExtra* apThis, AttachmentIndexRankFunctor* apFunctor, bool abIgnoreCollections)
{
    IndexRankAdapter adapter;
    adapter.pbIgnoreCollections = &abIgnoreCollections;
    adapter.pFunctor = apFunctor;

    IndexRankAdapter* pAdapter = &adapter;
    BGSObjectInstanceExtra_ForEachModIndexData_3(apThis, pAdapter);
}
}   // namespace f4m_140bb2d50

// @f4 0x140bb2d70
// BuildABot::ForEachAvailableMod<<lambda_6541e57d37234db591577181e2208fd5> >   buildabot.h:167
namespace f4m_140bb2d80 {
struct ObjectArray
{
    uint8_t unknown000[0x20];
    void** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

extern "C" void lambda_6541e57d_op_call(void* object, void* item);

void BuildABot_ForEachAvailableMod(ObjectArray* array, void* object)
{
    if (array)
    {
        void** begin = array->count == 0 ? 0 : array->data;
        void** end = array->count == 0 ? 0 : array->data + array->count;
        for (void** item = begin; item != end; ++item)
        {
            if (*item)
                lambda_6541e57d_op_call(object, *item);
        }
    }
}
}   // namespace f4m_140bb2d80

// @f4 0x140bb2dd0
// BuildABot::ForEachAvailableMod<<lambda_7a8aad27c5324add36a5f55a1fb04244> >   buildabot.h:167
namespace f4m_140bb2de0 {
struct ObjectArray
{
    uint8_t unknown000[0x20];
    void** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

extern "C" void lambda_7a8aad27_op_call(void* object, void* item);

void BuildABot_ForEachAvailableMod_2(ObjectArray* array, void* object)
{
    if (array)
    {
        void** begin = array->count == 0 ? 0 : array->data;
        void** end = array->count == 0 ? 0 : array->data + array->count;
        for (void** item = begin; item != end; ++item)
        {
            if (*item)
                lambda_7a8aad27_op_call(object, *item);
        }
    }
}
}   // namespace f4m_140bb2de0

// @f4 0x140bb2e30
// TESContainer::ForEachContainerObject<<lambda_95d881d9c00397b7f39c9a12ec5b9a3f> >   tescontainer.h:183
namespace f4m_140bb2e40 {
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

uint32_t lambda_8feaaf77_op_call(void* owner, Target* target);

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
        result = lambda_8feaaf77_op_call(holder->owner, holder->target);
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
}   // namespace f4m_140bb2e40

// @f4 0x140bb2ec0
// TESContainer::ForEachContainerObject<<lambda_dc8f9f4fe427bcd7716c0fa9900bdf31> >   tescontainer.h:183
namespace f4m_140bb2ed0 {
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

uint32_t lambda_1b9e4786_op_call(void* owner, Target* target);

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
        result = lambda_1b9e4786_op_call(holder->owner, holder->target);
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
}   // namespace f4m_140bb2ed0

// @f4 0x140bb2f80
// TESEnchantableForm::ForEachEnchantingOnForm<<lambda_8dff298fc531d054618ee3e5022ff7d2> >   tesenchantableform.h:84
namespace f4m_140bb2f90 {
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
void BSTArray_ForEach_6(void* target, Output* output);
void lambda_8dff298f_op_call(Output* output, void* value);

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
                BSTArray_ForEach_6(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = ExtraDataList_GetEnchantment(owner);
        }
        lambda_8dff298f_op_call(output, value);
    }
}
}   // namespace f4m_140bb2f90

// @f4 0x140bb3030
// BGSInventoryItem::ForEachExtraList<<lambda_24e6f4dccaaf58610e280f0d2fa93133> >   bgsinventoryitem.h:283
namespace f4m_140bb3040 {
unsigned int ExtraDataList_GetModRank(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Nodeb3040
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Nodeb3040* m_next;  // 10
	void*      m_data;  // 18
};

// A list whose first node is at +8.
struct Listb3040
{
	void*      unk00;   // 00
	Nodeb3040* m_head;  // 08

	int BGSInventoryItem_ForEachExtraList(unsigned int** a_out);
};

// Stores ExtraDataList_GetModRank of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int Listb3040::BGSInventoryItem_ForEachExtraList(unsigned int** a_out)
{
	int result = 1;
	Nodeb3040* node = m_head;
	while (result == 1 && node) {
		**a_out = ExtraDataList_GetModRank(node->m_data);
		node = node->m_next;
		result = **a_out <= 0;
	}
	return result;
}
}   // namespace f4m_140bb3040

// @f4 0x140bb30f0
// TESDataHandler::ForEachFormOfType<<lambda_9b253986e3b79d7f91fe5460088f243d> >   tesdatahandler.h:413
namespace f4m_140bb3100 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_9b253986_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_9b253986_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140bb3100

// @f4 0x140bb3160
// TESDataHandler::ForEachFormOfType<<lambda_b556681eef5d345d3022c51b1c079acd> >   tesdatahandler.h:413
namespace f4m_140bb3170 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int lambda_544ecaf4_op_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_2(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_544ecaf4_op_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140bb3170

// @f4 0x140bb31f0
// TESDataHandler::ForEachFormOfType<<lambda_c1e4ca27d5152c1e28d8761040ead055> >   tesdatahandler.h:384
namespace f4m_140bb3200 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_c1e4ca27_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_3(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_c1e4ca27_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140bb3200

// @f4 0x140bb3260
// TESDataHandler::ForEachFormOfType<<lambda_c283e4a1d661e5f1f1eac6ec4b9f15f1> >   tesdatahandler.h:413
namespace f4m_140bb3270 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int lambda_5d7d6ba5_op_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_4(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_5d7d6ba5_op_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140bb3270

// @f4 0x140bb32f0
// BGSListForm::ForEachInList<<lambda_6230ca1aedcd4913f47982be3879aa07> >   bgslistform.h:75
namespace f4m_140bb3300 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t lambda_6230ca1a_op_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm_ForEachInList(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!lambda_6230ca1a_op_call(visitor, *it)) {
            break;
        }
    }
}
}   // namespace f4m_140bb3300

// @f4 0x140bb3350
// BGSListForm::ForEachInList<<lambda_ffce3b7b4b8639d53ede820ea6f38e1c> >   bgslistform.h:75
namespace f4m_140bb3360 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t lambda_ffce3b7b_op_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm_ForEachInList_2(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!lambda_ffce3b7b_op_call(visitor, *it)) {
            break;
        }
    }
}
}   // namespace f4m_140bb3360

// @f4 0x140bb33b0
// TESObjectREFR::ForEachInventoryItem<<lambda_1b9e47868052b9c79feb97a6bc126f1e> >   tesobjectrefr.h:1031
namespace f4m_140bb33c0 {
// TESObjectREFR_ForEachInventoryItem: cleanup/dispatch helper for an owner object holding an optional subobject.
// src: reasoned name from the call graph (BSTArray-related destructor helpers).

extern "C" {
    void BSReadWriteLock_LockForRead(void* array);
    void BSTArray_ForEach(void* field, void* arg);
    void BSReadWriteLock_UnlockRead(void* array);
    void* TESObjectREFR_HasContainer();
    void* BGSInventoryItem_GetScratchItem();
    void TESContainer_ForEachContainerObject_2(void* allocator, void* pair);
}

struct SubObject {
    uint8_t pad58[0x58];
    uint8_t field58;
    uint8_t pad78[0x1f];
    uint8_t field78;
};

struct Owner {
    uint8_t padF8[0xf8];
    SubObject* sub;
};

struct ArgPair {
    void* first;
    void* second;
};

void TESObjectREFR_ForEachInventoryItem(Owner* self, void* arg, bool flag)
{
    SubObject* sub = self->sub;
    if (sub) {
        void* array = &sub->field78;
        BSReadWriteLock_LockForRead(array);
        BSTArray_ForEach(&sub->field58, arg);
        if (array) {
            BSReadWriteLock_UnlockRead(array);
        }
        return;
    }
    if (!flag) {
        void* allocator = TESObjectREFR_HasContainer();
        if (allocator) {
            ArgPair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arg;
            TESContainer_ForEachContainerObject_2(allocator, &pair);
        }
    }
}
}   // namespace f4m_140bb33c0

// @f4 0x140bb34d0
// BGSObjectInstanceExtra::ForEachMod<<lambda_19891e11582eee4fc1396873b445261c> >   bgsobjectinstanceextra.h:162
namespace f4m_140bb34e0 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_2(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_2(owner, &saved);
}
}   // namespace f4m_140bb34e0

// @f4 0x140bb34f0
// BGSObjectInstanceExtra::ForEachMod<<lambda_8c5fcc8bb3c4d273a0b06b9d9cba3cf2> >   bgsobjectinstanceextra.h:162
namespace f4m_140bb3500 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_2(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData(owner, &saved);
}
}   // namespace f4m_140bb3500

// @f4 0x140bb3510
// BGSObjectInstanceExtra::ForEachMod<<lambda_a3a3786293f379a771da22d17e26c49e> >   bgsobjectinstanceextra.h:162
namespace f4m_140bb3520 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_3(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_3(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_3(owner, &saved);
}
}   // namespace f4m_140bb3520

// @f4 0x140bb3530
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_3a1663c6beced2bd29384fbd59a37dd9> >   bgsobjectinstanceextra.h:144
namespace f4m_140bb3540 {
// addr: 0x140bb3540
// src: reasoned, PC_PDB_2019 0x140bb3540
// BGSObjectInstanceExtra::ForEachModIndexData with the robot mod menu functor

class TESForm_140bb3540 {};

// BGSMod::Attachment::Mod
class Mod_140bb3540 : public TESForm_140bb3540 {
public:
    unsigned char pad[0x10];
    unsigned int uiFlags; // +0x10
};

// BGSConstructibleObject
class BGSConstructibleObject_140bb3540 : public TESForm_140bb3540 {
public:
};

// WorkbenchMenuBase::ModChoiceData
struct ModChoiceData_140bb3540 {
    unsigned char data[8];
};

// BSTArray<WorkbenchMenuBase::ModChoiceData>
class ModChoiceArray_140bb3540;

struct ModIndexData_140bb3540 {
    unsigned int uiModID;    // +0
    unsigned char ucIndex;   // +4
    unsigned char ucUnk5;    // +5
    unsigned char bDisabled; // +6
    unsigned char ucUnk7;    // +7
};

// BSTDataBuffer
struct DataBuffer_140bb3540 {
    const unsigned char* pData; // +0
    unsigned int uiLength;      // +8
};

// lambda captures
struct MenuState_140bb3540 {
    const bool* pCheck;                  // +0
    ModChoiceArray_140bb3540** ppArray;  // +8
};

struct Functor_140bb3540 {
    const MenuState_140bb3540* pMenu; // +0
};

// BGSObjectInstanceExtra
class BGSObjectInstanceExtra_140bb3540 {
public:
    unsigned char pad[0x18];
    const DataBuffer_140bb3540* spValues; // +0x18
    unsigned short usItemIndex;           // +0x20

    void BGSObjectInstanceExtra_ForEachModIndexData(const Functor_140bb3540& arFunctor) const;
};

Mod_140bb3540* BGSObjectInstanceExtra_GetModFromID(unsigned int auiModID); // BGSObjectInstanceExtra::GetModFromID
BGSConstructibleObject_140bb3540* BGSConstructibleObject_FindRecipe(const TESForm_140bb3540* apForm); // BGSConstructibleObject::FindRecipe
unsigned int BSTArray_Add_3(ModChoiceArray_140bb3540* apArray, BGSConstructibleObject_140bb3540* apRecipe,
    Mod_140bb3540* apMod, unsigned char aucIndex); // BSTArray<WorkbenchMenuBase::ModChoiceData>::Add

void BGSObjectInstanceExtra_140bb3540::BGSObjectInstanceExtra_ForEachModIndexData(const Functor_140bb3540& arFunctor) const
{
    const DataBuffer_140bb3540* pBuffer = spValues;
    if (pBuffer) {
        const ModIndexData_140bb3540* pData = 0;
        unsigned int uiCount;
        if (pBuffer->pData) {
            const unsigned int* pHeader = (const unsigned int*)(pBuffer->pData + pBuffer->uiLength);
            if (pHeader) {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < 1; ++i) {
                    const unsigned char ucType = ((const unsigned char*)pHeader)[3];
                    if (ucType == 0) {
                        pData = (const ModIndexData_140bb3540*)(pBuffer->pData + uiOffset);
                        uiCount = (*pHeader >> 3) & 0x1fffff;
                        goto found;
                    }
                    if (ucType == 0xff)
                        break;
                    uiOffset += *pHeader & 0xffffff;
                    ++pHeader;
                }
            }
        }
        uiCount = 0;
    found:
        for (unsigned int i = 0; i < uiCount; ++i) {
            Mod_140bb3540* pMod = BGSObjectInstanceExtra_GetModFromID(pData[i].uiModID);
            if (pMod) {
                const MenuState_140bb3540* pState = arFunctor.pMenu;
                if (!pData[i].bDisabled && (!*pState->pCheck || !(bool)((pMod->uiFlags >> 7) & 1))) {
                    const unsigned char ucIndex = pData[i].ucIndex;
                    ModChoiceArray_140bb3540** ppArray = pState->ppArray;
                    BGSConstructibleObject_140bb3540* pRecipe = BGSConstructibleObject_FindRecipe(pMod);
                    BSTArray_Add_3(*ppArray, pRecipe, pMod, ucIndex);
                }
            }
        }
    }
}
}   // namespace f4m_140bb3540

// @f4 0x140bb3640
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_42dfe06b0a2accb885c812e5845ebe13> >   bgsobjectinstanceextra.h:144
namespace f4m_140bb3650 {
struct Record
{
    uint32_t id;
    uint8_t arg1;
    uint8_t arg2;
    uint8_t skip;
    uint8_t unk_07;
};

struct Header
{
    uint32_t word;
};

struct Settings
{
    uint8_t mode;
};

struct Handler
{
    Settings* settings;
    void* target;
};

struct Environment
{
    Handler* handler;
};

struct Item
{
    uint8_t unk_00[0x10];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 7) & 1) != 0; }
};

struct Stream
{
    uint8_t* data;
    uint32_t size;
};

struct Holder
{
    uint8_t unk_00[0x18];
    Stream* stream;
};

extern Item* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_3e9a314c_op_call(void* target, Item* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const Stream* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->data;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->size);
        if (header) {
            uint32_t offset = 0;
            for (uint32_t index = 0; index < 1; ++index) {
                uint8_t kind = reinterpret_cast<uint8_t*>(header)[3];
                if (kind == 0) {
                    records = reinterpret_cast<Record*>(data + offset);
                    count = (header->word >> 3) & 0x1fffff;
                    return;
                }
                if (kind == 0xff) {
                    break;
                }
                offset += header->word & 0xffffff;
                ++header;
            }
        }
    }
    records = 0;
    count = 0;
}

// Walks a packed table of records and applies each one to its item until one fails.
void BGSObjectInstanceExtra_ForEachModIndexData_3(Holder* holder, Environment* environment)
{
    Stream* stream = holder->stream;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t index = 0; index < count; ++index) {
        Item* item = BGSObjectInstanceExtra_GetModFromID(records[index].id);
        if (!item) {
            continue;
        }
        Handler* handler = environment->handler;
        if (records[index].skip != 0) {
            continue;
        }
        if (handler->settings->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!lambda_3e9a314c_op_call(handler->target, item, records[index].arg1, records[index].arg2)) {
            break;
        }
    }
}
}   // namespace f4m_140bb3650

// @f4 0x140bb3730
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_c3fe7db897b725029e90022eed2ed7d6> >   bgsobjectinstanceextra.h:144
namespace f4m_140bb3740 {
// addr: 0x140bb3740
// src: PC_PDB_2019 0x140bb3740
// src: reasoned BGSObjectInstanceExtra::ForEachModIndexData with the robot mod menu lambda

namespace BGSMod {
namespace Attachment {
class Mod_140bb3740
{
public:
    char m_pad00[0x10];
    unsigned int uiFormFlags;   // +0x10

    bool GetFormFlag(unsigned int auiBit) const
    {
        return ((uiFormFlags >> auiBit) & 1) != 0;
    }
};
}
}

class BGSConstructibleObject_140bb3740;

// One typed block of a data buffer: byte size and type id packed together.
struct BSDataBufferBlock_140bb3740
{
    unsigned int uiSize : 24;
    unsigned int uiType : 8;
};

struct ModIndexData_140bb3740
{
    unsigned int uiModID;        // +0x00
    unsigned char ucAttachIndex; // +0x04
    unsigned char ucRank;        // +0x05
    bool bDisabled;              // +0x06
};

template <unsigned int N>
class BSTDataBuffer_140bb3740
{
public:
    char* pData;            // +0x00
    unsigned int uiSize;    // +0x08

    template <class T>
    unsigned int GetData(unsigned int auiType, T*& arpData) const
    {
        arpData = 0;
        if (pData)
        {
            const BSDataBufferBlock_140bb3740* pBlock = (const BSDataBufferBlock_140bb3740*)(pData + uiSize);
            if (pBlock)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; ++i, ++pBlock)
                {
                    if (pBlock->uiType == auiType)
                    {
                        arpData = (T*)(pData + uiOffset);
                        return pBlock->uiSize / sizeof(T);
                    }
                    if (pBlock->uiType == 0xff)
                    {
                        break;
                    }
                    uiOffset += pBlock->uiSize;
                }
            }
        }
        return 0;
    }
};

class ModChoiceArray_140bb3740;

BGSMod::Attachment::Mod_140bb3740* BGSObjectInstanceExtra_GetModFromID(unsigned int auiModID);   // BGSObjectInstanceExtra::GetModFromID
BGSConstructibleObject_140bb3740* BGSConstructibleObject_FindRecipe(const BGSMod::Attachment::Mod_140bb3740* apForm);   // BGSConstructibleObject::FindRecipe
unsigned int BSTArray_Add_3(ModChoiceArray_140bb3740* apArray, BGSConstructibleObject_140bb3740* apRecipe,
    BGSMod::Attachment::Mod_140bb3740* apMod, unsigned char aucAttachIndex);   // BSTArray<WorkbenchMenuBase::ModChoiceData>::Add

struct ModChoiceArrayRef_140bb3740
{
    ModChoiceArray_140bb3740* pChoices;   // +0x00
};

// What the menu lambda captures by reference.
struct RobotModCaptures_140bb3740
{
    bool* pOnlyUnlocked;                     // +0x00
    ModChoiceArrayRef_140bb3740* pChoiceRef; // +0x08
};

struct RobotModLambda_140bb3740
{
    RobotModCaptures_140bb3740* pCaptures;   // +0x00

    void operator()(BGSMod::Attachment::Mod_140bb3740* apMod, const ModIndexData_140bb3740& arData) const
    {
        RobotModCaptures_140bb3740* pCapt = pCaptures;
        if (arData.bDisabled)
        {
            return;
        }
        if (*pCapt->pOnlyUnlocked && apMod->GetFormFlag(7))
        {
            return;
        }
        unsigned char ucAttachIndex = arData.ucAttachIndex;
        ModChoiceArrayRef_140bb3740* pRef = pCapt->pChoiceRef;
        BGSConstructibleObject_140bb3740* pRecipe = BGSConstructibleObject_FindRecipe(apMod);
        BSTArray_Add_3(pRef->pChoices, pRecipe, apMod, ucAttachIndex);
    }
};

class BGSObjectInstanceExtra_140bb3740
{
public:
    char m_pad00[0x18];
    const BSTDataBuffer_140bb3740<1>* pData;  // +0x18
    unsigned short usItemIndex;               // +0x20

    void BGSObjectInstanceExtra_ForEachModIndexData_2(const RobotModLambda_140bb3740& arFunctor) const;
};

void BGSObjectInstanceExtra_140bb3740::BGSObjectInstanceExtra_ForEachModIndexData_2(const RobotModLambda_140bb3740& arFunctor) const
{
    if (pData)
    {
        ModIndexData_140bb3740* pModData;
        unsigned int uiCount = pData->GetData(0, pModData);
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            const ModIndexData_140bb3740& rData = pModData[i];
            BGSMod::Attachment::Mod_140bb3740* pMod = BGSObjectInstanceExtra_GetModFromID(rData.uiModID);
            if (pMod)
            {
                arFunctor(pMod, rData);
            }
        }
    }
}
}   // namespace f4m_140bb3740

// @f4 0x140bb3840
// BuildABot::ForEachModSlot<<lambda_7eea1bc846f4533ea989cf1436c3bd7f> >   buildabot.h:147
namespace f4m_140bb3850 {
class BGSKeyword;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

// src: modding community
class BSFixedString {
    const char* data;
};

// src: PC_PDB_2019, dynamic array iterator
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item = nullptr) : item(item) {}

    T& operator*() const { return *item; }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    T* item;
};

// src: PC_PDB_2019 0x140bb3850
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }

    BSTArrayIterator<T> begin()
    {
        BSTArrayIterator<T> first;
        if (size) {
            first = BSTArrayIterator<T>(static_cast<T*>(this->data));
        }
        return first;
    }

    BSTArrayIterator<T> end()
    {
        BSTArrayIterator<T> last;
        if (size) {
            last = BSTArrayIterator<T>(static_cast<T*>(this->data) + size);
        }
        return last;
    }
};

namespace BSContainer {
// src: PC_PDB_2019 0x140bb3850
enum ForEachResult {
    kStop,
    kContinue
};
}

namespace BuildABot {
// src: PC_PDB_2019 0x140bb3850
class ModTreeNode {
public:
    BSFixedString Name;
    BSTArray<ModTreeNode*> ChildrenA;
    BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
    ModTreeNode* pParent;
    const BGSKeyword* pKeyword;
    unsigned int SelectedModIdx;
    unsigned char ucIndex;

    // src: reasoned name for a node with selectable mods
    unsigned int IsModSlot() const
    {
        return AvailableModA.GetSize() > 0u ? 1u : 0u;
    }

    bool MatchesSlot(const BGSKeyword* const& keyword, const unsigned char& index) const
    {
        return pKeyword == keyword && ucIndex == index;
    }
};

}

using BuildABot::ModTreeNode;

// src: PC_PDB_2019 0x140bb3850
class lambda_7eea1bc846f4533ea989cf1436c3bd7f {
public:
    const BGSKeyword*& keyword;
    const unsigned char& index;
    ModTreeNode*& foundSlot;

    BSContainer::ForEachResult operator()(BuildABot::ModTreeNode& node) const
    {
        if (node.MatchesSlot(keyword, index)) {
            foundSlot = &node;
        }
        return static_cast<BSContainer::ForEachResult>(foundSlot == nullptr);
    }
};

namespace BuildABot {
template <class Visitor>
BSContainer::ForEachResult ForEachModSlot(ModTreeNode* apModTreeNode, Visitor& arFunc);

// src: PC_PDB_2019 0x140bb3850
template <>
BSContainer::ForEachResult ForEachModSlot(ModTreeNode* apModTreeNode,
                                         lambda_7eea1bc846f4533ea989cf1436c3bd7f& arFunc)
{
    BSContainer::ForEachResult result =
        static_cast<BSContainer::ForEachResult>(apModTreeNode != nullptr);
    if (result == BSContainer::kContinue) {
        const unsigned int hasMods = apModTreeNode->IsModSlot();
        if (hasMods) {
            result = static_cast<BSContainer::ForEachResult>(arFunc(*apModTreeNode) && hasMods);
        }

        for (auto* child : apModTreeNode->ChildrenA) {
            if (child) {
                result = ForEachModSlot(child, arFunc);
            }
            if (result != BSContainer::kContinue) {
                break;
            }
        }
    }
    return result;
}
}
}   // namespace f4m_140bb3850

// @f4 0x140bb3910
// BuildABot::ForEachModSlot<<lambda_dc889d73199331cf1c19b72f8be3ce41> >   buildabot.h:147
namespace f4m_140bb3920 {
namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

class BSFixedString {
    const char* data;
};

namespace BGSMod { namespace Attachment { class Mod; } }

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : current(p) {}
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T& operator*() const { return *current; }
    T* current;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

namespace BuildABot {
    class ModTreeNode {
    public:
        BSFixedString Name;
        BSTArray<ModTreeNode*> ChildrenA;
        BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
    };
}

class lambda_dc889d73199331cf1c19b72f8be3ce41;
BSContainer::ForEachResult lambda_dc889d73_op_call(lambda_dc889d73199331cf1c19b72f8be3ce41&, BuildABot::ModTreeNode*);

namespace BuildABot {
    template<class Func>
    BSContainer::ForEachResult ForEachModSlot(ModTreeNode* apModTreeNode, Func& arFunc);

    // src: PC_PDB_2019 0x140bb3920
    template<>
    BSContainer::ForEachResult ForEachModSlot(ModTreeNode* apModTreeNode, lambda_dc889d73199331cf1c19b72f8be3ce41& arFunc)
    {
        using namespace BSContainer;
        ForEachResult result = apModTreeNode ? Continue : Stop;
        const int hasMods = result == Continue ? apModTreeNode->AvailableModA.size > 0 : 0;
        if (result == Continue) {
            if (hasMods)
                result = lambda_dc889d73_op_call(arFunc, apModTreeNode);
            for (auto child : apModTreeNode->ChildrenA) {
                if (child)
                    result = ForEachModSlot(child, arFunc);
                if (result != Continue)
                    break;
            }
        }
        return result;
    }
}
}   // namespace f4m_140bb3920

// @f4 0x140bb39c0
// BGSTypedFormValuePair::ForEachPair<<lambda_20e1d13fbf5f1570324d0c902e3e51f7> >   tesform.h:1571
namespace f4m_140bb39d0 {
struct Entry
{
    void* value;
    uint8_t unknown008[8];
};

struct EntryArray
{
    Entry* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Container
{
    void* object;
};

extern "C" void WorkbenchMenuBase_QueueCraftingComponent(void* object, void* value);

void BGSTypedFormValuePair_ForEachPair(Container* container, const EntryArray* entries)
{
    if (entries)
    {
        Entry* begin = entries->count == 0 ? 0 : entries->data;
        Entry* end = entries->count == 0 ? 0 : entries->data + entries->count;
        for (Entry* entry = begin; entry != end; ++entry)
            WorkbenchMenuBase_QueueCraftingComponent(container->object, entry->value);
    }
}
}   // namespace f4m_140bb39d0

// @f4 0x140bb3a20
// BGSTypedFormValuePair::ForEachPair<<lambda_4b98dd3bcad6846856d46cea22ab982b> >   tesform.h:1571
namespace f4m_140bb3a30 {
extern "C" int lambda_4b98dd3b_op_call(void* self, void* a, uint32_t b);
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
        if (!lambda_4b98dd3b_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140bb3a30

// @f4 0x140bb3a90
// BGSTypedFormValuePair::ForEachPair<<lambda_8f600430611be165f8a94536a346c29c> >   tesform.h:1571
namespace f4m_140bb3aa0 {
extern "C" int lambda_8f600430_op_call(void* self, void* a, uint32_t b);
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
        if (!lambda_8f600430_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140bb3aa0

// @f4 0x140bb3b00
// BGSTypedFormValuePair::ForEachPair<<lambda_e45f1b26f0f2339dc3cc0dc346562a5b> >   tesform.h:1571
namespace f4m_140bb3b10 {
// addr: 0x140bb3b10
// src: PC_PDB_2019 0x140bb3b10
// src: reasoned from disassembly

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_142c496c8[];

struct AllocatorFunctor_140bb3b10 {
    void* vtbl;
    void* allocator;
};

struct Pair_140bb3b10 {
    void* form;
    uint32_t value;
};

struct Array_140bb3b10 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct Lambda_140bb3b10 {
    Array_140bb3b10* result;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* base, AllocatorFunctor_140bb3b10& allocator, uint32_t capacity, uint32_t itemSize);

void BGSTypedFormValuePair_ForEachPair_4(Lambda_140bb3b10* arFunc, Array_140bb3b10* apPairs)
{
    if (!apPairs)
        return;
    Pair_140bb3b10* begin = 0;
    if (apPairs->size)
        begin = static_cast<Pair_140bb3b10*>(apPairs->data);
    Pair_140bb3b10* end = 0;
    if (apPairs->size)
        end = static_cast<Pair_140bb3b10*>(apPairs->data) + apPairs->size;
    Pair_140bb3b10* it = begin;
    for (; it != end; ++it) {
        Array_140bb3b10* out = arFunc->result;
        uint32_t value = it->value;
        void* form = it->form;
        uint32_t capacity = out->capacity;
        AllocatorFunctor_140bb3b10 functor;
        functor.vtbl = DAT_142c4a948;
        functor.allocator = out;
        uint32_t index = BSTArrayBase_AddUninitialized(&out->size, functor, capacity, 16);
        functor.vtbl = DAT_142c496c8;
        if (index != 0xffffffff) {
            Pair_140bb3b10* slot = static_cast<Pair_140bb3b10*>(out->data) + index;
            if (slot) {
                slot->form = form;
                slot->value = value;
            }
        }
    }
}
}   // namespace f4m_140bb3b10

// @f4 0x140bb3be0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:342
namespace f4m_140bb3bf0 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140bb3bf0

// @f4 0x140bb3c50
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:342
namespace f4m_140bb3c60 {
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
}   // namespace f4m_140bb3c60

// @f4 0x140bb3cc0
// IsInArray<BSTEventSink<ActorCPMEvent> *,ArrayEqualFunctor<BSTEventSink<ActorCPMEvent> *,BSTEventSink<ActorCPMEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ActorCPMEvent> *>   bstarrayalg.h:305
namespace f4m_140bb3cd0 {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorCPMEvent>*, BSTEventSink<ActorCPMEvent>*>: tells whether two items are the same.
struct BSTEventSinkActorCPMEventEqualFunctor {
    bool operator()(const BSTEventSinkActorCPMEvent* a, const BSTEventSinkActorCPMEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorCPMEventPtrArray& array, BSTEventSinkActorCPMEvent*& key, BSTEventSinkActorCPMEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorCPMEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140bb3cd0

// @f4 0x140bb3d20
// IsInArray<BSTEventSink<ActorCPMEvent> *,BSTArrayHeapAllocator,BSTEventSink<ActorCPMEvent> *>   bstarrayalg.h:310
namespace f4m_140bb3d30 {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorCPMEventPtrArray& array, BSTEventSinkActorCPMEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorCPMEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140bb3d30

// @f4 0x140bb3d80
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:962
namespace f4m_140bb3d90 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140bb3d90

// @f4 0x140bb3e40
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:962
namespace f4m_140bb3e50 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140bb3e50

// @f4 0x140bb3f00
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:438
namespace f4m_140bb3f10 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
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
}   // namespace f4m_140bb3f10

// @f4 0x140bb4070
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:438
namespace f4m_140bb4080 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140bb4080

// @f4 0x140bb41e0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1058
namespace f4m_140bb41f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140bb41f0

// @f4 0x140bb4270
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1058
namespace f4m_140bb4280 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_140bb4280

// @f4 0x140bb4300
// SortedInsert<BSTTuple<unsigned int,float>,TupleUtils::FirstObjectSortingFunctor<unsigned int,float>,BSScrapArrayAllocator>   bstarrayalg.inl:336
namespace f4m_140bb4310 {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_f(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_140bb4310

// @f4 0x140bb4340
// SortedInsert<BSTTuple<unsigned int,float>,TupleUtils::FirstObjectSortingFunctor<unsigned int,float>,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_140bb4350 {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_2(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert_2(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_2(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_2(entries, entry);
    if (index != -1)
        BSTArray_Insert_2(entries, index, entry);
    return index;
}
}   // namespace f4m_140bb4350

// @f4 0x140bb43b0
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bb43c0 {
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
}   // namespace f4m_140bb43c0

// @f4 0x140bb44c0
// BSTArray<BSTTuple<TESObjectWEAP *,unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<TESObjectWEAP *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bb44d0 {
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
}   // namespace f4m_140bb44d0

// @f4 0x140bb44e0
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bb44f0 {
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
}   // namespace f4m_140bb44f0

// @f4 0x140bb45d0
// BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140bb45e0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140bb45e0

// @f4 0x140bb4820
// TMenuFactory<RobotModMenu,&g_pRobotModMenuNameA>::TMenuFactory<RobotModMenu,&g_pRobotModMenuNameA>   tmenufactory.h:39
namespace f4m_140bb4830 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the RobotModMenu creator with the UI, creating the UI on first use.  src: STRING "RobotModMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "RobotModMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140bb4830

// @f4 0x140bb4950
// `anonymous namespace'::FavoriteMissingComponentsConfirmCallback::FavoriteMissingComponentsConfirmCallback   robotmodmenu.cpp:1136
namespace f4m_140bb4960 {
void BSTArray_ctor_4(char*, void*);
extern char DAT_142d24c10[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FavoriteMissingComponentsConfirmCallback_ctor(char* arg0, char* arg1, void* arg2)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
    *reinterpret_cast<char**>(arg0) = DAT_142d24c10;
    BSTArray_ctor_4((arg0 + 0x10), arg2);
    return arg0;
}
}   // namespace f4m_140bb4960

// @f4 0x140bb49d0
// BSTArray<BSTTuple<TESObjectWEAP *,unsigned int>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<TESObjectWEAP *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140bb49e0 {
struct BSTTupleTESObjectWEAPUint;  // BSTTuple<TESObjectWEAP*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESObjectWEAP*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESObjectWEAPUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESObjectWEAPUintArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140bb49e0

// @f4 0x140bb4a10
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::~BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140bb4a20 {
extern void WorkbenchMenuBase_ModChoiceData_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_2(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                WorkbenchMenuBase_ModChoiceData_dtor(data);
                data += 0x38;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140bb4a20

// @f4 0x140bb4af0
// BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140bb4b00 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_140bb4b00

// @f4 0x140bb4c30
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1024
namespace f4m_140bb4c40 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140bb4c40

// @f4 0x140bb4cf0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1024
namespace f4m_140bb4d00 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140bb4d00

// @f4 0x140bb4e20
// `anonymous namespace'::FavoriteMissingComponentsConfirmCallback::~FavoriteMissingComponentsConfirmCallback
namespace f4m_140bb4e30 {
extern "C" void* DAT_142c632e0[];
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);

struct _140bb4e30_Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct _140bb4e30_ExtraObj {
    void* vtbl;
    uint64_t pad08[1];
    _140bb4e30_Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~_140bb4e30_ExtraObj();
};

_140bb4e30_ExtraObj::~_140bb4e30_ExtraObj() {
    arr.Clear();
    BSTArrayBase_dtor(&arr.base);
    BSTArrayHeapAllocator_dtor(&arr.alloc);
    vtbl = DAT_142c632e0;
}
}   // namespace f4m_140bb4e30

// @f4 0x140bb4fc0
// BSTEventSink<ActorCPMEvent>::`scalar deleting destructor'
namespace f4m_140bb4fd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct ActorCPMEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UActorCPMEvent@@@@)
template <>
class BSTEventSink<ActorCPMEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorCPMEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorCPMEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ActorCPMEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bb4fd0

// @f4 0x140bb5010
// BSTScatterTableEntry<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140bb5020 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140bb5020

// @f4 0x140bb5060
// BSTScatterTableEntry<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140bb5070 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140bb5070

// @f4 0x140bb50b0
// `anonymous namespace'::BaseBotConfirmCallback::`scalar deleting destructor'
namespace f4m_140bb50c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVBaseBotConfirmCallback@?A0x3f9d3bca@@; in an anonymous namespace in the original)
class BaseBotConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~BaseBotConfirmCallback() {}
};

// src: RTTI (slot 0 of BaseBotConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BaseBotConfirmCallback* object, unsigned int flags)
{
    object->BaseBotConfirmCallback::~BaseBotConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bb50c0

// @f4 0x140bb5100
// `anonymous namespace'::FavoriteMissingComponentsConfirmCallback::`scalar deleting destructor'
namespace f4m_140bb5110 {
// The callback's vtable is ??_7ICallback@ExamineConfirmMenu@@6B@ (src: RTTI), at 0x142c632e0.
extern "C" {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c632e0[];
void MemoryManager_Deallocate(void* allocator, void* item, uint32_t flags);
void MemoryManager_UpdateInitState(void* allocator, void* state);
void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
}

// Callback object whose queue lives in a BSTArray at +0x10.
struct FavoriteMissingComponentsConfirmCallback {
    void* vptr;                       // +0x00
    uint64_t unk08;                   // +0x08
    BSTArrayHeapAllocator queue;      // +0x10: data / capacity
    uint32_t count;                   // +0x20
};

FavoriteMissingComponentsConfirmCallback* FavoriteMissingComponentsConfirmCallback_scalar_deleting_destructor(
    FavoriteMissingComponentsConfirmCallback* self, uint32_t flags)
{
    if (self->queue.data) {
        self->queue.Deallocate();
        self->count = 0;
    }
    BSTArrayBase_dtor(&self->count);
    BSTArrayHeapAllocator_dtor(&self->queue);
    self->vptr = DAT_142c632e0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140bb5110

// @f4 0x140bb5190
// RobotModMenu::`scalar deleting destructor'
namespace f4m_140bb51a0 {
extern "C" void RobotModMenu_dtor(void *obj);

struct AllocatorStub
{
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
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *RobotModMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::RobotModMenu_scalar_deleting_destructor(unsigned int flag)
{
    RobotModMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140bb51a0

// @f4 0x140bb51d0
// BSTArray<BSTEventSink<ActorCPMEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140bb51e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140bb51e0

// @f4 0x140bb5230
// BSTArray<BSTTuple<unsigned int,float>,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140bb5240 {
// BSTTuple<uint,float>
struct BSTTupleUintFloat {
    BSTTupleUintFloat(const BSTTupleUintFloat& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<uint,float>, BSScrapArrayAllocator>
struct BSTTupleUintFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleUintFloat&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleUintFloatArrayScrap::Add(BSTTupleUintFloat&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintFloat));
    new (&static_cast<BSTTupleUintFloat*>(data)[index]) BSTTupleUintFloat(static_cast<BSTTupleUintFloat&&>(item));
    return index;
}
}   // namespace f4m_140bb5240

// @f4 0x140bb5290
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140bb52a0 {
// The same machine code as BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::Add(TESObjectARMO::ArmorAddon&&) (0x140335240); the declarations below are named after that copy's types.

// TESObjectARMO::ArmorAddon
struct TESObjectARMO_ArmorAddon {
    TESObjectARMO_ArmorAddon(const TESObjectARMO_ArmorAddon& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_7(TESObjectARMO_ArmorAddon&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectARMO_ArmorAddonArray::BSTArray_Add_7(TESObjectARMO_ArmorAddon&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectARMO_ArmorAddon));
    new (&static_cast<TESObjectARMO_ArmorAddon*>(data)[index]) TESObjectARMO_ArmorAddon(static_cast<TESObjectARMO_ArmorAddon&&>(item));
    return index;
}
}   // namespace f4m_140bb52a0

// @f4 0x140bb52f0
// BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140bb5300 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140bb5300

// @f4 0x140bb5320
// BSTArray<BSTEventSink<ActorCPMEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bb5330 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140bb5330

// @f4 0x140bb5360
// BSTArray<BSTTuple<unsigned int,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bb5370 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>
class ScrapHeap;

// BSTArray<BSTTuple<uint,float>, BSScrapArrayAllocator>
struct BSTTupleUintFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uint,float>) */);
}
}   // namespace f4m_140bb5370

// @f4 0x140bb53a0
// BSTArray<BSTTuple<TESObjectWEAP *,unsigned int>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bb53b0 {
struct BSTTupleTESObjectWEAPUint;  // BSTTuple<TESObjectWEAP*,uint>

// BSTArray<BSTTuple<TESObjectWEAP*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESObjectWEAPUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESObjectWEAPUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESObjectWEAP*,uint>) */);
}
}   // namespace f4m_140bb53b0

// @f4 0x140bb53e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140bb53f0 {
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
}   // namespace f4m_140bb53f0

// @f4 0x140bb5430
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140bb5440 {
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
}   // namespace f4m_140bb5440

// @f4 0x140bb5480
// BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140bb5490 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140bb5490

// @f4 0x140bb54f0
// BSTArray<BSTTuple<TESObjectWEAP *,unsigned int>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140bb5500 {
struct BSTTupleTESObjectWEAPUint;  // BSTTuple<TESObjectWEAP*,uint>

// BSTArray<BSTTuple<TESObjectWEAP*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESObjectWEAPUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESObjectWEAPUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140bb5500

// @f4 0x140bb5540
// BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140bb5550 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140bb5550

// @f4 0x140bb5690
// BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140bb56a0 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140bb56a0

// @f4 0x140bb57f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140bb5800 {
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
}   // namespace f4m_140bb5800

// @f4 0x140bb5830
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140bb5840 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140bb5840

// @f4 0x140bb5910
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:301
namespace f4m_140bb5920 {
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

    TableEntry* BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140bb5920

// @f4 0x140bb5970
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:301
namespace f4m_140bb5980 {
struct ArenaEntry
{
    const void* key;
    void* value;
    ArenaEntry* next;
};

struct ArenaTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ArenaEntry* chainEnd;
};

ArenaEntry* BSTScatterTableKernel_GetAt_4(const ArenaTable* table, ArenaEntry* entries, uint32_t hash,
                          const void* const& key)
{
    ArenaEntry* found = 0;
    if (entries)
    {
        ArenaEntry* entry = entries + (static_cast<size_t>(table->capacity - 1) & hash);
        if (entry && entry->next)
        {
            const void* searchKey = key;
            do
            {
                if (entry->key == searchKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return found;
}
}   // namespace f4m_140bb5980

// @f4 0x140bb59d0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_140bb59e0 {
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

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_140bb59e0

// @f4 0x140bb5a70
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_140bb5a80 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_2(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140bb5a80

// @f4 0x140bb5b10
// RobotModMenu::GetCurrent3DLoaded   robotmodmenu.h:58
namespace f4m_140bb5b20 {
class RobotModMenu;

bool RobotModMenu_GetCurrent3DLoaded(const RobotModMenu*)
{
    return true;
}
}   // namespace f4m_140bb5b20

// @f4 0x140bb5b20
// ActorState::GetHeadTracking   actorstate.h:61
namespace f4m_140bb5b30 {
// ActorState_GetHeadTracking: whether the signed value at +0x08 is negative (its sign bit, as 0 or 1).
// src: reasoned (name unknown)
struct Object_140bb5b30 {
    uint64_t unk00;  // 00
    int32_t  value;  // 08

    uint32_t ActorState_GetHeadTracking();
};

uint32_t Object_140bb5b30::ActorState_GetHeadTracking()
{
    return static_cast<uint32_t>(value) >> 31;
}
}   // namespace f4m_140bb5b30

// @f4 0x140bb5b30
// BuildABot::ModTreeNode::GetModsAvailable   buildabot.h:85
namespace f4m_140bb5b40 {
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt30Positive(const uint32_t* fields) {
    return fields[12] > 0;
}
}   // namespace f4m_140bb5b40

// @f4 0x140bb5b40
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:236
namespace f4m_140bb5b50 {
// BSTScatterTableEntry<NiAVObject*, BuildABot::ModTreeNode*>: one slot of the hash table.
struct NiAVObjectBuildABot_ModTreeNodeEntry {
    void* key;
    void* value;
    NiAVObjectBuildABot_ModTreeNodeEntry* next;
};

// BSTScatterTableKernel for keys NiAVObject* and values BuildABot::ModTreeNode*: the counts of a hash table.
struct NiAVObjectBuildABot_ModTreeNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiAVObjectBuildABot_ModTreeNodeEntry* GetNewEntry(NiAVObjectBuildABot_ModTreeNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiAVObjectBuildABot_ModTreeNodeEntry* NiAVObjectBuildABot_ModTreeNodeEntryKernel::GetNewEntry(NiAVObjectBuildABot_ModTreeNodeEntry* entries)
{
    NiAVObjectBuildABot_ModTreeNodeEntry* entry = nullptr;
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
}   // namespace f4m_140bb5b50

// @f4 0x140bb5ba0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:236
namespace f4m_140bb5bb0 {
// BSTScatterTableEntry<BGSKeyword*, uint>: one slot of the hash table.
struct BGSKeywordUintEntry {
    void* key;
    uint32_t value;
    BGSKeywordUintEntry* next;
};

// BSTScatterTableKernel for keys BGSKeyword* and values uint: the counts of a hash table.
struct BGSKeywordUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_2  // src: modding community (Buffout 4 PDB)
    BGSKeywordUintEntry* BSTScatterTableKernel_GetNewEntry_2(BGSKeywordUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSKeywordUintEntry* BGSKeywordUintEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BGSKeywordUintEntry* entries)
{
    BGSKeywordUintEntry* entry = nullptr;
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
}   // namespace f4m_140bb5bb0

// @f4 0x140bb5c00
// RobotModMenu::GetRankSuffix   robotmodmenu.h:70
namespace f4m_140bb5c10 {
extern char DAT_142c4bb83;

class BGSProcedureRangeExecState
{
public:
    const void* RobotModMenu_GetRankSuffix() const;
};

const void* BGSProcedureRangeExecState::RobotModMenu_GetRankSuffix() const
{
    return &DAT_142c4bb83;
}
}   // namespace f4m_140bb5c10

// @f4 0x140bb5c10
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:217
namespace f4m_140bb5c20 {
// Hash-table bucket lookup: masks the hash with (capacity - 1), so capacity is a power of two,
// and returns the matching 24-byte entry of the caller's entry array.
// src: reasoned name unknown; kept as the placeholder.

struct HashTableHeader140bb5c20 {
    uint32_t unk00;
    uint32_t capacity;   // power of two
};

struct HashEntry140bb5c20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

HashEntry140bb5c20* BSTScatterTableKernel_HashToEntry(HashTableHeader140bb5c20* table, HashEntry140bb5c20* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}
}   // namespace f4m_140bb5c20

// @f4 0x140bb5c30
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:215
namespace f4m_140bb5c40 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140bb5c40

// @f4 0x140bb5c50
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:217
namespace f4m_140bb5c60 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140bb5c60

// @f4 0x140bb5c70
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:215
namespace f4m_140bb5c80 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140bb5c80

// @f4 0x140bb5c90
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:213
namespace f4m_140bb5ca0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140bb5ca0

// @f4 0x140bb5ca0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:213
namespace f4m_140bb5cb0 {
class DecrementAndMask {
public:
    uint32_t BSTScatterTableKernel_HashToIndex_2(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::BSTScatterTableKernel_HashToIndex_2(uint32_t mask) const
{
    return (count - 1) & mask;
}
}   // namespace f4m_140bb5cb0

// @f4 0x140bb5cb0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:701
namespace f4m_140bb5cc0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_140bb5cc0

// @f4 0x140bb5cd0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:701
namespace f4m_140bb5ce0 {
// BSTScatterTableKernel_InitializeTable_2: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_140bb5ce0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_140bb5ce0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_2(Entry_140bb5ce0* a_entries);
};

void Table_140bb5ce0::BSTScatterTableKernel_InitializeTable_2(Entry_140bb5ce0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_140bb5ce0

// @f4 0x140bb5cf0
// BSTArray<BSTTuple<unsigned int,float>,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_140bb5d00 {
// addr: 0x1409b90d0
// src: PC_PDB_2019 0x1409b90d0
// src: public symbol name BSTArray<BSTTuple<BSPointerHandle<Actor>,float>, BSScrapArrayAllocator>::Insert

class BSScrapArrayAllocator;

// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct ActorHandle_1409b90d0
{
    ActorHandle_1409b90d0(const ActorHandle_1409b90d0& rhs) { handle = rhs.handle; }
    uint32_t handle;
};

struct HandleFloat_1409b90d0
{
    ActorHandle_1409b90d0 first;
    float second;
};

// inline forwarder for the uninitialized-slot insert
inline bool InsertUninit_1409b90d0(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, void* d, uint32_t c, uint32_t i, uint32_t sz)
{
    return BSTArrayBase_InsertUninitialized(self, f, d, c, i, sz);
}

struct HandleFloatScrapArray_1409b90d0
{
    bool BSTArray_Insert(uint32_t aiIndex, const HandleFloat_1409b90d0& aValue);

    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

bool HandleFloatScrapArray_1409b90d0::BSTArray_Insert(uint32_t aiIndex, const HandleFloat_1409b90d0& aValue)
{
    bool inserted = InsertUninit_1409b90d0(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(this)), data, capacity, aiIndex, sizeof(HandleFloat_1409b90d0));
    if (inserted)
        new (&static_cast<HandleFloat_1409b90d0*>(data)[aiIndex]) HandleFloat_1409b90d0(aValue);
    return inserted;
}
}   // namespace f4m_140bb5d00

// @f4 0x140bb5d70
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140bb5d80 {
// addr: 0x140bb5d80
// src: PC_PDB_2019 0x140bb5d80
// src: public symbol name BSTArray<BSTTuple<unsigned int,float>, BSTArrayHeapAllocator>::Insert

// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct UIntFloat_140bb5d80
{
    UIntFloat_140bb5d80(const UIntFloat_140bb5d80& rhs)
    {
        key = rhs.key;
        value = rhs.value;
    }

    uint32_t key;
    float value;
};

struct UIntFloatArray_140bb5d80
{
    bool BSTArray_Insert_2(uint32_t aiIndex, const UIntFloat_140bb5d80& aValue);

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

bool UIntFloatArray_140bb5d80::BSTArray_Insert_2(uint32_t aiIndex, const UIntFloat_140bb5d80& aValue)
{
    bool inserted = BSTArrayBase_InsertUninitialized(&base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&alloc), alloc.data, alloc.capacity, aiIndex, sizeof(UIntFloat_140bb5d80));
    if (inserted)
        new (&((UIntFloat_140bb5d80*)alloc.data)[aiIndex]) UIntFloat_140bb5d80(aValue);
    return inserted;
}
}   // namespace f4m_140bb5d80

// @f4 0x140bb5df0
// BSTArray<BSTTuple<unsigned int,float>,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140bb5e00 {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((arg0 + 0x18), &out1, value2, value1, arg1, 0x8);
    return result3;
}
}   // namespace f4m_140bb5e00

// @f4 0x140bb5e30
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140bb5e40 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_2(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140bb5e40

// @f4 0x140bb5e70
// BSTArray<BSTEventSink<ActorCPMEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140bb5e80 {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorCPMEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActorCPMEvent*));
}
}   // namespace f4m_140bb5e80

// @f4 0x140bb5ea0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:148
namespace f4m_140bb5eb0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140bb5eb0

// @f4 0x140bb5eb0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:148
namespace f4m_140bb5ec0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140bb5ec0

// @f4 0x140bb5ec0
// `anonymous namespace'::BaseBotConfirmCallback::OnAccept   robotmodmenu.cpp:1127
namespace f4m_140bb5ed0 {
class PinnedArrayAllocator;
void RobotModMenu_BaseBotBuildConfirmed(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BaseBotConfirmCallback_OnAccept();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BaseBotConfirmCallback_OnAccept()
{
    RobotModMenu_BaseBotBuildConfirmed(allocator);
}
}   // namespace f4m_140bb5ed0

// @f4 0x140bb5ed0
// `anonymous namespace'::FavoriteMissingComponentsConfirmCallback::OnAccept   robotmodmenu.cpp:1140
namespace f4m_140bb5ee0 {
extern void* DAT_145a5fc90;

bool FavoritesManager_IsComponentFavorite(void* manager, void* item);
void FavoritesManager_ToggleComponentFavorite(void* manager, void* item);

struct Entry_140bb5ee0
{
    void* item;
    uint64_t unk08;
};

struct Container_140bb5ee0
{
    uint64_t unk00;
    uint64_t unk08;
    Entry_140bb5ee0* entries; 
    uint64_t unk18;
    uint32_t count;           
};

void FavoriteMissingComponentsConfirmCallback_OnAccept(Container_140bb5ee0* container)
{
    Entry_140bb5ee0* end = 0;
    Entry_140bb5ee0* begin = end;
    if (container->count != 0)
    {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry_140bb5ee0* entry = begin; entry != end; ++entry)
    {
        void* item = entry->item;
        if (!FavoritesManager_IsComponentFavorite(DAT_145a5fc90, item))
            FavoritesManager_ToggleComponentFavorite(DAT_145a5fc90, item);
    }
}
}   // namespace f4m_140bb5ee0

// @f4 0x140bb5f70
// RobotModMenu::QIgnoreRank   robotmodmenu.h:71
namespace f4m_140bb5f80 {
class RobotModMenu;

bool RobotModMenu_QIgnoreRank(const RobotModMenu*)
{
    return true;
}
}   // namespace f4m_140bb5f80

// @f4 0x140bb5f80
// BSTScatterTableDefaultKVStorage<NiAVObject *,BuildABot::ModTreeNode *>::QKey   bstscattertable.h:1615
namespace f4m_140bb5f90 {
class StartMenuBase;

// Returns the menu object it was handed unchanged.
StartMenuBase* BSTScatterTableDefaultKVStorage_QKey(StartMenuBase* self)
{
    return self;
}
}   // namespace f4m_140bb5f90

// @f4 0x140bb5f90
// BSTScatterTableDefaultKVStorage<BGSKeyword const *,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_140bb5fa0 {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject_140bb5fa0;

UnkObject_140bb5fa0* BSTScatterTableDefaultKVStorage_QKey_2(UnkObject_140bb5fa0* self)
{
    return self;
}
}   // namespace f4m_140bb5fa0

// @f4 0x140bb5fa0
// BSTScatterTableEntry<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140bb5fb0 {
struct UnkObject_140bb5fa0;

// Returns the object it was called on.
UnkObject_140bb5fa0* BSTScatterTableEntry_QKey(UnkObject_140bb5fa0* self)
{
    return self;
}
}   // namespace f4m_140bb5fb0

// @f4 0x140bb5fb0
// BSTScatterTableEntry<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140bb5fc0 {
// src: reasoned name: the pointer is returned unchanged.
void *BSTScatterTableEntry_QKey_2(void *value) { return value; }
}   // namespace f4m_140bb5fc0

// @f4 0x140bb5fc0
// BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *,unsigned int,BSTDefaultScatterTable<BGSKeyword const *,unsigned int> > >::QSize   bsthashmap.h:309
namespace f4m_140bb5fd0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_140bb5fd0

// @f4 0x140bb5fd0
// BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_140bb5fe0 {
struct ObjectWithValue38 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  uint32_t value38;
};

// src: reasoned name: reads the 32-bit value at offset 0x38.
uint32_t ReadValue38(const ObjectWithValue38 *object) {
  return object->value38;
}
}   // namespace f4m_140bb5fe0

// @f4 0x140bb5fe0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1243
namespace f4m_140bb5ff0 {
// BSTScatterTableBase_QSizeImpl: the value at +0x04 minus the value at +0x08.
// src: reasoned (name unknown)
struct Object_140bb5ff0 {
    uint32_t unk00;  // 00
    uint32_t total;  // 04
    uint32_t used;   // 08

    uint32_t BSTScatterTableBase_QSizeImpl();
};

uint32_t Object_140bb5ff0::BSTScatterTableBase_QSizeImpl()
{
    return total - used;
}
}   // namespace f4m_140bb5ff0

// @f4 0x140bb5ff0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:163
namespace f4m_140bb6000 {
extern char DAT_1437820b8;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_1437820b8;
}
}   // namespace f4m_140bb6000

// @f4 0x140bb6000
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:163
namespace f4m_140bb6010 {
extern char DAT_1437820bc;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_1437820bc;
}
}   // namespace f4m_140bb6010

// @f4 0x140bb6010
// BSTScatterTableDefaultKVStorage<NiAVObject *,BuildABot::ModTreeNode *>::QValue   bstscattertable.h:1616
namespace f4m_140bb6020 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bb6020

// @f4 0x140bb6020
// BSTScatterTableDefaultKVStorage<BGSKeyword const *,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_140bb6030 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bb6030

// @f4 0x140bb6030
// BSTScatterTableEntry<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140bb6040 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bb6040

// @f4 0x140bb6040
// BSTScatterTableEntry<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140bb6050 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bb6050

// @f4 0x140bb6050
// BSTEventSource<ActorCPMEvent>::RegisterSink   bstevent.h:131
namespace f4m_140bb6060 {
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
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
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
}   // namespace f4m_140bb6060

// @f4 0x140bb6200
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:916
namespace f4m_140bb6210 {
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
extern "C" void BSTScatterTableKernel_SetAt_3(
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
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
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
                BSTScatterTableKernel_SetAt_3(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140bb6210

// @f4 0x140bb6310
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:916
namespace f4m_140bb6320 {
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
extern "C" void BSTScatterTableKernel_SetAt_4(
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
    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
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
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140bb6320

// @f4 0x140bb6420
// BSTArray<BSTEventSink<ActorCPMEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140bb6430 {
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
}   // namespace f4m_140bb6430

// @f4 0x140bb6480
// BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140bb6490 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140bb6490

// @f4 0x140bb6500
// BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140bb6510 {
struct PoolBlock_140bb6510
{
    void* items[32];
    PoolBlock_140bb6510* next;
};

struct BlockPool_140bb6510
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140bb6510** tailLink;
    PoolBlock_140bb6510* current;
    PoolBlock_140bb6510* freeList;
    void** cursor;
    PoolBlock_140bb6510* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_140bb6510* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_140bb6510* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140bb6510* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140bb6510*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_140bb6510));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140bb6510

// @f4 0x140bb65b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:370
namespace f4m_140bb65c0 {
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
    bool BSTScatterTableKernel_SetAt_3(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_3(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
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
}   // namespace f4m_140bb65c0

// @f4 0x140bb6700
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:370
namespace f4m_140bb6710 {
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
    bool BSTScatterTableKernel_SetAt_4(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_4(Entry* entries, uint32_t hash, const Entry* entry) {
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
}   // namespace f4m_140bb6710

// @f4 0x140bb6850
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,BuildABot::ModTreeNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1077
namespace f4m_140bb6860 {
struct HashMap_140bb6860
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140bb6860* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140bb6860* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_140bb6860* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140bb6860

// @f4 0x140bb68e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1077
namespace f4m_140bb68f0 {
struct HashMap_140bb68f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140bb68f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140bb68f0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140bb68f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140bb68f0

// @f4 0x140bb69d0
// RobotModMenu::ShouldInitToFirstMod   robotmodmenu.h:69
namespace f4m_140bb69e0 {
class RobotModMenu;

bool RobotModMenu_ShouldInitToFirstMod(const RobotModMenu*)
{
    return false;
}
}   // namespace f4m_140bb69e0

// @f4 0x140bb69e0
// BSTEventSource<ActorCPMEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140bb69f0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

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
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140bb69f0

// @f4 0x140bb6bc0
// BSTObjectArena<BuildABot::ModTreeNode *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140bb6bd0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140bb6bd0

// @f4 0x142a8a380
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8a390 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8a390

// @f4 0x142a8a3a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8a3b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8a3b0

// @f4 0x142a8a3c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8a3d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8a3d0

// @f4 0x142a8a3d0
// `anonymous namespace'::`dynamic initializer for 'KeywordAndIndexIntoDefaultObj''   robotmodmenu.cpp:111
namespace f4m_142a8a3e0 {
void atexit_f(void (*)());
void destroy_KeywordAndIndexIntoDefaultObj();

void init_KeywordAndIndexIntoDefaultObj()
{
    atexit_f(destroy_KeywordAndIndexIntoDefaultObj);
}
}   // namespace f4m_142a8a3e0

// @f4 0x142a8a3e0
// `dynamic initializer for 'RobotRenamed_AV''   robotmodmenu.cpp:1304
namespace f4m_142a8a3f0 {
extern unsigned char RobotRenamed_AV_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotRenamed_AV();

void init_RobotRenamed_AV()
{
    BGSDefaultObject_ctor(RobotRenamed_AV_f, "RobotRenamed_AV", 0x62, "Actor value to indicate a renamed robot.");
    atexit_f(destroy_RobotRenamed_AV);
}
}   // namespace f4m_142a8a3f0

// @f4 0x142a8a420
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8a430 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8a430

// @f4 0x142a8a440
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8a450 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8a450

// @f4 0x142a8a460
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a8a470 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a8a470

// @f4 0x142a8a480
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8a490 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8a490

// @f4 0x142a8a4a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8a4b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8a4b0

// @f4 0x142a8a4c0
// `dynamic initializer for 'g_RobotModMenuFactory''   robotmodmenu.cpp:57
namespace f4m_142a8a4d0 {
// Registers the "RobotModMenu" menu and its creation function with the UI, creating the UI singleton first if needed.
// src: reasoned name unknown; kept as the placeholder (string "RobotModMenu").

struct UI142a8a4d0;

extern UI142a8a4d0* DAT_1458d0898;   // the UI singleton
extern uint8_t DAT_145a66dd0[];      // its storage

UI142a8a4d0* UI_ctor(void* storage);
void* TMenuFactory_CreateMenu();               // creates the menu
void UI_RegisterMenu(UI142a8a4d0* ui, const char* name, void* (*create)(), void* unknown);

void init_g_RobotModMenuFactory()
{
    UI142a8a4d0* ui = DAT_1458d0898;
    if (!ui) {
        ui = UI_ctor(DAT_145a66dd0);
        DAT_1458d0898 = ui;
    }
    UI_RegisterMenu(ui, "RobotModMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a8a4d0

// @f4 0x142a8a500
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8a510 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a687c4;
extern float DAT_145a687c8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a687c4 = fBS2HkScaleSC_f;
    DAT_145a687c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8a510

// @f4 0x142a8a530
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8a540 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a687b4;
extern float DAT_145a687b8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a687b4 = fHk2BSScaleSC;
    DAT_145a687b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8a540

// @f4 0x142bcfd10
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcfd20 {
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
void DestroyNiPtrArray_142bcfd20() {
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
}   // namespace f4m_142bcfd20

// @f4 0x142bcfdd0
// `anonymous namespace'::`dynamic atexit destructor for 'KeywordAndIndexIntoDefaultObj''
namespace f4m_142bcfde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143782090;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_KeywordAndIndexIntoDefaultObj() { BSTScatterTableBase_dtor_2(&DAT_143782090); }
}   // namespace f4m_142bcfde0

// @f4 0x142bcfde0
// `dynamic atexit destructor for 'RobotRenamed_AV''
namespace f4m_142bcfdf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotRenamed_AV_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotRenamed_AV() { BGSDefaultObject_dtor(&RobotRenamed_AV_f); }
}   // namespace f4m_142bcfdf0

// @f4 0x142bcfdf0
// `RobotModMenu::onUpdateItemCard'::`99'::`dynamic atexit destructor for 'strCarryWeightCS''
namespace f4m_142bcfe00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCarryWeightCS_f;
void BSFixedStringCS_dtor(void *object);

void onUpdateItemCard_99_destroy_strCarryWeightCS() { BSFixedStringCS_dtor(&strCarryWeightCS_f); }
}   // namespace f4m_142bcfe00
