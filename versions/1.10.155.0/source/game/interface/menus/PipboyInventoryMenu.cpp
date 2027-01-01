#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <utility>

// @f4 0x140b8d4e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b8d4f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b8d4f0

// @f4 0x140b8d530
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b8d540 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b8d540 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b8d540 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b8d540* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b8d540* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140b8d540** item)
{
    EntryManager140b8d540* manager = DAT_1458cd0a0;
    Entry140b8d540* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b8d540

// @f4 0x140b8d580
// PipboyInventoryMenu::PipboyInventoryMenu   pipboyinventorymenu.cpp:121
namespace f4m_140b8d590 {
extern char DAT_142d22780;

struct VtableObject {
    void* vtable;
};

void PipboySubMenu_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PipboyInventoryMenu_ctor(VtableObject* object)
{
    PipboySubMenu_ctor(object);
    object->vtable = &DAT_142d22780;
    return object;
}
}   // namespace f4m_140b8d590

// @f4 0x140b8e380
// PipboyInventoryMenu::UpdateItem3D   pipboyinventorymenu.cpp:153
namespace f4m_140b8e390 {
// addr: 0x140b8e390
// src: public symbol name, PC_PDB_2019 0x140b8e390
// PipboyInventoryMenu::UpdateItem3D

struct PipboyObject_140b8e390;
struct BSFixedString_140b8e390;
struct BGSInventoryInterface_140b8e390;
struct Inventory3DManager_140b8e390;

// scatter table lookup on the pipboy object
extern "C" void* PipboyObject_GetPrimitiveMember(PipboyObject_140b8e390* owner, const uint64_t& key);

struct Iter_140b8e390
{
    PipboyObject_140b8e390** p;
    Iter_140b8e390(PipboyObject_140b8e390** q) : p(q) {}
    Iter_140b8e390(uint32_t n, PipboyObject_140b8e390** q) : p(!n ? 0 : q + n) {}
    ~Iter_140b8e390() {}
    bool operator!=(const Iter_140b8e390& o) const { return p != o.p; }
    Iter_140b8e390& operator++() { ++p; return *this; }
    PipboyObject_140b8e390* operator*() const { return *p; }
};

struct ObjectArray_140b8e390 {
    PipboyObject_140b8e390** data;
    uint64_t capacity;
    uint32_t size;
};

struct PipboyDataManager_140b8e390 {
    uint8_t pad000[0x4a8];
    ObjectArray_140b8e390 inventoryObjects;
};

struct TESForm_140b8e390 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BGSInventoryItem_140b8e390 {
    TESForm_140b8e390* object;
};

struct InterfaceOwner_140b8e390 {
    uint8_t pad00[0x40];
    uint8_t inventory3D[1];
};

struct PipboyInventoryMenu_140b8e390 {
    uint8_t pad00[0x18];
    void PipboyInventoryMenu_UpdateItem3D(uint32_t aSelectedIndex);
};

// BGSInventoryInterface::RequestInventoryItem
extern "C" const BGSInventoryItem_140b8e390* BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface_140b8e390* self, const uint32_t& handle);
// PipboyInventoryMenu::LoadCurrentItem3D
extern "C" void PipboyInventoryMenu_LoadCurrentItem3D(PipboyInventoryMenu_140b8e390* self, const PipboyObject_140b8e390* item);
// InterfaceStrings::QInventoryMenu
extern "C" const BSFixedString_140b8e390& InterfaceStrings_QInventoryMenu();
// Inventory3DManager::DisableRendering
extern "C" void Inventory3DManager_DisableRendering(Inventory3DManager_140b8e390* self, const BSFixedString_140b8e390& reason);

extern PipboyDataManager_140b8e390* DAT_1458d0af0;
extern BGSInventoryInterface_140b8e390* DAT_1458d4980;
extern InterfaceOwner_140b8e390* DAT_1459d9dd0;
extern uint64_t PipboyInventoryData_HandleIDKeySC;

void PipboyInventoryMenu_140b8e390::PipboyInventoryMenu_UpdateItem3D(uint32_t aSelectedIndex)
{
    PipboyObject_140b8e390* obj = 0;
    uint32_t index = 0;
    PipboyDataManager_140b8e390* mgr = DAT_1458d0af0;
    for (Iter_140b8e390 it(!mgr->inventoryObjects.size ? 0 : mgr->inventoryObjects.data); it != Iter_140b8e390(mgr->inventoryObjects.size, mgr->inventoryObjects.data); ++it) {
        if (index == aSelectedIndex) {
            obj = *it;
            break;
        }
        ++index;
    }
    const BGSInventoryItem_140b8e390* item = 0;
    if (obj) {
        uint32_t handle = *(uint32_t*)((uint8_t*)PipboyObject_GetPrimitiveMember(obj, PipboyInventoryData_HandleIDKeySC) + 0x18);
        item = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, handle);
    }
    if (item && item->object->formType != 0x1d)
        PipboyInventoryMenu_LoadCurrentItem3D(this, obj);
    else {
        Inventory3DManager_140b8e390* manager = (Inventory3DManager_140b8e390*)DAT_1459d9dd0->inventory3D;
        Inventory3DManager_DisableRendering(manager, InterfaceStrings_QInventoryMenu());
    }
}
}   // namespace f4m_140b8e390

// @f4 0x140b8e460
// PipboyInventoryMenu::OnSelectItem   pipboyinventorymenu.cpp:424
namespace f4m_140b8e470 {
extern void* DAT_1459da218;

uint32_t PipboyInventoryMenu_DoSelectItem();
void PlayerControls_DoAction(void*, int, int);
void UIUtils_PlayPipboySound(const char*);

void PipboyInventoryMenu_OnSelectItem()
{
    if (PipboyInventoryMenu_DoSelectItem() != 0) {
        PlayerControls_DoAction(DAT_1459da218, 132, 2);
        UIUtils_PlayPipboySound("UIPipBoyOKPress");
    }
}
}   // namespace f4m_140b8e470

// @f4 0x140b8e910
// PipboyInventoryMenu::OnNewTab   pipboyinventorymenu.cpp:594
namespace f4m_140b8e920 {
extern uint32_t DAT_145a6809c;

void PipboyInventoryMenu_UpdatePageFilter(void*);
void PipboyInventoryMenu_UpdateStoredSelections(void*);
void PipboyInventoryMenu_SetItemSortingForTab(void*);

void PipboyInventoryMenu_OnNewTab(void* object, uint32_t value)
{
    DAT_145a6809c = value;
    PipboyInventoryMenu_UpdatePageFilter(object);
    PipboyInventoryMenu_SetItemSortingForTab(object);
    PipboyInventoryMenu_UpdateStoredSelections(object);
}
}   // namespace f4m_140b8e920

// @f4 0x140b8e940
// PipboyInventoryMenu::DisableItem3D   pipboyinventorymenu.cpp:603
namespace f4m_140b8e950 {
struct EventSink;

// Singleton whose event source sits at 0x40.
struct EventHub
{
    uint8_t header[0x40];
    uint8_t source[0x8];  // 0x40
};

extern EventHub* DAT_1459d9dd0;

EventSink* InterfaceStrings_QInventoryMenu();
void Inventory3DManager_DisableRendering(void* source, EventSink* sink);

// Registers the sink with the hub's event source.
void PipboyInventoryMenu_DisableItem3D()
{
    EventHub* hub = DAT_1459d9dd0;
    Inventory3DManager_DisableRendering(hub->source, InterfaceStrings_QInventoryMenu());
}
}   // namespace f4m_140b8e950

// @f4 0x140b8e970
// PipboyInventoryMenu::EnableItem3D   pipboyinventorymenu.cpp:714
namespace f4m_140b8e980 {
char* InterfaceStrings_QInventoryMenu();
void Inventory3DManager_EnableRendering(char*, char*);
extern char* DAT_1459d9dd0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyInventoryMenu_EnableItem3D()
{
    char* value1 = DAT_1459d9dd0;
    char* result2 = InterfaceStrings_QInventoryMenu();
    Inventory3DManager_EnableRendering((value1 + 0x40), result2);
}
}   // namespace f4m_140b8e980

// @f4 0x140b8e9a0
// PipboyInventoryMenu::GetTabByFilter   pipboyinventorymenu.cpp:611
namespace f4m_140b8e9b0 {
extern uint32_t TabFiltersC[7];

int PipboyInventoryMenu_GetTabByFilter(void* self, uint32_t key)
{
    int found = -1;
    uint32_t i = 0;
    do
    {
        if (i >= 7) break;
        if (TabFiltersC[i] == key) found = i;
        ++i;
    } while (found == -1);
    return found;
}
}   // namespace f4m_140b8e9b0

// @f4 0x140b8eaf0
// PipboyInventoryMenu::ClearStoredSelections   pipboyinventorymenu.cpp:584
namespace f4m_140b8eb00 {
extern uint64_t DAT_143781470;
extern uint64_t DAT_143781478;
extern uint64_t DAT_143781480;
extern uint32_t DAT_143781488;
extern uint32_t DAT_145a6809c;

void PipboyInventoryMenu_ClearStoredSelections()
{
    DAT_143781470 = 0xffffffffffffffffull;
    DAT_143781478 = 0xffffffffffffffffull;
    DAT_143781480 = 0xffffffffffffffffull;
    DAT_143781488 = 0xffffffff;
    DAT_145a6809c = 0;
}
}   // namespace f4m_140b8eb00

// @f4 0x140b8eec0
// PipboyInventoryMenu::HandleInventoryUpdate   pipboyinventorymenu.cpp:625
namespace f4m_140b8eed0 {
// The engine's global object; the member at +0x300 is the one this code drives.
// src: reasoned name
struct EngineObject
{
    uint8_t m_unknown000[0x300];
    void* m_pSubsystem;     // +0x300
};

extern "C" EngineObject* pPlayer;

extern "C" uint16_t AIProcess_GetAll3DUpdateFlags(void* subsystem);
extern "C" void AIProcess_Set3DUpdateFlag(void* subsystem, uint32_t mode);
extern "C" void AIProcess_Update3dModel(void* subsystem, EngineObject* owner, bool flag);

// Flushes the subsystem when it still has pending work.  src: reasoned name
void PipboyInventoryMenu_HandleInventoryUpdate()
{
    void* subsystem = pPlayer->m_pSubsystem;
    if (AIProcess_GetAll3DUpdateFlags(subsystem) == 0)
        return;

    AIProcess_Set3DUpdateFlag(pPlayer->m_pSubsystem, 0x10);
    AIProcess_Update3dModel(pPlayer->m_pSubsystem, pPlayer, true);
}
}   // namespace f4m_140b8eed0

// @f4 0x140b8ef20
// PipboyInventoryMenu::SetQuickkey   pipboyinventorymenu.cpp:635
namespace f4m_140b8ef30 {
// src: reasoned names for the inventory data and primitive values
template <class T>
class PipboyPrimitiveValue {
public:
    std::aligned_storage<0x18, 8>::type valueMetadata;
    T value;
};

class BSFixedString;

class PipboyObject {
public:
    template <class T>
    const T* GetMember(const BSFixedString& key) const;

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key) const;
};

class PipboyArray {
public:
    uint32_t GetSize() const;

    std::aligned_storage<0x18, 8>::type valueMetadata;
    PipboyPrimitiveValue<uint32_t>** elements;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        explicit const_iterator(const T* entry) : entry(entry) {}
        bool operator!=(const const_iterator& other) const { return entry != other.entry; }
        const_iterator& operator++() { ++entry; return *this; }
        const T& operator*() const { return *entry; }

    private:
        const T* entry;
    };

    const_iterator begin() const
    {
        return const_iterator(this->size == 0 ? nullptr : static_cast<const T*>(this->data));
    }

    const_iterator end() const
    {
        return const_iterator(this->size == 0 ? nullptr : static_cast<const T*>(this->data) + this->size);
    }
};

class PipboyDataManager {
public:
    std::aligned_storage<0x4a8, 8>::type precedingData;
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> inventoryItems;
};

class InventoryInterface {
public:
    class Handle {
    public:
        uint32_t id;
    };
};

class FavoritesManager {
public:
    void SetQuickkeyItem(const InventoryInterface::Handle& item,
                         const BSTArray<uint32_t, BSTArrayHeapAllocator>& stacks, int quickkey);
    void QueueBufferedGeometry(int quickkey);
};

namespace UIUtils {
void PlayPipboySound(const char* eventName);
}

extern PipboyDataManager* DAT_1458d0af0;
extern FavoritesManager* DAT_145a5fc90;
extern const BSFixedString PipboyInventoryData_HandleIDKeySC;
extern const BSFixedString PipboyInventoryData_StackIDKeySC;
extern const BSFixedString PipboyInventoryData_FavoriteKeySC;

void InventoryInterface_Handle_ctor(InventoryInterface::Handle* handle, const uint32_t& id);
void InventoryInterface_Handle_dtor(InventoryInterface::Handle* handle);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator*, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator*, uint32_t count, uint32_t frontCount,
                  uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class PipboyInventoryMenu {
public:
    void SetQuickkey(int aSelectedIndex, int aQuickkeyIndex);
};

