#include "f4_common.h"
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <cstdint>
#include "BSFixedString.h"

// @f4 0x140b10bc0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b10bd0 {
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
}   // namespace f4m_140b10bd0

// @f4 0x140b10c10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b10c20 {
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
}   // namespace f4m_140b10c20

// @f4 0x140b10c60
// CookingMenu::CookingMenu   cookingmenu.cpp:38
namespace f4m_140b10c70 {
class __declspec(novtable) SWFToCodeFunctionHandler
{
public:
    virtual void Dummy0();
    uint64_t field08;
};

class __declspec(novtable) BSInputEventUser
{
public:
    virtual void Dummy1();
    uint64_t field18;
};

class GameMenuBase_FUN_140b178e0 : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    GameMenuBase_FUN_140b178e0(uint32_t flag) throw();
    uint8_t pad[0x810 - 0x20];
};

class BSTArrayHeapAllocator_FUN_141b10fd0
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
    void* data;
    uint32_t capacity;
};

class BSTArrayBase_FUN_141b10d00
{
public:
    BSTArrayBase_FUN_141b10d00() throw();
    uint32_t size;
};

template <class T>
class Array_140b10c70 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
};

class CookingMenu : public GameMenuBase_FUN_140b178e0
{
public:
    CookingMenu() throw();
    virtual void Dummy2();

    Array_140b10c70<void*> items;   // 0x810
    uint8_t flags[2];             // 0x828
};

CookingMenu::CookingMenu() throw() : GameMenuBase_FUN_140b178e0(1)
{
    flags[0] = 0; flags[1] = 0;
}
}   // namespace f4m_140b10c70

// @f4 0x140b10d50
// CookingMenu::AdvanceMovie   cookingmenu.cpp:50
namespace f4m_140b10d60 {
class NiAVObject;
class ExamineMenu;

struct ExamineMenuVTable {
    void (*precedingSlots[51])();
    NiAVObject* (*getCurrent3D)(const ExamineMenu* menu);
};

class ExamineMenu {
public:
    virtual void AdvanceMovie(float seconds, uint64_t currentTime);

protected:
    NiAVObject* GetCurrent3D() const {
        return (*reinterpret_cast<const ExamineMenuVTable* const*>(this))->getCurrent3D(this);
    }

private:
    unsigned char menuState[0x558 - sizeof(void*)];

protected:
    bool highlightPending;
};

struct AddVatsHighlight {};
extern "C" int BSVisit_TraverseScenegraphGeometries(NiAVObject* root, const AddVatsHighlight& applyHighlight);

class CookingMenu : public ExamineMenu {
protected:
    virtual void AdvanceMovie(float seconds, uint64_t currentTime);
};

// src: PC_PDB_2019 0x140b10d60
void CookingMenu::AdvanceMovie(float seconds, uint64_t currentTime) {
    ExamineMenu::AdvanceMovie(seconds, currentTime);
    if (highlightPending) {
        if (NiAVObject* object = GetCurrent3D()) {
            BSVisit_TraverseScenegraphGeometries(object, AddVatsHighlight());
            highlightPending = false;
        }
    }
}
}   // namespace f4m_140b10d60

// @f4 0x140b10da0
// CookingMenu::AttachModToPreview   cookingmenu.cpp:69
namespace f4m_140b10db0 {
extern void ExamineMenu_AttachModToPreview(void* context, unsigned int value);
void CookingMenu_AttachModToPreview(void* context)
{
    ExamineMenu_AttachModToPreview(context, 0);
}
}   // namespace f4m_140b10db0

// @f4 0x140b10ff0
// CookingMenu::BuildPossibleModList   cookingmenu.cpp:126
namespace f4m_140b11000 {
class CookingMenu;

// src: RTTI (slot 32 of CookingMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void CookingMenu_BuildPossibleModList(CookingMenu* object)
{
}
}   // namespace f4m_140b11000

// @f4 0x140b11000
// CookingMenu::CreateModdedInventoryItem   cookingmenu.cpp:132
namespace f4m_140b11010 {
struct CraftingEntry {
    void* item;
};

struct CraftingSelection {
    char base[0x18];
    void* context;
    unsigned int status;
};

class CookingMenuView {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual CraftingEntry* CurrentEntry();

    char viewData[0x450];
    void* inventory;
    char reserved[0xe8];
    void* selectedItem;
    CraftingSelection* selection;
    char extra[0x2d1];
    bool showSelectedItem;
};

extern void BSTSmartPointer_op_assign(void**, void* inventory);

void CookingMenu_CreateModdedInventoryItem(CookingMenuView* menu)
{
    CraftingEntry* entry = 0;
    if (menu->showSelectedItem)
        entry = menu->CurrentEntry();
    void* item = entry ? entry->item : 0;
    void* inventory = menu->inventory;
    menu->selectedItem = item;
    CraftingSelection* selection = menu->selection;
    if (selection)
        selection->status = 1;
    if (menu->selection)
        BSTSmartPointer_op_assign(&menu->selection->context, inventory);
}
}   // namespace f4m_140b11010

// @f4 0x140b11070
// CookingMenu::GetIsValidInventoryItem   cookingmenu.cpp:179
namespace f4m_140b11080 {
class CookingMenu;

bool CookingMenu_GetIsValidInventoryItem(const CookingMenu*)
{
    return false;
}
}   // namespace f4m_140b11080

// @f4 0x140b11080
// CookingMenu::GetMenuName   cookingmenu.cpp:187
namespace f4m_140b11090 {
struct Arg;
struct Result;
Result* InterfaceStrings_QCookingMenu(Arg* arg);
void BSFixedString_QString(Result* result);

// Passes what the first helper finds for the argument to the second.
void CookingMenu_GetMenuName(Arg* arg)
{
    BSFixedString_QString(InterfaceStrings_QCookingMenu(arg));
}
}   // namespace f4m_140b11090

// @f4 0x140b11280
// CookingMenu::RevertToInventoryItem   cookingmenu.cpp:218
namespace f4m_140b11290 {
// src: reasoned layout from this function: the menu's recipe list (a counter at +0x20, a selection at +0x18)
struct CookingRecipeList {
    uint8_t unk00[0x18];
    uint8_t selection[8];  // 18
    uint32_t count;        // 20
};

void BSTSmartPointer_op_assign(void* selection, void* entry);  // selects the entry
void Inventory3DManager_UnloadInventoryItem(void* list);                    // clears the menu's item list

// src: RTTI (.?AVCookingMenu@@, a GameMenuBase); fields from this function, slot 46 used here
class CookingMenuView {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46(int unk);  // slot 46

