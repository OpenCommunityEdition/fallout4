#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <new>
#include "TESObjectREFR.h"
#include <cstdint>
#include <BSTArray.h>
#include <cstddef>
#include "BSScrapArray.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"
#include <float.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b1a960
// ExamineMenu::ShouldHandleEvent   examinemenu.cpp:4399
namespace f4m_140b1a970 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t);
extern uint64_t ExamineConfirmMenu_pConfirmCallback;
uint64_t WorkbenchMenuBase_ShouldHandleEvent();
uint64_t UserEvents_QLTrigger();
uint64_t UserEvents_QRTrigger();
uint64_t UserEvents_QLeftStick();

char ExamineMenu_ShouldHandleEvent(int64_t argument1,int64_t *argument2)

{
  int64_t *value1;
  int64_t *destination2;
  char value3;
  
  value3 = (char)(WorkbenchMenuBase_ShouldHandleEvent());
  if (((*(char *)(argument1 + 0x2e1) == '\0') && (*(char *)(argument1 + 0x2e2) == '\0')) &&
     (value3 == '\0')) {
    if (*(char *)(argument1 + 0x5dd) != '\0') {
      value1 = (int64_t *)UserEvents_QLTrigger();
      destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2));
      if (*destination2 != *value1) {
        value1 = (int64_t *)UserEvents_QRTrigger();
        destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback2*>((*argument2 + 0x10)))((uint64_t)(argument2));
        if (*destination2 != *value1) {
          value1 = (int64_t *)UserEvents_QLeftStick();
          destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback3*>((*argument2 + 0x10)))((uint64_t)(argument2));
          if (*destination2 != *value1) {
            return '\0';
          }
        }
      }
      return '\x01';
    }
    if (ExamineConfirmMenu_pConfirmCallback != 0) {
      value1 = (int64_t *)UserEvents_QLeftStick();
      destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback4*>((*argument2 + 0x10)))((uint64_t)(argument2));
      value3 = *destination2 == *value1;
    }
  }
  return value3;
}
}   // namespace f4m_140b1a970

// @f4 0x140b1c7b0
// ExamineMenu::GetInitialObjectInstanceExtra   examinemenu.cpp:3836
namespace f4m_140b1c7c0 {
struct BSReadWriteLock_140b1c7c0
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140b1c7c0
{
    explicit BSAutoWriteLock_140b1c7c0(BSReadWriteLock_140b1c7c0* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_140b1c7c0() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_140b1c7c0* lock;
};

struct Key_140b1c7c0
{
    uint64_t unused;            // 0x00
    uint32_t flags;             // 0x08
    uint32_t pad0c;
    char* heapName;             // 0x10

    const uint16_t* Name() const
    {
        return (flags & 0x80000000) ? (const uint16_t*)&heapName : (const uint16_t*)heapName;
    }
};

struct Node_140b1c7c0
{
    char pad00[8];
    char entries[0x18];                 // 0x08
    BSReadWriteLock_140b1c7c0 lock;     // 0x20
};

struct Entry_140b1c7c0
{
    Key_140b1c7c0 key;
    uint64_t pad18;
};

void* BGSInventoryInterface_RequestInventoryItem(void* owner, const Key_140b1c7c0* key) throw();
void* BaseExtraList_GetExtraData(void* entries, uint8_t kind) throw();
void* GetIndexedStackNodeValue(const void* stack, unsigned int index);

extern void* DAT_1458d4980;
extern Key_140b1c7c0 InventoryUserUIInterface_INVALID_ENTRY;

class CookingMenu_140b1c7c0
{
public:
    void* ExamineMenu_GetInitialObjectInstanceExtra();

    char pad00[0x3d0];
    Entry_140b1c7c0* entries;           // 0x3d0
    char pad3d8[8];
    uint32_t entryCount;                // 0x3e0
    char pad3e4[4];
    bool filterDisabled;                // 0x3e8
};

int ExamineMenu_GetSelectedIndex(CookingMenu_140b1c7c0* menu) throw();

void* CookingMenu_140b1c7c0::ExamineMenu_GetInitialObjectInstanceExtra()
{
    int index = ExamineMenu_GetSelectedIndex(this);
    const Key_140b1c7c0* key;
    if (!filterDisabled && index >= 0 && (uint32_t)index < entryCount)
        key = &entries[(uint32_t)index].key;
    else
        key = &InventoryUserUIInterface_INVALID_ENTRY;

    void* owner = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, key);
    if (owner)
    {
        Node_140b1c7c0* node = (Node_140b1c7c0*)GetIndexedStackNodeValue(owner, *key->Name());
        if (node)
        {
            void* found;
            {
                BSAutoWriteLock_140b1c7c0 guard(&node->lock);
                found = BaseExtraList_GetExtraData(node->entries, 0x35);
            }
            return found;
        }
    }
    return 0;
}
}   // namespace f4m_140b1c7c0

// @f4 0x140b1c940
// ExamineMenu::GetItemExtraDataList   examinemenu.cpp:4618
namespace f4m_140b1c950 {
struct Entry {
    uint8_t pad0[0x8];
    uint32_t flags;
    uint32_t pad1;
    uint8_t* name;
    uint64_t extra;
};

struct Object {
    uint8_t pad0[0x3d0];
    Entry* entries;
    uint8_t pad3d8[0x8];
    uint32_t count;
    uint32_t pad3;
    uint8_t flag;
};

struct Item {
    uint8_t pad0[0x18];
    void* value;
};

extern Entry InventoryUserUIInterface_INVALID_ENTRY;
extern void* DAT_1458d4980;
int ExamineMenu_GetSelectedIndex(void* obj);
void* BGSInventoryInterface_RequestInventoryItem(void* a, void* b);
Item* BGSInventoryItem_GetStackAt(void* a, uint32_t b);

void* ExamineMenu_GetItemExtraDataList(Object* obj)
{
    int index = ExamineMenu_GetSelectedIndex(obj);
    Entry* entry;
    if (obj->flag == 0 && index >= 0 && (uint32_t)index < obj->count) {
        entry = obj->entries + (uint32_t)index;
    } else {
        entry = &InventoryUserUIInterface_INVALID_ENTRY;
    }
    void* found = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, entry);
    if (found != nullptr) {
        uint16_t* str;
        if (entry->flags & 0x80000000) {
            str = (uint16_t*)((uint8_t*)entry + 0x10);
        } else {
            str = (uint16_t*)entry->name;
        }
        Item* item = BGSInventoryItem_GetStackAt(found, *str);
        if (item != nullptr) {
            return item->value;
        }
    }
    return nullptr;
}
}   // namespace f4m_140b1c950

// @f4 0x140b1d100
// ExamineMenu::SetInspectModeState   examinemenu.cpp:2267
namespace f4m_140b1d110 {
struct MovieObjectInterface;
struct MovieValue;
struct FixedString;

bool Value_ObjectInterface_GotoAndPlay(MovieObjectInterface* interface, void* object, const char* name, bool enabled);
uint32_t Value_ObjectInterface_GetArraySize(MovieObjectInterface* interface, void* object);
bool Value_ObjectInterface_GetElement(MovieObjectInterface* interface, void* object, uint32_t index, MovieValue* result);
bool Value_ObjectInterface_GetMember(MovieObjectInterface* interface, void* object, const char* name,
                   MovieValue* result, bool displayObject);
bool Value_ObjectInterface_Invoke(MovieObjectInterface* interface, void* object, MovieValue* result,
                   const char* name, const MovieValue* arguments, size_t count, bool displayObject);
void Value_ObjectInterface_ObjectRelease(MovieObjectInterface* interface, MovieValue* value, void* object);
bool Value_ObjectInterface_SetMember(MovieObjectInterface* interface, void* object, const char* name,
                   const MovieValue* value, bool displayObject);

struct MovieValue {
    enum Type {
        Undefined = 0,
        Integer = 3,
        Array = 9,
        DisplayObject = 10,
        TypeMask = 0x8f
    };