// src: PC_PDB_2019 0x140b8ef30
void PipboyInventoryMenu::SetQuickkey(int aSelectedIndex, int aQuickkeyIndex)
{
    const auto& items = DAT_1458d0af0->inventoryItems;
    int index = 0;
    for (auto entry = items.begin();
         entry != items.end();
         ++index, ++entry) {
        if (index != aSelectedIndex)
            continue;

        const PipboyObject* item = *entry;
        if (!item)
            return;

        uint32_t handleID = item->GetPrimitiveMember<uint32_t>(PipboyInventoryData_HandleIDKeySC)->value;
        const PipboyArray* stacks = item->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
        BSTArray<uint32_t, BSTArrayHeapAllocator> stackArray;
        BSTArrayHeapAllocator_ctor(&stackArray);
        BSTArrayBase_ctor(&stackArray);
        if (stackArray.data) {
            stackArray.Deallocate();
            stackArray.size = 0;
        }

        const uint32_t count = stacks->GetSize();
        if (count == 0 || count == stackArray.size || count <= stackArray.capacity ||
            (stackArray.capacity == 0 ? BSTArrayHeapAllocator_Allocate(&stackArray, count, sizeof(uint32_t))
                                      : BSTArrayHeapAllocator_Reallocate(&stackArray, count, stackArray.size, 0, 0,
                                                     sizeof(uint32_t)))) {
            stackArray.size = count;
        }

        for (uint32_t stackIndex = 0; stackIndex < stacks->GetSize(); ++stackIndex) {
            const PipboyPrimitiveValue<uint32_t>* stack = stacks->elements[stackIndex];
            if (stack)
                static_cast<uint32_t*>(stackArray.data)[stackIndex] = stack->value;
        }

        const PipboyPrimitiveValue<int>* quickkey = item->GetPrimitiveMember<int>(PipboyInventoryData_FavoriteKeySC);
        int newQuickkey = aQuickkeyIndex;
        if (quickkey)
            newQuickkey = quickkey->value == aQuickkeyIndex ? -2 : aQuickkeyIndex;

        InventoryInterface::Handle handle;
        InventoryInterface_Handle_ctor(&handle, handleID);
        DAT_145a5fc90->SetQuickkeyItem(handle, stackArray, newQuickkey);
        InventoryInterface_Handle_dtor(&handle);
        DAT_145a5fc90->QueueBufferedGeometry(aQuickkeyIndex);
        UIUtils::PlayPipboySound("UIPipBoyFavoriteMenuAssign");

        if (stackArray.data) {
            stackArray.Deallocate();
            stackArray.size = 0;
        }
        BSTArrayBase_dtor(&stackArray);
        BSTArrayHeapAllocator_dtor(&stackArray);
        return;
    }
}
}   // namespace f4m_140b8ef30

// @f4 0x140b8f130
// PipboyInventoryMenu::ToggleComponentFavorite   pipboyinventorymenu.cpp:662
namespace f4m_140b8f140 {
char* TESForm_GetFormByNumericID();
void FavoritesManager_ToggleComponentFavorite(char*, char*);
void UIUtils_PlayPipboySound(const char*);
extern char* DAT_145a5fc90;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyInventoryMenu_ToggleComponentFavorite()
{
    char* result1 = TESForm_GetFormByNumericID();
    if (result1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((result1 + 0x1A));
        if (value2 == 8) {
            char* value3 = DAT_145a5fc90;
            FavoritesManager_ToggleComponentFavorite(value3, result1);
            UIUtils_PlayPipboySound("UIPipBoyFavoriteMenuAssign");
        }
        return;
    }
}
}   // namespace f4m_140b8f140

// @f4 0x140b8f170
// PipboyInventoryMenu::UpdateConditionalDataEntry   pipboyinventorymenu.cpp:397
namespace f4m_140b8f180 {
class BSFixedStringCS { public: void* pData; };
namespace Scaleform { namespace GFx { class Value; } }

class PipboyValue
{
public:
    virtual ~PipboyValue();
    char pad[16];
};

template <typename T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T value;
};

class PipboyObject : public PipboyValue
{
public:
    template <typename T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& aKey) const;
};

class PipboySubMenu
{
public:
    template <typename T, typename U>
    static void UpdateSimpleDataEntry(PipboyObject* apDataSource, const BSFixedString& aKeyToUse,
                                      const BSFixedStringCS& aScaleformKeyToUse, Scaleform::GFx::Value& rValueToModify);
    static void UpdateCSStringDataEntryIfPresent(const PipboyObject* apDataSource, const BSFixedString& aKeyToUse,
                                                 const BSFixedStringCS& aScaleformKeyToUse, Scaleform::GFx::Value& rValueToModify);
};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    static void UpdateConditionalDataEntry(const PipboyObject* apDataSource, const BSFixedString& aKeyOfType,
                                           const BSFixedString& aKeyToUse, const BSFixedStringCS& aScaleformKeyToUse,
                                           Scaleform::GFx::Value& rValueToModify);
};

// src: PC_PDB_2019 0x140b8f180
void PipboyInventoryMenu::UpdateConditionalDataEntry(const PipboyObject* apDataSource, const BSFixedString& aKeyOfType,
                                                     const BSFixedString& aKeyToUse,
                                                     const BSFixedStringCS& aScaleformKeyToUse,
                                                     Scaleform::GFx::Value& rValueToModify)
{
    switch (apDataSource->GetPrimitiveMember<unsigned int>(aKeyOfType)->value) {
    case 0:
        UpdateSimpleDataEntry<long, int>(const_cast<PipboyObject*>(apDataSource), aKeyToUse, aScaleformKeyToUse, rValueToModify);
        break;
    case 1:
        UpdateCSStringDataEntryIfPresent(apDataSource, aKeyToUse, aScaleformKeyToUse, rValueToModify);
        break;
    case 2:
        UpdateSimpleDataEntry<double, float>(const_cast<PipboyObject*>(apDataSource), aKeyToUse, aScaleformKeyToUse, rValueToModify);
        break;
    }
}
}   // namespace f4m_140b8f180

// @f4 0x140b8f510
// PipboyInventoryMenu::SortItems   pipboyinventorymenu.cpp:485
namespace f4m_140b8f520 {
extern "C" char* DAT_1458d0af0;
extern "C" char DAT_140000000[];

extern "C" int PipboyInventoryData_QCurrentSort(char* ctx);
extern "C" void PipboyInventoryData_SortItems(char* ctx, int index);

void PipboyInventoryMenu_SortItems(uint32_t arg)
{
    int result = PipboyInventoryData_QCurrentSort(DAT_1458d0af0 + 0x358);
    uint32_t bits = *(uint32_t*)(DAT_140000000 + (size_t)arg * 4 + 0x2d22928);
    int index = result;
    do {
        index = (index < 6) ? index + 1 : 0;
    } while ((bits & (1u << index)) == 0);
    PipboyInventoryData_SortItems(DAT_1458d0af0 + 0x358, index);
    *(uint32_t*)(DAT_140000000 + (size_t)arg * 4 + 0x5a68080) = (uint32_t)index;
}
}   // namespace f4m_140b8f520

// @f4 0x140b8f5a0
// PipboyInventoryMenu::PopulateItemcard   pipboyinventorymenu.cpp:170
namespace f4m_140b8f5b0 {
struct FixedString { const char* text; };
struct MovieValue;
struct MovieInterface { void* dispatch; void* movie; };
struct MovieValue {
    MovieInterface* objectInterface;
    enum Kind { Undefined, Boolean = 2, Int = 3, String = 6, UInt = 4, Number = 5, Display = 10, Managed = 0x40, Mask = 0x8f } type;
    union { void* object; bool boolean; const char* text; double number; uint32_t integer; } data;
    void* auxiliary;
    MovieValue() : objectInterface(0), type(Undefined) {}
    MovieValue(double number) : objectInterface(0), type(Number) { data.number = number; }
    MovieValue(uint32_t number) : objectInterface(0), type(UInt) { data.integer = number; }
    MovieValue(bool value) : objectInterface(0), type(Boolean) { data.boolean = value; }
    MovieValue(int value) : objectInterface(0), type(Int) { data.integer = value; }
    MovieValue(const char* value) : objectInterface(0), type(String) { data.text = value; }
    bool IsManaged() const { return (type & Managed) != 0; }
    bool IsDisplay() const { return (type & Mask) == Display; }
    void Release();
    void Set(FixedString& name, MovieValue& input);
    bool Read(const char* name, MovieValue& output);
    void ClearElements();
    void Append(MovieValue& item);
};
const char* BSFixedStringCS_QString(FixedString*);
void Value_ObjectInterface_SetMember(MovieInterface*, void*, const char*, MovieValue*, bool);
bool Value_ObjectInterface_GetMember(MovieInterface*, void*, const char*, MovieValue*, bool);
void Value_ObjectInterface_ObjectRelease(MovieInterface*, MovieValue*, void*);
void Value_ObjectInterface_RemoveElements(MovieInterface*, void*, unsigned, int);
void Value_ObjectInterface_PushBack(MovieInterface*, void*, MovieValue*);
void GFx_Movie_CreateObject(void*, MovieValue*, const char*, MovieValue*, unsigned);
void GFx_Movie_CreateArray(void*, MovieValue*);

inline void MovieValue::Release() {
    if (IsManaged()) {
        Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
        objectInterface = 0;
    }
    type = Undefined;
}
inline void MovieValue::Set(FixedString& name, MovieValue& input) {
    const char* text = BSFixedStringCS_QString(&name);
    Value_ObjectInterface_SetMember(objectInterface, data.object, text, &input, IsDisplay());
}
inline bool MovieValue::Read(const char* name, MovieValue& output) {
    return Value_ObjectInterface_GetMember(objectInterface, data.object, name, &output, IsDisplay());
}
inline void MovieValue::ClearElements() { Value_ObjectInterface_RemoveElements(objectInterface, data.object, 0, -1); }
inline void MovieValue::Append(MovieValue& item) { Value_ObjectInterface_PushBack(objectInterface, data.object, &item); }

struct PipValue {
    void* dispatch;
    uint32_t id, flags;
    void* owner;
    union { float floating; uint32_t integer; bool boolean; int32_t signedInteger; FixedString string; } data;
};
struct PipCollection;
struct PipObject;
struct HashEntry { FixedString key; PipValue* value; HashEntry* next; };
void BSCRC32_GenerateCRC(uint32_t*, const char*, unsigned);
struct PipObject {
    PipValue base;
    uint32_t freeCount, capacity;
    uint32_t count, freeIndex;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;

    HashEntry* Find(const FixedString& key) const {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key.text, 0);
        HashEntry* found = 0;
        if (entries) {
            HashEntry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.text == key.text) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry) break;
                } while (entry != sentinel);
            }
        }
        return found;
    }
    PipValue* Get(const FixedString& key) const {
        PipValue* value = 0;
        HashEntry* entry = Find(key);
        if (entry) value = entry->value;
        return value;
    }
};
struct PipCollection {
    void* dispatch;
    uint64_t id, owner;
    union { PipObject** objects; PipCollection** groups; } children;
};

void Value_ObjectInterface_ObjectAddRef(MovieInterface*, MovieValue*, void*);
void Scaleform_RefCountImpl_AddRef(void*);
void GFx_Movie_Release(void*);
bool Value_ObjectInterface_HasMember(MovieInterface*, void*, const char*, bool);
PipCollection* PipboyObject_GetMember(PipObject*, FixedString*);
unsigned PipboyArray_GetSize(PipCollection*);
void PipboySubMenu_UpdateCSStringDataEntry(PipObject*, FixedString*, FixedString*, MovieValue*);
void PipboySubMenu_UpdateCSStringDataEntryIfPresent(PipObject*, FixedString*, FixedString*, MovieValue*);
FixedString* BSFixedStringCS_ctor(FixedString*, const FixedString*);
FixedString* BSFixedStringCS_ctor_2(FixedString*, const FixedString*);
void BSFixedStringCS_dtor(FixedString*);
extern FixedString PipboyInventoryMenu_ScaleformTextKeySC;
extern FixedString PipboyInventoryMenu_ScaleformCountKeySC;
extern FixedString PipboyInventoryMenu_ScaleformTaggedForSearchKeySC;
extern FixedString PipboyInventoryMenu_ScaleformDifferenceKeySC;
extern FixedString PipboyInventoryMenu_ScaleformDiffRatingKeySC;
extern FixedString PipboyInventoryMenu_ScaleformDurationKeySC;
extern FixedString PipboyInventoryMenu_ScaleformValueKeySC;
extern FixedString PipboyInventoryMenu_ScaleformPrecisionKeySC;
extern FixedString PipboyInventoryMenu_ScaleformDamageTypeKeySC;
extern FixedString PipboyInventoryMenu_ScaleformComponentsKeySC;
extern FixedString PipboyInventoryMenu_ScaleformShowAsPercentKeySC;
extern FixedString PipboyInventoryMenu_ScaleformScaleWithDurationKeySC;
extern FixedString PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC;
extern FixedString PipboyInventoryData_TextKeySC;
extern FixedString PipboyInventoryData_CountKeySC;
extern FixedString PipboyInventoryData_TaggedForSearchKeySC;
extern FixedString PipboyInventoryData_ItemCardInfoKeySC;
extern FixedString PipboyInventoryData_DifferenceKeySC;
extern FixedString PipboyInventoryData_DiffRatingKeySC;
extern FixedString PipboyInventoryData_DurationKeySC;
extern FixedString PipboyInventoryData_ValueKeySC;
extern FixedString PipboyInventoryData_PrecisionKeySC;
extern FixedString PipboyInventoryData_DamageTypeKeySC;
extern FixedString PipboyInventoryData_ComponentsKeySC;
extern FixedString PipboyInventoryData_ValueTypeKeySC;
extern FixedString PipboyInventoryData_ShowAsPercentKeySC;
extern FixedString PipboyInventoryData_ScaleWithDurationKeySC;
extern FixedString PipboyInventoryData_ShowAsDescriptionKeySC;

template<class T>
inline void SetProperty(MovieValue& object, FixedString& key, T input) {
    MovieValue value(input);
    object.Set(key, value);
    value.Release();
}