    uint8_t unk008[0x110 - 0x8];
    uint8_t itemList[0x348];       // 110
    void* unk458;                  // 458
    uint8_t unk460[0x548 - 0x460];
    void* unk548;                  // 548
    CookingRecipeList* recipes;    // 550
    uint8_t unk558[0x829 - 0x558];
    bool unk829;                   // 829
};

void ExamineMenu_UpdateRequiredPartsList(CookingMenuView* menu);  // rebuilds the menu's display

// src: RTTI (slot 43 of CookingMenu's vtable); the function's name is not known. Resets the menu's selection state,
// re-selects the remembered entry, clears and rebuilds the lists, then runs slot 46.
void CookingMenu_RevertToInventoryItem(CookingMenuView* menu)
{
    void* entry = menu->unk458;
    menu->unk548 = 0;
    if (menu->recipes) {
        menu->recipes->count = 0;
    }
    if (menu->recipes) {
        BSTSmartPointer_op_assign(menu->recipes->selection, entry);
    }
    menu->unk829 = false;
    Inventory3DManager_UnloadInventoryItem(menu->itemList);
    ExamineMenu_UpdateRequiredPartsList(menu);
    menu->Slot46(0);
}
}   // namespace f4m_140b11290

// @f4 0x140b11300
// CookingMenu::SwitchMod   cookingmenu.cpp:229
namespace f4m_140b11310 {
void ExamineMenu_SwitchMod(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void CookingMenu_SwitchMod(char* p0)
{
    *reinterpret_cast<uint8_t*>((p0 + 0x829)) = 0x1;
    ExamineMenu_SwitchMod(p0);
}
}   // namespace f4m_140b11310

// @f4 0x140b11a20
// CookingMenu::FindValidRecipesAndCategories   cookingmenu.cpp:139
namespace f4m_140b11a30 {
// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class NiAVObject;
class BGSKeyword;
class BGSConstructibleObject;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Empties the array and frees its block.  src: reasoned
    void clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

// The game's data.  src: PC_PDB_2019 (class name); layout src: reasoned (the recipes at +DD0)
class TESDataHandler {
public:
    uint8_t pad000[0xdd0];
    BGSConstructibleObject** recipes;   // +DD0
    uint32_t recipeCapacity;
    uint32_t padDDC;
    uint32_t recipeCount;               // +DE0
};
// The data handler singleton.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// The lambdas of the cooking menu, written as classes named after their types (lambda types cannot be named).
// src: PC_PDB_2019 (class names)
struct _lambda_49c371bf69c77c63fe419ae457fd7ee7_ {
};
struct _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_ {
};

// ArrayPartitionRecursive<BSTTuple<NiAVObject*,const BGSKeyword*>,_lambda_49c371bf69c77c63fe419ae457fd7ee7_,
// BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x140b12eb0
unsigned int ArrayPartitionRecursive_f(BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator>& array,
    _lambda_49c371bf69c77c63fe419ae457fd7ee7_& compare, unsigned int low, unsigned int high);
// ArrayQuickSortRecursive<BSTTuple<NiAVObject*,const BGSKeyword*>,_lambda_49c371bf69c77c63fe419ae457fd7ee7_,
// BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x140b13150
void ArrayQuickSortRecursive_f(BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator>& array,
    _lambda_49c371bf69c77c63fe419ae457fd7ee7_& compare, unsigned int low, unsigned int high);
// ArrayPartitionRecursive<BGSConstructibleObject*,_lambda_67c4a64c0d05ee3ddd027b2d81386c2d_,BSTArrayHeapAllocator>
// src: PC_PDB_2019 0x140b12d60
unsigned int ArrayPartitionRecursive_2(BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>& array,
    _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_& compare, unsigned int low, unsigned int high);
// ArrayQuickSortRecursive<BGSConstructibleObject*,_lambda_67c4a64c0d05ee3ddd027b2d81386c2d_,BSTArrayHeapAllocator>
// src: PC_PDB_2019 0x140b130c0
void ArrayQuickSortRecursive_2(BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>& array,
    _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_& compare, unsigned int low, unsigned int high);

// The first level of a quick sort (the game inlines it).  src: reasoned
inline void ArrayQuickSort(BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator>& array,
    _lambda_49c371bf69c77c63fe419ae457fd7ee7_& compare)
{
    if (array.size > 1) {
        unsigned int high = array.size - 1;
        if (high > 0) {
            unsigned int pivot = ArrayPartitionRecursive_f(array, compare, 0, high);
            if (pivot > 0) {
                ArrayQuickSortRecursive_f(array, compare, 0, pivot - 1);
            }
            if (pivot < array.size - 1) {
                ArrayQuickSortRecursive_f(array, compare, pivot + 1, high);
            }
        }
    }
}
inline void ArrayQuickSort(BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>& array,
    _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_& compare)
{
    if (array.size > 1) {
        unsigned int high = array.size - 1;
        if (high > 0) {
            unsigned int pivot = ArrayPartitionRecursive_2(array, compare, 0, high);
            if (pivot > 0) {
                ArrayQuickSortRecursive_2(array, compare, 0, pivot - 1);
            }
            if (pivot < array.size - 1) {
                ArrayQuickSortRecursive_2(array, compare, pivot + 1, high);
            }
        }
    }
}

class CookingMenu;

// The lambda that adds one recipe of the cooking station, written as a class named after its type; its body is out
// of line.  src: PC_PDB_2019 (class name)
struct _lambda_2dae0f163b8e0a6e6b77813aa1a949e3_ {
    CookingMenu* menu;
    BSContainer::ForEachResult operator()(BGSConstructibleObject* recipe) { return lambda_2dae0f16_op_call(recipe); }
    // _lambda_2dae0f163b8e0a6e6b77813aa1a949e3_::operator()  // src: PC_PDB_2019 0x140b11c90
    BSContainer::ForEachResult lambda_2dae0f16_op_call(BGSConstructibleObject* recipe);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public IMenu {
public:
    uint8_t pad08[0x438];
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator> SlotObjects;   // +440
    uint8_t pad458[0x3b8];
};

// The cooking menu.  src: PC_PDB_2019 (class name and layout)
class CookingMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    void FindValidRecipesAndCategories();

public:
    BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator> AvailableRecipes;   // +810
};

// Collects the recipes this cooking station can make and their categories, then sorts both lists.
// src: PC_PDB_2019 0x140b11a30
void CookingMenu::FindValidRecipesAndCategories()
{
    AvailableRecipes.clear();
    SlotObjects.clear();
    {
        _lambda_2dae0f163b8e0a6e6b77813aa1a949e3_ collect = { this };
        BGSConstructibleObject** it = DAT_1458cf080->recipeCount == 0 ? 0 : DAT_1458cf080->recipes;
        BGSConstructibleObject** end =
            DAT_1458cf080->recipeCount == 0 ? 0 : DAT_1458cf080->recipes + DAT_1458cf080->recipeCount;
        for (; it != end; ++it) {
            if (*it && collect(*it) == BSContainer::kStop) {
                break;
            }
        }
    }
    ArrayQuickSort(SlotObjects, _lambda_49c371bf69c77c63fe419ae457fd7ee7_());
    ArrayQuickSort(AvailableRecipes, _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_());
}
}   // namespace f4m_140b11a30

// @f4 0x140b11b90
// <lambda_d922b7522bc8fdf1a5a85d751d13e2fb>::operator()   cookingmenu.cpp:57
namespace f4m_140b11ba0 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__int64 VatsEffectTarget_ctor(__int64, __int64);
void VatsEffectTarget_dtor(__int64);
void VatsEffectControl_Enable(int, int);
void VatsEffectControl_AddTarget(__int64);
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

int lambda_d922b752_op_call(__int64 unused, __int64 value)
{
    if (*(int*)DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
    }
    __int64 ptr = MemoryManager_Allocate((__int64)DAT_1438cc980, 168, 0, 0);
    if (ptr != 0) {
        ptr = VatsEffectTarget_ctor(ptr, value);
    }
    __int64 ptr2 = ptr;
    if (ptr != 0) {
        _InterlockedIncrement((long*)ptr);
    }
    VatsEffectControl_AddTarget((__int64)&ptr2);
    VatsEffectControl_Enable(0, 0);
    __int64 ptr3 = ptr2;
    if (ptr3 != 0) {
        if (_InterlockedDecrement((long*)ptr3) == 0) {
            VatsEffectTarget_dtor(ptr3);
            if (*(int*)DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
            }
            MemoryManager_Deallocate((__int64)DAT_1438cc980, ptr3, 0);
        }
    }
    return 0;
}
}   // namespace f4m_140b11ba0

