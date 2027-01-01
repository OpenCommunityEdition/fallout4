#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <utility>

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

// @f4 0x142bcedb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bcedc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bcedc0