struct ItemView;
void PipboyInventoryMenu_PopulateItemcard(ItemView* view, PipObject* info, MovieValue* output) {
    void* movie = output->objectInterface->movie;
    if (movie) Scaleform_RefCountImpl_AddRef(movie);
    MovieValue array;
    array.type = output->type;
    array.data = output->data;
    array.auxiliary = output->auxiliary;
    if (array.IsManaged()) {
        array.objectInterface = output->objectInterface;
        Value_ObjectInterface_ObjectAddRef(array.objectInterface, &array, array.data.object);
    }
    array.ClearElements();
    if (info) {
        PipCollection* entries = PipboyObject_GetMember(info, &PipboyInventoryData_ItemCardInfoKeySC);
        PipCollection* components = PipboyObject_GetMember(info, &PipboyInventoryData_ComponentsKeySC);
        if (components) {
            MovieValue group;
            if (output->Read(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformComponentsKeySC), group))
                group.ClearElements();
            else
                GFx_Movie_CreateArray(movie, &group);
            for (unsigned i = 0; i < PipboyArray_GetSize(components); ++i) {
                PipObject* record = components->children.objects[i];
                MovieValue item;
                GFx_Movie_CreateObject(movie, &item, 0, 0, 0);
                {
                    FixedString label, copy;
                    BSFixedStringCS_ctor(&label, &record->Get(PipboyInventoryData_TextKeySC)->data.string);
                    const char* text = BSFixedStringCS_QString(BSFixedStringCS_ctor_2(&copy, &label));
                    MovieValue labelValue(text);
                    item.Set(PipboyInventoryMenu_ScaleformTextKeySC, labelValue);
                    labelValue.Release();
                    BSFixedStringCS_dtor(&copy);
                    BSFixedStringCS_dtor(&label);
                }
                if (PipValue* property = record->Get(PipboyInventoryData_CountKeySC))
                    SetProperty(item, PipboyInventoryMenu_ScaleformCountKeySC, property->data.integer);
                if (PipValue* property = record->Get(PipboyInventoryData_TaggedForSearchKeySC))
                    SetProperty(item, PipboyInventoryMenu_ScaleformTaggedForSearchKeySC, property->data.boolean);

                group.Append(item);
                item.Release();
            }
            const char* groupName = BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformComponentsKeySC);
            if (Value_ObjectInterface_HasMember(output->objectInterface, output->data.object, groupName, output->IsDisplay()))
                output->Set(PipboyInventoryMenu_ScaleformComponentsKeySC, group);
            else {
                MovieValue item;
                GFx_Movie_CreateObject(movie, &item, 0, 0, 0);
                SetProperty(item, PipboyInventoryMenu_ScaleformDifferenceKeySC, 0.0);
                SetProperty(item, PipboyInventoryMenu_ScaleformTextKeySC, "");
                SetProperty(item, PipboyInventoryMenu_ScaleformValueKeySC, "");
                array.Append(item);
                item.Set(PipboyInventoryMenu_ScaleformComponentsKeySC, group);
                item.Release();
            }
            group.Release();
        }
        for (unsigned i = 0; i < PipboyArray_GetSize(entries); ++i) {
            PipObject* record = entries->children.objects[i];
            MovieValue item;
            GFx_Movie_CreateObject(movie, &item, 0, 0, 0);
            if (PipValue* property = record->Get(PipboyInventoryData_DamageTypeKeySC))
                SetProperty(item, PipboyInventoryMenu_ScaleformDamageTypeKeySC, property->data.integer);
            if (PipValue* property = record->Get(PipboyInventoryData_PrecisionKeySC))
                SetProperty(item, PipboyInventoryMenu_ScaleformPrecisionKeySC, property->data.integer);
            if (PipValue* property = record->Get(PipboyInventoryData_DurationKeySC))
                SetProperty(item, PipboyInventoryMenu_ScaleformDurationKeySC, property->data.floating);
            if (PipValue* property = record->Get(PipboyInventoryData_ShowAsPercentKeySC))
                SetProperty(item, PipboyInventoryMenu_ScaleformShowAsPercentKeySC, property->data.boolean);
            if (PipValue* property = record->Get(PipboyInventoryData_ScaleWithDurationKeySC))
                SetProperty(item, PipboyInventoryMenu_ScaleformScaleWithDurationKeySC, property->data.boolean);
            if (PipValue* property = record->Get(PipboyInventoryData_ShowAsDescriptionKeySC))
                SetProperty(item, PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC, property->data.boolean);

            SetProperty(item, PipboyInventoryMenu_ScaleformDifferenceKeySC, record->Get(PipboyInventoryData_DifferenceKeySC)->data.floating);
            SetProperty(item, PipboyInventoryMenu_ScaleformDiffRatingKeySC, record->Get(PipboyInventoryData_DiffRatingKeySC)->data.signedInteger);
            switch (record->Get(PipboyInventoryData_ValueTypeKeySC)->data.signedInteger) {
            case 0: SetProperty(item, PipboyInventoryMenu_ScaleformValueKeySC, record->Get(PipboyInventoryData_ValueKeySC)->data.signedInteger); break;
            case 1: PipboySubMenu_UpdateCSStringDataEntryIfPresent(record, &PipboyInventoryData_ValueKeySC, &PipboyInventoryMenu_ScaleformValueKeySC, &item); break;
            case 2: SetProperty(item, PipboyInventoryMenu_ScaleformValueKeySC, record->Get(PipboyInventoryData_ValueKeySC)->data.floating); break;
            }
            PipboySubMenu_UpdateCSStringDataEntry(record, &PipboyInventoryData_TextKeySC, &PipboyInventoryMenu_ScaleformTextKeySC, &item);
            array.Append(item);
            item.Release();
        }
    }
    array.Release();
    if (movie) GFx_Movie_Release(movie);
}
}   // namespace f4m_140b8f5b0

// @f4 0x140b907c0
// PipboyInventoryMenu::DoSelectItem   pipboyinventorymenu.cpp:435
namespace f4m_140b907d0 {
enum MEM_CONTEXT
{
    MEM_CONTEXT_PIPBOY = 0x42
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PC_PDB_2019 constructor and the thread memory context it preserves
class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previous;
    }

private:
    MEM_CONTEXT previous;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed) throw();

    inline unsigned int HashKey(uint64_t key)
    {
        unsigned int crc;
        GenerateCRC(crc, key, 0);
        return crc;
    }
}

// src: PC_PDB_2019 symbols for the inventory menu
class PipboyInventoryMenu
{
public:
    static void UseItem(unsigned int itemId, unsigned int stackId, bool& bupdate, bool& bsuccess) throw();

private:
    static int UseSelectedStack(unsigned int itemId, unsigned int stackId)
    {
        bool bupdate = false;
        bool bsuccess;
        UseItem(itemId, stackId, bupdate, bsuccess);
        return bupdate;
    }

    int DoSelectItem(int aiSelectedIndex);
};

// src: RTTI and member access in the inventory selection routine
class PipboyValue
{
public:
    virtual ~PipboyValue();


    PipboyValue* parent;
    uint64_t id;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T value;
};

class PipboyArray : public PipboyValue
{
public:
    BSTArrayHeapAllocator elements;
};

struct InventoryMember
{
    uint64_t key;
    PipboyValue* value;
    InventoryMember* next;
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const uint64_t& key) const
    {
        T* value = 0;
        InventoryMember* entry = FindMember(key, BSCRC32::HashKey(key));
        if (entry)
            value = static_cast<T*>(entry->value);
        return value;
    }

private:
    InventoryMember* FindMember(const uint64_t& key, unsigned int crc) const
    {
        if (!entries)
            return 0;

        InventoryMember* entry = &entries[static_cast<size_t>(capacity - 1) & static_cast<size_t>(crc)];
        if (!entry || !entry->next)
            return 0;

        InventoryMember* found = 0;
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }

    uint64_t memberStorage;
    uint32_t memberFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    InventoryMember* sentinel;
    void* allocator;
    InventoryMember* entries;
};

class InventoryObjectArray : private BSTArrayHeapAllocator, private BSTArrayBase
{
public:
    const PipboyObject* At(int selectedIndex) const
    {
        int index = 0;
        for (Iterator it = GetIterator(0); it != GetIterator(size); ++it)
        {
            if (index == selectedIndex)
                return *it;
            ++index;
        }
        return 0;
    }

private:
    class Iterator
    {
    public:
        explicit Iterator(PipboyObject* const* entry = 0) : entry(entry) {}

        bool operator!=(const Iterator& rhs) const { return entry != rhs.entry; }
        PipboyObject* operator*() const { return *entry; }
        void operator++() { ++entry; }

    private:
        PipboyObject* const* entry;
    };

    Iterator GetIterator(unsigned int index) const
    {
        if (size == 0)
            return Iterator();
        return Iterator(static_cast<PipboyObject* const*>(data) + index);
    }
};

class PipboyDataManager
{
public:
    std::aligned_storage<0x4a8, 8>::type dataGroups;
    InventoryObjectArray sortedItems;
};

extern PipboyDataManager* DAT_1458d0af0;
extern uint64_t PipboyInventoryData_HandleIDKeySC;
extern uint64_t PipboyInventoryData_StackIDKeySC;

// src: PC_PDB_2019 0x140b907d0
int PipboyInventoryMenu::DoSelectItem(int aiSelectedIndex)
{
    AutoMemContext memoryContext(MEM_CONTEXT_PIPBOY);
    const PipboyObject* item = DAT_1458d0af0->sortedItems.At(aiSelectedIndex);

    unsigned int itemId = item->GetMember<PipboyPrimitiveValue<unsigned int> >(PipboyInventoryData_HandleIDKeySC)->value;
    const PipboyArray* stacks = item->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
    const PipboyPrimitiveValue<unsigned int>* stack =
        static_cast<PipboyPrimitiveValue<unsigned int>* const*>(stacks->elements.data)[0];

    return UseSelectedStack(itemId, stack->value);
}
}   // namespace f4m_140b907d0

// @f4 0x140b90b50
// PipboyInventoryMenu::PlayHolotape   pipboyinventorymenu.cpp:758
namespace f4m_140b90b60 {
struct GlobalState_140b959f0;

extern void* pPlayer;
extern GlobalState_140b959f0* DAT_1459d9dd0;

bool PlayerCharacter_IsHolotapePlaying(void* manager, int arg);
void PlayerCharacter_PauseHolotape(void* manager, int arg);
void PlayerCharacter_StopHolotape(void* manager, int arg);
void PlayerCharacter_PlayHoloTapeSound(void* manager, int arg);
void PipboyManager_PlayPipboyLoadHolotapeAnim(void* manager, void* object, bool flag);

struct Manager_140b90b60 {
    uint8_t unk000[0xa40];
    void* current;    
};

void PipboyInventoryMenu_PlayHolotape(void* object)
{
    Manager_140b90b60* manager = (Manager_140b90b60*)pPlayer;
    void* current = manager->current;

    if (current == object) {
        if (PlayerCharacter_IsHolotapePlaying(manager, 0)) {
            manager = (Manager_140b90b60*)pPlayer;
            if (object == manager->current) {
                PlayerCharacter_PauseHolotape(manager, 0);
                return;
            }
            PlayerCharacter_StopHolotape(manager, 0);
            ((Manager_140b90b60*)pPlayer)->current = 0;
            return;
        }
        PipboyManager_PlayPipboyLoadHolotapeAnim(DAT_1459d9dd0, object, true);
        return;
    }

    if (current) {
        PlayerCharacter_PlayHoloTapeSound(manager, 0);
        PlayerCharacter_StopHolotape(pPlayer, 0);
    }
    PipboyManager_PlayPipboyLoadHolotapeAnim(DAT_1459d9dd0, object, false);
    ((Manager_140b90b60*)pPlayer)->current = object;
}
}   // namespace f4m_140b90b60

// @f4 0x140b90c10
// PipboyInventoryMenu::ShouldLoadItem3D   pipboyinventorymenu.cpp:676
namespace f4m_140b90c20 {
class BSFixedString;
template<class T> class PipboyPrimitiveValue {
public:
    const T& GetValue() const { return *reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + 0x18); }
};
class PipboyObject {
public:
    template<class T> const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString&) const;
};
class TESBoundObject {
public:
    unsigned char FormType() const { return *(reinterpret_cast<const unsigned char*>(this) + 0x1a); }
};
class BGSInventoryItem {
public:
    TESBoundObject* object;
};
class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned&) const;
};
extern "C" BSFixedString PipboyInventoryData_HandleIDKeySC;
extern "C" BGSInventoryInterface* DAT_1458d4980;
class PipboyInventoryMenu {
    bool ShouldLoadItem3D(const PipboyObject* item);
};

// src: PC_PDB_2019 0x140b90c20
bool PipboyInventoryMenu::ShouldLoadItem3D(const PipboyObject* item)
{
    if (item) {
        const unsigned handle = item->GetPrimitiveMember<unsigned>(PipboyInventoryData_HandleIDKeySC)->GetValue();
        const BGSInventoryItem* entry = DAT_1458d4980->RequestInventoryItem(handle);
        return entry && entry->object->FormType() != 0x1d;
    }
    return false;
}
}   // namespace f4m_140b90c20

// @f4 0x140b90c70
// PipboyInventoryMenu::LoadCurrentItem3D   pipboyinventorymenu.cpp:690
namespace f4m_140b90c80 {
class BSFixedString {
public:
    const char* data() const { return pData; }
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed);
}

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T Value;
};

class PipboyArray : public PipboyValue {
public:
    const PipboyValue* operator[](unsigned int index) const { return pValues[index]; }

private:
    PipboyValue** pValues;
};

class PipboyMemberTable {
    struct Entry {
        BSFixedString Key;
        PipboyValue* Value;
        Entry* pNext;
    };

    const Entry* Find(const BSFixedString& key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.data()), 0);
        const Entry* match = nullptr;
        if (pEntries) {
            const Entry* entry = &pEntries[crc & (Capacity - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pSentinel);
            }
        }
        return match;
    }

    unsigned char TableState[0xc];
    unsigned int Capacity;
    unsigned char AllocatorState[8];
    const Entry* pSentinel;
    unsigned char PoolState[8];
    Entry* pEntries;

