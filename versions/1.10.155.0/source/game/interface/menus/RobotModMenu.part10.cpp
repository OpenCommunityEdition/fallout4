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