    MovieObjectInterface* interface;
    uint32_t type;
    union {
        int32_t integer;
        bool boolean;
        void* object;
    } data;
    uintptr_t managedState;

    MovieValue() : interface(0), type(Undefined) {}
    explicit MovieValue(int32_t value) : interface(0), type(Integer) { data.integer = value; }

    bool IsDisplayObject() const { return (type & TypeMask) == DisplayObject; }
    bool IsArray() const { return (type & TypeMask) == Array; }
    bool IsManaged() const { return (static_cast<uint8_t>(type >> 6) & 1) != 0; }

    bool GetMember(const char* name, MovieValue& result) const
    {
        return Value_ObjectInterface_GetMember(interface, data.object, name, &result, IsDisplayObject());
    }

    void SetMember(const char* name, const MovieValue& value) const
    {
        Value_ObjectInterface_SetMember(interface, data.object, name, &value, IsDisplayObject());
    }

    void Invoke(const char* name) const
    {
        Value_ObjectInterface_Invoke(interface, data.object, 0, name, 0, 0, IsDisplayObject());
    }

    void SetMovieState(const char* name, bool enabled) const
    {
        Value_ObjectInterface_GotoAndPlay(interface, data.object, name, enabled);
    }

    uint32_t ArraySize() const
    {
        return Value_ObjectInterface_GetArraySize(interface, data.object);
    }

    void GetElement(uint32_t index, MovieValue& value) const
    {
        Value_ObjectInterface_GetElement(interface, data.object, index, &value);
    }

    void Release()
    {
        if (IsManaged())
            Value_ObjectInterface_ObjectRelease(interface, this, data.object);
    }

    void Clear()
    {
        if (IsManaged()) {
            Value_ObjectInterface_ObjectRelease(interface, this, data.object);
            interface = 0;
        }
        type = Undefined;
    }
};

enum MenuMode {
    Inspect,
    ModSelect,
    ItemSelect,
    FilterSelect
};

struct WorkshopModMenu {
    const void* methods;

    template <class Field>
    Field& FieldAt(size_t offset)
    {
        return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(this) + offset);
    }

    void RefreshPreview()
    {
        typedef void (*Method)(WorkshopModMenu*);
        static_cast<const Method*>(methods)[0x150 / sizeof(Method)](this);
    }

    void SetSelectionMode(bool selecting)
    {
        typedef void (*Method)(WorkshopModMenu*, bool);
        static_cast<const Method*>(methods)[0x170 / sizeof(Method)](this, selecting);
    }

    void ExamineMenu_SetInspectModeState(MenuMode mode);
};

void ExamineMenu_UpdateRequiredPartsList(WorkshopModMenu* menu);
void ExamineMenu_UpdateItemSelectList(WorkshopModMenu* menu);
const FixedString* InterfaceStrings_QSoundMenuCancel();
const char* BSFixedString_QString(const FixedString* name);
void UIUtils_PlayMenuSound(const char* soundName);

static inline void PlayCancelSound()
{
    UIUtils_PlayMenuSound(BSFixedString_QString(InterfaceStrings_QSoundMenuCancel()));
}

void WorkshopModMenu::ExamineMenu_SetInspectModeState(MenuMode mode)
{
    const size_t menuMovieOffset = 0x20;
    const size_t itemCountOffset = 0x2e0;
    const size_t modeOffset = 0x368;
    const size_t selectionMovieOffset = 0x468;
    const size_t itemListOffset = 0x5a0;
    const size_t filterListOffset = 0x5c0;
    const size_t transitionOffset = 0x5e8;
    const size_t inspectOffset = 0x5e9;

    if (mode == Inspect) {
        FieldAt<bool>(inspectOffset) = true;
        FieldAt<MovieValue>(selectionMovieOffset).SetMovieState("InspectMode", true);
        FieldAt<bool>(transitionOffset) = true;
        SetSelectionMode(false);
    } else if (mode == ModSelect) {
        if (FieldAt<uint32_t>(itemCountOffset) > 0) {
            const MenuMode previousMode = FieldAt<MenuMode>(modeOffset);
            FieldAt<bool>(inspectOffset) = false;
            if (previousMode != ItemSelect) {
                RefreshPreview();
                FieldAt<MovieValue>(menuMovieOffset).Invoke("StartModSelect");
            } else {
                ExamineMenu_UpdateRequiredPartsList(this);
                MovieValue unselected(-1);
                FieldAt<MovieValue>(itemListOffset).SetMember("selectedIndex", unselected);
                unselected.Release();
            }
            FieldAt<bool>(transitionOffset) = true;
        } else {
            mode = FieldAt<MenuMode>(modeOffset);
            PlayCancelSound();
        }
        SetSelectionMode(true);
    } else if (mode == ItemSelect) {
        MovieValue modLists;
        FieldAt<MovieValue>(selectionMovieOffset).GetMember("ModLists", modLists);
        if (modLists.IsDisplayObject())
            modLists.SetMovieState("StartItemSelect", false);

        FieldAt<MovieValue>(itemListOffset).Invoke("GrabFocus");
        MovieValue first(0);
        FieldAt<MovieValue>(itemListOffset).SetMember("selectedIndex", first);
        ExamineMenu_UpdateItemSelectList(this);

        MovieValue entries;
        if (FieldAt<MovieValue>(itemListOffset).GetMember("entryList", entries) && entries.IsArray()) {
            for (uint32_t index = 0; index < entries.ArraySize(); ++index) {
                MovieValue entry;
                MovieValue reset;
                MovieValue accounted;
                reset.type = MovieValue::Integer;
                reset.data.integer = 0;
                entries.GetElement(index, entry);
                if (entry.GetMember("accountedFor", accounted))
                    entry.SetMember("accountedFor", reset);
                accounted.Clear();
                reset.Clear();
                entry.Release();
            }
        }
        entries.Clear();
        first.Clear();
        modLists.Release();
    } else if (mode == FilterSelect) {
        MovieValue& filters = FieldAt<MovieValue>(filterListOffset);
        const bool isDisplay = filters.IsDisplayObject();
        MovieValue empty;
        if (isDisplay && FieldAt<MovieValue>(filterListOffset).GetMember("filterEmpty", empty) && !empty.data.boolean)
            filters.Invoke("GrabFocus");
        else
            PlayCancelSound();
        empty.Release();
    }

    FieldAt<MenuMode>(modeOffset) = mode;
}
}   // namespace f4m_140b1d110

// @f4 0x140b1d8d0
// ExamineMenu::RenameCurrent   examinemenu.cpp:4609
namespace f4m_140b1d8e0 {
class TESBoundObject;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name)
    class Stack;

    // A test that picks a stack.  src: PC_PDB_2019 (class name and virtual order)
    class StackDataCompareFunctor {
    public:
        virtual bool CompareData(const Stack& arStack) = 0;
        // src: PC_PDB_2019 (bound name)
        virtual bool UseDefaultStackIfNoMatch() const;
    };
    // The test that picks the stack with an ID.  src: PC_PDB_2019 (class name); layout src: modding community
    // (CommonLibF4)
    class CheckStackIDFunctor : public StackDataCompareFunctor {
    public:
        explicit CheckStackIDFunctor(unsigned int auiStackID) : stackID(auiStackID) {}
        // src: PC_PDB_2019 (bound name)
        virtual bool CompareData(const Stack& arStack);
        unsigned int stackID;
    };
    // A change written to a stack.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : shouldSplitStacks(true), transferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;
        bool shouldSplitStacks;
        bool transferEquippedToSplitStack;
    };
    // The change that sets a stack's name.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class WriteTextExtra : public StackDataWriteFunctor {
    public:
        explicit WriteTextExtra(const char* apText) : textExtra(apText) {}
        // src: PC_PDB_2019 (bound name)
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);
        const char* textExtra;
    };
};