public:
    template <class T>
    bool GetAt(const BSFixedString& key, const T*& value) const {
        if (const Entry* entry = Find(key)) {
            value = static_cast<const T*>(entry->Value);
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    const T* GetMember(const BSFixedString& name) const {
        const T* value = nullptr;
        MemberMap.GetAt(name, value);
        return value;
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const {
        return GetMember<PipboyPrimitiveValue<T>>(name);
    }

private:
    PipboyMemberTable MemberMap;
};

class TESForm;
class ExtraDataList;

class BGSInventoryItem {
public:
    const ExtraDataList* GetExtraDataAt(unsigned int index) const;
    TESForm* pObject;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};

class Inventory3DManager {
public:
    void StoreModelXRotation();
    void EnableRendering(const BSFixedString& menu);
    void DisableRendering(const BSFixedString& menu);
    void LoadInventoryItem(TESForm* form, const ExtraDataList* extra, unsigned int count);
};

class PipboyManager {
    unsigned char MenuState[0x40];

public:
    Inventory3DManager Inventory3D;
};

namespace InterfaceStrings {
const BSFixedString& QInventoryMenu();
}

extern "C" BGSInventoryInterface* DAT_1458d4980;
extern "C" PipboyManager* DAT_1459d9dd0;
extern "C" const BSFixedString PipboyInventoryData_HandleIDKeySC;
extern "C" const BSFixedString PipboyInventoryData_StackIDKeySC;
extern "C" const BSFixedString PipboyInventoryData_CountKeySC;

class PipboyInventoryMenu {
    void LoadCurrentItem3D(const PipboyObject* apItemDataEntry);
};

// src: PC_PDB_2019 0x140b90c80
void PipboyInventoryMenu::LoadCurrentItem3D(const PipboyObject* apItemDataEntry) {
    const unsigned int handleID = apItemDataEntry->GetPrimitiveMember<unsigned int>(PipboyInventoryData_HandleIDKeySC)->Value;
    const PipboyArray* stacks = apItemDataEntry->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
    const unsigned int stackIndex = static_cast<const PipboyPrimitiveValue<unsigned int>*>((*stacks)[0])->Value;
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(handleID);
    const PipboyPrimitiveValue<unsigned int>* count = apItemDataEntry->GetPrimitiveMember<unsigned int>(PipboyInventoryData_CountKeySC);
    if (item && item->GetExtraDataAt(stackIndex)) {
        DAT_1459d9dd0->Inventory3D.StoreModelXRotation();
        PipboyManager* manager = DAT_1459d9dd0;
        manager->Inventory3D.EnableRendering(InterfaceStrings::QInventoryMenu());
        const unsigned int itemCount = count->Value;
        TESForm* form = item->pObject;
        manager = DAT_1459d9dd0;
        const ExtraDataList* extra = item->GetExtraDataAt(stackIndex);
        manager->Inventory3D.LoadInventoryItem(form, extra, itemCount);
    } else {
        Inventory3DManager& preview = DAT_1459d9dd0->Inventory3D;
        preview.DisableRendering(InterfaceStrings::QInventoryMenu());
    }
}
}   // namespace f4m_140b90c80

// @f4 0x140b90e90
// <lambda_94c163eacabe57f30507c707067d584b>::operator()   aiprocess.h:1380
namespace f4m_140b90ea0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_94c163ea_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140b90ea0

// @f4 0x140b90ec0
// <lambda_566e73e7ec1529863c61d2ac10dd8126>::operator()   aiprocess.h:1395
namespace f4m_140b90ed0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_566e73e7_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140b90ed0

// @f4 0x140b90f00
// <lambda_c639966502b398458f90bbf651365b72>::operator()   pipboyinventorymenu.cpp:281
namespace f4m_140b90f10 {
struct FixedString
{
    const char* data;
};

struct MovieInterface;

struct MovieValue
{
    enum Type
    {
        UnsignedInteger = 4,
        String = 6,
        DisplayObject = 10,
        Managed = 0x40,
        TypeMask = 0x8f
    };

    MovieInterface* objectInterface;
    uint32_t type;
    union
    {
        void* object;
        const char* string;
        uint32_t integer;
        bool boolean;
        double number;
    } data;
    void* binding;

    bool IsDisplayObject() const
    {
        return (type & TypeMask) == DisplayObject;
    }
};

struct ArgumentValue
{
    unsigned char valueHeader[0x18];
    union
    {
        int32_t integer;
        bool boolean;
        float number;
        FixedString string;
        struct ArgumentTable** children;
    } data;
};

struct ArgumentEntry
{
    const char* key;
    ArgumentValue* value;
    ArgumentEntry* next;
};

struct ArgumentTable
{
    unsigned char tableHeader[0x20];
    uint32_t size;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t freeHint;
    ArgumentEntry* sentinel;
    void* allocator;
    ArgumentEntry* entries;

    ArgumentValue* Find(const char* const& key, uint32_t& hash) const;
    ArgumentEntry* FindEntry(const char* key, uint32_t hash) const;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, bool ignoreCase);

inline ArgumentValue* ArgumentTable::Find(const char* const& key, uint32_t& hash) const
{
    ArgumentValue* result=0;
    BSCRC32_GenerateCRC(&hash,key,false);
    ArgumentEntry* entry=FindEntry(key,hash);
    if(entry) result=entry->value;
    return result;
}

inline ArgumentEntry* ArgumentTable::FindEntry(const char* key, uint32_t hash) const
{
    ArgumentEntry* found=0;
    if(entries) {
        ArgumentEntry* entry=entries+(static_cast<size_t>(capacity-1)&hash);
        if(entry && entry->next) {
            do {
                if(entry->key==key) { found=entry; break; }
                entry=entry->next;
            } while(entry && entry!=sentinel);
        }
    }
    return found;
}

struct Movie;
struct MovieOwner
{
    Movie* movie;
};

struct ResponseTransport;
struct ResponseState
{
    ResponseTransport* transport;
    void* binding;
    void* handler;
};

struct BindingRequest
{
    MovieOwner* owner;
    ResponseState* response;

    int* insertIndex;
    MovieValue* items;

    uint32_t lambda_c6399665_op_call(ArgumentTable* arguments);
};

extern FixedString PipboyInventoryData_FavoriteKeySC;
extern FixedString PipboyInventoryData_TextKeySC;
extern FixedString PipboyInventoryData_CountKeySC;
extern FixedString PipboyInventoryData_FavoriteIconTypeKeySC;
extern FixedString PipboyInventoryMenu_ScaleformTextKeySC;
extern FixedString PipboyInventoryMenu_ScaleformCountKeySC;
extern FixedString PipboyInventoryMenu_ScaleformFavIconTypeKeySC;
extern FixedString PipboyInventoryData_FilterFlagKeySC;
extern FixedString PipboyInventoryData_ItemCardInfoKeySC;
extern FixedString PipboyInventoryData_DamageTypeKeySC;
extern FixedString PipboyInventoryMenu_ScaleformAmmoTextKeySC;
extern FixedString PipboyInventoryData_ValueTypeKeySC;
extern FixedString PipboyInventoryData_ValueKeySC;
extern FixedString PipboyInventoryMenu_ScaleformAmmoCountKeySC;

void GFx_Movie_CreateObject(Movie* movie, MovieValue* result, const char* className,
                   const MovieValue* arguments, uint32_t argumentCount);
FixedString* BSFixedStringCS_ctor(FixedString* destination, const FixedString* source);
FixedString* BSFixedStringCS_ctor_2(FixedString* destination, FixedString* source);
void BSFixedStringCS_dtor(FixedString* string);
const char* BSFixedStringCS_QString(const FixedString* string);
bool Value_ObjectInterface_SetMember(MovieInterface* objectInterface, void* object, const char* name,
                   MovieValue* value, bool displayObject);
void Value_ObjectInterface_ObjectRelease(MovieInterface* objectInterface, MovieValue* value, void* object);
ArgumentValue* PipboyObject_GetMember_2(ArgumentTable* table, const FixedString* key);
ArgumentValue* PipboyObject_GetMember(ArgumentTable* table, const FixedString* key);
uint32_t PipboyArray_GetSize(ArgumentValue* list);
void PipboySubMenu_UpdateCSStringDataEntry(ArgumentTable* table, const FixedString* source, const FixedString* destination,
                   MovieValue* value);
void Value_ObjectInterface_SetElement(ResponseTransport* transport, void* handler, int32_t requestID, MovieValue* value);

inline void SetMember(const MovieValue& object, const FixedString& member, MovieValue& result)
{
    const char* name = BSFixedStringCS_QString(&member);
    Value_ObjectInterface_SetMember(object.objectInterface, object.data.object, name, &result, object.IsDisplayObject());
}

inline void ReleaseManaged(MovieValue& value)
{
    if (static_cast<uint8_t>(value.type >> 6) & 1)
        Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data.object);
}


void PipboySubMenu_UpdateCSStringDataEntryIfPresent(ArgumentTable*,const FixedString*,const FixedString*,MovieValue*);
unsigned PipboyValue_GetId(ArgumentTable*);
void Value_ObjectInterface_ObjectAddRef(MovieInterface*,MovieValue*,void*);
bool Value_ObjectInterface_Invoke(MovieInterface*,void*,MovieValue*,const char*,MovieValue*,size_t,bool);
extern FixedString PipboyInventoryData_FormIDKeySC;
extern FixedString PipboyInventoryData_EquipStateKeySC;
extern FixedString PipboyInventoryData_CanFavoriteKeySC;
extern FixedString PipboyInventoryData_IsLegendaryKeySC;
extern FixedString PipboyInventoryData_TaggedForSearchKeySC;
extern FixedString PipboyInventoryMenu_ScaleformFormIDKeySC;
extern FixedString PipboyInventoryMenu_ScaleformEquipStateKeySC;
extern FixedString PipboyInventoryMenu_ScaleformFilterFlagKeySC;
extern FixedString PipboyInventoryMenu_ScaleformCanFavoriteKeySC;
extern FixedString PipboyInventoryMenu_ScaleformIsLegendaryKeySC;
extern FixedString PipboyInventoryMenu_ScaleformTaggedForSearchKeySC;
extern FixedString PipboyInventoryMenu_ScaleformNodeIDKeySC;
extern FixedString PipboyInventoryMenu_ScaleformFavoriteKeySC;

uint32_t BindingRequest::lambda_c6399665_op_call(ArgumentTable* arguments)
{
    MovieValue value;
    MovieValue item;
    item.objectInterface=0;
    item.type=0;
    GFx_Movie_CreateObject(owner->movie,&item,0,0,0);
    uint32_t hash;
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_FormIDKeySC.data, hash);
        uint32_t field=argument->data.integer;
        value.objectInterface=0;
        value.data.integer=field;
        value.type=3;
        SetMember(item,PipboyInventoryMenu_ScaleformFormIDKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_CountKeySC.data, hash);
        uint32_t field=argument->data.integer;
        value.objectInterface=0;
        value.data.integer=field;
        value.type=4;
        SetMember(item,PipboyInventoryMenu_ScaleformCountKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_EquipStateKeySC.data, hash);
        uint32_t field=argument->data.integer;
        value.objectInterface=0;
        value.data.integer=field;
        value.type=4;
        SetMember(item,PipboyInventoryMenu_ScaleformEquipStateKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_FilterFlagKeySC.data, hash);
        uint32_t field=argument->data.integer;
        value.objectInterface=0;
        value.data.integer=field;
        value.type=4;
        SetMember(item,PipboyInventoryMenu_ScaleformFilterFlagKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_CanFavoriteKeySC.data, hash);
        bool field=argument->data.boolean;
        value.objectInterface=0;
        value.data.boolean=field;
        value.type=2;
        SetMember(item,PipboyInventoryMenu_ScaleformCanFavoriteKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_IsLegendaryKeySC.data, hash);
        bool field=argument->data.boolean;
        value.objectInterface=0;
        value.data.boolean=field;
        value.type=2;
        SetMember(item,PipboyInventoryMenu_ScaleformIsLegendaryKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_TaggedForSearchKeySC.data, hash);
        bool field=argument->data.boolean;
        value.objectInterface=0;
        value.data.boolean=field;
        value.type=2;
        SetMember(item,PipboyInventoryMenu_ScaleformTaggedForSearchKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* nameArgument = arguments->Find(PipboyInventoryData_TextKeySC.data, hash);
        FixedString nameCopy;
        FixedString name;
        BSFixedStringCS_ctor(&nameCopy, &nameArgument->data.string);
        FixedString* nameSource = BSFixedStringCS_ctor_2(&name, &nameCopy);
        MovieValue nameValue;
        {
            const char* text = BSFixedStringCS_QString(nameSource);
            nameValue.objectInterface = 0;
            nameValue.data.string = text;
            nameValue.type = MovieValue::String;
            SetMember(item, PipboyInventoryMenu_ScaleformTextKeySC, nameValue);
            if (static_cast<uint8_t>(nameValue.type >> 6) & 1)
            {
                Value_ObjectInterface_ObjectRelease(nameValue.objectInterface, &nameValue, nameValue.data.object);
                nameValue.objectInterface = 0;
            }
            nameValue.type = 0;
        }
        BSFixedStringCS_dtor(&name);
        BSFixedStringCS_dtor(&nameCopy);

    }
    {
        uint32_t count=PipboyValue_GetId(arguments);
        value.objectInterface=0;
        value.data.integer=count;
        value.type=4;
        SetMember(item,PipboyInventoryMenu_ScaleformNodeIDKeySC,value);
        ReleaseManaged(value);
    }
    ArgumentValue* request=arguments->Find(PipboyInventoryData_FavoriteKeySC.data,hash);
    if(request) {
        int requestID=request->data.integer;
        {
            value.objectInterface=0;
            value.data.boolean=requestID!=-2;
            value.type=2;
            SetMember(item,PipboyInventoryMenu_ScaleformFavoriteKeySC,value);
            ReleaseManaged(value);
        }
        if(requestID>=0) {
            MovieValue result;
            result.objectInterface = 0;
            result.type = 0;
            GFx_Movie_CreateObject(owner->movie, &result, 0, 0, 0);

            {
                ArgumentValue* nameArgument = arguments->Find(PipboyInventoryData_TextKeySC.data, hash);
                FixedString nameCopy;
                FixedString name;
                BSFixedStringCS_ctor(&nameCopy, &nameArgument->data.string);
                FixedString* nameSource = BSFixedStringCS_ctor_2(&name, &nameCopy);
    
                {
                    const char* text = BSFixedStringCS_QString(nameSource);
                    value.objectInterface = 0;
                    value.data.string = text;
                    value.type = MovieValue::String;
                    SetMember(result, PipboyInventoryMenu_ScaleformTextKeySC, value);
                    if (static_cast<uint8_t>(value.type >> 6) & 1)
                    {
                        Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data.object);
                        value.objectInterface = 0;
                    }
                    value.type = 0;
                }
                BSFixedStringCS_dtor(&name);
                BSFixedStringCS_dtor(&nameCopy);
            }

            {
                ArgumentValue* argument = arguments->Find(PipboyInventoryData_CountKeySC.data, hash);
                uint32_t field = argument->data.integer;
                value.objectInterface = 0;
                value.data.integer = field;
                value.type = MovieValue::UnsignedInteger;
                SetMember(result, PipboyInventoryMenu_ScaleformCountKeySC, value);
                ReleaseManaged(value);
            }
            {
                ArgumentValue* argument = arguments->Find(PipboyInventoryData_FavoriteIconTypeKeySC.data, hash);
                uint32_t field = argument->data.integer;
                value.objectInterface = 0;
                value.data.integer = field;
                value.type = MovieValue::UnsignedInteger;
                SetMember(result, PipboyInventoryMenu_ScaleformFavIconTypeKeySC, value);
                ReleaseManaged(value);
            }

            if (PipboyObject_GetMember_2(arguments, &PipboyInventoryData_FilterFlagKeySC)->data.integer & 2)
            {
                ArgumentValue* children = PipboyObject_GetMember(arguments, &PipboyInventoryData_ItemCardInfoKeySC);
                uint32_t index = 0;
                bool found = false;
                do
                {
                    if (index >= PipboyArray_GetSize(children))
                        break;

                    ArgumentTable* child = children->data.children[index];
                    ArgumentValue* kind = PipboyObject_GetMember_2(child, &PipboyInventoryData_DamageTypeKeySC);
                    if (kind && kind->data.integer == 10)
                    {
                        PipboySubMenu_UpdateCSStringDataEntry(child, &PipboyInventoryData_TextKeySC, &PipboyInventoryMenu_ScaleformAmmoTextKeySC, &result);
                        ArgumentValue* format=child->Find(PipboyInventoryData_ValueTypeKeySC.data,hash);
                        switch(format->data.integer) {
                        case 0: {
                            uint32_t intHash;
                            int32_t number=child->Find(PipboyInventoryData_ValueKeySC.data,intHash)->data.integer;
                            value.type=3;
                            value.data.integer=number;
                            value.objectInterface=0;
                            SetMember(result,PipboyInventoryMenu_ScaleformAmmoCountKeySC,value);
                            ReleaseManaged(value);
                            break;
                        }
                        case 1:
                            PipboySubMenu_UpdateCSStringDataEntryIfPresent(child,&PipboyInventoryData_ValueKeySC,&PipboyInventoryMenu_ScaleformAmmoCountKeySC,&result);
                            break;
                        case 2: {
                            uint32_t floatHash;
                            float number=child->Find(PipboyInventoryData_ValueKeySC.data,floatHash)->data.number;
                            value.type=5;
                            value.data.number=number;
                            value.objectInterface=0;
                            SetMember(result,PipboyInventoryMenu_ScaleformAmmoCountKeySC,value);
                            ReleaseManaged(value);
                            break;
                        }
                        }
                        found = true;
                    }
                    ++index;
                } while (!found);
            }

            Value_ObjectInterface_SetElement(response->transport, response->handler, requestID, &result);
            ReleaseManaged(result);
        }
    }

    MovieValue args[3];
    int position=*insertIndex;
    args[0].objectInterface=0;
    args[0].data.integer=position;
    args[0].type=3;
    args[1].objectInterface=0;
    args[1].type=4;
    args[1].data.integer=0;
    args[2].objectInterface=0;
    args[2].type=item.type;
    args[2].data=item.data;
    args[2].binding=item.binding;
    if(static_cast<uint8_t>(item.type>>6)&1) {
        args[2].objectInterface=item.objectInterface;
        Value_ObjectInterface_ObjectAddRef(item.objectInterface,&args[2],args[2].data.object);
    }
    Value_ObjectInterface_Invoke(items->objectInterface,items->data.object,0,"splice",args,3,items->IsDisplayObject());
    ++*insertIndex;
    MovieValue* end=args+3;
    int remaining=2;
    do {
        MovieValue* value=--end;
        if(static_cast<uint8_t>(value->type>>6)&1) {
            Value_ObjectInterface_ObjectRelease(value->objectInterface,value,value->data.object);
            value->objectInterface=0;
        }
        value->type=0;
    } while(--remaining>=0);
    ReleaseManaged(item);
    return 1;
}
}   // namespace f4m_140b90f10