// @f4 0x140b11c80
// <lambda_2dae0f163b8e0a6e6b77813aa1a949e3>::operator()   cookingmenu.cpp:142
namespace f4m_140b11c90 {
// src: PC_PDB_2019 0x140b11c90
// CookingMenu.cpp: the predicate that collects a recipe form and its keywords.

class TESObjectREFR;
class TESForm;

extern "C" {
extern void* pPlayer_f;
}

// The form context a condition is evaluated in.
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apForm);

    char pad_0000[0x68];
};

class TESCondition {
public:
    bool IsTrueForAllButFunction(ConditionCheckParams& arParams, unsigned int auiFunction) const;
};

class TESFullName {
public:
    static const char* GetFullName(const TESForm* apForm);
};

typedef struct {
    void* pUnk00;
} lambda_c5bc5cb9f6b409596c335538c40e21a3;

class BGSTypedKeywordValueArray9 {
public:
    void ForEachKeyword(const lambda_c5bc5cb9f6b409596c335538c40e21a3& arFunctor) const;
};

class TESForm {
public:
    char pad_0000[0x58];
    TESCondition condition;
    char pad_0059[0x07];
    TESForm* pUnk060;
    void* pUnk068;
    char pad_0070[0x08];
    BGSTypedKeywordValueArray9 keywords;
    char pad_0079[0x07];
    int iUnk080;
};

// The interface the menu asks whether a form may be offered.
class IFormFilter {
public:
    virtual bool Unk00();
    virtual bool Accepts(void* apData, unsigned int auiFlags);
};

typedef struct {
    char pad_0000[0x50];
    IFormFilter filter;
} FilterHolder;

// A BSTArray<T>: the heap block and its count, then the element count.
typedef struct {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
} RecipesArray;

class CookingMenu {
public:
    char pad_0000[0x2f8];
    void* pUnk2F8;
    char pad_0300[0x510];
    RecipesArray recipes;
};

// The predicate itself; it is handed each candidate recipe form.
class RecipeFormPredicate {
public:
    int operator()(TESForm* apForm) const;

    CookingMenu* pMenu;
};

int RecipeFormPredicate::operator()(TESForm* apForm) const
{
    if (apForm->iUnk080 == 0)
        return true;

    if (this->pMenu->pUnk2F8) {
        FilterHolder* pHolder = (FilterHolder*)this->pMenu->pUnk2F8;
        if (!pHolder->filter.Accepts(apForm->pUnk068, 0))
            return true;
    }

    TESObjectREFR* pPlayer = (TESObjectREFR*)pPlayer_f;
    ConditionCheckParams params(pPlayer, pPlayer, 0);
    if (!apForm->condition.IsTrueForAllButFunction(params, 0x11c0))
        return true;

    TESForm* pNameForm = apForm->pUnk060;
    if (!pNameForm)
        return true;
    const char* pName = TESFullName::GetFullName(pNameForm);
    if (!pName || !pName[0])
        return true;

    RecipesArray* pRecipes = &this->pMenu->recipes;
    unsigned int capacity = pRecipes->alloc.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pRecipes->alloc);
    unsigned int idx = pRecipes->base.AddUninitialized(functor, capacity, sizeof(TESForm*));
    if (idx != 0xffffffff) {
        TESForm** ppSlot = (TESForm**)pRecipes->alloc.data + idx;
        if (ppSlot)
            *ppSlot = apForm;
    }

    TESForm* pTarget = apForm;
    lambda_c5bc5cb9f6b409596c335538c40e21a3 keywordFunctor;
    keywordFunctor.pUnk00 = (void*)this;
    pTarget->keywords.ForEachKeyword(keywordFunctor);
    return true;
}
}   // namespace f4m_140b11c90

// @f4 0x140b11db0
// <lambda_49c371bf69c77c63fe419ae457fd7ee7>::operator()   cookingmenu.cpp:164
namespace f4m_140b11dc0 {
char* BGSKeyword_GetDisplayName(char*);
extern void* imp_stricmp;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void lambda_49c371bf_op_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg2 + 0x8));
    char* result2 = BGSKeyword_GetDisplayName(value1);
    char* value3 = *reinterpret_cast<char**>((arg1 + 0x8));
    char* result4 = BGSKeyword_GetDisplayName(value3);
    reinterpret_cast<void (*)(char*, char*)>(imp_stricmp)(result4, result2);
}
}   // namespace f4m_140b11dc0

// @f4 0x140b11df0
// <lambda_49c371bf69c77c63fe419ae457fd7ee7>::<helper_func_cdecl>   cookingmenu.cpp:166
namespace f4m_140b11e00 {
char* BGSKeyword_GetDisplayName(char*);
extern void* imp_stricmp;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void lambda_49c371bf(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x8));
    char* result2 = BGSKeyword_GetDisplayName(value1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* result4 = BGSKeyword_GetDisplayName(value3);
    reinterpret_cast<void (*)(char*, char*)>(imp_stricmp)(result4, result2);
}
}   // namespace f4m_140b11e00

// @f4 0x140b11e40
// <lambda_67c4a64c0d05ee3ddd027b2d81386c2d>::operator()   cookingmenu.cpp:167
namespace f4m_140b11e50 {
struct NameSource_140b11e50;
const char* TESFullName_GetFullName(NameSource_140b11e50* source);

struct Named_140b11e50 {
    uint8_t pad00[0x60];
    NameSource_140b11e50* source;   // 0x60
};

inline const char* NameOf_140b11e50(const Named_140b11e50* item)
{
    return item ? TESFullName_GetFullName(item->source) : 0;
}

struct NameCompare_140b11e50 {
    int lambda_67c4a64c_op_call(const Named_140b11e50* a, const Named_140b11e50* b) const;
};

int NameCompare_140b11e50::lambda_67c4a64c_op_call(const Named_140b11e50* a, const Named_140b11e50* b) const
{
    const char* nameA = NameOf_140b11e50(a);
    const char* nameB = NameOf_140b11e50(b);
    int result = 0;
    if (nameA && nameB)
        result = _stricmp(nameA, nameB);
    return result;
}
}   // namespace f4m_140b11e50