// The items of a reference.  src: PC_PDB_2019 (class name)
class BGSInventoryList {
public:
    // src: PC_PDB_2019 (bound name)
    static bool StandardObjectCompareCallbackFn(TESBoundObject* apObject1, TESBoundObject* apObject2);
};

// A placed object.  src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompare,
        BGSInventoryItem::StackDataWriteFunctor& arWrite, bool (*apObjCompFn)(TESBoundObject*, TESBoundObject*),
        bool abAlwaysContinue);
};
// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public TESObjectREFR {
public:
    // The player.  src: modding community (CommonLibF4 PlayerCharacter::GetSingleton)
    static PlayerCharacter* GetSingleton() { return pPlayer; }

    // The player singleton.  src: reasoned
    static PlayerCharacter* pPlayer;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }
    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t stackCount;                     // +0C
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint8_t pad18[8];
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !updating && index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)]
                                                                            : InventoryUserUIInterface_INVALID_ENTRY;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool updating;                            // +78
    uint8_t pad79[7];
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    // src: PC_PDB_2019 (vtable entry name)
    virtual TESBoundObject* GetCurrentObj();
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    int GetSelectedIndex() const;
    virtual void RenameCurrent(const char* apNewName);

public:
    uint8_t pad08[0x368];
    InventoryUserUIInterface InvInterface;            // +370
};

// Gives the selected stack of the player's item a new name.  src: PC_PDB_2019 0x140b1d8e0
void ExamineMenu::RenameCurrent(const char* apNewName)
{
    BGSInventoryItem::CheckStackIDFunctor comparefunc(InvInterface.GetEntry(GetSelectedIndex()).GetFirstStack());
    BGSInventoryItem::WriteTextExtra writefunc(apNewName);
    PlayerCharacter::GetSingleton()->FindAndWriteStackDataForInventoryItem(GetCurrentObj(), comparefunc, writefunc,
        BGSInventoryList::StandardObjectCompareCallbackFn, false);
}
}   // namespace f4m_140b1d8e0

// @f4 0x140b1d9a0
// ExamineMenu::GetInitialInstanceData   examinemenu.cpp:3823
namespace f4m_140b1d9b0 {
class RefCounted {
public:
    virtual ~RefCounted();

    volatile long refCount;
};

template<class T> struct BSTSmartPointer {
    __forceinline BSTSmartPointer& operator=(T* rhs) {
        T* old = object;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement(&rhs->refCount);
            }
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* object;
};

struct KeyEntry {
    __forceinline uint16_t* GetData() { return (capacityAndFlags & 0x80000000) ? reinterpret_cast<uint16_t*>(local) : heap; }

    uint64_t size;
    uint32_t capacityAndFlags;
    uint32_t unk0c;
    union {
        uint16_t* heap;
        uint8_t local[0x10];
    };
};

extern KeyEntry InventoryUserUIInterface_INVALID_ENTRY;
extern void* DAT_1458d4980;
void* BGSInventoryInterface_RequestInventoryItem(void* manager, KeyEntry* entry);
void* BGSInventoryItem_GetExtraDataAt(void* table, uint16_t key);
RefCounted* ExtraDataList_GetInstanceData(void* record);

struct KeyList {
    void ExamineMenu_GetInitialInstanceData(BSTSmartPointer<RefCounted>* result);
    int32_t ExamineMenu_GetSelectedIndex();

    uint8_t unk00[0x3d0];
    KeyEntry* entries;
    uint64_t unk3d8;
    uint32_t count;
    uint32_t unk3e4;
    bool disabled;
};

// Looks up the record for the current entry.
void KeyList::ExamineMenu_GetInitialInstanceData(BSTSmartPointer<RefCounted>* result) {
    int32_t index = ExamineMenu_GetSelectedIndex();
    KeyEntry* entry = !disabled && index >= 0 && static_cast<uint32_t>(index) < count ? &entries[static_cast<uint32_t>(index)] : &InventoryUserUIInterface_INVALID_ENTRY;
    RefCounted* found;
    void* table = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, entry);
    void* record;
    if (table && (record = BGSInventoryItem_GetExtraDataAt(table, *entry->GetData())) != 0) {
        found = ExtraDataList_GetInstanceData(record);
    } else {
        found = 0;
    }
    *result = found;
}
}   // namespace f4m_140b1d9b0

// @f4 0x140b1f860
// ExamineMenu::GetIsValidInventoryItem   examinemenu.cpp:3998
namespace f4m_140b1f870 {
class BGSKeyword;
class TBO_InstanceData;
class TESForm {
public:
    enum { kArmor = 0x1d };

    uint8_t GetFormType() const {
        return *reinterpret_cast<const uint8_t*>(reinterpret_cast<const char*>(this) + 0x1a);
    }
};
class TESBoundObject : public TESForm {};

class IKeywordFormBase {
public:
    typedef bool (*HasKeywordFn)(const IKeywordFormBase*, const BGSKeyword*, const TBO_InstanceData*);
    const HasKeywordFn* GetKeywordVTable() const {
        return *reinterpret_cast<const HasKeywordFn* const*>(this);
    }
};
class TESObjectARMO : public TESBoundObject {
public:
    const IKeywordFormBase& GetKeywordForm() const {
        return *reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this) + 0x210);
    }
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    TBO_InstanceData* GetInstanceData(unsigned int stackID) const;
};
namespace InventoryUserUIUtils {
bool IsValidItem(const BGSInventoryItem&, unsigned int);
}

// The special form exempted from the standard inventory test.
extern "C" TESBoundObject* DAT_1459dcc90;
// Returns the configured power-armor keyword if the default form is a keyword.
extern "C" BGSKeyword* PowerArmor_GetArmorKeyword();

class ExamineMenu {
    bool IsInspectMode() const {
        return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x5ed);
    }

protected:
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem&, unsigned int) const;
};

// src: PC_PDB_2019 0x140b1f870
bool ExamineMenu::GetIsValidInventoryItem(const BGSInventoryItem& item, unsigned int stackID) const
{
    bool valid = InventoryUserUIUtils::IsValidItem(item, stackID);
    if (!valid && DAT_1459dcc90 == item.object)
        valid = true;
    if (valid && !IsInspectMode()) {
        const TESBoundObject* object = item.object;
        if (object && object->GetFormType() == TESForm::kArmor) {
            const IKeywordFormBase& keywordForm = static_cast<const TESObjectARMO*>(object)->GetKeywordForm();
            const IKeywordFormBase::HasKeywordFn* vtable = keywordForm.GetKeywordVTable();
            const TBO_InstanceData* instance = item.GetInstanceData(stackID);
            if (vtable[1](&keywordForm, PowerArmor_GetArmorKeyword(), instance))
                return false;
        }
        return true;
    }
    return valid;
}
}   // namespace f4m_140b1f870

// @f4 0x140b20a60
// ExamineMenu::SetDataForConditionCheck   examinemenu.cpp:4716
namespace f4m_140b20a70 {
struct Key_140b20a70
{
    uint64_t unused;            // 0x00
    uint32_t flags;             // 0x08
    uint32_t pad0c;
    char* heapName;             // 0x10