// @f4 0x140b91e40
// <lambda_c9117b68224cda2c032ee3bfe532b2ea>::operator()   pipboyinventorymenu.cpp:855
namespace f4m_140b91e50 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_c9117b68_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_140b91e50

// @f4 0x140b91e70
// <lambda_7b7069468fbe7a9d166be3a2984c628f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b91e80 {
struct ResourceEntry;

struct ResourceQueue
{
    void BSResource_Streamer_RescheduleEntry_2(ResourceEntry* entry, uint32_t priority);
};

struct ResourceManager
{
    ResourceQueue* PriorityQueue()
    {
        const size_t queueOffset = 0x200;
        return reinterpret_cast<ResourceQueue*>(reinterpret_cast<char*>(this) + queueOffset);
    }
};

extern ResourceManager* DAT_1438ccfd0;

struct PriorityVisitor
{
    uint32_t priority;

    bool lambda_7b706946_op_call(ResourceEntry* const& reference);
};

bool PriorityVisitor::lambda_7b706946_op_call(ResourceEntry* const& reference)
{
    ResourceEntry* entry = reference;
    if (entry)
        DAT_1438ccfd0->PriorityQueue()->BSResource_Streamer_RescheduleEntry_2(entry, priority);
    return false;
}
}   // namespace f4m_140b91e80

// @f4 0x140b91ef0
// <lambda_d59a570eae7960a772e6d7029a7cc03e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b91f00 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_d59a570e_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140b91f00

// @f4 0x140b91f70
// <lambda_d30fe839858d11766519a5d1be9d5706>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b91f80 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d30fe839_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b91f80

// @f4 0x140b91ff0
// <lambda_ce097a8aaf6f8072fc8a2f15fefe2bc5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b92000 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ce097a8a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b92000

// @f4 0x140b92070
// <lambda_6187567d67477e5c870f2091160e9380>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b92080 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6187567d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b92080

// @f4 0x140b92100
// <lambda_f7036093973bd592415a1b589c55e416>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b92110 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b92110 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b92110 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b92110* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140b92110* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_f7036093_op_call(void* context, Entry140b92110** item)
{
    EntryManager140b92110* manager = DAT_1438ccfd0;
    Entry140b92110* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b92110

// @f4 0x140b92150
// <lambda_f7036093973bd592415a1b589c55e416>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b92160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f7036093(ManagedObject* const& object)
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
}   // namespace f4m_140b92160

// @f4 0x140b921b0
// <lambda_c04efd607df9bf8293ed2227ef5888eb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b921c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c04efd60_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b921c0

// @f4 0x140b92200
// <lambda_c04efd607df9bf8293ed2227ef5888eb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b92210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c04efd60(ManagedObject* const& object)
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
}   // namespace f4m_140b92210

// @f4 0x140b92260
// <lambda_117609300bda78903b185533e5ac8393>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b92270 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_11760930_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b92270

// @f4 0x140b92280
// <lambda_117609300bda78903b185533e5ac8393>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b92290 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_11760930(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b92290

// @f4 0x140b922b0
// <lambda_2d7a78dee8c549f6328f5066d54feb51>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b922c0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_2d7a78de_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b922c0

// @f4 0x140b922d0
// <lambda_2d7a78dee8c549f6328f5066d54feb51>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b922e0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_2d7a78de(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b922e0

// @f4 0x140b92320
// <lambda_6ed4ea952332409a56d372e7a1c06687>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b92330 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_6ed4ea95_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b92330

// @f4 0x140b92340
// <lambda_6ed4ea952332409a56d372e7a1c06687>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b92350 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_6ed4ea95(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b92350

// @f4 0x140b923b0
// <lambda_28d687cad5251cffc9711bd6ddc19db1>::operator()   aiprocess.h:1441
namespace f4m_140b923c0 {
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
int lambda_28d687ca_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140b923c0

// @f4 0x140b923f0
// <lambda_04407c2109c90f58fecae413a8ce92a2>::operator()   aiprocess.h:1453
namespace f4m_140b92400 {
void BSTArray_Add_2(void* apArg1);

int lambda_04407c21_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140b92400

// @f4 0x140b92450
// <lambda_4725930045d4a40dba73807d91713238>::operator()   aiprocess.h:1441
namespace f4m_140b92460 {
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
int lambda_47259300_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140b92460

// @f4 0x140b92480
// PipboyArray::CopyPrimitivesTo<unsigned int>   pipboyarray.h:209
namespace f4m_140b92490 {
struct ObjectWithValue28 {
    uint8_t unk00[0x18];
    uint32_t value;
};

uint32_t ReadValue28(const ObjectWithValue28* object);

void BSTArray_SetSize(BSTArrayHeapAllocator* array, uint32_t count);

void PipboyArray_CopyPrimitivesTo(ObjectWithValue28* object, BSTArrayHeapAllocator* array)
{
    if (array->data != 0)
    {
        array->Deallocate();
        *(uint32_t*)((char*)array + 0x10) = 0;
    }

    uint32_t count = ReadValue28(object);
    BSTArray_SetSize(array, count);

    uint32_t index = 0;
    uint32_t limit = ReadValue28(object);
    if (limit != 0)
    {
        do
        {
            ObjectWithValue28** table = *(ObjectWithValue28***)((char*)object + 0x18);
            ObjectWithValue28* item = table[index];
            if (item != 0)
            {
                uint32_t* dest = (uint32_t*)array->data;
                dest[index] = item->value;
            }
            ++index;
            limit = ReadValue28(object);
        } while (index < limit);
    }
}
}   // namespace f4m_140b92490

// @f4 0x140b92510
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::ForEach<<lambda_a277bddf41834ff2969537d9f3b27922> >   bstarray.h:712
namespace f4m_140b92520 {
class Item;

class ItemVisitor
{
public:
    uint32_t lambda_c6399665_op_call(Item* item);
};

class Visitor
{
public:
    ItemVisitor* callback;
};

class ItemArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        Item* item = *element;
        result = visitor->callback->lambda_c6399665_op_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b92520

// @f4 0x140b92580
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<<lambda_c9117b68224cda2c032ee3bfe532b2ea> >   bstarray.h:700
namespace f4m_140b92590 {
// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown140b92590Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16> >.
class Unknown140b92590SmallArray {
public:
    uint32_t* GetData()
    {
        uint32_t* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<uint32_t*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }

    void Add(const uint32_t& item)
    {
        Unknown140b92590Functor functor;
        functor.vtable = DAT_142c52e70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&GetData()[index]) uint32_t(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        uint32_t* heap;
        uint32_t local[4];
    };
    BSTArrayBase base;
};

// The lambda's capture: the array, by reference.
struct Unknown140b92590Lambda {
    Unknown140b92590SmallArray* items;
};

// BSContainer::ForEachResult
enum Unknown140b92590Result {
    kStop = 0,
    kContinue = 1
};

// A position in the array.
class Unknown140b92590Iterator {
public:
    explicit Unknown140b92590Iterator(uint32_t* item) : item(item) {}
    uint32_t& operator*() const { return *item; }
    Unknown140b92590Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140b92590Iterator& other) const { return item != other.item; }

    uint32_t* item;
};

// A BSTArray<unsigned int, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140b92590
class Unknown140b92590Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140b92590Iterator begin()
    {
        uint32_t* first = nullptr;
        if (size) {
            first = static_cast<uint32_t*>(data);
        }
        return Unknown140b92590Iterator(first);
    }
    Unknown140b92590Iterator end()
    {
        uint32_t* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<uint32_t*>(data) + size;
        }
        return Unknown140b92590Iterator(last);
    }

    // BSTArray<unsigned int>::ForEach<lambda>  src: PC_PDB_2019 0x140b92590
    Unknown140b92590Result BSTArray_ForEach_2(const Unknown140b92590Lambda& functor);
};

// Adds every item to the captured small array.
Unknown140b92590Result Unknown140b92590Array::BSTArray_ForEach_2(const Unknown140b92590Lambda& functor)
{
    for (auto& item : *this) {
        functor.items->Add(item);
    }
    return kContinue;
}
}   // namespace f4m_140b92590

// @f4 0x140b92650
// PipboyInventoryData::ForEachItem<<lambda_c639966502b398458f90bbf651365b72> >   pipboyinventorydata.h:444
namespace f4m_140b92660 {
class Item;

class ItemVisitor
{
public:
    uint32_t lambda_c6399665_op_call(Item* item);
};

class ItemArray
{
public:
    void PipboyInventoryData_ForEachItem(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** items;
    uint8_t unknown158[0x8];
    uint32_t count;
};

void ItemArray::PipboyInventoryData_ForEachItem(ItemVisitor* visitor)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = visitor->lambda_c6399665_op_call(*element);
        if (result != 1)
            break;
    }
}
}   // namespace f4m_140b92660

// @f4 0x140b926d0
// PipboyObject::GetMember<PipboyPrimitiveValue<unsigned int> >   pipboyobject.h:114
namespace f4m_140b926e0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b926e0 { uint64_t key; void* value; ScatterEntry_140b926e0* next; };