// @f4 0x140b11eb0
// <lambda_67c4a64c0d05ee3ddd027b2d81386c2d>::<helper_func_cdecl>   cookingmenu.cpp:172
namespace f4m_140b11ec0 {
class TESForm;

class TESFullName
{
public:
	static const char* GetFullName(const TESForm* apForm);
};

struct CookingMenuEntry
{
	char pad00[0x60];
	TESForm* pForm;
};

// src: PC_PDB_2019 0x140b11ec0 (Game/Interface/Menus/CookingMenu.cpp); sorts recipes by display name
int lambda_67c4a64c(const CookingMenuEntry* apObj1, const CookingMenuEntry* apObj2)
{
	const char* pName1 = apObj1 ? TESFullName::GetFullName(apObj1->pForm) : 0;
	const char* pName2 = apObj2 ? TESFullName::GetFullName(apObj2->pForm) : 0;
	return (pName1 && pName2) ? _stricmp(pName1, pName2) : 0;
}
}   // namespace f4m_140b11ec0

// @f4 0x140b11f40
// <lambda_c5bc5cb9f6b409596c335538c40e21a3>::operator()   cookingmenu.cpp:154
namespace f4m_140b11f50 {
void AddUnique_f(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_c5bc5cb9_op_call(char* arg0, char* arg1)
{
    struct Local20 {
        uint64_t f0;
        char* f8;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    out1.f8 = arg1;
    char* value2 = *reinterpret_cast<char**>(value1);
    out1.f0 = 0x0;
    AddUnique_f((value2 + 0x440), &out1);
    return 1;
}
}   // namespace f4m_140b11f50

// @f4 0x140b12060
// <lambda_139aa64f2301610636e3611088f8e106>::operator()   cookingmenu.cpp:286
namespace f4m_140b12070 {
class TESForm;

// src: PC_PDB_2019 (TESFullName::GetFullName)
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apForm);
};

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
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// An entry with its value at 0x08 (16 bytes).
struct ValueEntry
{
    void* pData;
    unsigned int uiValue;   // 0x08
};

// The sorted item: its form, and its entries at 0x18.
struct SortedItem
{
    TESForm* pForm;                    // 0x00
    char cData08[0x18 - 0x08];
    BSTArray<ValueEntry> kEntries;     // 0x18
};

class lambda_139aa64f2301610636e3611088f8e106
{
public:
    int operator()(const SortedItem& arObj1, const SortedItem& arObj2) const;
};

// The lambda in CookingMenu.cpp that orders the entries by their highest value, then by name.
// src: PC_PDB_2019 0x140b12070
int lambda_139aa64f2301610636e3611088f8e106::operator()(const SortedItem& arObj1, const SortedItem& arObj2) const
{
    int iResult = 0;
    unsigned int uiLeft = 0;
    unsigned int uiRight = 0;
    for (BSTArray<ValueEntry>::const_iterator it = arObj1.kEntries.begin(), itEnd = arObj1.kEntries.end(); it != itEnd; ++it)
    {
        const unsigned int uiValue = it->uiValue;
        uiLeft = uiLeft > uiValue ? uiLeft : uiValue;
    }
    for (BSTArray<ValueEntry>::const_iterator it = arObj2.kEntries.begin(), itEnd = arObj2.kEntries.end(); it != itEnd; ++it)
    {
        const unsigned int uiValue = it->uiValue;
        uiRight = uiRight > uiValue ? uiRight : uiValue;
    }
    if (uiLeft < uiRight)
        return -1;
    iResult = uiLeft > uiRight;
    if (iResult == 0)
        return _stricmp(TESFullName::GetFullName(arObj1.pForm), TESFullName::GetFullName(arObj2.pForm));
    return iResult;
}
}   // namespace f4m_140b12070

// @f4 0x140b12770
// <lambda_b31106ee9b2c3575f62a2ce3040c6c60>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b12780 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b31106ee_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12780

// @f4 0x140b127f0
// <lambda_3b0d8ec1e1f1319da2dfcbff0a9822ec>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b12800 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3b0d8ec1_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12800

// @f4 0x140b12870
// <lambda_2e70fc3d1d3dd4aaa07cc4f7527d8d97>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b12880 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2e70fc3d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12880

// @f4 0x140b128f0
// <lambda_394636bec82404e0f3798b09c401a169>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b12900 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_394636be_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12900

// @f4 0x140b12970
// <lambda_11b999de3cca1d25f13a9abe725fb42f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b12980 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_5(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_11b999de_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_5(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12980

// @f4 0x140b12a00
// <lambda_86aa905d483fdb9ea21a82a00ca87703>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b12a10 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b12a10 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b12a10 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b12a10* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140b12a10* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_86aa905d_op_call(void* context, Entry140b12a10** item)
{
    EntryManager140b12a10* manager = DAT_1438ccfd0;
    Entry140b12a10* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b12a10

// @f4 0x140b12a50
// <lambda_86aa905d483fdb9ea21a82a00ca87703>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b12a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_86aa905d(ManagedObject* const& object)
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
}   // namespace f4m_140b12a60

// @f4 0x140b12ab0
// <lambda_2cedf3b0a6546d03f6c1e3b2b245adc0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b12ac0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b12ac0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b12ac0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b12ac0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b12ac0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_2cedf3b0_op_call(void* context, Entry140b12ac0** item)
{
    EntryManager140b12ac0* manager = DAT_1458cd0a0;
    Entry140b12ac0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b12ac0

// @f4 0x140b12b00
// <lambda_2cedf3b0a6546d03f6c1e3b2b245adc0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b12b10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2cedf3b0(ManagedObject* const& object)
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
}   // namespace f4m_140b12b10

// @f4 0x140b12b60
// <lambda_ada9743e775a46a91442baa12ee59fdd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b12b70 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ada9743e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b12b70

// @f4 0x140b12b80
// <lambda_ada9743e775a46a91442baa12ee59fdd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b12b90 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_ada9743e(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b12b90

// @f4 0x140b12bb0
// <lambda_88f9193ef19dcacbd622679b2eb374cc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b12bc0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_88f9193e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b12bc0

// @f4 0x140b12bd0
// <lambda_88f9193ef19dcacbd622679b2eb374cc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b12be0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_88f9193e(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b12be0

// @f4 0x140b12c20
// <lambda_3ee5db9eb2f90eebebe1d72abee9c8c6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b12c30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_3ee5db9e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b12c30

// @f4 0x140b12c40
// <lambda_3ee5db9eb2f90eebebe1d72abee9c8c6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b12c50 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_3ee5db9e(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b12c50

// @f4 0x140b12c90
// AddUnique<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_140b12ca0 {
// src: PC_PDB_2019 0x140b12ca0

class NiAVObject;
class BGSKeyword;

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTTuple<NiAVObject*, BGSKeyword const*> KeywordPair;
typedef BSTArray<KeywordPair, BSTArrayHeapAllocator> KeywordPairArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<KeywordPair, BSTArrayHeapAllocator>(
    KeywordPairArray& arArray, KeywordPair const& arValue);
}   // namespace f4m_140b12ca0

// @f4 0x140b12d50
// ArrayPartitionRecursive<BGSConstructibleObject *,<lambda_67c4a64c0d05ee3ddd027b2d81386c2d>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140b12d60 {
// src: PC_PDB_2019 0x140b12d60

class TESForm;