    const uint16_t* Name() const
    {
        return (flags & 0x80000000) ? (const uint16_t*)&heapName : (const uint16_t*)heapName;
    }
};

struct Entry_140b20a70
{
    Key_140b20a70 key;
    uint64_t pad18;
};

void* BGSInventoryInterface_RequestInventoryItem(void* owner, const Key_140b20a70* key) throw();
void* ExtraDataList_GetInstanceData(void* node) throw();
void* GetIndexedStackNodeValue(const void* stack, unsigned int index);

extern void* DAT_1458d4980;
extern Key_140b20a70 InventoryUserUIInterface_INVALID_ENTRY;
extern void* nsUIUtils_pModdedObject;
extern void* nsUIUtils_pModdedInstanceData;

class CookingMenu_140b20a70
{
public:
    void ExamineMenu_SetDataForConditionCheck();

    char pad00[0x3d0];
    Entry_140b20a70* entries;           // 0x3d0
    char pad3d8[8];
    uint32_t entryCount;                // 0x3e0
    char pad3e4[4];
    bool filterDisabled;                // 0x3e8
};

int ExamineMenu_GetSelectedIndex(CookingMenu_140b20a70* menu) throw();

void CookingMenu_140b20a70::ExamineMenu_SetDataForConditionCheck()
{
    int index = ExamineMenu_GetSelectedIndex(this);
    const Key_140b20a70* key;
    if (!filterDisabled && index >= 0 && (uint32_t)index < entryCount)
        key = &entries[(uint32_t)index].key;
    else
        key = &InventoryUserUIInterface_INVALID_ENTRY;

    void* owner = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, key);
    void* node = owner;
    void* first;
    if (owner)
    {
        node = GetIndexedStackNodeValue(owner, *key->Name());
        first = *(void**)owner;
    }
    else
        first = 0;
    nsUIUtils_pModdedObject = first;
    if (node)
        nsUIUtils_pModdedInstanceData = ExtraDataList_GetInstanceData(node);
    else
        nsUIUtils_pModdedInstanceData = 0;
}
}   // namespace f4m_140b20a70

// @f4 0x140b20b30
// ExamineMenu::AddLooseModToModChoiceArray   examinemenu.cpp:4707
namespace f4m_140b20b40 {
struct List_140b20b40
{
    void BSTArray_Add(uint32_t unk, void* item, uint32_t flag);
};

// src: RTTI
class CookingMenu
{
public:
    bool ExamineMenu_AddLooseModToModChoiceArray(void* item, bool flag);

    uint8_t        unk000[0x2D0];
    List_140b20b40 list; // 0x2D0
};

// Passes the item on to the menu's list; always reports success.
bool CookingMenu::ExamineMenu_AddLooseModToModChoiceArray(void* item, bool flag)
{
    list.BSTArray_Add(0, item, flag);
    return true;
}
}   // namespace f4m_140b20b40

// @f4 0x140b20b60
// ExamineMenu::GetCurrentSlotKeyword   examinemenu.cpp:3911
namespace f4m_140b20b70 {
// src: PC_PDB_2019 0x140b20b70

class NiAVObject;
class BGSKeyword;

// One entry of ExamineMenu::SlotObjects: the object showing the keyword, and the keyword itself.
struct SlotObject
{
    NiAVObject*       pObject;
    BGSKeyword const* pKeyword;
};

// The engine's dynamic array: the allocator's block first, then the element count of BSTArrayBase.
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    T const& operator[](unsigned int index) const
    {
        return static_cast<T const*>(data)[index];
    }
};

namespace Scaleform {
namespace GFx {

class Value;

// Value::ObjectInterface::ObjectRelease (0x1420b9c80): lets go of the object a value holds.
void Value_ObjectInterface_ObjectRelease(void* pInterface, Value* pval, void* pdata);

class Value
{
public:
    enum ValueType
    {
        VT_Undefined     = 0x00,
        VT_Null          = 0x01,
        VT_Boolean       = 0x02,
        VT_Number        = 0x03,
        VT_String        = 0x04,
        VT_StringW       = 0x05,
        VT_Object        = 0x06,
        VT_Array         = 0x07,
        VT_Movie         = 0x08,
        VT_Sprite        = 0x09,
        VT_DisplayObject = 0x0a
    };

    // Type bits: a value can be marked for conversion and for managed release.
    enum
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask   = VTC_ConvertBit | 0x0f
    };

    union ValueUnion
    {
        double      NValue;
        int         i;
        void*       pData;
    };

    // The interface a Value that holds an object reaches the object's members through.
    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isStrict) const;
    };

    Value()
    {
        pObjectInterface = 0;
        Type = VT_Undefined;
    }

    // Lets go of the managed object the value refers to.
    void ReleaseManagedValue()
    {
        if (IsManaged())
            Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    }

    bool IsManaged() const
    {
        return ((Type >> 6) & 1) != 0;
    }

    bool IsDisplayObject() const
    {
        return (Type & VTC_TypeMask) == VT_DisplayObject;
    }

    bool IsNumber() const
    {
        return (Type & VTC_TypeMask) == VT_Number;
    }

    // Reads a member of the object; display objects take the strict member path.
    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    // The value as an unsigned integer; a negative number counts as zero.
    unsigned int GetUInt() const
    {
        const int value = mValue.i;
        return (value >= 0) ? static_cast<unsigned int>(value) : 0;
    }

private:
    ObjectInterface* pObjectInterface;   // 0x00
    unsigned int     Type;               // 0x08
    unsigned int     Pad;                // 0x0c
    ValueUnion       mValue;             // 0x10
};

} // namespace GFx
} // namespace Scaleform

class ExamineMenu
{
public:
    BGSKeyword const* GetCurrentSlotKeyword();

private:
    unsigned char                     MenuBase[0x440];   // the menu bases
    BSTArray<SlotObject, BSTArrayHeapAllocator> SlotObjects;   // 0x440
    unsigned char                     spExtraDataList[8];     // 0x458
    unsigned int                      uiSlotObjectIndex;      // 0x460
    unsigned char                     Pad0[0x508 - 0x464];
    Scaleform::GFx::Value             ModSlotList;             // 0x508
};

// src: PC_PDB_2019 0x140b20b70
BGSKeyword const* ExamineMenu::GetCurrentSlotKeyword()
{
    Scaleform::GFx::Value selectedIndex;
    if (ModSlotList.GetMember("selectedIndex", &selectedIndex) && selectedIndex.IsNumber())
        uiSlotObjectIndex = selectedIndex.GetUInt();

    const unsigned int currentSlotObjectIndex = uiSlotObjectIndex;
    BGSKeyword const* pKeyword = nullptr;
    if (currentSlotObjectIndex < SlotObjects.size)
        pKeyword = SlotObjects[currentSlotObjectIndex].pKeyword;

    selectedIndex.ReleaseManagedValue();
    return pKeyword;
}
}   // namespace f4m_140b20b70

// @f4 0x140b21590
// ExamineMenu::ShowConfirmMenu   examinemenu.cpp:4549
namespace f4m_140b215a0 {
struct MovieValue_140b24d80;

struct MovieValue_140b215a0 {
    void* objectInterface; 
    uint32_t type;         
    union {
        bool boolean;
        const char* string;
    } data;                
};

struct Menu_140b215a0 {
    uint8_t unk00[0x20];
    void* movie;           
    uint32_t flags;        
    uint32_t unk2c;
    void* root;            
    uint8_t unk38[0x5eb - 0x38];
    uint8_t enteringText;  
};

extern void* DAT_1459da210;
void Value_ObjectInterface_SetMember(void*,void*,const char*,MovieValue_140b24d80*,bool);
void Value_ObjectInterface_ObjectRelease(void*,MovieValue_140b24d80*,const char*);
void ControlMap_SetTextEntryMode(void* manager, int mode);
void* InterfaceStrings_QExamineConfirmMenu();
void BSUIMessageData_SendUIPtrMessage(void* target, int mode, void* arg);
void ExamineConfirmMenu_SetConfirmCallback(void* arg);

void ExamineMenu_ShowConfirmMenu(Menu_140b215a0* menu, void* arg1, void* arg2)
{
    if (menu->enteringText)
    {
        MovieValue_140b215a0 value;
        value.objectInterface = 0;
        value.type = 2;
        value.data.boolean = false;
        Value_ObjectInterface_SetMember(menu->movie, menu->root, "enteringText", (MovieValue_140b24d80*)&value, (menu->flags & 0x8F) == 0xA);
        if ((uint8_t)(value.type >> 6) & 1)
            Value_ObjectInterface_ObjectRelease(value.objectInterface, (MovieValue_140b24d80*)&value, value.data.string);
        ControlMap_SetTextEntryMode(DAT_1459da210, 0);
    }

    void* target = InterfaceStrings_QExamineConfirmMenu();
    BSUIMessageData_SendUIPtrMessage(target, 1, arg1);
    ExamineConfirmMenu_SetConfirmCallback(arg2);
}
}   // namespace f4m_140b215a0