struct ScatterTable_140b926e0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b926e0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b926e0* entries;

    __forceinline ScatterEntry_140b926e0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140b926e0* result = 0;
        if (entries) {
            ScatterEntry_140b926e0* e = &entries[hash & (capacity - 1)];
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

struct Owner_140b926e0 {
    uint8_t pad0[0x20];
    ScatterTable_140b926e0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b926e0(Owner_140b926e0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b926e0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b926e0

// @f4 0x140b92760
// PipboyObject::GetMember<PipboyPrimitiveValue<bool> >   pipboyobject.h:114
namespace f4m_140b92770 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b92770 { uint64_t key; void* value; ScatterEntry_140b92770* next; };

struct ScatterTable_140b92770 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b92770* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b92770* entries;

    __forceinline ScatterEntry_140b92770* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140b92770* result = 0;
        if (entries) {
            ScatterEntry_140b92770* e = &entries[hash & (capacity - 1)];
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

struct Owner_140b92770 {
    uint8_t pad0[0x20];
    ScatterTable_140b92770 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b92770(Owner_140b92770* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b92770* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b92770

// @f4 0x140b92c00
// PipboyInventoryMenu::`scalar deleting destructor'
namespace f4m_140b92c10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyInventoryMenu@@)
class PipboyInventoryMenu : public PipboySubMenu {
public:
    virtual ~PipboyInventoryMenu() {}
};

// src: RTTI (slot 0 of PipboyInventoryMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyInventoryMenu* object, unsigned int flags)
{
    object->PipboyInventoryMenu::~PipboyInventoryMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b92c10

// @f4 0x140b92ce0
// PipboySubMenu::UpdateCSStringDataEntry   pipboysubmenu.h:114
namespace f4m_140b92cf0 {
struct String_140b92cf0 {
    void* data;                        
};

struct Source_140b92cf0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    String_140b92cf0 field18;          
};

struct MenuState_140b92cf0 {
    void* movie;                       
    uint32_t flags;                    
    uint32_t unk0c;                    
    void* root;                        
};

struct MovieValue_140b92cf0 {
    void* objectInterface;             
    uint32_t type;                     
    uint32_t unk0c;                    
    const char* string;                
    uint64_t unk18;                    
    uint64_t unk20;                    
};

Source_140b92cf0* PipboyObject_GetPrimitiveMember_2(void* context, void* key);
void BSFixedStringCS_ctor(String_140b92cf0* destination, const String_140b92cf0* source);
String_140b92cf0* BSFixedStringCS_ctor_2(String_140b92cf0* destination, const String_140b92cf0* source);
const char* BSFixedStringCS_QString(const String_140b92cf0* value);
void BSFixedStringCS_dtor(String_140b92cf0* value);
void Value_ObjectInterface_SetMember(void* movie, void* root, const char* name, MovieValue_140b92cf0* value, bool isDisplayObject);
void Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue_140b92cf0* value, const char* data);

void PipboySubMenu_UpdateCSStringDataEntry(void* context, void* key, const String_140b92cf0* name, MenuState_140b92cf0* menu)
{
    Source_140b92cf0* source = PipboyObject_GetPrimitiveMember_2(context, key);

    String_140b92cf0 first;
    BSFixedStringCS_ctor(&first, &source->field18);

    String_140b92cf0 second;
    String_140b92cf0* constructed = BSFixedStringCS_ctor_2(&second, &first);
    const char* valueString = BSFixedStringCS_QString(constructed);

    MovieValue_140b92cf0 value;
    value.objectInterface = 0;
    value.string = valueString;
    value.type = 6;

    const char* nameString = BSFixedStringCS_QString(name);
    Value_ObjectInterface_SetMember(menu->movie, menu->root, nameString, &value, (menu->flags & 0x8F) == 0xA);

    if ((uint8_t)(value.type >> 6) & 1) {
        Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.string);
        value.objectInterface = 0;
    }

    value.type = 0;
    BSFixedStringCS_dtor(&second);
    BSFixedStringCS_dtor(&first);
}
}   // namespace f4m_140b92cf0

// @f4 0x140b92dc0
// PipboySubMenu::UpdateCSStringDataEntryIfPresent   pipboysubmenu.h:74
namespace f4m_140b92dd0 {
// src: PC_PDB_2019 0x140b92dd0
// static void PipboySubMenu::UpdateCSStringDataEntryIfPresent(const PipboyObject* apDataSource,
//     const BSFixedString& aKeyToUse, const BSFixedStringCS& aScaleformKeyToUse, Scaleform::GFx::Value& rValueToModify)
// (Game/Interface/Menus/PipboyInventoryMenu.cpp): when the Pipboy data object has a case-sensitive string member
// under aKeyToUse, copies it into the Scaleform object as member aScaleformKeyToUse.

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::Value, reduced)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
        void ObjectRelease(Value* val, void* pobj) throw();
    };

    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;  // 00
    unsigned Type;                      // 08
    union
    {
        const char* pString;
        void* pData;
    } mValue;                           // 10
};

}   // namespace GFx
}   // namespace Scaleform

// src: PC_PDB_2019 (BSFixedStringCS)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& rhs) throw();
    BSFixedStringCS(BSFixedStringCS&& rhs) throw();
    ~BSFixedStringCS() throw();
    const char* QString() const throw();

    void* pData;    // 00
};

// src: PC_PDB_2019 (PipboyValue, reduced)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int uiID;          // 08
    PipboyValue* pParent;       // 10
};

// src: PC_PDB_2019 (PipboyPrimitiveValue<T>, reduced)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T GetValue() const { return tValue; }

    T tValue;   // 18
};

// src: PC_PDB_2019 (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& aKey) const;
};

// src: PC_PDB_2019 (PipboySubMenu, reduced)
class PipboySubMenu
{
public:
    static void UpdateCSStringDataEntryIfPresent(const PipboyObject* apDataSource, const BSFixedString& aKeyToUse,
                                                 const BSFixedStringCS& aScaleformKeyToUse,
                                                 Scaleform::GFx::Value& rValueToModify);
};

void PipboySubMenu::UpdateCSStringDataEntryIfPresent(const PipboyObject* apDataSource, const BSFixedString& aKeyToUse,
                                                     const BSFixedStringCS& aScaleformKeyToUse,
                                                     Scaleform::GFx::Value& rValueToModify)
{
    const PipboyPrimitiveValue<BSFixedStringCS>* pValue = apDataSource->GetPrimitiveMember<BSFixedStringCS>(aKeyToUse);
    if (pValue)
    {
        BSFixedStringCS strValue(pValue->tValue);
        rValueToModify.SetMember(aScaleformKeyToUse.QString(), Scaleform::GFx::Value(BSFixedStringCS(std::move(strValue)).QString()));
    }
}
}   // namespace f4m_140b92dd0

// @f4 0x142a877d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a877e0 {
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
}   // namespace f4m_142a877e0

// @f4 0x142a87800
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a87810 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a87810

// @f4 0x142a87810
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a87820 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a87820()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a87820

// @f4 0x142a87860
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a87870 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a87870

// @f4 0x142a87870
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a87880 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a87880

// @f4 0x142a87880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a87890 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a87890

// @f4 0x142a87890
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a878a0 {
extern char destroy_MaxKeyValue_4;
void atexit_f(void *object);

void init_MaxKeyValue_4() { atexit_f(&destroy_MaxKeyValue_4); }
}   // namespace f4m_142a878a0

// @f4 0x142a878a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a878b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a878b0

// @f4 0x142a878b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a878c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a878c0

// @f4 0x142a878c0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformAmmoCountKeySC''   pipboyinventorymenu.cpp:95
namespace f4m_142a878d0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformAmmoCountKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformAmmoCountKeySC();
int atexit_f(void (*function)());

// Builds the global "ammoCount" string and schedules its release.  src: STRING "ammoCount"
int init_ScaleformAmmoCountKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformAmmoCountKeySC, "ammoCount");
    return atexit_f(destroy_ScaleformAmmoCountKeySC);
}
}   // namespace f4m_142a878d0

// @f4 0x142a878f0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformAmmoTextKeySC''   pipboyinventorymenu.cpp:94
namespace f4m_142a87900 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformAmmoTextKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformAmmoTextKeySC();
int atexit_f(void (*function)());

// Builds the global "ammoText" string and schedules its release.  src: STRING "ammoText"
int init_ScaleformAmmoTextKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformAmmoTextKeySC, "ammoText");
    return atexit_f(destroy_ScaleformAmmoTextKeySC);
}
}   // namespace f4m_142a87900

// @f4 0x142a87920
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformCanFavoriteKeySC''   pipboyinventorymenu.cpp:91
namespace f4m_142a87930 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformCanFavoriteKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformCanFavoriteKeySC();
int atexit_f(void (*function)());

// Builds the global "canFavorite" string and schedules its release.  src: STRING "canFavorite"
int init_ScaleformCanFavoriteKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformCanFavoriteKeySC, "canFavorite");
    return atexit_f(destroy_ScaleformCanFavoriteKeySC);
}
}   // namespace f4m_142a87930

// @f4 0x142a87950
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformComponentFormIDKeySC''   pipboyinventorymenu.cpp:84
namespace f4m_142a87960 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformComponentFormIDKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformComponentFormIDKeySC();
int atexit_f(void (*function)());

// Builds the global "formID" string and schedules its release.  src: STRING "formID"
int init_ScaleformComponentFormIDKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformComponentFormIDKeySC, "formID");
    return atexit_f(destroy_ScaleformComponentFormIDKeySC);
}
}   // namespace f4m_142a87960

// @f4 0x142a87980
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformComponentOwnersKeySC''   pipboyinventorymenu.cpp:83
namespace f4m_142a87990 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformComponentOwnersKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformComponentOwnersKeySC();
int atexit_f(void (*function)());

// Builds the global "componentOwners" string and schedules its release.  src: STRING "componentOwners"
int init_ScaleformComponentOwnersKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformComponentOwnersKeySC, "componentOwners");
    return atexit_f(destroy_ScaleformComponentOwnersKeySC);
}
}   // namespace f4m_142a87990

// @f4 0x142a879b0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformComponentsKeySC''   pipboyinventorymenu.cpp:68
namespace f4m_142a879c0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformComponentsKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformComponentsKeySC();
int atexit_f(void (*function)());

// Builds the global "components" string and schedules its release.  src: STRING "components"
int init_ScaleformComponentsKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformComponentsKeySC, "components");
    return atexit_f(destroy_ScaleformComponentsKeySC);
}
}   // namespace f4m_142a879c0

// @f4 0x142a879e0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformCountKeySC''   pipboyinventorymenu.cpp:57
namespace f4m_142a879f0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformCountKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformCountKeySC();
int atexit_f(void (*function)());

// Builds the global "count" string and schedules its release.  src: STRING "count"
int init_ScaleformCountKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformCountKeySC, "count");
    return atexit_f(destroy_ScaleformCountKeySC);
}
}   // namespace f4m_142a879f0

// @f4 0x142a87a10
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformDamageTypeKeySC''   pipboyinventorymenu.cpp:66
namespace f4m_142a87a20 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformDamageTypeKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformDamageTypeKeySC();
int atexit_f(void (*function)());

// Builds the global "damageType" string and schedules its release.  src: STRING "damageType"
int init_ScaleformDamageTypeKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformDamageTypeKeySC, "damageType");
    return atexit_f(destroy_ScaleformDamageTypeKeySC);
}
}   // namespace f4m_142a87a20

// @f4 0x142a87a40
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformDiffRatingKeySC''   pipboyinventorymenu.cpp:62
namespace f4m_142a87a50 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformDiffRatingKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformDiffRatingKeySC();
int atexit_f(void (*function)());

// Builds the global "diffRating" string and schedules its release.  src: STRING "diffRating"
int init_ScaleformDiffRatingKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformDiffRatingKeySC, "diffRating");
    return atexit_f(destroy_ScaleformDiffRatingKeySC);
}
}   // namespace f4m_142a87a50

// @f4 0x142a87a70
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformDifferenceKeySC''   pipboyinventorymenu.cpp:61
namespace f4m_142a87a80 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformDifferenceKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformDifferenceKeySC();
int atexit_f(void (*function)());

// Builds the global "difference" string and schedules its release.  src: STRING "difference"
int init_ScaleformDifferenceKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformDifferenceKeySC, "difference");
    return atexit_f(destroy_ScaleformDifferenceKeySC);
}
}   // namespace f4m_142a87a80

// @f4 0x142a87aa0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformDurationKeySC''   pipboyinventorymenu.cpp:63
namespace f4m_142a87ab0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformDurationKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformDurationKeySC();
int atexit_f(void (*function)());

// Builds the global "duration" string and schedules its release.  src: STRING "duration"
int init_ScaleformDurationKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformDurationKeySC, "duration");
    return atexit_f(destroy_ScaleformDurationKeySC);
}
}   // namespace f4m_142a87ab0

// @f4 0x142a87ad0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformEquipStateKeySC''   pipboyinventorymenu.cpp:58
namespace f4m_142a87ae0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformEquipStateKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformEquipStateKeySC();
int atexit_f(void (*function)());

// Builds the global "equipState" string and schedules its release.  src: STRING "equipState"
int init_ScaleformEquipStateKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformEquipStateKeySC, "equipState");
    return atexit_f(destroy_ScaleformEquipStateKeySC);
}
}   // namespace f4m_142a87ae0

// @f4 0x142a87b00
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformFavIconTypeKeySC''   pipboyinventorymenu.cpp:90
namespace f4m_142a87b10 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformFavIconTypeKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformFavIconTypeKeySC();
int atexit_f(void (*function)());

// Builds the global "FavIconType" string and schedules its release.  src: STRING "FavIconType"
int init_ScaleformFavIconTypeKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformFavIconTypeKeySC, "FavIconType");
    return atexit_f(destroy_ScaleformFavIconTypeKeySC);
}
}   // namespace f4m_142a87b10

// @f4 0x142a87b30
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformFavoriteItemsKeySC''   pipboyinventorymenu.cpp:89
namespace f4m_142a87b40 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformFavoriteItemsKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformFavoriteItemsKeySC();
int atexit_f(void (*function)());

// Builds the global "FavoritesList" string and schedules its release.  src: STRING "FavoritesList"
int init_ScaleformFavoriteItemsKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformFavoriteItemsKeySC, "FavoritesList");
    return atexit_f(destroy_ScaleformFavoriteItemsKeySC);
}
}   // namespace f4m_142a87b40