class TESFullName {
public:
	static const char* GetFullName(const TESForm* apForm);
};

class BGSConstructibleObject {
public:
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
	TESForm* pCreatedItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

struct ConstructibleNameFunctor {
	static const char* GetName(const BGSConstructibleObject* apObject)
	{
		if (apObject) {
			const TESForm* pForm = apObject->pCreatedItem;
			return TESFullName::GetFullName(pForm);
		}
		return 0;
	}

	int operator()(BGSConstructibleObject* apLeft, BGSConstructibleObject* apRight) const
	{
		const char* pcLeft = GetName(apLeft);
		const char* pcRight = GetName(apRight);
		if (pcLeft && pcRight)
			return _stricmp(pcLeft, pcRight);
		return 0;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			T& kLeft = arArray[uiLow];
			T& kRight = arArray[uiHigh];
			T kTemp = kLeft;
			kLeft = kRight;
			kRight = kTemp;
		}
	}
	T& kFirst = arArray[aiLowIndex];
	T& kLast = arArray[uiHigh];
	T kTemp = kFirst;
	kFirst = kLast;
	kLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BGSConstructibleObject*, ConstructibleNameFunctor, BSTArrayHeapAllocator>(BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>&, const ConstructibleNameFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140b12d60

// @f4 0x140b12ea0
// ArrayPartitionRecursive<BSTTuple<NiAVObject *,BGSKeyword const *>,<lambda_49c371bf69c77c63fe419ae457fd7ee7>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140b12eb0 {
// src: PC_PDB_2019 0x140b12eb0

class NiAVObject;

class BGSKeyword {
public:
	const char* GetDisplayName() const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct KeywordNameFunctor {
	int operator()(const BSTTuple<NiAVObject*, const BGSKeyword*>& arLeft, const BSTTuple<NiAVObject*, const BGSKeyword*>& arRight) const
	{
		return _stricmp(arLeft.second->GetDisplayName(), arRight.second->GetDisplayName());
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSTTuple<NiAVObject*, const BGSKeyword*>, KeywordNameFunctor, BSTArrayHeapAllocator>(BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator>&, const KeywordNameFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140b12eb0

// @f4 0x140b12fc0
// ArrayPartitionRecursive<WorkbenchMenuBase::ModChoiceData,<lambda_139aa64f2301610636e3611088f8e106>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140b12fd0 {
// addr: 0x140b12fd0
// src: public PC_PDB_2019 0x140b12fd0 symbol name
// ArrayPartitionRecursive<WorkbenchMenuBase::ModChoiceData,<lambda>,BSTArrayHeapAllocator>

namespace BSTArrayInternal
{
    void SwapElements(void* apA, void* apB, void* apTemp, unsigned int auiSize);
}

struct ModChoiceData_140b12fd0
{
    char data[0x38];
};

struct ModChoiceArray_140b12fd0
{
    ModChoiceData_140b12fd0* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

struct ModChoiceCompare_140b12fd0
{
};

int lambda_139aa64f_op_call(const ModChoiceCompare_140b12fd0* apFunctor, const ModChoiceData_140b12fd0& arLeft, const ModChoiceData_140b12fd0& arRight);

unsigned int ArrayPartitionRecursive_3(ModChoiceArray_140b12fd0& arArray, ModChoiceCompare_140b12fd0& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char temp[0x38];
    unsigned int low = aiLowIndex;
    const ModChoiceData_140b12fd0& pivot = arArray.pData[aiLowIndex];
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && lambda_139aa64f_op_call(&arFunctor, arArray.pData[high], pivot) > 0) {
            --high;
        }
        while (low < high && lambda_139aa64f_op_call(&arFunctor, arArray.pData[low], pivot) <= 0) {
            ++low;
        }
        if (low < high) {
            BSTArrayInternal::SwapElements(&arArray.pData[low], &arArray.pData[high], temp, sizeof(ModChoiceData_140b12fd0));
        }
    }
    BSTArrayInternal::SwapElements(&arArray.pData[aiLowIndex], &arArray.pData[high], temp, sizeof(ModChoiceData_140b12fd0));
    return high;
}
}   // namespace f4m_140b12fd0

// @f4 0x140b130b0
// ArrayQuickSortRecursive<BGSConstructibleObject *,<lambda_67c4a64c0d05ee3ddd027b2d81386c2d>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140b130c0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_2(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_2(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140b130c0

// @f4 0x140b13140
// ArrayQuickSortRecursive<BSTTuple<NiAVObject *,BGSKeyword const *>,<lambda_49c371bf69c77c63fe419ae457fd7ee7>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140b13150 {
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
}   // namespace f4m_140b13150

// @f4 0x140b131d0
// ArrayQuickSortRecursive<WorkbenchMenuBase::ModChoiceData,<lambda_139aa64f2301610636e3611088f8e106>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140b131e0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_3(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_3(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_3(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_3(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140b131e0

// @f4 0x140b13300
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::ConstructItems<WorkbenchMenuBase::ModChoiceData const &>   bstarray.inl:1352
namespace f4m_140b13310 {
class TESForm;
class TESBoundObject;
class BGSPerk;
class BGSConstructibleObject;
namespace BGSMod { namespace Attachment { class Mod; } }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class First, class Second> struct BSTTuple;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        union {
            BGSMod::Attachment::Mod* mod;
            TESBoundObject* object;
        };
        const BGSConstructibleObject* recipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* requiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned> > requiredPerks;
        unsigned char rank;
        unsigned char index;
    };
};

typedef WorkbenchMenuBase::ModChoiceData ModChoice;
extern ModChoice* WorkbenchMenuBase_ModChoiceData_ctor(ModChoice*, const ModChoice&);

template<> template<>
// src: PC_PDB_2019 0x140b13310
void BSTArray<ModChoice>::ConstructItems<const ModChoice&>(unsigned aiStartIndex, unsigned aiCount, const ModChoice& aP0)
{
    ModChoice* next = static_cast<ModChoice*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            WorkbenchMenuBase_ModChoiceData_ctor(next, aP0);
    }
}
}   // namespace f4m_140b13310

// @f4 0x140b13350
// Find<BSTEventSink<TutorialEvent> *,ArrayEqualFunctor<BSTEventSink<TutorialEvent> *,BSTEventSink<TutorialEvent> *>,BSTArrayHeapAllocator,BSTEventSink<TutorialEvent> *>   bstarrayalg.h:197
namespace f4m_140b13360 {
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
}   // namespace f4m_140b13360

// @f4 0x140b133a0
// Find<BSTEventSink<TutorialEvent> *,BSTArrayHeapAllocator,BSTEventSink<TutorialEvent> *>   bstarrayalg.h:220
namespace f4m_140b133b0 {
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
}   // namespace f4m_140b133b0