// @f4 0x140b22ad0
// <lambda_15cd1ea3982c6f2dde66246c7709c1db>::operator()   examinemenu.cpp:1361
namespace f4m_140b22ae0 {
uint32_t InventoryUserUIInterfaceEntry_GetFilterFlag(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_15cd1ea3_op_call(char* arg0, char* arg1)
{
    uint32_t result1 = InventoryUserUIInterfaceEntry_GetFilterFlag(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    uint32_t value3 = *reinterpret_cast<uint32_t*>(value2);
    if (result1 == value3) {
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>(value4);
        *reinterpret_cast<uint32_t*>(value5) = value6;
    }
    char* value9 = *reinterpret_cast<char**>((arg0 + 0x10));
    *reinterpret_cast<uint32_t*>(value9) += 1;
    char* value10 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint32_t value11 = *reinterpret_cast<uint32_t*>(value10);
    bool value12 = value11 == 0xFFFFFFFF;
    return value12;
}
}   // namespace f4m_140b22ae0

// @f4 0x140b28eb0
// <lambda_e785bbf9323072bdfd71afa82df7e83f>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140b28ec0 {
// addr: 0x140333c40
// src: reasoned

struct TESForm_140333c40
{
    void* vtable;
    uint8_t unk08[8];
    uint32_t flags;
    uint32_t formID;

    bool IsFlagged() const { return (flags >> 7) & 1; }
};

TESForm_140333c40* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_140333c40
{
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_140333c40
{
    int lambda_f844683a_op_call(TESForm_140333c40* form, uint8_t value, uint8_t);
};

struct VisitContext_140333c40
{
    bool* skipFlagged;
    Target_140333c40* target;

    int Visit(TESForm_140333c40* form, const Entry_140333c40* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlagged()))
            result = target->lambda_f844683a_op_call(form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor_140333c40
{
    VisitContext_140333c40* context;

    int lambda_e785bbf9_op_call(const Entry_140333c40* entry);
};

int EntryVisitor_140333c40::lambda_e785bbf9_op_call(const Entry_140333c40* entry)
{
    int result = 1;
    TESForm_140333c40* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140b28ec0

// @f4 0x140b2ab00
// BSTArray<BSTTuple<BGSComponent *,unsigned char>,BSTArrayHeapAllocator>::ForEach<<lambda_889f7d8b20ef4d2199d8513aac8e41c8> >   bstarray.h:700
namespace f4m_140b2ab10 {
struct Entry_140b2ab10
{
	void* object;       // 0x00
	uint8_t flag;       // 0x08
};


int lambda_889f7d8b_op_call(void* visitor, Entry_140b2ab10* entry);

struct EntryList_140b2ab10
{
	Entry_140b2ab10* data;   // 0x00
	uint32_t capacity;              // 0x08
	uint32_t pad0c;
	uint32_t size;                  // 0x10

	Entry_140b2ab10* begin() { return size == 0 ? 0 : data; }
	Entry_140b2ab10* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_6(EntryList_140b2ab10* list, void* visitor)
{
	Entry_140b2ab10* it = list->begin();
	Entry_140b2ab10* last = list->end();
	int result = 1;
	for (; it != last; ++it) {
		Entry_140b2ab10 copy;
		copy.object = it->object;
		copy.flag = it->flag;
		result = lambda_889f7d8b_op_call(visitor, &copy);
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140b2ab10

// @f4 0x140b2afb0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_ddde488787a63f4c4b81dc6805bdccbe> >   bstarray.h:688
namespace f4m_140b2afc0 {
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

uint32_t lambda_ddde4887_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_12(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_ddde4887_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2afc0

// @f4 0x140b2b370
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_4deff7196ec12613eb5ed4d5b36a6590> >   bgsobjectinstanceextra.h:188
namespace f4m_140b2b380 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_5(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData(object, &holderPtr);
}
}   // namespace f4m_140b2b380

// @f4 0x140b2b700
// TESContainer::ForEachContainerObject<<lambda_e5f0aa511819fa0e923e4039dab594df> >   tescontainer.h:183
namespace f4m_140b2b710 {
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

uint32_t lambda_bbb8598a_op_call(void* owner, Target* target);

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
        result = lambda_bbb8598a_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_6(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b710

// @f4 0x140b2b790
// TESContainer::ForEachContainerObject<<lambda_fad52c7ddfe3f9c13dcc8b87476c071c> >   tescontainer.h:183
namespace f4m_140b2b7a0 {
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

uint32_t lambda_5fbeff62_op_call(void* owner, Target* target);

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
        result = lambda_5fbeff62_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_7(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b7a0

// @f4 0x140b2b820
// InventoryUserUIInterface::ForEachEntry<<lambda_15cd1ea3982c6f2dde66246c7709c1db> >   inventoryuseruiinterface.h:199
namespace f4m_140b2b830 {
struct SearchState_140b2b830
{
    uint8_t unk00[0x60];    
    uint8_t* elements;      
    uint8_t unk68[8];       
    uint32_t count;         
    uint8_t unk74[4];       
    uint8_t stopFlag;       
};

struct MatchContext_140b2b830
{
    int32_t* expected;      
    int32_t* matchIndex;    
    int32_t* counter;       
};

int InventoryUserUIInterfaceEntry_GetFilterFlag(uint8_t* element);

void InventoryUserUIInterface_ForEachEntry(SearchState_140b2b830* state, MatchContext_140b2b830* context)
{
    uint32_t n = state->count;

    uint8_t* end = 0;
    uint8_t* begin = end;
    if (n != 0)
    {
        begin = state->elements;
        end = begin + ((uint64_t)n << 5);
    }

    for (uint8_t* element = begin; element != end; element += 0x20)
    {
        if (state->stopFlag)
            break;

        int result = InventoryUserUIInterfaceEntry_GetFilterFlag(element);
        if (result == *context->expected)
            *context->matchIndex = *context->counter;

        ++*context->counter;
        if (*context->matchIndex != -1)
            break;
    }
}
}   // namespace f4m_140b2b830

// @f4 0x140b2c860
// BGSObjectInstanceExtra::ForEachMod<<lambda_9ae9449e040530c657ee826d0da8cf06> >   bgsobjectinstanceextra.h:162
namespace f4m_140b2c870 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_5(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_10(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_5(owner, &saved);
}
}   // namespace f4m_140b2c870

// @f4 0x140b2ce50
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_ad144527df063e4f96ef1f7437adc3e5> >   bgsobjectinstanceextra.h:144
namespace f4m_140b2ce60 {
class BGSKeyword
{
public:
    enum KeywordType
    {
        kType_None = 0,
        kType_ComponentTechLevel = 1,
        kType_AttachPoint = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

class TESFullName
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual const char* GetFullName() const;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm, public TESFullName
        {
        public:
            uint64_t f28, f30, f38, f40, f48, f50, f58, f60;
            uint64_t f68, f70, f78, f80, f88, f90, f98, fa0;
            uint64_t fa8, fb0, fb8;
            unsigned short usAttachPointIndex;
        };
    }
}

struct ModIndexData
{
    unsigned int uiModFormID;
    unsigned char ucIndex;
    unsigned char ucRank;
    unsigned char ucOptional;
    unsigned char ucUnused;
};

struct BSDataBufferHeapAllocator
{
    unsigned char* pBuffer;
    unsigned int uiSize;
    unsigned int uiUnused;
};

template <unsigned int TCount, class Allocator>
class BSTDataBuffer : public Allocator
{
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(unsigned int auiFormID);

    template <class Functor>
    void ForEachModIndexData(const Functor& arFunctor) const;

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

struct ExamineMenuSlot
{
    void* pUnk00;
    BGSKeyword* pAttachPoint;
};

class ExamineMenuBase
{
public:
    uint64_t f000, f008, f010, f018, f020, f028, f030, f038;
    uint64_t f040, f048, f050, f058, f060, f068, f070, f078;
    uint64_t f080, f088, f090, f098, f0a0, f0a8, f0b0, f0b8;
    uint64_t f0c0, f0c8, f0d0, f0d8, f0e0, f0e8, f0f0, f0f8;
    uint64_t f100, f108, f110, f118, f120, f128, f130, f138;
    uint64_t f140, f148, f150, f158, f160, f168, f170, f178;
    uint64_t f180, f188, f190, f198, f1a0, f1a8, f1b0, f1b8;
    uint64_t f1c0, f1c8, f1d0, f1d8, f1e0, f1e8, f1f0, f1f8;
    uint64_t f200, f208, f210, f218, f220, f228, f230, f238;
    uint64_t f240, f248, f250, f258, f260, f268, f270, f278;
    uint64_t f280, f288, f290, f298, f2a0, f2a8, f2b0, f2b8;
    uint64_t f2c0, f2c8, f2d0, f2d8, f2e0, f2e8, f2f0, f2f8;
    uint64_t f300, f308, f310, f318, f320, f328, f330, f338;
    uint64_t f340, f348, f350, f358, f360, f368, f370, f378;
    uint64_t f380, f388, f390, f398, f3a0, f3a8, f3b0, f3b8;
    uint64_t f3c0, f3c8, f3d0, f3d8, f3e0, f3e8, f3f0, f3f8;
    uint64_t f400, f408, f410, f418, f420, f428, f430, f438;
};

class ExamineMenu : public ExamineMenuBase
{
public:
    ExamineMenuSlot* pSlots;
    uint64_t f448, f450, f458;
    unsigned int uiSelectedSlot;
};

struct ExamineModResult
{
    ExamineMenu* pMenu;
    BGSMod::Attachment::Mod** ppOutMod;
    unsigned char* pOutRank;
};

struct ExamineModInnerFunctor
{
    bool* pbSkipFlag;
    ExamineModResult* pResult;
};

struct lambda_ad144527df063e4f96ef1f7437adc3e5
{
    ExamineModInnerFunctor* pInner;
};

// src: PC_PDB_2019 0x140b2ce60
template <>
void BGSObjectInstanceExtra::ForEachModIndexData<lambda_ad144527df063e4f96ef1f7437adc3e5>(const lambda_ad144527df063e4f96ef1f7437adc3e5& arFunctor) const
{
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pBuf = pValues;
    if (!pBuf)
        return;

    unsigned int uiCount = 0;
    const ModIndexData* pEntries = 0;

    if (pBuf->pBuffer)
    {
        const unsigned char* pMeta = pBuf->pBuffer + pBuf->uiSize;
        if (pMeta)
        {
            unsigned int uiOffset = 0;
            for (unsigned int i = 0; i < 1; ++i)
            {
                unsigned char ucTag = pMeta[3];
                if (ucTag == 0)
                {
                    uiCount = *reinterpret_cast<const unsigned int*>(pMeta) >> 3;
                    pEntries = reinterpret_cast<const ModIndexData*>(pBuf->pBuffer + uiOffset);
                    uiCount &= 0x1fffff;
                    goto found;
                }
                if (ucTag == 0xff)
                    break;
                uiOffset += *reinterpret_cast<const unsigned int*>(pMeta) & 0xffffff;
                pMeta += 4;
            }
        }
    }
    pEntries = 0;
    uiCount = 0;

found:
    for (unsigned int uiIdx = 0; uiIdx < uiCount; ++uiIdx)
    {
        const ModIndexData& rEntry = pEntries[uiIdx];
        BGSMod::Attachment::Mod* pMod = BGSObjectInstanceExtra::GetModFromID(rEntry.uiModFormID);
        if (pMod)
        {
            ExamineModInnerFunctor* pInner = arFunctor.pInner;
            if (rEntry.ucOptional == 0)
            {
                if (!*pInner->pbSkipFlag || (static_cast<unsigned char>(pMod->iFormFlags >> 7) & 1) == 0)
                {
                    unsigned char ucRank = rEntry.ucRank;
                    ExamineModResult* pRes = pInner->pResult;
                    BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kType_AttachPoint, pMod->usAttachPointIndex);

                    ExamineMenu* pMenu = pRes->pMenu;
                    if (pKeyword == pMenu->pSlots[pMenu->uiSelectedSlot].pAttachPoint &&
                        (static_cast<unsigned char>(pMod->iFormFlags >> 7) & 1) == 0)
                    {
                        const char* pName = pMod->GetFullName();
                        if (strlen(pName) != 0)
                        {
                            *pRes->ppOutMod = pMod;
                            *pRes->pOutRank = ucRank;
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140b2ce60

// @f4 0x140b2db50
// BGSTypedFormValuePair::ForEachPair<<lambda_b0fc7712fb52f8e7abb5a621b09401fb> >   tesform.h:1571
namespace f4m_140b2db60 {
extern "C" int lambda_b0fc7712_op_call(void* self, void* a, uint32_t b);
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
void BGSTypedFormValuePair_ForEachPair_9(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_b0fc7712_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2db60

// @f4 0x140b2dfa0
// BGSMod::Container::ForEachPropertyMod<<lambda_220f705aa1db4bb0469674c43f829514> >   bgsmod_container.h:312
namespace f4m_140b2dfb0 {
// addr: 0x140b2dfb0
// src: reasoned, PC_PDB_2019 0x140b2dfb0
// BGSMod::Container::ForEachPropertyMod, instantiated for an examine-menu lambda


namespace BSContainer
{
    enum ForEachResult_140b2dfb0
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSDataBufferHeapAllocator;

template <int N, class Allocator>
class BSTDataBuffer_140b2dfb0
{
public:
    void* data;             // 0x00
    uint32_t uiCapacity;    // 0x08
    uint32_t uiUnknown;     // 0x0c
};

namespace BGSMod
{
    namespace Property
    {
        class Mod_140b2dfb0
        {
        public:
            uint64_t uiData0;       // 0x00
            uint32_t uiTarget : 11; // 0x08
            uint32_t uiType : 2;
            uint32_t uiRest : 19;
            uint32_t uiData1;       // 0x0c
        };
    }

    struct ChunkHeader_140b2dfb0
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };
}

BSContainer::ForEachResult_140b2dfb0 lambda_f287a051_op_call(void* apOwner, void* apItem, const BGSMod::Property::Mod_140b2dfb0& arMod, bool abFlag);

namespace BGSMod
{
    class ExamineModFunctor_140b2dfb0
    {
    public:
        const uint32_t* pFilter;    // 0x00
        bool* pbFoundFirst;         // 0x08
        bool* pbFoundSecond;        // 0x10
        void* pOwner;               // 0x18
        void** ppItem;              // 0x20
        const bool* pbFlag;         // 0x28

        BSContainer::ForEachResult_140b2dfb0 operator()(const Property::Mod_140b2dfb0& arMod) const
        {
            BSContainer::ForEachResult_140b2dfb0 eResult = BSContainer::kContinue;
            if (*pFilter != 3)
            {
                if (arMod.uiType == 1)
                    *pbFoundFirst = true;
                else if (arMod.uiType == 2)
                    *pbFoundSecond = true;
            }
            if (*pFilter == 3 || arMod.uiType == *pFilter)
                eResult = lambda_f287a051_op_call(pOwner, *ppItem, arMod, *pbFlag);
            return eResult;
        }
    };

    class Container : public BSTDataBuffer_140b2dfb0<2, BSDataBufferHeapAllocator>
    {
    public:
        BSContainer::ForEachResult_140b2dfb0 BGSMod_Container_ForEachPropertyMod(const ExamineModFunctor_140b2dfb0& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader_140b2dfb0* pHeader = reinterpret_cast<const ChunkHeader_140b2dfb0*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult_140b2dfb0 BGSMod::Container::BGSMod_Container_ForEachPropertyMod(const ExamineModFunctor_140b2dfb0& arFunctor) const
{
    const void* pData;
    uint32_t uiModCount;
    GetChunk(1, pData, uiModCount);
    const Property::Mod_140b2dfb0* pMods = static_cast<const Property::Mod_140b2dfb0*>(pData);
    BSContainer::ForEachResult_140b2dfb0 eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiModCount; ++i)
        eResult = arFunctor(pMods[i]);
    return eResult;
}
}   // namespace f4m_140b2dfb0

// @f4 0x140b2f3d0
// ExamineMenu::ComponentBuilderFunctor::~ComponentBuilderFunctor
namespace f4m_140b2f3e0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void ExamineMenu_ComponentBuilderFunctor_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140b2f3e0

// @f4 0x140b2f560
// ExamineMenu::FXExamineMenu::FXExamineSubMenu::~FXExamineSubMenu
namespace f4m_140b2f570 {
// FXExamineMenu_FXExamineSubMenu_dtor: runs BSGFxShaderFXTarget_dtor on its part at +0xB0, then BSGFxShaderFXTarget_dtor on itself.
// src: reasoned (name unknown)
struct Inner_140b2f570 {
    uint64_t unk00;  // 00

    void BSGFxShaderFXTarget_dtor();
};

struct Object_140b2f570 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    Inner_140b2f570 part;  // B0

    void BSGFxShaderFXTarget_dtor();
    void FXExamineMenu_FXExamineSubMenu_dtor();
};

void Object_140b2f570::FXExamineMenu_FXExamineSubMenu_dtor()
{
    part.BSGFxShaderFXTarget_dtor();
    BSGFxShaderFXTarget_dtor();
}
}   // namespace f4m_140b2f570

// @f4 0x140b2f6e0
// `anonymous namespace'::RemoveUsedCountFunc::~RemoveUsedCountFunc
namespace f4m_140b2f6f0 {
namespace Scaleform {
namespace GFx {

// A value handed between the game and a movie.  src: RTTI (nested class names), GFx SDK naming
class Value {
public:
    class ObjectInterface {
    public:
        // Visits the elements of an array value.
        class ArrVisitor {
        public:
            virtual ~ArrVisitor() throw() {}
            virtual void Visit(uint32_t index, const Value& value) = 0;
        };

        void Value_ObjectInterface_ObjectRelease(Value* value, void* data) throw();
    };

    enum { ManagedBit = 6 };

    Value() : objectInterface(0), type(0) {}
    ~Value() throw()
    {
        if (IsManaged()) {
            objectInterface->Value_ObjectInterface_ObjectRelease(this, data);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const { return (type >> ManagedBit) & 1; }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
    uint64_t unk18;
};

}  // namespace GFx
}  // namespace Scaleform

// An array visitor that keeps two values.  Its destructor is the one the compiler writes: it releases the second
// value, then the first, then ends the visitor base.  The class is a template here only so that this implicit
// destructor is emitted as a function of its own; the tag parameter stands for nothing.
template <class Tag>
class TwoValueVisitor : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    TwoValueVisitor() {}

    Scaleform::GFx::Value first;
    Scaleform::GFx::Value second;
};

template class TwoValueVisitor<int>;
}   // namespace f4m_140b2f6f0

// @f4 0x140b30040
// `anonymous namespace'::ComponentCountVerifyFunc::`scalar deleting destructor'
namespace f4m_140b30050 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ComponentCountVerifyFunc;

void ComponentCountVerifyFunc_dtor(ComponentCountVerifyFunc* object);  // ComponentCountVerifyFunc's destructor

// src: RTTI (slot 0 of ComponentCountVerifyFunc's vtable, .?AVComponentCountVerifyFunc@?A0xe745e2a6@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ComponentCountVerifyFunc* object, unsigned int flags)
{
    ComponentCountVerifyFunc_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b30050

// @f4 0x140b300a0
// ExamineMenu::`scalar deleting destructor'
namespace f4m_140b300b0 {
extern "C" void ExamineMenu_dtor(void *obj);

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
    void *ExamineMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::ExamineMenu_scalar_deleting_destructor(unsigned int flag)
{
    ExamineMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b300b0

// @f4 0x140b30130
// ExamineMenu::FXExamineMenu::`scalar deleting destructor'
namespace f4m_140b30140 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ExamineMenu_FXExamineMenu_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ExamineMenu_FXExamineMenu_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ExamineMenu_FXExamineMenu_dtor(apArg1, apArg2);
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
}   // namespace f4m_140b30140

// @f4 0x140b30190
// ExamineMenu::FXExamineMenu::FXExamineSubMenu::`scalar deleting destructor'
namespace f4m_140b301a0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Subobject{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void BSGFxShaderFXTarget_dtor();};struct Owner:Subobject{Subobject member;Owner* FXExamineMenu_FXExamineSubMenu_scalar_deleting_destructor(unsigned);};
Owner* Owner::FXExamineMenu_FXExamineSubMenu_scalar_deleting_destructor(unsigned flags){member.BSGFxShaderFXTarget_dtor();Subobject::BSGFxShaderFXTarget_dtor();if(flags&1){if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_140b301a0

// @f4 0x140b30330
// `anonymous namespace'::RemoveUsedCountFunc::`scalar deleting destructor'
namespace f4m_140b30340 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class RemoveUsedCountFunc;

void RemoveUsedCountFunc_dtor(RemoveUsedCountFunc* object);  // RemoveUsedCountFunc's destructor

// src: RTTI (slot 0 of RemoveUsedCountFunc's vtable, .?AVRemoveUsedCountFunc@?A0xe745e2a6@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RemoveUsedCountFunc* object, unsigned int flags)
{
    RemoveUsedCountFunc_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b30340

// @f4 0x140b30570
// VatsEffectControl::AddEffectOccluder   vatseffectcontrol.h:125
namespace f4m_140b30580 {
struct RefCounted_140b30580
{
    uint64_t pad;
    volatile long refCount;         // 0x08
};

struct SmartPointer_140b30580
{
    SmartPointer_140b30580(const SmartPointer_140b30580& other)
    {
        pointer = other.pointer;
        RefCounted_140b30580* p = other.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
        pointer = p;
    }

    RefCounted_140b30580* pointer;
};

struct PointerArray_140b30580 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

extern PointerArray_140b30580 VatsEffectControl_EffectOccluders;

void VatsEffectControl_AddEffectOccluder(const SmartPointer_140b30580* item)
{
    uint32_t capacity = VatsEffectControl_EffectOccluders.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&VatsEffectControl_EffectOccluders);
    uint32_t index = VatsEffectControl_EffectOccluders.base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        SmartPointer_140b30580* slot = (SmartPointer_140b30580*)VatsEffectControl_EffectOccluders.data + index;
        if (slot)
            new (slot) SmartPointer_140b30580(*item);
    }
}
}   // namespace f4m_140b30580

// @f4 0x140b316e0
// `anonymous namespace'::InspectModeRepeatHandler::ShouldHandleEvent   examinemenu.cpp:301
namespace f4m_140b316f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x10];
    int m24; // +0x24
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_145a5fa28;
extern void* DAT_145a5fa20;
Object3* UserEvents_QRTrigger();
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QLTrigger_2_destroy_LTriggerStr();

bool InspectModeRepeatHandler_ShouldHandleEvent(void* apArg1, Object* apArg2)
{
    if (apArg2->m24 != 2 && apArg2->m10 == 0)
    {
        Object2* result = (Object2*)apArg2->vf2();
        if ((DAT_145a5fa28 & 1) == 0)
        {
            DAT_145a5fa28 = DAT_145a5fa28 | 1;
            BSFixedString_ctor(&DAT_145a5fa20, "LTrigger");
            atexit_f(QLTrigger_2_destroy_LTriggerStr);
        }
        if ((void*)result->m0 != (void*)DAT_145a5fa20)
        {
            Object3* result4 = (Object3*)UserEvents_QRTrigger();
            if ((void*)result->m0 != (void*)result4->m0)
            {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140b316f0

// @f4 0x140b31910
// `anonymous namespace'::CheckItemSelectListFunc::Visit   examinemenu.cpp:2971
namespace f4m_140b31920 {
struct MovieObjectInterface;
struct MovieValue;
void Value_ObjectInterface_GetMember(MovieObjectInterface* objectInterface, void* object,
    const char* name, MovieValue* result, bool displayObject);
void Value_ObjectInterface_ObjectRelease(MovieObjectInterface* objectInterface, MovieValue* value, void* object);

struct MovieValue
{
    MovieObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        uint32_t count;
        void* object;
    } payload;
    uintptr_t auxiliaryData;

    MovieValue() : objectInterface(0), type(0) {}

    void GetMember(const char* name, MovieValue& result) const
    {
        Value_ObjectInterface_GetMember(objectInterface, payload.object, name, &result, (type & 0x8f) == 10);
    }

    void Clear()
    {
        if (static_cast<uint8_t>(type >> 6) & 1)
        {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, payload.object);
            objectInterface = 0;
        }
        type = 0;
    }
};

struct MovieEvent;

struct CountCheckCallback
{
    void* dispatch;
    bool satisfied;

    void CheckItemSelectListFunc_Visit(const MovieEvent* event, const MovieValue* value);
};

void CountCheckCallback::CheckItemSelectListFunc_Visit(const MovieEvent*, const MovieValue* value)
{
    MovieValue required;
    MovieValue accounted;
    value->GetMember("requiredCount", required);
    value->GetMember("accountedFor", accounted);
    satisfied = accounted.payload.count >= required.payload.count && satisfied;
    accounted.Clear();
    required.Clear();
}
}   // namespace f4m_140b31920

// @f4 0x140b31a00
// `anonymous namespace'::ComponentCountVerifyFunc::Visit   examinemenu.cpp:2803
namespace f4m_140b31a10 {
struct Movie;
struct MovieValue;
struct ObjectInterface { void* methods; Movie* movie; };
bool Value_ObjectInterface_GetMember(ObjectInterface*, void*, const char*, MovieValue*, bool);
bool Value_ObjectInterface_SetMember(ObjectInterface*, void*, const char*, const MovieValue*, bool);
void Value_ObjectInterface_ObjectRelease(ObjectInterface*, MovieValue*, void*);
uint32_t Value_ObjectInterface_GetArraySize(ObjectInterface*, void*);
bool Value_ObjectInterface_GetElement(ObjectInterface*, void*, uint32_t, MovieValue*);
bool Value_ObjectInterface_SetElement(ObjectInterface*, void*, uint32_t, const MovieValue*);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, Boolean = 2, UInt = 4, Number = 5, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    bool Get(const char* member, MovieValue& result) const {
        return Value_ObjectInterface_GetMember(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Set(const char* member, MovieValue& value) {
        Value_ObjectInterface_SetMember(objectInterface, data.object, member, &value, Type() == DisplayObject);
    }
    void Clear() {
        if (IsManaged()) {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    uint32_t Size() const { return Value_ObjectInterface_GetArraySize(objectInterface, data.object); }
    bool At(uint32_t index, MovieValue& value) const { return Value_ObjectInterface_GetElement(objectInterface, data.object, index, &value); }
};

struct RecipeComponents {
    void* menu;
    uint32_t satisfied;
    MovieValue components;
    MovieValue displayEntries;
};
void ComponentCountVerifyFunc_Visit(RecipeComponents* recipe, void* context, MovieValue* source) {
    MovieValue filter, usedCount, text;
    source->Get("filterFlag", filter);
    source->Get("text", text);
    source->Get("usedCount", usedCount);
    for (uint32_t i = 0; i < recipe->components.Size(); ++i) {
        if ((filter.data.integer & (1u << i)) && usedCount.data.integer > 0) {
            MovieValue accounted, component, required;
            recipe->components.At(i, component);
            component.Get("accountedFor", accounted);
            uint32_t previous = accounted.data.integer;
            uint32_t used = usedCount.data.integer;
            MovieValue counts, multiplier;
            if (source->Get("componentCountA", counts) && counts.At(i, multiplier))
                used *= multiplier.data.integer;
            uint32_t accountedBeforeUpdate = accounted.data.integer;
            accounted.Clear();
            accounted.type = MovieValue::UInt;
            accounted.data.integer = accountedBeforeUpdate + used;
            component.Get("requiredCount", required);
            if (previous < required.data.integer && accounted.data.integer >= required.data.integer)
                ++recipe->satisfied;
            component.Set("accountedFor", accounted);
            Value_ObjectInterface_SetElement(recipe->components.objectInterface, recipe->components.data.object, i, &component);
            MovieValue entry;
            recipe->displayEntries.At(i, entry);
            entry.Set("accountedFor", accounted);
            entry.Clear();
            multiplier.Clear();
            counts.Clear();
            required.Clear();
            component.Clear();
            accounted.Clear();
        }
    }
    text.Clear();
    usedCount.Clear();
    filter.Clear();
}
}   // namespace f4m_140b31a10

// @f4 0x142a837e0
// `anonymous namespace'::`dynamic initializer for 'InputRepeatHandler''   examinemenu.cpp:358
namespace f4m_142a837f0 {
extern float DAT_14377d76c;
extern char destroy_InputRepeatHandler[];
void atexit_f(void*);

void init_InputRepeatHandler()
{
	DAT_14377d76c = 0.016666f;
	atexit_f(destroy_InputRepeatHandler);
}
}   // namespace f4m_142a837f0

// @f4 0x142a83d40
// `dynamic initializer for 'g_ExamineMenuFactory''   examinemenu.cpp:94
namespace f4m_142a83d50 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu();

void init_g_ExamineMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "ExamineMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a83d50

// @f4 0x142bcc060
// `anonymous namespace'::`dynamic atexit destructor for 'InputRepeatHandler''
namespace f4m_142bcc070 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c5fba8;
extern void* DAT_14377d758;

void destroy_InputRepeatHandler_2()
{
    DAT_14377d758 = &DAT_142c5fba8;
}
}   // namespace f4m_142bcc070