// @f4 0x142a87b60
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformFavoriteKeySC''   pipboyinventorymenu.cpp:59
namespace f4m_142a87b70 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformFavoriteKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformFavoriteKeySC();
int atexit_f(void (*function)());

// Builds the global "favorite" string and schedules its release.  src: STRING "favorite"
int init_ScaleformFavoriteKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformFavoriteKeySC, "favorite");
    return atexit_f(destroy_ScaleformFavoriteKeySC);
}
}   // namespace f4m_142a87b70

// @f4 0x142a87b90
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformFilterFlagKeySC''   pipboyinventorymenu.cpp:67
namespace f4m_142a87ba0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformFilterFlagKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformFilterFlagKeySC();
int atexit_f(void (*function)());

// Builds the global "filterFlag" string and schedules its release.  src: STRING "filterFlag"
int init_ScaleformFilterFlagKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformFilterFlagKeySC, "filterFlag");
    return atexit_f(destroy_ScaleformFilterFlagKeySC);
}
}   // namespace f4m_142a87ba0

// @f4 0x142a87bc0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformFormIDKeySC''   pipboyinventorymenu.cpp:55
namespace f4m_142a87bd0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformFormIDKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformFormIDKeySC();
int atexit_f(void (*function)());

// Builds the global "formID" string and schedules its release.  src: STRING "formID"
int init_ScaleformFormIDKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformFormIDKeySC, "formID");
    return atexit_f(destroy_ScaleformFormIDKeySC);
}
}   // namespace f4m_142a87bd0

// @f4 0x142a87bf0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformHPGainKeySC''   pipboyinventorymenu.cpp:86
namespace f4m_142a87c00 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformHPGainKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformHPGainKeySC();
int atexit_f(void (*function)());

// Builds the global "SelectedItemHPGain" string and schedules its release.  src: STRING "SelectedItemHPGain"
int init_ScaleformHPGainKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformHPGainKeySC, "SelectedItemHPGain");
    return atexit_f(destroy_ScaleformHPGainKeySC);
}
}   // namespace f4m_142a87c00

// @f4 0x142a87c20
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformHolotapeKeySC''   pipboyinventorymenu.cpp:85
namespace f4m_142a87c30 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformHolotapeKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformHolotapeKeySC();
int atexit_f(void (*function)());

// Builds the global "HolotapePlaying" string and schedules its release.  src: STRING "HolotapePlaying"
int init_ScaleformHolotapeKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformHolotapeKeySC, "HolotapePlaying");
    return atexit_f(destroy_ScaleformHolotapeKeySC);
}
}   // namespace f4m_142a87c30

// @f4 0x142a87c50
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformInvComponentKeySC''   pipboyinventorymenu.cpp:82
namespace f4m_142a87c60 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformInvComponentKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformInvComponentKeySC();
int atexit_f(void (*function)());

// Builds the global "InvComponents" string and schedules its release.  src: STRING "InvComponents"
int init_ScaleformInvComponentKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformInvComponentKeySC, "InvComponents");
    return atexit_f(destroy_ScaleformInvComponentKeySC);
}
}   // namespace f4m_142a87c60

// @f4 0x142a87c80
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformInvFilterNameSC''   pipboyinventorymenu.cpp:51
namespace f4m_142a87c90 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformInvFilterNameSC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformInvFilterNameSC();
int atexit_f(void (*function)());

// Builds the global "InvFilter" string and schedules its release.  src: STRING "InvFilter"
int init_ScaleformInvFilterNameSC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformInvFilterNameSC, "InvFilter");
    return atexit_f(destroy_ScaleformInvFilterNameSC);
}
}   // namespace f4m_142a87c90

// @f4 0x142a87cb0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformInvSelectedItemSC''   pipboyinventorymenu.cpp:52
namespace f4m_142a87cc0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformInvSelectedItemSC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformInvSelectedItemSC();
int atexit_f(void (*function)());

// Builds the global "InvSelectedItems" string and schedules its release.  src: STRING "InvSelectedItems"
int init_ScaleformInvSelectedItemSC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformInvSelectedItemSC, "InvSelectedItems");
    return atexit_f(destroy_ScaleformInvSelectedItemSC);
}
}   // namespace f4m_142a87cc0

// @f4 0x142a87ce0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformInventoryRootObjectNameSC''   pipboyinventorymenu.cpp:50
namespace f4m_142a87cf0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformInventoryRootObjectNameSC();
int atexit_f(void (*function)());

// Builds the global "InvItems" string and schedules its release.  src: STRING "InvItems"
int init_ScaleformInventoryRootObjectNameSC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC, "InvItems");
    return atexit_f(destroy_ScaleformInventoryRootObjectNameSC);
}
}   // namespace f4m_142a87cf0

// @f4 0x142a87d10
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformIsLegendaryKeySC''   pipboyinventorymenu.cpp:92
namespace f4m_142a87d20 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformIsLegendaryKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformIsLegendaryKeySC();
int atexit_f(void (*function)());

// Builds the global "isLegendary" string and schedules its release.  src: STRING "isLegendary"
int init_ScaleformIsLegendaryKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformIsLegendaryKeySC, "isLegendary");
    return atexit_f(destroy_ScaleformIsLegendaryKeySC);
}
}   // namespace f4m_142a87d20

// @f4 0x142a87d40
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformItemCardAccuracyKeySC''   pipboyinventorymenu.cpp:71
namespace f4m_142a87d50 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformItemCardAccuracyKeySC();
int atexit_f(void (*function)());

// Builds the global "$acc" string and schedules its release.  src: STRING "$acc"
int init_ScaleformItemCardAccuracyKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC, "$acc");
    return atexit_f(destroy_ScaleformItemCardAccuracyKeySC);
}
}   // namespace f4m_142a87d50

// @f4 0x142a87d70
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformItemCardChargeKeySC''   pipboyinventorymenu.cpp:79
namespace f4m_142a87d80 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardChargeKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformItemCardChargeKeySC();
int atexit_f(void (*function)());

// Builds the global "$charge" string and schedules its release.  src: STRING "$charge"
int init_ScaleformItemCardChargeKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformItemCardChargeKeySC, "$charge");
    return atexit_f(destroy_ScaleformItemCardChargeKeySC);
}
}   // namespace f4m_142a87d80

// @f4 0x142a87da0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformItemCardDamageKeySC''   pipboyinventorymenu.cpp:74
namespace f4m_142a87db0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardDamageKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformItemCardDamageKeySC();
int atexit_f(void (*function)());

// Builds the global "$dmg" string and schedules its release.  src: STRING "$dmg"
int init_ScaleformItemCardDamageKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformItemCardDamageKeySC, "$dmg");
    return atexit_f(destroy_ScaleformItemCardDamageKeySC);
}
}   // namespace f4m_142a87db0

// @f4 0x142a87dd0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformItemCardDefenseRatingKeySC''   pipboyinventorymenu.cpp:78
namespace f4m_142a87de0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformItemCardDefenseRatingKeySC();
int atexit_f(void (*function)());

// Builds the global "$dr" string and schedules its release.  src: STRING "$dr"
int init_ScaleformItemCardDefenseRatingKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC, "$dr");
    return atexit_f(destroy_ScaleformItemCardDefenseRatingKeySC);
}
}   // namespace f4m_142a87de0

// @f4 0x142a87e00
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformItemCardHPKeySC''   pipboyinventorymenu.cpp:77
namespace f4m_142a87e10 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardHPKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformItemCardHPKeySC();
int atexit_f(void (*function)());

// Builds the global "$HP" string and schedules its release.  src: STRING "$HP"
int init_ScaleformItemCardHPKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformItemCardHPKeySC, "$HP");
    return atexit_f(destroy_ScaleformItemCardHPKeySC);
}
}   // namespace f4m_142a87e10

// @f4 0x142a87e30
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformItemCardHealthKeySC''   pipboyinventorymenu.cpp:76
namespace f4m_142a87e40 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardHealthKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformItemCardHealthKeySC();
int atexit_f(void (*function)());

// Builds the global "$health" string and schedules its release.  src: STRING "$health"
int init_ScaleformItemCardHealthKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformItemCardHealthKeySC, "$health");
    return atexit_f(destroy_ScaleformItemCardHealthKeySC);
}
}   // namespace f4m_142a87e40

// @f4 0x142a87e60
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformItemCardRangeKeySC''   pipboyinventorymenu.cpp:72
namespace f4m_142a87e70 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardRangeKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformItemCardRangeKeySC();
int atexit_f(void (*function)());

// Builds the global "$rng" string and schedules its release.  src: STRING "$rng"
int init_ScaleformItemCardRangeKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformItemCardRangeKeySC, "$rng");
    return atexit_f(destroy_ScaleformItemCardRangeKeySC);
}
}   // namespace f4m_142a87e70

// @f4 0x142a87e90
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformItemCardRatioFormatSC''   pipboyinventorymenu.cpp:75
namespace f4m_142a87ea0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardRatioFormatSC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformItemCardRatioFormatSC();
int atexit_f(void (*function)());

// Builds the global "%u/%u" string and schedules its release.  src: STRING "%u/%u"
int init_ScaleformItemCardRatioFormatSC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformItemCardRatioFormatSC, "%u/%u");
    return atexit_f(destroy_ScaleformItemCardRatioFormatSC);
}
}   // namespace f4m_142a87ea0

// @f4 0x142a87ec0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformItemCardRoFKeySC''   pipboyinventorymenu.cpp:73
namespace f4m_142a87ed0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardRoFKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformItemCardRoFKeySC();
int atexit_f(void (*function)());

// Builds the global "$ROF" string and schedules its release.  src: STRING "$ROF"
int init_ScaleformItemCardRoFKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformItemCardRoFKeySC, "$ROF");
    return atexit_f(destroy_ScaleformItemCardRoFKeySC);
}
}   // namespace f4m_142a87ed0

// @f4 0x142a87ef0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformItemCardValueKeySC''   pipboyinventorymenu.cpp:70
namespace f4m_142a87f00 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardValueKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformItemCardValueKeySC();
int atexit_f(void (*function)());

// Builds the global "$val" string and schedules its release.  src: STRING "$val"
int init_ScaleformItemCardValueKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformItemCardValueKeySC, "$val");
    return atexit_f(destroy_ScaleformItemCardValueKeySC);
}
}   // namespace f4m_142a87f00

// @f4 0x142a87f20
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformItemCardWeightKeySC''   pipboyinventorymenu.cpp:69
namespace f4m_142a87f30 {
struct FixedString
{
    const char* text;
};

extern FixedString PipboyInventoryMenu_ScaleformItemCardWeightKeySC;
FixedString* BSFixedStringCS_ctor_3(FixedString* destination, const char* text);
void destroy_ScaleformItemCardWeightKeySC();
void atexit_f(void (*cleanup)());

void init_ScaleformItemCardWeightKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformItemCardWeightKeySC, "$wt");
    return atexit_f(destroy_ScaleformItemCardWeightKeySC);
}
}   // namespace f4m_142a87f30

// @f4 0x142a87f50
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformNodeIDKeySC''   pipboyinventorymenu.cpp:56
namespace f4m_142a87f60 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformNodeIDKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformNodeIDKeySC();
int atexit_f(void (*function)());

// Builds the global "nodeID" string and schedules its release.  src: STRING "nodeID"
int init_ScaleformNodeIDKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformNodeIDKeySC, "nodeID");
    return atexit_f(destroy_ScaleformNodeIDKeySC);
}
}   // namespace f4m_142a87f60

// @f4 0x142a87f80
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformPaperdollKeySC''   pipboyinventorymenu.cpp:80
namespace f4m_142a87f90 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformPaperdollKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformPaperdollKeySC();
int atexit_f(void (*function)());

// Builds the global "PaperdollSection" string and schedules its release.  src: STRING "PaperdollSection"
int init_ScaleformPaperdollKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformPaperdollKeySC, "PaperdollSection");
    return atexit_f(destroy_ScaleformPaperdollKeySC);
}
}   // namespace f4m_142a87f90

// @f4 0x142a87fb0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformPrecisionKeySC''   pipboyinventorymenu.cpp:65
namespace f4m_142a87fc0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformPrecisionKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformPrecisionKeySC();
int atexit_f(void (*function)());

// Builds the global "precision" string and schedules its release.  src: STRING "precision"
int init_ScaleformPrecisionKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformPrecisionKeySC, "precision");
    return atexit_f(destroy_ScaleformPrecisionKeySC);
}
}   // namespace f4m_142a87fc0

// @f4 0x142a87fe0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformScaleWithDurationKeySC''   pipboyinventorymenu.cpp:88
namespace f4m_142a87ff0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformScaleWithDurationKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformScaleWithDurationKeySC();
int atexit_f(void (*function)());

// Builds the global "scaleWithDuration" string and schedules its release.  src: STRING "scaleWithDuration"
int init_ScaleformScaleWithDurationKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformScaleWithDurationKeySC, "scaleWithDuration");
    return atexit_f(destroy_ScaleformScaleWithDurationKeySC);
}
}   // namespace f4m_142a87ff0

// @f4 0x142a88010
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformShowAsDescriptionKeySC''   pipboyinventorymenu.cpp:93
namespace f4m_142a88020 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformShowAsDescriptionKeySC();
int atexit_f(void (*function)());

// Builds the global "showAsDescription" string and schedules its release.  src: STRING "showAsDescription"
int init_ScaleformShowAsDescriptionKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC, "showAsDescription");
    return atexit_f(destroy_ScaleformShowAsDescriptionKeySC);
}
}   // namespace f4m_142a88020

// @f4 0x142a88040
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformShowAsPercentKeySC''   pipboyinventorymenu.cpp:87
namespace f4m_142a88050 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformShowAsPercentKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformShowAsPercentKeySC();
int atexit_f(void (*function)());