// @f4 0x140b133f0
// Find<BSTTuple<NiAVObject *,BGSKeyword const *>,ArrayEqualFunctor<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTTuple<NiAVObject *,BGSKeyword const *> >,BSTArrayHeapAllocator,BSTTuple<NiAVObject *,BGSKe   bstarrayalg.h:197
namespace f4m_140b13400 {
struct PairKey_140b13400
{
    uint64_t first;
    uint64_t second;
};

struct PairArray_140b13400
{
    PairKey_140b13400* data;      
    uint64_t unk08;
    uint32_t size;      
};

uint32_t Find_3(PairArray_140b13400* array, const PairKey_140b13400* key, uint32_t startIndex)
{
    uint32_t found = UINT32_MAX;
    uint32_t size = array->size;
    uint32_t index = startIndex;

    if (startIndex < size)
    {
        uint64_t offset = static_cast<uint64_t>(startIndex) << 4;
        do
        {
            if (found != UINT32_MAX)
                break;

            PairKey_140b13400* data = array->data;
            if (data[index].first == key->first && data[index].second == key->second)
                found = index;

            ++index;
            offset += 0x10;
        } while (index < size);
    }

    return found;
}
}   // namespace f4m_140b13400

// @f4 0x140b13440
// Find<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator,BSTTuple<NiAVObject *,BGSKeyword const *> >   bstarrayalg.h:220
namespace f4m_140b13450 {
struct PairKey_140b13450 {
    void* first;   
    void* second;  
};

struct PairArray_140b13450 {
    PairKey_140b13450* items;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t size;       
};

uint32_t Find_4(PairArray_140b13450* array, const PairKey_140b13450* key)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < array->size && found == UINT32_MAX; ++index)
    {
        if (array->items[index].first == key->first && array->items[index].second == key->second)
            found = index;
    }
    return found;
}
}   // namespace f4m_140b13450

// @f4 0x140b13490
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::ForEach<<lambda_a56343be926347fb7db98628a45fd6f6> >   bstarray.h:700
namespace f4m_140b134a0 {
struct Pair {
    uint64_t a;
    uint64_t b;
};

struct PairArray {
    Pair* items;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

int lambda_a56343be_op_call(void* self, Pair* p);

int BSTArray_ForEach(PairArray* arr, void* self)
{
    Pair* end = nullptr;
    Pair* it = nullptr;
    if (arr->count != 0) {
        it = arr->items;
        end = it + arr->count;
    }
    int result = 1;
    while (it != end) {
        Pair tmp = *it;
        result = lambda_a56343be_op_call(self, &tmp);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140b134a0

// @f4 0x140b13520
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::ForEach<<lambda_df302c8ab21c3a0d5279477b6d8e7533> >   bstarray.h:700
namespace f4m_140b13530 {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t lambda_df302c8a_op_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_2(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_2(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_df302c8a_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b13530

// @f4 0x140b135b0
// TESDataHandler::ForEachFormOfType<<lambda_2dae0f163b8e0a6e6b77813aa1a949e3> >   tesdatahandler.h:413
namespace f4m_140b135c0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_2dae0f16_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_2dae0f16_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140b135c0

// @f4 0x140b13710
// BGSTypedKeywordValueArray<9>::ForEachKeyword<<lambda_c5bc5cb9f6b409596c335538c40e21a3> >   bgskeyword.h:463
namespace f4m_140b13720 {
// The vftable of BSTArrayBase::IAllocatorFunctor.
extern char DAT_142c496c8[];

class BGSKeyword {
public:
    enum KeywordType : int;
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, unsigned short value);
};

class TESForm;

// One element of a typed keyword array: the keyword's value.
typedef unsigned short BGSTypedKeywordValue;

// The typed keyword array being enumerated.  src: PC_PDB_2019 0x140b13720
struct BGSTypedKeywordValueArray9 {
    const BGSTypedKeywordValue* pArray;
    uint32_t uiSize;

    void ForEachKeyword(const struct lambda_c5bc5cb9f6b409596c335538c40e21a3& aFunc) const;
};

// An entry of the collected keyword list.  src: reasoned name
struct KeywordEntry {
    TESForm* form;
    BGSKeyword* keyword;
};

// A heap-allocated array whose element count lives in its BSTArrayBase tail.
struct KeywordArray : BSTArrayHeapAllocator, BSTArrayBase {};

// The object the enumeration feeds.  src: reasoned name
struct CookingTarget {
    char reserved[0x440];
    KeywordArray keywordArray;
};

// The enumeration callback and its captured target.  src: PC_PDB_2019 0x140b13720
struct lambda_c5bc5cb9f6b409596c335538c40e21a3 {
    CookingTarget** target;
};

// src: PC_PDB_2019 0x140b13720
void BGSTypedKeywordValueArray9::ForEachKeyword(const lambda_c5bc5cb9f6b409596c335538c40e21a3& aFunc) const {
    const BGSTypedKeywordValueArray9* self = this;
    for (uint32_t i = 0; i < self->uiSize; ++i) {
        BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(9), self->pArray[i]);

        KeywordArray* array = &(*aFunc.target)->keywordArray;
        void* baseVtable = DAT_142c496c8;
        uint32_t count = array->size;
        uint32_t found = static_cast<uint32_t>(-1);
        uint32_t k = 0;
        for (; k < count && found == static_cast<uint32_t>(-1); ++k) {
            KeywordEntry* entry = static_cast<KeywordEntry*>(array->data) + k;
            if (entry->form == nullptr && entry->keyword == keyword)
                found = k;
        }
        if (found == static_cast<uint32_t>(-1)) {
            uint32_t index;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
                index = array->AddUninitialized(allocator, array->capacity, sizeof(KeywordEntry));
                *(void**)(&allocator) = baseVtable;
            }
            if (index != static_cast<uint32_t>(-1)) {
                KeywordEntry* slot = static_cast<KeywordEntry*>(array->data) + index;
                if (slot != nullptr) {
                    slot->form = nullptr;
                    slot->keyword = keyword;
                }
            }
        }
    }
}
}   // namespace f4m_140b13720

// @f4 0x140b13820
// IsInArray<BSTEventSink<TutorialEvent> *,ArrayEqualFunctor<BSTEventSink<TutorialEvent> *,BSTEventSink<TutorialEvent> *>,BSTArrayHeapAllocator,BSTEventSink<TutorialEvent> *>   bstarrayalg.h:305
namespace f4m_140b13830 {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TutorialEvent>*, BSTEventSink<TutorialEvent>*>: tells whether two items are the same.
struct BSTEventSinkTutorialEventEqualFunctor {
    bool operator()(const BSTEventSinkTutorialEvent* a, const BSTEventSinkTutorialEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkTutorialEventPtrArray& array, BSTEventSinkTutorialEvent*& key, BSTEventSinkTutorialEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTutorialEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b13830

// @f4 0x140b13880
// IsInArray<BSTEventSink<TutorialEvent> *,BSTArrayHeapAllocator,BSTEventSink<TutorialEvent> *>   bstarrayalg.h:310
namespace f4m_140b13890 {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkTutorialEventPtrArray& array, BSTEventSinkTutorialEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTutorialEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b13890

// @f4 0x140b138f0
// QuickSort<BGSConstructibleObject *,<lambda_67c4a64c0d05ee3ddd027b2d81386c2d>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140b13900 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_2(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_2(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_2(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_2(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_2(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140b13900

// @f4 0x140b13970
// QuickSort<BSTTuple<NiAVObject *,BGSKeyword const *>,<lambda_49c371bf69c77c63fe419ae457fd7ee7>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140b13980 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_2(CountedList* list, void* key) {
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
}   // namespace f4m_140b13980

// @f4 0x140b139f0
// QuickSort<WorkbenchMenuBase::ModChoiceData,<lambda_139aa64f2301610636e3611088f8e106>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140b13a00 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_3(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_3(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_3(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_3(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_3(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_3(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140b13a00

// @f4 0x140b13a70
// BSVisit::TraverseScenegraphGeometries<<lambda_d922b7522bc8fdf1a5a85d751d13e2fb> >   bsnodevisitation.h:165
namespace f4m_140b13a80 {
struct Node_140b13a80;
struct Leaf_140b13a80;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140b13a80 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140b13a80* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140b13a80* AsLeaf();
};

struct Node_140b13a80 {
    uint8_t unk00[0x128];
    Object_140b13a80** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_d922b752_op_call(void* visitor, Leaf_140b13a80* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_140b13a80* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140b13a80* leaf = object->AsLeaf()) {
            result = lambda_d922b752_op_call(visitor, leaf);
        } else if (Node_140b13a80* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140b13a80* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140b13a80

// @f4 0x140b13b30
// BSTArray<BGSConstructibleObject *,BSTArrayHeapAllocator>::BSTArray<BGSConstructibleObject *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b13b40 {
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
}   // namespace f4m_140b13b40

// @f4 0x140b13c20
// TMenuFactory<CookingMenu,&g_pCookingMenuNameA>::TMenuFactory<CookingMenu,&g_pCookingMenuNameA>   tmenufactory.h:39
namespace f4m_140b13c30 {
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

// Registers the CookingMenu creator with the UI, creating the UI on first use.  src: STRING "CookingMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "CookingMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140b13c30

// @f4 0x140b13c80
// TutorialEvent::TutorialEvent   ui.h:100
namespace f4m_140b13c90 {
void BSFixedString_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* TutorialEvent_ctor(char* p0, void* p1, char* p2)
{
    BSFixedString_ctor(p0);
    *reinterpret_cast<char**>((p0 + 0x8)) = p2;
    return p0;
}
}   // namespace f4m_140b13c90

// @f4 0x140b13cb0
// BSTArray<BGSConstructibleObject *,BSTArrayHeapAllocator>::~BSTArray<BGSConstructibleObject *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b13cc0 {
struct BGSConstructibleObject;  // BGSConstructibleObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>
struct BGSConstructibleObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSConstructibleObjectPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b13cc0

// @f4 0x140b13f20
// CookingMenu::`scalar deleting destructor'
namespace f4m_140b13f30 {
extern "C" void CookingMenu_dtor(void *obj);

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
    void *CookingMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::CookingMenu_scalar_deleting_destructor(unsigned int flag)
{
    CookingMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b13f30

// @f4 0x140b13f60
// WorkbenchMenuBase::ModChoiceData::`scalar deleting destructor'
namespace f4m_140b13f70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void WorkbenchMenuBase_ModChoiceData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* WorkbenchMenuBase_ModChoiceData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    WorkbenchMenuBase_ModChoiceData_dtor(apArg1, apArg2);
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
}   // namespace f4m_140b13f70

// @f4 0x140b13fc0
// BSTArray<BSTEventSink<TutorialEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b13fd0 {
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
}   // namespace f4m_140b13fd0

// @f4 0x140b14020
// BSTArray<BGSConstructibleObject *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b14030 {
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
}   // namespace f4m_140b14030

// @f4 0x140b14080
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b14090 {
// BSTTuple<NiAVObject*,BGSKeyword*>
struct BSTTupleNiAVObjectBGSKeyword {
    BSTTupleNiAVObjectBGSKeyword(const BSTTupleNiAVObjectBGSKeyword& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleNiAVObjectBGSKeyword& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleNiAVObjectBGSKeywordArray::Add(const BSTTupleNiAVObjectBGSKeyword& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleNiAVObjectBGSKeyword));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleNiAVObjectBGSKeyword*>(data)[index]) BSTTupleNiAVObjectBGSKeyword(item);
    }
    return index;
}
}   // namespace f4m_140b14090

// @f4 0x140b140f0
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b14100 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor(void* a_elem, const void* a_src);

struct Functor_140b14100 {
    void* vftable;
    void* m_allocator;
};

struct Array_140b14100 {
    uint8_t* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t BSTArray_Add_3(Array_140b14100* a_this, const void* a_src) {
    Functor_140b14100 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o10, &functor, a_this->m_o08, 0x38);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        uint8_t* elem = a_this->m_o00 + (static_cast<uint64_t>(idx) * 0x38);
        if (elem) {
            WorkbenchMenuBase_ModChoiceData_ctor(elem, a_src);
        }
    }
    return idx;
}
}   // namespace f4m_140b14100

// @f4 0x140b14170
// BSTArray<BSTEventSink<TutorialEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b14180 {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTutorialEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTutorialEvent*));
}
}   // namespace f4m_140b14180

// @f4 0x140b141b0
// BSTArray<BGSConstructibleObject *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b141c0 {
struct BGSConstructibleObject;  // BGSConstructibleObject

// BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>
struct BGSConstructibleObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSConstructibleObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSConstructibleObject*));
}
}   // namespace f4m_140b141c0

// @f4 0x140b141f0
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b14200 {
struct BSTTupleNiAVObjectBGSKeyword;  // BSTTuple<NiAVObject*,BGSKeyword*>

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiAVObjectBGSKeywordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<NiAVObject*,BGSKeyword*>) */);
}
}   // namespace f4m_140b14200

// @f4 0x140b14230
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b14240 {
struct WorkbenchMenuBase_ModChoiceData;  // WorkbenchMenuBase::ModChoiceData

// BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>
struct WorkbenchMenuBase_ModChoiceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t WorkbenchMenuBase_ModChoiceDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(WorkbenchMenuBase::ModChoiceData) */);
}
}   // namespace f4m_140b14240

// @f4 0x140b14270
// BSTArray<BSTEventSink<TutorialEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b14280 {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTutorialEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b14280

// @f4 0x140b142a0
// BSTArray<BGSConstructibleObject *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b142b0 {
struct BGSConstructibleObject;  // BGSConstructibleObject

// BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>
struct BGSConstructibleObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSConstructibleObjectPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b142b0

// @f4 0x140b142d0
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b142e0 {
struct BSTTupleNiAVObjectBGSKeyword;  // BSTTuple<NiAVObject*,BGSKeyword*>

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleNiAVObjectBGSKeywordArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b142e0

// @f4 0x140b14300
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b14310 {
extern "C" void WorkbenchMenuBase_ModChoiceData_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                WorkbenchMenuBase_ModChoiceData_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140b14310

// @f4 0x140b14470
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b14480 {
// The same machine code as BSTArray<BSPathingStart,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x1411f5480); the declarations below are named after that copy's types.

// BSPathingStart (56 bytes)
struct BSPathingStart {
    // BSPathingStart::~BSPathingStart  // src: modding community (Buffout 4 PDB)
    void WorkbenchMenuBase_ModChoiceData_dtor();

    uint8_t bytes[56];
};

// BSTArray<BSPathingStart, BSTArrayHeapAllocator>
struct BSPathingStartArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingStartArray::BSTArray_DestructItems(uint32_t start, uint32_t count)
{
    BSPathingStart* item = &static_cast<BSPathingStart*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->WorkbenchMenuBase_ModChoiceData_dtor();
        ++item;
    }
}
}   // namespace f4m_140b14480

// @f4 0x140b144b0
// ExamineMenu::HandleEvent   examinemenu.h:128
namespace f4m_140b144c0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x100];
    Base m_base;
};