// Builds the global "showAsPercent" string and schedules its release.  src: STRING "showAsPercent"
int init_ScaleformShowAsPercentKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformShowAsPercentKeySC, "showAsPercent");
    return atexit_f(destroy_ScaleformShowAsPercentKeySC);
}
}   // namespace f4m_142a88050

// @f4 0x142a88070
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformSortModeSC''   pipboyinventorymenu.cpp:53
namespace f4m_142a88080 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformSortModeSC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformSortModeSC();
int atexit_f(void (*function)());

// Builds the global "SortMode" string and schedules its release.  src: STRING "SortMode"
int init_ScaleformSortModeSC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformSortModeSC, "SortMode");
    return atexit_f(destroy_ScaleformSortModeSC);
}
}   // namespace f4m_142a88080

// @f4 0x142a880a0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformTaggedForSearchKeySC''   pipboyinventorymenu.cpp:60
namespace f4m_142a880b0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformTaggedForSearchKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformTaggedForSearchKeySC();
int atexit_f(void (*function)());

// Builds the global "taggedForSearch" string and schedules its release.  src: STRING "taggedForSearch"
int init_ScaleformTaggedForSearchKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformTaggedForSearchKeySC, "taggedForSearch");
    return atexit_f(destroy_ScaleformTaggedForSearchKeySC);
}
}   // namespace f4m_142a880b0

// @f4 0x142a880d0
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformTextKeySC''   pipboyinventorymenu.cpp:54
namespace f4m_142a880e0 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformTextKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformTextKeySC();
int atexit_f(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int init_ScaleformTextKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformTextKeySC, "text");
    return atexit_f(destroy_ScaleformTextKeySC);
}
}   // namespace f4m_142a880e0

// @f4 0x142a88100
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformUnderwearKeySC''   pipboyinventorymenu.cpp:81
namespace f4m_142a88110 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformUnderwearKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformUnderwearKeySC();
int atexit_f(void (*function)());

// Builds the global "UnderwearType" string and schedules its release.  src: STRING "UnderwearType"
int init_ScaleformUnderwearKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformUnderwearKeySC, "UnderwearType");
    return atexit_f(destroy_ScaleformUnderwearKeySC);
}
}   // namespace f4m_142a88110

// @f4 0x142a88130
// `dynamic initializer for 'PipboyInventoryMenu::ScaleformValueKeySC''   pipboyinventorymenu.cpp:64
namespace f4m_142a88140 {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformValueKeySC;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_ScaleformValueKeySC();
int atexit_f(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int init_ScaleformValueKeySC()
{
    BSFixedStringCS_ctor_3(&PipboyInventoryMenu_ScaleformValueKeySC, "value");
    return atexit_f(destroy_ScaleformValueKeySC);
}
}   // namespace f4m_142a88140

// @f4 0x142a88160
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a88170 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a88170

// @f4 0x142a88180
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a88190 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a88190

// @f4 0x142a881a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a881b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a881b0

// @f4 0x142a881b0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a881c0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a881c0

// @f4 0x142a881d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a881e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a881e0

// @f4 0x142a881f0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a88200 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a88200

// @f4 0x142a88210
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a88220 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a88220

// @f4 0x142a88230
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a88240 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a88240

// @f4 0x142a88250
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a88260 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a68254;
extern float DAT_145a68258;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a68254 = fBS2HkScaleSC_f;
    DAT_145a68258 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a88260

// @f4 0x142a88280
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a88290 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a68244;
extern float DAT_145a68248;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a68244 = fHk2BSScaleSC;
    DAT_145a68248 = fHk2BSScaleSC;
}
}   // namespace f4m_142a88290

// @f4 0x142bced00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bced10 {
struct ReferencedObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct ReferenceSlot
{
    ReferencedObject* object;
    uint64_t handle;
};

const int32_t slotCount = 0x200000;
extern ReferenceSlot DAT_1438cd038[slotCount];

void destroy_HandleEntries()
{
    int32_t index = slotCount - 1;
    ReferenceSlot* slot = DAT_1438cd038 + slotCount;
    do
    {
        ReferencedObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->references) & 0x3ff) == 0)
            object->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142bced10

// @f4 0x142bced60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bced70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bced70

// @f4 0x142bced70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bced80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bced80

// @f4 0x142bced80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bced90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bced90

// @f4 0x142bced90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bceda0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bceda0

// @f4 0x142bceda0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcedb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bcedb0

// @f4 0x142bcedb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bcedc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bcedc0

// @f4 0x142bcedc0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformAmmoCountKeySC''
namespace f4m_142bcedd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformAmmoCountKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformAmmoCountKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformAmmoCountKeySC); }
}   // namespace f4m_142bcedd0

// @f4 0x142bcedd0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformAmmoTextKeySC''
namespace f4m_142bcede0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformAmmoTextKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformAmmoTextKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformAmmoTextKeySC); }
}   // namespace f4m_142bcede0

// @f4 0x142bcede0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformCanFavoriteKeySC''
namespace f4m_142bcedf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformCanFavoriteKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformCanFavoriteKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformCanFavoriteKeySC); }
}   // namespace f4m_142bcedf0

// @f4 0x142bcedf0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformComponentFormIDKeySC''
namespace f4m_142bcee00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformComponentFormIDKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformComponentFormIDKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformComponentFormIDKeySC); }
}   // namespace f4m_142bcee00

// @f4 0x142bcee00
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformComponentOwnersKeySC''
namespace f4m_142bcee10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformComponentOwnersKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformComponentOwnersKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformComponentOwnersKeySC); }
}   // namespace f4m_142bcee10

// @f4 0x142bcee10
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformComponentsKeySC''
namespace f4m_142bcee20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformComponentsKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformComponentsKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformComponentsKeySC); }
}   // namespace f4m_142bcee20

// @f4 0x142bcee20
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformCountKeySC''
namespace f4m_142bcee30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformCountKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformCountKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformCountKeySC); }
}   // namespace f4m_142bcee30

// @f4 0x142bcee30
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformDamageTypeKeySC''
namespace f4m_142bcee40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformDamageTypeKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformDamageTypeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformDamageTypeKeySC); }
}   // namespace f4m_142bcee40

// @f4 0x142bcee40
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformDiffRatingKeySC''
namespace f4m_142bcee50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformDiffRatingKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformDiffRatingKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformDiffRatingKeySC); }
}   // namespace f4m_142bcee50

// @f4 0x142bcee50
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformDifferenceKeySC''
namespace f4m_142bcee60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformDifferenceKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformDifferenceKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformDifferenceKeySC); }
}   // namespace f4m_142bcee60

// @f4 0x142bcee60
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformDurationKeySC''
namespace f4m_142bcee70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformDurationKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformDurationKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformDurationKeySC); }
}   // namespace f4m_142bcee70

// @f4 0x142bcee70
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformEquipStateKeySC''
namespace f4m_142bcee80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformEquipStateKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformEquipStateKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformEquipStateKeySC); }
}   // namespace f4m_142bcee80

// @f4 0x142bcee80
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformFavIconTypeKeySC''
namespace f4m_142bcee90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformFavIconTypeKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformFavIconTypeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformFavIconTypeKeySC); }
}   // namespace f4m_142bcee90

// @f4 0x142bcee90
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformFavoriteItemsKeySC''
namespace f4m_142bceea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformFavoriteItemsKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformFavoriteItemsKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformFavoriteItemsKeySC); }
}   // namespace f4m_142bceea0

// @f4 0x142bceea0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformFavoriteKeySC''
namespace f4m_142bceeb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformFavoriteKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformFavoriteKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformFavoriteKeySC); }
}   // namespace f4m_142bceeb0

// @f4 0x142bceeb0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformFilterFlagKeySC''
namespace f4m_142bceec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformFilterFlagKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformFilterFlagKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformFilterFlagKeySC); }
}   // namespace f4m_142bceec0

// @f4 0x142bceec0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformFormIDKeySC''
namespace f4m_142bceed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformFormIDKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformFormIDKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformFormIDKeySC); }
}   // namespace f4m_142bceed0

// @f4 0x142bceed0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformHPGainKeySC''
namespace f4m_142bceee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformHPGainKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformHPGainKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformHPGainKeySC); }
}   // namespace f4m_142bceee0

// @f4 0x142bceee0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformHolotapeKeySC''
namespace f4m_142bceef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformHolotapeKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformHolotapeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformHolotapeKeySC); }
}   // namespace f4m_142bceef0

// @f4 0x142bceef0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformInvComponentKeySC''
namespace f4m_142bcef00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformInvComponentKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformInvComponentKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformInvComponentKeySC); }
}   // namespace f4m_142bcef00

// @f4 0x142bcef00
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformInvFilterNameSC''
namespace f4m_142bcef10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformInvFilterNameSC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformInvFilterNameSC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformInvFilterNameSC); }
}   // namespace f4m_142bcef10

// @f4 0x142bcef10
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformInvSelectedItemSC''
namespace f4m_142bcef20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformInvSelectedItemSC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformInvSelectedItemSC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformInvSelectedItemSC); }
}   // namespace f4m_142bcef20

// @f4 0x142bcef20
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformInventoryRootObjectNameSC''
namespace f4m_142bcef30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformInventoryRootObjectNameSC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC); }
}   // namespace f4m_142bcef30

// @f4 0x142bcef30
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformIsLegendaryKeySC''
namespace f4m_142bcef40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformIsLegendaryKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformIsLegendaryKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformIsLegendaryKeySC); }
}   // namespace f4m_142bcef40

// @f4 0x142bcef40
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformItemCardAccuracyKeySC''
namespace f4m_142bcef50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformItemCardAccuracyKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC); }
}   // namespace f4m_142bcef50

// @f4 0x142bcef50
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformItemCardChargeKeySC''
namespace f4m_142bcef60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardChargeKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformItemCardChargeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardChargeKeySC); }
}   // namespace f4m_142bcef60

// @f4 0x142bcef60
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformItemCardDamageKeySC''
namespace f4m_142bcef70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardDamageKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformItemCardDamageKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardDamageKeySC); }
}   // namespace f4m_142bcef70

// @f4 0x142bcef70
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformItemCardDefenseRatingKeySC''
namespace f4m_142bcef80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformItemCardDefenseRatingKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC); }
}   // namespace f4m_142bcef80

// @f4 0x142bcef80
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformItemCardHPKeySC''
namespace f4m_142bcef90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardHPKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformItemCardHPKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardHPKeySC); }
}   // namespace f4m_142bcef90

// @f4 0x142bcef90
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformItemCardHealthKeySC''
namespace f4m_142bcefa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardHealthKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformItemCardHealthKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardHealthKeySC); }
}   // namespace f4m_142bcefa0

// @f4 0x142bcefa0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformItemCardRangeKeySC''
namespace f4m_142bcefb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardRangeKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformItemCardRangeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardRangeKeySC); }
}   // namespace f4m_142bcefb0

// @f4 0x142bcefb0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformItemCardRatioFormatSC''
namespace f4m_142bcefc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardRatioFormatSC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformItemCardRatioFormatSC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardRatioFormatSC); }
}   // namespace f4m_142bcefc0

// @f4 0x142bcefc0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformItemCardRoFKeySC''
namespace f4m_142bcefd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardRoFKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformItemCardRoFKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardRoFKeySC); }
}   // namespace f4m_142bcefd0

// @f4 0x142bcefd0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformItemCardValueKeySC''
namespace f4m_142bcefe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardValueKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformItemCardValueKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardValueKeySC); }
}   // namespace f4m_142bcefe0

// @f4 0x142bcefe0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformItemCardWeightKeySC''
namespace f4m_142bceff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardWeightKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformItemCardWeightKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardWeightKeySC); }
}   // namespace f4m_142bceff0

// @f4 0x142bceff0
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformNodeIDKeySC''
namespace f4m_142bcf000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformNodeIDKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformNodeIDKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformNodeIDKeySC); }
}   // namespace f4m_142bcf000

// @f4 0x142bcf000
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformPaperdollKeySC''
namespace f4m_142bcf010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformPaperdollKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformPaperdollKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformPaperdollKeySC); }
}   // namespace f4m_142bcf010

// @f4 0x142bcf010
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformPrecisionKeySC''
namespace f4m_142bcf020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformPrecisionKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformPrecisionKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformPrecisionKeySC); }
}   // namespace f4m_142bcf020

// @f4 0x142bcf020
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformScaleWithDurationKeySC''
namespace f4m_142bcf030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformScaleWithDurationKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformScaleWithDurationKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformScaleWithDurationKeySC); }
}   // namespace f4m_142bcf030

// @f4 0x142bcf030
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformShowAsDescriptionKeySC''
namespace f4m_142bcf040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformShowAsDescriptionKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC); }
}   // namespace f4m_142bcf040

// @f4 0x142bcf040
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformShowAsPercentKeySC''
namespace f4m_142bcf050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformShowAsPercentKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformShowAsPercentKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformShowAsPercentKeySC); }
}   // namespace f4m_142bcf050

// @f4 0x142bcf050
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformSortModeSC''
namespace f4m_142bcf060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformSortModeSC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformSortModeSC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformSortModeSC); }
}   // namespace f4m_142bcf060

// @f4 0x142bcf060
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformTaggedForSearchKeySC''
namespace f4m_142bcf070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformTaggedForSearchKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformTaggedForSearchKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformTaggedForSearchKeySC); }
}   // namespace f4m_142bcf070

// @f4 0x142bcf070
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformTextKeySC''
namespace f4m_142bcf080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformTextKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformTextKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformTextKeySC); }
}   // namespace f4m_142bcf080

// @f4 0x142bcf080
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformUnderwearKeySC''
namespace f4m_142bcf090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformUnderwearKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformUnderwearKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformUnderwearKeySC); }
}   // namespace f4m_142bcf090

// @f4 0x142bcf090
// `dynamic atexit destructor for 'PipboyInventoryMenu::ScaleformValueKeySC''
namespace f4m_142bcf0a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformValueKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformValueKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformValueKeySC); }
}   // namespace f4m_142bcf0a0