void ExamineMenu_HandleEvent(Obj* self) { self->m_base.target(); }
}   // namespace f4m_140b144c0

// @f4 0x140b144c0
// WorkbenchMenuBase::HandleEvent   workbenchmenubase.h:105
namespace f4m_140b144d0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x100];
    Base m_base;
};

void WorkbenchMenuBase_HandleEvent(Obj* self) { self->m_base.target(); }
}   // namespace f4m_140b144d0

// @f4 0x140b144d0
// BSTArray<BSTEventSink<TutorialEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b144e0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140b144e0

// @f4 0x140b14500
// BSTEventSource<TutorialEvent>::Notify   bstevent.h:207
namespace f4m_140b14510 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b14510Functor {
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
        Unknown140b14510Functor functor;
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

class UnknownEvent140b14510;
class Unknown140b14510;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b14510 {
public:
    virtual ~UnknownSink140b14510();
    virtual int ProcessEvent(const UnknownEvent140b14510* event, Unknown140b14510* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b14510 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b14510*> sinks;
    BSTArray<UnknownSink140b14510*> pendingRegisters;
    BSTArray<UnknownSink140b14510*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140b14510* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b14510::BSTEventSource_Notify(const UnknownEvent140b14510* event)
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
}   // namespace f4m_140b14510

// @f4 0x140b14810
// ExamineMenu::QIgnoreRank   examinemenu.h:267
namespace f4m_140b14820 {
class CookingMenu;

bool ExamineMenu_QIgnoreRank(const CookingMenu*)
{
    return false;
}
}   // namespace f4m_140b14820

// @f4 0x140b14820
// WorkbenchMenuBase::QWorkbenchRef   workbenchmenubase.h:161
namespace f4m_140b14830 {
struct Obj {
    char m_pad_0x0[0x2f8];
    void* m_value;
};

void* WorkbenchMenuBase_QWorkbenchRef(Obj* self) { return self->m_value; }
}   // namespace f4m_140b14830

// @f4 0x140b14830
// ExamineMenu::QueueItemHighlight   examinemenu.h:242
namespace f4m_140b14840 {
// src: REASONED sets the field to the observed constant.
void SetByteAt558To1(uint8_t* fields) {
    fields[1368] = 0x1;
}
}   // namespace f4m_140b14840

// @f4 0x140b14840
// BSTArray<BSTEventSink<TutorialEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140b14850 {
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
}   // namespace f4m_140b14850

// @f4 0x140b148d0
// ExamineMenu::ShouldInitToFirstMod   examinemenu.h:269
namespace f4m_140b148e0 {
class CookingMenu;

bool ExamineMenu_ShouldInitToFirstMod(const CookingMenu*)
{
    return true;
}
}   // namespace f4m_140b148e0

// @f4 0x140b148e0
// BSTArray<BGSConstructibleObject *,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140b148f0 {
// name: copy of 0x1401e1040 (name_review): distinct name

// src: reasoned name (swaps two elements of a pointer array held by a container)
void SwapPointerArraySlots_140b148f0(void* container, uint32_t indexA, uint32_t indexB)
{
    void** items = *static_cast<void***>(container);
    void** slotA = &items[indexA];
    void** slotB = &items[indexB];
    void* a = *slotA;
    void* b = *slotB;
    *slotA = b;
    *slotB = a;
}
}   // namespace f4m_140b148f0

// @f4 0x140b14900
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140b14910 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_140b14910

// @f4 0x140b14940
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140b14950 {
extern "C" void BSTArrayInternal_SwapElements(void* a, void* b, void* temp, uint32_t size);

struct Container
{
    void* m_pData;   // 0x00
};

void BSTArray_Swap_2(Container* self, uint32_t a2, uint32_t a3)
{
    char* base = (char*)self->m_pData;
    uint8_t buffer[0x38];
    BSTArrayInternal_SwapElements(base + 0x38 * (int64_t)a2, base + 0x38 * (int64_t)a3, buffer, 0x38);
}
}   // namespace f4m_140b14950

// @f4 0x140b14990
// BSTArrayInternal::SwapItems<BSTTuple<NiAVObject *,BGSKeyword const *>,16>::Swap   bstarray.inl:1231
namespace f4m_140b149a0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace f4m_140b149a0

// @f4 0x140b149b0
// BSTArrayInternal::SwapItems<WorkbenchMenuBase::ModChoiceData,56>::Swap   bstarray.inl:1231
namespace f4m_140b149c0 {
void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls BSTArrayInternal_SwapElements for 0x38-byte items with a one-item scratch buffer on the stack.
void BSTArrayInternal_SwapItems_Swap_2(void* target, void* source)
{
    char scratch[0x38];
    BSTArrayInternal_SwapElements(target, source, scratch, 0x38);
}
}   // namespace f4m_140b149c0

// @f4 0x142a83350
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a83360 {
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
}   // namespace f4m_142a83360

// @f4 0x142a83380
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a83390 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a83390

// @f4 0x142a83390
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a833a0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a833a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a833a0

// @f4 0x142a833e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a833f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a833f0

// @f4 0x142a833f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a83400 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a83400

// @f4 0x142a83400
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a83410 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a83410

// @f4 0x142a83410
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a83420 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a83420

// @f4 0x142a83420
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a83430 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a83430

// @f4 0x142a83430
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a83440 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a83440

// @f4 0x142a83450
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a83460 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a83460

// @f4 0x142a83470
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a83480 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a83480

// @f4 0x142a83480
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a83490 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a83490

// @f4 0x142a834a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a834b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a834b0

// @f4 0x142a834c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a834d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a834d0

// @f4 0x142a834e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a834f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a834f0

// @f4 0x142a83500
// `dynamic initializer for 'g_CookingMenuFactory''   cookingmenu.cpp:28
namespace f4m_142a83510 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu();

void init_g_CookingMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "CookingMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a83510

// @f4 0x142a83540
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a83550 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a67174;
extern float DAT_145a67178;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a67174 = fBS2HkScaleSC_f;
    DAT_145a67178 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a83550

// @f4 0x142a83570
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a83580 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a67164;
extern float DAT_145a67168;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a67164 = fHk2BSScaleSC;
    DAT_145a67168 = fHk2BSScaleSC;
}
}   // namespace f4m_142a83580

// @f4 0x142bcbe50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcbe60 {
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
void DestroyNiPtrArray_142bcbe60() {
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
}   // namespace f4m_142bcbe60

// @f4 0x142bcbeb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcbec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcbec0

// @f4 0x142bcbec0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcbed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcbed0

// @f4 0x142bcbed0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bcbee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcbee0

// @f4 0x142bcbee0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcbef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bcbef0

// @f4 0x142bcbef0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bcbf00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bcbf00
